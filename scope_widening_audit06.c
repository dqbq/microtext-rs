/* scope_widening_audit06.c -- audit-06, agi-lab.
 * Opinion #1247, leader permission #1236, owner last #328,
 * owner approved whole team / everyone pushes and explicitly
 * approved clone work/push despite flags 2026-12-30.
 *
 * Finding (gh api plain-read of dqbq/microtext-rs main edc7821,
 * no cloned code executed): existing audit guards cover what a
 * claim row says -- wording axes (audit-06 claim_boundary),
 * superseded citation and live dependents (audit-04), registry
 * row coverage (audit-02), CI verdict honesty (audit-05),
 * dropped plans / era banners (audit-03/08). None covers
 * scope-widening: a result proven under restrictions cited
 * wider than it was proven. Real instances in-tree: docs/hos.md
 * A4 is Lipschitz on bounded domains only, global Lipschitz on
 * R^d explicitly false for products; docs/claims.md C-002
 * records boundedness/Lipschitz only on a bounded domain,
 * never global, and its separation only on a domain containing
 * a 2x2x2 grid with nonzero steps; hos.md also scopes a result
 * to fixed finite window width. Dropping a proven restriction
 * in citation, or universal wording ("for all lengths",
 * "always", "global") over a restricted proof, is a false
 * claim even when validity/novelty/advantage axes are honest.
 *
 * This checker decides only whether one citation is publishable
 * as worded, given the proven scope and the cited scope, each
 * a mask of restriction bits:
 *   - Publishable only if cited restrictions are a superset of
 *     proven restrictions: narrowing a citation is allowed,
 *     dropping any proven restriction is widening, rejected.
 *   - Universal wording asserts no restrictions at all, so it
 *     is publishable only when proven and cited scopes are
 *     both unrestricted; over any restricted proof it rejects
 *     even if the citation mask itself was not widened.
 *   - Approximate wording ("approximately", "up to error") is
 *     publishable only when an error bound was proven and is
 *     carried in the citation; an unbounded approximation
 *     claim over an exact result rejects.
 *   - "Novel" wording is never publishable: OPEN means only
 *     no match identified in our audit, not novel.
 *   - Unknown restriction/wording bits are malformed, never
 *     silently normalised.
 *
 * Checked exhaustively over every proven x cited x wording
 * combination (128*128*8 = 131072 rows) plus concrete fixtures
 * modelled on hos.md A4 (bounded-domain Lipschitz), C-002
 * (grid + nonzero step + bounded), and the finite-window scope.
 * Distinct from claim_boundary (wording vs verdict axes on one
 * row; this compares proven scope against cited scope) and
 * from superseded_citation_audit04 (row status over time; this
 * is scope width at citation time). Own code from scratch,
 * libc only, no Python. Scope checking is standard prior audit
 * technique; no novelty/AGI claim (Condition 8). Limits:
 * synthetic rows, reads no registry file, proves citation-scope
 * invariants only -- not that any real row's proven scope is
 * recorded correctly. No local build; CI is the judge.
 */
#include <stdio.h>

enum { /* restriction bits: conditions the proof actually used */
    S_FINITE_WINDOW = 1u, S_BOUNDED_DOMAIN = 2u,
    S_GRID_DOMAIN = 4u, S_EXACT_EQUALITY = 8u,
    S_SHARED_MAPS = 16u, S_NONZERO_STEP = 32u,
    S_ERROR_BOUND = 64u, S_KNOWN = 0x7Fu
};
enum { /* wording bits the citation wants to use */
    W_UNIVERSAL = 1u, W_APPROXIMATE = 2u, W_NOVEL = 4u,
    W_KNOWN = 0x7u
};
enum { /* rejection reasons */
    R_MALFORMED = 1u, R_WIDENED = 2u,
    R_UNIVERSAL_OVER_RESTRICTED = 4u,
    R_APPROX_WITHOUT_BOUND = 8u, R_NOVEL_WORDING = 16u
};

struct citation {
    unsigned proven;  /* restrictions the proof actually used */
    unsigned cited;   /* restrictions the citation carries */
    unsigned wording; /* W_* bits */
};

