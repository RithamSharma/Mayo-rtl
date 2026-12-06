import sys, hashlib, collections, random
import numpy as np
from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes
from pathlib import Path
from reference import MUL, decode, encode
# Ordered tagged words: (P1/P2, row, column, pair of AES block counters).
tags=[]
for r in range(58):
    for c in range(r,58):
        a=2*(58*r-r*(r-1)//2+c-r)
        tags.append((1,r,c,a))
    for j in range(8):
        tags.append((2,r,j,3422+16*r+2*j))
assert len(tags)==2175 and sorted(a+b for _,_,_,a in tags for b in (0,1))==list(range(4350))
# Independent, known-answer bytes are from the pinned official KAT and C oracle.
def sim(seed, rng=None):
    expanded=hashlib.shake_256(seed).digest(248)
    key=expanded[:16]
    b=np.frombuffer(expanded[16:],dtype=np.uint8)
    O=np.stack((b&15,b>>4),axis=1).reshape(58,8)
    ecb=Cipher(algorithms.AES(key),modes.ECB()).encryptor()
    raw=ecb.update(b''.join((a+j).to_bytes(16,'big') for _,_,_,a in tags for j in (0,1)))+ecb.finalize()
    # Compare the independently encrypted pairs to canonical CTR bytes.
    ctr=Cipher(algorithms.AES(key),modes.CTR(bytes(16))).encryptor()
    canonical=ctr.update(bytes(69600))+ctr.finalize()
    assert all(raw[32*i:32*i+32]==canonical[16*a:16*a+32] for i,(_,_,_,a) in enumerate(tags))
    words=decode(raw)
    pipe=[None]*11; fifo=collections.deque(); issue=0; consume=0
    # Each of 8 banks stores one column; read one row from each bank.
    C=np.zeros((8,8,64),np.uint8)
    row=np.zeros((8,64),np.uint8)
    r=0; j=0; pending=collections.deque(); state='consume'; t=0
    peak=0; blocked=0
    # Every logical read/write reserves one bank port per column.
    while r<58:
        t+=1
        if t>20000: raise RuntimeError('deadlock')
        while pending and pending[0][0]==t:
            _,addr,val=pending.popleft()
            C[addr]=val
        if state=='mm2':
            # One read per bank, one write per bank, different addresses.
            if j<8:
                assert all(addr!=j for _,addr,_ in pending)
                update=C[j].copy()^MUL[O[r,j],row]
                pending.append((t+2,j,update)); j+=1
            elif not pending:
                row.fill(0);r+=1;state='consume'
        elif fifo and (rng is None or rng.random()>0.08):
            n=fifo.popleft()
            assert n==consume; consume+=1
            typ,tr,c,_=tags[n];assert tr==r
            if typ==1: row^=MUL[O[c,:,None],words[n,None,:]]
            else:
                row[c]^=words[n]
                if c==7: state='mm2';j=0
        # Global enable if the output is empty or a bounded FIFO slot exists.
        if pipe[-1] is None or len(fifo)<4:
            if pipe[-1] is not None: fifo.append(pipe[-1])
            pipe=[issue if issue<len(tags) else None]+pipe[:-1]
            if issue<len(tags):issue+=1
        else: blocked+=1
        peak=max(peak,len(fifo))
    assert issue==consume==2175 and not fifo and not any(x is not None for x in pipe) and not pending
    tri=[]
    for i in range(8):
        for j in range(i,8): tri.append(C[i,j] if i==j else C[i,j]^C[j,i])
    keybytes=key+encode(np.array(tri))+seed
    # Clocked byte serializer, hold pending data if downstream is not ready.
    output=bytearray();p=0;outcycles=0
    while p<len(keybytes):
        outcycles+=1
        if rng is None or rng.random()>.25:
            output.append(keybytes[p]);p+=1
    # Model has no output RAM read latency, no RTL SHAKE or AES implementation.
    return bytes(output), t,outcycles,peak,blocked
vectors=Path(__file__).resolve().parent/'vectors.txt'
records=[line.split() for line in open(vectors)]
for i,(seed,expected,label) in enumerate(records):
    actual,t,out,peak,blocked=sim(bytes.fromhex(seed))
    assert actual==bytes.fromhex(expected),label
    if i==0: print('No stall: core scheduling cycles',t,'serializer cycles',out,'peak FIFO',peak,'AES pipeline stall cycles',blocked,flush=True)
print('PASS all',len(records),'official/differential keys using scheduled dual AES pairs and banked MM2')
for i,(seed,expected,label) in enumerate(records[:8]):
    actual,t,out,peak,blocked=sim(bytes.fromhex(seed),random.Random(i))
    assert actual==bytes.fromhex(expected),label
print('PASS 8 randomized upstream/consumer stall + output stall trials')
print('PASS exact counter coverage, canonical CTR byte comparison, in-order FIFO, no pending same-address bank writes, upper triangle encoding')
