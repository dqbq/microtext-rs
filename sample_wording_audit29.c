/* sample_wording_audit29.c -- audit-29, agi-lab.
 * Leader permission #1965, owner explicitly approved
 * clone work/push despite flags 2026-12-30. Fresh
 * clone ~/workspace/audit29-microtext-1259; no local
 * build/test, CI is the judge.
 *
 * Finding: audit-25 majority wording judges a majority
 * inside a stated population, and audit-20 percentage
 * wording judges a percentage's denominator. Neither
 * covers the sample-to-population step: "60% of our
 * 100 respondents" sold as "most voters", a point
 * estimate sold as an exact population share, or a
 * sample share that does not even match the reported
 * count. OPEN means only no match identified in our
 * audit, never novel.
 *
 * Decides only whether one sample-family claim is
 * publishable as worded. Integers only: sample_n,
 * sample_yes (count in sample), estimate (claimed
 * share, permille), margin (permille).
 *   - Plain claim: nothing required.
 *   - "60% of respondents" (sample share): sample and
 *     method evidence; estimate must be the sample
 *     share rounded to the nearest permille (either
 *     way at an exact half). A weighted population
 *     estimate is a different number and contradicts
 *     this wording even when it is honest elsewhere.
 *   - "About 60% of voters" (population estimate):
 *     sample, population, margin and method evidence;
 *     margin >= 1. Zero margin is an exact claim
 *     laundered as an estimate. The estimate may
 *     differ from the raw sample share (weighting);
 *     that difference alone does not contradict it.
 *   - "Most voters" (population majority): same
 *     evidence; margin >= 1 and estimate - margin
 *     > 500. A lower bound of exactly 500 is half,
 *     not a majority, and a sample majority whose
 *     interval crosses 500 publishes the sample
 *     wording and contradicts this one.
 *   - "Exactly 60% of voters" (population exact):
 *     sample, population, method and census evidence;
 *     margin == 0 and estimate is the enumerated
 *     share rounded to the nearest permille. A
 *     nonzero margin contradicts exactness however
 *     large the sample; sampling alone, without a
 *     census, never licenses exact population wording.
 * Extra reported evidence never hurts. Evidence is
 * what is reported; numbers are supplied by the
 * caller either way and judged as supplied.
 *   - "Novel" wording never publishable; malformed
 *     rows refused, not judged: wording/evidence/
 *     novel out of range, sample_n outside
 *     1..1000000, sample_yes outside 0..sample_n,
 *     estimate or margin outside 0..1000.
 * Exhaustive grid: 5 wordings x 18 tuples x 32
 * evidence masks x novel. Row count, multiplied out
 * in full: 5 x 18 = 90, 90 x 32 = 2880, 2880 x 2 =
 * 5760 rows, against an oracle that restates the
 * rules as a required-evidence mask plus arithmetic
 * predicates, plus hand-computed fixtures.
 * Distinct from audit-25 (majority inside a stated
 * population), audit-20 (percentage denominator) and
 * audit-19 (significance wording): this is which
 * population a share is about, and whether an
 * interval still clears half. Own code, libc only,
 * no Python. Sampling, margins of error and censuses
 * are classical prior art, surveyed to avoid
 * laundering, not claimed; no novelty/AGI claim.
 * Limits: synthetic rows, reads no registry or claims
 * file, caller classifies the wording and supplies
 * the numbers (whether the sample is representative,
 * the margin's confidence level and design effect,
 * nonresponse bias, whether weighting is sound, and
 * whether a claimed census really enumerated everyone
 * are not judged). Wording and arithmetic invariants
 * only; what is NOT established by any publishable
 * row: that the population share is near the estimate,
 * or that a majority truly holds.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_SAMPLE = 1, W_ESTIMATE = 2,
    W_MAJORITY = 3, W_EXACT = 4, W_COUNT = 5
};

/* Reported-evidence bits, reused as missing-evidence
 * bits in the verdict. */
enum evidence {
    E_SAMPLE = 1u, E_POPULATION = 2u, E_MARGIN = 4u,
    E_METHOD = 8u, E_CENSUS = 16u, E_ALL = 31u
};

