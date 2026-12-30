/* extremal_wording_audit24.c -- audit-24, agi-lab.
 * Opinion #1808, leader permission brainGAS #1800, owner
 * approved whole team / everyone pushes and explicitly
 * approved clone work/push despite flags 2026-12-30.
 * Fresh clone ~/workspace/audit24-micro-1123 at c524ebc;
 * plain read only, no local build/test, CI is the judge.
 *
 * Finding: existing audit guards cover comparative
 * baseline (audit-17), causal wording (audit-18),
 * significance wording (audit-19), percentage wording
 * (audit-20), average wording (audit-21), rank wording
 * (audit-22) and zero-failure wording (audit-23), among
 * others. None covers extremal wording: "up to X" where
 * X was never observed, "as low as X" likewise,
 * "typically X" where X is in fact the observed maximum
 * (best case sold as the typical case), or "guaranteed
 * at most X" inferred from a finite sample however
 * large. An observed extreme is not a typical value,
 * and a sample maximum is not a bound. OPEN means only
 * no match identified in our audit, never novel.
 *
 * Decides only whether one extremal claim is publishable
 * as worded. Integers only: claimed value, observed
 * minimum / median / maximum, sample size n.
 *   - Plain claim: nothing required.
 *   - "Up to X" (observed maximum): publishable only if
 *     X equals the observed maximum exactly -- X above
 *     it was never observed, X below it is contradicted
 *     by an observation -- with denominator, time window
 *     and scope/conditions reported.
 *   - "As low as X" (observed minimum): symmetric, X
 *     must equal the observed minimum, same evidence.
 *   - "Typically X": X must equal the observed median,
 *     n >= 3 (one or two observations have no typical
 *     value to report), and all four evidence items
 *     including the distribution. A maximum relabelled
 *     "typical" is contradicted whenever median < max.
 *   - "Guaranteed at most X": never publishable from a
 *     finite sample alone, however large; a sample
 *     maximum bounds nothing unobserved. Publishable
 *     only with a formal proof and the scope it covers
 *     reported, and contradicted outright if any
 *     observation already exceeds X, proof or not.
 *   - "Novel" wording never publishable; malformed rows
 *     refused: wording/evidence/novel/proof out of
 *     range, n outside 1..1000000, any value outside
 *     0..1000000, min > median or median > max, or
 *     n == 1 with min/median/max not all equal.
 * Extra reported evidence never hurts (checked); a proof
 * flag is irrelevant outside the guaranteed wording and
 * never rescues a contradicted or typical claim.
 * Exhaustive grid: 5 wordings x 12 (claimed, min,
 * median, max, n) tuples x 16 evidence masks x proof
 * x novel. Row count, multiplied out in full:
 * 5 x 12 = 60, 60 x 16 = 960, 960 x 2 = 1920,
 * 1920 x 2 = 3840 rows, against an oracle that restates
 * the rules as a required-evidence mask plus a
 * hard-reason table, plus hand-computed fixtures.
 * Distinct from audit-21 (which average, over what),
 * audit-22 (rank set and ties) and audit-23 (zero count
 * in a finite sample): this is which order statistic a
 * wording names, and that no sample extreme is a bound.
 * Own code, libc only, no Python. Order statistics and
 * sample-versus-bound are classical prior art, surveyed
 * to avoid laundering, not claimed; no novelty/AGI
 * claim. Limits: synthetic rows, reads no registry or
 * claims file, caller classifies the wording and
 * supplies the order statistics (their correctness, the
 * median convention for even n, and whether the sample
 * is representative are not judged), a publishable
 * "up to" claim can still rest on one outlier -- the
 * denominator/distribution evidence is what lets a
 * reader see that -- and "proof" is a caller-supplied
 * flag whose proof is not checked here. Wording and
 * arithmetic invariants only; what is NOT established
 * by any publishable row: typicality of an extreme,
 * any bound on unobserved cases, or representativeness.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_UP_TO = 1, W_AS_LOW_AS = 2,
    W_TYPICAL = 3, W_GUARANTEED = 4, W_COUNT = 5
};

/* Reported-evidence bits, reused as missing-evidence
 * bits in the verdict. */
enum evidence {
    E_DENOMINATOR = 1u, E_WINDOW = 2u, E_SCOPE = 4u,
    E_DISTRIBUTION = 8u, E_ALL = 15u
};

