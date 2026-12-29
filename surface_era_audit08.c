/* surface_era_audit08.c -- audit-08, agi-lab.
 * Opinion posted in agi-lab before this push, leader permission
 * posted, owner explicitly approved clone work/push 2026-12-30,
 * no new owner order.
 *
 * Public-surface era guard. Finding (plain read, fresh clone):
 * README.md still presents the dropped era as the current
 * product -- "built from scratch in Rust" (line 3), Adam
 * (line 4), "Byte-level decoder-only transformer" (line 23),
 * cargo run instructions (lines 67-70) and Wikipedia training
 * data (line 103) -- while AGENTS.md rule 8 (Condition 8)
 * drops prior mechanisms/data and rule 9 drops Rust for
 * C+Lean. Registry rows were corrected claim by claim
 * (audit-01..10), but no guard covers the public surface, so
 * a reader meets the dropped era first and reads it as live.
 *
 * This checker decides only whether one surface statement is
 * publishable as presented:
 *   - DROPPED_PRIOR / BACKGROUND_PRIOR shown AS_CURRENT is
 *     stale-current, always rejected;
 *   - history must be labelled as history: historical
 *     presentation without the dropped/archived label is
 *     rejected, so silence cannot launder a dropped era;
 *   - AS_AVOID_ONLY is only for prior/background material
 *     (survey to avoid, Condition 8), never for a live claim;
 *   - CURRENT_OWN shown AS_CURRENT must match the current
 *     stack (C+Lean) and pass Condition 8, else ungrounded;
 *   - UNKNOWN disposition is never publishable in any
 *     presentation: audit first, publish after;
 *   - "novel" wording is never publishable (OPEN means no
 *     match identified in our audit, not novel).
 * Out-of-range enums and non-boolean flags are malformed,
 * never silently normalised.
 *
 * Checked exhaustively over every disposition/presentation/
 * flag combination (4*4*2*2*2 = 128 rows) plus fixtures
 * modelled on the README finding and its corrected form.
 * Distinct from audit-06 claim_boundary (validity/novelty/
 * advantage wording inside a registry row; this guards era
 * presentation on a public surface) and from the registry
 * row corrections (those fix rows; this guards the surface
 * a reader actually lands on). Own code from scratch, libc
 * only, no Python. Era/disposition auditing is standard
 * prior technique; no novelty/AGI claim. Limits: synthetic
 * rows -- it does not read README.md, does not decide any
 * real statement's disposition, and passing it does not fix
 * the README finding recorded in
 * docs/audit-08-readme-era.md. No local build; CI is judge.
 */
#include <stdio.h>

enum disposition {
    D_CURRENT_OWN = 0, D_DROPPED_PRIOR = 1,
    D_BACKGROUND_PRIOR = 2, D_UNKNOWN = 3
};
enum presentation {
    P_AS_CURRENT = 0, P_AS_HISTORICAL_LABELLED = 1,
    P_AS_HISTORICAL_UNLABELLED = 2, P_AS_AVOID_ONLY = 3
};
enum { /* rejection reasons */
    R_MALFORMED = 1u, R_STALE_CURRENT = 2u,
    R_UNLABELLED_HISTORY = 4u, R_AVOID_ONLY_MISUSE = 8u,
    R_CURRENT_UNGROUNDED = 16u, R_UNKNOWN_DISPOSITION = 32u,
    R_NOVEL_WORDING = 64u
};

struct surface_row {
    int disposition;
    int presentation;
    int stack_matches_current; /* C+Lean, not the dropped stack */
    int condition8_ok;         /* own invention, not prior */
    int novel_wording;         /* statement wants to say "novel" */
};

