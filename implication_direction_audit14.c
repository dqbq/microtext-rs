/* implication_direction_audit14.c -- audit-14, agi-lab.
 * Opinion #1333, leader permission #1325, owner last #328,
 * owner approved whole team / everyone pushes and explicitly
 * approved clone work/push despite flags 2026-12-30.
 *
 * Finding (fresh clone of dqbq/microtext-rs main 1063054,
 * plain read, no local build): existing audit guards cover
 * claim wording axes (audit-06 claim_boundary), restriction
 * dropping in citation (audit-06 scope_widening), superseded
 * citation (audit-04), registry coverage (audit-02), CI
 * verdict honesty (audit-05), literature-decision vocabulary
 * (audit-09, applied in place by audit-13). None covers
 * implication direction: citing a one-way result A=>B as its
 * converse B=>A or inverse ~A=>~B, swapping necessary and
 * sufficient, or claiming iff / characterisation from one
 * direction only. Direction is load-bearing in-tree: many
 * boundary results are explicitly one-way, e.g. blind implies
 * eventually constant while the converse fails by a finite-head
 * witness (Theorem01BlindEventualBoundary), and strict increase
 * forces a growth bound without being surjective
 * (Theorem15MonotoneGrowthBoundary). A citation that reverses
 * such a result is false even when validity/novelty/advantage
 * axes and carried restrictions are all honest.
 *
 * This checker decides only whether one citation is publishable
 * as worded, given which directions were actually proven:
 *   - Forward forms require only A=>B: "A implies B",
 *     contrapositive "~B implies ~A", "A only if B",
 *     "B is necessary for A", "A is sufficient for B".
 *   - Reverse forms require only B=>A: converse "B implies A",
 *     inverse "~A implies ~B", "A if B",
 *     "B is sufficient for A", "A is necessary for B".
 *   - Iff / characterisation ("exactly when") requires both
 *     directions proven; one direction never upgrades to iff.
 *   - "Novel" wording is never publishable: OPEN means only
 *     no match identified in our audit, not novel.
 *   - Unknown proven-direction bits, out-of-range wording, and
 *     non-boolean flags are malformed, never normalised.
 *
 * Checked exhaustively over proven mask x wording x novel flag
 * (4*12*2 = 96 rows) plus fixtures modelled on the one-way
 * blind/eventually-constant boundary and on a genuine iff.
 * Distinct from claim_boundary (verdict axes on one row) and
 * scope_widening (restrictions carried vs proven; this is
 * direction of the implication itself). Own code from scratch,
 * libc only, no Python. Implication-direction auditing is
 * standard prior technique under Condition 8, surveyed to
 * avoid laundering, not claimed; no novelty/AGI claim.
 * Limits: synthetic rows, reads no registry file, proves
 * wording invariants only -- not that any real row's proven
 * directions are recorded correctly. No local build; CI is
 * the judge.
 */
#include <stdio.h>

enum { /* proven-direction bits */
    P_FORWARD = 1u, /* A => B proven */
    P_REVERSE = 2u, /* B => A proven */
    P_KNOWN = 0x3u
};

enum wording {
    W_FORWARD = 0,          /* A implies B */
    W_CONVERSE = 1,         /* B implies A */
    W_CONTRAPOSITIVE = 2,   /* not B implies not A */
    W_INVERSE = 3,          /* not A implies not B */
    W_A_ONLY_IF_B = 4,      /* A only if B */
    W_A_IF_B = 5,           /* A if B */
    W_B_NECESSARY_FOR_A = 6,
    W_B_SUFFICIENT_FOR_A = 7,
    W_A_NECESSARY_FOR_B = 8,
    W_A_SUFFICIENT_FOR_B = 9,
    W_IFF = 10,             /* A if and only if B */
    W_CHARACTERISATION = 11,/* A exactly when B */
    W_COUNT = 12
};

