/* rule_precedence_audit10.c -- audit-10, agi-lab.
 * Opinion #1031 (reply audit-09 #1012), leader permission
 * brainGAS #1019, owner explicitly approved clone work/push
 * 2026-12-30, owner no new order (last #328).
 *
 * Audit finding (docs/audit10-agents-rule-precedence.md):
 * AGENTS.md rules 8-9 govern -- Condition 8 drops every prior
 * mechanism (survey only to avoid and prove difference, never
 * adopted/adapted/renamed) and Rust is dropped completely for
 * C+Lean. But earlier rules in the same file were never
 * labelled superseded: rule 1 still lists multi-head
 * attention/BPE as capabilities to hand-write and speaks of
 * Cargo.toml dependencies, rule 2 still describes clippy and
 * rust-cache CI, rule 3 still allows cargo fmt locally, and
 * rule 7 still gates every new mechanism on gradient checks
 * and a held-out val_loss win. An agent obeying those clauses
 * literally builds exactly what rules 8-9 forbid. audit-08
 * guarded README era presentation, audit-09 decision
 * vocabulary, audit-02 registry coverage, audit-07 review
 * questions; none guards precedence between rules inside the
 * governing file itself. That is this slice.
 *
 * This checker encodes only the precedence decision over
 * synthetic rule rows:
 *   - A superseded rule that contradicts a governing rule is
 *     publishable only when labelled superseded/history.
 *   - No row authorises implementing a prior mechanism,
 *     labelled or not (Condition 8); history authorises
 *     nothing.
 *   - A dropped-stack instruction presented as current
 *     (cargo/clippy/rust-cache after rule 9) is rejected;
 *     mentioning it as labelled history is not "as current".
 *   - "Novel" wording is never publishable: OPEN means only
 *     no match identified in our audit.
 *   - Unknown disposition is never publishable: audit first.
 *   - A governing rule contradicting a governing rule is a
 *     conflict for the owner/leader to rule on, never
 *     silently resolved by row order.
 *   - Label/disposition mismatch, out-of-range disposition,
 *     and non-boolean flags are malformed, never normalised.
 * Exhaustive over disposition x 5 flags (4*32 = 128 rows)
 * plus fixtures modelled on AGENTS.md at 50a4cc3. Own code,
 * libc only, no Python. Rule-precedence auditing is standard
 * prior technique under Condition 8, surveyed to avoid
 * laundering, not claimed. No novelty/AGI claim. Limits:
 * synthetic rows, reads no file, proves no real rule's
 * disposition correct, and does not rewrite AGENTS.md.
 * No local build; CI is the judge.
 */
#include <stdio.h>

enum disposition {
    D_GOVERNING = 0, D_CURRENT = 1,
    D_SUPERSEDED = 2, D_UNKNOWN = 3
};
enum { /* rejection reasons */
    R_MALFORMED = 1u, R_UNLABELLED_CONTRADICTION = 2u,
    R_PRIOR_AUTHORISED = 4u, R_DROPPED_STACK_CURRENT = 8u,
    R_NOVEL_WORDING = 16u, R_UNKNOWN_DISPOSITION = 32u,
    R_GOVERNING_CONFLICT = 64u
};

struct rule_row {
    int disposition;
    int contradicts_governing;
    int labelled_superseded;
    int authorises_prior_impl;
    int dropped_stack_as_current;
    int novel_wording;
};

/* 0 = publishable as presented; otherwise a mask of R_*. */
static unsigned audit_rule(struct rule_row r)
{
    unsigned reasons = 0u;
    if (r.disposition < D_GOVERNING ||
        r.disposition > D_UNKNOWN ||
        (r.contradicts_governing != 0 &&
         r.contradicts_governing != 1) ||
        (r.labelled_superseded != 0 &&
         r.labelled_superseded != 1) ||
        (r.authorises_prior_impl != 0 &&
         r.authorises_prior_impl != 1) ||
        (r.dropped_stack_as_current != 0 &&
         r.dropped_stack_as_current != 1) ||
        (r.novel_wording != 0 && r.novel_wording != 1))
        return R_MALFORMED;
    /* The label must match the disposition: a live rule may
     * not hide behind a superseded label, and a superseded
     * rule may not present without one. The second half is
     * reported as unlabelled contradiction below when it
     * contradicts; a non-contradicting superseded rule still
     * needs its label, so mismatch alone is malformed. */
    if (r.labelled_superseded &&
        r.disposition != D_SUPERSEDED)
        return R_MALFORMED;
    if (r.disposition == D_UNKNOWN)
        reasons |= R_UNKNOWN_DISPOSITION;
    if (r.disposition == D_GOVERNING &&
        r.contradicts_governing)
        reasons |= R_GOVERNING_CONFLICT;
    if (r.contradicts_governing &&
        !r.labelled_superseded &&
        r.disposition != D_GOVERNING)
        reasons |= R_UNLABELLED_CONTRADICTION;
    if (r.disposition == D_SUPERSEDED &&
        !r.labelled_superseded &&
        !r.contradicts_governing)
        reasons |= R_MALFORMED;
    if (r.authorises_prior_impl)
        reasons |= R_PRIOR_AUTHORISED;
    if (r.dropped_stack_as_current)
        reasons |= R_DROPPED_STACK_CURRENT;
    if (r.novel_wording)
        reasons |= R_NOVEL_WORDING;
    return reasons;
}

