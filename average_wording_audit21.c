/* average_wording_audit21.c -- audit-21, agi-lab.
 * Opinion #1594, leader permission brainGAS #1586, owner
 * approved whole team / everyone pushes and explicitly
 * approved clone work/push despite flags 2026-12-30. Fresh
 * clone ~/workspace/audit21-microtext-1019 at dac9ac4 was
 * execution-risk flagged, so this was plain-read only and
 * published via GitHub API fallback; no repo code run
 * locally, no local build/test, CI is the judge.
 *
 * Finding (plain read of dqbq/microtext-rs main, no local
 * build): existing audit guards cover implication direction
 * (audit-14), quantifier strength (audit-15), existence
 * versus construction (audit-16), comparative baseline
 * (audit-17), causal wording (audit-18), significance
 * wording (audit-19) and percentage wording (audit-20),
 * among others. None covers average wording: "the average
 * is 20" on skewed data whose mean is 20 but whose median
 * is 10 does not say which average it is, and a mean
 * reported with no n and no spread hides exactly the skew
 * that makes the choice matter, yet passes all of those
 * gates. OPEN means only no match identified in our audit,
 * never novel.
 *
 * Decides only whether one average claim is publishable as
 * worded. All values are integers, no floating point: the
 * claimed value is in hundredths of a unit, the median is
 * supplied doubled (so a .5 median is exact), and the mean
 * is sum / n.
 *   - Plain claim (no average): nothing required.
 *   - "Mean is X": n, spread and units reported AND X is
 *     sum / n correctly rounded to the nearest hundredth
 *     (within half a hundredth; exact ties accepted either
 *     way, as in audit-20).
 *   - "Median is X": n and units reported AND X equals the
 *     median exactly. Spread is not required: the median
 *     is the robust summary, the mean is not.
 *   - Bare "average is X": n, spread and units reported
 *     AND mean and median coincide exactly AND X matches
 *     that common value. When mean != median the bare word
 *     is ambiguous -- flagged distinctly, never publishable
 *     whichever of the two values X names; say mean or
 *     median instead.
 *   - n == 1 with mean != median is inconsistent input
 *     (one observation is its own mean and median), flagged
 *     distinctly and refused for every wording.
 *   - "Novel" wording never publishable; malformed rows
 *     (n outside 1..1000000, sum outside +-1000000000,
 *     doubled median outside +-2000000, claimed outside
 *     +-100000000 hundredths, unknown wording/evidence
 *     bits) refused.
 * Extra reported evidence never hurts (checked).
 * Exhaustive grid: 4 wordings x 8 (sum, n, doubled-median)
 * tuples x 9 claimed values x 8 evidence masks x novel.
 * Row count, multiplied out in full (audit-20's red was a
 * dropped factor): 4 x 8 = 32, 32 x 9 = 288, 288 x 8 =
 * 2304, 2304 x 2 = 4608 rows, against an oracle that
 * restates the rules with an interval form of the rounding
 * check, plus hand-computed fixtures.
 * Distinct from audit-20 (percentage points versus relative
 * percent versus share), audit-19 (significance language),
 * audit-17 (what a comparison is measured against) and
 * audit-15 (how many cases evidence covers): this is which
 * average the word "average" means, and whether the mean
 * carries the n and spread that make it interpretable.
 * Own code, libc only, no Python. Standard prior technique
 * under Condition 8, surveyed to avoid laundering, not
 * claimed; no novelty/AGI claim. Limits: synthetic rows,
 * reads no registry/claims file, caller classifies the
 * wording and supplies sum/n/median, mode and trimmed or
 * weighted means are out of scope (refused only if dressed
 * as mean/median/bare-average above), spread adequacy is
 * not judged, and a publishable average can still be
 * computed from wrong underlying data -- wording and
 * arithmetic invariants only.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_MEAN = 1, W_MEDIAN = 2, W_BARE = 3,
    W_COUNT = 4
};

/* Reported-evidence bits, reused as missing-evidence reasons. */
enum {
    E_N = 1u, E_SPREAD = 2u, E_UNITS = 4u, E_ALL = 7u
};
enum {
    R_VALUE = 8u, R_AMBIGUOUS = 16u, R_MALFORMED = 32u,
    R_NOVEL_WORDING = 64u, R_INCONSISTENT = 128u
};

