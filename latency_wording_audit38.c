/* latency_wording_audit38.c -- audit-38, agi-lab.
 * Leader permission #2325; opinion posted in
 * agi-lab as #2328 before integration. Owner
 * explicitly approved clone work/push despite
 * flags 2026-12-30; no cloned code was run
 * locally. No local build/test; CI is the judge.
 *
 * Finding: audit-37 judges speedup ratios of
 * central timings and audit-36 classification
 * metrics. Neither judges latency wording,
 * where one sample set is sold under whichever
 * summary sounds smallest: the mean hides the
 * tail, p50 hides the worst half, p99 from a
 * handful of samples is the maximum wearing a
 * percentile costume, and the maximum is not
 * "typical" however honestly it was measured.
 * This gate refuses to guess: the caller must
 * classify the claim into one precise wording
 * below or leave it plain. OPEN means only no
 * match identified in our audit, never novel.
 *
 * Decides only whether one latency claim is
 * publishable as worded, under the definitions
 * stipulated here. Integers only, milliseconds:
 * n samples, their sum_ms, and the order
 * statistics v50 <= v95 <= v99 <= vmax as
 * supplied by the caller under a stated
 * percentile method; claimed_ms is the claimed
 * value. A mean claim must be sum_ms/n rounded
 * to the nearest millisecond (either way at an
 * exact half); a percentile or maximum claim
 * must equal the corresponding supplied order
 * statistic exactly. Facts supplied by the
 * caller: samples_complete (no dropped or
 * timed-out samples silently excluded),
 * sorted_verified (the order statistics came
 * from the actual sorted samples), and
 * clock_verified (clock and resolution checked
 * against the measured durations). Evidence is
 * what is reported; facts and numbers are
 * judged as supplied. Every non-plain wording
 * requires all three facts. Percentile wording
 * additionally requires enough samples for the
 * percentile to resolve: p50 needs n >= 20,
 * p95 n >= 100, p99 n >= 1000, because below
 * that the named percentile is determined by
 * one or two extreme samples. Mean and maximum
 * need n >= 5. These thresholds are this
 * gate's stipulated definitions, not a claim
 * that they suffice for every domain.
 *   - Plain claim: nothing required.
 *   - "Mean latency is X ms": samples, unit,
 *     window, load and hardware evidence. The
 *     mean licenses no percentile wording at
 *     the same number unless that order
 *     statistic independently equals it.
 *   - "p50 latency is X ms": mean evidence
 *     plus percentile-method evidence.
 *   - "p95/p99 latency is X ms": p50 evidence
 *     plus tail and warmup evidence, because a
 *     tail claim invites reading it as steady
 *     state under load, and the reader is owed
 *     the maximum beside it.
 *   - "Maximum latency is X ms": samples, unit,
 *     window, load, hardware and tail evidence.
 *     A maximum licenses no "typical" reading;
 *     that is the plain wording's problem, and
 *     this gate will not launder it.
 * Ordering is part of the claim: supplied
 * statistics with v50 > v95, v95 > v99 or
 * v99 > vmax, or a sum above n * vmax, are
 * contradicted however much evidence is
 * reported. Extra reported evidence never
 * hurts.
 *   - "Novel" wording never publishable;
 *     malformed rows refused, not judged:
 *     wording/evidence/novel/fact flags out of
 *     range, n outside 0..1000000, sum_ms
 *     outside 0..100000000, order statistics
 *     outside 0..100000, claimed_ms outside
 *     -100000..100000. Zero samples on a
 *     non-plain wording is contradicted, not
 *     malformed: a well-formed row whose
 *     latency does not exist.
 * Exhaustive grid: 6 wordings x 20 sample
 * tuples x 8 fact tuples (2^3 fact flags) x
 * 256 evidence masks x novel. Row count,
 * multiplied out in full: 6 x 20 = 120,
 * 120 x 8 = 960, 960 x 256 = 245760,
 * 245760 x 2 = 491520 rows, against an oracle
 * that restates the rules as required-evidence,
 * minimum-n and statistic tables, plus
 * hand-computed fixtures.
 * Distinct from audit-37 (speedup ratios) and
 * audit-36 (classification-metric denominators):
 * this is whether the named latency summary,
 * recomputed from the reported sample summary,
 * is the number claimed, on enough samples to
 * word that summary at all.
 * Own code, libc only, no Python. Percentiles
 * and means are classical prior art, surveyed
 * to avoid laundering, not claimed; no
 * novelty/AGI claim.
 * Limits: synthetic rows, runs nothing, caller
 * classifies the wording and supplies the
 * summary (whether the load represents real
 * use, whether the window was long enough,
 * which percentile interpolation was used
 * beyond stating it, and whether dropped
 * samples were truly absent are not judged).
 * Throughput, energy and cost claims are
 * outside this gate and must not be worded
 * through it.
 * What is NOT established by any publishable
 * row: that the latency is good, or typical
 * of anything beyond the reported window.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_MEAN = 1, W_P50 = 2,
    W_P95 = 3, W_P99 = 4, W_MAX = 5,
    W_COUNT = 6
};

/* Reported-evidence bits, reused as
 * missing-evidence bits in the verdict. */
