/* speedup_wording_audit37.c -- audit-37, agi-lab.
 * Leader permission #2295; opinion posted in
 * agi-lab as #2299 before integration. Owner
 * explicitly approved clone work/push despite
 * flags 2026-12-30; no cloned code was run
 * locally. No local build/test; CI is the judge.
 *
 * Finding: audit-36 judges classification-metric
 * wording, audit-20 percentage arithmetic and
 * audit-17 comparative claims. None judges
 * speedup wording, where one pair of timings is
 * sold under whichever ratio sounds largest.
 * Halving the time is a 500 permille time
 * reduction, a 500 permille latency ratio, a
 * 2000 permille (2x) speedup and a 1000 permille
 * throughput gain -- four different numbers for
 * one measurement, and none of them is "500
 * permille faster", a phrase this gate refuses
 * to guess at: the caller must classify the
 * claim into one of the precise wordings below
 * or leave it plain. OPEN means only no match
 * identified in our audit, never novel.
 *
 * Decides only whether one speedup-family claim
 * is publishable as worded, under the definitions
 * stipulated here. Integers only: baseline_ms
 * and new_ms are the reported central timings
 * (same unit, caller-stated) and claimed is the
 * claimed value: permille for the ratio wordings
 * (1000 = the whole baseline, or 1x), exact
 * milliseconds for absolute saving. A permille
 * claim must be the true value rounded to the
 * nearest permille (either way at an exact
 * half). Facts supplied by the caller:
 * same_workload (both timings ran the same
 * input and amount of work), timer_verified
 * (the clock and its resolution were checked
 * against the measured durations),
 * setup_excluded_fairly (setup/warmup handling
 * was the same for both sides, or excluded from
 * both). Evidence is what is reported; facts
 * and timings are judged as supplied. Every
 * non-plain wording also requires all three
 * facts and at least 5 repetitions: a ratio
 * from one run, or from unequal work, is
 * contradicted however much evidence is
 * reported.
 *   - Plain claim: nothing required.
 *   - "Time reduced by X permille"
 *     ((baseline-new)/baseline): timings,
 *     workload, unit, hardware, repetitions,
 *     variance and baseline-identity evidence.
 *     Negative when the new code is slower; a
 *     reduction claim can never reach 1000 while
 *     new_ms is positive, and wording a slowdown
 *     as a positive reduction is contradicted by
 *     the sign, not rescued by evidence.
 *   - "Latency is X permille of baseline"
 *     (new/baseline): same evidence. Sibling of
 *     time reduction, not a restatement at the
 *     same number except at exactly one half.
 *   - "Speedup is X permille" (baseline/new,
 *     2000 = 2x): same evidence plus warmup
 *     evidence, because a multiplier claim
 *     invites reading the fast side as steady
 *     state. Speedup is a ratio of times here;
 *     it says nothing about throughput unless
 *     the workload is fixed, which same_workload
 *     already stipulates.
 *   - "Throughput gain is X permille"
 *     ((baseline-new)/new, i.e. baseline/new - 1):
 *     same evidence as speedup, warmup included.
 *     Half the time is a 1000 permille gain, not
 *     500: the denominator is the new time, and
 *     swapping denominators is exactly the
 *     laundering this gate exists to catch.
 *   - "Saves X ms" (baseline-new, exact): same
 *     evidence as time reduction. An absolute
 *     saving licenses no ratio wording at the
 *     same claimed number, and a ratio licenses
 *     no absolute saving: 100 ms saved on a
 *     200 ms baseline and on a 100 s baseline
 *     are different claims.
 * The five precise wordings are sibling readings
 * of one timing pair, not rungs: no publishable
 * wording licenses another at the same claimed
 * number, because each recomputes against its
 * own denominator (or, for absolute saving,
 * against no denominator at all). Extra
 * reported evidence never hurts.
 *   - "Novel" wording never publishable;
 *     malformed rows refused, not judged:
 *     wording/evidence/novel/fact flags out of
 *     range, timings outside 0..100000,
 *     repetitions outside 0..10000, claimed
 *     outside -100000..100000. A zero timing on
 *     a non-plain wording is contradicted, not
 *     malformed: it is a well-formed row whose
 *     ratio does not exist.
 * Exhaustive grid: 6 wordings x 20 timing
 * tuples x 8 fact tuples (2^3 fact flags) x 256
 * evidence masks x novel. Row count, multiplied
 * out in full: 6 x 20 = 120, 120 x 8 = 960,
 * 960 x 256 = 245760, 245760 x 2 = 491520 rows,
 * against an oracle that restates the rules as
 * required-evidence and scale tables plus one
 * generic fraction per wording, plus
 * hand-computed fixtures.
 * Distinct from audit-36 (classification-metric
 * denominators), audit-20 (percentage units) and
 * audit-17 (comparative direction): this is
 * whether the named speedup ratio, computed
 * from the reported timing pair, is the number
 * claimed, on enough repetitions to word.
 * Own code, libc only, no Python. Speedup
 * ratios are classical prior art, surveyed to
 * avoid laundering, not claimed; no
 * novelty/AGI claim.
 * Limits: synthetic rows, runs nothing, caller
 * classifies the wording and supplies the
 * timings (whether the workload represents
 * real use, whether 5 repetitions or the
 * reported variance suffice for a given domain,
 * whether the baseline was a fair opponent, and
 * whether a median or a mean was timed are not
 * judged; the thresholds are this gate's
 * stipulated definitions). Energy, cost and
 * tail-latency claims are outside this gate
 * and must not be worded through it.
 * What is NOT established by any publishable
 * row: that the new code is better overall.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_TIME_REDUCTION = 1,
    W_LATENCY_RATIO = 2, W_SPEEDUP = 3,
    W_THROUGHPUT_GAIN = 4, W_ABSOLUTE_SAVING = 5,
    W_COUNT = 6
};

/* Reported-evidence bits, reused as
 * missing-evidence bits in the verdict. */
