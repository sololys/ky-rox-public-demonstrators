#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
KY-ROX Fikspunktstykket (v0.2) — Exact integer & rational consequence gate.
Self-contained Python 3.10+ stdlib demonstrator (ready for live Memory Graph
inspection): 1-pass 3D integer XOR saddle lift (w = [0, +1, +1, -2]), two-beat
RFM involution (q = 1), integer HOLD contraction (q = 1/2), canonical Pi_A
projection (q = 0), TRAP isolation, and append-only SHA-256 witness chain.
"""
from __future__ import annotations

from dataclasses import dataclass, field
from fractions import Fraction
import hashlib
import json

MASK_FROZEN = 0x5A5A
ANCHOR_HEX = 0x0100

CODE_KILL = 0x00
CODE_HOLD = 0x3C
CODE_TRAP = 0x5A
CODE_OPEN = 0xA5


def _strict_int(val: object, name: str) -> int:
    if isinstance(val, bool) or not isinstance(val, int):
        raise TypeError(f"{name} must be strict int")
    return val


def solve_xor_saddle_3d(table: dict[tuple[int, int], int]) -> list[int]:
    """Exact 1-pass 3D integer lift f(a,b) = w0 + w1*a + w2*b + w3*(a & b)."""
    w0 = _strict_int(table[(0, 0)], "f00")
    w1 = _strict_int(table[(1, 0)], "f10") - w0
    w2 = _strict_int(table[(0, 1)], "f01") - w0
    w3 = _strict_int(table[(1, 1)], "f11") - w0 - w1 - w2
    return [w0, w1, w2, w3]


def eval_saddle_3d(weights: list[int], a: int, b: int) -> int:
    ia = _strict_int(a, "a") & 1
    ib = _strict_int(b, "b") & 1
    z_lift = ia & ib
    return weights[0] + weights[1] * ia + weights[2] * ib + weights[3] * z_lift


def rox_mirror16(x: int, mask: int = MASK_FROZEN) -> int:
    return (_strict_int(x, "x") ^ _strict_int(mask, "mask")) & 0xFFFF


def contract_half_int(x: int, target: int = ANCHOR_HEX) -> int:
    ix = _strict_int(x, "x")
    it = _strict_int(target, "target")
    return it + ((ix - it) // 2)


@dataclass
class FikspunktGate:
    anchor: int = ANCHOR_HEX
    rfm_pair: list[int] = field(default_factory=list)
    hold_buffer: int = 0
    committed_state: int = ANCHOR_HEX
    shadow_trap: list[str] = field(default_factory=list)
    scar_trapped: bool = False
    kill_latched: bool = False
    last_seq: int = 0
    chain_head: str = "0" * 16
    ledger: list[dict[str, object]] = field(default_factory=list)

    def evaluate(self, seq: int, cand: int, return_mask: int, w_ext: int) -> str:
        iseq = _strict_int(seq, "seq")
        icand = _strict_int(cand, "cand") & 0xFFFF
        imask = _strict_int(return_mask, "return_mask") & 0xFFFF
        iw = _strict_int(w_ext, "w_ext")

        self.rfm_pair = [icand, rox_mirror16(icand, MASK_FROZEN)]
        unmirrored = rox_mirror16(self.rfm_pair[1], imask)
        two_pulse_ok = unmirrored == self.rfm_pair[0]

        if self.kill_latched or (not two_pulse_ok) or iseq <= self.last_seq:
            self.kill_latched = True
            verdict, code = "KILL", CODE_KILL
            drift = Fraction((icand ^ self.anchor).bit_count(), 16)
        elif self.scar_trapped:
            verdict, code = "TRAP", CODE_TRAP
            drift = Fraction(abs(self.hold_buffer - self.anchor), 256)
        else:
            self.last_seq = iseq
            self.hold_buffer = contract_half_int(unmirrored, self.anchor)
            drift = Fraction(abs(self.hold_buffer - self.anchor), 256)
            if drift >= Fraction(1, 1):
                self.scar_trapped = True
                self.shadow_trap.append(f"0x{icand:04X}")
                verdict, code = "TRAP", CODE_TRAP
            elif drift > Fraction(1, 8) or iw == 0:
                verdict, code = "HOLD", CODE_HOLD
            else:
                self.committed_state = self.anchor
                verdict, code = "OPEN", CODE_OPEN

        drift_str = f"{drift.numerator}/{drift.denominator}"
        raw = f"{iseq}:{verdict}:{code:#04x}:{self.committed_state:#06x}:{drift_str}:{self.chain_head}"
        self.chain_head = hashlib.sha256(raw.encode("utf-8")).hexdigest()[:16]
        self.ledger.append(
            {
                "code": f"0x{code:02X}",
                "committed": f"0x{self.committed_state:04X}",
                "drift": drift_str,
                "head": self.chain_head,
                "hold": f"0x{self.hold_buffer:04X}",
                "seq": iseq,
                "verdict": verdict,
            }
        )
        return verdict


def run_demonstrator() -> dict[str, object]:
    xor_table = {(0, 0): 0, (1, 0): 1, (0, 1): 1, (1, 1): 0}
    xor_weights_3d = solve_xor_saddle_3d(xor_table)
    xor_residuals = [
        eval_saddle_3d(xor_weights_3d, a, b) - (a ^ b)
        for a, b in ((0, 0), (1, 0), (0, 1), (1, 1))
    ]

    gate = FikspunktGate()
    transitions = [
        (1, 0x0180, MASK_FROZEN, 1),  # q = 1/2 pulls 0x0180 -> 0x0140 in HOLD
        (2, 0x0140, MASK_FROZEN, 1),  # pulls 0x0140 -> 0x0120 <= 1/8 -> OPEN
        (3, 0x0110, MASK_FROZEN, 0),  # missing external witness w_ext == 0 -> HOLD
        (4, 0x0380, MASK_FROZEN, 1),  # excursion >= 1/1 -> TRAP in shadow_trap
        (5, 0x0100, 0x5A5B, 1),       # 1-bit transit mask fault -> sticky KILL
    ]
    verdicts: list[str] = []
    for seq, cand, m_ret, w_ext in transitions:
        verdict = gate.evaluate(seq, cand, m_ret, w_ext)
        verdicts.append(verdict)

    return {
        "arithmetic": "ZERO_FP_EXACT_INTEGER_AND_RATIONAL",
        "authority": "NONE",
        "committed_final": f"0x{gate.committed_state:04X}",
        "gate": "KY_ROX_FIKSPUNKT_v0.2",
        "ledger": gate.ledger,
        "shadow_trap": gate.shadow_trap,
        "verdicts": verdicts,
        "xor_3d_max_abs_residual": max(abs(r) for r in xor_residuals),
        "xor_3d_weights": xor_weights_3d,
    }


if __name__ == "__main__":
    print(json.dumps(run_demonstrator(), indent=2, sort_keys=True))
