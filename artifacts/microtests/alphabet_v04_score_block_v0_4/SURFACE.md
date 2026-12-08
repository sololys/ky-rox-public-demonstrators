# Alphabet–Creative-Core v0.4 (6-Layer Hangul-Block & Polyphonic Score Gate)

Status: `HOLD`  
Intended repository path: `artifacts/microtests/alphabet_v04_score_block_v0_4/`  
5-Substrate Silicon & C11/Rust Companion: [`sololys/carbon-bench/48_alphabet_v04_score_block_c11_rust_rtl`](https://github.com/sololys/carbon-bench/tree/main/48_alphabet_v04_score_block_c11_rust_rtl)

## Scope

This self-contained `0 float` demonstrator implements **Alphabet–Creative-Core v0.4** using only the Python 3.10+ standard library (`int`, `bytes`, `hashlib`). It expands the 1D interval chain into a six-layer Hangul-style transition block (`ISO + Semantic + XOR + Plasma + Graph + Time`) synchronized across polyphonic barlines `||`:

1. **Lossless `32 B <-> 7-bit ASCII` bijection (`XOR == 0`):** Every visual Hangul-score block serializes 1-to-1 into a fixed 32-byte wire frame and rejects post-`NUL` steganographic padding (`KILL 0x00`).
2. **Closed 4-bit semantic radicals (zero platform emojis):** Enforces `DATA (0x1)`, `FYS (0x2)`, `LOV (0x4)`, and `SUBJ (0x8)` (*Cat-subject exposure* $C_{\text{cat}}$, holding unwitnessed transitions in `HOLD 0x3C`).
3. **5-tuple antiparallel `LTR/RTL` witness binding:** Separates wrong target/operation (`KILL 0x00`), self-witnessing (`wit == prop -> KILL 0x00`), acausal timestamps (`KILL 0x00`), replayed candidate/WAL tags (`TRAP 0x5A`), and expired integer witness age (`HOLD 0x3C`).
4. **`257:1` precision law:** Attempting binary commitment (`COM = 5`) below `16`-bit resolution latches `TRAP (0x5A)` (*semantic banding*).
5. **Polyphonic barline subsumption (`KILL > TRAP > HOLD > OPEN`):** A faulted voice in `KILL` or `TRAP` immediately dominates a sibling voice waiting in `HOLD`.
6. **Logical `OPEN (0xA5)` vs. physical `NC/NO` coil polarity:** Authorizing `CLOSE` on a fail-safe Normally-Closed (`NC`) valve drives `0 mV` on the physical coil while recording `OPEN (0xA5)` on the gate bus.

## Run

```bash
python3 alphabet_v04_score_block.py
python3 -m unittest -v test_alphabet_v04_score_block.py
sha256sum -c CHECKSUMS.sha256
```

`physical_authority=NONE` and `operational_authority=NONE`.