/* Hard refusal reasons, above the evidence bits. */
enum reason {
    R_CONTRADICTED = 32u,  /* numbers deny wording */
    R_NOVEL_WORDING = 64u,
    R_MALFORMED = 128u
};

struct claim {
    int wording;
    long sample_n;
    long sample_yes;
    long estimate;  /* permille */
    long margin;    /* permille */
    unsigned evidence;
    int novel;
};

static int malformed(const struct claim *c)
{
    if (c->wording < 0 || c->wording >= W_COUNT
        || c->evidence > E_ALL
        || (c->novel != 0 && c->novel != 1)
        || c->sample_n < 1 || c->sample_n > 1000000L
        || c->sample_yes < 0
        || c->sample_yes > c->sample_n
        || c->estimate < 0 || c->estimate > 1000L
        || c->margin < 0 || c->margin > 1000L) {
        return 1;
    }
    return 0;
}

/* Estimate is sample_yes/sample_n rounded to the
 * nearest permille, either way at an exact half:
 * |estimate*n - yes*1000| * 2 <= n. Products fit in
 * long: estimate*n <= 1000*1000000. */
static int share_matches(const struct claim *c)
{
    long diff = c->estimate * c->sample_n
        - c->sample_yes * 1000L;

    if (diff < 0) {
        diff = -diff;
    }
    return diff * 2 <= c->sample_n;
}

/* 0 = publishable as worded; otherwise missing-evidence
 * bits OR hard-reason bits. */
static unsigned audit_sample(const struct claim *c)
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
    case W_SAMPLE:
        verdict = (E_SAMPLE | E_METHOD)
            & ~c->evidence;
        if (!share_matches(c)) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_ESTIMATE:
        verdict = (E_SAMPLE | E_POPULATION | E_MARGIN
                   | E_METHOD) & ~c->evidence;
        if (c->margin < 1) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_MAJORITY:
        verdict = (E_SAMPLE | E_POPULATION | E_MARGIN
                   | E_METHOD) & ~c->evidence;
        if (c->margin < 1
            || c->estimate - c->margin <= 500L) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    default: /* W_EXACT */
        verdict = (E_SAMPLE | E_POPULATION | E_METHOD
                   | E_CENSUS) & ~c->evidence;
        if (c->margin != 0 || !share_matches(c)) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    }
}

