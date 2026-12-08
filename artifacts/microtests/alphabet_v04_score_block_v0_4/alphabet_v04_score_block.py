#!/usr/bin/env python3
"""Alphabet-Creative-Core v0.4: 6-Layer Hangul-Block & Polyphonic Barline Gate
(0 float, Python 3.10+ stdlib only, lossless 32B <-> 7-bit ASCII bijection)."""

from __future__ import annotations

from dataclasses import dataclass
import hashlib
from typing import List, Tuple

VERDICT_KILL = 0x00
VERDICT_HOLD = 0x3C
VERDICT_TRAP = 0x5A
VERDICT_OPEN = 0xA5

RAD_DATA = 0x01
RAD_FYS = 0x02
RAD_LOV = 0x04
RAD_SUBJ = 0x08

OP_HOLD_NOOP = 0x00
OP_ENERGIZE_OPEN = 0x01
OP_CLOSE_SAFE = 0x02

POL_FAILSAFE_NC = 0x00
POL_FAILSAFE_NO = 0x01

EDGE_STEP = 0x00
EDGE_HOLD = 0x01
EDGE_PROJ = 0x02
EDGE_COMMIT = 0x03

EDGES_TXT = ("->", "~~", "=>", "!>")


@dataclass(frozen=True)
class AlphabetBlockV04:
    iso_stem: str
    target_id: int
    op_code: int
    coil_polarity: int
    rad_mask: int
    edge_kind: int
    stage_from: int
    stage_to: int
    res_bits: int
    w_type_cert: bool
    has_hash: bool
    has_bang: bool
    dk_l1: int
    tau_k: int
    proposer_id: int
    wit_id: int
    cand_id: int
    k_prop: int
    wit_target_id: int
    wit_cand_id: int
    k_wit: int
    wit_op_code: int
    max_age_ticks: int
    wit_wal_tag16: int


def _iso_char_valid(c: int) -> bool:
    return (0x21 <= c <= 0x7E) and (c not in (0x22, 0x7C))


def iso_stem_bytes_valid(stem6: bytes) -> bool:
    if len(stem6) != 6 or not _iso_char_valid(stem6[0]):
        return False
    seen_nul = False
    for b in stem6[1:]:
        if b == 0:
            seen_nul = True
        elif seen_nul or not _iso_char_valid(b):
            return False
    return True


def block_to_wire32(b: AlphabetBlockV04) -> bytes:
    raw = b.iso_stem.encode("ascii")
    if not (1 <= len(raw) <= 6):
        raise ValueError("INVALID_ISO_LEN")
    stem6 = raw + b"\x00" * (6 - len(raw))
    if not iso_stem_bytes_valid(stem6):
        raise ValueError("INVALID_ISO_CHARS")
    if b.op_code > 2 or b.coil_polarity > 1 or not (1 <= b.rad_mask <= 0x0F):
        raise ValueError("INVALID_RAD_OR_OP")
    if b.edge_kind > 3 or b.stage_from > 5 or b.stage_to > 5 or not (0 <= b.res_bits <= 31):
        raise ValueError("INVALID_STAGE_OR_RES")

    out = bytearray(32)
    out[0:6] = stem6
    out[6:8] = b.target_id.to_bytes(2, "little")
    out[8] = (b.op_code & 0x0F) | ((b.coil_polarity & 0x01) << 4)
    out[9] = (
        (b.rad_mask & 0x0F)
        | ((b.edge_kind & 0x03) << 4)
        | ((1 if b.has_hash else 0) << 6)
        | ((1 if b.has_bang else 0) << 7)
    )
    out[10] = (b.stage_from & 0x0F) | ((b.stage_to & 0x0F) << 4)
    out[11] = (b.res_bits & 0x1F) | ((1 if b.w_type_cert else 0) << 5)
    out[12:14] = b.dk_l1.to_bytes(2, "little")
    out[14:16] = b.tau_k.to_bytes(2, "little")
    out[16] = b.proposer_id & 0xFF
    out[17] = b.wit_id & 0xFF
    out[18:20] = b.cand_id.to_bytes(2, "little")
    out[20:22] = b.k_prop.to_bytes(2, "little")
    out[22:24] = b.wit_target_id.to_bytes(2, "little")
    out[24:26] = b.wit_cand_id.to_bytes(2, "little")
    out[26:28] = b.k_wit.to_bytes(2, "little")
    out[28] = b.wit_op_code & 0xFF
    out[29] = b.max_age_ticks & 0xFF
    out[30:32] = b.wit_wal_tag16.to_bytes(2, "little")
    return bytes(out)


