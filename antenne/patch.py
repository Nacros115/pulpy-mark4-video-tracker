# Antenne patch 5,8 GHz LHCP a coins tronques, suspendue dans l'air - simulation openEMS (FDTD)
import sys,os,json,tempfile,numpy as np
from CSXCAD import ContinuousStructure
from CSXCAD.SmoothMeshLines import SmoothMeshLines
from openEMS import openEMS
from openEMS.physical_constants import *
def run(L=19.5,cut=3.5,feed=6.0,h=2.0,G=30.0,t=0.8,full=False,eps=4.3,tand=0.02,tr=1e-4,threads=2,pin=.6):
    """L cote patch, cut coin tronque, feed distance centre-alimentation (-x), h lame d'air, G cote plan de masse (mm)"""
    f0,fc=5.75e9,1.5e9
    F=openEMS(NrTS=60000,EndCriteria=tr);F.SetGaussExcite(f0,fc);F.SetBoundaryCond(['PML_8']*6)
    C=ContinuousStructure();F.SetCSX(C);m=C.GetGrid();m.SetDeltaUnit(1e-3)
    z1=h            # dessous de la carte patch (cuivre du patch sur la face du dessous, cote air)
    sub=C.AddMaterial('fr4',epsilon=eps,kappa=tand*2*np.pi*f0*EPS0*eps)
    W=L+3
    sub.AddBox([-W/2,-W/2,z1],[W/2,W/2,z1+t],priority=1)
    sub.AddBox([-G/2,-G/2,-t],[G/2,G/2,0],priority=1)
    p=C.AddMetal('patch');a=L/2;c=cut
    # coins coupes sur la diagonale choisie pour LHCP (onde vers +z, alimentation sur -x)
    s=SIGN
    if s>0: P=[(-a+c,-a),(a,-a),(a,a-c),(a-c,a),(-a,a),(-a,-a+c)]
    else:   P=[(-a,-a),(a-c,-a),(a,-a+c),(a,a),(-a+c,a),(-a,a-c)]
    p.AddPolygon(np.array(P).T,'z',z1,priority=10)
    g=C.AddMetal('gnd');g.AddBox([-G/2,-G/2,0],[G/2,G/2,0],priority=10)
    port=F.AddLumpedPort(1,50,[-feed-.3,-pin/2,0],[-feed+.3,pin/2,z1],'z',1.0,priority=5)
    A=G/2+36
    fx=[-G/2,-W/2,-a,-a+c,-feed-.3,-feed,-feed+.3,0,a-c,a,W/2,G/2]; fy=[-G/2,-W/2,-a,-a+c,-pin/2,0,pin/2,a-c,a,W/2,G/2]
    def lines(f):
        f=sorted(f);o=[f[0]]
        for v in f[1:]:
            if v-o[-1]>.25:o.append(v)
        o=list(SmoothMeshLines(np.array(o),.75,1.4));return SmoothMeshLines(np.array([-A]+o+[A]),2.6,1.4)
    m.AddLine('x',lines(fx));m.AddLine('y',lines(fy))
    z=np.concatenate([np.linspace(-t,0,3),np.linspace(0,h,6),np.linspace(h,h+t,3)]);m.AddLine('z',SmoothMeshLines(np.unique(np.concatenate([[-34],z,[h+t+38]])),2.6,1.4))
    nf=F.CreateNF2FFBox();d=tempfile.mkdtemp()
    F.Run(d,cleanup=True,verbose=0,numThreads=threads)
    fr=np.linspace(5.1e9,6.3e9,241);port.CalcPort(d,fr);s11=port.uf_ref/port.uf_inc;Z=port.uf_tot/port.if_tot
    fs=[5.2e9,5.65e9,5.7e9,5.725e9,5.7875e9,5.85e9,5.9e9,5.95e9,6.0e9];th=np.arange(0,181,6.);ph=np.arange(0,360,15.)
    r=nf.CalcNF2FF(d,fs,th,ph);out=[];s=np.sin(np.deg2rad(th))
    for k,ff in enumerate(fs):
        Et,Ep=r.E_theta[k],r.E_phi[k]
        Lh,R=(Et-1j*Ep)/2**.5,(Et+1j*Ep)/2**.5     # convention e^{+jwt}, onde sortante
        U=(abs(Et)**2+abs(Ep)**2)/(2*Z0);Prad=np.sum(U*s[:,None])*np.deg2rad(6)*np.deg2rad(15)
        g=lambda E:10*np.log10(4*np.pi*abs(E)**2/(2*Z0)/pacc+1e-12)
        pacc=np.interp(ff,fr,np.real(.5*port.uf_tot*np.conj(port.if_tot)))
        gL,gR=g(Lh),g(R);l,q=abs(Lh[0,0]),abs(R[0,0]);S=np.interp(ff,fr,abs(s11))
        out.append(dict(f=ff/1e9,s11=float(20*np.log10(S)),ar=float(20*np.log10((l+q)/max(abs(l-q),1e-30))),gL=float(gL[0,0]),gR=float(gR[0,0]),eff=float(Prad/pacc),prad=float(r.Prad[k]/Prad),
          real=float(gL[0,0]+10*np.log10(1-S**2)),cutL=gL[:,[0,6,12,18]].tolist(),cutR=gR[:,[0,6,12,18]].tolist()))
    return out,fr,s11,Z,th
SIGN=1
def show(o,tag=''):
    print(tag,' '.join('%.2f:S%.0f/AR%.1f/L%.1f/R%.1f'%(q['f'],q['s11'],q['ar'],q['gL'],q['gR']) for q in o[0][1:]),'eff%.2f prad%.2f'%(o[0][4]['eff'],o[0][4]['prad']),'%.1f'%max(max(x) for x in o[0][4]['cutL']),flush=True)
if __name__=='__main__':
    kw=dict(a.split('=') for a in sys.argv[1:]);kw={k:float(v) for k,v in kw.items()};import time;t0=time.time();show(run(**kw),str(kw));print(time.time()-t0)
