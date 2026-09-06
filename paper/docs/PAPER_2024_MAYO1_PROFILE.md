# PAPER_2024 MAYO1 milestone contract

## Frozen arithmetic parameters

| Name | Value | Meaning |
|---|---:|---|
| `q` | 16 | field size |
| `n` | 66 | signature vector dimension |
| `m` | 64 | number of public polynomials / field equations |
| `o` | 8 | oil dimension |
| `v` | 58 | vinegar dimension, `n-o` |
| `k` | 9 | whipping-vector count |
| packed width | 256 bits | `4*m` |
| augmented row | 292 bits | `4*(k*o+1)` |
| AES lanes | 2 | packed width / 128 |
| memory banks | 10 | `k+1` |

These are the historical paper-profile values. They must not be replaced by
the current MAYO-C parameters while retaining the `PAPER_2024` label.

## Field representation

The field is `GF(2)[x] / (x^4 + x + 1)`. A nibble `b3b2b1b0` represents
`b3*x^3 + b2*x^2 + b1*x + b0`. Addition is XOR. Multiplication performs
polynomial multiplication followed by reduction with `x^4 = x + 1`.

The packed-vector mapping is:

```text
element 0  -> bits [3:0]
element 1  -> bits [7:4]
...
element 63 -> bits [255:252]
```

No byte swapping is performed inside the arithmetic modules.

## Interface contract

The vector units use a one-entry elastic output register:

- input transfers on `in_valid && in_ready`
- output transfers on `out_valid && out_ready`
- output payload stays stable while `out_valid && !out_ready`
- input payload is required to stay stable while `in_valid && !in_ready`
- reset clears validity; data values after reset are unspecified until valid

Simulation-only checks enforce the two stability rules.

## Frozen historical serialization

The implementation uses the byte ordering and bitsliced coefficient layout of
the official MAYO Round-1 reference package used by the paper. Compact keys and
signatures are checked byte-for-byte against the frozen MAYO1 NIST KAT under
`vectors/generated/`.

The complete path is implemented in `mayo_keygen_core`, `mayo_sign_core`, and
`mayo_verify_core`. The regression also chains their generated artifacts and
requires rejection after a signature bit is corrupted.