/* Hard refusal reasons, above the evidence bits. */
enum reason {
    R_CONTRADICTED = 16u,  /* X is not the named statistic */
    R_SAMPLE_ONLY = 32u,   /* guarantee from sample alone */
    R_INSUFFICIENT_N = 64u,/* typical with n < 3 */
    R_NOVEL_WORDING = 128u,
    R_MALFORMED = 256u
};

struct claim {
    int wording;
    long claimed;
    long observed_min;
    long observed_median;
    long observed_max;
    long trials;
    unsigned evidence;
    int proof;
    int novel;
};

static int malformed(const struct claim *c)
{
    if (c->wording < 0 || c->wording >= W_COUNT
        || c->evidence > E_ALL
        || (c->novel != 0 && c->novel != 1)
        || (c->proof != 0 && c->proof != 1)
        || c->trials < 1 || c->trials > 1000000L
        || c->claimed < 0 || c->claimed > 1000000L
        || c->observed_min < 0
        || c->observed_min > 1000000L
        || c->observed_median < 0
        || c->observed_median > 1000000L
        || c->observed_max < 0
        || c->observed_max > 1000000L
        || c->observed_min > c->observed_median
        || c->observed_median > c->observed_max) {
        return 1;
    }
    if (c->trials == 1
        && (c->observed_min != c->observed_median
            || c->observed_median != c->observed_max)) {
        return 1;
    }
    return 0;
}

/* 0 = publishable as worded; otherwise missing-evidence
 * bits OR hard-reason bits. */
static unsigned audit_extremal(const struct claim *c)
{
    unsigned verdict;

    if (malformed(c)) {
        verdict = R_MALFORMED;
        if (c->novel == 1) {
            verdict |= R_NOVEL_WORDING;
        }
        return verdict;
    }
    if (c->novel == 1) {
        return R_NOVEL_WORDING;
    }

    switch (c->wording) {
    case W_PLAIN:
        return 0u;
    case W_UP_TO:
        verdict = (E_DENOMINATOR | E_WINDOW | E_SCOPE)
            & ~c->evidence;
        if (c->claimed != c->observed_max) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_AS_LOW_AS:
        verdict = (E_DENOMINATOR | E_WINDOW | E_SCOPE)
            & ~c->evidence;
        if (c->claimed != c->observed_min) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_TYPICAL:
        verdict = E_ALL & ~c->evidence;
        if (c->claimed != c->observed_median) {
            verdict |= R_CONTRADICTED;
        }
        if (c->trials < 3) {
            verdict |= R_INSUFFICIENT_N;
        }
        return verdict;
    default: /* W_GUARANTEED */
        verdict = E_SCOPE & ~c->evidence;
        if (c->observed_max > c->claimed) {
            verdict |= R_CONTRADICTED;
        }
        if (c->proof != 1) {
            verdict |= R_SAMPLE_ONLY;
        }
        return verdict;
    }
}

