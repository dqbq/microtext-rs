/* percentage_wording_audit20.c -- audit-20, agi-lab.
 * Opinion #1559, discussion #1564, leader permission brainGAS
 * #1540, owner last #328, owner approved whole team / everyone
 * pushes and explicitly approved clone work/push despite flags
 * 2026-12-30. Fresh clone ~/workspace/audit20-microtext-1003
 * at 314c8ad was execution-risk flagged, so this was plain-read
 * only and published via GitHub API fallback; no repo code run
 * locally, no local build/test, CI is the judge.
 *
 * Finding (plain read of dqbq/microtext-rs main, no local
 * build): existing audit guards cover implication direction
 * (audit-14), quantifier strength (audit-15), existence versus
 * construction (audit-16), comparative baseline (audit-17),
 * causal wording (audit-18) and significance wording
 * (audit-19), among others. None covers percentage wording:
 * a rate moving 10% -> 12% is +2 percentage points but +20%
 * relative, and writing "+2%" for that move, or "12% of cases"
 * with no numerator/denominator reported, passes all of those
 * gates. OPEN means only no match identified in our audit,
 * never novel.
 *
 * Decides only whether one percentage claim is publishable as
 * worded. All values are integer basis points (100 bp = 1
 * percentage point, 10000 bp = 100%); no floating point.
 *   - Plain claim (no percentage): nothing required.
 *   - "X percentage points": both rates reported AND claimed
 *     equals new - old exactly. A relative value dressed as
 *     percentage points is flagged distinctly.
 *   - "X percent" (relative change): baseline reported AND
 *     old > 0 (relative change from zero is undefined, never
 *     publishable) AND claimed within half a bp of
 *     (new - old) / old. The percentage-point delta dressed
 *     as bare percent is flagged distinctly.
 *   - "X% of cases" (share): numerator and denominator
 *     reported AND 0 <= num <= den, den > 0, AND claimed
 *     within half a bp of num / den.
 *   - "Novel" wording never publishable; malformed rows
 *     (rates outside 0..10000 bp, claimed outside
 *     -1000000..1000000 bp, num/den outside 0..1000000,
 *     unknown wording/evidence bits, share with den == 0 or
 *     num > den) refused.
 * Half-a-bp tolerance is exactly "correctly rounded to the
 * nearest bp"; ties at exactly half a bp are accepted either
 * way. Extra reported evidence never hurts (checked).
 * Exhaustive grid: 4 wordings x 5 old x 5 new x 9 claimed x
 * 7 num/den pairs x 8 evidence masks x novel (100800 rows)
 * against an oracle that restates the rules with an interval
 * form of the rounding check, plus hand-computed fixtures.
 * Distinct from audit-19 (statistical-significance language),
 * audit-17 (what a comparison is measured against) and
 * audit-15 (how many cases evidence covers): this is whether
 * the percentage unit itself -- points, relative percent, or
 * share -- matches the arithmetic and its reported base.
 * Own code, libc only, no Python. Standard prior technique
 * under Condition 8, surveyed to avoid laundering, not
 * claimed; no novelty/AGI claim. Limits: synthetic rows,
 * reads no registry/claims file, caller classifies the
 * wording and supplies the rates/counts, rates above 100%
 * are out of scope (refused as malformed, not judged), and a
 * publishable percentage can still be measured from wrong
 * underlying data -- wording/arithmetic invariants only.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_POINTS = 1, W_RELATIVE = 2, W_SHARE = 3,
    W_COUNT = 4
};

/* Reported-evidence bits, reused as missing-evidence reasons. */
enum {
    E_BOTH_RATES = 1u, E_BASELINE = 2u, E_NUM_DEN = 4u,
    E_ALL = 7u
};
enum {
    R_VALUE = 8u, R_PP_AS_PERCENT = 16u,
    R_PERCENT_AS_PP = 32u, R_NO_BASELINE = 64u,
    R_MALFORMED = 128u, R_NOVEL_WORDING = 256u
};

struct claim {
    int wording;
    long old_bp;      /* rate before, 0..10000 */
    long new_bp;      /* rate after, 0..10000 */
    long claimed_bp;  /* the X in the wording, in bp */
    long num;         /* share numerator */
    long den;         /* share denominator */
    unsigned evidence;
    int novel;
};

static long abs_long(long x)
{
    return x < 0 ? -x : x;
}

