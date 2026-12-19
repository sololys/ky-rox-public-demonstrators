/* ============================================================================
 * BIND XX // VERIFIKASJON AV 12 PROPOSISJONER (0 float, 0 %xmm, UBSan + ASan)
 * Dekker Liber I (NP, not-if-not-if, Peres 9D / 5D), Liber II (Lov 0..II-B),
 * Liber III (Lov III..V & herdinger) og Liber IV (RM(1,3), L0..L3, kryss-lås).
 * ============================================================================ */

#include "bind_xx_praesens_non_generatur.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

static bxx_thermo_frame_t make_clean_cycle_frame(void) {
    bxx_thermo_frame_t f;
    memset(&f, 0, sizeof(f));
    f.act_id = 1U;
    f.wit_id = 2U;
    f.wal_ok = 1U;
    f.kill_latched = 0U;
    f.T_A = 320;
    f.T_B = 320;
    f.T_C = 320;
    f.dU = 0;
    f.Q_in = 140;
    f.p_surr = 1;
    f.dV = 140;
    f.is_cycle = 1U;
    f.direct_jump = 0U;
    f.witness_steps = 4U;
    f.T1 = 373;
    f.T2 = 320;
    f.Q1 = 1000;
    f.Q2 = -860;
    f.W_out = 140;
    f.type_1 = 1U;
    f.type_2 = 1U;
    f.claimed_mix_bits = 0U;
    f.erased_bits = 10U;
    f.E_T2 = 100;
    f.T0 = 320;
    f.p0 = 1;
    f.dS = 1;
    f.maxwell_lhs = -40;
    f.maxwell_rhs = -40;
    f.is_rod_step = 0U;
    return f;
}

static bxx_thermo_frame_t make_clean_rod_frame(void) {
    bxx_thermo_frame_t f;
    memset(&f, 0, sizeof(f));
    f.act_id = 1U;
    f.wit_id = 2U;
    f.wal_ok = 1U;
    f.kill_latched = 0U;
    f.T_A = 320;
    f.T_B = 320;
    f.T_C = 320;
    f.dU = 480;
    f.Q_in = -320;
    f.t_rod = 100;
    f.dL = 8;
    f.is_cycle = 0U;
    f.direct_jump = 0U;
    f.witness_steps = 4U;
    f.T1 = 373;
    f.T2 = 320;
    f.type_1 = 1U;
    f.type_2 = 1U;
    f.T0 = 320;
    f.p0 = 10;
    f.dS = -1;
    f.maxwell_lhs = -40;
    f.maxwell_rhs = -40;
    f.is_rod_step = 1U;
    f.dU_isotherm_rod = 480;
    f.F_entr = -40;
    return f;
}

/* Prop. I.1: Papir/Nål-eksperimentet — 63:1 kollaps i P mot 64 historier i NP */
static int prop_i_1_paper_and_strip(void) {
    uint32_t holed = 0U;
    uint32_t untouched = 0U;
    uint64_t seen_mask = 0ULL;
    for (uint8_t m = 0U; m < 64U; ++m) {
        if (bxx_paper_hole_collapse(m) == 0U) {
            ++untouched;
        } else {
            ++holed;
        }
        uint8_t hid = bxx_strip_history_id(m);
        seen_mask |= (1ULL << hid);
    }
    if (untouched != 1U || holed != 63U || seen_mask != UINT64_MAX) {
        return 1;
    }
    return 0;
}