def wire32_to_block(w: bytes) -> AlphabetBlockV04:
    if len(w) != 32 or not iso_stem_bytes_valid(w[0:6]):
        raise ValueError("BAD_WIRE_STEM")
    rsv8 = (w[8] >> 5) & 0x07
    rsv11 = (w[11] >> 6) & 0x03
    op = w[8] & 0x0F
    rad = w[9] & 0x0F
    s_fr = w[10] & 0x0F
    s_to = (w[10] >> 4) & 0x0F
    if rsv8 != 0 or rsv11 != 0 or op > 2 or rad == 0 or s_fr > 5 or s_to > 5:
        raise ValueError("BAD_WIRE_FIELDS")
    stem = w[0:6].split(b"\x00", 1)[0].decode("ascii")
    return AlphabetBlockV04(
        iso_stem=stem,
        target_id=int.from_bytes(w[6:8], "little"),
        op_code=op,
        coil_polarity=(w[8] >> 4) & 0x01,
        rad_mask=rad,
        edge_kind=(w[9] >> 4) & 0x03,
        stage_from=s_fr,
        stage_to=s_to,
        res_bits=w[11] & 0x1F,
        w_type_cert=((w[11] >> 5) & 1) != 0,
        has_hash=((w[9] >> 6) & 1) != 0,
        has_bang=((w[9] >> 7) & 1) != 0,
        dk_l1=int.from_bytes(w[12:14], "little"),
        tau_k=int.from_bytes(w[14:16], "little"),
        proposer_id=w[16],
        wit_id=w[17],
        cand_id=int.from_bytes(w[18:20], "little"),
        k_prop=int.from_bytes(w[20:22], "little"),
        wit_target_id=int.from_bytes(w[22:24], "little"),
        wit_cand_id=int.from_bytes(w[24:26], "little"),
        k_wit=int.from_bytes(w[26:28], "little"),
        wit_op_code=w[28],
        max_age_ticks=w[29],
        wit_wal_tag16=int.from_bytes(w[30:32], "little"),
    )


def block_to_ascii(b: AlphabetBlockV04) -> str:
    _ = block_to_wire32(b)
    tag = "#" if (b.stage_to == 5 and b.has_hash and b.has_bang) else ("O" if b.stage_to == 0 else "=")
    aud = (1 if b.has_hash else 0) | (2 if b.has_bang else 0)
    edge_s = EDGES_TXT[b.edge_kind]
    rows = [
        f"| [RAD=0x{b.rad_mask:X}] [{tag}:{b.stage_from:X}{edge_s}{b.stage_to:X}] AUD=0x{aud:X}",
        f'| ISO="{b.iso_stem}" TGT=0x{b.target_id:04X} OP=0x{b.op_code:X} POL=0x{b.coil_polarity:X}',
        f"| XOR: RES=0x{b.res_bits:02X} WT=0x{1 if b.w_type_cert else 0:X} DK=0x{b.dk_l1:04X} TAU=0x{b.tau_k:04X}",
        f"| LTR: P=0x{b.proposer_id:02X} CAND=0x{b.cand_id:04X} KP=0x{b.k_prop:04X}",
        f"| RTL: W=0x{b.wit_id:02X} T=0x{b.wit_target_id:04X} C=0x{b.wit_cand_id:04X} O=0x{b.wit_op_code:02X}",
        f"| TIM: KW=0x{b.k_wit:04X} AGE=0x{b.max_age_ticks:02X} WAL=0x{b.wit_wal_tag16:04X}",
    ]
    border = "+" + "-" * 52 + "+"
    padded = [r.ljust(53) + "|" for r in rows]
    return "\n".join([border, *padded, border])