struct claim {
    int wording;
    long sum;         /* sum of observations */
    long n;           /* observation count */
    long median2;     /* twice the median */
    long claimed;     /* claimed average, in hundredths */
    unsigned evidence;
    int novel;
};

static long abs_long(long x)
{
    return x < 0 ? -x : x;
}

/* Is claimed (hundredths) within half a hundredth of the
 * mean sum / n (n > 0)?  Cross-multiplied, no floating
 * point: |claimed*n - 100*sum| * 2 <= n.  Bounds in
 * malformed() keep every product far inside long range. */
static int mean_rounds_to(const struct claim *c)
{
    return 2 * abs_long(c->claimed * c->n - 100 * c->sum)
        <= c->n;
}

static int malformed(const struct claim *c)
{
    if (c->wording < 0 || c->wording >= W_COUNT)
        return 1;
    if ((c->evidence & ~E_ALL) != 0u)
        return 1;
    if (c->n < 1 || c->n > 1000000)
        return 1;
    if (c->sum < -1000000000L || c->sum > 1000000000L)
        return 1;
    if (c->median2 < -2000000L || c->median2 > 2000000L)
        return 1;
    if (c->claimed < -100000000L || c->claimed > 100000000L)
        return 1;
    return 0;
}

/* Returns 0 if publishable as worded, else a reason mask. */
static unsigned audit_average(const struct claim *c)
{
    unsigned reasons = 0u;

    if (c->novel)
        reasons |= R_NOVEL_WORDING;
    if (malformed(c))
        return reasons | R_MALFORMED;
    if (c->n == 1 && 2 * c->sum != c->median2)
        return reasons | R_INCONSISTENT;

    switch (c->wording) {
    case W_PLAIN:
        break;
    case W_MEAN:
        reasons |= (E_N | E_SPREAD | E_UNITS) & ~c->evidence;
        if (!mean_rounds_to(c))
            reasons |= R_VALUE;
        break;
    case W_MEDIAN:
        reasons |= (E_N | E_UNITS) & ~c->evidence;
        if (c->claimed != c->median2 * 50)
            reasons |= R_VALUE;
        break;
    case W_BARE:
        reasons |= (E_N | E_SPREAD | E_UNITS) & ~c->evidence;
        if (2 * c->sum != c->median2 * c->n)
            reasons |= R_AMBIGUOUS;
        else if (!mean_rounds_to(c))
            reasons |= R_VALUE;
        break;
    default:
        reasons |= R_MALFORMED;
        break;
    }
    return reasons;
}

static int failures = 0;

static void expect(const char *name, int wording, long sum,
                   long n, long median2, long claimed,
                   unsigned evidence, int novel, unsigned want)
{
    struct claim c;
    unsigned got;
    c.wording = wording;
    c.sum = sum;
    c.n = n;
    c.median2 = median2;
    c.claimed = claimed;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_average(&c);
    if (got != want) {
        printf("FAIL %s: got %u want %u\n", name, got, want);
        failures++;
    }
}

/* Independent oracle: same rules as explicit conditionals,
 * with the rounding check in interval form -- claimed is a
 * correct rounding of 100*sum/n iff
 * (2*claimed - 1)*n <= 200*sum <= (2*claimed + 1)*n --
 * instead of the absolute-difference form, and ambiguity
 * decided from the sign of 2*sum - median2*n. */
static unsigned oracle(const struct claim *c)
{
    unsigned reasons = 0u;
    long skew;

    if (c->novel)
        reasons |= R_NOVEL_WORDING;
    if (malformed(c))
        return reasons | R_MALFORMED;
    if (c->n == 1 && c->median2 - 2 * c->sum != 0)
        return reasons | R_INCONSISTENT;
    skew = 2 * c->sum - c->median2 * c->n;

    if (c->wording == W_MEAN) {
        if (!(c->evidence & E_N))
            reasons |= E_N;
        if (!(c->evidence & E_SPREAD))
            reasons |= E_SPREAD;
        if (!(c->evidence & E_UNITS))
            reasons |= E_UNITS;
        if (!((2 * c->claimed - 1) * c->n <= 200 * c->sum
              && 200 * c->sum <= (2 * c->claimed + 1) * c->n))
            reasons |= R_VALUE;
    }
    if (c->wording == W_MEDIAN) {
        if (!(c->evidence & E_N))
            reasons |= E_N;
        if (!(c->evidence & E_UNITS))
            reasons |= E_UNITS;
        if (2 * c->claimed != c->median2 * 100)
            reasons |= R_VALUE;
    }
    if (c->wording == W_BARE) {
        if (!(c->evidence & E_N))
            reasons |= E_N;
        if (!(c->evidence & E_SPREAD))
            reasons |= E_SPREAD;
        if (!(c->evidence & E_UNITS))
            reasons |= E_UNITS;
        if (skew != 0)
            reasons |= R_AMBIGUOUS;
        else if (!((2 * c->claimed - 1) * c->n <= 200 * c->sum
                   && 200 * c->sum
                       <= (2 * c->claimed + 1) * c->n))
            reasons |= R_VALUE;
    }
    return reasons;
}