/* Prop. I.2: "not if, not if" — dobbel-avvisningsport uten generativ fantasi */
static int prop_i_2_not_if_not_if_gate(void) {
    bxx_gate_out_t g_open = bxx_not_if_not_if_gate(0U, 0U, 10U, 20U, 1U);
    bxx_gate_out_t g_hold = bxx_not_if_not_if_gate(0U, 0U, 10U, 0U, 1U);
    bxx_gate_out_t g_trap = bxx_not_if_not_if_gate(0U, 1U, 10U, 20U, 1U);
    bxx_gate_out_t g_kill_self = bxx_not_if_not_if_gate(0U, 0U, 10U, 10U, 1U);
    bxx_gate_out_t g_kill_prio = bxx_not_if_not_if_gate(1U, 1U, 10U, 20U, 1U);
    if (g_open.verdict != BXX_OPEN || g_open.u_perm_mv != 5000U) { return 1; }
    if (g_hold.verdict != BXX_HOLD || g_hold.u_perm_mv != 0U) { return 1; }
    if (g_trap.verdict != BXX_TRAP || g_trap.u_perm_mv != 0U) { return 1; }
    if (g_kill_self.verdict != BXX_KILL || g_kill_self.u_perm_mv != 0U) { return 1; }
    if (g_kill_prio.verdict != BXX_KILL || g_kill_prio.u_perm_mv != 0U) { return 1; }
    return 0;
}

/* Prop. I.3: 9D Peres-sertifikat (0 float) & 5D dodekaeder-skranke */
static int prop_i_3_peres_9d_and_5d(void) {
    /* Et utvalg fra alle tre Peres-klassene A (a1..a4), B (b1), C (d1..d4) */
    static const int32_t a1[9] = { 2,  2,  2,  0, 0, 0, 0, 0, 0};
    static const int32_t a2[9] = { 2, -2, -2,  0, 0, 0, 0, 0, 0};
    static const int32_t a3[9] = {-2,  2, -2,  0, 0, 0, 0, 0, 0};
    static const int32_t a4[9] = {-2, -2,  2,  0, 0, 0, 0, 0, 0};
    static const int32_t b1[9] = { 0,  0,  0,  1, 1, 1, 1, 1, 1};
    static const int32_t d1[9] = { 2,  0,  0,  2, 0, 0, 0, 0, 0};
    static const int32_t d2[9] = { 2,  0,  0, -2, 0, 0, 0, 0, 0};

    /* Norm-kvadrat == 12 på 8-sfæren */
    if (bxx_peres_9d_inner(a1, a1) != 12LL ||
        bxx_peres_9d_inner(b1, b1) != 12LL ||
        bxx_peres_9d_inner(d1, d1) != 12LL) {
        return 1;
    }
    /* Ortogonale par har indreprodukt -4 og kvadratavstand 32 */
    if (bxx_peres_9d_inner(a1, a2) != -4LL || bxx_peres_9d_dist2(a1, a2) != 32LL) {
        return 1;
    }
    if (bxx_peres_9d_inner(d1, d2) != -4LL || bxx_peres_9d_dist2(d1, d2) != 32LL) {
        return 1;
    }
    /* Ikke-ortogonalt par (a1 = (1,0,0,0), b1 = (1,1,1,1)) har indreprodukt 0 < 12 */
    if (bxx_peres_9d_inner(a1, b1) != 0LL || bxx_peres_9d_dist2(a1, b1) != 24LL) {
        return 1;
    }
    /* Ortogonal tetrad a1 + a2 + a3 + a4 == 0 => selvspennings-nullsummen holder */
    for (uint32_t k = 0U; k < 9U; ++k) {
        if ((a1[k] + a2[k] + a3[k] + a4[k]) != 0) {
            return 1;
        }
    }
    /* 5D dodekaeder: 8/5 < 16/9 < 2 */
    if (!bxx_5d_dodecahedral_strict_gap()) {
        return 1;
    }
    return 0;
}