enum evidence {
    E_TIMINGS_REPORTED = 1u, E_WORKLOAD_STATED = 2u,
    E_UNIT_STATED = 4u, E_HARDWARE_STATED = 8u,
    E_REPETITIONS_STATED = 16u, E_WARMUP_STATED = 32u,
    E_VARIANCE_STATED = 64u, E_BASELINE_IDENTIFIED = 128u,
    E_ALL = 255u
};

/* Hard refusal reasons, above the evidence bits. */
enum reason {
    R_CONTRADICTED = 256u,  /* facts/timings deny wording */
    R_NOVEL_WORDING = 512u,
    R_MALFORMED = 1024u
};

struct claim {
    int wording;
    int baseline_ms;
    int new_ms;
    int claimed;
    int repetitions;
    int same_workload;
    int timer_verified;
    int setup_excluded_fairly;
    unsigned evidence;
    int novel;
};

static int flag_ok(int v)
{
    return v == 0 || v == 1;
}

static int malformed(const struct claim *c)
{
    if (c->wording < 0 || c->wording >= W_COUNT
        || c->evidence > E_ALL
        || !flag_ok(c->novel)
        || !flag_ok(c->same_workload)
        || !flag_ok(c->timer_verified)
        || !flag_ok(c->setup_excluded_fairly)
        || c->baseline_ms < 0 || c->baseline_ms > 100000
        || c->new_ms < 0 || c->new_ms > 100000
        || c->repetitions < 0 || c->repetitions > 10000
        || c->claimed < -100000 || c->claimed > 100000) {
        return 1;
    }
    return 0;
}

/* Claimed permille is 1000*num/den rounded to
 * the nearest permille, either way at an exact
 * half: |claimed - 1000*num/den| <= 1/2,
 * cross-multiplied so no floating point is
 * involved. num may be negative (a slowdown);
 * den must be positive. */
static int near_permille(long long num, long long den,
                         int claimed)
{
    long long diff;

    if (den <= 0) {
        return 0;
    }
    diff = (long long)claimed * den - 1000LL * num;
    if (diff < 0) {
        diff = -diff;
    }
    return 2LL * diff <= den;
}

static int arithmetic_ok(const struct claim *c)
{
    long long base = c->baseline_ms;
    long long fresh = c->new_ms;

    switch (c->wording) {
    case W_TIME_REDUCTION:
        return near_permille(base - fresh, base,
                             c->claimed);
    case W_LATENCY_RATIO:
        return near_permille(fresh, base, c->claimed);
    case W_SPEEDUP:
        return near_permille(base, fresh, c->claimed);
    case W_THROUGHPUT_GAIN:
        return near_permille(base - fresh, fresh,
                             c->claimed);
    case W_ABSOLUTE_SAVING:
        return base > 0 && fresh > 0
            && (long long)c->claimed == base - fresh;
    default:
        return 1;
    }
}