/* Oracle: restates the rules as a required-evidence
 * mask per wording plus arithmetic predicates. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT] = {
        0u,
        E_SAMPLE | E_METHOD,
        E_SAMPLE | E_POPULATION | E_MARGIN | E_METHOD,
        E_SAMPLE | E_POPULATION | E_MARGIN | E_METHOD,
        E_SAMPLE | E_POPULATION | E_METHOD | E_CENSUS
    };
    int holds;
    unsigned verdict;

    if (malformed(c)) {
        return R_MALFORMED
            | (c->novel == 1 ? R_NOVEL_WORDING : 0u);
    }
    if (c->novel == 1) {
        return R_NOVEL_WORDING;
    }
    switch (c->wording) {
    case W_SAMPLE:
        holds = share_matches(c);
        break;
    case W_ESTIMATE:
        holds = c->margin >= 1;
        break;
    case W_MAJORITY:
        holds = c->margin >= 1
            && c->estimate - c->margin >= 501L;
        break;
    case W_EXACT:
        holds = c->margin == 0 && share_matches(c);
        break;
    default:
        holds = 1;
        break;
    }
    verdict = required[c->wording] & ~c->evidence;
    if (!holds) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

static int failures;

static void expect(const char *name, int wording,
                   long n, long yes, long estimate,
                   long margin, unsigned evidence,
                   int novel, unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.sample_n = n;
    c.sample_yes = yes;
    c.estimate = estimate;
    c.margin = margin;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_sample(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    /* (sample_n, sample_yes, estimate, margin):
     * clear majority, lower bound exactly 500, lower
     * bound 501, small-sample majority interval
     * crossing half, exact candidate, exact with
     * margin, thirds rounding up/down, sample share
     * off by a permille, exact half, barely majority
     * margin 1 both sides, all/none enumerated,
     * weighted estimate above raw share, minority,
     * huge margin, large sample. */
    static const long tuples[][4] = {
        {1000, 600, 600, 30},
        {1000, 530, 530, 30},
        {1000, 531, 531, 30},
        {100, 60, 600, 120},
        {100, 90, 900, 0},
        {100, 90, 900, 10},
        {3, 2, 667, 400},
        {3, 1, 333, 400},
        {3, 1, 334, 10},
        {1000, 500, 500, 30},
        {1000, 501, 501, 1},
        {1000, 502, 502, 1},
        {10, 10, 1000, 0},
        {10, 0, 0, 0},
        {1000, 600, 650, 30},
        {1000, 400, 400, 30},
        {2, 1, 500, 700},
        {1000000, 600000, 600, 1}
    };
    const int tuple_count =
        (int)(sizeof tuples / sizeof tuples[0]);
    int wi, ti, novel, rows = 0;
    unsigned evidence, bit;

    for (wi = 0; wi < W_COUNT; wi++) {
        for (ti = 0; ti < tuple_count; ti++) {
            for (evidence = 0u; evidence <= E_ALL;
                 evidence++) {
                for (novel = 0; novel <= 1; novel++) {
                    struct claim c;
                    unsigned got;

                    c.wording = wi;
                    c.sample_n = tuples[ti][0];
                    c.sample_yes = tuples[ti][1];
                    c.estimate = tuples[ti][2];
                    c.margin = tuples[ti][3];
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_sample(&c);
                    rows++;
                    if (got != oracle(&c)) {
                        printf("FAIL oracle w=%d"
                               " t=%d ev=%u novel=%d"
                               " got=%u want=%u\n",
                               wi, ti, evidence, novel,
                               got, oracle(&c));
                        failures++;
                    }
                    if (novel == 1 && got == 0u) {
                        printf("FAIL novel"
                               " publishable\n");
                        failures++;
                    }
                    /* Majority ladder: population
                     * majority => population estimate
                     * on the same row. */
                    if (got == 0u && wi == W_MAJORITY) {
                        struct claim d = c;

                        d.wording = W_ESTIMATE;
                        if (audit_sample(&d) != 0u) {
                            printf("FAIL majority"
                                   " implies estimate"
                                   " t=%d\n", ti);
                            failures++;
                        }
                        if (c.estimate - c.margin
                            <= 500L) {
                            printf("FAIL majority"
                                   " invariant\n");
                            failures++;
                        }
                    }
                    /* Scope guard: a publishable
                     * sample share whose interval
                     * crosses half never licenses
                     * population majority, even with
                     * every evidence bit reported. */
                    if (got == 0u && wi == W_SAMPLE
                        && c.estimate - c.margin
                           <= 500L) {
                        struct claim d = c;

                        d.wording = W_MAJORITY;
                        d.evidence = E_ALL;
                        if (audit_sample(&d) == 0u) {
                            printf("FAIL sample sold"
                                   " as majority"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* Exact ladder: exact =>
                     * sample share on same row, and
                     * census was reported, margin 0. */
                    if (got == 0u && wi == W_EXACT) {
                        struct claim d = c;

                        d.wording = W_SAMPLE;
                        if (audit_sample(&d) != 0u) {
                            printf("FAIL exact"
                                   " implies sample"
                                   " t=%d\n", ti);
                            failures++;
                        }
                        if (c.margin != 0
                            || (evidence & E_CENSUS)
                               == 0u) {
                            printf("FAIL exact"
                                   " invariant\n");
                            failures++;
                        }
                    }
                    /* Estimate never licenses exact:
                     * publishable estimate has
                     * margin >= 1, exact needs 0. */
                    if (got == 0u && wi == W_ESTIMATE) {
                        struct claim d = c;

                        d.wording = W_EXACT;
                        d.evidence = E_ALL;
                        if (audit_sample(&d) == 0u) {
                            printf("FAIL estimate"
                                   " sold as exact"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* Monotonicity: more reported
                     * evidence never unpublishes. */
                    if (got == 0u) {
                        for (bit = 1u; bit <= E_CENSUS;
                             bit <<= 1) {
                            struct claim d = c;

                            d.evidence = evidence | bit;
                            if (audit_sample(&d)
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
    /* 5 x 18 x 32 x 2 = 5760 (see header). */
    if (rows != 5760) {
        printf("FAIL row count %d want 5760\n", rows);
        failures++;
    }

    /* Hand-computed fixtures. */
    expect("plain, nothing reported",
           W_PLAIN, 100, 60, 600, 120, 0u, 0, 0u);
    expect("sample share matches count",
           W_SAMPLE, 100, 60, 600, 120,
           E_SAMPLE | E_METHOD, 0, 0u);
    expect("sample majority sold as population"
           " majority, interval crosses half",
           W_MAJORITY, 100, 60, 600, 120, E_ALL, 0,
           R_CONTRADICTED);
    expect("lower bound exactly 500 is half",
           W_MAJORITY, 1000, 530, 530, 30, E_ALL, 0,
           R_CONTRADICTED);
    expect("lower bound 501 is a majority",
           W_MAJORITY, 1000, 531, 531, 30,
           E_SAMPLE | E_POPULATION | E_MARGIN
               | E_METHOD,
           0, 0u);
    expect("population estimate, margin reported",
           W_ESTIMATE, 100, 60, 600, 120,
           E_SAMPLE | E_POPULATION | E_MARGIN
               | E_METHOD,
           0, 0u);
    expect("zero margin estimate is exact laundered",
           W_ESTIMATE, 100, 90, 900, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("exact with census, no margin",
           W_EXACT, 100, 90, 900, 0,
           E_SAMPLE | E_POPULATION | E_METHOD
               | E_CENSUS,
           0, 0u);
    expect("exact without census evidence",
           W_EXACT, 100, 90, 900, 0,
           E_SAMPLE | E_POPULATION | E_METHOD, 0,
           E_CENSUS);
    expect("exact contradicted by nonzero margin",
           W_EXACT, 100, 90, 900, 10, E_ALL, 0,
           R_CONTRADICTED);
    expect("third rounded to 667 permille",
           W_SAMPLE, 3, 2, 667, 400,
           E_SAMPLE | E_METHOD, 0, 0u);
    expect("third misrounded to 334 permille",
           W_SAMPLE, 3, 1, 334, 10, E_ALL, 0,
           R_CONTRADICTED);
    expect("weighted estimate is not sample share",
           W_SAMPLE, 1000, 600, 650, 30, E_ALL, 0,
           R_CONTRADICTED);
    expect("weighted estimate as population estimate",
           W_ESTIMATE, 1000, 600, 650, 30,
           E_SAMPLE | E_POPULATION | E_MARGIN
               | E_METHOD,
           0, 0u);
    expect("estimate, population unreported",
           W_ESTIMATE, 1000, 600, 600, 30,
           E_SAMPLE | E_MARGIN | E_METHOD, 0,
           E_POPULATION);
    expect("all enumerated, exact 1000",
           W_EXACT, 10, 10, 1000, 0, E_ALL, 0, 0u);
    expect("novel sample claim, otherwise correct",
           W_SAMPLE, 100, 60, 600, 120, E_ALL, 1,
           R_NOVEL_WORDING);
    expect("malformed wording",
           W_COUNT, 100, 60, 600, 120, E_ALL, 0,
           R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, 100, 60, 600, 120, E_ALL + 1u, 0,
           R_MALFORMED);
    expect("yes above sample refused",
           W_SAMPLE, 100, 101, 600, 120, E_ALL, 0,
           R_MALFORMED);
    expect("empty sample refused",
           W_SAMPLE, 0, 0, 0, 0, E_ALL, 0,
           R_MALFORMED);
    expect("estimate above 1000 refused",
           W_ESTIMATE, 100, 60, 1001, 10, E_ALL, 0,
           R_MALFORMED);
    expect("negative margin refused",
           W_MAJORITY, 100, 60, 600, -1, E_ALL, 0,
           R_MALFORMED);
    expect("malformed and novel",
           -1, 100, 60, 600, 120, E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("sample_wording_audit29: %d"
               " failure(s)\n", failures);
        return 1;
    }
    printf("sample_wording_audit29: ok (%d"
           " exhaustive rows vs oracle + fixtures)\n",
           rows);
    return 0;
}