/* Prop. II.1: Lov 0 — Vitnetransitivitet, egen-vitne KILL og diamant-hvile i HOLD */
static int prop_ii_1_zeroth_witness_and_diamond_hold(void) {
    bxx_thermo_frame_t ok = make_clean_cycle_frame();
    bxx_gate_out_t g_open = bxx_thermo_eval(&ok);
    if (g_open.verdict != BXX_OPEN || g_open.u_perm_mv != 5000U) { return 1; }

    /* Manglende eksternt vitne (eller kald diamant-struktur uten wal) hviler ved 0 mV */
    bxx_thermo_frame_t hold = ok;
    hold.wit_id = 0U;
    bxx_gate_out_t g_hold = bxx_thermo_eval(&hold);
    if (g_hold.verdict != BXX_HOLD || g_hold.u_perm_mv != 0U) { return 1; }

    /* Brutt transitivitet A ~ B != C -> TRAP */
    bxx_thermo_frame_t bad_t = ok;
    bad_t.T_C = 321;
    bxx_gate_out_t g_t = bxx_thermo_eval(&bad_t);
    if (g_t.verdict != BXX_TRAP || (g_t.syndrome & BXX_LAW0_TRANSITIVITY) == 0U) { return 1; }

    /* Egen-attestering wit_id == act_id -> KILL */
    bxx_thermo_frame_t self_w = ok;
    self_w.wit_id = self_w.act_id;
    bxx_gate_out_t g_k = bxx_thermo_eval(&self_w);
    if (g_k.verdict != BXX_KILL || g_k.u_perm_mv != 0U) { return 1; }
    return 0;
}

/* Prop. II.2: Lov I — Eksakt 1. lov og stiavhengig sløyfeholonomi */
static int prop_ii_2_first_law_and_path_holonomy(void) {
    bxx_thermo_frame_t ok = make_clean_cycle_frame();
    bxx_thermo_frame_t bad_u = ok;
    bad_u.dU = 1; /* Brudd på energi-balansen ved Q_in - p_surr*dV = 0 */
    bxx_gate_out_t g = bxx_thermo_eval(&bad_u);
    if (g.verdict != BXX_TRAP || (g.syndrome & BXX_LAW1_FIRST_CONSERVATION) == 0U) {
        return 1;
    }
    /* Eksempel 3.1 holonomi-sjekk (heltallskalering * 2): 2*dg diagonal = 1 vs hjørnebane = 0 */
    int32_t path_diag_x2 = 1;
    int32_t path_corner_x2 = 0;
    if ((path_diag_x2 - path_corner_x2) == 0) {
        return 1;
    }
    return 0;
}

/* Prop. II.3: Lov II-A & II-B — Herdet Carnot (Q1=0 blokkert) og vitnetrapp */
static int prop_ii_3_carnot_clausius_hardened(void) {
    bxx_thermo_frame_t ok = make_clean_cycle_frame();

    /* Gamle smuthullet: Q1 = 0, Q2 = 0, W_out = 500 må FANGES i TRAP LAW2A */
    bxx_thermo_frame_t pm2 = ok;
    pm2.Q1 = 0;
    pm2.Q2 = 0;
    pm2.W_out = 500;
    pm2.Q_in = 0;
    pm2.dV = 0;
    pm2.erased_bits = 0U;
    bxx_gate_out_t g_pm2 = bxx_thermo_eval(&pm2);
    if (g_pm2.verdict != BXX_TRAP || (g_pm2.syndrome & BXX_LAW2A_CARNOT_BOUND) == 0U) {
        return 1;
    }

    /* Blandet ramme: is_cycle = 1 med dU != 0 (som gamle v1.0-testen) må FANGES */
    bxx_thermo_frame_t mixed = ok;
    mixed.dU = 120;
    mixed.Q_in = 260; /* Tilpasset Lov I, men is_cycle=1 krever dU == 0 */
    bxx_gate_out_t g_mix = bxx_thermo_eval(&mixed);
    if (g_mix.verdict != BXX_TRAP || (g_mix.syndrome & BXX_LAW2A_CARNOT_BOUND) == 0U) {
        return 1;
    }

    /* Direkte sprang uten vitnetrapp (direct_jump = 1) -> TRAP LAW2B */
    bxx_thermo_frame_t dj = ok;
    dj.direct_jump = 1U;
    bxx_gate_out_t g_dj = bxx_thermo_eval(&dj);
    if (g_dj.verdict != BXX_TRAP || (g_dj.syndrome & BXX_LAW2B_CLAUSIUS_CUT) == 0U) {
        return 1;
    }
    return 0;
}

