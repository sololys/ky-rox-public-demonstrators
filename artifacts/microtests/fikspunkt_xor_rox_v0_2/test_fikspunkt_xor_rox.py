#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Unit tests (6/6) for KY-ROX Fikspunktstykket v0.2."""
from __future__ import annotations

import unittest

from fikspunkt_xor_rox import (
    ANCHOR_HEX,
    MASK_FROZEN,
    FikspunktGate,
    eval_saddle_3d,
    rox_mirror16,
    run_demonstrator,
    solve_xor_saddle_3d,
)


class TestFikspunktXorRoxGate(unittest.TestCase):
    def test_01_single_pass_3d_xor_and_all_16_boolean_gates(self) -> None:
        for truth_bits in range(16):
            tbl = {
                (0, 0): (truth_bits >> 0) & 1,
                (1, 0): (truth_bits >> 1) & 1,
                (0, 1): (truth_bits >> 2) & 1,
                (1, 1): (truth_bits >> 3) & 1,
            }
            w = solve_xor_saddle_3d(tbl)
            for (a, b), expected in tbl.items():
                self.assertEqual(eval_saddle_3d(w, a, b), expected)

    def test_02_rox_isometry_and_two_beat_fault_kill(self) -> None:
        self.assertEqual(rox_mirror16(rox_mirror16(0x1234, MASK_FROZEN), MASK_FROZEN), 0x1234)
        gate = FikspunktGate()
        self.assertEqual(gate.evaluate(1, 0x0100, 0x5A5B, 1), "KILL")
        self.assertTrue(gate.kill_latched)
        self.assertEqual(gate.evaluate(2, 0x0100, MASK_FROZEN, 1), "KILL")

    def test_03_hold_contraction_preserves_committed_state(self) -> None:
        gate = FikspunktGate(anchor=0x0100)
        self.assertEqual(gate.evaluate(1, 0x0180, MASK_FROZEN, 1), "HOLD")
        self.assertEqual(gate.hold_buffer, 0x0140)
        self.assertEqual(gate.committed_state, 0x0100)
        self.assertEqual(gate.evaluate(2, 0x0140, MASK_FROZEN, 1), "OPEN")
        self.assertEqual(gate.committed_state, 0x0100)

    def test_04_missing_external_witness_forces_hold(self) -> None:
        gate = FikspunktGate()
        self.assertEqual(gate.evaluate(1, ANCHOR_HEX, MASK_FROZEN, 0), "HOLD")

    def test_05_large_excursion_quarantines_in_trap(self) -> None:
        gate = FikspunktGate()
        self.assertEqual(gate.evaluate(1, 0x0380, MASK_FROZEN, 1), "TRAP")
        self.assertTrue(gate.scar_trapped)
        self.assertEqual(gate.shadow_trap, ["0x0380"])
        self.assertEqual(gate.evaluate(2, 0x0100, MASK_FROZEN, 1), "TRAP")

    def test_06_deterministic_fixture_and_strict_int_guard(self) -> None:
        out = run_demonstrator()
        self.assertEqual(out["xor_3d_weights"], [0, 1, 1, -2])
        self.assertEqual(out["xor_3d_max_abs_residual"], 0)
        self.assertEqual(out["verdicts"], ["HOLD", "OPEN", "HOLD", "TRAP", "KILL"])
        gate = FikspunktGate()
        with self.assertRaises(TypeError):
            gate.evaluate(1, True, MASK_FROZEN, 1)  # type: ignore[arg-type]


if __name__ == "__main__":
    unittest.main()