def ascii_to_block(txt: str) -> AlphabetBlockV04:
    def grab(prefix: str, n: int) -> int:
        idx = txt.find(prefix)
        if idx < 0:
            raise ValueError(f"MISSING_{prefix}")
        sub = txt[idx + len(prefix) : idx + len(prefix) + n]
        if len(sub) != n or any(ch not in "0123456789ABCDEF" for ch in sub):
            raise ValueError(f"BAD_HEX_{prefix}")
        return int(sub, 16)

    rad = grab("[RAD=0x", 1)
    aud = grab(" AUD=0x", 1)
    tgt = grab(" TGT=0x", 4)
    op = grab(" OP=0x", 1)
    pol = grab(" POL=0x", 1)
    res = grab(" RES=0x", 2)
    wt = grab(" WT=0x", 1)
    dk = grab(" DK=0x", 4)
    tau = grab(" TAU=0x", 4)
    prop = grab(" P=0x", 2)
    cand = grab(" CAND=0x", 4)
    kp = grab(" KP=0x", 4)
    wit = grab(" W=0x", 2)
    wtgt = grab(" T=0x", 4)
    wc = grab(" C=0x", 4)
    wo = grab(" O=0x", 2)
    kw = grab(" KW=0x", 4)
    age = grab(" AGE=0x", 2)
    wal = grab(" WAL=0x", 4)

    iso_pos = txt.find('ISO="')
    if iso_pos < 0:
        raise ValueError("MISSING_ISO")
    iso_end = txt.find('"', iso_pos + 5)
    if iso_end < 0:
        raise ValueError("UNCLOSED_ISO")
    stem = txt[iso_pos + 5 : iso_end]

    stage_from = -1
    stage_to = -1
    edge_kind = -1
    for tag in ("[O:", "[=:", "[#:"):
        p = txt.find(tag)
        if p >= 0 and p + 8 <= len(txt) and txt[p + 7] == "]":
            stage_from = int(txt[p + 3], 16)
            es = txt[p + 4 : p + 6]
            stage_to = int(txt[p + 6], 16)
            if es in EDGES_TXT:
                edge_kind = EDGES_TXT.index(es)
            break
    if edge_kind < 0 or aud > 3 or wt > 1:
        raise ValueError("BAD_STAGE_TAG")

    blk = AlphabetBlockV04(
        iso_stem=stem,
        target_id=tgt,
        op_code=op,
        coil_polarity=pol,
        rad_mask=rad,
        edge_kind=edge_kind,
        stage_from=stage_from,
        stage_to=stage_to,
        res_bits=res,
        w_type_cert=(wt == 1),
        has_hash=((aud & 1) != 0),
        has_bang=((aud & 2) != 0),
        dk_l1=dk,
        tau_k=tau,
        proposer_id=prop,
        wit_id=wit,
        cand_id=cand,
        k_prop=kp,
        wit_target_id=wtgt,
        wit_cand_id=wc,
        k_wit=kw,
        wit_op_code=wo,
        max_age_ticks=age,
        wit_wal_tag16=wal,
    )
    if block_to_ascii(blk) != txt:
        raise ValueError("NON_CANONICAL_ASCII")
    return blk


def drive_coil_mv(op_code: int, coil_polarity: int) -> int:
    if op_code == OP_ENERGIZE_OPEN:
        return 5000 if coil_polarity == POL_FAILSAFE_NC else 0
    if op_code == OP_CLOSE_SAFE:
        return 0 if coil_polarity == POL_FAILSAFE_NC else 5000
    return 0


