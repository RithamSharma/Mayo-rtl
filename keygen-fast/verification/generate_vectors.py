"""Compare official KAT keys, independent oracle and seeded upstream C driver.

Output a portable text vector: secret seed, then complete pk||sk, then label.
Official KAT secret keys are the actual compact seeds (not the DRBG seed).
"""
import hashlib, pathlib, re, subprocess, sys
from reference import keygen
root=pathlib.Path(__file__).resolve().parent
kat=pathlib.Path(sys.argv[1]).read_text()
driver=sys.argv[2]
records=[]
for match in re.finditer(r'pk = ([0-9A-Fa-f]+)\s+sk = ([0-9A-Fa-f]+)',kat):
    pk,sk=map(bytes.fromhex,match.groups())
    assert len(pk)==1168 and len(sk)==24
    assert keygen(sk)==(pk,sk), "independent oracle != official KAT"
    actual=bytes.fromhex(subprocess.check_output([driver,sk.hex()],text=True))
    assert actual==pk+sk, "upstream C != official KAT"
    records.append((sk,actual,'official_kat_'+str(len(records))))
print(f"PASS {len(records)} official KAT keys: independent Python and pinned C")
for i in range(8):
    seed=hashlib.sha256(f"MAYO differential {i}".encode()).digest()[:24]
    actual=bytes.fromhex(subprocess.check_output([driver,seed.hex()],text=True))
    a,b=keygen(seed)
    assert actual==a+b
    records.append((seed,actual,'differential_'+str(i)))
print("PASS 8 additional independent differential keys")
(root/'vectors.txt').write_text(''.join(f'{s.hex()} {p.hex()} {label}\n' for s,p,label in records))
