/* ============================================================================
 * BIND XX // PRAESENS NON GENERATUR, SED COGNOSCITUR
 * Undertittel: Tempus est Spatium in NP; Entropia est Causa Temporis ut Coordinatae
 * Knusktørr ISO C11-header: 0 float, 0 I/O, 0 divisjon i slusekjernen.
 * Forfatter: Marius Egerhei Torjusen (ORCID 0009-0006-0431-6637)
 * Dato: 19. desember 2026 (v1.0)
 * ============================================================================ */

#ifndef BIND_XX_PRAESENS_NON_GENERATUR_H
#define BIND_XX_PRAESENS_NON_GENERATUR_H

#include <stdint.h>

/* RM(1,3) porttilstander med Hamming-avstand d_H >= 4 */
enum {
    BXX_KILL = 0x00U, /* Fysisk frakobling / egen-vitne (0 mV) */
    BXX_HOLD = 0x3CU, /* Indre reversibelt rom M (0 mV) */
    BXX_TRAP = 0x5AU, /* Enveis karantene ved syndrom != 0 (0 mV) */
    BXX_OPEN = 0xA5U  /* Frigitt pådrag over dM (5000 mV) */
};

/* 7-bits syndromflagg for PNP-THERMO-7 (samles med OR, aldri XOR) */
enum {
    BXX_LAW0_TRANSITIVITY = (1U << 0U), /* Kap. 2.5: Vitnetransitivitet A~B~C */
    BXX_LAW1_FIRST_CONSERVATION = (1U << 1U), /* Kap. 3.2-3.5: dU == Q_in + W_mech */
    BXX_LAW2A_CARNOT_BOUND = (1U << 2U), /* Kap. 4.3 & 5.2: Kryssmultiplisert Carnot */
    BXX_LAW2B_CLAUSIUS_CUT = (1U << 3U), /* Kap. 5.5: Clausius & vitnetrapp */
    BXX_LAW3_GIBBS_LANDAUER = (1U << 4U), /* Kap. 5.6: Gibbs-typelås & Landauer */
    BXX_LAW4_AVAILABILITY_SEAM = (1U << 5U), /* Kap. 6.3-6.4: dA <= 0 & Maxwell */
    BXX_LAW5_ELASTIC_3D = (1U << 6U) /* Kap. 6.7: Kald 3D-spenning t*dL */
};

/* Evidensnivåer (INSPIRED_BY != IMPLEMENTS != PROVES) */
enum {
    BXX_LEVEL_L0_MATH = 0U,
    BXX_LEVEL_L1_SW = 1U,
    BXX_LEVEL_L1_5_RTL = 2U,
    BXX_LEVEL_L2A_HIL = 3U,
    BXX_LEVEL_L2B_SCOPE = 4U,
    BXX_LEVEL_L3_FIELD = 5U
};

typedef struct {
    uint32_t verdict;
    uint32_t u_perm_mv;
    uint32_t syndrome;
} bxx_gate_out_t;

typedef struct {
    uint32_t act_id;
    uint32_t wit_id;
    uint32_t wal_ok;
    uint32_t kill_latched;

    /* Lov 0: Tre fysiske eller uavhengige delsystemer A, B (vitne), C */
    int32_t T_A;
    int32_t T_B;
    int32_t T_C;

    /* Lov I: Eksakt energibalanse i heltallskvanter */
    int32_t dU;
    int32_t Q_in;
    int32_t p_surr;
    int32_t dV;
    int32_t t_rod;
    int32_t dL;
    int32_t mu;
    int32_t dN;

    /* Lov II-A & II-B: Lukket to-badsyklus (T1 >= T2 > 0) og vitnetrapp */
    uint32_t is_cycle;
    uint32_t direct_jump;
    uint32_t witness_steps;
    int32_t T1;
    int32_t T2;
    int32_t Q1;
    int32_t Q2;
    int32_t W_out;

    /* Lov III: Gibbs-typelås og Landauer-overskriving (E_T2 = k_B * T2) */
    uint32_t type_1;
    uint32_t type_2;
    uint32_t claimed_mix_bits;
    uint32_t erased_bits;
    int32_t E_T2;

    /* Lov IV: Tilgjengelighet (T0 > 0, p0) og Maxwell-søm */
    int32_t T0;
    int32_t p0;
    int32_t dS;
    int32_t maxwell_lhs;
    int32_t maxwell_rhs;

    /* Lov V: Kald 3D-stangkobling / gummibånd */
    uint32_t is_rod_step;
    int32_t dU_isotherm_rod;
    int32_t F_entr;
} bxx_thermo_frame_t;

