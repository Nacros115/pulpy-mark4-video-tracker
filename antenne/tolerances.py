import patch,json
from multiprocessing import Pool
N=dict(L=20.5,cut=3.4,feed=4.8,h=2.0,G=27.,pin=2.,threads=1)
K=[N]+[dict(N,**d) for d in({'L':20.3},{'L':20.7},{'h':1.8},{'h':2.2},{'eps':4.0},{'eps':4.6},{'G':30.})]
def f(k):
    o=patch.run(**k);patch.show(o,json.dumps({a:b for a,b in k.items() if b!=N.get(a)}) or 'nominal')
    return k,o[0],o[1].tolist(),[abs(v) for v in o[2].tolist()]
if __name__=='__main__': json.dump(Pool(2).map(f,K,chunksize=1),open('resultats.json','w'))
