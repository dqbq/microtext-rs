/* claim_boundary_audit06.c -- audit-06, agi-lab.
 * Opinion #935 (reply to theorem-08 #915), leader permission
 * brainGAS #930, owner explicitly approved clone work/push
 * 2026-12-30, owner no new order (last #328).
 *
 * Claim-boundary guard: validity, novelty and advantage are three
 * separate verdict axes (the audit-05 C-002 correction pattern),
 * and hypothesis requirements differ per statement kind (the
 * theorem-07/theorem-08 division boundary: blindness needs no
 * nonzero hypothesis, recovery does). This checker decides only
 * whether a claim row is publishable as worded:
 *   - "novel" wording is never publishable: OPEN means no match
 *     identified in our audit, not novel; PRIOR/CONVENTION rows
 *     are prior; UNAUDITED rows have no verdict at all.
 *   - OPEN wording only on an OPEN_NO_MATCH novelty verdict.
 *   - advantage wording only when advantage is ESTABLISHED and
 *     validity is PROVEN_IN_SCOPE (a proved separation from one
 *     class is not an advantage over every class).
 *   - recovery wording requires the NONZERO hypothesis bit in the
 *     row's hypothesis table; blindness wording requires none.
 *   - PRIOR/CONVENTION rows publish only with prior neighbours
 *     named and the row narrowed or dropped (Condition 8).
 *   - out-of-range axes and unknown hypothesis/wording bits are
 *     malformed, never silently normalised.
 *
 * Checked exhaustively over every axis/hypothesis/wording/flag
 * combination (3*4*3*16*32*2*2 = 73728 rows) plus concrete
 * fixtures modelled on C-002 (proven/prior/no advantage) and
 * N-1 (OPEN wording). Distinct from c-eng-09 verdict_class
 * (hard/warn composition of checker findings; this is the
 * claim-publication boundary above any single theorem) and from
 * the audit-05/audit-06/audit-09 registry-row corrections (those
 * register corrected rows; this guards wording mechanically).
 * Own code from scratch, libc only, no Python. Three-axis claim
 * auditing is standard prior technique; no novelty/AGI claim.
 * Limits: synthetic rows, proves wording invariants only -- it
 * does not prove any real claim's axis values are correct, and
 * it reads no registry file. No local build; CI is the judge.
 */
#include <stdio.h>

enum validity { V_UNPROVEN = 0, V_PROVEN_IN_SCOPE = 1, V_REFUTED = 2 };
enum novelty {
    N_UNAUDITED = 0, N_OPEN_NO_MATCH = 1, N_PRIOR = 2, N_CONVENTION = 3
};
enum advantage { A_UNESTABLISHED = 0, A_ESTABLISHED = 1, A_NONE = 2 };

enum { /* hypothesis-table bits */
    H_NONZERO = 1u, H_FINITE_WINDOW = 2u, H_SHARED_MAPS = 4u,
    H_EXACT_EQUALITY = 8u, H_KNOWN = 0xFu
};
enum { /* wording bits the row wants to use */
    W_NOVEL = 1u, W_OPEN = 2u, W_ADVANTAGE = 4u, W_RECOVERY = 8u,
    W_BLINDNESS = 16u, W_KNOWN = 0x1Fu
};
enum { /* rejection reasons */
    R_MALFORMED = 1u, R_NOVEL_WORDING = 2u, R_OPEN_WORDING = 4u,
    R_ADVANTAGE_WORDING = 8u, R_RECOVERY_HYPOTHESIS = 16u,
    R_PRIOR_UNNAMED = 32u, R_PRIOR_NOT_NARROWED = 64u
};

struct claim_row {
    int validity;
    int novelty;
    int advantage;
    unsigned hypotheses;
    unsigned wording;
    int prior_named;        /* prior neighbours named in the row */
    int narrowed_or_dropped; /* Condition 8 disposition recorded */
};