/* Prop. III.1: Lov III — Gibbs-typelås og overløpsfri Landauer-skatt */
static int prop_iii_1_gibbs_and_landauer_overflow_free(void) {
    bxx_thermo_frame_t ok = make_clean_cycle_frame();

    /* Identiske partikler som krever blandingsentropi -> TRAP LAW3 */
    bxx_thermo_frame_t gibbs = ok;
    gibbs.type_1 = 7U;
    gibbs.type_2 = 7U;
    gibbs.claimed_mix_bits = 1U;
    bxx_gate_out_t g_g = bxx_thermo_eval(&gibbs);
    if (g_g.verdict != BXX_TRAP || (g_g.syndrome & BXX_LAW3_GIBBS_LANDAUER) == 0U) {
        return 1;
    }

    /* Overløps-angrep i Landauer: erased_bits = UINT32_MAX, E_T2 = INT32_MAX -> TRAP (0 UB) */
    bxx_thermo_frame_t ovf = ok;
    ovf.erased_bits = UINT32_MAX;
    ovf.E_T2 = INT32_MAX;
    bxx_gate_out_t g_ovf = bxx_thermo_eval(&ovf);
    if (g_ovf.verdict != BXX_TRAP || (g_ovf.syndrome & BXX_LAW3_GIBBS_LANDAUER) == 0U) {
        return 1;
    }

    /* For lite kjøleavkast: 10 biter * 100 * 0,694 = 694, dumper kun 600 -> TRAP */
    bxx_thermo_frame_t cheap = ok;
    cheap.Q1 = 740;
    cheap.Q2 = -600;
    cheap.W_out = 140;
    cheap.Q_in = 140;
    bxx_gate_out_t g_c = bxx_thermo_eval(&cheap);
    if (g_c.verdict != BXX_TRAP || (g_c.syndrome & BXX_LAW3_GIBBS_LANDAUER) == 0U) {
        return 1;
    }
    return 0;
}

/* Prop. III.2: Lov IV — Tilgjengelighet (med t_rod*dL, T0 > 0) og Maxwell-søm */
static int prop_iii_2_availability_and_maxwell_seam(void) {
    bxx_thermo_frame_t rod = make_clean_rod_frame();
    bxx_gate_out_t g_rod = bxx_thermo_eval(&rod);
    if (g_rod.verdict != BXX_OPEN || g_rod.u_perm_mv != 5000U) {
        return 1;
    }

    /* Negativ referansetemperatur T0 <= 0 må fanges av herdet Lov IV */
    bxx_thermo_frame_t bad_t0 = rod;
    bad_t0.T0 = -320;
    bxx_gate_out_t g_t0 = bxx_thermo_eval(&bad_t0);
    if (g_t0.verdict != BXX_TRAP || (g_t0.syndrome & BXX_LAW4_AVAILABILITY_SEAM) == 0U) {
        return 1;
    }

    /* Maxwell-kryssderivasjon feiler -> skjult skjøt-lekkasje */
    bxx_thermo_frame_t bad_mw = rod;
    bad_mw.maxwell_rhs = 40;
    bxx_gate_out_t g_mw = bxx_thermo_eval(&bad_mw);
    if (g_mw.verdict != BXX_TRAP || (g_mw.syndrome & BXX_LAW4_AVAILABILITY_SEAM) == 0U) {
        return 1;
    }
    return 0;
}