/* 0 = publishable as worded; otherwise
 * missing-evidence bits OR hard-reason bits. */
static unsigned audit_speedup(const struct claim *c)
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
    if (c->wording == W_PLAIN) {
        return 0u;
    }

    switch (c->wording) {
    case W_SPEEDUP:
    case W_THROUGHPUT_GAIN:
        verdict = (E_TIMINGS_REPORTED
                   | E_WORKLOAD_STATED | E_UNIT_STATED
                   | E_HARDWARE_STATED
                   | E_REPETITIONS_STATED
                   | E_WARMUP_STATED
                   | E_VARIANCE_STATED
                   | E_BASELINE_IDENTIFIED)
            & ~c->evidence;
        break;
    default: /* reduction, latency, absolute */
        verdict = (E_TIMINGS_REPORTED
                   | E_WORKLOAD_STATED | E_UNIT_STATED
                   | E_HARDWARE_STATED
                   | E_REPETITIONS_STATED
                   | E_VARIANCE_STATED
                   | E_BASELINE_IDENTIFIED)
            & ~c->evidence;
        break;
    }
    if (!c->same_workload || !c->timer_verified
        || !c->setup_excluded_fairly
        || c->repetitions < 5
        || !arithmetic_ok(c)) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

/* Oracle: restates the rules as a
 * required-evidence table, a scale table
 * (1000 for permille wordings, 1 for the exact
 * millisecond wording) and one generic fraction
 * num/den per wording -- a different formulation
 * from the switch above. The plain row's
 * fraction can never bind, because the speedup
 * conditions apply only from W_TIME_REDUCTION
 * up. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required_evidence[W_COUNT] = {
        0u,
        E_TIMINGS_REPORTED | E_WORKLOAD_STATED
            | E_UNIT_STATED | E_HARDWARE_STATED
            | E_REPETITIONS_STATED | E_VARIANCE_STATED
            | E_BASELINE_IDENTIFIED,
        E_TIMINGS_REPORTED | E_WORKLOAD_STATED
            | E_UNIT_STATED | E_HARDWARE_STATED
            | E_REPETITIONS_STATED | E_VARIANCE_STATED
            | E_BASELINE_IDENTIFIED,
        E_TIMINGS_REPORTED | E_WORKLOAD_STATED
            | E_UNIT_STATED | E_HARDWARE_STATED
            | E_REPETITIONS_STATED | E_WARMUP_STATED
            | E_VARIANCE_STATED | E_BASELINE_IDENTIFIED,
        E_TIMINGS_REPORTED | E_WORKLOAD_STATED
            | E_UNIT_STATED | E_HARDWARE_STATED
            | E_REPETITIONS_STATED | E_WARMUP_STATED
            | E_VARIANCE_STATED | E_BASELINE_IDENTIFIED,
        E_TIMINGS_REPORTED | E_WORKLOAD_STATED
            | E_UNIT_STATED | E_HARDWARE_STATED
            | E_REPETITIONS_STATED | E_VARIANCE_STATED
            | E_BASELINE_IDENTIFIED
    };
    static const long long scale[W_COUNT] = {
        0, 1000, 1000, 1000, 1000, 1
    };
    long long base = c->baseline_ms;
    long long fresh = c->new_ms;
    long long num = 0;
    long long den = 1;
    long long diff;
    unsigned verdict;
    int contradicted = 0;

    if (malformed(c)) {
        return R_MALFORMED
            | (c->novel == 1 ? R_NOVEL_WORDING : 0u);
    }
    if (c->novel == 1) {
        return R_NOVEL_WORDING;
    }
    verdict = required_evidence[c->wording] & ~c->evidence;
    if (c->wording == W_PLAIN) {
        return verdict;
    }
    switch (c->wording) {
    case W_TIME_REDUCTION:
        num = base - fresh;
        den = base;
        break;
    case W_LATENCY_RATIO:
        num = fresh;
        den = base;
        break;
    case W_SPEEDUP:
        num = base;
        den = fresh;
        break;
    case W_THROUGHPUT_GAIN:
        num = base - fresh;
        den = fresh;
        break;
    default: /* W_ABSOLUTE_SAVING */
        num = base - fresh;
        den = 1;
        if (base <= 0 || fresh <= 0) {
            contradicted = 1;
        }
        break;
    }
    if (den <= 0) {
        contradicted = 1;
    } else if (scale[c->wording] == 1) {
        if ((long long)c->claimed != num) {
            contradicted = 1;
        }
    } else {
        diff = (long long)c->claimed * den
            - scale[c->wording] * num;
        if (diff < 0) {
            diff = -diff;
        }
        if (2LL * diff > den) {
            contradicted = 1;
        }
    }
    if (!c->same_workload || !c->timer_verified
        || !c->setup_excluded_fairly
        || c->repetitions < 5) {
        contradicted = 1;
    }
    if (contradicted) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