/* Oracle: restates the rules as a required-evidence mask
 * per wording plus a hard-reason table. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT] = {
        0u,
        E_DENOMINATOR | E_WINDOW | E_SCOPE,
        E_DENOMINATOR | E_WINDOW | E_SCOPE,
        E_ALL,
        E_SCOPE
    };
    unsigned verdict;

    if (malformed(c)) {
        return R_MALFORMED
            | (c->novel == 1 ? R_NOVEL_WORDING : 0u);
    }
    if (c->novel == 1) {
        return R_NOVEL_WORDING;
    }
    verdict = required[c->wording] & ~c->evidence;
    if ((c->wording == W_UP_TO
            && c->claimed != c->observed_max)
        || (c->wording == W_AS_LOW_AS
            && c->claimed != c->observed_min)
        || (c->wording == W_TYPICAL
            && c->claimed != c->observed_median)
        || (c->wording == W_GUARANTEED
            && c->observed_max > c->claimed)) {
        verdict |= R_CONTRADICTED;
    }
    if (c->wording == W_TYPICAL && c->trials < 3) {
        verdict |= R_INSUFFICIENT_N;
    }
    if (c->wording == W_GUARANTEED && c->proof != 1) {
        verdict |= R_SAMPLE_ONLY;
    }
    return verdict;
}

static int failures;

static void expect(const char *name, int wording,
                   long claimed, long mn, long med,
                   long mx, long n, unsigned evidence,
                   int proof, int novel, unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.claimed = claimed;
    c.observed_min = mn;
    c.observed_median = med;
    c.observed_max = mx;
    c.trials = n;
    c.evidence = evidence;
    c.proof = proof;
    c.novel = novel;
    got = audit_extremal(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    /* (claimed, min, median, max, n) tuples: each named
     * statistic hit and missed, n edges, degenerate and
     * million-scale rows. */
    static const long tuples[][5] = {
        {50, 10, 30, 50, 100},
        {30, 10, 30, 50, 100},
        {10, 10, 30, 50, 100},
        {60, 10, 30, 50, 100},
        {40, 10, 30, 50, 100},
        {30, 30, 30, 30, 1},
        {30, 10, 30, 50, 2},
        {30, 10, 30, 50, 3},
        {0, 0, 0, 0, 1000000},
        {1000000, 0, 500000, 1000000, 999},
        {5, 5, 7, 9, 10},
        {9, 5, 7, 9, 10}
    };
    const int tuple_count =
        (int)(sizeof tuples / sizeof tuples[0]);
    int wi, ti, proof, novel, rows = 0;
    unsigned evidence, bit;

    for (wi = 0; wi < W_COUNT; wi++) {
        for (ti = 0; ti < tuple_count; ti++) {
            for (evidence = 0u; evidence <= E_ALL;
                 evidence++) {
                for (proof = 0; proof <= 1; proof++) {
                    for (novel = 0; novel <= 1;
                         novel++) {
                        struct claim c;
                        unsigned got;

                        c.wording = wi;
                        c.claimed = tuples[ti][0];
                        c.observed_min = tuples[ti][1];
                        c.observed_median =
                            tuples[ti][2];
                        c.observed_max = tuples[ti][3];
                        c.trials = tuples[ti][4];
                        c.evidence = evidence;
                        c.proof = proof;
                        c.novel = novel;
                        got = audit_extremal(&c);
                        rows++;
                        if (got != oracle(&c)) {
                            printf("FAIL oracle w=%d"
                                   " t=%d ev=%u"
                                   " proof=%d novel=%d"
                                   " got=%u want=%u\n",
                                   wi, ti, evidence,
                                   proof, novel, got,
                                   oracle(&c));
                            failures++;
                        }
                        /* Novel wording never
                         * publishes. */
                        if (novel == 1 && got == 0u) {
                            printf("FAIL novel"
                                   " publishable\n");
                            failures++;
                        }
                        /* A guarantee never publishes
                         * from a sample alone. */
                        if (wi == W_GUARANTEED
                            && proof == 0 && got == 0u) {
                            printf("FAIL sample-only"
                                   " guarantee\n");
                            failures++;
                        }
                        /* Publishable typical is the
                         * median, never a relabelled
                         * extreme, with n >= 3. */
                        if (wi == W_TYPICAL && got == 0u
                            && (c.claimed
                                    != c.observed_median
                                || c.trials < 3)) {
                            printf("FAIL typical"
                                   " invariant\n");
                            failures++;
                        }
                        /* Publishable extremes are
                         * exactly the observed ones. */
                        if (wi == W_UP_TO && got == 0u
                            && c.claimed
                                   != c.observed_max) {
                            printf("FAIL up-to"
                                   " invariant\n");
                            failures++;
                        }
                        if (wi == W_AS_LOW_AS
                            && got == 0u
                            && c.claimed
                                   != c.observed_min) {
                            printf("FAIL as-low-as"
                                   " invariant\n");
                            failures++;
                        }
                        /* Monotonicity: more reported
                         * evidence never unpublishes. */
                        if (got == 0u) {
                            for (bit = 1u;
                                 bit <= E_DISTRIBUTION;
                                 bit <<= 1) {
                                struct claim d = c;
                                d.evidence =
                                    evidence | bit;
                                if (audit_extremal(&d)
                                    != 0u) {
                                    printf("FAIL"
                                           " monotonicity"
                                           " w=%d ev=%u"
                                           " bit=%u\n",
                                           wi, evidence,
                                           bit);
                                    failures++;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    /* 5 x 12 x 16 x 2 x 2 = 3840 (see header). */
    if (rows != 3840) {
        printf("FAIL row count %d want 3840\n", rows);
        failures++;
    }

    /* Hand-computed fixtures. */
    expect("plain, nothing reported",
           W_PLAIN, 99, 10, 30, 50, 100, 0u, 0, 0, 0u);
    expect("up to observed max, evidence reported",
           W_UP_TO, 50, 10, 30, 50, 100,
           E_DENOMINATOR | E_WINDOW | E_SCOPE, 0, 0, 0u);
    expect("up to 60 never observed",
           W_UP_TO, 60, 10, 30, 50, 100, E_ALL, 0, 0,
           R_CONTRADICTED);
    expect("up to 40 contradicted by observed 50",
           W_UP_TO, 40, 10, 30, 50, 100, E_ALL, 0, 0,
           R_CONTRADICTED);
    expect("up to max, nothing reported",
           W_UP_TO, 50, 10, 30, 50, 100, 0u, 0, 0,
           E_DENOMINATOR | E_WINDOW | E_SCOPE);
    expect("as low as observed min",
           W_AS_LOW_AS, 10, 10, 30, 50, 100,
           E_DENOMINATOR | E_WINDOW | E_SCOPE, 0, 0, 0u);
    expect("as low as 5 never observed",
           W_AS_LOW_AS, 5, 10, 30, 50, 100, E_ALL, 0, 0,
           R_CONTRADICTED);
    expect("typically the median, full evidence",
           W_TYPICAL, 30, 10, 30, 50, 100, E_ALL, 0, 0,
           0u);
    expect("typically the max is a cherry-pick",
           W_TYPICAL, 50, 10, 30, 50, 100, E_ALL, 0, 0,
           R_CONTRADICTED);
    expect("typically the min is a cherry-pick",
           W_TYPICAL, 10, 10, 30, 50, 100, E_ALL, 0, 0,
           R_CONTRADICTED);
    expect("typical, distribution unreported",
           W_TYPICAL, 30, 10, 30, 50, 100,
           E_DENOMINATOR | E_WINDOW | E_SCOPE, 0, 0,
           E_DISTRIBUTION);
    expect("typical from n=2 refused",
           W_TYPICAL, 30, 10, 30, 50, 2, E_ALL, 0, 0,
           R_INSUFFICIENT_N);
    expect("typical from n=3 edge ok",
           W_TYPICAL, 30, 10, 30, 50, 3, E_ALL, 0, 0,
           0u);
    expect("typical from n=1 refused",
           W_TYPICAL, 30, 30, 30, 30, 1, E_ALL, 0, 0,
           R_INSUFFICIENT_N);
    expect("guaranteed at most 60, proof + scope",
           W_GUARANTEED, 60, 10, 30, 50, 100, E_SCOPE,
           1, 0, 0u);
    expect("guaranteed from sample alone, n=100",
           W_GUARANTEED, 60, 10, 30, 50, 100, E_ALL,
           0, 0, R_SAMPLE_ONLY);
    expect("guaranteed from sample alone, n=1000000",
           W_GUARANTEED, 0, 0, 0, 0, 1000000, E_ALL,
           0, 0, R_SAMPLE_ONLY);
    expect("guaranteed at most 40, observed 50, proof",
           W_GUARANTEED, 40, 10, 30, 50, 100, E_SCOPE,
           1, 0, R_CONTRADICTED);
    expect("guaranteed, proof but scope unreported",
           W_GUARANTEED, 60, 10, 30, 50, 100, 0u,
           1, 0, E_SCOPE);
    expect("proof does not rescue typical cherry-pick",
           W_TYPICAL, 50, 10, 30, 50, 100, E_ALL, 1, 0,
           R_CONTRADICTED);
    expect("novel up-to claim, otherwise correct",
           W_UP_TO, 50, 10, 30, 50, 100, E_ALL, 0, 1,
           R_NOVEL_WORDING);
    expect("malformed wording",
           W_COUNT, 50, 10, 30, 50, 100, E_ALL, 0, 0,
           R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, 50, 10, 30, 50, 100, E_ALL + 1u,
           0, 0, R_MALFORMED);
    expect("median above max refused, not judged",
           W_TYPICAL, 30, 10, 60, 50, 100, E_ALL, 0, 0,
           R_MALFORMED);
    expect("n=1 with spread refused, not judged",
           W_UP_TO, 50, 10, 30, 50, 1, E_ALL, 0, 0,
           R_MALFORMED);
    expect("zero trials refused, not judged",
           W_UP_TO, 50, 10, 30, 50, 0, E_ALL, 0, 0,
           R_MALFORMED);
    expect("malformed and novel",
           -1, 50, 10, 30, 50, 100, E_ALL, 0, 1,
           R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("extremal_wording_audit24: %d"
               " failure(s)\n", failures);
        return 1;
    }
    printf("extremal_wording_audit24: ok (%d"
           " exhaustive rows vs oracle + fixtures)\n",
           rows);
    return 0;
}