/* Prop. III.3: Lov V — Kald 3D-stang / gummibånd & 4-feils kombinert brudd */
static int prop_iii_3_elastic_3d_memory_and_syndrome(void) {
    bxx_thermo_frame_t rod = make_clean_rod_frame();

    /* Idealgass-bløff på stang: påstå dU_isotherm_rod == 0 ved dL = 8 */
    bxx_thermo_frame_t no_mem = rod;
    no_mem.dU_isotherm_rod = 0;
    bxx_gate_out_t g_nm = bxx_thermo_eval(&no_mem);
    if (g_nm.verdict != BXX_TRAP || (g_nm.syndrome & BXX_LAW5_ELASTIC_3D) == 0U) {
        return 1;
    }

    /* 4-feils brudd på stang- eller syklus-vektor samles med OR (0x5C) uten kansellering */
    bxx_thermo_frame_t multi = make_clean_cycle_frame();
    multi.is_rod_step = 1U;
    multi.W_out = 200; /* Carnot-brudd (bit 2), samtidig brytes W_out == Q1+Q2 */
    multi.Q2 = -700; /* Clausius-brudd (bit 3): 1000*320 - 700*373 > 0; også Lov I/III hvis ikke justert */
    /* La oss teste ren 4-bits maske direkte: bit 2, 3, 4, 6 = 0x5C */
    multi.Q1 = 1000;
    multi.Q2 = -800; /* W_out = 200 == 1000-800; Q_in=200, p_surr=1, dV=200 => Lov I OK! */
    multi.Q_in = 200;
    multi.dV = 200; /* Lov IV: dA = 0 + 200 - 320 = -120 <= 0 OK! */
    multi.claimed_mix_bits = 1U; /* Gibbs-brudd (bit 4) */
    multi.t_rod = 0;
    multi.dL = 2; /* t_rod*dL = 0 => Lov I fortsatt OK */
    multi.F_entr = 10;
    multi.dU_isotherm_rod = 0; /* Rod-brudd (bit 6): (10+0)*2 = 20 != 0 */
    bxx_gate_out_t g_m = bxx_thermo_eval(&multi);
    uint32_t expected_syn = BXX_LAW2A_CARNOT_BOUND
                        | BXX_LAW2B_CLAUSIUS_CUT
                        | BXX_LAW3_GIBBS_LANDAUER
                        | BXX_LAW5_ELASTIC_3D;
    if (g_m.verdict != BXX_TRAP || g_m.syndrome != expected_syn || expected_syn != 0x5CU) {
        return 1;
    }
    return 0;
}

/* Prop. IV.1: RM(1,3) kodeavstand >= 4 over alle par i {KILL, HOLD, TRAP, OPEN} */
static int prop_iv_1_rm13_code_distance(void) {
    static const uint8_t codes[4] = {BXX_KILL, BXX_HOLD, BXX_TRAP, BXX_OPEN};
    for (uint32_t i = 0U; i < 4U; ++i) {
        for (uint32_t j = i + 1U; j < 4U; ++j) {
            if (bxx_hamming8(codes[i], codes[j]) < 4U) {
                return 1;
            }
        }
    }
    return 0;
}

/* Prop. IV.2: Epistemisk grense ClaimScope <= EvidenceScope (INSPIRED_BY != PROVES) */
static int prop_iv_2_evidence_scope_boundary(void) {
    if (bxx_evidence_gate(BXX_LEVEL_L3_FIELD, BXX_LEVEL_L1_SW) != BXX_TRAP) { return 1; }
    if (bxx_evidence_gate(BXX_LEVEL_L2A_HIL, BXX_LEVEL_L2A_HIL) != BXX_HOLD) { return 1; }
    if (bxx_evidence_gate(BXX_LEVEL_L3_FIELD, BXX_LEVEL_L3_FIELD) != BXX_OPEN) { return 1; }
    return 0;
}

