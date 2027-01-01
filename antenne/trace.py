import json,numpy as np,matplotlib;matplotlib.use('Agg');import matplotlib.pyplot as plt
R=json.load(open('resultats.json'));o=R[0]
f=np.array(o[2])/1e9;plt.rcParams.update({'font.size':10})
fig=plt.figure(figsize=(11,4.4));ax=fig.add_subplot(121)
ax.axvspan(5.725,5.85,color='#dbe7f3',label='Bande 5,725-5,850 GHz')
for k,F,_,s in R[1:7]:ax.plot(f,20*np.log10(s),color='#b8b8b8',lw=.9)
ax.plot([],[],color='#b8b8b8',label='Tolérances de fabrication');ax.plot(f,20*np.log10(o[3]),color='#c4501a',lw=2,label='Cotes nominales')
ax.set_xlabel('Fréquence (GHz)');ax.set_ylabel('S11 (dB)');ax.set_ylim(-30,0);ax.grid(alpha=.3);ax.legend(fontsize=8,loc='lower left')
q=o[1][4];c=np.array(q['cutL']);x=np.array(q['cutR']);th=np.radians(np.arange(0,181,6));p=fig.add_subplot(122,projection='polar');p.set_theta_zero_location('N')
T=np.r_[-th[::-1],th]
p.plot(T,np.maximum(np.r_[c[::-1,2],c[:,0]],-20),color='#c4501a',lw=2,label='LHCP (utile)');p.plot(T,np.maximum(np.r_[x[::-1,2],x[:,0]],-20),color='#4f6b7c',lw=1.2,ls='--',label='RHCP (parasite)')
p.set_rlim(-20,10);p.set_title('Gain simulé à 5,79 GHz (dBic)',fontsize=10);p.legend(fontsize=8,loc='lower right',bbox_to_anchor=(1.2,-.1));plt.tight_layout();plt.savefig('simulation.png',dpi=130)
g=c[:,0];print('largeur -3dB demi-angles',[float(np.degrees(np.interp(3,g[0]-c[:16,i],th[:16]))) for i in range(4)])
for k,F,_,_ in R:print({a:k[a] for a in('L','h','eps','G') if a in k},[(round(z['s11'],1),round(z['ar'],1),round(z['real'],1)) for z in F[3:6]])