enum { /* rejection reasons */
    R_MALFORMED = 1u,
    R_DIRECTION_UNPROVEN = 2u,
    R_NOVEL_WORDING = 4u
};

/* Directions each wording asserts; indexed by enum wording. */
static const unsigned required[W_COUNT] = {
    P_FORWARD,              /* W_FORWARD */
    P_REVERSE,              /* W_CONVERSE */
    P_FORWARD,              /* W_CONTRAPOSITIVE: same as forward */
    P_REVERSE,              /* W_INVERSE: same as converse */
    P_FORWARD,              /* W_A_ONLY_IF_B */
    P_REVERSE,              /* W_A_IF_B */
    P_FORWARD,              /* W_B_NECESSARY_FOR_A */
    P_REVERSE,              /* W_B_SUFFICIENT_FOR_A */
    P_REVERSE,              /* W_A_NECESSARY_FOR_B */
    P_FORWARD,              /* W_A_SUFFICIENT_FOR_B */
    P_FORWARD | P_REVERSE,  /* W_IFF */
    P_FORWARD | P_REVERSE   /* W_CHARACTERISATION */
};

/* 0 = publishable as worded; otherwise a mask of R_* reasons. */
static unsigned audit_direction(unsigned proven, int wording,
                                int novel_wording)
{
    unsigned reasons = 0u;
    if ((proven & ~P_KNOWN) != 0u ||
        wording < 0 || wording >= W_COUNT ||
        (novel_wording != 0 && novel_wording != 1))
        return R_MALFORMED;
    if ((required[wording] & ~proven) != 0u)
        reasons |= R_DIRECTION_UNPROVEN;
    if (novel_wording)
        reasons |= R_NOVEL_WORDING; /* OPEN is not novel, ever */
    return reasons;
}

static int checks = 0;
static int failures = 0;
#define CHECK(cond) do { \
    checks++; \
    if (!(cond)) { \
        failures++; \
        printf("FAIL line %d: %s\n", __LINE__, #cond); \
    } \
} while (0)

/* Independent restatement for the exhaustive checks: which
 * wordings a single proven direction licenses on its own. */
static int licensed_by_forward_alone(int wording)
{
    return wording == W_FORWARD ||
           wording == W_CONTRAPOSITIVE ||
           wording == W_A_ONLY_IF_B ||
           wording == W_B_NECESSARY_FOR_A ||
           wording == W_A_SUFFICIENT_FOR_B;
}

static int licensed_by_reverse_alone(int wording)
{
    return wording == W_CONVERSE ||
           wording == W_INVERSE ||
           wording == W_A_IF_B ||
           wording == W_B_SUFFICIENT_FOR_A ||
           wording == W_A_NECESSARY_FOR_B;
}

