/* rule_inventory_coverage_audit11.c -- audit-11, agi-lab.
 * Opinion #1058 (reply audit-10 #1040), leader permission
 * brainGAS #1049, owner approved clone/push 2026-12-30,
 * owner no new order (last #328).
 *
 * Audit finding (docs/audit11-agents-rule-inventory-coverage.md):
 * audit-10 established precedence inside AGENTS.md -- rules
 * 8-9 govern, stale clauses in rules 1-3/7 authorise
 * nothing -- but expressly left rules 4-6 without a
 * disposition, and its checker validates rows that are
 * presented, not that every numbered rule has a row.
 * Completing the inventory at 5339b07: every rule 1-7 is
 * MIXED, with both surviving and stale clauses (rule 4:
 * exact numbers/honest limits survive, parameter counts
 * measured from a built model do not; rule 5: licensed-data
 * and never-commit-weights survive, model.bin/*.bin names a
 * dropped artefact; rule 6: determinism survives, the
 * hand-written RNG / same-model-output clause is dropped-era).
 * So a whole-rule label is wrong in both directions for
 * 1-7: "current" authorises the stale clauses, "superseded"
 * kills the surviving core. Disposition must be clause-level,
 * and coverage must be total: a rule with no row, a duplicate
 * row, or an orphan row for a rule that does not exist each
 * hide exactly the ambiguity audit-10 closed for 1-3/7.
 * audit-02 guarded claim-registry coverage, audit-10 rule
 * precedence; neither guards completeness of the AGENTS.md
 * rule inventory itself. That is this slice.
 *
 * This checker encodes only inventory completeness over
 * synthetic rows:
 *   - Rules 1..9 each appear exactly once: missing,
 *     duplicate, and orphan (outside 1..9) rows all fail.
 *   - Governing disposition is exactly rules 8 and 9.
 *   - MIXED requires surviving >= 1 and stale >= 1 clauses;
 *     CURRENT and GOVERNING require stale == 0; SUPERSEDED
 *     requires surviving == 0. A label contradicting its
 *     clause counts is malformed, never normalised.
 *   - UNKNOWN disposition blocks: audit first.
 *   - Clause counts are bounded (0..64); out-of-range
 *     counts and dispositions are malformed.
 * It reads no file and proves no real clause count correct;
 * the counts in the fixture are the plain-read inventory in
 * the doc, and re-counting AGENTS.md remains a human audit.
 * Inventory-coverage auditing is standard prior technique
 * under Condition 8, surveyed to avoid laundering, not
 * claimed. No novelty/AGI claim. No local build; CI judge.
 */
#include <stdio.h>

enum disposition {
    D_GOVERNING = 0, D_CURRENT = 1, D_MIXED = 2,
    D_SUPERSEDED = 3, D_UNKNOWN = 4
};
enum { /* rejection reasons */
    R_MALFORMED = 1u, R_MISSING_RULE = 2u,
    R_DUPLICATE_RULE = 4u, R_ORPHAN_RULE = 8u,
    R_GOVERNING_SET = 16u, R_LABEL_COUNT_MISMATCH = 32u,
    R_UNKNOWN_DISPOSITION = 64u
};
enum { FIRST_RULE = 1, LAST_RULE = 9, MAX_CLAUSES = 64 };

struct rule_row {
    int rule_no;
    int disposition;
    int surviving_clauses;
    int stale_clauses;
};

