"""Independent AES expected outputs, including the FIPS-197 known answer."""
from pathlib import Path
from hashlib import sha256
from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes
p=Path(__file__).resolve().parent/'aes_vectors.txt'
with p.open('w') as f:
    for k in range(4):
        key=bytes(range(16)) if k==0 else sha256(f'key{k}'.encode()).digest()[:16]
        enc=Cipher(algorithms.AES(key),modes.ECB()).encryptor()
        f.write(f'{key.hex()} 64\n')
        for j in range(64):
            plain=bytes.fromhex('00112233445566778899aabbccddeeff') if k==j==0 else sha256(f'{k}:{j}'.encode()).digest()[:16]
            f.write(f'{plain.hex()} {enc.update(plain).hex()}\n')
        enc.finalize()