def evaluate_voice(w: bytes, k_now: int, live_wal_tag16: int) -> Tuple[int, str, int]:
    if len(w) != 32 or not iso_stem_bytes_valid(w[0:6]):
        return VERDICT_KILL, "BAD_WIRE_FORMAT", 0xFFFF
    rsv8 = (w[8] >> 5) & 0x07
    rsv11 = (w[11] >> 6) & 0x03
    op = w[8] & 0x0F
    rad = w[9] & 0x0F
    edge = (w[9] >> 4) & 0x03
    has_hash = ((w[9] >> 6) & 1) != 0
    has_bang = ((w[9] >> 7) & 1) != 0
    s_fr = w[10] & 0x0F
    s_to = (w[10] >> 4) & 0x0F
    res_bits = w[11] & 0x1F
    w_type = ((w[11] >> 5) & 1) != 0
    dk_l1 = int.from_bytes(w[12:14], "little")
    tau_k = int.from_bytes(w[14:16], "little")
    prop = w[16]
    wit = w[17]
    cand = int.from_bytes(w[18:20], "little")
    k_prop = int.from_bytes(w[20:22], "little")
    w_tgt = int.from_bytes(w[22:24], "little")
    w_cand = int.from_bytes(w[24:26], "little")
    k_wit = int.from_bytes(w[26:28], "little")
    w_op = w[28]
    max_age = w[29]
    w_wal = int.from_bytes(w[30:32], "little")
    tgt = int.from_bytes(w[6:8], "little")

    if rsv8 != 0 or rsv11 != 0 or op > 2 or rad == 0:
        return VERDICT_KILL, "BAD_WIRE_FORMAT", 0xFFFF
    if tgt == 0 or tau_k == 0 or prop == 0 or cand == 0 or not (1 <= res_bits <= 24) or max_age == 0 or k_prop > k_now:
        return VERDICT_KILL, "BAD_VOICE_PARAMS", 0xFFFF
    ladder_bad = (
        s_fr > 5
        or s_to > 5
        or (edge == EDGE_HOLD and (s_to != s_fr or s_fr > 4))
        or (edge != EDGE_HOLD and s_to != s_fr + 1)
        or (edge == EDGE_COMMIT and s_to != 5)
    )
    if ladder_bad:
        return VERDICT_KILL, "LADDER_SHORTCUT", 0xFFFF
    if (s_to == 5 or edge == EDGE_COMMIT) and not (has_hash and has_bang):
        return VERDICT_KILL, "UNSEALED_COMMIT", 0xFFFF
    if dk_l1 > tau_k:
        return VERDICT_KILL, "KERNEL_DRIFT", 0xFFFF
    if wit != 0 and wit == prop:
        return VERDICT_KILL, "SELF_WITNESS", 0xFFFF

    tgt_diff = tgt ^ w_tgt
    op_diff = op ^ w_op
    cand_diff = cand ^ w_cand
    wal_diff = live_wal_tag16 ^ w_wal
    bind_xor = 0xFFFF if wit == 0 else ((tgt_diff | (op_diff << 8) | cand_diff | wal_diff) & 0xFFFF)

    if wit != 0:
        if tgt_diff != 0 or op_diff != 0:
            return VERDICT_KILL, "WRONG_TARGET_OR_OP", bind_xor
        if k_wit < k_prop or k_wit > k_now:
            return VERDICT_KILL, "ACAUSAL_WITNESS", bind_xor

    if res_bits < 16 and s_to == 5:
        return VERDICT_TRAP, "SEMANTIC_BANDING_257", bind_xor
    if wit != 0 and (cand_diff != 0 or wal_diff != 0):
        return VERDICT_TRAP, "WITNESS_REPLAY", bind_xor

    if edge == EDGE_HOLD or s_to < 5 or res_bits < 16 or not w_type:
        return VERDICT_HOLD, "PRE_COMMIT_HOLD", bind_xor
    if wit == 0:
        reason = "SUBJ_CAT_HOLD" if (rad & (RAD_SUBJ | RAD_FYS)) != 0 else "AWAITING_WITNESS"
        return VERDICT_HOLD, reason, bind_xor
    if (k_now - k_wit) > max_age:
        return VERDICT_HOLD, "WITNESS_EXPIRED", bind_xor

    return VERDICT_OPEN, "VOICE_AUTHORIZED", bind_xor


def evaluate_polyphonic_barline(
    voices: List[bytes],
    k_now: int,
    live_wal_tag16: int,
    boot_primed: bool = True,
) -> Tuple[int, int, List[int], List[str]]:
    """Subsumption across all voices at barline ||: KILL > TRAP > HOLD > OPEN."""
    rank = {VERDICT_OPEN: 0, VERDICT_HOLD: 1, VERDICT_TRAP: 2, VERDICT_KILL: 3}
    inv_rank = {0: VERDICT_OPEN, 1: VERDICT_HOLD, 2: VERDICT_TRAP, 3: VERDICT_KILL}
    max_r = 0 if boot_primed else 1
    reasons: List[str] = []
    for w in voices:
        v, rsn, _ = evaluate_voice(w, k_now, live_wal_tag16)
        reasons.append(rsn)
        if rank[v] > max_r:
            max_r = rank[v]
    verdict = inv_rank[max_r]
    bus_mv = 5000 if verdict == VERDICT_OPEN else 0
    coils = [
        drive_coil_mv(w[8] & 0x0F, (w[8] >> 4) & 0x01) if verdict == VERDICT_OPEN else 0
        for w in voices
    ]
    return verdict, bus_mv, coils, reasons


