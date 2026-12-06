# Architecture and mathematical derivation

## 1. The computation

This core implements historical MAYO1 CompactKeyGen (Round-1 spec, Algorithm 5),
not the revised parameter sets. n=66, m=64, o=8, v=n-o=58, k=9. Input is a
24-byte secret seed. SHAKE256(seed,248 bytes) produces the 16-byte public seed
and 232 bytes of O (58 rows × 8 GF16 nibbles). AES128-CTR with zero initial
counter and the public seed generates 69,600 coefficient bytes: 1,711 P1
upper-triangular words and 464 P2 words. Each 32-byte coefficient packs the
same matrix element across 64 polynomials. P1 below its diagonal is zero,
not a reflected copy of the upper triangle. Negation is identity in
characteristic two.

The original formula for each polynomial is Upper(O^T P1 O + O^T P2).
Associativity and distributivity imply

    B = P1 O + P2
    C = O^T B = sum_r outer(O[r,:], B[r,:])
    P3[i,i] = C[i,i]
    P3[i,j] = C[i,j] XOR C[j,i]   for i<j

All operations are in GF(16), not integer arithmetic. This factorization
does not change the polynomial map. The streamed architecture forms row r
of B from P1[r,c] (c>=r) and eight P2[r,j], and immediately updates C.
We can discard B[r,:] only after its final MM2 bank write commits.

For example over GF16, 0x8 times 0x2 equals x^4, which reduces to x+1 = 0x3.
For scalar s, precompute s, xs, x²s, x³s once. A nibble p with bits p0...p3
selects these four reduced terms. MAC output is the XOR of those terms and
the prior accumulator. Precomputation is shared by all polynomial lanes
in each physical vector MAC. Fused versus separate XOR is a syntactic
ablation that may synthesize to the same logic.

## 2. Datapath

```mermaid
flowchart TD
    seed["24-byte seed"] --> sha["SHAKE256: 248 bytes"]
    sha --> pub["16-byte AES key"]
    sha --> oil["58×32-bit O cache"]
    pub --> exp["11 round keys (shared)"]
    sched["Counter scheduler and tags"] --> a["AES pipeline A: counter 2t"]
    sched --> b["AES pipeline B: counter 2t+1"]
    exp --> a
    exp --> b
    a --> fifo["269-bit FIFO: pair + 13-bit tag"]
    b --> fifo
    fifo --> mac["8 × 64 GF16 MAC lanes; MM1 or MM2"]
    oil --> mac
    mac --> row["8 × 256-bit current B row"]
    row --> mac
    mac --> bank["8 independently addressed 1R1W banks"]
    bank --> mac
    bank --> upper["Upper and bitslice encoder"]
    pub --> serial["Byte serializer"]
    upper --> serial
    seed --> serial
    serial --> output["1168-byte PK + 24-byte SK"]
```

There is one shared physical MAC array, not an MM1 array plus MM2 array.
During MM1 the coefficient is broadcast to all eight MACs; each gets a
different O scalar. During MM2 the MACs get eight B words and the same scalar
O[r,i] (for full matrix mode). This reuse is why a row-level compute stall
occurs for the producer: MM1 cannot consume coefficients while MM2 owns the
array. 512 GF products/cycle is the peak for P1 and full MM2, not a claim of
512 useful products every clock.

Bitsliced word: bits 64*b+h are coefficient h's polynomial bit b.
Internal nibble h is bits 4*h+3:4*h. The encode/decode net is a pure
permutation, not a field conversion or computation. Direct bit-plane
arithmetic has the same Boolean identity with different wire ordering;
the current implementation already uses zero-logic conversions, so no
extra bit-plane datapath is required. Placement effects may differ.

## 3. AES scheduling and elastic pipeline

The P1 word's linear index is 58*r-r*(r-1)/2+(c-r).
The P2 word's linear index is 1711+8*r+j. The pair's counter values are
2*index and 2*index+1, encoded as 16-byte big-endian integers.
For row 0: P1 counters 0..115, then P2 counters 3422..3437;
row 1 starts with P1 counters 116..229. Both independent counters
advance only on accepted issue. This order changes when AES blocks are
computed, not the resulting canonical stream bytes. The tag is
{is_p2, row[5:0], column[5:0]}. All 4,350 block counters are used exactly
once (separate software coverage test).

AES initial AddRoundKey -> ten registered rounds. Rounds 1..9 apply
SubBytes, ShiftRows, MixColumns and AddRoundKey, round 10 omits MixColumns.
Eleven keys are computed once (10 edges) and held stable until scrub.
The single global clock enable is true when the last pipeline slot is
empty or its consumer accepts its contents. On a stall, all state words,
valids and tags hold. Both dual AES paths take the same enable/transactions;
their outputs are concatenated in correct byte order into one packed word.
The fallback single AES pairs successive tagged halves; iterative variants
trade 10-round throughput for smaller physical round hardware.
The FIFO allows simultaneous enqueue/dequeue even at full occupancy.

 Cycle       0       1       2       ...    10     11
 Pair 0      ARK     R1      R2             R10    output
 Pair 1              ARK     R1             R9     R10
 Tag pair 0  t0      t0      t0             t0     t0
 CE=0: every valid/data/tag register freezes together.

## 4. Memory and bank access schedule