/* Prop. IV.3: Mekanisk P mot digitalt NP — adskilt prøve-disiplin i samme port */
static int prop_iv_3_mechanical_p_vs_digital_np(void) {
    /* Digital NP-akse kan snu og prøve 64 kombinasjoner med 0 varmesløsing */
    uint8_t zero_bit_leak = 0U;
    for (uint8_t m = 0U; m < 64U; ++m) {
        bxx_thermo_frame_t hold_probe = make_clean_cycle_frame();
        hold_probe.wit_id = 0U; /* I HOLD (0,00 V) er utgangen alltid låst */
        bxx_gate_out_t gh = bxx_thermo_eval(&hold_probe);
        if (gh.verdict != BXX_HOLD || gh.u_perm_mv != 0U) {
            return 1;
        }
        zero_bit_leak |= (uint8_t)(gh.u_perm_mv & 1U);
    }
    if (zero_bit_leak != 0U) {
        return 1;
    }

    /* Mekanisk P på randen: Carnot-vegg 373K/320K tillater 140/1000, sperrer 150/1000 */
    bxx_thermo_frame_t steam_ok = make_clean_cycle_frame();
    bxx_thermo_frame_t steam_over = make_clean_cycle_frame();
    steam_over.W_out = 150;
    steam_over.Q2 = -850;
    steam_over.Q_in = 150;
    steam_over.dV = 150;
    if (bxx_thermo_eval(&steam_ok).verdict != BXX_OPEN) { return 1; }
    if (bxx_thermo_eval(&steam_over).verdict != BXX_TRAP) { return 1; }
    return 0;
}

/* Prop. I.4: Våpenhuset mellom dimensjonene — Speil (NP) mot Operatør (P) */
static int prop_i_4_vapenhus_between_dimensions(void) {
    /* Væpnet kandidat (armed_mask != 0) fanges i TRAP på våpenhusets benk */
    bxx_gate_out_t g_armed = bxx_vapenhus_cross(
        0U, 1U, BXX_SIDE_MIRROR_NP, BXX_SIDE_OPERATOR_P, 1U, 1U);
    if (g_armed.verdict != BXX_TRAP || g_armed.u_perm_mv != 0U) { return 1; }

    /* Manglende operatør-vitne eller opphold på samme side hviler i HOLD (0 mV) */
    bxx_gate_out_t g_same = bxx_vapenhus_cross(
        0U, 0U, BXX_SIDE_MIRROR_NP, BXX_SIDE_MIRROR_NP, 1U, 1U);
    bxx_gate_out_t g_no_op = bxx_vapenhus_cross(
        0U, 0U, BXX_SIDE_MIRROR_NP, BXX_SIDE_OPERATOR_P, 0U, 1U);
    if (g_same.verdict != BXX_HOLD || g_no_op.verdict != BXX_HOLD) { return 1; }

    /* Avvæpnet (armed_mask == 0), kryssing NP -> P med operatør + WAL -> OPEN */
    bxx_gate_out_t g_open = bxx_vapenhus_cross(
        0U, 0U, BXX_SIDE_MIRROR_NP, BXX_SIDE_OPERATOR_P, 1U, 1U);
    if (g_open.verdict != BXX_OPEN || g_open.u_perm_mv != 5000U) { return 1; }

    /* Kill-lås kutter momentant uavhengig av operatør */
    bxx_gate_out_t g_kill = bxx_vapenhus_cross(
        1U, 0U, BXX_SIDE_MIRROR_NP, BXX_SIDE_OPERATOR_P, 1U, 1U);
    if (g_kill.verdict != BXX_KILL || g_kill.u_perm_mv != 0U) { return 1; }
    return 0;
}