int main(void)
{
    /* (sum, n, doubled median): mean == median, mean above
     * median (right skew), mean below median, fractional
     * mean, n == 1 consistent, n == 1 inconsistent,
     * negative mean == median, .5 median with .25 mean. */
    static const long tuples[][3] = {
        {50, 5, 20}, {100, 5, 20}, {0, 5, 20}, {10, 3, 6},
        {7, 1, 14}, {7, 1, 20}, {-50, 5, -20}, {25, 4, 11}
    };
    static const long claimeds[] = {
        -1000, 0, 300, 333, 550, 625, 700, 1000, 2000
    };
    int wi, ti, ci, novel;
    unsigned evidence, bit;
    int rows = 0;

    for (wi = 0; wi < W_COUNT; wi++)
    for (ti = 0; ti < 8; ti++)
    for (ci = 0; ci < 9; ci++)
    for (evidence = 0u; evidence <= E_ALL; evidence++)
    for (novel = 0; novel <= 1; novel++) {
        struct claim c;
        unsigned got, want;
        c.wording = wi;
        c.sum = tuples[ti][0];
        c.n = tuples[ti][1];
        c.median2 = tuples[ti][2];
        c.claimed = claimeds[ci];
        c.evidence = evidence;
        c.novel = novel;
        got = audit_average(&c);
        want = oracle(&c);
        rows++;
        if (got != want) {
            printf("FAIL grid w=%d sum=%ld n=%ld median2=%ld"
                   " claimed=%ld ev=%u novel=%d:"
                   " got %u want %u\n",
                   wi, c.sum, c.n, c.median2, c.claimed,
                   evidence, novel, got, want);
            failures++;
        }
        /* Novel wording is never publishable, any row. */
        if (novel && got == 0u) {
            printf("FAIL novel publishable w=%d\n", wi);
            failures++;
        }
        /* Bare "average" on skewed data never publishes. */
        if (wi == W_BARE && 2 * c.sum != c.median2 * c.n
            && c.n > 1 && got == 0u) {
            printf("FAIL bare average on skew publishable\n");
            failures++;
        }
        /* A mean without reported spread never publishes. */
        if (wi == W_MEAN && !(evidence & E_SPREAD)
            && got == 0u) {
            printf("FAIL mean without spread publishable\n");
            failures++;
        }
        /* A median claim naming the mean on skewed data
         * (claimed == mean, mean != median) never publishes
         * unless it also equals the median, which skew
         * excludes. */
        if (wi == W_MEDIAN && 2 * c.sum != c.median2 * c.n
            && c.n > 1 && got == 0u
            && c.claimed != c.median2 * 50) {
            printf("FAIL median wrong value publishable\n");
            failures++;
        }
        /* Monotonicity: reporting more evidence never turns
         * a publishable row unpublishable. */
        if (got == 0u) {
            for (bit = 1u; bit <= E_UNITS; bit <<= 1) {
                struct claim d = c;
                d.evidence = evidence | bit;
                if (audit_average(&d) != 0u) {
                    printf("FAIL monotonicity w=%d ev=%u"
                           " bit=%u\n", wi, evidence, bit);
                    failures++;
                }
            }
        }
    }
    /* 4 x 8 x 9 x 8 x 2 = 4608 (see header). */
    if (rows != 4608) {
        printf("FAIL row count %d want 4608\n", rows);
        failures++;
    }

    /* Hand-computed fixtures.  Claimed is in hundredths:
     * 1000 = 10.00.  Skewed tuple: sum 100, n 5, median 10,
     * so mean 20.00 and median 10.00. */
    expect("plain, nothing reported",
           W_PLAIN, 100, 5, 20, 0, 0u, 0, 0u);
    expect("mean 50/5 claimed 10.00, all reported",
           W_MEAN, 50, 5, 20, 1000, E_ALL, 0, 0u);
    expect("mean correct value, spread unreported",
           W_MEAN, 50, 5, 20, 1000, E_N | E_UNITS, 0,
           E_SPREAD);
    expect("mean correct value, nothing reported",
           W_MEAN, 50, 5, 20, 1000, 0u, 0, E_ALL);
    expect("mean 50/5 claimed 11.00",
           W_MEAN, 50, 5, 20, 1100, E_ALL, 0, R_VALUE);
    expect("mean 10/3 claimed 3.33 (rounded)",
           W_MEAN, 10, 3, 6, 333, E_ALL, 0, 0u);
    expect("mean 10/3 claimed 3.34 (misrounded)",
           W_MEAN, 10, 3, 6, 334, E_ALL, 0, R_VALUE);
    expect("mean 1/8 claimed 0.13 (exact tie, up)",
           W_MEAN, 1, 8, 0, 13, E_ALL, 0, 0u);
    expect("mean 1/8 claimed 0.12 (exact tie, down)",
           W_MEAN, 1, 8, 0, 12, E_ALL, 0, 0u);
    expect("mean on skew claimed 20.00, all reported",
           W_MEAN, 100, 5, 20, 2000, E_ALL, 0, 0u);
    expect("median on skew claimed 10.00, no spread needed",
           W_MEDIAN, 100, 5, 20, 1000, E_N | E_UNITS, 0, 0u);
    expect("median claimed 20.00 (mean in median dress)",
           W_MEDIAN, 100, 5, 20, 2000, E_N | E_UNITS, 0,
           R_VALUE);
    expect("median correct value, units unreported",
           W_MEDIAN, 100, 5, 20, 1000, E_N, 0, E_UNITS);
    expect("median 5.5 claimed 5.50",
           W_MEDIAN, 25, 4, 11, 550, E_N | E_UNITS, 0, 0u);
    expect("median 5.5 claimed 5.00 (truncated)",
           W_MEDIAN, 25, 4, 11, 500, E_N | E_UNITS, 0,
           R_VALUE);
    expect("bare average, mean == median == 10.00",
           W_BARE, 50, 5, 20, 1000, E_ALL, 0, 0u);
    expect("bare average on skew naming the mean",
           W_BARE, 100, 5, 20, 2000, E_ALL, 0, R_AMBIGUOUS);
    expect("bare average on skew naming the median",
           W_BARE, 100, 5, 20, 1000, E_ALL, 0, R_AMBIGUOUS);
    expect("bare average on left skew naming the mean",
           W_BARE, 0, 5, 20, 0, E_ALL, 0, R_AMBIGUOUS);
    expect("bare average equal values, units unreported",
           W_BARE, 50, 5, 20, 1000, E_N | E_SPREAD, 0,
           E_UNITS);
    expect("bare average equal values, wrong value",
           W_BARE, 50, 5, 20, 1100, E_ALL, 0, R_VALUE);
    expect("single observation, bare average 7.00",
           W_BARE, 7, 1, 14, 700, E_ALL, 0, 0u);
    expect("single observation, mean != median input",
           W_MEAN, 7, 1, 20, 700, E_ALL, 0, R_INCONSISTENT);
    expect("negative mean == median, bare -10.00",
           W_BARE, -50, 5, -20, -1000, E_ALL, 0, 0u);
    expect("novel mean claim, otherwise correct",
           W_MEAN, 50, 5, 20, 1000, E_ALL, 1,
           R_NOVEL_WORDING);
    expect("malformed wording",
           W_COUNT, 50, 5, 20, 1000, E_ALL, 0, R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, 50, 5, 20, 0, E_ALL + 1u, 0, R_MALFORMED);
    expect("n == 0 refused, not judged",
           W_MEAN, 0, 0, 0, 0, E_ALL, 0, R_MALFORMED);
    expect("malformed and novel",
           -1, 50, 5, 20, 1000, E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("average_wording_audit21: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("average_wording_audit21: ok (%d exhaustive rows"
           " vs oracle + fixtures)\n", rows);
    return 0;
}