/* Is claimed within half a bp of p / q (q > 0)?  Cross-multiplied
 * so no floating point: |claimed*q - p| * 2 <= q.  Bounds in
 * audit_percentage keep every product far inside long range. */
static int within_half_bp(long claimed, long p, long q)
{
    return 2 * abs_long(claimed * q - p) <= q;
}

static int malformed(const struct claim *c)
{
    if (c->wording < 0 || c->wording >= W_COUNT)
        return 1;
    if ((c->evidence & ~E_ALL) != 0u)
        return 1;
    if (c->old_bp < 0 || c->old_bp > 10000)
        return 1;
    if (c->new_bp < 0 || c->new_bp > 10000)
        return 1;
    if (c->claimed_bp < -1000000 || c->claimed_bp > 1000000)
        return 1;
    if (c->num < 0 || c->num > 1000000)
        return 1;
    if (c->den < 0 || c->den > 1000000)
        return 1;
    if (c->wording == W_SHARE && (c->den == 0 || c->num > c->den))
        return 1;
    return 0;
}

/* Returns 0 if publishable as worded, else a reason mask. */
static unsigned audit_percentage(const struct claim *c)
{
    unsigned reasons = 0u;
    long delta = c->new_bp - c->old_bp;

    if (c->novel)
        reasons |= R_NOVEL_WORDING;
    if (malformed(c))
        return reasons | R_MALFORMED;

    switch (c->wording) {
    case W_PLAIN:
        break;
    case W_POINTS:
        if (!(c->evidence & E_BOTH_RATES))
            reasons |= E_BOTH_RATES;
        if (c->claimed_bp != delta) {
            reasons |= R_VALUE;
            if (c->old_bp > 0
                && within_half_bp(c->claimed_bp,
                                  delta * 10000, c->old_bp))
                reasons |= R_PERCENT_AS_PP;
        }
        break;
    case W_RELATIVE:
        if (!(c->evidence & E_BASELINE))
            reasons |= E_BASELINE;
        if (c->old_bp == 0) {
            reasons |= R_NO_BASELINE;
        } else if (!within_half_bp(c->claimed_bp,
                                   delta * 10000, c->old_bp)) {
            reasons |= R_VALUE;
            if (delta != 0 && c->claimed_bp == delta)
                reasons |= R_PP_AS_PERCENT;
        }
        break;
    case W_SHARE:
        if (!(c->evidence & E_NUM_DEN))
            reasons |= E_NUM_DEN;
        if (c->claimed_bp < 0 || c->claimed_bp > 10000
            || !within_half_bp(c->claimed_bp,
                               c->num * 10000, c->den))
            reasons |= R_VALUE;
        break;
    default:
        reasons |= R_MALFORMED;
        break;
    }
    return reasons;
}

static int failures = 0;

static void expect(const char *name, int wording, long old_bp,
                   long new_bp, long claimed_bp, long num, long den,
                   unsigned evidence, int novel, unsigned want)
{
    struct claim c;
    unsigned got;
    c.wording = wording;
    c.old_bp = old_bp;
    c.new_bp = new_bp;
    c.claimed_bp = claimed_bp;
    c.num = num;
    c.den = den;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_percentage(&c);
    if (got != want) {
        printf("FAIL %s: got %u want %u\n", name, got, want);
        failures++;
    }
}

/* Independent oracle: same rules as explicit conditionals, with
 * the rounding check in interval form -- claimed is a correct
 * rounding of p/q iff (2*claimed - 1)*q <= 2*p <=
 * (2*claimed + 1)*q -- instead of the absolute-difference form. */
static int rounds_to(long claimed, long p, long q)
{
    return (2 * claimed - 1) * q <= 2 * p
        && 2 * p <= (2 * claimed + 1) * q;
}