/* Prop. I.1: Papir/Nål-eksperimentet (6 takter -> 63:1 kollaps vs 64 strimmel-tilstander) */
static inline uint8_t bxx_paper_hole_collapse(uint8_t mask6) {
    uint8_t six = (uint8_t)(mask6 & 0x3FU);
    return (six != 0U) ? 1U : 0U;
}

static inline uint8_t bxx_strip_history_id(uint8_t mask6) {
    return (uint8_t)(mask6 & 0x3FU);
}

/* Prop. I.2: "not if, not if" — dobbel-avvisningsport uten generativ fantasi */
static inline bxx_gate_out_t bxx_not_if_not_if_gate(
    uint32_t kill_mask,
    uint32_t veto_mask,
    uint32_t act_id,
    uint32_t wit_id,
    uint32_t wal_ok
) {
    if (kill_mask != 0U || (wit_id != 0U && wit_id == act_id)) {
        return (bxx_gate_out_t){BXX_KILL, 0U, kill_mask};
    }
    if (veto_mask != 0U) {
        return (bxx_gate_out_t){BXX_TRAP, 0U, veto_mask};
    }
    if (act_id == 0U || wit_id == 0U || wal_ok == 0U) {
        return (bxx_gate_out_t){BXX_HOLD, 0U, 0U};
    }
    return (bxx_gate_out_t){BXX_OPEN, 5000U, 0U};
}

/* Prop. I.3: Eksakt 9D Peres-metrikk G_9 = diag(1,1,1, 2,2,2,2,2,2) (0 float) */
static inline int64_t bxx_peres_9d_inner(const int32_t a[9], const int32_t b[9]) {
    int64_t sum = (int64_t)a[0] * (int64_t)b[0]
                + (int64_t)a[1] * (int64_t)b[1]
                + (int64_t)a[2] * (int64_t)b[2];
    for (uint32_t i = 3U; i < 9U; ++i) {
        sum += 2LL * (int64_t)a[i] * (int64_t)b[i];
    }
    return sum;
}

static inline int64_t bxx_peres_9d_dist2(const int32_t a[9], const int32_t b[9]) {
    int32_t diff[9];
    for (uint32_t i = 0U; i < 9U; ++i) {
        diff[i] = a[i] - b[i];
    }
    return bxx_peres_9d_inner(diff, diff);
}

/* Prop. I.3b: 5D dodekaeder-skranke (u.v)^2 = 1/5 => d_F^2 = 8/5 < 16/9 < 2 */
static inline int bxx_5d_dodecahedral_strict_gap(void) {
    /* Kryssmultiplisert: 8/5 < 16/9 < 2 <=> 72 < 80 < 90 */
    int64_t diam2_num = 8LL;
    int64_t diam2_den = 5LL;
    int64_t cover_num = 16LL;
    int64_t cover_den = 9LL;
    return (diam2_num * cover_den < cover_num * diam2_den)
        && (cover_num < 2LL * cover_den);
}

