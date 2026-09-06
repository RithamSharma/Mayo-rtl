# Test vector provenance

The MAYO1 byte vectors are extracted from count 0 of
`KAT/PQCsignKAT_24_MAYO_1.rsp` in the MAYO Round-1 reference package used by
the 2024 hardware paper. The source RSP SHA-256 is
`fd783eccd93aee1fbd58b8059ff37594b97c77f36f2060fb947007f02eb11df6`.

`mayo1_kat0_sig.hex` contains the detached 321-byte signature prefix of the
signed-message field. `mayo1_kat0_randomizer.hex` is the second 24-byte output
of the NIST AES-256-CTR-DRBG for count 0, after key generation consumed the
first output. `SHA256SUMS` authenticates every checked-in vector used by the
regression.

The `round1_ref_pk*.hex` and `round1_ref_sig*.hex` files were generated from
the same Round-1 reference source for seed/randomizer bytes `00,01,02,...` and
message `abc`, using `model_sv/ref_vectors_round1.c`. They cover all four
Round-1 parameter sets. Their decoded binary SHA-256 values are:

- MAYO1 pk `69e953864afb142b066a00419b230876174493cb1d4ce501fbd971b97e29f0c2`, sig `680b7797ce978855f9dce5db79b8f6aba4237593d38cc4dcf0fa28780e504b6d`
- MAYO2 pk `ede16354eb1c770439ce64f60f599b17c87ad539a439cd66b926e9db9b98a575`, sig `13e832dda4b191581e6a879c57b2566a5065b8ac678c959804dbd329a46c4d73`
- MAYO3 pk `d49156cf28bc10386f93435b6d756af5403e0d4d4ac67dddbe983f708fb7f682`, sig `1d2cf21e0ed46793f0a26c6239a77e5e9678f141154ab41ccac4e8aaa6077a72`
- MAYO5 pk `dd765f29488a6a2430dd90c142ebf6e4c4d4af032a7e0ce6e1f1c764d5ef8feb`, sig `5fa6f83446a91bc17c4af9ba2b231b35e6a27c68b05faba99f2ec7ad50aec8db`

They can be regenerated with
`ROUND1_REF_DIR=/path/to/MAYO-C-round1 bash scripts/generate_round1_vectors.sh`.