/* Per-row validity only; completeness is inventory-level. */
static unsigned audit_row(struct rule_row r)
{
    if (r.disposition < D_GOVERNING ||
        r.disposition > D_UNKNOWN ||
        r.surviving_clauses < 0 ||
        r.surviving_clauses > MAX_CLAUSES ||
        r.stale_clauses < 0 ||
        r.stale_clauses > MAX_CLAUSES)
        return R_MALFORMED;
    if (r.rule_no < FIRST_RULE || r.rule_no > LAST_RULE)
        return R_ORPHAN_RULE;
    if (r.disposition == D_UNKNOWN)
        return R_UNKNOWN_DISPOSITION;
    if ((r.rule_no >= 8) != (r.disposition == D_GOVERNING))
        return R_GOVERNING_SET;
    switch (r.disposition) {
    case D_GOVERNING:
    case D_CURRENT:
        if (r.stale_clauses != 0 || r.surviving_clauses == 0)
            return R_LABEL_COUNT_MISMATCH;
        break;
    case D_MIXED:
        if (r.surviving_clauses == 0 || r.stale_clauses == 0)
            return R_LABEL_COUNT_MISMATCH;
        break;
    case D_SUPERSEDED:
        if (r.surviving_clauses != 0 || r.stale_clauses == 0)
            return R_LABEL_COUNT_MISMATCH;
        break;
    default:
        return R_MALFORMED; /* unreachable: range checked */
    }
    return 0u;
}

/* Whole inventory: every rule 1..9 exactly once, all rows
 * valid. Returns a mask of R_*; 0 means complete. */
static unsigned audit_inventory(const struct rule_row *rows,
                                int n)
{
    unsigned reasons = 0u;
    int seen[LAST_RULE + 1];
    int i;
    if (n < 0)
        return R_MALFORMED;
    for (i = 0; i <= LAST_RULE; i++)
        seen[i] = 0;
    for (i = 0; i < n; i++) {
        reasons |= audit_row(rows[i]);
        if (rows[i].rule_no >= FIRST_RULE &&
            rows[i].rule_no <= LAST_RULE) {
            if (seen[rows[i].rule_no])
                reasons |= R_DUPLICATE_RULE;
            seen[rows[i].rule_no] = 1;
        }
    }
    for (i = FIRST_RULE; i <= LAST_RULE; i++)
        if (!seen[i])
            reasons |= R_MISSING_RULE;
    return reasons;
}

