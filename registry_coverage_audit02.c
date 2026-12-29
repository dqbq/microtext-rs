/* registry_coverage_audit02.c -- audit-02, agi-lab.
 * Opinion #964 (reply c-eng-03 #959), leader permission brainGAS
 * #961, owner explicitly approved clone work/push 2026-12-30,
 * owner no new order (last #328).
 *
 * Audit finding (docs/audit02-registry-coverage.md): claims.md
 * header promises one novelty-registry row per claim, while
 * novelty-registry.md rule 4 covers only claims still alive.
 * C-001..C-006 are background/retired/suspended (C-002 itself
 * names its missing row as a gap), C-007..C-009 map to N-1..N-3,
 * C-010 has no novelty row, and N-4 (penalized loss) has no
 * C-row. A reader cannot tell covered vs exempt vs missing.
 *
 * This checker encodes the coverage decision only:
 *   - LIVE claim: publishable only with exactly one novelty row.
 *   - BACKGROUND/RETIRED/SUSPENDED claim: exempt from a row,
 *     but any novelty wording on it is rejected (Condition 8:
 *     prior/retired mechanisms authorise nothing).
 *   - Novelty wording on a live claim with no row: rejected.
 *   - Orphan novelty row (no claim) and duplicate rows for one
 *     claim: malformed registry, rejected, never normalised.
 *   - Unknown status / negative counts: malformed.
 * Exhaustive over status x rows(0..3) x wording x orphan flag.
 * Distinct from audit-06 claim_boundary (wording axes on one
 * row; this is row-existence coverage across registries).
 * Own code, libc only, no Python. Registry-coverage auditing
 * is standard prior technique; no novelty/AGI claim. Limits:
 * synthetic rows, reads no registry file, proves no real
 * claim's status is correct. No local build; CI is judge.
 */
#include <stdio.h>

enum status { S_LIVE = 0, S_BACKGROUND = 1, S_RETIRED = 2, S_SUSPENDED = 3 };
enum { R_MALFORMED = 1u, R_MISSING_ROW = 2u, R_DUPLICATE_ROW = 4u,
       R_ORPHAN_ROW = 8u, R_NOVELTY_ON_EXEMPT = 16u };

/* 0 = coverage publishable; else mask of R_* reasons. */
static unsigned audit_coverage(int status, int novelty_rows,
                               int novelty_wording, int orphan_row)
{
    unsigned r = 0u;
    if (status < S_LIVE || status > S_SUSPENDED ||
        novelty_rows < 0 || novelty_rows > 3 ||
        (novelty_wording != 0 && novelty_wording != 1) ||
        (orphan_row != 0 && orphan_row != 1))
        return R_MALFORMED;
    if (novelty_rows > 1) r |= R_DUPLICATE_ROW;
    if (orphan_row) r |= R_ORPHAN_ROW;
    if (status == S_LIVE) {
        if (novelty_rows == 0) r |= R_MISSING_ROW;
    } else {
        if (novelty_wording) r |= R_NOVELTY_ON_EXEMPT;
    }
    return r;
}

static int checks = 0, failures = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; \
    printf("FAIL line %d: %s\n", __LINE__, #cond); } } while (0)

int main(void)
{
    int s, rows, w, o;
    for (s = 0; s <= S_SUSPENDED; s++)
    for (rows = 0; rows <= 3; rows++)
    for (w = 0; w <= 1; w++)
    for (o = 0; o <= 1; o++) {
        unsigned r = audit_coverage(s, rows, w, o);
        CHECK((r & R_MALFORMED) == 0u);
        if (r == 0u) {
            CHECK(!o && rows <= 1);
            if (s == S_LIVE) CHECK(rows == 1);
            else CHECK(w == 0);
        }
        if (s == S_LIVE && rows == 0) CHECK(r & R_MISSING_ROW);
        if (s != S_LIVE && w) CHECK(r & R_NOVELTY_ON_EXEMPT);
        if (rows > 1) CHECK(r & R_DUPLICATE_ROW);
        if (o) CHECK(r & R_ORPHAN_ROW);
    }
    /* Fixtures from the audited registries at 816ca84. */
    CHECK(audit_coverage(S_BACKGROUND, 0, 0, 0) == 0u); /* C-001/C-002 */
    CHECK(audit_coverage(S_RETIRED, 0, 0, 0) == 0u);    /* C-004..C-006 */
    CHECK(audit_coverage(S_SUSPENDED, 0, 0, 0) == 0u);  /* C-003 */
    CHECK(audit_coverage(S_LIVE, 1, 1, 0) == 0u);       /* C-007..C-009 */
    CHECK(audit_coverage(S_LIVE, 0, 0, 0) == R_MISSING_ROW); /* C-010 */
    CHECK(audit_coverage(S_LIVE, 1, 0, 1) == R_ORPHAN_ROW);  /* N-4 */
    CHECK(audit_coverage(S_BACKGROUND, 0, 1, 0) ==
          R_NOVELTY_ON_EXEMPT);
    CHECK(audit_coverage(4, 1, 0, 0) == R_MALFORMED);
    CHECK(audit_coverage(S_LIVE, -1, 0, 0) == R_MALFORMED);
    if (failures) {
        printf("audit-02 registry coverage: %d/%d FAILED\n",
               failures, checks);
        return 1;
    }
    printf("audit-02 registry coverage: %d checks passed\n", checks);
    printf("registry-coverage-audit02-ok\n");
    return 0;
}