/* Liber II-IV: Herdet PNP-THERMO-7 sluseevaluator (0 float, 0 divisjon) */
static inline bxx_gate_out_t bxx_thermo_eval(const bxx_thermo_frame_t *f) {
    uint32_t syn = 0U;

    /* Prioritet 0: Fysisk kill_latched eller egen-attestering -> KILL (0x00) */
    if (f->kill_latched != 0U || (f->wit_id != 0U && f->wit_id == f->act_id)) {
        return (bxx_gate_out_t){BXX_KILL, 0U, syn};
    }

    /* Lov 0: Vitnetransitivitet A ~ B ~ C */
    if (f->T_A != f->T_B || f->T_B != f->T_C || f->T_A != f->T_C) {
        syn |= BXX_LAW0_TRANSITIVITY;
    }

    /* Lov I: dU == Q_in - p_surr*dV + t_rod*dL + mu*dN */
    {
        int64_t w_mech = -(int64_t)f->p_surr * (int64_t)f->dV
                         + (int64_t)f->t_rod * (int64_t)f->dL
                         + (int64_t)f->mu * (int64_t)f->dN;
        if ((int64_t)f->dU != (int64_t)f->Q_in + w_mech) {
            syn |= BXX_LAW1_FIRST_CONSERVATION;
        }
    }

    /* Lov II-A & II-B: Herdet Carnot-skranke, W_out == Q1+Q2 for alle Q1, og vitnetrapp */
    if (f->T1 <= 0 || f->T2 <= 0 || f->T2 > f->T1) {
        syn |= (BXX_LAW2A_CARNOT_BOUND | BXX_LAW2B_CLAUSIUS_CUT);
    } else if (f->is_cycle != 0U) {
        if (f->dU != 0 || (int64_t)f->W_out != ((int64_t)f->Q1 + (int64_t)f->Q2)) {
            syn |= BXX_LAW2A_CARNOT_BOUND;
        }
        if (f->W_out > 0) {
            if (f->Q1 <= 0) {
                syn |= BXX_LAW2A_CARNOT_BOUND;
            } else {
                int64_t lhs = (int64_t)f->W_out * (int64_t)f->T1;
                int64_t rhs = (int64_t)f->Q1 * (int64_t)(f->T1 - f->T2);
                if (lhs > rhs) {
                    syn |= BXX_LAW2A_CARNOT_BOUND;
                }
            }
        }
        if (((int64_t)f->Q1 * (int64_t)f->T2 + (int64_t)f->Q2 * (int64_t)f->T1) > 0) {
            syn |= BXX_LAW2B_CLAUSIUS_CUT;
        }
    }
    if (f->direct_jump != 0U || f->witness_steps == 0U) {
        syn |= BXX_LAW2B_CLAUSIUS_CUT;
    }

    /* Lov III: Gibbs-typelås & overløpsfri Landauer-sjekk (694/1000 > ln 2) */
    if (f->type_1 == f->type_2 && f->claimed_mix_bits != 0U) {
        syn |= BXX_LAW3_GIBBS_LANDAUER;
    }
    if (f->erased_bits > 0U) {
        if (f->E_T2 <= 0 || f->Q2 >= 0) {
            syn |= BXX_LAW3_GIBBS_LANDAUER;
        } else {
            uint64_t dumped = (uint64_t)(-(int64_t)f->Q2);
            uint64_t eb = (uint64_t)f->erased_bits;
            uint64_t et2 = (uint64_t)f->E_T2;
            if (eb > (UINT64_MAX / 694ULL)) {
                syn |= BXX_LAW3_GIBBS_LANDAUER;
            } else {
                uint64_t p1 = eb * 694ULL;
                if (p1 > (UINT64_MAX / et2) || dumped > (UINT64_MAX / 1000ULL)) {
                    syn |= BXX_LAW3_GIBBS_LANDAUER;
                } else if ((dumped * 1000ULL) < (p1 * et2)) {
                    syn |= BXX_LAW3_GIBBS_LANDAUER;
                }
            }
        }
    }

    /* Lov IV: Tilgjengelighet dA_eff <= 0 med T0 > 0, t_rod*dL, mu*dN & Maxwell-søm */
    if (f->T0 <= 0) {
        syn |= BXX_LAW4_AVAILABILITY_SEAM;
    } else {
        int64_t dA_eff = (int64_t)f->dU
                         + (int64_t)f->p0 * (int64_t)f->dV
                         - (int64_t)f->T0 * (int64_t)f->dS
                         - (int64_t)f->t_rod * (int64_t)f->dL
                         - (int64_t)f->mu * (int64_t)f->dN;
        if (dA_eff > 0 || f->maxwell_lhs != f->maxwell_rhs) {
            syn |= BXX_LAW4_AVAILABILITY_SEAM;
        }
    }

    /* Lov V: Kald 3D-stangkobling (innlåsningsvarme vs båret spenning t_rod * dL) */
    if (f->is_rod_step != 0U) {
        int64_t rod_rhs = ((int64_t)f->F_entr + (int64_t)f->t_rod) * (int64_t)f->dL;
        if ((int64_t)f->dU_isotherm_rod != rod_rhs) {
            syn |= BXX_LAW5_ELASTIC_3D;
        }
    }

    if (syn != 0U) {
        return (bxx_gate_out_t){BXX_TRAP, 0U, syn};
    }
    if (f->act_id == 0U || f->wit_id == 0U || f->wal_ok == 0U) {
        return (bxx_gate_out_t){BXX_HOLD, 0U, 0U};
    }
    return (bxx_gate_out_t){BXX_OPEN, 5000U, 0U};
}

/* Prop. I.4: Våpenhuset mellom dimensjonene (Speil B i NP mot Operatør A i P) */
enum {
    BXX_SIDE_MIRROR_NP = 1U,
    BXX_SIDE_OPERATOR_P = 2U
};