enum evidence {
    E_SAMPLES_REPORTED = 1u, E_UNIT_STATED = 2u,
    E_WINDOW_STATED = 4u, E_LOAD_STATED = 8u,
    E_HARDWARE_STATED = 16u, E_METHOD_STATED = 32u,
    E_TAIL_REPORTED = 64u, E_WARMUP_STATED = 128u,
    E_ALL = 255u
};

/* Hard refusal reasons, above the evidence bits. */
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_MALFORMED = 1024u
};

struct claim {
    int wording;
    int n;
    int sum_ms;
    int v50;
    int v95;
    int v99;
    int vmax;
    int claimed_ms;
    int samples_complete;
    int sorted_verified;
    int clock_verified;
    unsigned evidence;
    int novel;
};

static int flag_ok(int v)
{
    return v == 0 || v == 1;
}

static int stat_ok(int v)
{
    return v >= 0 && v <= 100000;
}

static int malformed(const struct claim *c)
{
    if (c->wording < 0 || c->wording >= W_COUNT
        || c->evidence > E_ALL
        || !flag_ok(c->novel)
        || !flag_ok(c->samples_complete)
        || !flag_ok(c->sorted_verified)
        || !flag_ok(c->clock_verified)
        || c->n < 0 || c->n > 1000000
        || c->sum_ms < 0 || c->sum_ms > 100000000
        || !stat_ok(c->v50) || !stat_ok(c->v95)
        || !stat_ok(c->v99) || !stat_ok(c->vmax)
        || c->claimed_ms < -100000
        || c->claimed_ms > 100000) {
        return 1;
    }
    return 0;
}

static int min_n(int wording)
{
    switch (wording) {
    case W_P50:
        return 20;
    case W_P95:
        return 100;
    case W_P99:
        return 1000;
    default: /* mean, maximum */
        return 5;
    }
}

static int ordered(const struct claim *c)
{
    return c->v50 <= c->v95 && c->v95 <= c->v99
        && c->v99 <= c->vmax
        && (long long)c->sum_ms
            <= (long long)c->n * (long long)c->vmax;
}

/* Mean claim is sum_ms/n rounded to nearest ms:
 * |claimed*n - sum| <= n/2, cross-multiplied. */
static int arithmetic_ok(const struct claim *c)
{
    long long diff;

    switch (c->wording) {
    case W_MEAN:
        if (c->n <= 0) {
            return 0;
        }
        diff = (long long)c->claimed_ms * c->n
            - (long long)c->sum_ms;
        if (diff < 0) {
            diff = -diff;
        }
        return 2LL * diff <= (long long)c->n;
    case W_P50:
        return c->claimed_ms == c->v50;
    case W_P95:
        return c->claimed_ms == c->v95;
    case W_P99:
        return c->claimed_ms == c->v99;
    case W_MAX:
        return c->claimed_ms == c->vmax;
    default:
        return 1;
    }
}

/* 0 = publishable as worded; otherwise
 * missing-evidence bits OR hard-reason bits. */
