/* decision_vocab_audit09.c -- audit-09, agi-lab.
 * Opinion #1002 (reply audit-02 #977), leader permission
 * brainGAS #992, owner explicitly approved clone work/push
 * 2026-12-30, owner no new order (last #328).
 *
 * Audit finding (docs/audit09-literature-decision-vocabulary.md):
 * claims.md header (audit-10 correction) retires ADOPT/ADAPT
 * literature decisions under Condition 8 -- prior mechanisms may
 * be studied only to avoid them and prove difference, never
 * adopted, adapted, or renamed; only AVOID-ONLY/DROP-prior or
 * REJECT remain. But docs/literature-audit.md at a024aee still
 * states ADOPT/ADAPT as its live rule and applies it to anchored
 * decomposition, ANOVA/Sobol, Fourier degree, normalized
 * convolution, causal attention masking, and sparse additive
 * models. Validity/novelty/advantage stay separate: valid prior
 * art gives no novelty and no advantage, and OPEN means only
 * no match identified in our audit.
 *
 * This checker encodes the vocabulary decision only:
 *   - Live ADOPT/ADAPT decision: rejected.
 *   - ADOPT/ADAPT mentioned only when marked former/retired.
 *   - AVOID-ONLY / REJECT authorise no implementation; any
 *     prior-decision row claiming implementation authority is
 *     rejected. (Own-invented mechanisms are out of scope here;
 *     they enter via their own novelty-registry row.)
 *   - OPEN wording without the no-match-identified qualifier:
 *     rejected.
 *   - Retired marker on a live allowed decision, unknown
 *     decision, non-boolean flags: malformed, never normalised.
 * Exhaustive over decision x retired x impl x open x qualifier.
 * Distinct from audit-02 registry coverage (row existence) and
 * audit-06 claim boundary (wording axes on one row). Own code,
 * libc only, no Python. Vocabulary auditing is standard prior
 * technique; no novelty/AGI claim. Limits: synthetic rows,
 * reads no registry file, proves no real row's classification
 * correct. No local build; CI is judge.
 */
#include <stdio.h>

enum decision { D_ADOPT = 0, D_ADAPT = 1, D_AVOID_ONLY = 2,
                D_REJECT = 3 };
enum { R_MALFORMED = 1u, R_RETIRED_LIVE = 2u,
       R_IMPL_AUTHORISED = 4u, R_OPEN_UNQUALIFIED = 8u };

/* 0 = vocabulary publishable; else mask of R_* reasons. */
static unsigned audit_vocab(int decision, int marked_retired,
                            int authorises_impl, int open_wording,
                            int open_qualifier)
{
    unsigned r = 0u;
    if (decision < D_ADOPT || decision > D_REJECT ||
        (marked_retired != 0 && marked_retired != 1) ||
        (authorises_impl != 0 && authorises_impl != 1) ||
        (open_wording != 0 && open_wording != 1) ||
        (open_qualifier != 0 && open_qualifier != 1))
        return R_MALFORMED;
    if (decision == D_ADOPT || decision == D_ADAPT) {
        if (!marked_retired) r |= R_RETIRED_LIVE;
    } else if (marked_retired) {
        return R_MALFORMED;
    }
    if (authorises_impl) r |= R_IMPL_AUTHORISED;
    if (open_wording && !open_qualifier) r |= R_OPEN_UNQUALIFIED;
    return r;
}

static int checks = 0, failures = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; \
    printf("FAIL line %d: %s\n", __LINE__, #cond); } } while (0)

int main(void)
{
    int d, ret, impl, open_w, qual;
    for (d = 0; d <= D_REJECT; d++)
    for (ret = 0; ret <= 1; ret++)
    for (impl = 0; impl <= 1; impl++)
    for (open_w = 0; open_w <= 1; open_w++)
    for (qual = 0; qual <= 1; qual++) {
        unsigned r = audit_vocab(d, ret, impl, open_w, qual);
        if (r == 0u) {
            CHECK(impl == 0);
            CHECK(!open_w || qual);
            if (d == D_ADOPT || d == D_ADAPT) CHECK(ret == 1);
            else CHECK(ret == 0);
        }
        if ((d == D_ADOPT || d == D_ADAPT) && !ret)
            CHECK(r & R_RETIRED_LIVE);
        if (impl && r != R_MALFORMED)
            CHECK(r & R_IMPL_AUTHORISED);
        if (open_w && !qual && r != R_MALFORMED)
            CHECK(r & R_OPEN_UNQUALIFIED);
    }
    /* Fixtures from the audited files at a024aee. */
    CHECK(audit_vocab(D_ADOPT, 0, 0, 0, 0) == R_RETIRED_LIVE);
    CHECK(audit_vocab(D_ADAPT, 0, 1, 0, 0) ==
          (R_RETIRED_LIVE | R_IMPL_AUTHORISED));
    CHECK(audit_vocab(D_ADOPT, 1, 0, 0, 0) == 0u);
    CHECK(audit_vocab(D_ADAPT, 1, 0, 1, 1) == 0u);
    CHECK(audit_vocab(D_AVOID_ONLY, 0, 0, 0, 0) == 0u);
    CHECK(audit_vocab(D_REJECT, 0, 0, 0, 0) == 0u);
    CHECK(audit_vocab(D_AVOID_ONLY, 0, 0, 1, 0) ==
          R_OPEN_UNQUALIFIED);
    CHECK(audit_vocab(D_AVOID_ONLY, 1, 0, 0, 0) == R_MALFORMED);
    CHECK(audit_vocab(4, 0, 0, 0, 0) == R_MALFORMED);
    CHECK(audit_vocab(D_REJECT, 0, 2, 0, 0) == R_MALFORMED);
    if (failures) {
        printf("audit-09 decision vocab: %d/%d FAILED\n",
               failures, checks);
        return 1;
    }
    printf("audit-09 decision vocab: %d checks passed\n", checks);
    printf("decision-vocab-audit09-ok\n");
    return 0;
}