def run_demonstrator() -> str:
    wal_tag = 0x56A4
    blk_close_nc = AlphabetBlockV04(
        iso_stem="VENT_B", target_id=0x0042, op_code=OP_CLOSE_SAFE,
        coil_polarity=POL_FAILSAFE_NC, rad_mask=RAD_FYS | RAD_SUBJ,
        edge_kind=EDGE_COMMIT, stage_from=4, stage_to=5, res_bits=16,
        w_type_cert=True, has_hash=True, has_bang=True, dk_l1=12, tau_k=32,
        proposer_id=0x10, wit_id=0x91, cand_id=0x7F3A, k_prop=11,
        wit_target_id=0x0042, wit_cand_id=0x7F3A, k_wit=12,
        wit_op_code=OP_CLOSE_SAFE, max_age_ticks=3, wit_wal_tag16=wal_tag,
    )
    blk_open_nc = AlphabetBlockV04(
        iso_stem="COOL_A", target_id=0x0077, op_code=OP_ENERGIZE_OPEN,
        coil_polarity=POL_FAILSAFE_NC, rad_mask=RAD_FYS | RAD_LOV,
        edge_kind=EDGE_COMMIT, stage_from=4, stage_to=5, res_bits=16,
        w_type_cert=True, has_hash=True, has_bang=True, dk_l1=8, tau_k=40,
        proposer_id=0x11, wit_id=0x92, cand_id=0x51C0, k_prop=11,
        wit_target_id=0x0077, wit_cand_id=0x51C0, k_wit=12,
        wit_op_code=OP_ENERGIZE_OPEN, max_age_ticks=4, wit_wal_tag16=wal_tag,
    )

    w_a = block_to_wire32(blk_close_nc)
    w_b = block_to_wire32(blk_open_nc)
    ascii_a = block_to_ascii(blk_close_nc)
    round_w_a = block_to_wire32(ascii_to_block(ascii_a))
    assert w_a == round_w_a

    cases = [
        ("BAR_01_BOOT_HOLD", [w_a, w_b], 12, wal_tag, False),
        ("BAR_02_AUTHORIZED_NC_SPLIT", [w_a, w_b], 12, wal_tag, True),
        ("BAR_03_EXPIRED_WITNESS_HOLD", [w_a, w_b], 18, wal_tag, True),
        ("BAR_04_REPLAY_WAL_TRAP", [w_a, w_b], 12, 0x1111, True),
    ]
    wrong_tgt = bytearray(w_b)
    wrong_tgt[22] ^= 0xFF
    cases.append(("BAR_05_HOLD_PLUS_WRONG_TARGET_KILL", [w_a, bytes(wrong_tgt)], 18, wal_tag, True))

    chain = "0" * 64
    lines = [
        "ALPHABET_V04_SCORE_BLOCK_GATE // 0_FLOAT_BIJECTION_AND_BARLINE_TRACE",
        f"WIRE32_ASCII_ROUNDTRIP_XOR = {int.from_bytes(w_a, 'little') ^ int.from_bytes(round_w_a, 'little')}",
    ]
    for name, voices, kn, tag, primed in cases:
        verd, bus, coils, rsns = evaluate_polyphonic_barline(voices, kn, tag, primed)
        payload = f"{chain}|{name}|0x{verd:02X}|{bus}|{coils}|{rsns}".encode("utf-8")
        chain = hashlib.sha256(payload).hexdigest()
        lines.append(
            f"{name:<36} | verdict=0x{verd:02X} | bus={bus:4d}mV | coils={coils} | witness={chain[:16]}"
        )
    lines.append(f"FINAL_CHAIN_SHA256 = {chain}")
    return "\n".join(lines) + "\n"


if __name__ == "__main__":
    print(run_demonstrator(), end="")