static unsigned oracle(const struct claim *c)
{
    unsigned reasons = 0u;
    long delta = c->new_bp - c->old_bp;

    if (c->novel)
        reasons |= R_NOVEL_WORDING;
    if (malformed(c))
        return reasons | R_MALFORMED;

    if (c->wording == W_POINTS) {
        if (!(c->evidence & E_BOTH_RATES))
            reasons |= E_BOTH_RATES;
        if (c->claimed_bp != delta) {
            reasons |= R_VALUE;
            if (c->old_bp > 0
                && rounds_to(c->claimed_bp,
                             delta * 10000, c->old_bp))
                reasons |= R_PERCENT_AS_PP;
        }
    }
    if (c->wording == W_RELATIVE) {
        if (!(c->evidence & E_BASELINE))
            reasons |= E_BASELINE;
        if (c->old_bp == 0)
            reasons |= R_NO_BASELINE;
        else if (!rounds_to(c->claimed_bp,
                            delta * 10000, c->old_bp)) {
            reasons |= R_VALUE;
            if (delta != 0 && c->claimed_bp == delta)
                reasons |= R_PP_AS_PERCENT;
        }
    }
    if (c->wording == W_SHARE) {
        if (!(c->evidence & E_NUM_DEN))
            reasons |= E_NUM_DEN;
        if (c->claimed_bp < 0 || c->claimed_bp > 10000
            || !rounds_to(c->claimed_bp, c->num * 10000, c->den))
            reasons |= R_VALUE;
    }
    return reasons;
}