int main(void)
{
    unsigned proven;
    int wording, novel;

    /* Exhaustive: every proven mask x wording x novel flag. */
    for (proven = 0u; proven <= P_KNOWN; proven++)
    for (wording = 0; wording < W_COUNT; wording++)
    for (novel = 0; novel <= 1; novel++) {
        unsigned r = audit_direction(proven, wording, novel);
        CHECK((r & R_MALFORMED) == 0u);
        if (novel)
            CHECK(r != 0u && (r & R_NOVEL_WORDING) != 0u);
        if (proven == 0u)
            CHECK(r != 0u); /* nothing proven, nothing cited */
        if (proven == P_FORWARD && !novel)
            CHECK((r == 0u) == licensed_by_forward_alone(wording));
        if (proven == P_REVERSE && !novel)
            CHECK((r == 0u) == licensed_by_reverse_alone(wording));
        if (proven == (P_FORWARD | P_REVERSE) && !novel)
            CHECK(r == 0u); /* genuine iff licenses every form */
        /* Iff/characterisation never publish on one direction. */
        if ((wording == W_IFF || wording == W_CHARACTERISATION) &&
            proven != (P_FORWARD | P_REVERSE))
            CHECK((r & R_DIRECTION_UNPROVEN) != 0u);
        /* Contrapositive tracks forward, inverse tracks converse:
         * negation alone never flips what must be proven. */
        if (wording == W_CONTRAPOSITIVE)
            CHECK(r == audit_direction(proven, W_FORWARD, novel));
        if (wording == W_INVERSE)
            CHECK(r == audit_direction(proven, W_CONVERSE, novel));
    }

    /* Fixture: blind => eventually constant, converse fails.
     * Forward forms publish; every reversed or iff form is
     * rejected as direction-unproven, however it is phrased. */
    CHECK(audit_direction(P_FORWARD, W_FORWARD, 0) == 0u);
    CHECK(audit_direction(P_FORWARD, W_CONTRAPOSITIVE, 0) == 0u);
    CHECK(audit_direction(P_FORWARD, W_A_ONLY_IF_B, 0) == 0u);
    CHECK(audit_direction(P_FORWARD, W_B_NECESSARY_FOR_A, 0) == 0u);
    CHECK(audit_direction(P_FORWARD, W_A_SUFFICIENT_FOR_B, 0) == 0u);
    CHECK(audit_direction(P_FORWARD, W_CONVERSE, 0) ==
          R_DIRECTION_UNPROVEN);
    CHECK(audit_direction(P_FORWARD, W_INVERSE, 0) ==
          R_DIRECTION_UNPROVEN);
    CHECK(audit_direction(P_FORWARD, W_A_IF_B, 0) ==
          R_DIRECTION_UNPROVEN);
    CHECK(audit_direction(P_FORWARD, W_B_SUFFICIENT_FOR_A, 0) ==
          R_DIRECTION_UNPROVEN);
    CHECK(audit_direction(P_FORWARD, W_A_NECESSARY_FOR_B, 0) ==
          R_DIRECTION_UNPROVEN);
    CHECK(audit_direction(P_FORWARD, W_IFF, 0) ==
          R_DIRECTION_UNPROVEN);
    CHECK(audit_direction(P_FORWARD, W_CHARACTERISATION, 0) ==
          R_DIRECTION_UNPROVEN);

    /* Fixture: reverse-only proof licenses exactly the mirror
     * set; necessary/sufficient swap with the direction. */
    CHECK(audit_direction(P_REVERSE, W_CONVERSE, 0) == 0u);
    CHECK(audit_direction(P_REVERSE, W_A_NECESSARY_FOR_B, 0) == 0u);
    CHECK(audit_direction(P_REVERSE, W_FORWARD, 0) ==
          R_DIRECTION_UNPROVEN);
    CHECK(audit_direction(P_REVERSE, W_B_NECESSARY_FOR_A, 0) ==
          R_DIRECTION_UNPROVEN);

    /* Fixture: both directions proven -- iff publishes, but
     * novel wording still never does. */
    CHECK(audit_direction(P_FORWARD | P_REVERSE, W_IFF, 0) == 0u);
    CHECK(audit_direction(P_FORWARD | P_REVERSE,
                          W_CHARACTERISATION, 0) == 0u);
    CHECK(audit_direction(P_FORWARD | P_REVERSE, W_IFF, 1) ==
          R_NOVEL_WORDING);

    /* Malformed rows are rejected, not normalised. */
    CHECK(audit_direction(0x4u, W_FORWARD, 0) == R_MALFORMED);
    CHECK(audit_direction(P_FORWARD, W_COUNT, 0) == R_MALFORMED);
    CHECK(audit_direction(P_FORWARD, -1, 0) == R_MALFORMED);
    CHECK(audit_direction(P_FORWARD, W_FORWARD, 2) == R_MALFORMED);

    if (failures != 0) {
        printf("audit-14 implication direction: %d/%d checks FAILED\n",
               failures, checks);
        return 1;
    }
    printf("audit-14 implication direction: %d checks passed\n", checks);
    printf("implication-direction-audit14-ok\n");
    return 0;
}
