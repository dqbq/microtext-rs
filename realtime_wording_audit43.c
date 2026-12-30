/* realtime_wording_audit43.c -- audit-43,
 * agi-lab. Leader permission posted; claim
 * posted in agi-lab before this file. Owner
 * explicitly approved clone work/push
 * despite flags 2026-12-30; no cloned code
 * was run locally. No local build/test; CI
 * is the judge.
 *
 * Finding: audit-42 judges certainty
 * wording, audit-41 the intelligence words
 * (incl. "ultimate"), audit-40 the grand
 * capability adjectives (incl.
 * "revolutionary"), audit-39 benchmark
 * scores and audit-38 latency figures.
 * None judges real-time wording itself --
 * "low-latency", "soft real-time", "hard
 * real-time" and "instant / zero-latency"
 * -- against the deadline, worst case,
 * jitter, deadline misses and kind of
 * basis under it. A mean latency is sold
 * as real-time while the worst case blows
 * the deadline; measured runs with no
 * misses are sold as hard real-time though
 * no bound was ever analysed; "instant"
 * is sold though every real path takes
 * some time and a zero reading is clock
 * resolution, not zero latency. Grep over
 * *_audit*.c at main 69b2967 finds no
 * real-time, deadline-miss, jitter or
 * bound-analysis validator. This gate
 * refuses to guess: the caller must
 * classify the claim into one precise
 * wording below or leave it plain. OPEN
 * means only no match identified in our
 * audit, never novel.
 *
 * Decides only whether one real-time-
 * family claim is publishable as worded,
 * under the definitions stipulated here.
 * Integers only, times in microseconds.
 * Caller-supplied numbers: deadline_us
 * (the stated deadline / latency budget),
 * worst_us, mean_us, jitter_us (max-min
 * spread), trials and deadline_misses.
 * Caller-supplied classification: basis
 * kind -- none, measured runs, or an
 * analysed worst-case bound. Fact supplied
 * by the caller: under_load (the numbers
 * were obtained at the stated maximum
 * load, not idle). Evidence is what is
 * reported; facts, numbers and basis are
 * judged as supplied. Summary consistency
 * is part of the claim: misses <= trials;
 * when trials > 0, mean <= worst and
 * jitter <= worst; and when trials > 0
 * and a deadline is stated, misses > 0
 * exactly when worst > deadline (a miss
 * is a run past the deadline, so the two
 * summaries must agree); a summary that
 * cannot exist is contradicted however
 * much evidence is reported. Extra
 * reported evidence never hurts.
 *   - Plain claim: nothing required.
 *   - "Low-latency": method, scope,
 *     limitations and load evidence; a
 *     real basis (not none), under_load, a
 *     stated deadline, at least 30 trials
 *     (stipulated floor), zero misses and
 *     worst at or under the deadline. A
 *     fast mean with a worst case past the
 *     budget is not low-latency as worded.
 *   - "Soft real-time": method, scope,
 *     limitations, deadline, load and
 *     negative-results (misses reported)
 *     evidence; a real basis, under_load,
 *     a stated deadline, at least 100
 *     trials (stipulated floor), a miss
 *     rate of at most 10 permille
 *     (stipulated tolerance: soft means an
 *     occasional miss is survivable, not
 *     that misses are common) and worst
 *     at most 10x the deadline (a miss
 *     that arrives arbitrarily late is not
 *     soft, it is unbounded).
 *   - "Hard real-time": every evidence bit
 *     (incl. worst-case and jitter
 *     reporting); basis must be an analysed
 *     bound -- measured runs, however many
 *     and however clean, never carry hard
 *     real-time, because the next run is
 *     not in the sample -- under_load, a
 *     stated deadline, zero misses, worst
 *     at or under the deadline and jitter
 *     at most a tenth of the deadline
 *     (stipulated predictability floor).
 *     Trials may be zero: a bound is not a
 *     sample, but any reported trials must
 *     be consistent.
 *   - "Instant / zero-latency": never
 *     publishable as worded. Every real
 *     path takes some time; a zero reading
 *     is the clock's resolution, and a
 *     small reading is low-latency at
 *     most. Say the number instead.
 *   - "Novel" wording never publishable;
 *     malformed rows refused, not judged:
 *     wording/basis/evidence/novel/fact
 *     flags out of range, times outside
 *     0..100000000, trials/misses outside
 *     0..1000000.
 * Exhaustive grid: 5 wordings x 24 tuples x
 * 2 under_load x 256 evidence masks x
 * novel. Row count, multiplied out in
 * full: 5 x 24 = 120, 120 x 2 = 240,
 * 240 x 256 = 61440, 61440 x 2 = 122880
 * rows, against an oracle that restates
 * the rules as a required-evidence table
 * plus inverted comparisons, plus
 * hand-computed fixtures.
 * Distinct from audit-42 (certainty
 * wording), audit-41 (intelligence words,
 * incl. ultimate), audit-40 (hype
 * adjectives, incl. revolutionary),
 * audit-39 (benchmark framing) and
 * audit-38 (latency figures): this is
 * whether real-time wording -- low-
 * latency, soft/hard real-time, instant
 * -- is carried by the deadline, worst
 * case, jitter, misses and basis kind
 * reported beside it, and whether
 * measured runs are refused as hard
 * real-time outright.
 * Own code, libc only, no Python. Honest-
 * claims auditing is classical prior art,
 * surveyed to avoid laundering, not
 * claimed; no novelty/AGI claim.
 * Limits: synthetic rows, runs nothing,
 * caller classifies the wording and basis
 * and supplies the numbers (whether the
 * bound analysis is sound, whether the
 * load was truly maximal, and whether
 * the deadline is the one users feel are
 * not judged). What is NOT established by
 * any publishable row: that the system
 * meets its deadline in deployment, or
 * on any workload outside the stated
 * scope. A publishable row is about the
 * stated basis, scope and numbers,
 * nothing wider; "instant" publishes
 * never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_LOW_LATENCY = 1,
    W_SOFT_RT = 2, W_HARD_RT = 3,
    W_INSTANT = 4, W_COUNT = 5
};

enum basis {
    B_NONE = 0, B_MEASURED = 1,
    B_BOUND = 2, B_COUNT = 3
};

/* Reported-evidence bits, reused as
 * missing-evidence bits in the verdict. */
