"""Check the algebra behind the schedule on artificial—not only AES-derived—matrices.

This is a software-only mathematical test, not an isolated RTL MM1/MM2 test.
The independent full oracle evaluates the unfactored expression; the streamed
model constructs each intermediate row and directly updates upper accumulators.
"""
import numpy as np
from reference import MUL, V, O, M

def upper(c):
    i,j=np.triu_indices(O)
    out=c[i,j].copy()
    off=i!=j
    out[off]^=c[j[off],i[off]]
    return out

def unfactored(p1,p2,oil):
    left=np.bitwise_xor.reduce(MUL[oil.T[:,:,None,None],p1[None,:,:,:]],axis=1)
    first=np.bitwise_xor.reduce(MUL[left[:,:,None,:],oil[None,:,:,None]],axis=1)
    second=np.bitwise_xor.reduce(MUL[oil.T[:,:,None,None],p2[None,:,:,:]],axis=1)
    return upper(first^second)

def streamed(p1,p2,oil):
    pairs=list(zip(*np.triu_indices(O)))
    accum=np.zeros((len(pairs),M),dtype=np.uint8)
    for r in range(V):
        # P1 is stored only above/on diagonal; combine each row with P2.
        b=np.bitwise_xor.reduce(MUL[p1[r,r:,None,:],oil[r:,:,None]],axis=0)^p2[r]
        for address,(i,j) in enumerate(pairs):
            accum[address]^=MUL[oil[r,i],b[j]]
            if i!=j: accum[address]^=MUL[oil[r,j],b[i]]
    return accum

def main():
    rng=np.random.default_rng(2026)
    i,j=np.triu_indices(V)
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
        assert np.array_equal(unfactored(p1,p2,oil),streamed(p1,p2,oil)),case
        print('PASS matrix identity:',case)
    addresses=[i*8-i*(i-1)//2+j-i for i in range(8) for j in range(i,8)]
    assert addresses==list(range(36))
    p1=[2*(58*r-r*(r-1)//2)+i for r in range(58) for i in range(2*(58-r))]
    p2=[3422+16*r+i for r in range(58) for i in range(16)]
    assert p1+p2==list(range(4350))
    print('PASS 36 distinct triangular addresses and 4350 AES counters')
if __name__=='__main__':main()