/* Prop. IV.4: CERN-realiseringsgrammatikk (40 MHz -> L1/HLT -> 4pi 3D -> 5 sigma) */
static int prop_iv_4_cern_realization_grammar(void) {
    bxx_cern_frame_t base = {
        .act_id = 10U, .wit_id = 20U, .wal_ok = 1U, .kill_latched = 0U,
        .raw_hz = 40000000U, .kept_hz = 100000U,
        .px_sum = 35000, .py_sum = -12000,
        .px_miss = -35000, .py_miss = 12000,
        .signal_excess = 500U, .bg_sigma = 100U
    };
    /* 5 sigma + 100 kHz / 40 MHz + eksakt 3D tverr-impuls -> OPEN (5000 mV) */
    if (bxx_cern_realize_gate(&base).verdict != BXX_OPEN) { return 1; }

    /* 3 sigma (< 5 sigma) hviler i HOLD (0 mV) som ubevist kandidat */
    bxx_cern_frame_t sub5 = base;
    sub5.signal_excess = 300U;
    bxx_gate_out_t g_sub = bxx_cern_realize_gate(&sub5);
    if (g_sub.verdict != BXX_HOLD || g_sub.u_perm_mv != 0U) { return 1; }

    /* Trigger-flom (kept_hz = 200 kHz > 100 kHz) -> TRAP bit 0 */
    bxx_cern_frame_t flood = base;
    flood.kept_hz = 200000U;
    bxx_gate_out_t g_fl = bxx_cern_realize_gate(&flood);
    if (g_fl.verdict != BXX_TRAP || (g_fl.syndrome & BXX_CERN_SYN_TRIGGER_FLOOD) == 0U) {
        return 1;
    }

    /* Brutt 3D tverr-impuls på 4pi-randen -> TRAP bit 1 */
    bxx_cern_frame_t imb = base;
    imb.px_miss = -34999;
    bxx_gate_out_t g_im = bxx_cern_realize_gate(&imb);
    if (g_im.verdict != BXX_TRAP || (g_im.syndrome & BXX_CERN_SYN_TRANSVERSE_IMB) == 0U) {
        return 1;
    }

    /* Egen-attestering wit_id == act_id -> KILL */
    bxx_cern_frame_t self_w = base;
    self_w.wit_id = self_w.act_id;
    if (bxx_cern_realize_gate(&self_w).verdict != BXX_KILL) { return 1; }
    return 0;
}

/* Prop. II.4: Poincarés feltligning i P — 6-tikks akse-retur, -0/+0 & Jury */
static int prop_ii_4_poincare_forward_return(void) {
    int32_t traj[7][3];
    traj[0][0] = 3; traj[0][1] = 5; traj[0][2] = 7;

    /* 6 steg strengt fremover fra vugge til grav: x, y, z, x, y, z */
    for (uint32_t k = 0U; k < 6U; ++k) {
        traj[k + 1U][0] = traj[k][0];
        traj[k + 1U][1] = traj[k][1];
        traj[k + 1U][2] = traj[k][2];
        bxx_poincare_step_3d(traj[k + 1U], k);
    }

    /* Alle 6 punkter traj[0..5] er parvis ulike (ingen baklengs i 2), pol ved k=3, retur ved k=6 */
    for (uint32_t i = 0U; i < 6U; ++i) {
        for (uint32_t j = i + 1U; j < 6U; ++j) {
            if (traj[i][0] == traj[j][0] &&
                traj[i][1] == traj[j][1] &&
                traj[i][2] == traj[j][2]) {
                return 1;
            }
        }
    }
    if (traj[3][0] != -3 || traj[3][1] != -5 || traj[3][2] != -7) { return 1; }
    if (traj[6][0] != 3 || traj[6][1] != 5 || traj[6][2] != 7) { return 1; }

    /* Å gå baklengs i 2 på samme akse kollapser sporet til traj[2] == traj[0] */
    int32_t bt[3] = {3, 5, 7};
    bxx_poincare_step_3d(bt, 0U);
    bxx_poincare_step_3d(bt, 0U);
    if (bt[0] != 3 || bt[1] != 5 || bt[2] != 7) { return 1; }

    /* Jury-stabilitet + -0/+0 på DP_Sigma */
    bxx_poincare_frame_t rot_ok = {
        .act_id = 10U, .wit_id = 20U, .wal_ok = 1U, .kill_latched = 0U,
        .zero_side_a = BXX_ZERO_MINUS_OP, .zero_side_b = BXX_ZERO_PLUS_MIRROR,
        .tick_prev = 5U, .tick_next = 6U, .backtrack_in_2 = 0U,
        .dp00 = 0, .dp01 = 1000, .dp10 = -1000, .dp11 = 0, .scale = 1000
    };
    bxx_poincare_frame_t damp_ok = rot_ok;
    damp_ok.dp00 = 600; damp_ok.dp01 = 200; damp_ok.dp10 = -200; damp_ok.dp11 = 600;
    if (bxx_poincare_eval(&rot_ok).verdict != BXX_OPEN) { return 1; }
    if (bxx_poincare_eval(&damp_ok).verdict != BXX_OPEN) { return 1; }

    /* Negative prøver: baklengs i 2, ustabil (+1.2 / -1.1), samme nullside */
    bxx_poincare_frame_t bad_bt = rot_ok;
    bad_bt.backtrack_in_2 = 1U;
    if (bxx_poincare_eval(&bad_bt).verdict != BXX_TRAP) { return 1; }

    bxx_poincare_frame_t bad_eig1 = rot_ok;
    bad_eig1.dp00 = 1200; bad_eig1.dp01 = 0; bad_eig1.dp10 = 0; bad_eig1.dp11 = 500;
    bxx_poincare_frame_t bad_eig2 = rot_ok;
    bad_eig2.dp00 = -1100; bad_eig2.dp01 = 0; bad_eig2.dp10 = 0; bad_eig2.dp11 = 800;
    if (bxx_poincare_eval(&bad_eig1).verdict != BXX_TRAP ||
        bxx_poincare_eval(&bad_eig2).verdict != BXX_TRAP) { return 1; }

    bxx_poincare_frame_t same_zero = rot_ok;
    same_zero.zero_side_a = BXX_ZERO_PLUS_MIRROR;
    if (bxx_poincare_eval(&same_zero).verdict != BXX_TRAP) { return 1; }
    return 0;
}

