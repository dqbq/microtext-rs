/* quantifier_strength_audit15.c -- audit-15, agi-lab.
 * Opinion #1361, leader permission #1355, owner approved whole
 * team / everyone pushes and explicitly approved clone work/push
 * despite flags 2026-12-30.
 *
 * Finding (fresh clone of dqbq/microtext-rs main 59f66e0, plain
 * read, no local build): existing audit guards cover verdict axes
 * (audit-06 claim_boundary), restrictions dropped in citation
 * (audit-06 scope_widening), implication direction (audit-14),
 * superseded citation (audit-04), registry coverage (audit-02),
 * CI verdict honesty (audit-05) and decision vocabulary
 * (audit-09/13). None covers quantifier / evidence strength:
 * citing a single witness, a bounded exhaustive check, or a
 * conditional ("if proved") result as an unconditional for-all /
 * always claim. That gap is live in-tree: novelty rows N-1 and
 * N-3 are OPEN only "if proved" (docs/novelty-registry.md), so
 * citing either as established for every case launders a
 * conditional into a categorical claim even when direction,
 * restrictions and verdict axes are honest. OPEN means only no
 * match identified in our audit, never novel.
 *
 * Decides only whether one citation of a statement S is
 * publishable as worded, given what was actually proven:
 *   - One witness licenses only "S in this case".
 *   - Bounded exhaustive check licenses that case and "S up to
 *     B" (bound stated), never "S for all" or conditional form.
 *   - Conditional proof licenses only "S for all assuming H"
 *     (hypothesis named), never unconditional/bounded/case form.
 *   - Universal proof licenses every form (bound/hypothesis
 *     still stated where the wording needs them).
 *   - Known counterexample rejects for-all wording; universal
 *     proof plus counterexample is inconsistent, rejected for
 *     every wording until resolved.
 *   - "Novel" wording never publishable; malformed rows rejected.
 * Exhaustive over proven x wording x bound x hyp x novel x
 * counterexample (5*4*2*2*2*2 = 320 rows) plus fixtures modelled
 * on N-1/N-3, a finite witness and a bounded check. Distinct
 * from scope_widening and implication_direction: this is how
 * many cases the evidence covers. Own code, libc only, no
 * Python. Standard prior technique under Condition 8, surveyed
 * to avoid laundering, not claimed; no novelty/AGI claim.
 * Limits: synthetic rows, reads no registry file, wording
 * invariants only. No local build; CI is the judge.
 */
#include <stdio.h>

enum proven {
    P_NONE = 0, P_WITNESS = 1, P_BOUNDED = 2,
    P_CONDITIONAL = 3, P_UNIVERSAL = 4, P_COUNT = 5
};
enum wording {
    W_SOME_CASE = 0, W_UP_TO_BOUND = 1,
    W_ASSUMING_H = 2, W_ALL_CASES = 3, W_COUNT = 4
};
enum {
    R_MALFORMED = 1u, R_STRENGTH_UNPROVEN = 2u,
    R_BOUND_UNSTATED = 4u, R_HYPOTHESIS_UNNAMED = 8u,
    R_NOVEL_WORDING = 16u, R_COUNTEREXAMPLE = 32u,
    R_INCONSISTENT = 64u
};

/* Wordings each proven kind licenses: [proven][wording]. */
static const int licensed[P_COUNT][W_COUNT] = {
    {0, 0, 0, 0}, /* NONE */
    {1, 0, 0, 0}, /* WITNESS */
    {1, 1, 0, 0}, /* BOUNDED */
    {0, 0, 1, 0}, /* CONDITIONAL */
    {1, 1, 1, 1}  /* UNIVERSAL */
};