static int checks = 0, failures = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; \
    printf("FAIL line %d: %s\n", __LINE__, #cond); } } while (0)

int main(void)
{
    int d, contra, label, prior, stack, novel;
    struct rule_row r;
    for (d = 0; d <= D_UNKNOWN; d++)
    for (contra = 0; contra <= 1; contra++)
    for (label = 0; label <= 1; label++)
    for (prior = 0; prior <= 1; prior++)
    for (stack = 0; stack <= 1; stack++)
    for (novel = 0; novel <= 1; novel++) {
        unsigned v;
        r.disposition = d;
        r.contradicts_governing = contra;
        r.labelled_superseded = label;
        r.authorises_prior_impl = prior;
        r.dropped_stack_as_current = stack;
        r.novel_wording = novel;
        v = audit_rule(r);
        if (v == 0u) { /* publishable rows keep every boundary */
            CHECK(d != D_UNKNOWN);
            CHECK(!prior && !stack && !novel);
            CHECK(!(d == D_GOVERNING && contra));
            CHECK(!contra || label);
            CHECK(label == (d == D_SUPERSEDED));
        }
        if (prior && v != R_MALFORMED)
            CHECK(v & R_PRIOR_AUTHORISED);
        if (stack && v != R_MALFORMED)
            CHECK(v & R_DROPPED_STACK_CURRENT);
        if (novel && v != R_MALFORMED)
            CHECK(v & R_NOVEL_WORDING);
        if (d == D_UNKNOWN && v != R_MALFORMED)
            CHECK(v & R_UNKNOWN_DISPOSITION);
        if (contra && !label && d != D_GOVERNING &&
            v != R_MALFORMED)
            CHECK(v & R_UNLABELLED_CONTRADICTION);
    }

    /* Fixture: AGENTS.md rule 1 stale clauses as presented --
     * attention/BPE to hand-write, Cargo.toml dependencies --
     * superseded by rules 8-9 but unlabelled. */
    r.disposition = D_SUPERSEDED;
    r.contradicts_governing = 1; r.labelled_superseded = 0;
    r.authorises_prior_impl = 1;
    r.dropped_stack_as_current = 1; r.novel_wording = 0;
    CHECK(audit_rule(r) == (R_UNLABELLED_CONTRADICTION |
          R_PRIOR_AUTHORISED | R_DROPPED_STACK_CURRENT));
    /* Same clauses honestly labelled history, authorising
     * nothing, dropped stack no longer presented as current. */
    r.labelled_superseded = 1; r.authorises_prior_impl = 0;
    r.dropped_stack_as_current = 0;
    CHECK(audit_rule(r) == 0u);
    /* Labelling alone does not launder authorisation. */
    r.authorises_prior_impl = 1;
    CHECK(audit_rule(r) == R_PRIOR_AUTHORISED);
    r.authorises_prior_impl = 0;

    /* Fixture: rule 2 clippy/rust-cache clause, unlabelled. */
    r.disposition = D_SUPERSEDED;
    r.contradicts_governing = 1; r.labelled_superseded = 0;
    r.authorises_prior_impl = 0;
    r.dropped_stack_as_current = 1; r.novel_wording = 0;
    CHECK(audit_rule(r) == (R_UNLABELLED_CONTRADICTION |
          R_DROPPED_STACK_CURRENT));

    /* Fixtures: rules 8 and 9 themselves govern cleanly. */
    r.disposition = D_GOVERNING;
    r.contradicts_governing = 0; r.labelled_superseded = 0;
    r.authorises_prior_impl = 0;
    r.dropped_stack_as_current = 0; r.novel_wording = 0;
    CHECK(audit_rule(r) == 0u);
    /* A governing rule contradicting a governing rule is a
     * conflict to rule on, not a row-order coin flip. */
    r.contradicts_governing = 1;
    CHECK(audit_rule(r) == R_GOVERNING_CONFLICT);
    r.contradicts_governing = 0;

    /* Fixture: rule 3 surviving core -- CI is the only
     * judge, no local builds -- is current and clean. */
    r.disposition = D_CURRENT;
    CHECK(audit_rule(r) == 0u);
    /* A live rule may not hide behind a superseded label. */
    r.labelled_superseded = 1;
    CHECK(audit_rule(r) == R_MALFORMED);
    r.labelled_superseded = 0;
    /* Nor claim novelty: OPEN is not novel. */
    r.novel_wording = 1;
    CHECK(audit_rule(r) == R_NOVEL_WORDING);
    r.novel_wording = 0;

    /* Unknown disposition: no presentation launders it. */
    r.disposition = D_UNKNOWN;
    CHECK(audit_rule(r) == R_UNKNOWN_DISPOSITION);

    /* Malformed rows are rejected, not normalised. */
    r.disposition = 4; CHECK(audit_rule(r) == R_MALFORMED);
    r.disposition = D_CURRENT; r.novel_wording = 2;
    CHECK(audit_rule(r) == R_MALFORMED);
    r.novel_wording = 0; r.contradicts_governing = -1;
    CHECK(audit_rule(r) == R_MALFORMED);

    if (failures) {
        printf("audit-10 rule precedence: %d/%d FAILED\n",
               failures, checks);
        return 1;
    }
    printf("audit-10 rule precedence: %d checks passed\n",
           checks);
    printf("rule-precedence-audit10-ok\n");
    return 0;
}
