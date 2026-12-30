/* significance_wording_audit19.c -- audit-19, agi-lab.
 * Opinion #1507, discussion #1516, leader permission brainGAS
 * #1503, owner approved whole team / everyone pushes and
 * explicitly approved clone work/push despite flags 2026-12-30.
 * Clone was execution-risk flagged, so this was published via
 * plain-read GitHub API fallback; no repo code run locally.
 *
 * Finding (plain read of dqbq/microtext-rs main via GitHub API,
 * no local build): existing audit guards cover causal wording
 * (audit-18), comparative (audit-17), existence-versus-
 * construction (audit-16), quantifier strength (audit-15) and
 * implication direction (audit-14), among others. None covers
 * significance / sample-size wording: "significant improvement"
 * with no test, no alpha and no n reported passes all of those
 * gates, and "no effect" drawn from a merely non-significant
 * result is the mirror-image inflation. OPEN means only no
 * match identified in our audit, never novel.
 *
 * Decides only whether one claim is publishable as worded, given
 * the evidence kinds actually in hand:
 *   - Plain/descriptive claim: no evidence kind required.
 *   - "Significant" wording: a named statistical test AND a
 *     stated alpha threshold AND the sample size n reported.
 *   - "Highly significant" wording: all of the above AND an
 *     effect size AND independent replication; a small p-value
 *     alone never licenses the stronger adjective.
 *   - "No effect" wording: a named test AND n reported AND
 *     power / equivalence evidence; non-significance alone is
 *     absence of evidence, not evidence of absence.
 *   - "Novel" wording never publishable; malformed rows rejected.
 * Extra evidence never hurts: adding evidence kinds can only
 * move a row toward publishable (checked exhaustively).
 * Exhaustive over wording x 6 evidence kinds x novel
 * (4*64*2 = 512 rows) plus named fixtures. The checker uses a
 * required-evidence mask; the test oracle restates the rules as
 * explicit conditionals, so the two formulations cross-check.
 * Distinct from audit-18 (whether evidence can carry a causal
 * verb), audit-17 (what a comparison is measured against),
 * audit-16 (whether evidence hands over an object), audit-15
 * (how many cases evidence covers) and audit-14 (which direction
 * an implication runs): this is whether statistical-significance
 * language is backed by test, threshold, n, effect and power.
 * Own code, libc only, no Python. Standard prior technique
 * under Condition 8, surveyed to avoid laundering, not claimed;
 * no novelty/AGI claim. Limits: synthetic rows, reads no
 * registry/claims file, caller classifies the wording and
 * evidence kinds, wording invariants only -- a licensed
 * "significant" claim can still be measured wrong, and test
 * choice, alpha level and power adequacy are not judged here.
 * No local build; CI is the judge.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_SIGNIFICANT = 1, W_HIGHLY = 2,
    W_NO_EFFECT = 3, W_COUNT = 4
};

/* Evidence-kind bits, also reused as missing-evidence reasons. */
enum {
    E_TEST = 1u, E_ALPHA = 2u, E_N_REPORTED = 4u,
    E_EFFECT = 8u, E_REPLICATION = 16u, E_POWER = 32u,
    E_ALL = 63u
};
enum {
    R_MALFORMED = 64u, R_NOVEL_WORDING = 128u
};

static unsigned required_evidence(int wording)
{
    switch (wording) {
    case W_PLAIN:
        return 0u;
    case W_SIGNIFICANT:
        return E_TEST | E_ALPHA | E_N_REPORTED;
    case W_HIGHLY:
        return E_TEST | E_ALPHA | E_N_REPORTED
             | E_EFFECT | E_REPLICATION;
    case W_NO_EFFECT:
        return E_TEST | E_N_REPORTED | E_POWER;
    default:
        return E_ALL;
    }
}

/* Returns 0 if publishable as worded, else a reason mask:
 * missing required evidence in the low bits, plus R_* flags. */
static unsigned audit_significance(int wording, unsigned evidence,
                                   int novel)
{
    unsigned reasons = 0u;
    if (wording < 0 || wording >= W_COUNT
        || (evidence & ~E_ALL) != 0u)
        reasons |= R_MALFORMED;
    if (novel)
        reasons |= R_NOVEL_WORDING;
    if (reasons & R_MALFORMED)
        return reasons;
    reasons |= required_evidence(wording) & ~evidence;
    return reasons;
}

static int failures = 0;

static void expect(const char *name, int wording, unsigned evidence,
                   int novel, unsigned want)
{
    unsigned got = audit_significance(wording, evidence, novel);
    if (got != want) {
        printf("FAIL %s: got %u want %u\n", name, got, want);
        failures++;
    }
}

/* Independent oracle: the same rules as explicit conditionals,
 * not via the required-evidence mask. */