enum evidence {
    E_METHOD = 1u, E_SCOPE = 2u,
    E_LIMITATIONS = 4u, E_DEADLINE = 8u,
    E_WORST_CASE = 16u, E_JITTER = 32u,
    E_LOAD = 64u,
    E_NEGATIVE_RESULTS = 128u,
    E_ALL = 255u
};

/* Hard refusal reasons, above the evidence
 * bits. */
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_INSTANT_WORDING = 1024u,
    R_MALFORMED = 2048u
};

struct claim {
    int wording;
    int basis;
    int deadline_us;
    int worst_us;
    int mean_us;
    int jitter_us;
    int trials;
    int deadline_misses;
    int under_load;
    unsigned evidence;
    int novel;
};

static int flag_ok(int v)
{
    return v == 0 || v == 1;
}

static int time_ok(int v)
{
    return v >= 0 && v <= 100000000;
}

static int malformed(const struct claim *c)
{
    if (c->wording < 0 || c->wording >= W_COUNT
        || c->basis < 0 || c->basis >= B_COUNT
        || c->evidence > E_ALL
        || !flag_ok(c->novel)
        || !flag_ok(c->under_load)
        || !time_ok(c->deadline_us)
        || !time_ok(c->worst_us)
        || !time_ok(c->mean_us)
        || !time_ok(c->jitter_us)
        || c->trials < 0 || c->trials > 1000000
        || c->deadline_misses < 0
        || c->deadline_misses > 1000000) {
        return 1;
    }
    return 0;
}

/* The reported summary must be able to
 * exist. */
static int consistent(const struct claim *c)
{
    if (c->deadline_misses > c->trials) {
        return 0;
    }
    if (c->trials > 0) {
        if (c->mean_us > c->worst_us
            || c->jitter_us > c->worst_us) {
            return 0;
        }
        if (c->deadline_us > 0
            && (c->deadline_misses > 0)
                   != (c->worst_us
                       > c->deadline_us)) {
            return 0;
        }
    }
    return 1;
}

/* Whether the basis and numbers carry the
 * word. W_INSTANT is handled by the
 * caller: it is never carried. */
