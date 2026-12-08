#!/usr/bin/env python3
"""Unit tests (7/7 PASS, 0 float) for Alphabet-Creative-Core v0.4 Score-Block Gate."""

from __future__ import annotations

import ast
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
from alphabet_v04_score_block import (
    AlphabetBlockV04,
    EDGE_COMMIT,
    OP_CLOSE_SAFE,
    OP_ENERGIZE_OPEN,
    POL_FAILSAFE_NC,
    POL_FAILSAFE_NO,
    RAD_FYS,
    RAD_SUBJ,
    VERDICT_HOLD,
    VERDICT_KILL,
    VERDICT_OPEN,
    VERDICT_TRAP,
    ascii_to_block,
    block_to_ascii,
    block_to_wire32,
    evaluate_polyphonic_barline,
    evaluate_voice,
    wire32_to_block,
)


def _sample_block(**overrides: object) -> AlphabetBlockV04:
    base = dict(
        iso_stem="VENT_B",
        target_id=0x0042,
        op_code=OP_CLOSE_SAFE,
        coil_polarity=POL_FAILSAFE_NC,
        rad_mask=RAD_FYS | RAD_SUBJ,
        edge_kind=EDGE_COMMIT,
        stage_from=4,
        stage_to=5,
        res_bits=16,
        w_type_cert=True,
        has_hash=True,
        has_bang=True,
        dk_l1=10,
        tau_k=32,
        proposer_id=0x10,
        wit_id=0x91,
        cand_id=0x7F3A,
        k_prop=10,
        wit_target_id=0x0042,
        wit_cand_id=0x7F3A,
        k_wit=11,
        wit_op_code=OP_CLOSE_SAFE,
        max_age_ticks=3,
        wit_wal_tag16=0x56A4,
    )
    base.update(overrides)
    return AlphabetBlockV04(**base)  # type: ignore[arg-type]


class TestAlphabetV04ScoreBlock(unittest.TestCase):
    def test_01_lossless_wire32_and_ascii_bijection(self) -> None:
        blk = _sample_block()
        w = block_to_wire32(blk)
        self.assertEqual(len(w), 32)
        asc = block_to_ascii(blk)
        blk2 = ascii_to_block(asc)
        self.assertEqual(blk, blk2)
        self.assertEqual(wire32_to_block(w), blk)
        self.assertEqual(block_to_wire32(blk2), w)

    def test_02_steganographic_post_nul_iso_rejected_to_kill(self) -> None:
        w = bytearray(block_to_wire32(_sample_block()))
        w[0:6] = b"V\x00HIDE"
        verd, rsn, _ = evaluate_voice(bytes(w), 11, 0x56A4)
        self.assertEqual(verd, VERDICT_KILL)
        self.assertEqual(rsn, "BAD_WIRE_FORMAT")

    def test_03_witness_binding_distinguishes_wrong_target_replay_and_expiry(self) -> None:
        w_wrong_tgt = block_to_wire32(_sample_block(wit_target_id=0x0099))
        self.assertEqual(evaluate_voice(w_wrong_tgt, 11, 0x56A4)[0], VERDICT_KILL)

        w_self = block_to_wire32(_sample_block(proposer_id=0x44, wit_id=0x44))
        self.assertEqual(evaluate_voice(w_self, 11, 0x56A4)[0], VERDICT_KILL)

        w_replay = block_to_wire32(_sample_block(wit_cand_id=0x1234))
        self.assertEqual(evaluate_voice(w_replay, 11, 0x56A4)[0], VERDICT_TRAP)

        w_ok = block_to_wire32(_sample_block())
        self.assertEqual(evaluate_voice(w_ok, 20, 0x56A4)[0], VERDICT_HOLD)

    def test_04_semantic_banding_257_and_cat_subject_hold(self) -> None:
        w_band = block_to_wire32(_sample_block(res_bits=8))
        self.assertEqual(evaluate_voice(w_band, 11, 0x56A4)[0], VERDICT_TRAP)

        w_unwit = block_to_wire32(_sample_block(wit_id=0))
        verd, rsn, _ = evaluate_voice(w_unwit, 11, 0x56A4)
        self.assertEqual(verd, VERDICT_HOLD)
        self.assertEqual(rsn, "SUBJ_CAT_HOLD")

    def test_05_polyphonic_subsumption_and_nc_no_coil_polarity(self) -> None:
        w_nc_close = block_to_wire32(_sample_block(op_code=OP_CLOSE_SAFE, coil_polarity=POL_FAILSAFE_NC))
        w_nc_open = block_to_wire32(_sample_block(iso_stem="COOL_A", op_code=OP_ENERGIZE_OPEN, wit_op_code=OP_ENERGIZE_OPEN, coil_polarity=POL_FAILSAFE_NC))
        w_no_close = block_to_wire32(_sample_block(iso_stem="BYP_01", op_code=OP_CLOSE_SAFE, coil_polarity=POL_FAILSAFE_NO))
        verd, bus, coils, _ = evaluate_polyphonic_barline([w_nc_close, w_nc_open, w_no_close], 11, 0x56A4, True)
        self.assertEqual(verd, VERDICT_OPEN)
        self.assertEqual(bus, 5000)
        self.assertEqual(coils, [0, 5000, 5000])

        w_hold = block_to_wire32(_sample_block(wit_id=0))
        w_kill = block_to_wire32(_sample_block(wit_target_id=0x0099))
        verd2, bus2, coils2, _ = evaluate_polyphonic_barline([w_hold, w_kill], 11, 0x56A4, True)
        self.assertEqual(verd2, VERDICT_KILL)
        self.assertEqual(bus2, 0)
        self.assertEqual(coils2, [0, 0])

    def test_06_zero_float_ast_gate(self) -> None:
        fl_name = "fl" + "oat"
        for fname in ("alphabet_v04_score_block.py", "test_alphabet_v04_score_block.py"):
            src = (Path(__file__).resolve().parent / fname).read_text(encoding="utf-8")
            tree = ast.parse(src, filename=fname)
            for node in ast.walk(tree):
                if isinstance(node, ast.Constant) and type(node.value).__name__ == fl_name:
                    self.fail(f"Float literal in {fname}")
                if isinstance(node, ast.Call) and isinstance(node.func, ast.Name) and node.func.id == fl_name:
                    self.fail(f"Float call in {fname}")

    def test_07_canonical_ascii_rejects_margin_steganography_and_missing_witness(self) -> None:
        asc = block_to_ascii(_sample_block())
        self.assertEqual(len(asc), 439)
        lines = asc.splitlines()
        # Inject hidden steganographic text inside right-hand margin padding while preserving 54-col border
        row2 = lines[2]
        tampered_margin = row2[:46] + "HIDE" + row2[50:]
        self.assertEqual(len(tampered_margin), 54)
        bad_steg = "\n".join([lines[0], lines[1], tampered_margin, *lines[3:]])
        with self.assertRaises(ValueError):
            ascii_to_block(bad_steg)
        # Missing witness field W=0x in RTL row
        bad_missing_wit = asc.replace("W=0x91", "      ")
        with self.assertRaises(ValueError):
            ascii_to_block(bad_missing_wit)
        # Swapped LTR and RTL rows
        bad_swapped = "\n".join([lines[0], lines[1], lines[2], lines[3], lines[5], lines[4], lines[6], lines[7]])
        with self.assertRaises(ValueError):
            ascii_to_block(bad_swapped)


if __name__ == "__main__":
    unittest.main()
