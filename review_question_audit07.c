/* review_question_audit07.c -- audit-07, agi-lab.
 * Opinion posted in agi-lab before this push; leader permission
 * posted, owner explicitly approved clone work/push 2026-12-30,
 * no new owner order.
 *
 * Slice: disposition of the Review questions table (R-001..R-010)
 * in docs/claims.md. Distinct from audit-06 claim_boundary
 * (whether a claim row is publishable as worded) and audit-09
 * verdict-evidence ledger (whether a verdict's CI/commit claims
 * match ground truth): this checks whether a review-question row
 * may authorise next work at all.
 *
 * Finding encoded: R-008 still reads "fair comparator is local
 * attention at same window/budget". That contradicts Condition 8
 * and the corrected C-001/C-003 rows: building a prior-attention
 * comparator is itself forbidden, so an "answered" review row
 * naming a prior comparator authorises nothing and must be
 * retired/reworded, not followed. R-010 (ANOVA-style
 * orthogonality) names a prior mechanism: avoid-only audit at
 * most, never an implementation licence. R-007 (A5 fibre) is
 * open with no falsifier stated in the row: research may be
 * scoped, but the row alone does not define done.
 *
 * Rules (a review row alone NEVER authorises implementation):
 *   - CONTRADICTED rows: retire/reword only, no action.
 *   - Any row using a prior-mechanism comparator: no action
 *     under Condition 8, whatever its status says.
 *   - ANSWERED_SCOPE rows: citable as scope only, and only
 *     when the scope is stated in the row.
 *   - OPEN rows: research-actionable only with stated scope
 *     AND a stated falsifier/completion criterion.
 *   - CONJECTURE_PRIOR rows: avoid-only audit only, and only
 *     with prior neighbours named AND a falsifier stated.
 *   - Out-of-range status / unknown flags: malformed.
 *
 * Checked exhaustively over status x flags plus R-001/R-007/
 * R-008/R-010-shaped fixtures. Own code from scratch, libc
 * only, no Python. Disposition gating is standard bookkeeping;
 * no novelty/AGI claim. Limits: synthetic rows modelling the
 * table as read at HEAD 51e1b59; proves gating invariants
 * only, reads no file, and does not re-audit any theorem.
 * No local build; CI is the judge.
 */
#include <stdio.h>

enum status {
    S_ANSWERED_SCOPE = 0, S_OPEN = 1,
    S_CONJECTURE_PRIOR = 2, S_CONTRADICTED = 3
};
enum { /* row flags */
    F_PRIOR_COMPARATOR = 1u, F_PRIOR_NAMED = 2u,
    F_FALSIFIER = 4u, F_SCOPE_STATED = 8u, F_KNOWN = 0xFu
};
enum { /* allowed next actions (bitmask); 0 = retire/reword */
    A_CITE_SCOPE = 1u, A_RESEARCH = 2u, A_AVOID_ONLY_AUDIT = 4u
    /* deliberately no A_IMPLEMENT: a review row never grants it */
};

struct review_row {
    int status;
    unsigned flags;
};