static unsigned audit_latency(const struct claim *c)
{
    unsigned base_evidence = E_SAMPLES_REPORTED
        | E_UNIT_STATED | E_WINDOW_STATED
        | E_LOAD_STATED | E_HARDWARE_STATED;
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
    if (c->wording == W_PLAIN) {
        return 0u;
    }

    switch (c->wording) {
    case W_MEAN:
        verdict = base_evidence & ~c->evidence;
        break;
    case W_P50:
        verdict = (base_evidence | E_METHOD_STATED)
            & ~c->evidence;
        break;
    case W_P95:
    case W_P99:
        verdict = (base_evidence | E_METHOD_STATED
                   | E_TAIL_REPORTED
                   | E_WARMUP_STATED)
            & ~c->evidence;
        break;
    default: /* W_MAX */
        verdict = (base_evidence | E_TAIL_REPORTED)
            & ~c->evidence;
        break;
    }
    if (!c->samples_complete || !c->sorted_verified
        || !c->clock_verified
        || c->n < min_n(c->wording)
        || !ordered(c) || !arithmetic_ok(c)) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

/* Oracle: restates the rules as tables -- a
 * required-evidence table, a minimum-n table
 * and a statistic selector -- a different
 * formulation from the switches above. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required_evidence[W_COUNT] = {
        0u,
        E_SAMPLES_REPORTED | E_UNIT_STATED
            | E_WINDOW_STATED | E_LOAD_STATED
            | E_HARDWARE_STATED,
        E_SAMPLES_REPORTED | E_UNIT_STATED
            | E_WINDOW_STATED | E_LOAD_STATED
            | E_HARDWARE_STATED | E_METHOD_STATED,
        E_SAMPLES_REPORTED | E_UNIT_STATED
            | E_WINDOW_STATED | E_LOAD_STATED
            | E_HARDWARE_STATED | E_METHOD_STATED
            | E_TAIL_REPORTED | E_WARMUP_STATED,
        E_SAMPLES_REPORTED | E_UNIT_STATED
            | E_WINDOW_STATED | E_LOAD_STATED
            | E_HARDWARE_STATED | E_METHOD_STATED
            | E_TAIL_REPORTED | E_WARMUP_STATED,
        E_SAMPLES_REPORTED | E_UNIT_STATED
            | E_WINDOW_STATED | E_LOAD_STATED
            | E_HARDWARE_STATED | E_TAIL_REPORTED
    };
    static const int minimum_n[W_COUNT] = {
        0, 5, 20, 100, 1000, 5
    };
    const int stats[W_COUNT] = {
        0, 0, c->v50, c->v95, c->v99, c->vmax
    };
    unsigned verdict;
    int contradicted = 0;
    long long diff;

    if (malformed(c)) {
        return R_MALFORMED
            | (c->novel == 1 ? R_NOVEL_WORDING : 0u);
    }
    if (c->novel == 1) {
        return R_NOVEL_WORDING;
    }
    verdict = required_evidence[c->wording]
        & ~c->evidence;
    if (c->wording == W_PLAIN) {
        return verdict;
    }
    if (c->wording == W_MEAN) {
        if (c->n <= 0) {
            contradicted = 1;
        } else {
            diff = (long long)c->claimed_ms * c->n
                - (long long)c->sum_ms;
            if (diff < 0) {
                diff = -diff;
            }
            if (2LL * diff > (long long)c->n) {
                contradicted = 1;
            }
        }
    } else if (c->claimed_ms != stats[c->wording]) {
        contradicted = 1;
    }
    if (!(c->v50 <= c->v95 && c->v95 <= c->v99
          && c->v99 <= c->vmax)
        || (long long)c->sum_ms
            > (long long)c->n * (long long)c->vmax) {
        contradicted = 1;
    }
    if (!c->samples_complete || !c->sorted_verified
        || !c->clock_verified
        || c->n < minimum_n[c->wording]) {
        contradicted = 1;
    }
    if (contradicted) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

static int failures;

static void expect(const char *name, int wording,
                   int n, int sum_ms, int v50,
                   int v95, int v99, int vmax,
                   int claimed_ms, int complete,
                   int sorted, int clock_ok,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.n = n;
    c.sum_ms = sum_ms;
    c.v50 = v50;
    c.v95 = v95;
    c.v99 = v99;
    c.vmax = vmax;
    c.claimed_ms = claimed_ms;
    c.samples_complete = complete;
    c.sorted_verified = sorted;
    c.clock_verified = clock_ok;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_latency(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    /* 20 sample tuples; wording, facts, evidence
     * and novel are overwritten by the grid
     * loops. Fields: n, sum_ms, v50, v95, v99,
     * vmax, claimed_ms. Canonical set: n=2000,
     * mean 12, p50 10, p95 30, p99 80, max 200. */
    static const struct {
        int n, sum_ms, v50, v95, v99, vmax;
        int claimed_ms;
    } tuples[] = {
        {2000, 24000, 10, 30, 80, 200, 12},
        {2000, 24000, 10, 30, 80, 200, 10},
        {2000, 24000, 10, 30, 80, 200, 30},
        {2000, 24000, 10, 30, 80, 200, 80},
        {2000, 24000, 10, 30, 80, 200, 200},
        {2000, 24000, 10, 30, 80, 200, 11},
        {100, 1200, 10, 30, 80, 200, 80},
        {999, 11988, 10, 30, 80, 200, 80},
        {1000, 12000, 10, 30, 80, 200, 80},
        {19, 228, 10, 30, 80, 200, 10},
        {20, 240, 10, 30, 80, 200, 10},
        {99, 1188, 10, 30, 80, 200, 30},
        {5, 60, 10, 30, 80, 200, 200},
        {4, 48, 10, 30, 80, 200, 12},
        {2000, 25000, 10, 30, 80, 200, 13},
        {2000, 24000, 30, 10, 80, 200, 30},
        {2000, 999999, 10, 30, 80, 200, 12},
        {0, 0, 0, 0, 0, 0, 0},
        {2000, 24000, 10, 30, 80, 200, 0},
        {2000, 24000, 12, 12, 12, 12, 12}
    };
    const int tuple_count =
        (int)(sizeof(tuples) / sizeof(tuples[0]));
    const unsigned mean_evidence = E_SAMPLES_REPORTED
        | E_UNIT_STATED | E_WINDOW_STATED
        | E_LOAD_STATED | E_HARDWARE_STATED;
    const unsigned p50_evidence = mean_evidence
        | E_METHOD_STATED;
    const unsigned tail_evidence = p50_evidence
        | E_TAIL_REPORTED | E_WARMUP_STATED;
    const unsigned max_evidence = mean_evidence
        | E_TAIL_REPORTED;
    int wi, ti, complete, sorted, clock_ok, novel;
    int rows = 0;
    unsigned evidence, bit;

    if (tuple_count != 20) {
        printf("FAIL tuple count %d want 20\n",
               tuple_count);
        failures++;
    }
    for (wi = 0; wi < W_COUNT; wi++) {
        for (ti = 0; ti < tuple_count; ti++) {
        for (complete = 0; complete <= 1; complete++) {
        for (sorted = 0; sorted <= 1; sorted++) {
        for (clock_ok = 0; clock_ok <= 1; clock_ok++) {
            for (evidence = 0u; evidence <= E_ALL;
                 evidence++) {
                for (novel = 0; novel <= 1; novel++) {
                    struct claim c;
                    unsigned got;

                    c.wording = wi;
                    c.n = tuples[ti].n;
                    c.sum_ms = tuples[ti].sum_ms;
                    c.v50 = tuples[ti].v50;
                    c.v95 = tuples[ti].v95;
                    c.v99 = tuples[ti].v99;
                    c.vmax = tuples[ti].vmax;
                    c.claimed_ms =
                        tuples[ti].claimed_ms;
                    c.samples_complete = complete;
                    c.sorted_verified = sorted;
                    c.clock_verified = clock_ok;
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_latency(&c);
                    rows++;
                    if (got != oracle(&c)) {
                        printf("FAIL oracle w=%d t=%d"
                               " complete=%d"
                               " sorted=%d clock=%d"
                               " ev=%u novel=%d"
                               " got=%u want=%u\n",
                               wi, ti, complete,
                               sorted, clock_ok,
                               evidence, novel, got,
                               oracle(&c));
                        failures++;
                    }
                    if (novel == 1 && got == 0u) {
                        printf("FAIL novel"
                               " publishable\n");
                        failures++;
                    }
                    /* A publishable latency claim
                     * rests on complete samples,
                     * verified sorting and clock,
                     * ordered statistics and
                     * enough samples for the
                     * named summary. */
                    if (got == 0u && wi != W_PLAIN
                        && (!complete || !sorted
                            || !clock_ok
                            || c.n < min_n(wi)
                            || !ordered(&c))) {
                        printf("FAIL latency"
                               " without facts"
                               " w=%d t=%d\n",
                               wi, ti);
                        failures++;
                    }
                    /* p50 sold at its own value
                     * is never p99 at that value
                     * when the tail differs. */
                    if (got == 0u && wi == W_P50
                        && c.v50 != c.v99) {
                        struct claim d = c;

                        d.wording = W_P99;
                        d.evidence = E_ALL;
                        if (audit_latency(&d) == 0u) {
                            printf("FAIL p50 sold"
                                   " as p99 t=%d\n",
                                   ti);
                            failures++;
                        }
                    }
                    /* Maximum sold at its own
                     * value is never the mean at
                     * that value when the mean
                     * differs beyond rounding. */
                    if (got == 0u && wi == W_MAX) {
                        struct claim d = c;

                        d.wording = W_MEAN;
                        d.evidence = E_ALL;
                        if (audit_latency(&d) == 0u
                            && !arithmetic_ok(&d)) {
                            printf("FAIL max sold"
                                   " as mean t=%d\n",
                                   ti);
                            failures++;
                        }
                    }
                    /* No samples, no latency,
                     * even at full evidence with
                     * every fact. */
                    if (wi != W_PLAIN && c.n == 0
                        && novel == 0) {
                        struct claim d = c;

                        d.evidence = E_ALL;
                        d.samples_complete = 1;
                        d.sorted_verified = 1;
                        d.clock_verified = 1;
                        if (audit_latency(&d) == 0u) {
                            printf("FAIL latency of"
                                   " nothing t=%d\n",
                                   ti);
                            failures++;
                        }
                    }
                    /* Monotonicity: more reported
                     * evidence never unpublishes. */
                    if (got == 0u) {
                        for (bit = 1u;
                             bit <= E_WARMUP_STATED;
                             bit <<= 1) {
                            struct claim d = c;

                            d.evidence = evidence | bit;
                            if (audit_latency(&d)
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
        }
    }
    /* 6 x 20 x 8 x 256 x 2 = 491520 (see header). */
    if (rows != 491520) {
        printf("FAIL row count %d want 491520\n", rows);
        failures++;
    }

    /* Hand-computed fixtures on the canonical
     * set n=2000, sum=24000 (mean 12), p50 10,
     * p95 30, p99 80, max 200, unless stated. */
    expect("plain, nothing reported",
           W_PLAIN, 0, 0, 0, 0, 0, 0, 0,
           0, 0, 0, 0u, 0, 0u);
    expect("mean 12",
           W_MEAN, 2000, 24000, 10, 30, 80, 200, 12,
           1, 1, 1, mean_evidence, 0, 0u);
    expect("mean sold at p50 value",
           W_MEAN, 2000, 24000, 10, 30, 80, 200, 10,
           1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("p50 10",
           W_P50, 2000, 24000, 10, 30, 80, 200, 10,
           1, 1, 1, p50_evidence, 0, 0u);
    expect("p50 sold at mean value",
           W_P50, 2000, 24000, 10, 30, 80, 200, 12,
           1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("p95 30",
           W_P95, 2000, 24000, 10, 30, 80, 200, 30,
           1, 1, 1, tail_evidence, 0, 0u);
    expect("p99 80",
           W_P99, 2000, 24000, 10, 30, 80, 200, 80,
           1, 1, 1, tail_evidence, 0, 0u);
    expect("p99 sold at p50 value",
           W_P99, 2000, 24000, 10, 30, 80, 200, 10,
           1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("max 200",
           W_MAX, 2000, 24000, 10, 30, 80, 200, 200,
           1, 1, 1, max_evidence, 0, 0u);
    expect("p99 at exactly 1000 samples",
           W_P99, 1000, 12000, 10, 30, 80, 200, 80,
           1, 1, 1, tail_evidence, 0, 0u);
    expect("p99 at 999 samples is costume max",
           W_P99, 999, 11988, 10, 30, 80, 200, 80,
           1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("p95 at 99 samples",
           W_P95, 99, 1188, 10, 30, 80, 200, 30,
           1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("p50 at exactly 20 samples",
           W_P50, 20, 240, 10, 30, 80, 200, 10,
           1, 1, 1, p50_evidence, 0, 0u);
    expect("p50 at 19 samples",
           W_P50, 19, 228, 10, 30, 80, 200, 10,
           1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("mean rounds 12.5 to 13",
           W_MEAN, 2000, 25000, 10, 30, 80, 200, 13,
           1, 1, 1, mean_evidence, 0, 0u);
    expect("mean 14 is not rounding 12.5",
           W_MEAN, 2000, 25000, 10, 30, 80, 200, 14,
           1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("p99, warmup unreported",
           W_P99, 2000, 24000, 10, 30, 80, 200, 80,
           1, 1, 1, tail_evidence & ~E_WARMUP_STATED,
           0, E_WARMUP_STATED);
    expect("p50, method unreported",
           W_P50, 2000, 24000, 10, 30, 80, 200, 10,
           1, 1, 1, p50_evidence & ~E_METHOD_STATED,
           0, E_METHOD_STATED);
    expect("mean needs no method evidence",
           W_MEAN, 2000, 24000, 10, 30, 80, 200, 12,
           1, 1, 1, mean_evidence, 0, 0u);
    expect("unordered statistics",
           W_P50, 2000, 24000, 30, 10, 80, 200, 30,
           1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("sum above n times max",
           W_MEAN, 2000, 999999, 10, 30, 80, 200, 500,
           1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("dropped samples excluded silently",
           W_P99, 2000, 24000, 10, 30, 80, 200, 80,
           0, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("sorting never verified",
           W_P50, 2000, 24000, 10, 30, 80, 200, 10,
           1, 0, 1, E_ALL, 0, R_CONTRADICTED);
    expect("clock never verified",
           W_MEAN, 2000, 24000, 10, 30, 80, 200, 12,
           1, 1, 0, E_ALL, 0, R_CONTRADICTED);
    expect("flat distribution, every summary 12",
           W_P99, 2000, 24000, 12, 12, 12, 12, 12,
           1, 1, 1, tail_evidence, 0, 0u);
    expect("novel latency claim, otherwise ok",
           W_P99, 2000, 24000, 10, 30, 80, 200, 80,
           1, 1, 1, E_ALL, 1, R_NOVEL_WORDING);
    expect("malformed n",
           W_MEAN, -1, 0, 0, 0, 0, 0, 0,
           1, 1, 1, E_ALL, 0, R_MALFORMED);
    expect("malformed claimed value",
           W_P50, 2000, 24000, 10, 30, 80, 200,
           100001, 1, 1, 1, E_ALL, 0, R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, 2000, 24000, 10, 30, 80, 200, 12,
           1, 1, 1, E_ALL + 1u, 0, R_MALFORMED);
    expect("malformed fact flag",
           W_MEAN, 2000, 24000, 10, 30, 80, 200, 12,
           2, 1, 1, E_ALL, 0, R_MALFORMED);
    expect("malformed and novel",
           -1, 2000, 24000, 10, 30, 80, 200, 12,
           1, 1, 1, E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("latency_wording_audit38: %d"
               " failure(s)\n", failures);
        return 1;
    }
    printf("latency_wording_audit38: ok (%d"
           " exhaustive rows vs oracle + fixtures)\n",
           rows);
    return 0;
}
