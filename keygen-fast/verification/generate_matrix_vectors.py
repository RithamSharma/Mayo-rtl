"""Independent full-matrix oracle with artificial corner cases (not AE-derived)."""
import numpy as np
from pathlib import Path
from reference import MUL, V, O, M, encode
from matrix_checks import unfactored

def packed_nibbles(a):
    a = a.reshape(-1, 2)
    return (a[:,0] | (a[:,1]<<4)).tobytes().hex()

rng=np.random.default_rng(2026)
i,j=np.triu_indices(V)
with open(Path(__file__).with_name('matrix_vectors.txt'),'w') as f:
    for case in ('zero','ones','max','identity','diagonal','first','last','random'):
        p1=np.zeros((V,V,M),dtype=np.uint8)
        p2=np.zeros((V,O,M),dtype=np.uint8)
        oil=np.zeros((V,O),dtype=np.uint8)
        if case in ('ones','max'):
            value=1 if case=='ones' else 15
            p1[i,j]=value;p2[:]=value;oil[:]=value
        elif case=='identity':
            p1[np.arange(V),np.arange(V)]=1;oil[:O]=np.eye(O,dtype=np.uint8)
        elif case=='diagonal':
            p1[np.arange(V),np.arange(V)]=rng.integers(0,16,(V,M),dtype=np.uint8)
            oil[:]=rng.integers(0,16,(V,O),dtype=np.uint8)
        elif case in ('first','last','random'):
            p1[i,j]=rng.integers(0,16,(len(i),M),dtype=np.uint8)
            p2[:]=rng.integers(0,16,p2.shape,dtype=np.uint8)
            oil[:]=rng.integers(0,16,oil.shape,dtype=np.uint8)
            if case=='first': p1[1:]=0;p2[1:]=0
            if case=='last': p1[:-1]=0;p2[:-1]=0
        b=np.bitwise_xor.reduce(MUL[p1[:,:,None,:],oil[None,:,:,None]],axis=1)^p2
        stream=np.concatenate([np.concatenate((p1[r,r:],p2[r])) for r in range(V)])
        f.write(' '.join((case,packed_nibbles(oil),encode(stream).hex(),packed_nibbles(b),encode(unfactored(p1,p2,oil)).hex()))+'\n')