/* 0 = publishable as presented; otherwise a mask of R_* reasons. */
static unsigned audit_surface(struct surface_row s)
{
    unsigned reasons = 0u;
    if (s.disposition < D_CURRENT_OWN || s.disposition > D_UNKNOWN ||
        s.presentation < P_AS_CURRENT ||
        s.presentation > P_AS_AVOID_ONLY ||
        (s.stack_matches_current != 0 && s.stack_matches_current != 1) ||
        (s.condition8_ok != 0 && s.condition8_ok != 1) ||
        (s.novel_wording != 0 && s.novel_wording != 1))
        return R_MALFORMED;
    if (s.disposition == D_UNKNOWN)
        reasons |= R_UNKNOWN_DISPOSITION;
    if ((s.disposition == D_DROPPED_PRIOR ||
         s.disposition == D_BACKGROUND_PRIOR) &&
        s.presentation == P_AS_CURRENT)
        reasons |= R_STALE_CURRENT;
    if (s.presentation == P_AS_HISTORICAL_UNLABELLED)
        reasons |= R_UNLABELLED_HISTORY;
    if (s.presentation == P_AS_AVOID_ONLY &&
        s.disposition != D_DROPPED_PRIOR &&
        s.disposition != D_BACKGROUND_PRIOR)
        reasons |= R_AVOID_ONLY_MISUSE;
    if (s.disposition == D_CURRENT_OWN &&
        s.presentation == P_AS_CURRENT &&
        !(s.stack_matches_current && s.condition8_ok))
        reasons |= R_CURRENT_UNGROUNDED;
    if (s.novel_wording)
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
    int d, p, stack, cond8, novel;
    struct surface_row s;

    /* Exhaustive: every disposition/presentation/flag row. */
    for (d = 0; d <= D_UNKNOWN; d++)
    for (p = 0; p <= P_AS_AVOID_ONLY; p++)
    for (stack = 0; stack <= 1; stack++)
    for (cond8 = 0; cond8 <= 1; cond8++)
    for (novel = 0; novel <= 1; novel++) {
        unsigned r;
        s.disposition = d; s.presentation = p;
        s.stack_matches_current = stack;
        s.condition8_ok = cond8;
        s.novel_wording = novel;
        r = audit_surface(s);
        CHECK((r & R_MALFORMED) == 0u);
        if (d == D_UNKNOWN)
            CHECK((r & R_UNKNOWN_DISPOSITION) != 0u && r != 0u);
        if ((d == D_DROPPED_PRIOR || d == D_BACKGROUND_PRIOR) &&
            p == P_AS_CURRENT)
            CHECK((r & R_STALE_CURRENT) != 0u && r != 0u);
        if (p == P_AS_HISTORICAL_UNLABELLED)
            CHECK((r & R_UNLABELLED_HISTORY) != 0u && r != 0u);
        if (novel)
            CHECK((r & R_NOVEL_WORDING) != 0u && r != 0u);
        if (r == 0u) { /* publishable rows keep every boundary */
            CHECK(d != D_UNKNOWN);
            CHECK(p != P_AS_HISTORICAL_UNLABELLED);
            CHECK(!novel);
            if (p == P_AS_CURRENT && d != D_CURRENT_OWN)
                CHECK(0); /* prior shown as current never passes */
            if (d == D_CURRENT_OWN && p == P_AS_CURRENT)
                CHECK(stack && cond8);
            if (p == P_AS_AVOID_ONLY)
                CHECK(d == D_DROPPED_PRIOR ||
                      d == D_BACKGROUND_PRIOR);
        }
    }

    /* Fixture: the README finding -- dropped Rust/transformer/
     * Adam/Wikipedia era presented as the current product. */
    s.disposition = D_DROPPED_PRIOR; s.presentation = P_AS_CURRENT;
    s.stack_matches_current = 0; s.condition8_ok = 0;
    s.novel_wording = 0;
    CHECK(audit_surface(s) == R_STALE_CURRENT);

    /* Same material, honestly labelled as dropped history:
     * publishable even though stack/Condition 8 fail for it,
     * because the label carries the era. */
    s.presentation = P_AS_HISTORICAL_LABELLED;
    CHECK(audit_surface(s) == 0u);
    /* Dropping the label re-opens the finding. */
    s.presentation = P_AS_HISTORICAL_UNLABELLED;
    CHECK(audit_surface(s) == R_UNLABELLED_HISTORY);
    /* Survey-to-avoid wording is also legitimate for prior. */
    s.presentation = P_AS_AVOID_ONLY;
    CHECK(audit_surface(s) == 0u);

    /* Fixture: a live own claim on the current C+Lean stack. */
    s.disposition = D_CURRENT_OWN; s.presentation = P_AS_CURRENT;
    s.stack_matches_current = 1; s.condition8_ok = 1;
    s.novel_wording = 0;
    CHECK(audit_surface(s) == 0u);
    /* Wrong stack or prior mechanism: ungrounded as current. */
    s.stack_matches_current = 0;
    CHECK(audit_surface(s) == R_CURRENT_UNGROUNDED);
    s.stack_matches_current = 1; s.condition8_ok = 0;
    CHECK(audit_surface(s) == R_CURRENT_UNGROUNDED);
    s.condition8_ok = 1;
    /* A live claim may not hide behind avoid-only wording,
     * and may never say "novel". */
    s.presentation = P_AS_AVOID_ONLY;
    CHECK(audit_surface(s) == R_AVOID_ONLY_MISUSE);
    s.presentation = P_AS_CURRENT; s.novel_wording = 1;
    CHECK(audit_surface(s) == R_NOVEL_WORDING);

    /* Unknown disposition: no presentation launders it. */
    s.disposition = D_UNKNOWN; s.novel_wording = 0;
    s.presentation = P_AS_HISTORICAL_LABELLED;
    CHECK(audit_surface(s) == R_UNKNOWN_DISPOSITION);
    s.presentation = P_AS_AVOID_ONLY;
    CHECK(audit_surface(s) ==
          (R_UNKNOWN_DISPOSITION | R_AVOID_ONLY_MISUSE));

    /* Malformed rows are rejected, not normalised. */
    s.disposition = 4; CHECK(audit_surface(s) == R_MALFORMED);
    s.disposition = D_CURRENT_OWN; s.presentation = -1;
    CHECK(audit_surface(s) == R_MALFORMED);
    s.presentation = P_AS_CURRENT; s.stack_matches_current = 2;
    CHECK(audit_surface(s) == R_MALFORMED);
    s.stack_matches_current = 1; s.novel_wording = -1;
    CHECK(audit_surface(s) == R_MALFORMED);

    if (failures != 0) {
        printf("audit-08 surface era: %d/%d checks FAILED\n",
               failures, checks);
        return 1;
    }
    printf("audit-08 surface era: %d checks passed\n", checks);
    printf("surface-era-audit08-ok\n");
    return 0;
}
