# KY-ROX Fikspunktstykket — public microtest v0.2

Status: `HOLD`  
Intended repository path: `artifacts/microtests/fikspunkt_xor_rox_v0_2/`  
Live step-by-step memory visualizer: [`Open fikspunkt_xor_rox.py in Memory Graph`](https://memory-graph.com/embed/#files=%7B%22files%22%3A%5B%7B%22name%22%3A%22fikspunkt_xor_rox.py%22%2C%22url%22%3A%22https%3A%2F%2Fraw.githubusercontent.com%2Fsololys%2Fky-rox-public-demonstrators%2Frefs%2Fheads%2Fmain%2Fartifacts%2Fmicrotests%2Ffikspunkt_xor_rox_v0_2%2Ffikspunkt_xor_rox.py%22%2C%22breakpoints%22%3A%5B138%5D%7D%5D%2C%22active%22%3A%22fikspunkt_xor_rox.py%22%7D&timestep=0.5&play&play_button=continue)

## Scope

This self-contained `0 float` software demonstrator implements **KY-ROX Fikspunktstykket v0.2** using only the Python 3.10+ standard library (`int`, `fractions.Fraction`, `hashlib`). It verifies six structural invariants:

1. **Single-pass 3D integer XOR saddle lift (`0` epochs, `0` residual):** Lifts `(a, b)` with auxiliary integer coordinate `z = a & b` so `f(a, b) = w0 + w1*a + w2*b + w3*(a & b)` solves `XOR` (`w = [0, +1, +1, -2]`) and all 16 two-input Boolean gates in one pass without floating-point gradient iterations.
2. **Two-beat `RFM` involution (`q = 1`):** Stores `[cand, cand ^ MASK_FROZEN]` in `rfm_pair` before unmirroring; any 1-bit transit mask corruption (`0x5A5B != 0x5A5A`) latches `KILL (0x00)`.
3. **Isolated `HOLD` contraction (`q = 1/2`):** Integer halving `target + ((x - target) // 2)` contracts `hold_buffer` inside `HOLD (0x3C)` without mutating `committed_state`.
4. **External witness requirement (`W_ext`):** Even zero-drift candidates remain in `HOLD (0x3C)` when `w_ext == 0`.
5. **Quarantine `TRAP (0x5A)`:** Excursions with normalized drift `>= 1/1` route into `shadow_trap` and latch `TRAP` while preserving `committed_state`.
6. **Append-only SHA-256 witness chain:** Every evaluation appends a chained `SHA-256[:16]` digest over sequence, verdict, Reed–Muller code, committed state, and exact rational drift.

## Run

```bash
python3 fikspunkt_xor_rox.py
python3 -m unittest -v test_fikspunkt_xor_rox.py
sha256sum -c CHECKSUMS.sha256
```

The first command must match `EXPECTED_OUTPUT.txt` byte-for-byte. The unit suite must report six passing tests (`6/6 PASS`). Any mismatch is `HOLD`.

## Non-goals

This artifact is not:

- a Banach proof over infinite-dimensional spaces;
- physical WORM storage or hardware interlock;
- a physical, operational, or commit authority.

`physical_authority=NONE` and `operational_authority=NONE`.