static inline bxx_gate_out_t bxx_vapenhus_cross(
    uint32_t kill_latched,
    uint32_t armed_mask,
    uint32_t side_src,
    uint32_t side_dst,
    uint32_t operator_l01_ok,
    uint32_t wal_ok
) {
    if (kill_latched != 0U || side_src == 0U || side_dst == 0U) {
        return (bxx_gate_out_t){BXX_KILL, 0U, kill_latched};
    }
    if (armed_mask != 0U) {
        return (bxx_gate_out_t){BXX_TRAP, 0U, armed_mask};
    }
    if (side_src == side_dst || operator_l01_ok == 0U || wal_ok == 0U) {
        return (bxx_gate_out_t){BXX_HOLD, 0U, 0U};
    }
    return (bxx_gate_out_t){BXX_OPEN, 5000U, 0U};
}

/* Prop. IV.1: Hamming-avstand på 8-bits RM(1,3)-tilstandskoder */
static inline uint32_t bxx_hamming8(uint8_t a, uint8_t b) {
    uint8_t x = (uint8_t)(a ^ b);
    uint32_t cnt = 0U;
    for (uint32_t i = 0U; i < 8U; ++i) {
        cnt += (uint32_t)((x >> i) & 1U);
    }
    return cnt;
}

/* Prop. IV.2: Epistemisk grensevakt (ClaimScope <= EvidenceScope) */
static inline uint32_t bxx_evidence_gate(uint8_t claim_level, uint8_t evidence_level) {
    if (claim_level > evidence_level) {
        return BXX_TRAP;
    }
    if (evidence_level < BXX_LEVEL_L2B_SCOPE) {
        return BXX_HOLD; /* Fysisk måling/felt hviler ærlig i HOLD til L2b/L3 */
    }
    return BXX_OPEN;
}

/* Prop. IV.4: CERN-realiseringsgrammatikk (40 MHz -> L1/HLT -> 4pi 3D -> 5 sigma) */
typedef struct {
    uint32_t act_id;
    uint32_t wit_id;
    uint32_t wal_ok;
    uint32_t kill_latched;
    uint32_t raw_hz;       /* F.eks. 40000000 Hz */
    uint32_t kept_hz;      /* Trigger: kept_hz * 400 <= raw_hz (<= 100 kHz ved 40 MHz) */
    int32_t px_sum;        /* 3D tverr-impuls sum i detektor (GeV*1000) */
    int32_t py_sum;
    int32_t px_miss;       /* Kausal fluks: px_sum + px_miss == 0 */
    int32_t py_miss;       /* py_sum + py_miss == 0 */
    uint32_t signal_excess;/* Heltalls signaloverskudd */
    uint32_t bg_sigma;     /* Bakgrunns-sigma (> 0), krever excess >= 5 * bg_sigma */
} bxx_cern_frame_t;

enum {
    BXX_CERN_SYN_TRIGGER_FLOOD = (1U << 0U),
    BXX_CERN_SYN_TRANSVERSE_IMB = (1U << 1U),
    BXX_CERN_SYN_ZERO_SIGMA = (1U << 2U)
};

static inline bxx_gate_out_t bxx_cern_realize_gate(const bxx_cern_frame_t *c) {
    uint32_t syn = 0U;
    if (c->kill_latched != 0U || (c->wit_id != 0U && c->wit_id == c->act_id)) {
        return (bxx_gate_out_t){BXX_KILL, 0U, syn};
    }
    if (c->raw_hz == 0U || c->kept_hz == 0U ||
        ((uint64_t)c->kept_hz * 400ULL > (uint64_t)c->raw_hz)) {
        syn |= BXX_CERN_SYN_TRIGGER_FLOOD;
    }
    if (((int64_t)c->px_sum + (int64_t)c->px_miss != 0LL) ||
        ((int64_t)c->py_sum + (int64_t)c->py_miss != 0LL)) {
        syn |= BXX_CERN_SYN_TRANSVERSE_IMB;
    }
    if (c->bg_sigma == 0U) {
        syn |= BXX_CERN_SYN_ZERO_SIGMA;
    }
    if (syn != 0U) {
        return (bxx_gate_out_t){BXX_TRAP, 0U, syn};
    }
    if ((uint64_t)c->signal_excess < 5ULL * (uint64_t)c->bg_sigma ||
        c->act_id == 0U || c->wit_id == 0U || c->wal_ok == 0U) {
        return (bxx_gate_out_t){BXX_HOLD, 0U, 0U};
    }
    return (bxx_gate_out_t){BXX_OPEN, 5000U, 0U};
}