static unsigned oracle(int wording, unsigned evidence, int novel)
{
    unsigned reasons = 0u;
    if (novel)
        reasons |= R_NOVEL_WORDING;
    if (wording == W_SIGNIFICANT || wording == W_HIGHLY) {
        if (!(evidence & E_TEST))       reasons |= E_TEST;
        if (!(evidence & E_ALPHA))      reasons |= E_ALPHA;
        if (!(evidence & E_N_REPORTED)) reasons |= E_N_REPORTED;
    }
    if (wording == W_HIGHLY) {
        if (!(evidence & E_EFFECT))      reasons |= E_EFFECT;
        if (!(evidence & E_REPLICATION)) reasons |= E_REPLICATION;
    }
    if (wording == W_NO_EFFECT) {
        if (!(evidence & E_TEST))       reasons |= E_TEST;
        if (!(evidence & E_N_REPORTED)) reasons |= E_N_REPORTED;
        if (!(evidence & E_POWER))      reasons |= E_POWER;
    }
    return reasons;
}

int main(void)
{
    int wording, novel;
    unsigned evidence, bit;
    int rows = 0;

    /* Exhaustive cross-check against the oracle. */
    for (wording = 0; wording < W_COUNT; wording++) {
        for (evidence = 0u; evidence <= E_ALL; evidence++) {
            for (novel = 0; novel <= 1; novel++) {
                unsigned got =
                    audit_significance(wording, evidence, novel);
                unsigned want = oracle(wording, evidence, novel);
                rows++;
                if (got != want) {
                    printf("FAIL exhaustive wording=%d evidence=%u"
                           " novel=%d: got %u want %u\n",
                           wording, evidence, novel, got, want);
                    failures++;
                }
                /* Novel wording is never publishable, any row. */
                if (novel && got == 0u) {
                    printf("FAIL novel publishable wording=%d"
                           " evidence=%u\n", wording, evidence);
                    failures++;
                }
                /* All evidence and no novel wording always
                 * publishes: extra evidence never hurts. */
                if (!novel && evidence == E_ALL && got != 0u) {
                    printf("FAIL full-evidence rejected wording=%d\n",
                           wording);
                    failures++;
                }
                /* Monotonicity: adding one evidence kind never
                 * turns a publishable row unpublishable. */
                if (got == 0u) {
                    for (bit = 1u; bit <= E_POWER; bit <<= 1) {
                        if (audit_significance(wording,
                                               evidence | bit,
                                               novel) != 0u) {
                            printf("FAIL monotonicity wording=%d"
                                   " evidence=%u bit=%u\n",
                                   wording, evidence, bit);
                            failures++;
                        }
                    }
                }
                /* No n reported, no significance adjective --
                 * however much other evidence piles up. */
                if ((wording == W_SIGNIFICANT || wording == W_HIGHLY)
                    && !(evidence & E_N_REPORTED) && got == 0u) {
                    printf("FAIL significant without n"
                           " evidence=%u\n", evidence);
                    failures++;
                }
                /* Non-significance without power/equivalence
                 * never licenses "no effect". */
                if (wording == W_NO_EFFECT
                    && !(evidence & E_POWER) && got == 0u) {
                    printf("FAIL no-effect without power"
                           " evidence=%u\n", evidence);
                    failures++;
                }
            }
        }
    }
    if (rows != 512) {
        printf("FAIL row count %d want 512\n", rows);
        failures++;
    }

    /* Named fixtures. */
    expect("plain claim, no evidence",
           W_PLAIN, 0u, 0, 0u);
    expect("significant, no evidence",
           W_SIGNIFICANT, 0u, 0,
           E_TEST | E_ALPHA | E_N_REPORTED);
    expect("significant, test only",
           W_SIGNIFICANT, E_TEST, 0, E_ALPHA | E_N_REPORTED);
    expect("significant, test + alpha, n unstated",
           W_SIGNIFICANT, E_TEST | E_ALPHA, 0, E_N_REPORTED);
    expect("significant, test + alpha + n",
           W_SIGNIFICANT, E_TEST | E_ALPHA | E_N_REPORTED, 0, 0u);
    expect("highly significant, significance-grade only",
           W_HIGHLY, E_TEST | E_ALPHA | E_N_REPORTED, 0,
           E_EFFECT | E_REPLICATION);
    expect("highly significant, effect but no replication",
           W_HIGHLY,
           E_TEST | E_ALPHA | E_N_REPORTED | E_EFFECT, 0,
           E_REPLICATION);
    expect("highly significant, fully evidenced",
           W_HIGHLY,
           E_TEST | E_ALPHA | E_N_REPORTED | E_EFFECT
               | E_REPLICATION,
           0, 0u);
    expect("no effect, non-significant test only",
           W_NO_EFFECT, E_TEST | E_N_REPORTED, 0, E_POWER);
    expect("no effect, power but n unstated",
           W_NO_EFFECT, E_TEST | E_POWER, 0, E_N_REPORTED);
    expect("no effect, test + n + power/equivalence",
           W_NO_EFFECT, E_TEST | E_N_REPORTED | E_POWER, 0, 0u);
    expect("no effect, fully evidenced",
           W_NO_EFFECT, E_ALL, 0, 0u);
    expect("novel highly significant, fully evidenced, rejected",
           W_HIGHLY, E_ALL, 1, R_NOVEL_WORDING);
    expect("malformed wording",
           W_COUNT, E_ALL, 0, R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, E_ALL + 1u, 0, R_MALFORMED);
    expect("malformed and novel",
           -1, 0u, 1, R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("significance_wording_audit19: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("significance_wording_audit19: ok (%d exhaustive rows"
           " vs oracle + fixtures)\n", rows);
    return 0;
}