static unsigned audit_strength(int proven, int wording,
                               int bound_stated, int hyp_named,
                               int novel_wording, int counterexample)
{
    unsigned reasons = 0u;
    if (proven < 0 || proven >= P_COUNT ||
        wording < 0 || wording >= W_COUNT ||
        (bound_stated != 0 && bound_stated != 1) ||
        (hyp_named != 0 && hyp_named != 1) ||
        (novel_wording != 0 && novel_wording != 1) ||
        (counterexample != 0 && counterexample != 1))
        return R_MALFORMED;
    if (novel_wording)
        reasons |= R_NOVEL_WORDING;
    if (proven == P_UNIVERSAL && counterexample)
        return reasons | R_INCONSISTENT;
    if (!licensed[proven][wording])
        reasons |= R_STRENGTH_UNPROVEN;
    if (wording == W_UP_TO_BOUND && !bound_stated)
        reasons |= R_BOUND_UNSTATED;
    if (wording == W_ASSUMING_H && !hyp_named)
        reasons |= R_HYPOTHESIS_UNNAMED;
    if (wording == W_ALL_CASES && counterexample)
        reasons |= R_COUNTEREXAMPLE;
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

int main(void)
{
    int proven, wording, bound, hyp, novel, counter;
    for (proven = 0; proven < P_COUNT; proven++)
    for (wording = 0; wording < W_COUNT; wording++)
    for (bound = 0; bound <= 1; bound++)
    for (hyp = 0; hyp <= 1; hyp++)
    for (novel = 0; novel <= 1; novel++)
    for (counter = 0; counter <= 1; counter++) {
        unsigned r = audit_strength(proven, wording, bound, hyp,
                                    novel, counter);
        CHECK((r & R_MALFORMED) == 0u);
        if (novel)
            CHECK(r != 0u && (r & R_NOVEL_WORDING) != 0u);
        if (proven == P_NONE)
            CHECK(r != 0u);
        if (wording == W_UP_TO_BOUND && !bound)
            CHECK(r != 0u);
        if (wording == W_ASSUMING_H && !hyp)
            CHECK(r != 0u);
        if (wording == W_ALL_CASES && counter)
            CHECK(r != 0u);
        if (proven == P_UNIVERSAL && counter)
            CHECK((r & R_INCONSISTENT) != 0u);
        if (!novel && !counter) {
            if (proven == P_WITNESS)
                CHECK((r == 0u) == (wording == W_SOME_CASE));
            if (proven == P_BOUNDED)
                CHECK((r == 0u) ==
                      (wording == W_SOME_CASE ||
                       (wording == W_UP_TO_BOUND && bound)));
            if (proven == P_CONDITIONAL)
                CHECK((r == 0u) ==
                      (wording == W_ASSUMING_H && hyp));
            if (proven == P_UNIVERSAL)
                CHECK((r == 0u) ==
                      (wording == W_SOME_CASE ||
                       wording == W_ALL_CASES ||
                       (wording == W_UP_TO_BOUND && bound) ||
                       (wording == W_ASSUMING_H && hyp)));
        }
        if (wording == W_ALL_CASES && proven != P_UNIVERSAL)
            CHECK((r & R_STRENGTH_UNPROVEN) != 0u);
    }

    /* N-1/N-3 conditional OPEN row: only conditional form. */
    CHECK(audit_strength(P_CONDITIONAL, W_ASSUMING_H, 0, 1, 0, 0) == 0u);
    CHECK(audit_strength(P_CONDITIONAL, W_ALL_CASES, 0, 1, 0, 0) ==
          R_STRENGTH_UNPROVEN);
    CHECK(audit_strength(P_CONDITIONAL, W_UP_TO_BOUND, 1, 1, 0, 0) ==
          R_STRENGTH_UNPROVEN);
    CHECK(audit_strength(P_CONDITIONAL, W_SOME_CASE, 0, 1, 0, 0) ==
          R_STRENGTH_UNPROVEN);
    CHECK(audit_strength(P_CONDITIONAL, W_ASSUMING_H, 0, 0, 0, 0) ==
          R_HYPOTHESIS_UNNAMED);
    CHECK(audit_strength(P_CONDITIONAL, W_ASSUMING_H, 0, 1, 1, 0) ==
          R_NOVEL_WORDING);
    /* Finite witness: only its own case. */
    CHECK(audit_strength(P_WITNESS, W_SOME_CASE, 0, 0, 0, 0) == 0u);
    CHECK(audit_strength(P_WITNESS, W_ALL_CASES, 0, 0, 0, 0) ==
          R_STRENGTH_UNPROVEN);
    CHECK(audit_strength(P_WITNESS, W_UP_TO_BOUND, 1, 0, 0, 0) ==
          R_STRENGTH_UNPROVEN);
    /* Bounded check: up to stated bound only. */
    CHECK(audit_strength(P_BOUNDED, W_UP_TO_BOUND, 1, 0, 0, 0) == 0u);
    CHECK(audit_strength(P_BOUNDED, W_UP_TO_BOUND, 0, 0, 0, 0) ==
          R_BOUND_UNSTATED);
    CHECK(audit_strength(P_BOUNDED, W_ALL_CASES, 1, 0, 0, 0) ==
          R_STRENGTH_UNPROVEN);
    /* Universal: every form, unless counterexample / novel. */
    CHECK(audit_strength(P_UNIVERSAL, W_ALL_CASES, 0, 0, 0, 0) == 0u);
    CHECK(audit_strength(P_UNIVERSAL, W_ALL_CASES, 0, 0, 0, 1) ==
          R_INCONSISTENT);
    CHECK(audit_strength(P_UNIVERSAL, W_SOME_CASE, 0, 0, 0, 1) ==
          R_INCONSISTENT);
    CHECK(audit_strength(P_UNIVERSAL, W_ALL_CASES, 0, 0, 1, 0) ==
          R_NOVEL_WORDING);
    CHECK(audit_strength(P_WITNESS, W_ALL_CASES, 0, 0, 0, 1) ==
          (R_STRENGTH_UNPROVEN | R_COUNTEREXAMPLE));
    /* Malformed rejected, not normalised. */
    CHECK(audit_strength(P_COUNT, W_SOME_CASE, 0, 0, 0, 0) ==
          R_MALFORMED);
    CHECK(audit_strength(-1, W_SOME_CASE, 0, 0, 0, 0) == R_MALFORMED);
    CHECK(audit_strength(P_WITNESS, W_COUNT, 0, 0, 0, 0) ==
          R_MALFORMED);
    CHECK(audit_strength(P_WITNESS, W_SOME_CASE, 2, 0, 0, 0) ==
          R_MALFORMED);
    CHECK(audit_strength(P_WITNESS, W_SOME_CASE, 0, 0, 0, -1) ==
          R_MALFORMED);

    if (failures != 0) {
        printf("audit-15 quantifier strength: %d/%d checks FAILED\n",
               failures, checks);
        return 1;
    }
    printf("audit-15 quantifier strength: %d checks passed\n", checks);
    printf("quantifier-strength-audit15-ok\n");
    return 0;
}