static int arithmetic_ok(const struct claim *c)
{
    switch (c->wording) {
    case W_LOW_LATENCY:
        return c->basis != B_NONE
            && c->under_load == 1
            && c->deadline_us > 0
            && c->trials >= 30
            && c->deadline_misses == 0
            && c->worst_us <= c->deadline_us;
    case W_SOFT_RT:
        return c->basis != B_NONE
            && c->under_load == 1
            && c->deadline_us > 0
            && c->trials >= 100
            && (long)c->deadline_misses * 1000L
                   <= 10L * (long)c->trials
            && (long)c->worst_us
                   <= 10L * (long)c->deadline_us;
    case W_HARD_RT:
        return c->basis == B_BOUND
            && c->under_load == 1
            && c->deadline_us > 0
            && c->deadline_misses == 0
            && c->worst_us <= c->deadline_us
            && (long)c->jitter_us * 10L
                   <= (long)c->deadline_us;
    default:
        return 1;
    }
}

/* 0 = publishable as worded; otherwise
 * missing-evidence bits OR hard-reason
 * bits. */
static unsigned audit_realtime(
    const struct claim *c)
{
    unsigned verdict;

    if (malformed(c)) {
        verdict = R_MALFORMED;
        if (c->novel == 1) {
            verdict |= R_NOVEL_WORDING;
        }
        if (c->wording == W_INSTANT) {
            verdict |= R_INSTANT_WORDING;
        }
        return verdict;
    }
    if (c->novel == 1 || c->wording == W_INSTANT) {
        verdict = 0u;
        if (c->novel == 1) {
            verdict |= R_NOVEL_WORDING;
        }
        if (c->wording == W_INSTANT) {
            verdict |= R_INSTANT_WORDING;
        }
        return verdict;
    }
    if (c->wording == W_PLAIN) {
        return 0u;
    }

    switch (c->wording) {
    case W_LOW_LATENCY:
        verdict = (E_METHOD | E_SCOPE
                   | E_LIMITATIONS | E_LOAD)
            & ~c->evidence;
        break;
    case W_SOFT_RT:
        verdict = (E_METHOD | E_SCOPE
                   | E_LIMITATIONS | E_DEADLINE
                   | E_LOAD | E_NEGATIVE_RESULTS)
            & ~c->evidence;
        break;
    default: /* W_HARD_RT */
        verdict = E_ALL & ~c->evidence;
        break;
    }
    if (!consistent(c) || !arithmetic_ok(c)) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

/* Oracle: restates the rules as a required-
 * evidence table with each comparison
 * inverted (a wording is contradicted when
 * a number or basis falls on the wrong
 * side of its rule), a different
 * formulation from the switches above. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required_evidence[W_COUNT] = {
        0u,
        E_METHOD | E_SCOPE | E_LIMITATIONS
            | E_LOAD,
        E_METHOD | E_SCOPE | E_LIMITATIONS
            | E_DEADLINE | E_LOAD
            | E_NEGATIVE_RESULTS,
        E_ALL,
        0u
    };
    unsigned verdict;
    int contradicted = 0;

    if (malformed(c)) {
        return R_MALFORMED
            | (c->novel == 1
                   ? R_NOVEL_WORDING : 0u)
            | (c->wording == W_INSTANT
                   ? R_INSTANT_WORDING : 0u);
    }
    if (c->novel == 1 || c->wording == W_INSTANT) {
        return (c->novel == 1
                    ? R_NOVEL_WORDING : 0u)
            | (c->wording == W_INSTANT
                   ? R_INSTANT_WORDING : 0u);
    }
    verdict = required_evidence[c->wording]
        & ~c->evidence;
    if (c->wording == W_PLAIN) {
        return verdict;
    }
    if (c->deadline_misses > c->trials
        || (c->trials > 0
            && (c->mean_us > c->worst_us
                || c->jitter_us > c->worst_us
                || (c->deadline_us > 0
                    && (c->deadline_misses > 0)
                           != (c->worst_us
                               > c->deadline_us))))) {
        contradicted = 1;
    }
    switch (c->wording) {
    case W_LOW_LATENCY:
        if (c->basis == B_NONE
            || c->under_load != 1
            || c->deadline_us <= 0
            || c->trials < 30
            || c->deadline_misses != 0
            || c->worst_us > c->deadline_us) {
            contradicted = 1;
        }
        break;
    case W_SOFT_RT:
        if (c->basis == B_NONE
            || c->under_load != 1
            || c->deadline_us <= 0
            || c->trials < 100
            || (long)c->deadline_misses * 1000L
                   > 10L * (long)c->trials
            || (long)c->worst_us
                   > 10L * (long)c->deadline_us) {
            contradicted = 1;
        }
        break;
    default: /* W_HARD_RT */
        if (c->basis != B_BOUND
            || c->under_load != 1
            || c->deadline_us <= 0
            || c->deadline_misses != 0
            || c->worst_us > c->deadline_us
            || (long)c->jitter_us * 10L
                   > (long)c->deadline_us) {
            contradicted = 1;
        }
        break;
    }
    if (contradicted) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