/* Prop. II.4: Poincarés feltligning i P — -0/+0, 6-tikks akse-retur & Jury (0 float) */
enum {
    BXX_ZERO_MINUS_OP = -1,    /* -0: Operatørens subtraktive side (MEKANISK P) */
    BXX_ZERO_PLUS_MIRROR = 1   /* +0: Speilets generative side (DIGITALT NP) */
};

enum {
    BXX_PC_SYN_BACKTRACK2 = (1U << 0U),
    BXX_PC_SYN_UNSTABLE = (1U << 1U),
    BXX_PC_SYN_SAME_ZERO = (1U << 2U)
};

typedef struct {
    uint32_t act_id;
    uint32_t wit_id;
    uint32_t wal_ok;
    uint32_t kill_latched;
    int32_t zero_side_a;     /* BXX_ZERO_MINUS_OP (-1) mot BXX_ZERO_PLUS_MIRROR (+1) */
    int32_t zero_side_b;
    uint32_t tick_prev;      /* Monoton vugge-til-grav tikk k */
    uint32_t tick_next;
    uint32_t backtrack_in_2; /* 1 hvis systemet prøver å gå baklengs i 2 */
    int32_t dp00;            /* 2x2 skalert DP_Sigma-matrise (delt på scale > 0) */
    int32_t dp01;
    int32_t dp10;
    int32_t dp11;
    int32_t scale;
} bxx_poincare_frame_t;

/* Vender én isolert 3D-akse ved fremover-tikk k -> k+1 (fra vugge til grav) */
static inline void bxx_poincare_step_3d(int32_t v[3], uint32_t axis_idx) {
    uint32_t ax = axis_idx % 3U;
    v[ax] = -v[ax];
}

/* Eksakt heltalls Jury / Schur-Cohn-kriterium for rho(DP_Sigma / scale) <= 1 */
static inline int bxx_jury_stable_2x2(
    int32_t m00,
    int32_t m01,
    int32_t m10,
    int32_t m11,
    int32_t scale
) {
    if (scale <= 0) {
        return 0;
    }
    uint64_t su = (uint64_t)scale;
    uint64_t s2 = su * su;
    int64_t tr = (int64_t)m00 + (int64_t)m11;
    uint64_t abs_tr = (tr < 0) ? (uint64_t)(-(tr + 1)) + 1ULL : (uint64_t)tr;
    int64_t det = (int64_t)m00 * (int64_t)m11 - (int64_t)m01 * (int64_t)m10;
    uint64_t abs_det = (det < 0) ? (uint64_t)(-(det + 1)) + 1ULL : (uint64_t)det;
    if (abs_det > s2) {
        return 0;
    }
    uint64_t rhs = (det >= 0) ? (s2 + (uint64_t)det) : (s2 - abs_det);
    return ((abs_tr * su) <= rhs) ? 1 : 0;
}

static inline bxx_gate_out_t bxx_poincare_eval(const bxx_poincare_frame_t *p) {
    uint32_t syn = 0U;
    if (p->kill_latched != 0U || (p->wit_id != 0U && p->wit_id == p->act_id)) {
        return (bxx_gate_out_t){BXX_KILL, 0U, syn};
    }
    if (p->backtrack_in_2 != 0U || p->tick_next <= p->tick_prev) {
        syn |= BXX_PC_SYN_BACKTRACK2;
    }
    if (!bxx_jury_stable_2x2(p->dp00, p->dp01, p->dp10, p->dp11, p->scale)) {
        syn |= BXX_PC_SYN_UNSTABLE;
    }
    if ((int64_t)p->zero_side_a * (int64_t)p->zero_side_b >= 0) {
        syn |= BXX_PC_SYN_SAME_ZERO;
    }
    if (syn != 0U) {
        return (bxx_gate_out_t){BXX_TRAP, 0U, syn};
    }
    if (p->act_id == 0U || p->wit_id == 0U || p->wal_ok == 0U) {
        return (bxx_gate_out_t){BXX_HOLD, 0U, 0U};
    }
    return (bxx_gate_out_t){BXX_OPEN, 5000U, 0U};
}

#endif /* BIND_XX_PRAESENS_NON_GENERATUR_H */
