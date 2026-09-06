# Paper MAYO End-to-End Implementation

SystemVerilog implementation of the Round-1 MAYO signature scheme used by the
paper, including synthesizable MAYO1 cores for the AMD/Xilinx Spartan-7 Urbana
board and an executable all-profile interoperability model.

The synthesizable byte-streaming path implements the complete MAYO1 flow:

- CompactKeyGen: 24-byte secret seed to 1168-byte public key
- Sign: message, 24-byte secret key, and 24-byte randomizer to 321-byte signature
- Verify: message, 1168-byte public key, and 321-byte signature to valid/invalid
- UART board wrapper for KeyGen, Sign, or Verify builds
- Self-checking RTL tests against official NIST Round-1 known-answer vectors

The native SystemVerilog model implements KeyGen, Sign, Verify, and
signed-message Open for Round-1 MAYO1/2/3/5. The paper evaluates levels 1, 3,
and 5; MAYO2 is included for completeness.

## Quick Commands

Run the complete local verification suite:

```sh
make check
```

`make fast-check` omits the intentionally slow all-profile behavioral run.

Build FPGA UART bitstreams:

```sh
make uart-keygen
make uart-sign
make uart-verify
```

Run Yosys netlist checks for KeyGen/Verify and a structural elaboration check
for Sign (the generic Yosys frontend expands the signer's large GF functions
impractically; use the included Vivado flow for technology synthesis):

```sh
make synth-yosys
```

Program the Urbana board with an already-built UART image:

```sh
make program OP=verify
make program OP=keygen
make program OP=sign
```

The bitstreams are written here:

- `reports/uart_keygen/urbana_mayo_keygen.bit`
- `reports/uart_sign/urbana_mayo_sign.bit`
- `reports/uart_verify/urbana_mayo_verify.bit`

## UART Protocol

The host sends:

```text
4d command msg_len_low msg_len_high payload...
```

The board replies:

```text
a5 status output...
```

Commands:

- `1` KeyGen: payload is the 24-byte secret seed, output is 1168-byte public key.
- `2` Sign: payload is `message || secret_key_24 || randomizer_24`, output is the 321-byte signature.
- `3` Verify: payload is `message || public_key_1168 || signature_321`, output is no bytes; status is 1 for valid.

Message lengths above 1024 bytes are rejected. The UART wrapper is a lab/demo
transport, not an authenticated key-management boundary.

Use the Python helper once the board is programmed:

```sh
python3 scripts/mayo_uart_host.py --port /dev/ttyUSB1 verify
python3 scripts/mayo_uart_host.py --port /dev/ttyUSB1 keygen
python3 scripts/mayo_uart_host.py --port /dev/ttyUSB1 sign
```

If your serial port is different, check with `ls /dev/ttyUSB* /dev/ttyACM*`.

## Board Notes

The UART design uses the Urbana 100 MHz input clock and an MMCM-generated
25 MHz internal clock. UART TX is constrained to B16 and UART RX to A16 in
`constraints/urbana_mayo_uart.xdc`.

Programming through Vivado is volatile. The FPGA keeps the design until the
board is powered off or reprogrammed.

## Directory Map

- `rtl/` - synthesizable SystemVerilog crypto cores and board wrappers
- `model_sv/` - native all-profile Round-1 SystemVerilog algorithmic model
- `tb/` - self-checking RTL testbenches
- `scripts/` - vector authentication, Vivado builds, programming, UART host
- `docs/` - profile notes and implementation decisions
- `vectors/` - frozen KATs, provenance, and authenticated hashes
- `reports/` - locally generated simulation and synthesis outputs

## Verification Status

The RTL tests pass for:

- GF(16) arithmetic
- SHAKE256 known-answer vectors
- AES-128 and MAYO AES-CTR stream vectors
- MAYO bitslice packing and polynomial reduction
- Gaussian solver
- complete MAYO1 KeyGen against NIST Round-1 KAT
- complete MAYO1 Sign against NIST Round-1 KAT
- complete MAYO1 Verify against NIST Round-1 KAT
- MAYO1/2/3/5 model KeyGen and Sign byte-for-byte against Round-1 C vectors
- MAYO1/2/3/5 model Verify, tamper rejection, and signed-message Open
- Urbana UART KeyGen, Sign, and Verify protocol tests

Vivado scripts and Urbana constraints are included for KeyGen, Sign, and
Verify. Generated bitstreams are intentionally not stored in this subtree;
build them locally with the commands above using a licensed Vivado install.

The all-profile `model_sv/` implementation uses dynamic arrays and is an
executable interoperability oracle, not synthesis RTL. The byte-streaming
synthesizable KeyGen/Sign/Verify cores and UART wrapper target paper MAYO1;
the parameterized architecture-level blocks in the repository root cover the
paper's MAYO1/MAYO3/MAYO5 dimensions and optimization structure.

See `docs/COMPLETENESS_MATRIX.md` for the section-by-section implementation
boundary and the physical-design results that cannot be reconstructed from the
paper alone.