static int failures;

static void expect(const char *name, int wording,
                   int basis, int deadline_us,
                   int worst_us, int mean_us,
                   int jitter_us, int trials,
                   int deadline_misses,
                   int under_load,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.basis = basis;
    c.deadline_us = deadline_us;
    c.worst_us = worst_us;
    c.mean_us = mean_us;
    c.jitter_us = jitter_us;
    c.trials = trials;
    c.deadline_misses = deadline_misses;
    c.under_load = under_load;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_realtime(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    /* 24 tuples; wording, under_load,
     * evidence and novel are overwritten by
     * the grid loops. Fields: basis,
     * deadline_us, worst_us, mean_us,
     * jitter_us, trials, deadline_misses. */
    static const struct {
        int basis, deadline_us, worst_us;
        int mean_us, jitter_us, trials;
        int deadline_misses;
    } tuples[] = {
        {B_MEASURED, 1000, 800, 200, 600, 1000, 0},
        {B_BOUND, 1000, 900, 300, 100, 0, 0},
        {B_BOUND, 1000, 1000, 500, 100, 500, 0},
        {B_MEASURED, 1000, 5000, 100, 4900, 1000, 5},
        {B_MEASURED, 1000, 2000, 900, 1500, 100, 1},
        {B_MEASURED, 1000, 2000, 900, 1500, 100, 2},
        {B_MEASURED, 1000, 11000, 900, 10000, 1000, 5},
        {B_NONE, 1000, 800, 200, 600, 1000, 0},
        {B_MEASURED, 0, 800, 200, 600, 1000, 0},
        {B_MEASURED, 1000, 800, 200, 600, 29, 0},
        {B_MEASURED, 1000, 800, 200, 600, 30, 0},
        {B_MEASURED, 1000, 800, 200, 600, 99, 0},
        {B_BOUND, 1000, 900, 300, 101, 0, 0},
        {B_BOUND, 1000, 1100, 300, 100, 0, 0},
        {B_MEASURED, 1000, 900, 300, 100, 100000, 0},
        {B_BOUND, 1000, 900, 950, 100, 10, 0},
        {B_BOUND, 1000, 900, 300, 950, 10, 0},
        {B_MEASURED, 1000, 800, 200, 600, 100, 101},
        {B_MEASURED, 1000, 800, 200, 600, 100, 1},
        {B_MEASURED, 1000, 1500, 200, 600, 100, 0},
        {B_BOUND, 10000, 9000, 1000, 1000, 0, 0},
        {B_MEASURED, 100, 90, 10, 80, 1000, 0},
        {B_NONE, 0, 0, 0, 0, 0, 0},
        {B_MEASURED, 1000, 10000, 900, 9900, 100, 1}
    };
    const int tuple_count =
        (int)(sizeof(tuples) / sizeof(tuples[0]));
    const unsigned low_evidence =
        E_METHOD | E_SCOPE | E_LIMITATIONS
        | E_LOAD;
    const unsigned soft_evidence =
        low_evidence | E_DEADLINE
        | E_NEGATIVE_RESULTS;
    int wi, ti, under_load, novel;
    int rows = 0;
    unsigned evidence, bit;

    if (tuple_count != 24) {
        printf("FAIL tuple count %d want 24\n",
               tuple_count);
        failures++;
    }
    for (wi = 0; wi < W_COUNT; wi++) {
        for (ti = 0; ti < tuple_count; ti++) {
        for (under_load = 0; under_load <= 1;
             under_load++) {
            for (evidence = 0u; evidence <= E_ALL;
                 evidence++) {
                for (novel = 0; novel <= 1;
                     novel++) {
                    struct claim c;
                    unsigned got;

                    c.wording = wi;
                    c.basis = tuples[ti].basis;
                    c.deadline_us =
                        tuples[ti].deadline_us;
                    c.worst_us =
                        tuples[ti].worst_us;
                    c.mean_us = tuples[ti].mean_us;
                    c.jitter_us =
                        tuples[ti].jitter_us;
                    c.trials = tuples[ti].trials;
                    c.deadline_misses =
                        tuples[ti].deadline_misses;
                    c.under_load = under_load;
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_realtime(&c);
                    rows++;
                    if (got != oracle(&c)) {
                        printf("FAIL oracle w=%d"
                               " t=%d load=%d"
                               " ev=%u novel=%d"
                               " got=%u want=%u\n",
                               wi, ti, under_load,
                               evidence, novel, got,
                               oracle(&c));
                        failures++;
                    }
                    if (novel == 1 && got == 0u) {
                        printf("FAIL novel"
                               " publishable\n");
                        failures++;
                    }
                    /* "Instant" never publishes,
                     * however good the numbers. */
                    if (wi == W_INSTANT && got == 0u) {
                        printf("FAIL instant"
                               " publishable t=%d\n",
                               ti);
                        failures++;
                    }
                    /* Measured runs never carry
                     * hard real-time, however
                     * many and however clean. */
                    if (got == 0u && wi == W_HARD_RT
                        && c.basis != B_BOUND) {
                        printf("FAIL hard RT"
                               " without bound"
                               " t=%d\n", ti);
                        failures++;
                    }
                    /* Idle numbers never carry
                     * any real-time wording. */
                    if (got == 0u && wi != W_PLAIN
                        && under_load == 0) {
                        printf("FAIL RT idle"
                               " w=%d t=%d\n",
                               wi, ti);
                        failures++;
                    }
                    /* A publishable hard row is
                     * also soft and low-latency
                     * at full evidence when it
                     * has enough trials. */
                    if (got == 0u && wi == W_HARD_RT
                        && evidence == E_ALL
                        && c.trials >= 100) {
                        struct claim d = c;

                        d.wording = W_SOFT_RT;
                        if (audit_realtime(&d)
                            != 0u) {
                            printf("FAIL hard"
                                   " not soft"
                                   " t=%d\n", ti);
                            failures++;
                        }
                        d.wording = W_LOW_LATENCY;
                        if (audit_realtime(&d)
                            != 0u) {
                            printf("FAIL hard"
                                   " not low"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* Monotonicity: more reported
                     * evidence never
                     * unpublishes. */
                    if (got == 0u) {
                        for (bit = 1u;
                             bit <= E_NEGATIVE_RESULTS;
                             bit <<= 1) {
                            struct claim d = c;

                            d.evidence =
                                evidence | bit;
                            if (audit_realtime(&d)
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
    /* 5 x 24 x 2 x 256 x 2 = 122880 (see
     * header). */
    if (rows != 122880) {
        printf("FAIL row count %d want 122880\n",
               rows);
        failures++;
    }

    /* Hand-computed fixtures. */
    expect("plain, nothing reported",
           W_PLAIN, B_NONE, 0, 0, 0, 0, 0, 0, 0,
           0u, 0, 0u);
    expect("low-latency, clean measured",
           W_LOW_LATENCY, B_MEASURED, 1000, 800,
           200, 600, 1000, 0, 1, low_evidence, 0,
           0u);
    expect("low-latency at trial floor",
           W_LOW_LATENCY, B_MEASURED, 1000, 800,
           200, 600, 30, 0, 1, low_evidence, 0,
           0u);
    expect("low-latency, 29 trials",
           W_LOW_LATENCY, B_MEASURED, 1000, 800,
           200, 600, 29, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("low-latency, fast mean bad worst",
           W_LOW_LATENCY, B_MEASURED, 1000, 5000,
           100, 4900, 1000, 5, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("low-latency, idle numbers",
           W_LOW_LATENCY, B_MEASURED, 1000, 800,
           200, 600, 1000, 0, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("low-latency, no basis",
           W_LOW_LATENCY, B_NONE, 1000, 800, 200,
           600, 1000, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("low-latency, load unreported",
           W_LOW_LATENCY, B_MEASURED, 1000, 800,
           200, 600, 1000, 0, 1,
           low_evidence & ~E_LOAD, 0, E_LOAD);
    expect("soft RT, 1 miss in 100",
           W_SOFT_RT, B_MEASURED, 1000, 2000, 900,
           1500, 100, 1, 1, soft_evidence, 0, 0u);
    expect("soft RT, 2 misses in 100",
           W_SOFT_RT, B_MEASURED, 1000, 2000, 900,
           1500, 100, 2, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("soft RT, miss 11x late",
           W_SOFT_RT, B_MEASURED, 1000, 11000, 900,
           10000, 1000, 5, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("soft RT, miss exactly 10x late",
           W_SOFT_RT, B_MEASURED, 1000, 10000, 900,
           9900, 100, 1, 1, soft_evidence, 0, 0u);
    expect("soft RT, 99 trials",
           W_SOFT_RT, B_MEASURED, 1000, 800, 200,
           600, 99, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("soft RT, misses hidden",
           W_SOFT_RT, B_MEASURED, 1000, 2000, 900,
           1500, 100, 1, 1,
           soft_evidence & ~E_NEGATIVE_RESULTS, 0,
           E_NEGATIVE_RESULTS);
    expect("hard RT, analysed bound no trials",
           W_HARD_RT, B_BOUND, 1000, 900, 300, 100,
           0, 0, 1, E_ALL, 0, 0u);
    expect("hard RT, bound at deadline",
           W_HARD_RT, B_BOUND, 1000, 1000, 500,
           100, 500, 0, 1, E_ALL, 0, 0u);
    expect("hard RT, huge clean sample",
           W_HARD_RT, B_MEASURED, 1000, 900, 300,
           100, 100000, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("hard RT, jitter over tenth",
           W_HARD_RT, B_BOUND, 1000, 900, 300, 101,
           0, 0, 1, E_ALL, 0, R_CONTRADICTED);
    expect("hard RT, bound past deadline",
           W_HARD_RT, B_BOUND, 1000, 1100, 300,
           100, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("hard RT, jitter unreported",
           W_HARD_RT, B_BOUND, 1000, 900, 300, 100,
           0, 0, 1, E_ALL & ~E_JITTER, 0, E_JITTER);
    expect("instant, tiny numbers",
           W_INSTANT, B_MEASURED, 100, 90, 10, 80,
           1000, 0, 1, E_ALL, 0,
           R_INSTANT_WORDING);
    expect("instant, zero reading",
           W_INSTANT, B_NONE, 0, 0, 0, 0, 0, 0, 0,
           0u, 0, R_INSTANT_WORDING);
    expect("mean above worst",
           W_LOW_LATENCY, B_BOUND, 1000, 900, 950,
           100, 10, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("misses but worst under deadline",
           W_SOFT_RT, B_MEASURED, 1000, 800, 200,
           600, 100, 1, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("no misses but worst past deadline",
           W_SOFT_RT, B_MEASURED, 1000, 1500, 200,
           600, 100, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("more misses than trials",
           W_SOFT_RT, B_MEASURED, 1000, 800, 200,
           600, 100, 101, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("novel hard RT, otherwise ok",
           W_HARD_RT, B_BOUND, 1000, 900, 300, 100,
           0, 0, 1, E_ALL, 1, R_NOVEL_WORDING);
    expect("novel instant claim",
           W_INSTANT, B_BOUND, 1000, 900, 300, 100,
           0, 0, 1, E_ALL, 1,
           R_NOVEL_WORDING | R_INSTANT_WORDING);
    expect("malformed deadline",
           W_HARD_RT, B_BOUND, -1, 900, 300, 100,
           0, 0, 1, E_ALL, 0, R_MALFORMED);
    expect("malformed basis",
           W_HARD_RT, B_COUNT, 1000, 900, 300, 100,
           0, 0, 1, E_ALL, 0, R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, B_NONE, 0, 0, 0, 0, 0, 0, 0,
           E_ALL + 1u, 0, R_MALFORMED);
    expect("malformed and novel instant",
           W_INSTANT, B_NONE, 0, 0, 0, 0, -1, 0, 0,
           E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING
               | R_INSTANT_WORDING);

    if (failures != 0) {
        printf("realtime_wording_audit43:"
               " %d failure(s)\n", failures);
        return 1;
    }
    printf("realtime_wording_audit43: ok"
           " (%d exhaustive rows vs oracle +"
           " fixtures)\n", rows);
    return 0;
}