| Object | Logical size | Access/lifetime |
|---|---:|---|
| Secret seed | 24 B | loaded once, serialize, scrub |
| SHAKE expanded output | 248 B | held while oil loaded; clear after load |
| AES schedule | 176 B shared | 10-round schedule, held per transaction |
| O | 232 B | load/read one 32-bit row, scrub |
| AES pipeline data | 2×11×16 B | one pair per enabled cycle |
| FIFO | 4×269 bits | producer/consumer queue, invalidate |
| B row | 256 B | 8 accumulators; reset on safe row boundary |
| C full | 2,048 B | eight 8-deep, 256-bit banks |
| C triangular | 1,152 B | bank j contains j+1 addresses |
| output word | 32 B | serialization register |

Complete B would need 58×8×32 = 14,848 bytes. Streaming uses only 256
bytes, saving 14,592 logical bytes. C banks store columns, not slices
of one word. One read and one write are independently available *per bank*.
Default full mode issues eight rows per outer update, with one drain edge:

| Edge | Read address (all eight banks) | Commit address |
|---|---|---|
| 0 | 0 | none |
| 1 | 1 | 0 |
| 2 | 2 | 1 |
| ... | ... | ... |
| 7 | 7 | 6 |
| 8 (DRAIN) | none | 7 |

The bank read data is registered; delayed metadata selects the same i,
column group and polynomial lane chunk for write. Nothing depends on
read-during-write collision behavior. Narrow chunks revisit addresses
at least eight issue cycles apart. During output off diagonal, read
bank j address i and bank i address j concurrently; diagonal only one.

Triangular mode keeps j+1 words per bank; first pass updates (i,j) for
j>=i, second pass adds the mirrored term for j>i. It uses two passes
rather than writing two products into the same address simultaneously.
It takes 58×17=986 MM2 active edges instead of 522, saving 896 logical
bytes. Do not duplicate the diagonal or use symmetric P1.

Shallow independent 256-bit banks are poor candidates for forced 512-deep
BRAM storage: address-space consolidation would reduce available
simultaneous ports. Default memory inference intentionally leaves C's
physical mapping to Vivado (small distributed RAM vs FF vs BRAM).
The open-source mapping and raw reports show the limits of that tool; only
Vivado implementation establishes utilization and timing. In narrow
geometries fewer banks are active at once, so a future layout could
consolidate them with explicit bank-to-port arbitration. A FIFO is not
a replacement for MM2's independent access ports.

## 5. Control and cycle accounting

```mermaid
flowchart LR
  R[Reset / SCRUB] --> I[IDLE ready]
  I --> H[HASH_START / WAIT]
  H --> L[LOAD_OIL 58]
  L --> CS[COMPUTE_START]
  CS --> RUN[RUN: AES + ROW / MM2 / DRAIN]
  RUN --> S[PK_SEED]
  S --> P[P3_READ / CAPTURE / PK_WORD x36]
  P --> SK[SK 24 bytes]
  SK --> R
```

Matrix loop per r: consume (58-r) P1 words, one at a time for all
64 lanes ×8 columns, then eight P2 word XORs, then eight synchronous
MM2 issues and one drain. Default counters: MM1 2,175 (1,711 GF MAC
issues +464 P2 XORs); MM2 522 (464 GF issues +58 drain). AES active
interval 2,706 cycles (including stalls; overlaps MM1/MM2), producer
request blocked 501 cycles (not all stall edges after the final issue).
Elapsed 4,093 includes SHAKE, O load, key scheduling, fill, drain,
1,192 accepted key bytes and 72 P3 read/capture clocks. Unstalled
serialization window = 1,264; compute/setup before it = 2,829.
Scrub takes 58 more. Counters measure phase intervals independently;
never add overlapping active intervals.

Optional PREFETCH=1 requests the next bank word at acceptance of byte
30 of a P3 word (byte 14 of public seed for the first P3); at acceptance
of the subsequent byte, its register is captured for serialization.
When byte 30 stalls no read is issued; when byte 31 stalls bank read data
remains stable. No extra storage for the next word is needed: the
bank's synchronous output already holds it. Saves 72 clocks. It is
independent of AES mode; the single-core prefetched configuration
was verified on all 108 fixtures and 16 backpressure transactions.

## 6. Conditional optimizations and future work

Ping-pong: separate MM2 arithmetic would enable ownership states
EMPTY -> FILLING -> FULL -> CONSUMING -> EMPTY per buffer. The producer
takes 66,65,...,9 MM1 cycles per row and independent full MM2 takes 9
cycles per row. Thus ideal overlap would hide up to 57×9=513 cycles
from the compute window (before startup/backpressure overhead).
This requires a second 512-product array plus a second 256-byte row,
separate bank control, and verified ownership. Extra storage alone does
NOT overlap MM1 and MM2. Not implemented; current shared MAC already
beats latency target. Consider only after routed results justify area.

Deferred reduction: 7-bit carryless product accumulation commutes with
linear reduction; it grows accumulator storage from four to seven bits
per polynomial. Current shared precompute reduces scalar basis once,
so deferred reduction would not obviously improve it. Strassen adds
temporary sums, padding/rearrangement and traffic to an irregular
58×58-upper by 58×8 multiplication. Neither retained without hardware
evidence of improved area/latency. Lifetime-aware reuse is implemented
in row streaming and shared array, direct load from SHAKE output
avoids a duplicate wide O register. Diagnostic counters can be removed.
Secret-dependent early termination is absent; all arithmetic and
address schedules are fixed for a given configuration and handshakes.
No masking, leakage or fault-injection resistance is claimed.
