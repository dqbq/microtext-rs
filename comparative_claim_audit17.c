/* comparative_claim_audit17.c -- audit-17, agi-lab.
 * Opinion #1430, discussion #1439, leader permission #1426, owner
 * approved whole team / everyone pushes and explicitly approved
 * clone work/push despite flags 2026-12-30.
 *
 * Finding (fresh clone of dqbq/microtext-rs main 4635e28, plain
 * read, no local build): existing audit guards cover implication
 * direction (audit-14), quantifier / evidence strength (audit-15)
 * and existence-versus-construction (audit-16), among others.
 * None covers comparative wording: "faster", "better", "parity"
 * or "fastest" with no named baseline, metric, conditions,
 * comparison universe or tolerance is unfalsifiable, yet passes
 * all three gates above. That is exactly how speed/parity claims
 * inflate in this programme, where "faster than C" and "1:1
 * parity" are live bars that mean nothing until the baseline,
 * metric and conditions are pinned.
 * OPEN means only no match identified in our audit, never novel.
 *
 * Decides only whether one claim is publishable as worded, given
 * which supporting fields the wording actually states:
 *   - Plain (non-comparative) claim: no field required.
 *   - Comparative (faster/better/more/less/...): baseline +
 *     metric + conditions all required; missing any is rejected
 *     with the missing fields named in the reason mask.
 *   - Superlative (fastest/best/most/...): comparative fields
 *     plus the comparison universe it ranges over.
 *   - Equality (equal/same/parity): metric + tolerance required;
 *     exact equality is tolerance zero stated, not silence.
 *   - "Novel" wording never publishable; malformed rows rejected.
 * Extra fields never hurt: stating more than required is honest.
 * Exhaustive over kind x 5 stated fields x novel
 * (4*32*2 = 256 rows) plus named fixtures. The checker uses a
 * required-field mask; the test oracle restates the rules as
 * explicit conditionals, so the two formulations cross-check.
 * Distinct from audit-16 (does evidence hand over an object),
 * audit-15 (how many cases evidence covers) and audit-14 (which
 * direction an implication runs): this is whether a comparison
 * names what it is compared against, on what measure, and under
 * what conditions. Own code, libc only, no Python. Standard
 * prior technique under Condition 8, surveyed to avoid
 * laundering, not claimed; no novelty/AGI claim. Limits:
 * synthetic rows, reads no registry/claims file, caller classifies
 * the wording kind and stated fields, wording invariants only --
 * a fully stated comparison can still be measured wrong. No
 * local build; CI is the judge.
 */
#include <stdio.h>

enum kind {
    K_PLAIN = 0, K_COMPARATIVE = 1,
    K_SUPERLATIVE = 2, K_EQUALITY = 3, K_COUNT = 4
};

/* Stated-field bits, also reused as missing-field reason bits. */
enum {
    F_BASELINE = 1u, F_METRIC = 2u, F_CONDITIONS = 4u,
    F_UNIVERSE = 8u, F_TOLERANCE = 16u, F_ALL = 31u
};
enum {
    R_MALFORMED = 32u, R_NOVEL_WORDING = 64u
};

static unsigned required_fields(int kind)
{
    switch (kind) {
    case K_PLAIN:       return 0u;
    case K_COMPARATIVE: return F_BASELINE | F_METRIC | F_CONDITIONS;
    case K_SUPERLATIVE: return F_BASELINE | F_METRIC | F_CONDITIONS
                             | F_UNIVERSE;
    case K_EQUALITY:    return F_METRIC | F_TOLERANCE;
    default:            return F_ALL;
    }
}

/* Returns 0 if publishable as worded, else a reason mask:
 * missing required fields in the low bits, plus R_* flags. */
static unsigned audit_comparative(int kind, unsigned stated, int novel)
{
    unsigned reasons = 0u;
    if (kind < 0 || kind >= K_COUNT || (stated & ~F_ALL) != 0u)
        reasons |= R_MALFORMED;
    if (novel)
        reasons |= R_NOVEL_WORDING;
    if (reasons & R_MALFORMED)
        return reasons;
    reasons |= required_fields(kind) & ~stated;
    return reasons;
}

static int failures = 0;

static void expect(const char *name, int kind, unsigned stated,
                   int novel, unsigned want)
{
    unsigned got = audit_comparative(kind, stated, novel);
    if (got != want) {
        printf("FAIL %s: got %u want %u\n", name, got, want);
        failures++;
    }
}