static int checks = 0, failures = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; \
    printf("FAIL line %d: %s\n", __LINE__, #cond); } } while (0)

/* Plain-read inventory at 5339b07 (doc table): rules 1-7
 * mixed, 8-9 governing. Counts are named clauses, not proof. */
static const struct rule_row INVENTORY[9] = {
    {1, D_MIXED, 2, 2},     /* scratch/C+Lean; attention/BPE, Cargo */
    {2, D_MIXED, 3, 2},     /* docs-skip/cancel/no-dup; clippy, rust-cache */
    {3, D_MIXED, 3, 1},     /* CI judge/no-local/push-whole; cargo fmt */
    {4, D_MIXED, 2, 1},     /* exact numbers/honest limits; model param counts */
    {5, D_MIXED, 2, 1},     /* never-commit weights/licensed data; model.bin names */
    {6, D_MIXED, 1, 1},     /* determinism; hand-written RNG/model output */
    {7, D_MIXED, 2, 2},     /* invent/prior-survey-to-avoid; gradient-check, val_loss gate */
    {8, D_GOVERNING, 2, 0}, /* Condition 8 */
    {9, D_GOVERNING, 2, 0}  /* Rust dropped, C+Lean */
};

int main(void)
{
    int d, surv, stale, rule;
    struct rule_row rows[10];
    int i;

    /* Exhaustive per-row: disposition x clause counts at the
     * boundaries that decide the label, for a mixed-era rule
     * (4) and a governing rule (8). */
    for (rule = 4; rule <= 8; rule += 4)
    for (d = 0; d <= D_UNKNOWN; d++)
    for (surv = 0; surv <= 2; surv++)
    for (stale = 0; stale <= 2; stale++) {
        struct rule_row r;
        unsigned v;
        r.rule_no = rule; r.disposition = d;
        r.surviving_clauses = surv; r.stale_clauses = stale;
        v = audit_row(r);
        if (v == 0u) {
            CHECK(d != D_UNKNOWN);
            CHECK((rule >= 8) == (d == D_GOVERNING));
            if (d == D_MIXED)
                CHECK(surv >= 1 && stale >= 1);
            if (d == D_CURRENT || d == D_GOVERNING)
                CHECK(stale == 0 && surv >= 1);
            if (d == D_SUPERSEDED)
                CHECK(surv == 0 && stale >= 1);
        }
        if (d == D_UNKNOWN)
            CHECK(v == R_UNKNOWN_DISPOSITION);
        if (d == D_MIXED && (surv == 0 || stale == 0) &&
            rule < 8)
            CHECK(v == R_LABEL_COUNT_MISMATCH);
    }

    /* The completed inventory is publishable as an inventory:
     * total, unique, governing set exact, every 1-7 mixed. */
    CHECK(audit_inventory(INVENTORY, 9) == 0u);
    for (i = 0; i < 7; i++)
        CHECK(INVENTORY[i].disposition == D_MIXED);

    /* Missing rule 5 (audit-10's undispositioned gap, one of
     * three) fails completeness even if all shown rows pass. */
    for (i = 0; i < 9; i++)
        rows[i] = INVENTORY[i];
    CHECK(audit_inventory(rows, 8) == R_MISSING_RULE);

    /* Duplicate rule 8 hides which row controls: malformed
     * inventory, never merged silently. */
    for (i = 0; i < 9; i++)
        rows[i] = INVENTORY[i];
    rows[9] = INVENTORY[7];
    CHECK(audit_inventory(rows, 10) == R_DUPLICATE_RULE);

    /* Orphan row for a rule 10 that AGENTS.md does not have:
     * coverage of nothing is not coverage. */
    for (i = 0; i < 9; i++)
        rows[i] = INVENTORY[i];
    rows[9].rule_no = 10; rows[9].disposition = D_CURRENT;
    rows[9].surviving_clauses = 1; rows[9].stale_clauses = 0;
    CHECK(audit_inventory(rows, 10) == R_ORPHAN_RULE);

    /* Rule 4 labelled whole-rule CURRENT launders its stale
     * parameter-count clause; labelled SUPERSEDED it kills
     * exact-numbers/honest-limits. Both mismatch its counts. */
    for (i = 0; i < 9; i++)
        rows[i] = INVENTORY[i];
    rows[3].disposition = D_CURRENT;
    CHECK(audit_inventory(rows, 9) == R_LABEL_COUNT_MISMATCH);
    rows[3].disposition = D_SUPERSEDED;
    CHECK(audit_inventory(rows, 9) == R_LABEL_COUNT_MISMATCH);
    rows[3].disposition = D_UNKNOWN;
    CHECK(audit_inventory(rows, 9) == R_UNKNOWN_DISPOSITION);

    /* Governing set is exactly {8,9}: demoting rule 9 or
     * promoting rule 7 both fail, row order resolves neither. */
    for (i = 0; i < 9; i++)
        rows[i] = INVENTORY[i];
    rows[8].disposition = D_CURRENT;
    CHECK(audit_inventory(rows, 9) == R_GOVERNING_SET);
    rows[8].disposition = D_GOVERNING;
    rows[6].disposition = D_GOVERNING;
    rows[6].stale_clauses = 0;
    CHECK(audit_inventory(rows, 9) == R_GOVERNING_SET);

    /* Malformed counts/dispositions rejected, not clamped. */
    for (i = 0; i < 9; i++)
        rows[i] = INVENTORY[i];
    rows[0].surviving_clauses = -1;
    CHECK(audit_inventory(rows, 9) == R_MALFORMED);
    rows[0].surviving_clauses = MAX_CLAUSES + 1;
    CHECK(audit_inventory(rows, 9) == R_MALFORMED);
    rows[0] = INVENTORY[0];
    rows[0].disposition = D_UNKNOWN + 1;
    CHECK(audit_inventory(rows, 9) == R_MALFORMED);
    CHECK(audit_inventory(INVENTORY, -1) == R_MALFORMED);
    CHECK(audit_inventory(INVENTORY, 0) == R_MISSING_RULE);

    if (failures) {
        printf("audit-11 rule inventory coverage: %d/%d FAILED\n",
               failures, checks);
        return 1;
    }
    printf("audit-11 rule inventory coverage: %d checks passed\n",
           checks);
    printf("rule-inventory-coverage-audit11-ok\n");
    return 0;
}
