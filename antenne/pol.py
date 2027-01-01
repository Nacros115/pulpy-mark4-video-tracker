# Verification du sens de polarisation : deux dipoles croises, y en retard d'un quart de periode => RHCP vers +z
import numpy as np,tempfile
from CSXCAD import ContinuousStructure
from openEMS import openEMS
F=openEMS(NrTS=20000,EndCriteria=1e-4);f0=5.75e9;F.SetGaussExcite(f0,1.5e9);F.SetBoundaryCond(['PML_8']*6)
C=ContinuousStructure();F.SetCSX(C);m=C.GetGrid();m.SetDeltaUnit(1e-3)
for a in 'xyz': m.AddLine(a,np.arange(-48,48.1,1.5))
p=C.AddMetal('d')
def dip(n,ax,z,delay):
    for s in(1,-1):
        a=[0,0,z];b=[0,0,z];a[ax]=1.5*s;b[ax]=12*s;p.AddBox(a,b,priority=10)
    a=[0,0,z];b=[0,0,z];a[ax]=-1.5;b[ax]=1.5;return F.AddLumpedPort(n,73,a,b,'xy'[ax],1.0,delay=delay,priority=5)
dip(1,0,0,0);dip(2,1,3,1/f0/4)
nf=F.CreateNF2FFBox();d=tempfile.mkdtemp();F.Run(d,cleanup=True,verbose=0)
r=nf.CalcNF2FF(d,[f0],[0.],[0.]);Et,Ep=r.E_theta[0][0,0],r.E_phi[0][0,0];print('POL R',abs(Et+1j*Ep),'L',abs(Et-1j*Ep))