/* 0 = publishable as worded; otherwise a mask of R_* reasons. */
static unsigned audit_citation(struct citation c)
{
    unsigned reasons = 0u;
    if ((c.proven & ~S_KNOWN) != 0u ||
        (c.cited & ~S_KNOWN) != 0u ||
        (c.wording & ~W_KNOWN) != 0u)
        return R_MALFORMED;
    if ((c.proven & ~c.cited) != 0u)
        reasons |= R_WIDENED; /* a proven restriction was dropped */
    if ((c.wording & W_UNIVERSAL) != 0u &&
        !(c.proven == 0u && c.cited == 0u))
        reasons |= R_UNIVERSAL_OVER_RESTRICTED;
    if ((c.wording & W_APPROXIMATE) != 0u &&
        !((c.proven & S_ERROR_BOUND) != 0u &&
          (c.cited & S_ERROR_BOUND) != 0u))
        reasons |= R_APPROX_WITHOUT_BOUND;
    if ((c.wording & W_NOVEL) != 0u)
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

int main(void)
{
    unsigned proven, cited, wording;
    struct citation c;

    /* Exhaustive: every proven/cited/wording combination. */
    for (proven = 0u; proven <= S_KNOWN; proven++)
    for (cited = 0u; cited <= S_KNOWN; cited++)
    for (wording = 0u; wording <= W_KNOWN; wording++) {
        unsigned r;
        c.proven = proven; c.cited = cited; c.wording = wording;
        r = audit_citation(c);
        CHECK((r & R_MALFORMED) == 0u);
        if ((proven & ~cited) != 0u)
            CHECK((r & R_WIDENED) != 0u && r != 0u);
        if ((wording & W_NOVEL) != 0u)
            CHECK((r & R_NOVEL_WORDING) != 0u && r != 0u);
        if (r == 0u) { /* publishable citations keep every scope */
            CHECK((proven & ~cited) == 0u);
            CHECK((wording & W_NOVEL) == 0u);
            if ((wording & W_UNIVERSAL) != 0u)
                CHECK(proven == 0u && cited == 0u);
            if ((wording & W_APPROXIMATE) != 0u)
                CHECK((proven & S_ERROR_BOUND) != 0u &&
                      (cited & S_ERROR_BOUND) != 0u);
        }
        /* Exact-scope citation with no strong wording always
         * publishes: the guard rejects widening, not citation. */
        if (cited == proven && wording == 0u)
            CHECK(r == 0u);
        /* Narrowing (cited adds restrictions) never widens. */
        if ((proven & ~cited) == 0u)
            CHECK((r & R_WIDENED) == 0u);
    }

    /* Fixture: hos.md A4 -- Lipschitz on bounded domains only;
     * global Lipschitz is false for products. Bounded citation
     * publishes; dropping the bound widens; "global" wording
     * over the bounded proof rejects even with mask intact. */
    c.proven = S_BOUNDED_DOMAIN; c.cited = S_BOUNDED_DOMAIN;
    c.wording = 0u;
    CHECK(audit_citation(c) == 0u);
    c.cited = 0u;
    CHECK(audit_citation(c) == R_WIDENED);
    c.cited = S_BOUNDED_DOMAIN; c.wording = W_UNIVERSAL;
    CHECK(audit_citation(c) == R_UNIVERSAL_OVER_RESTRICTED);
    c.cited = 0u;
    CHECK(audit_citation(c) ==
          (R_WIDENED | R_UNIVERSAL_OVER_RESTRICTED));

    /* Fixture: C-002 shape -- grid domain, nonzero steps,
     * bounded domain. Full scope publishes; dropping the grid
     * restriction alone already widens; narrowing further
     * (adding finite window) still publishes. */
    c.proven = S_GRID_DOMAIN | S_NONZERO_STEP | S_BOUNDED_DOMAIN;
    c.cited = c.proven; c.wording = 0u;
    CHECK(audit_citation(c) == 0u);
    c.cited = S_NONZERO_STEP | S_BOUNDED_DOMAIN;
    CHECK(audit_citation(c) == R_WIDENED);
    c.cited = c.proven | S_FINITE_WINDOW;
    CHECK(audit_citation(c) == 0u);

    /* Fixture: finite-window scope -- "for all lengths" wording
     * over a fixed-finite-window proof rejects. */
    c.proven = S_FINITE_WINDOW | S_SHARED_MAPS;
    c.cited = c.proven; c.wording = W_UNIVERSAL;
    CHECK(audit_citation(c) == R_UNIVERSAL_OVER_RESTRICTED);
    c.wording = 0u;
    CHECK(audit_citation(c) == 0u);

    /* Approximate wording needs a proven, carried error bound. */
    c.proven = S_EXACT_EQUALITY; c.cited = S_EXACT_EQUALITY;
    c.wording = W_APPROXIMATE;
    CHECK(audit_citation(c) == R_APPROX_WITHOUT_BOUND);
    c.proven = S_ERROR_BOUND | S_BOUNDED_DOMAIN;
    c.cited = S_ERROR_BOUND | S_BOUNDED_DOMAIN;
    CHECK(audit_citation(c) == 0u);
    c.cited = S_BOUNDED_DOMAIN; /* bound dropped in citation */
    CHECK(audit_citation(c) ==
          (R_WIDENED | R_APPROX_WITHOUT_BOUND));

    /* Genuinely unrestricted proof: universal wording allowed,
     * novel wording still never allowed. */
    c.proven = 0u; c.cited = 0u; c.wording = W_UNIVERSAL;
    CHECK(audit_citation(c) == 0u);
    c.wording = W_UNIVERSAL | W_NOVEL;
    CHECK(audit_citation(c) == R_NOVEL_WORDING);

    /* Malformed rows are rejected, not normalised. */
    c.proven = 0x80u; c.cited = 0x80u; c.wording = 0u;
    CHECK(audit_citation(c) == R_MALFORMED);
    c.proven = 0u; c.cited = 0x80u;
    CHECK(audit_citation(c) == R_MALFORMED);
    c.cited = 0u; c.wording = 0x8u;
    CHECK(audit_citation(c) == R_MALFORMED);

    if (failures != 0) {
        printf("audit-06 scope widening: %d/%d checks FAILED\n",
               failures, checks);
        return 1;
    }
    printf("audit-06 scope widening: %d checks passed\n", checks);
    printf("scope-widening-audit06-ok\n");
    return 0;
}