/* Independent oracle: the same rules as explicit conditionals,
 * not via the required-field mask. */
static unsigned oracle(int kind, unsigned stated, int novel)
{
    unsigned reasons = 0u;
    if (novel)
        reasons |= R_NOVEL_WORDING;
    if (kind == K_COMPARATIVE || kind == K_SUPERLATIVE) {
        if (!(stated & F_BASELINE))   reasons |= F_BASELINE;
        if (!(stated & F_METRIC))     reasons |= F_METRIC;
        if (!(stated & F_CONDITIONS)) reasons |= F_CONDITIONS;
    }
    if (kind == K_SUPERLATIVE && !(stated & F_UNIVERSE))
        reasons |= F_UNIVERSE;
    if (kind == K_EQUALITY) {
        if (!(stated & F_METRIC))    reasons |= F_METRIC;
        if (!(stated & F_TOLERANCE)) reasons |= F_TOLERANCE;
    }
    return reasons;
}

int main(void)
{
    int kind, novel;
    unsigned stated;
    int rows = 0;

    /* Exhaustive cross-check against the oracle. */
    for (kind = 0; kind < K_COUNT; kind++) {
        for (stated = 0u; stated <= F_ALL; stated++) {
            for (novel = 0; novel <= 1; novel++) {
                unsigned got = audit_comparative(kind, stated, novel);
                unsigned want = oracle(kind, stated, novel);
                rows++;
                if (got != want) {
                    printf("FAIL exhaustive kind=%d stated=%u novel=%d:"
                           " got %u want %u\n", kind, stated, novel,
                           got, want);
                    failures++;
                }
                /* Novel wording is never publishable, any row. */
                if (novel && got == 0u) {
                    printf("FAIL novel publishable kind=%d stated=%u\n",
                           kind, stated);
                    failures++;
                }
                /* Stating every field (and no novel wording) always
                 * publishes: extra honesty never hurts. */
                if (!novel && stated == F_ALL && got != 0u) {
                    printf("FAIL full-fields rejected kind=%d\n", kind);
                    failures++;
                }
            }
        }
    }
    if (rows != 256) {
        printf("FAIL row count %d want 256\n", rows);
        failures++;
    }

    /* Named fixtures. */
    expect("plain claim, nothing stated",
           K_PLAIN, 0u, 0, 0u);
    expect("plain claim, everything stated",
           K_PLAIN, F_ALL, 0, 0u);
    expect("faster, nothing stated",
           K_COMPARATIVE, 0u, 0,
           F_BASELINE | F_METRIC | F_CONDITIONS);
    expect("faster than C, metric only",
           K_COMPARATIVE, F_BASELINE | F_METRIC, 0, F_CONDITIONS);
    expect("faster than C on wall-clock, same input/machine",
           K_COMPARATIVE, F_BASELINE | F_METRIC | F_CONDITIONS, 0, 0u);
    expect("fastest, comparative fields but no universe",
           K_SUPERLATIVE, F_BASELINE | F_METRIC | F_CONDITIONS, 0,
           F_UNIVERSE);
    expect("fastest of the named set, fully stated",
           K_SUPERLATIVE,
           F_BASELINE | F_METRIC | F_CONDITIONS | F_UNIVERSE, 0, 0u);
    expect("parity, nothing stated",
           K_EQUALITY, 0u, 0, F_METRIC | F_TOLERANCE);
    expect("parity on feature count, tolerance unstated",
           K_EQUALITY, F_METRIC, 0, F_TOLERANCE);
    expect("parity on feature count within zero tolerance",
           K_EQUALITY, F_METRIC | F_TOLERANCE, 0, 0u);
    expect("novel faster, fully stated, still rejected",
           K_COMPARATIVE, F_ALL, 1, R_NOVEL_WORDING);
    expect("malformed kind",
           K_COUNT, F_ALL, 0, R_MALFORMED);
    expect("malformed stated bits",
           K_PLAIN, F_ALL + 1u, 0, R_MALFORMED);
    expect("malformed and novel",
           -1, 0u, 1, R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("comparative_claim_audit17: %d failure(s)\n", failures);
        return 1;
    }
    printf("comparative_claim_audit17: ok (%d exhaustive rows"
           " + fixtures)\n", rows);
    return 0;
}