/* Returns action mask, or (unsigned)-1 if malformed. */
static unsigned disposition(struct review_row r)
{
    if (r.status < S_ANSWERED_SCOPE || r.status > S_CONTRADICTED ||
        (r.flags & ~F_KNOWN) != 0u)
        return (unsigned)-1;
    if (r.status == S_CONTRADICTED)
        return 0u;
    if ((r.flags & F_PRIOR_COMPARATOR) != 0u)
        return 0u; /* Condition 8: prior comparator never built */
    switch (r.status) {
    case S_ANSWERED_SCOPE:
        return (r.flags & F_SCOPE_STATED) != 0u ? A_CITE_SCOPE : 0u;
    case S_OPEN:
        return ((r.flags & F_SCOPE_STATED) != 0u &&
                (r.flags & F_FALSIFIER) != 0u) ? A_RESEARCH : 0u;
    case S_CONJECTURE_PRIOR:
        return ((r.flags & F_PRIOR_NAMED) != 0u &&
                (r.flags & F_FALSIFIER) != 0u)
                   ? A_AVOID_ONLY_AUDIT : 0u;
    default:
        return 0u;
    }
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
    int s;
    unsigned f;
    struct review_row r;

    /* Exhaustive: every status x flag combination. */
    for (s = S_ANSWERED_SCOPE; s <= S_CONTRADICTED; s++)
    for (f = 0u; f <= F_KNOWN; f++) {
        unsigned d;
        r.status = s; r.flags = f;
        d = disposition(r);
        CHECK(d != (unsigned)-1);
        /* No action ever includes an implementation licence:
         * only the three named bits may appear. */
        CHECK((d & ~(A_CITE_SCOPE | A_RESEARCH |
                     A_AVOID_ONLY_AUDIT)) == 0u);
        if (s == S_CONTRADICTED) CHECK(d == 0u);
        if ((f & F_PRIOR_COMPARATOR) != 0u) CHECK(d == 0u);
        if (d == A_RESEARCH) {
            CHECK(s == S_OPEN);
            CHECK((f & F_SCOPE_STATED) != 0u);
            CHECK((f & F_FALSIFIER) != 0u);
        }
        if (d == A_AVOID_ONLY_AUDIT) {
            CHECK(s == S_CONJECTURE_PRIOR);
            CHECK((f & F_PRIOR_NAMED) != 0u);
            CHECK((f & F_FALSIFIER) != 0u);
        }
        if (d == A_CITE_SCOPE) {
            CHECK(s == S_ANSWERED_SCOPE);
            CHECK((f & F_SCOPE_STATED) != 0u);
        }
        /* At most one action class per row: no blended licence. */
        CHECK(d == 0u || d == A_CITE_SCOPE || d == A_RESEARCH ||
              d == A_AVOID_ONLY_AUDIT);
    }

    /* Fixture R-008 shape: answered, but comparator is prior
     * local attention -> retire/reword, authorises nothing. */
    r.status = S_ANSWERED_SCOPE;
    r.flags = F_PRIOR_COMPARATOR | F_SCOPE_STATED;
    CHECK(disposition(r) == 0u);
    /* Same row marked contradicted (post C-003 correction). */
    r.status = S_CONTRADICTED;
    CHECK(disposition(r) == 0u);

    /* Fixture R-010 shape: ANOVA-style conjecture, prior named
     * in the row, no falsifier stated -> not actionable yet;
     * with a falsifier it is avoid-only audit, never research
     * toward adopting ANOVA orthogonality. */
    r.status = S_CONJECTURE_PRIOR;
    r.flags = F_PRIOR_NAMED | F_SCOPE_STATED;
    CHECK(disposition(r) == 0u);
    r.flags |= F_FALSIFIER;
    CHECK(disposition(r) == A_AVOID_ONLY_AUDIT);

    /* Fixture R-007 shape: open, scope named (A5 fibre), no
     * falsifier/completion criterion in row -> blocked until
     * one is written; then research-actionable. */
    r.status = S_OPEN;
    r.flags = F_SCOPE_STATED;
    CHECK(disposition(r) == 0u);
    r.flags |= F_FALSIFIER;
    CHECK(disposition(r) == A_RESEARCH);

    /* Fixture R-001 shape: answered scope question (arbitrary
     * nonlinear pairwise terms) -> citable as scope only. */
    r.status = S_ANSWERED_SCOPE;
    r.flags = F_SCOPE_STATED;
    CHECK(disposition(r) == A_CITE_SCOPE);
    r.flags = 0u; /* answered but scope not stated: cite nothing */
    CHECK(disposition(r) == 0u);

    /* Malformed rows are rejected, not normalised. */
    r.status = 4; r.flags = 0u;
    CHECK(disposition(r) == (unsigned)-1);
    r.status = -1;
    CHECK(disposition(r) == (unsigned)-1);
    r.status = S_OPEN; r.flags = 0x10u;
    CHECK(disposition(r) == (unsigned)-1);

    if (failures != 0) {
        printf("audit-07 review-question disposition: %d/%d "
               "checks FAILED\n", failures, checks);
        return 1;
    }
    printf("audit-07 review-question disposition: %d checks "
           "passed\n", checks);
    printf("review-question-audit07-ok\n");
    return 0;
}