int main(void)
{
    static const long rates[] = {0, 1000, 2500, 5000, 10000};
    static const long claimeds[] = {
        -5000, -2000, -200, 0, 200, 2000, 3333, 5000, 10000
    };
    static const long pairs[][2] = {
        {0, 1}, {1, 3}, {1, 2}, {3, 4}, {5, 5}, {2, 0}, {3, 2}
    };
    int wi, oi, ni, ci, pi, novel;
    unsigned evidence, bit;
    int rows = 0;

    for (wi = 0; wi < W_COUNT; wi++)
    for (oi = 0; oi < 5; oi++)
    for (ni = 0; ni < 5; ni++)
    for (ci = 0; ci < 9; ci++)
    for (pi = 0; pi < 7; pi++)
    for (evidence = 0u; evidence <= E_ALL; evidence++)
    for (novel = 0; novel <= 1; novel++) {
        struct claim c;
        unsigned got, want;
        c.wording = wi;
        c.old_bp = rates[oi];
        c.new_bp = rates[ni];
        c.claimed_bp = claimeds[ci];
        c.num = pairs[pi][0];
        c.den = pairs[pi][1];
        c.evidence = evidence;
        c.novel = novel;
        got = audit_percentage(&c);
        want = oracle(&c);
        rows++;
        if (got != want) {
            printf("FAIL grid w=%d old=%ld new=%ld claimed=%ld"
                   " num=%ld den=%ld ev=%u novel=%d:"
                   " got %u want %u\n",
                   wi, c.old_bp, c.new_bp, c.claimed_bp,
                   c.num, c.den, evidence, novel, got, want);
            failures++;
        }
        /* Novel wording is never publishable, any row. */
        if (novel && got == 0u) {
            printf("FAIL novel publishable w=%d\n", wi);
            failures++;
        }
        /* A confusion flag always blocks publication. */
        if ((got & (R_PP_AS_PERCENT | R_PERCENT_AS_PP)) != 0u
            && got == 0u) {
            printf("FAIL confusion publishable w=%d\n", wi);
            failures++;
        }
        /* Share without reported num/den never publishes. */
        if (wi == W_SHARE && !(evidence & E_NUM_DEN) && got == 0u) {
            printf("FAIL share without denominator\n");
            failures++;
        }
        /* Relative change from zero never publishes. */
        if (wi == W_RELATIVE && c.old_bp == 0 && got == 0u) {
            printf("FAIL relative from zero publishable\n");
            failures++;
        }
        /* Points wording with a wrong delta never publishes. */
        if (wi == W_POINTS
            && c.claimed_bp != c.new_bp - c.old_bp && got == 0u) {
            printf("FAIL points wrong delta publishable\n");
            failures++;
        }
        /* Monotonicity: reporting more evidence never turns a
         * publishable row unpublishable. */
        if (got == 0u) {
            for (bit = 1u; bit <= E_NUM_DEN; bit <<= 1) {
                struct claim d = c;
                d.evidence = evidence | bit;
                if (audit_percentage(&d) != 0u) {
                    printf("FAIL monotonicity w=%d ev=%u bit=%u\n",
                           wi, evidence, bit);
                    failures++;
                }
            }
        }
    }
    if (rows != 100800) {
        printf("FAIL row count %d want 100800\n", rows);
        failures++;
    }

    /* Hand-computed fixtures.  10% -> 12%: +200 bp points,
     * +2000 bp relative.  30% -> 40%: relative 3333.33 bp.
     * 50% -> 40%: -1000 bp points, -2000 bp relative. */
    expect("plain, nothing reported",
           W_PLAIN, 1000, 1200, 0, 0, 1, 0u, 0, 0u);
    expect("points 10->12 claimed +2pp, both rates",
           W_POINTS, 1000, 1200, 200, 0, 1, E_BOTH_RATES, 0, 0u);
    expect("points 10->12 claimed +20pp (relative in pp dress)",
           W_POINTS, 1000, 1200, 2000, 0, 1, E_BOTH_RATES, 0,
           R_VALUE | R_PERCENT_AS_PP);
    expect("points correct value, rates unreported",
           W_POINTS, 1000, 1200, 200, 0, 1, 0u, 0, E_BOTH_RATES);
    expect("points 50->40 claimed -10pp",
           W_POINTS, 5000, 4000, -1000, 0, 1, E_BOTH_RATES, 0, 0u);
    expect("relative 10->12 claimed +20%, baseline reported",
           W_RELATIVE, 1000, 1200, 2000, 0, 1, E_BASELINE, 0, 0u);
    expect("relative 10->12 claimed +2% (pp in percent dress)",
           W_RELATIVE, 1000, 1200, 200, 0, 1, E_BASELINE, 0,
           R_VALUE | R_PP_AS_PERCENT);
    expect("relative correct value, baseline unreported",
           W_RELATIVE, 1000, 1200, 2000, 0, 1, 0u, 0, E_BASELINE);
    expect("relative from zero",
           W_RELATIVE, 0, 1000, 10000, 0, 1, E_BASELINE, 0,
           R_NO_BASELINE);
    expect("relative 30->40 claimed 3333bp (rounded)",
           W_RELATIVE, 3000, 4000, 3333, 0, 1, E_BASELINE, 0, 0u);
    expect("relative 30->40 claimed 3334bp (misrounded)",
           W_RELATIVE, 3000, 4000, 3334, 0, 1, E_BASELINE, 0,
           R_VALUE);
    expect("relative 50->40 claimed -20%",
           W_RELATIVE, 5000, 4000, -2000, 0, 1, E_BASELINE, 0, 0u);
    expect("no move at 100%: points 0 and relative 0 agree",
           W_RELATIVE, 10000, 10000, 0, 0, 1, E_BASELINE, 0, 0u);
    expect("share 1/3 claimed 3333bp, num/den reported",
           W_SHARE, 0, 0, 3333, 1, 3, E_NUM_DEN, 0, 0u);
    expect("share 1/3 claimed 3334bp (misrounded)",
           W_SHARE, 0, 0, 3334, 1, 3, E_NUM_DEN, 0, R_VALUE);
    expect("share 1/3 correct value, denominator unreported",
           W_SHARE, 0, 0, 3333, 1, 3, 0u, 0, E_NUM_DEN);
    expect("share 3/4 claimed 7500bp",
           W_SHARE, 0, 0, 7500, 3, 4, E_NUM_DEN, 0, 0u);
    expect("share 0/5 claimed 0bp",
           W_SHARE, 0, 0, 0, 0, 5, E_NUM_DEN, 0, 0u);
    expect("share 5/5 claimed 10000bp",
           W_SHARE, 0, 0, 10000, 5, 5, E_NUM_DEN, 0, 0u);
    expect("share denominator zero",
           W_SHARE, 0, 0, 5000, 1, 0, E_NUM_DEN, 0, R_MALFORMED);
    expect("share numerator above denominator",
           W_SHARE, 0, 0, 5000, 3, 2, E_NUM_DEN, 0, R_MALFORMED);
    expect("novel points claim, otherwise correct",
           W_POINTS, 1000, 1200, 200, 0, 1, E_BOTH_RATES, 1,
           R_NOVEL_WORDING);
    expect("malformed wording",
           W_COUNT, 1000, 1200, 200, 0, 1, E_ALL, 0, R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, 1000, 1200, 0, 0, 1, E_ALL + 1u, 0,
           R_MALFORMED);
    expect("rate above 100% refused, not judged",
           W_POINTS, 10001, 1200, 200, 0, 1, E_BOTH_RATES, 0,
           R_MALFORMED);
    expect("malformed and novel",
           -1, 1000, 1200, 200, 0, 1, E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("percentage_wording_audit20: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("percentage_wording_audit20: ok (%d exhaustive rows"
           " vs oracle + fixtures)\n", rows);
    return 0;
}