static int failures;

static void expect(const char *name, int wording,
                   int baseline_ms, int new_ms,
                   int claimed, int repetitions,
                   int same_workload,
                   int timer_verified,
                   int setup_excluded_fairly,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.baseline_ms = baseline_ms;
    c.new_ms = new_ms;
    c.claimed = claimed;
    c.repetitions = repetitions;
    c.same_workload = same_workload;
    c.timer_verified = timer_verified;
    c.setup_excluded_fairly = setup_excluded_fairly;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_speedup(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    /* 20 timing tuples; wording, facts, evidence
     * and novel are overwritten by the grid
     * loops. Fields: baseline_ms, new_ms,
     * claimed, repetitions. */
    static const struct {
        int baseline_ms, new_ms, claimed, repetitions;
    } tuples[] = {
        {200, 100, 500, 10},
        {200, 100, 1000, 10},
        {200, 100, 2000, 10},
        {200, 100, 100, 10},
        {100, 200, -1000, 10},
        {100, 200, 2000, 10},
        {100, 200, -500, 10},
        {100, 200, 500, 10},
        {1000, 900, 100, 5},
        {1000, 900, 111, 10},
        {1000, 900, 1111, 10},
        {1000, 900, 900, 10},
        {300, 200, 333, 10},
        {300, 200, 500, 10},
        {300, 200, 1500, 10},
        {300, 200, 667, 10},
        {100, 100, 0, 10},
        {100, 100, 1000, 10},
        {200, 100, 500, 4},
        {0, 100, 500, 10}
    };
    const int tuple_count =
        (int)(sizeof(tuples) / sizeof(tuples[0]));
    const unsigned ratio_evidence = E_TIMINGS_REPORTED
        | E_WORKLOAD_STATED | E_UNIT_STATED
        | E_HARDWARE_STATED | E_REPETITIONS_STATED
        | E_VARIANCE_STATED | E_BASELINE_IDENTIFIED;
    const unsigned mult_evidence = ratio_evidence
        | E_WARMUP_STATED;
    int wi, ti, same, timer, setup, novel;
    int rows = 0;
    unsigned evidence, bit;

    if (tuple_count != 20) {
        printf("FAIL tuple count %d want 20\n",
               tuple_count);
        failures++;
    }
    for (wi = 0; wi < W_COUNT; wi++) {
        for (ti = 0; ti < tuple_count; ti++) {
        for (same = 0; same <= 1; same++) {
        for (timer = 0; timer <= 1; timer++) {
        for (setup = 0; setup <= 1; setup++) {
            for (evidence = 0u; evidence <= E_ALL;
                 evidence++) {
                for (novel = 0; novel <= 1; novel++) {
                    struct claim c;
                    unsigned got;

                    c.wording = wi;
                    c.baseline_ms =
                        tuples[ti].baseline_ms;
                    c.new_ms = tuples[ti].new_ms;
                    c.claimed = tuples[ti].claimed;
                    c.repetitions =
                        tuples[ti].repetitions;
                    c.same_workload = same;
                    c.timer_verified = timer;
                    c.setup_excluded_fairly = setup;
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_speedup(&c);
                    rows++;
                    if (got != oracle(&c)) {
                        printf("FAIL oracle w=%d t=%d"
                               " same=%d timer=%d"
                               " setup=%d ev=%u"
                               " novel=%d got=%u"
                               " want=%u\n",
                               wi, ti, same, timer,
                               setup, evidence, novel,
                               got, oracle(&c));
                        failures++;
                    }
                    if (novel == 1 && got == 0u) {
                        printf("FAIL novel"
                               " publishable\n");
                        failures++;
                    }
                    /* A publishable speedup always
                     * rests on the same workload,
                     * a verified timer, fair setup
                     * handling and at least 5
                     * repetitions. */
                    if (got == 0u && wi != W_PLAIN
                        && (!same || !timer || !setup
                            || c.repetitions < 5)) {
                        printf("FAIL speedup without"
                               " facts w=%d t=%d\n",
                               wi, ti);
                        failures++;
                    }
                    /* Reduction and latency need
                     * no warmup reporting;
                     * multiplier wordings do. */
                    if (got == 0u
                        && (wi == W_TIME_REDUCTION
                            || wi == W_LATENCY_RATIO
                            || wi
                                == W_ABSOLUTE_SAVING)) {
                        struct claim d = c;

                        d.evidence = evidence
                            & ~E_WARMUP_STATED;
                        if (audit_speedup(&d) != 0u) {
                            printf("FAIL ratio needs"
                                   " warmup t=%d\n",
                                   ti);
                            failures++;
                        }
                    }
                    if (got == 0u
                        && (wi == W_SPEEDUP
                            || wi
                                == W_THROUGHPUT_GAIN)
                        && !(evidence
                             & E_WARMUP_STATED)) {
                        printf("FAIL multiplier"
                               " without warmup"
                               " t=%d\n", ti);
                        failures++;
                    }
                    /* Half the time is a 500
                     * reduction but never a 500
                     * throughput gain, and a 2000
                     * speedup is never a 2000
                     * latency ratio. */
                    if (got == 0u
                        && wi == W_TIME_REDUCTION
                        && c.claimed == 500) {
                        struct claim d = c;

                        d.wording = W_THROUGHPUT_GAIN;
                        d.evidence = E_ALL;
                        if (audit_speedup(&d) == 0u) {
                            printf("FAIL reduction"
                                   " sold as gain"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    if (got == 0u && wi == W_SPEEDUP
                        && c.claimed == 2000) {
                        struct claim d = c;

                        d.wording = W_LATENCY_RATIO;
                        d.evidence = E_ALL;
                        if (audit_speedup(&d) == 0u) {
                            printf("FAIL speedup sold"
                                   " as latency"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* No baseline timing, no ratio,
                     * even at full evidence with
                     * every fact. */
                    if (wi != W_PLAIN
                        && c.baseline_ms == 0
                        && novel == 0) {
                        struct claim d = c;

                        d.evidence = E_ALL;
                        d.same_workload = 1;
                        d.timer_verified = 1;
                        d.setup_excluded_fairly = 1;
                        d.repetitions = 10;
                        if (audit_speedup(&d) == 0u) {
                            printf("FAIL ratio of"
                                   " nothing t=%d\n",
                                   ti);
                            failures++;
                        }
                    }
                    /* Monotonicity: more reported
                     * evidence never unpublishes. */
                    if (got == 0u) {
                        for (bit = 1u;
                             bit <= E_BASELINE_IDENTIFIED;
                             bit <<= 1) {
                            struct claim d = c;

                            d.evidence = evidence | bit;
                            if (audit_speedup(&d)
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

    /* Hand-computed fixtures. 200 -> 100 ms gives
     * reduction 500, latency 500, speedup 2000,
     * throughput gain 1000, saving 100 ms;
     * 100 -> 200 ms gives reduction -1000,
     * latency 2000, speedup 500, gain -500,
     * saving -100 ms; 1000 -> 900 ms gives
     * reduction 100, latency 900, speedup 1111,
     * gain 111, saving 100 ms. */
    expect("plain, nothing reported",
           W_PLAIN, 0, 100, 500, 0, 0, 0, 0,
           0u, 0, 0u);
    expect("time reduction 500, half the time",
           W_TIME_REDUCTION, 200, 100, 500, 10,
           1, 1, 1, ratio_evidence, 0, 0u);
    expect("latency ratio 500, same pair",
           W_LATENCY_RATIO, 200, 100, 500, 10,
           1, 1, 1, ratio_evidence, 0, 0u);
    expect("speedup 2000, same pair",
           W_SPEEDUP, 200, 100, 2000, 10,
           1, 1, 1, mult_evidence, 0, 0u);
    expect("throughput gain 1000, not 500",
           W_THROUGHPUT_GAIN, 200, 100, 1000, 10,
           1, 1, 1, mult_evidence, 0, 0u);
    expect("throughput gain sold at reduction value",
           W_THROUGHPUT_GAIN, 200, 100, 500, 10,
           1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("absolute saving 100 ms",
           W_ABSOLUTE_SAVING, 200, 100, 100, 10,
           1, 1, 1, ratio_evidence, 0, 0u);
    expect("saving sold at speedup value",
           W_ABSOLUTE_SAVING, 200, 100, 2000, 10,
           1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("reduction, variance unreported",
           W_TIME_REDUCTION, 200, 100, 500, 10,
           1, 1, 1, ratio_evidence & ~E_VARIANCE_STATED,
           0, E_VARIANCE_STATED);
    expect("speedup, warmup unreported",
           W_SPEEDUP, 200, 100, 2000, 10,
           1, 1, 1, mult_evidence & ~E_WARMUP_STATED,
           0, E_WARMUP_STATED);
    expect("slowdown worded as negative reduction",
           W_TIME_REDUCTION, 100, 200, -1000, 10,
           1, 1, 1, ratio_evidence, 0, 0u);
    expect("slowdown sold as positive reduction",
           W_TIME_REDUCTION, 100, 200, 1000, 10,
           1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("latency 2000 on the slowdown",
           W_LATENCY_RATIO, 100, 200, 2000, 10,
           1, 1, 1, ratio_evidence, 0, 0u);
    expect("speedup 500 on the slowdown",
           W_SPEEDUP, 100, 200, 500, 10,
           1, 1, 1, mult_evidence, 0, 0u);
    expect("throughput gain -500 on the slowdown",
           W_THROUGHPUT_GAIN, 100, 200, -500, 10,
           1, 1, 1, mult_evidence, 0, 0u);
    expect("reduction 100 at exactly 5 repetitions",
           W_TIME_REDUCTION, 1000, 900, 100, 5,
           1, 1, 1, ratio_evidence, 0, 0u);
    expect("same reduction at 4 repetitions",
           W_TIME_REDUCTION, 1000, 900, 100, 4,
           1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("speedup 1111 rounds from 1111.1",
           W_SPEEDUP, 1000, 900, 1111, 10,
           1, 1, 1, mult_evidence, 0, 0u);
    expect("speedup 1112 is not rounding",
           W_SPEEDUP, 1000, 900, 1112, 10,
           1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("gain 111 rounds from 111.1",
           W_THROUGHPUT_GAIN, 1000, 900, 111, 10,
           1, 1, 1, mult_evidence, 0, 0u);
    expect("reduction 333 rounds from 333.3",
           W_TIME_REDUCTION, 300, 200, 333, 10,
           1, 1, 1, ratio_evidence, 0, 0u);
    expect("latency 667 rounds from 666.7",
           W_LATENCY_RATIO, 300, 200, 667, 10,
           1, 1, 1, ratio_evidence, 0, 0u);
    expect("no change, reduction 0",
           W_TIME_REDUCTION, 100, 100, 0, 10,
           1, 1, 1, ratio_evidence, 0, 0u);
    expect("no change, speedup 1000 not 0",
           W_SPEEDUP, 100, 100, 0, 10,
           1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("ratio of no baseline timing",
           W_SPEEDUP, 0, 100, 2000, 10,
           1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("saving from no baseline timing",
           W_ABSOLUTE_SAVING, 0, 100, -100, 10,
           1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("unequal workload",
           W_SPEEDUP, 200, 100, 2000, 10,
           0, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("timer never verified",
           W_TIME_REDUCTION, 200, 100, 500, 10,
           1, 0, 1, E_ALL, 0, R_CONTRADICTED);
    expect("setup handled unfairly",
           W_THROUGHPUT_GAIN, 200, 100, 1000, 10,
           1, 1, 0, E_ALL, 0, R_CONTRADICTED);
    expect("novel speedup claim, otherwise ok",
           W_SPEEDUP, 200, 100, 2000, 10,
           1, 1, 1, E_ALL, 1, R_NOVEL_WORDING);
    expect("malformed timing",
           W_SPEEDUP, -1, 100, 2000, 10,
           1, 1, 1, E_ALL, 0, R_MALFORMED);
    expect("malformed claimed value",
           W_SPEEDUP, 200, 100, 100001, 10,
           1, 1, 1, E_ALL, 0, R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, 200, 100, 500, 10,
           1, 1, 1, E_ALL + 1u, 0, R_MALFORMED);
    expect("malformed fact flag",
           W_TIME_REDUCTION, 200, 100, 500, 10,
           2, 1, 1, E_ALL, 0, R_MALFORMED);
    expect("malformed and novel",
           -1, 200, 100, 500, 10,
           1, 1, 1, E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("speedup_wording_audit37: %d"
               " failure(s)\n", failures);
        return 1;
    }
    printf("speedup_wording_audit37: ok (%d"
           " exhaustive rows vs oracle + fixtures)\n",
           rows);
    return 0;
}