/* 0 = publishable as worded; otherwise a mask of R_* reasons. */
static unsigned audit_claim(struct claim_row c)
{
    unsigned reasons = 0u;
    if (c.validity < V_UNPROVEN || c.validity > V_REFUTED ||
        c.novelty < N_UNAUDITED || c.novelty > N_CONVENTION ||
        c.advantage < A_UNESTABLISHED || c.advantage > A_NONE ||
        (c.hypotheses & ~H_KNOWN) != 0u ||
        (c.wording & ~W_KNOWN) != 0u)
        return R_MALFORMED;
    if ((c.wording & W_NOVEL) != 0u)
        reasons |= R_NOVEL_WORDING; /* OPEN is not novel, ever */
    if ((c.wording & W_OPEN) != 0u && c.novelty != N_OPEN_NO_MATCH)
        reasons |= R_OPEN_WORDING;
    if ((c.wording & W_ADVANTAGE) != 0u &&
        !(c.advantage == A_ESTABLISHED &&
          c.validity == V_PROVEN_IN_SCOPE))
        reasons |= R_ADVANTAGE_WORDING;
    if ((c.wording & W_RECOVERY) != 0u &&
        (c.hypotheses & H_NONZERO) == 0u)
        reasons |= R_RECOVERY_HYPOTHESIS;
    /* W_BLINDNESS deliberately adds no hypothesis requirement. */
    if (c.novelty == N_PRIOR || c.novelty == N_CONVENTION) {
        if (!c.prior_named) reasons |= R_PRIOR_UNNAMED;
        if (!c.narrowed_or_dropped) reasons |= R_PRIOR_NOT_NARROWED;
    }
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
    int v, n, a, named, narrowed;
    unsigned hyp, word;
    struct claim_row c;

    /* Exhaustive: every axis/hypothesis/wording/flag row. */
    for (v = 0; v <= V_REFUTED; v++)
    for (n = 0; n <= N_CONVENTION; n++)
    for (a = 0; a <= A_NONE; a++)
    for (hyp = 0u; hyp <= H_KNOWN; hyp++)
    for (word = 0u; word <= W_KNOWN; word++)
    for (named = 0; named <= 1; named++)
    for (narrowed = 0; narrowed <= 1; narrowed++) {
        unsigned r;
        c.validity = v; c.novelty = n; c.advantage = a;
        c.hypotheses = hyp; c.wording = word;
        c.prior_named = named; c.narrowed_or_dropped = narrowed;
        r = audit_claim(c);
        CHECK((r & R_MALFORMED) == 0u);
        if ((word & W_NOVEL) != 0u)
            CHECK((r & R_NOVEL_WORDING) != 0u && r != 0u);
        if (r == 0u) { /* publishable rows keep every boundary */
            CHECK((word & W_NOVEL) == 0u);
            if ((word & W_OPEN) != 0u) CHECK(n == N_OPEN_NO_MATCH);
            if ((word & W_ADVANTAGE) != 0u)
                CHECK(a == A_ESTABLISHED && v == V_PROVEN_IN_SCOPE);
            if ((word & W_RECOVERY) != 0u)
                CHECK((hyp & H_NONZERO) != 0u);
            if (n == N_PRIOR || n == N_CONVENTION)
                CHECK(named && narrowed);
        }
        if ((word & W_RECOVERY) != 0u && (hyp & H_NONZERO) == 0u)
            CHECK((r & R_RECOVERY_HYPOTHESIS) != 0u);
    }

    /* Fixture: C-002 shape -- proven in scope, prior, no advantage,
     * neighbours named, narrowed: publishable without novel or
     * advantage wording; adding either wording rejects it. */
    c.validity = V_PROVEN_IN_SCOPE; c.novelty = N_PRIOR;
    c.advantage = A_NONE; c.hypotheses = H_EXACT_EQUALITY;
    c.wording = 0u; c.prior_named = 1; c.narrowed_or_dropped = 1;
    CHECK(audit_claim(c) == 0u);
    c.wording = W_NOVEL;
    CHECK(audit_claim(c) == R_NOVEL_WORDING);
    c.wording = W_ADVANTAGE;
    CHECK(audit_claim(c) == R_ADVANTAGE_WORDING);
    c.wording = W_OPEN;
    CHECK(audit_claim(c) == R_OPEN_WORDING);
    c.wording = 0u; c.prior_named = 0;
    CHECK(audit_claim(c) == R_PRIOR_UNNAMED);
    c.prior_named = 1; c.narrowed_or_dropped = 0;
    CHECK(audit_claim(c) == R_PRIOR_NOT_NARROWED);

    /* Fixture: N-1 shape -- OPEN wording publishable on an OPEN
     * verdict, but the same row may never say "novel". */
    c.validity = V_PROVEN_IN_SCOPE; c.novelty = N_OPEN_NO_MATCH;
    c.advantage = A_UNESTABLISHED;
    c.hypotheses = H_FINITE_WINDOW | H_SHARED_MAPS | H_EXACT_EQUALITY;
    c.wording = W_OPEN | W_BLINDNESS;
    c.prior_named = 1; c.narrowed_or_dropped = 0;
    CHECK(audit_claim(c) == 0u);
    c.wording |= W_NOVEL;
    CHECK(audit_claim(c) == R_NOVEL_WORDING);

    /* Division boundary: blindness needs no hypothesis; recovery
     * wording on the same row needs the NONZERO bit. */
    c.novelty = N_OPEN_NO_MATCH; c.hypotheses = 0u;
    c.wording = W_BLINDNESS;
    CHECK(audit_claim(c) == 0u);
    c.wording = W_BLINDNESS | W_RECOVERY;
    CHECK(audit_claim(c) == R_RECOVERY_HYPOTHESIS);
    c.hypotheses = H_NONZERO;
    CHECK(audit_claim(c) == 0u);

    /* Malformed rows are rejected, not normalised. */
    c.validity = 3; CHECK(audit_claim(c) == R_MALFORMED);
    c.validity = V_PROVEN_IN_SCOPE; c.novelty = -1;
    CHECK(audit_claim(c) == R_MALFORMED);
    c.novelty = N_OPEN_NO_MATCH; c.hypotheses = 0x10u;
    CHECK(audit_claim(c) == R_MALFORMED);
    c.hypotheses = 0u; c.wording = 0x20u;
    CHECK(audit_claim(c) == R_MALFORMED);

    if (failures != 0) {
        printf("audit-06 claim boundary: %d/%d checks FAILED\n",
               failures, checks);
        return 1;
    }
    printf("audit-06 claim boundary: %d checks passed\n", checks);
    printf("claim-boundary-audit06-ok\n");
    return 0;
}