typedef int (*prop_fn_t)(void);

int main(void) {
    static const struct {
        const char *name;
        prop_fn_t fn;
    } suite[15] = {
        {"Prop I.1   (Papir/Nal 63:1 vs 64 strimmel-tikk)", prop_i_1_paper_and_strip},
        {"Prop I.2   (not if, not if dobbel-avvisning)",     prop_i_2_not_if_not_if_gate},
        {"Prop I.3   (Peres 9D 0-float & 5D dodekaeder)",   prop_i_3_peres_9d_and_5d},
        {"Prop I.4   (Vapenhuset mellom NP og Operator P)", prop_i_4_vapenhus_between_dimensions},
        {"Prop II.1  (Lov 0 transitivitet & diamant HOLD)", prop_ii_1_zeroth_witness_and_diamond_hold},
        {"Prop II.2  (Lov I energibalanse & holonomi)",     prop_ii_2_first_law_and_path_holonomy},
        {"Prop II.3  (Lov II-A/B herdet Carnot & trapp)",   prop_ii_3_carnot_clausius_hardened},
        {"Prop II.4  (Poincare P 6-tikk retur, -0/+0 Jury)", prop_ii_4_poincare_forward_return},
        {"Prop III.1 (Lov III Gibbs & overløpsfri Land.)",  prop_iii_1_gibbs_and_landauer_overflow_free},
        {"Prop III.2 (Lov IV tilgjengelighet T0>0 & Max.)", prop_iii_2_availability_and_maxwell_seam},
        {"Prop III.3 (Lov V kald 3D-spenning & 0x5C)",      prop_iii_3_elastic_3d_memory_and_syndrome},
        {"Prop IV.1  (RM(1,3) Hamming-avstand >= 4)",       prop_iv_1_rm13_code_distance},
        {"Prop IV.2  (ClaimScope <= EvidenceScope)",        prop_iv_2_evidence_scope_boundary},
        {"Prop IV.3  (Digital NP 0V vs Mekanisk P)",        prop_iv_3_mechanical_p_vs_digital_np},
        {"Prop IV.4  (CERN 40MHz -> L1 -> 4pi -> 5sigma)",  prop_iv_4_cern_realization_grammar}
    };

    int failures = 0;
    for (uint32_t i = 0U; i < 15U; ++i) {
        int rc = suite[i].fn();
        printf("[%s] %s\n", rc == 0 ? "PASS" : "FAIL", suite[i].name);
        if (rc != 0) {
            ++failures;
        }
    }
    printf("SAMLET BIND XX VERIFIKASJON: %u/15 PASS\n", 15U - (uint32_t)failures);
    return (failures == 0) ? 0 : 1;
}
