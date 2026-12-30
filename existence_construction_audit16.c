/* existence_construction_audit16.c -- audit-16, agi-lab.
 * Opinion #1392, leader permission #1388, owner approved whole
 * team / everyone pushes and explicitly approved clone work/push
 * despite flags 2026-12-30.
 *
 * Finding (fresh clone of dqbq/microtext-rs main 868bdd9, plain
 * read, no local build): existing audit guards cover verdict axes
 * (audit-06 claim_boundary), restrictions dropped in citation
 * (audit-06 scope_widening), implication direction (audit-14),
 * quantifier / evidence strength (audit-15), superseded citation
 * (audit-04), registry coverage (audit-02), CI verdict honesty
 * (audit-05) and decision vocabulary (audit-09/13). None covers
 * existence-versus-construction laundering: a nonconstructive
 * existence proof (or existence plus uniqueness) cited as "we
 * can compute / find it", a semi-decision procedure that only
 * confirms yes-instances cited as decidable, or a terminating
 * procedure with no proven bound cited as efficient. That gap
 * is live in-tree: recent boundary slices prove fixed points
 * exist (theorem-16/19) without giving a procedure that finds
 * one in general, so citing either as a construction overclaims
 * even when quantifier strength and direction are honest.
 * OPEN means only no match identified in our audit, never novel.
 *
 * Decides only whether one citation is publishable as worded,
 * given the strongest evidence actually in hand:
 *   - Existence licenses only "exists"; existence + uniqueness
 *     adds "unique", still no construction, decision or speed.
 *   - A verified explicit construction licenses "exists" and
 *     "can construct (that object)", not uniqueness/decidable/
 *     efficient.
 *   - A semi-decision procedure licenses only "confirms yes
 *     instances" (it may not halt on no-instances).
 *   - A terminating algorithm licenses exists / construct /
 *     confirms-yes / decidable, never efficient.
 *   - An algorithm with a proven bound adds "efficient" only
 *     when the bound is stated in the wording.
 *   - "Novel" wording never publishable; malformed rows rejected.
 * Exhaustive over evidence x wording x bound x novel
 * (7*6*2*2 = 168 rows) plus fixtures modelled on a fixed-point
 * existence proof, a unique fixed point, an explicit witness, a
 * semi-decision procedure and bounded/unbounded algorithms.
 * Distinct from audit-15 (how many cases evidence covers) and
 * audit-14 (which direction an implication runs): this is
 * whether the evidence hands over an object or procedure at
 * all. Own code, libc only, no Python. Standard prior technique
 * under Condition 8, surveyed to avoid laundering, not claimed;
 * no novelty/AGI claim. Limits: synthetic rows, reads no
 * registry file, one strongest-evidence kind per row (separate
 * uniqueness/bound proofs must be folded in by the caller),
 * wording invariants only. No local build; CI is the judge.
 */
#include <stdio.h>

enum evidence {
    E_NONE = 0, E_EXISTENCE = 1, E_EXIST_UNIQUE = 2,
    E_CONSTRUCTION = 3, E_SEMI_DECISION = 4,
    E_ALGORITHM = 5, E_ALGORITHM_BOUNDED = 6, E_COUNT = 7
};
enum wording {
    W_EXISTS = 0, W_UNIQUE = 1, W_CONSTRUCT = 2,
    W_CONFIRMS_YES = 3, W_DECIDABLE = 4, W_EFFICIENT = 5,
    W_COUNT = 6
};
enum {
    R_MALFORMED = 1u, R_NOT_LICENSED = 2u,
    R_BOUND_UNSTATED = 4u, R_NOVEL_WORDING = 16u
};

/* Wordings each evidence kind licenses: [evidence][wording]. */
static const int licensed[E_COUNT][W_COUNT] = {
    {0, 0, 0, 0, 0, 0}, /* NONE */
    {1, 0, 0, 0, 0, 0}, /* EXISTENCE */
    {1, 1, 0, 0, 0, 0}, /* EXIST_UNIQUE */
    {1, 0, 1, 0, 0, 0}, /* CONSTRUCTION */
    {0, 0, 0, 1, 0, 0}, /* SEMI_DECISION */
    {1, 0, 1, 1, 1, 0}, /* ALGORITHM */
    {1, 0, 1, 1, 1, 1}  /* ALGORITHM_BOUNDED */
};

static unsigned audit_construction(int evidence, int wording,
                                   int bound_stated,
                                   int novel_wording)
{
    unsigned reasons = 0u;
    if (evidence < 0 || evidence >= E_COUNT ||
        wording < 0 || wording >= W_COUNT ||
        (bound_stated != 0 && bound_stated != 1) ||
        (novel_wording != 0 && novel_wording != 1))
        return R_MALFORMED;
    if (novel_wording)
        reasons |= R_NOVEL_WORDING;
    if (!licensed[evidence][wording])
        reasons |= R_NOT_LICENSED;
    if (wording == W_EFFICIENT && !bound_stated)
        reasons |= R_BOUND_UNSTATED;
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
    int evidence, wording, bound, novel;
    for (evidence = 0; evidence < E_COUNT; evidence++)
    for (wording = 0; wording < W_COUNT; wording++)
    for (bound = 0; bound <= 1; bound++)
    for (novel = 0; novel <= 1; novel++) {
        unsigned r = audit_construction(evidence, wording,
                                        bound, novel);
        CHECK((r & R_MALFORMED) == 0u);
        if (novel)
            CHECK(r != 0u && (r & R_NOVEL_WORDING) != 0u);
        if (evidence == E_NONE)
            CHECK(r != 0u);
        if (wording == W_EFFICIENT && !bound)
            CHECK((r & R_BOUND_UNSTATED) != 0u);
        if (!novel)
            CHECK((r == 0u) ==
                  (licensed[evidence][wording] &&
                   (wording != W_EFFICIENT || bound)));
        /* Existence, however strong, is never a procedure. */
        if (evidence == E_EXISTENCE ||
            evidence == E_EXIST_UNIQUE)
            CHECK(wording == W_EXISTS ||
                  (evidence == E_EXIST_UNIQUE &&
                   wording == W_UNIQUE) || r != 0u);
        /* Semi-decision never decides; unbounded never efficient. */
        if (evidence == E_SEMI_DECISION &&
            wording == W_DECIDABLE)
            CHECK((r & R_NOT_LICENSED) != 0u);
        if (evidence == E_ALGORITHM && wording == W_EFFICIENT)
            CHECK((r & R_NOT_LICENSED) != 0u);
        /* Uniqueness is its own proof, never a side effect. */
        if (wording == W_UNIQUE &&
            evidence != E_EXIST_UNIQUE)
            CHECK((r & R_NOT_LICENSED) != 0u);
    }

    /* Fixed point exists: existence only, no finder. */
    CHECK(audit_construction(E_EXISTENCE, W_EXISTS, 0, 0) == 0u);
    CHECK(audit_construction(E_EXISTENCE, W_CONSTRUCT, 0, 0) ==
          R_NOT_LICENSED);
    CHECK(audit_construction(E_EXISTENCE, W_UNIQUE, 0, 0) ==
          R_NOT_LICENSED);
    CHECK(audit_construction(E_EXISTENCE, W_DECIDABLE, 0, 0) ==
          R_NOT_LICENSED);
    /* Unique fixed point: still no algorithm. */
    CHECK(audit_construction(E_EXIST_UNIQUE, W_UNIQUE, 0, 0) == 0u);
    CHECK(audit_construction(E_EXIST_UNIQUE, W_CONSTRUCT, 0, 0) ==
          R_NOT_LICENSED);
    CHECK(audit_construction(E_EXIST_UNIQUE, W_EFFICIENT, 1, 0) ==
          R_NOT_LICENSED);
    /* Explicit verified construction: that object only. */
    CHECK(audit_construction(E_CONSTRUCTION, W_CONSTRUCT, 0, 0) ==
          0u);
    CHECK(audit_construction(E_CONSTRUCTION, W_EXISTS, 0, 0) == 0u);
    CHECK(audit_construction(E_CONSTRUCTION, W_DECIDABLE, 0, 0) ==
          R_NOT_LICENSED);
    CHECK(audit_construction(E_CONSTRUCTION, W_UNIQUE, 0, 0) ==
          R_NOT_LICENSED);
    /* Semi-decision confirms yes, decides nothing. */
    CHECK(audit_construction(E_SEMI_DECISION, W_CONFIRMS_YES,
                             0, 0) == 0u);
    CHECK(audit_construction(E_SEMI_DECISION, W_DECIDABLE, 0, 0) ==
          R_NOT_LICENSED);
    CHECK(audit_construction(E_SEMI_DECISION, W_CONSTRUCT, 0, 0) ==
          R_NOT_LICENSED);
    /* Algorithm without a bound: decidable, never efficient. */
    CHECK(audit_construction(E_ALGORITHM, W_DECIDABLE, 0, 0) == 0u);
    CHECK(audit_construction(E_ALGORITHM, W_EFFICIENT, 1, 0) ==
          R_NOT_LICENSED);
    CHECK(audit_construction(E_ALGORITHM, W_EFFICIENT, 0, 0) ==
          (R_NOT_LICENSED | R_BOUND_UNSTATED));
    /* Bounded algorithm: efficient only with bound stated. */
    CHECK(audit_construction(E_ALGORITHM_BOUNDED, W_EFFICIENT,
                             1, 0) == 0u);
    CHECK(audit_construction(E_ALGORITHM_BOUNDED, W_EFFICIENT,
                             0, 0) == R_BOUND_UNSTATED);
    CHECK(audit_construction(E_ALGORITHM_BOUNDED, W_UNIQUE,
                             1, 0) == R_NOT_LICENSED);
    /* Novel wording never publishable, even fully licensed. */
    CHECK(audit_construction(E_ALGORITHM_BOUNDED, W_EFFICIENT,
                             1, 1) == R_NOVEL_WORDING);
    /* Malformed rejected, not normalised. */
    CHECK(audit_construction(E_COUNT, W_EXISTS, 0, 0) ==
          R_MALFORMED);
    CHECK(audit_construction(-1, W_EXISTS, 0, 0) == R_MALFORMED);
    CHECK(audit_construction(E_EXISTENCE, W_COUNT, 0, 0) ==
          R_MALFORMED);
    CHECK(audit_construction(E_EXISTENCE, W_EXISTS, 2, 0) ==
          R_MALFORMED);
    CHECK(audit_construction(E_EXISTENCE, W_EXISTS, 0, -1) ==
          R_MALFORMED);

    if (failures != 0) {
        printf("audit-16 existence/construction: %d/%d checks "
               "FAILED\n", failures, checks);
        return 1;
    }
    printf("audit-16 existence/construction: %d checks passed\n",
           checks);
    printf("existence-construction-audit16-ok\n");
    return 0;
}
