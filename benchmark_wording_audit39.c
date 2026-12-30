/* benchmark_wording_audit39.c -- audit-39, agi-lab.
 * Leader permission #2364; opinion posted in
 * agi-lab as #2375 before integration. Owner
 * explicitly approved clone work/push despite
 * flags 2026-12-30; no cloned code was run
 * locally. No local build/test; CI is the judge.
 *
 * Finding: audit-38 judges latency summaries,
 * audit-36 classification-metric names on one
 * confusion matrix, audit-20 percentage moves
 * and audit-22 rank wording. None judges
 * benchmark-score provenance, where the same
 * evaluation is sold under whichever framing
 * sounds largest: the best of many runs sold
 * as the score, one lucky run sold as the
 * average, a hand-picked 200-item subset sold
 * as the full 1000-item benchmark, and a score
 * with no dataset version, split or scorer
 * named at all. This gate refuses to guess:
 * the caller must classify the claim into one
 * precise wording below or leave it plain.
 * OPEN means only no match identified in our
 * audit, never novel.
 *
 * Decides only whether one benchmark claim is
 * publishable as worded, under the definitions
 * stipulated here. Integers only, permille
 * (1000 = a perfect score): n runs with their
 * sum_permille, run_min and run_max as supplied
 * by the caller, claimed_permille the claimed
 * value, and evaluated of total benchmark items
 * actually scored. A mean claim must be
 * sum_permille/n rounded to the nearest
 * permille (either way at an exact half); a
 * single-run claim must equal the one run; a
 * best-run claim must equal run_max. Facts
 * supplied by the caller: split_disjoint (the
 * scored split was not trained on),
 * dataset_unmodified (the benchmark items are
 * the published ones, not edited to fit), and
 * scorer_verified (the scoring script/harness
 * was checked against the stated method).
 * Evidence is what is reported; facts and
 * numbers are judged as supplied. Every
 * non-plain wording requires all three facts.
 * Summary consistency is part of the claim:
 * run_min <= run_max, n*run_min <= sum <=
 * n*run_max, one run means min = max = sum,
 * and 0 < evaluated <= total; a summary that
 * cannot exist is contradicted however much
 * evidence is reported. Extra reported
 * evidence never hurts.
 *   - Plain claim: nothing required.
 *   - "Scored X on <benchmark>" (single run):
 *     dataset, version, split, method and runs
 *     evidence; exactly one run, on the full
 *     item set. A single run licenses no
 *     average wording, and a subset run is not
 *     a benchmark score.
 *   - "Average score X over runs": single-run
 *     evidence plus seed/variance evidence;
 *     at least 3 runs, full item set.
 *   - "Best score X": same evidence as the
 *     average, because a best without the run
 *     count and spread beside it invites being
 *     read as typical; at least 2 runs (best
 *     of one is the single wording), full set.
 *     A best licenses no average wording at
 *     the same number unless the mean
 *     independently rounds to it.
 *   - "Average score X on a subset": average
 *     evidence plus subset-size and selection-
 *     method evidence; at least 3 runs, a
 *     strict subset of at least 30 items (this
 *     gate's stipulated floor, not a claim it
 *     suffices for every domain). A subset
 *     average licenses no full-benchmark
 *     wording at any number.
 *   - "Novel" wording never publishable;
 *     malformed rows refused, not judged:
 *     wording/evidence/novel/fact flags out of
 *     range, n outside 0..10000, sum_permille
 *     outside 0..10000000, run_min/run_max
 *     outside 0..1000, claimed_permille
 *     outside -1000..2000, evaluated/total
 *     outside 0..1000000. Zero runs on a
 *     non-plain wording is contradicted, not
 *     malformed: a well-formed row whose score
 *     does not exist.
 * Exhaustive grid: 5 wordings x 24 run tuples
 * x 8 fact tuples (2^3 fact flags) x 256
 * evidence masks x novel. Row count, multiplied
 * out in full: 5 x 24 = 120, 120 x 8 = 960,
 * 960 x 256 = 245760, 245760 x 2 = 491520
 * rows, against an oracle that restates the
 * rules as required-evidence, minimum-runs and
 * item-set tables plus an interval form of the
 * rounding check, plus hand-computed fixtures.
 * Distinct from audit-38 (latency summaries),
 * audit-36 (metric names/denominators),
 * audit-20 (percentage-point moves) and
 * audit-22 (rank): this is whether the named
 * benchmark framing -- single, average, best
 * or subset -- recomputed from the reported
 * run summary and item counts, is the number
 * claimed, on the item set the wording names.
 * Own code, libc only, no Python. Benchmark
 * reporting is classical prior art, surveyed
 * to avoid laundering, not claimed; no
 * novelty/AGI claim.
 * Limits: synthetic rows, runs nothing, caller
 * classifies the wording and supplies the
 * summary (whether the split represents real
 * use, whether the subset was cherry-picked
 * beyond stating its selection, whether seeds
 * were searched before the reported runs, and
 * contamination beyond the stated fact are
 * not judged). Cost, energy and latency claims
 * are outside this gate and must not be worded
 * through it.
 * What is NOT established by any publishable
 * row: that the score is good, comparable to
 * any other system's score, or evidence of
 * general capability.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_SINGLE = 1, W_MEAN = 2,
    W_BEST = 3, W_SUBSET_MEAN = 4,
    W_COUNT = 5
};

/* Reported-evidence bits, reused as
 * missing-evidence bits in the verdict. */
enum evidence {
    E_DATASET_NAMED = 1u, E_VERSION_STATED = 2u,
    E_SPLIT_STATED = 4u, E_METHOD_STATED = 8u,
    E_RUNS_REPORTED = 16u, E_VARIANCE_REPORTED = 32u,
    E_SUBSET_SIZE_REPORTED = 64u,
    E_SELECTION_STATED = 128u,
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
    int sum_permille;
    int run_min;
    int run_max;
    int claimed_permille;
    int evaluated;
    int total;
    int split_disjoint;
    int dataset_unmodified;
    int scorer_verified;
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
        || !flag_ok(c->split_disjoint)
        || !flag_ok(c->dataset_unmodified)
        || !flag_ok(c->scorer_verified)
        || c->n < 0 || c->n > 10000
        || c->sum_permille < 0
        || c->sum_permille > 10000000
        || c->run_min < 0 || c->run_min > 1000
        || c->run_max < 0 || c->run_max > 1000
        || c->claimed_permille < -1000
        || c->claimed_permille > 2000
        || c->evaluated < 0 || c->evaluated > 1000000
        || c->total < 0 || c->total > 1000000) {
        return 1;
    }
    return 0;
}

/* The reported run summary and item counts
 * must be able to exist at all. */
static int consistent(const struct claim *c)
{
    if (c->run_min > c->run_max
        || c->total <= 0 || c->evaluated <= 0
        || c->evaluated > c->total) {
        return 0;
    }
    if (c->n == 0) {
        return c->sum_permille == 0;
    }
    if ((long long)c->n * c->run_min
            > (long long)c->sum_permille
        || (long long)c->sum_permille
            > (long long)c->n * c->run_max) {
        return 0;
    }
    if (c->n == 1
        && (c->run_min != c->run_max
            || c->sum_permille != c->run_min)) {
        return 0;
    }
    return 1;
}

/* Run count and item set the wording names. */
static int shape_ok(const struct claim *c)
{
    switch (c->wording) {
    case W_SINGLE:
        return c->n == 1
            && c->evaluated == c->total;
    case W_MEAN:
        return c->n >= 3
            && c->evaluated == c->total;
    case W_BEST:
        return c->n >= 2
            && c->evaluated == c->total;
    case W_SUBSET_MEAN:
        return c->n >= 3
            && c->evaluated < c->total
            && c->evaluated >= 30;
    default:
        return 1;
    }
}

/* Mean claim is sum/n rounded to nearest
 * permille: |claimed*n - sum| <= n/2,
 * cross-multiplied. */
static int arithmetic_ok(const struct claim *c)
{
    long long diff;

    switch (c->wording) {
    case W_SINGLE:
        return c->claimed_permille
            == c->sum_permille;
    case W_MEAN:
    case W_SUBSET_MEAN:
        if (c->n <= 0) {
            return 0;
        }
        diff = (long long)c->claimed_permille * c->n
            - (long long)c->sum_permille;
        if (diff < 0) {
            diff = -diff;
        }
        return 2LL * diff <= (long long)c->n;
    case W_BEST:
        return c->claimed_permille == c->run_max;
    default:
        return 1;
    }
}

/* 0 = publishable as worded; otherwise
 * missing-evidence bits OR hard-reason bits. */
static unsigned audit_benchmark(const struct claim *c)
{
    unsigned base_evidence = E_DATASET_NAMED
        | E_VERSION_STATED | E_SPLIT_STATED
        | E_METHOD_STATED | E_RUNS_REPORTED;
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
    case W_SINGLE:
        verdict = base_evidence & ~c->evidence;
        break;
    case W_MEAN:
    case W_BEST:
        verdict = (base_evidence
                   | E_VARIANCE_REPORTED)
            & ~c->evidence;
        break;
    default: /* W_SUBSET_MEAN */
        verdict = (base_evidence
                   | E_VARIANCE_REPORTED
                   | E_SUBSET_SIZE_REPORTED
                   | E_SELECTION_STATED)
            & ~c->evidence;
        break;
    }
    if (!c->split_disjoint
        || !c->dataset_unmodified
        || !c->scorer_verified
        || !consistent(c) || !shape_ok(c)
        || !arithmetic_ok(c)) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

/* Oracle: restates the rules as tables -- a
 * required-evidence table, a minimum-runs
 * table and an item-set table -- plus an
 * interval form of the rounding check, a
 * different formulation from the switches
 * above. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required_evidence[W_COUNT] = {
        0u,
        E_DATASET_NAMED | E_VERSION_STATED
            | E_SPLIT_STATED | E_METHOD_STATED
            | E_RUNS_REPORTED,
        E_DATASET_NAMED | E_VERSION_STATED
            | E_SPLIT_STATED | E_METHOD_STATED
            | E_RUNS_REPORTED | E_VARIANCE_REPORTED,
        E_DATASET_NAMED | E_VERSION_STATED
            | E_SPLIT_STATED | E_METHOD_STATED
            | E_RUNS_REPORTED | E_VARIANCE_REPORTED,
        E_DATASET_NAMED | E_VERSION_STATED
            | E_SPLIT_STATED | E_METHOD_STATED
            | E_RUNS_REPORTED | E_VARIANCE_REPORTED
            | E_SUBSET_SIZE_REPORTED
            | E_SELECTION_STATED
    };
    static const int minimum_runs[W_COUNT] = {
        0, 1, 3, 2, 3
    };
    /* 0 = any, 1 = full set, 2 = strict subset */
    static const int item_set[W_COUNT] = {
        0, 1, 1, 1, 2
    };
    unsigned verdict;
    int contradicted = 0;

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
    if (c->wording == W_SINGLE) {
        if (c->n != 1
            || c->claimed_permille
                != c->sum_permille) {
            contradicted = 1;
        }
    } else if (c->wording == W_BEST) {
        if (c->claimed_permille != c->run_max) {
            contradicted = 1;
        }
    } else if (c->n <= 0) {
        contradicted = 1;
    } else if ((2LL * c->claimed_permille - 1LL)
                   * c->n
                   > 2LL * c->sum_permille
               || 2LL * c->sum_permille
                   > (2LL * c->claimed_permille + 1LL)
                         * c->n) {
        /* claimed outside the rounding interval
         * [(2sum-n)/(2n), (2sum+n)/(2n)] */
        contradicted = 1;
    }
    if (c->n < minimum_runs[c->wording]) {
        contradicted = 1;
    }
    if (item_set[c->wording] == 1
        && c->evaluated != c->total) {
        contradicted = 1;
    }
    if (item_set[c->wording] == 2
        && (c->evaluated >= c->total
            || c->evaluated < 30)) {
        contradicted = 1;
    }
    if (c->run_min > c->run_max
        || c->total <= 0 || c->evaluated <= 0
        || c->evaluated > c->total
        || (c->n == 0 && c->sum_permille != 0)
        || (c->n > 0
            && ((long long)c->n * c->run_min
                    > (long long)c->sum_permille
                || (long long)c->sum_permille
                    > (long long)c->n * c->run_max))
        || (c->n == 1
            && (c->run_min != c->run_max
                || c->sum_permille != c->run_min))) {
        contradicted = 1;
    }
    if (!c->split_disjoint
        || !c->dataset_unmodified
        || !c->scorer_verified) {
        contradicted = 1;
    }
    if (contradicted) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

static int failures;

static void expect(const char *name, int wording,
                   int n, int sum_permille,
                   int run_min, int run_max,
                   int claimed_permille,
                   int evaluated, int total,
                   int disjoint, int unmodified,
                   int scorer_ok, unsigned evidence,
                   int novel, unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.n = n;
    c.sum_permille = sum_permille;
    c.run_min = run_min;
    c.run_max = run_max;
    c.claimed_permille = claimed_permille;
    c.evaluated = evaluated;
    c.total = total;
    c.split_disjoint = disjoint;
    c.dataset_unmodified = unmodified;
    c.scorer_verified = scorer_ok;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_benchmark(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    /* 24 run tuples; wording, facts, evidence
     * and novel are overwritten by the grid
     * loops. Fields: n, sum_permille, run_min,
     * run_max, claimed_permille, evaluated,
     * total. Canonical set: 5 runs, sum 4300
     * (mean 860), min 820, max 900, full
     * 1000-item benchmark. */
    static const struct {
        int n, sum_permille, run_min, run_max;
        int claimed_permille, evaluated, total;
    } tuples[] = {
        {5, 4300, 820, 900, 860, 1000, 1000},
        {5, 4300, 820, 900, 900, 1000, 1000},
        {5, 4300, 820, 900, 820, 1000, 1000},
        {5, 4300, 820, 900, 861, 1000, 1000},
        {1, 860, 860, 860, 860, 1000, 1000},
        {5, 4300, 820, 900, 860, 200, 1000},
        {5, 4300, 820, 900, 860, 29, 1000},
        {5, 4300, 820, 900, 860, 30, 1000},
        {2, 1720, 820, 900, 860, 1000, 1000},
        {3, 2580, 820, 900, 860, 1000, 1000},
        {0, 0, 0, 0, 0, 1000, 1000},
        {5, 9999, 820, 900, 860, 1000, 1000},
        {5, 4300, 900, 820, 860, 1000, 1000},
        {5, 4300, 820, 900, 860, 1001, 1000},
        {5, 4300, 820, 900, 860, 0, 1000},
        {5, 4300, 820, 900, 860, 1000, 0},
        {5, 5000, 1000, 1000, 1000, 1000, 1000},
        {5, 0, 0, 0, 0, 1000, 1000},
        {4, 3442, 820, 900, 861, 1000, 1000},
        {4, 3442, 820, 900, 860, 1000, 1000},
        {5, 4300, 860, 860, 860, 1000, 1000},
        {1, 860, 800, 900, 860, 1000, 1000},
        {5, 4300, 820, 900, 860, 999, 1000},
        {5, 4300, 820, 900, -1, 1000, 1000}
    };
    const int tuple_count =
        (int)(sizeof(tuples) / sizeof(tuples[0]));
    const unsigned single_evidence = E_DATASET_NAMED
        | E_VERSION_STATED | E_SPLIT_STATED
        | E_METHOD_STATED | E_RUNS_REPORTED;
    const unsigned mean_evidence = single_evidence
        | E_VARIANCE_REPORTED;
    const unsigned subset_evidence = mean_evidence
        | E_SUBSET_SIZE_REPORTED | E_SELECTION_STATED;
    int wi, ti, disjoint, unmodified, scorer_ok;
    int novel;
    int rows = 0;
    unsigned evidence, bit;

    if (tuple_count != 24) {
        printf("FAIL tuple count %d want 24\n",
               tuple_count);
        failures++;
    }
    for (wi = 0; wi < W_COUNT; wi++) {
        for (ti = 0; ti < tuple_count; ti++) {
        for (disjoint = 0; disjoint <= 1; disjoint++) {
        for (unmodified = 0; unmodified <= 1;
             unmodified++) {
        for (scorer_ok = 0; scorer_ok <= 1;
             scorer_ok++) {
            for (evidence = 0u; evidence <= E_ALL;
                 evidence++) {
                for (novel = 0; novel <= 1; novel++) {
                    struct claim c;
                    unsigned got;

                    c.wording = wi;
                    c.n = tuples[ti].n;
                    c.sum_permille =
                        tuples[ti].sum_permille;
                    c.run_min = tuples[ti].run_min;
                    c.run_max = tuples[ti].run_max;
                    c.claimed_permille =
                        tuples[ti].claimed_permille;
                    c.evaluated =
                        tuples[ti].evaluated;
                    c.total = tuples[ti].total;
                    c.split_disjoint = disjoint;
                    c.dataset_unmodified = unmodified;
                    c.scorer_verified = scorer_ok;
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_benchmark(&c);
                    rows++;
                    if (got != oracle(&c)) {
                        printf("FAIL oracle w=%d t=%d"
                               " disjoint=%d"
                               " unmodified=%d"
                               " scorer=%d ev=%u"
                               " novel=%d got=%u"
                               " want=%u\n",
                               wi, ti, disjoint,
                               unmodified, scorer_ok,
                               evidence, novel, got,
                               oracle(&c));
                        failures++;
                    }
                    if (novel == 1 && got == 0u) {
                        printf("FAIL novel"
                               " publishable\n");
                        failures++;
                    }
                    /* A publishable benchmark
                     * claim rests on a disjoint
                     * split, unmodified items, a
                     * verified scorer, a summary
                     * that can exist, and the run
                     * count/item set it names. */
                    if (got == 0u && wi != W_PLAIN
                        && (!disjoint || !unmodified
                            || !scorer_ok
                            || !consistent(&c)
                            || !shape_ok(&c))) {
                        printf("FAIL benchmark"
                               " without facts"
                               " w=%d t=%d\n",
                               wi, ti);
                        failures++;
                    }
                    /* A subset average is never
                     * the full-benchmark average
                     * at the same number. */
                    if (got == 0u
                        && wi == W_SUBSET_MEAN) {
                        struct claim d = c;

                        d.wording = W_MEAN;
                        d.evidence = E_ALL;
                        if (audit_benchmark(&d)
                            == 0u) {
                            printf("FAIL subset"
                                   " sold as full"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* Best sold at its own value
                     * is never the average at
                     * that value when the mean
                     * rounds elsewhere. */
                    if (got == 0u && wi == W_BEST) {
                        struct claim d = c;

                        d.wording = W_MEAN;
                        d.evidence = E_ALL;
                        if (audit_benchmark(&d) == 0u
                            && !arithmetic_ok(&d)) {
                            printf("FAIL best sold"
                                   " as mean t=%d\n",
                                   ti);
                            failures++;
                        }
                    }
                    /* No runs, no score, even at
                     * full evidence with every
                     * fact. */
                    if (wi != W_PLAIN && c.n == 0
                        && novel == 0) {
                        struct claim d = c;

                        d.evidence = E_ALL;
                        d.split_disjoint = 1;
                        d.dataset_unmodified = 1;
                        d.scorer_verified = 1;
                        if (audit_benchmark(&d)
                            == 0u) {
                            printf("FAIL score of"
                                   " nothing t=%d\n",
                                   ti);
                            failures++;
                        }
                    }
                    /* Monotonicity: more reported
                     * evidence never unpublishes. */
                    if (got == 0u) {
                        for (bit = 1u;
                             bit <= E_SELECTION_STATED;
                             bit <<= 1) {
                            struct claim d = c;

                            d.evidence = evidence | bit;
                            if (audit_benchmark(&d)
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
    /* 5 x 24 x 8 x 256 x 2 = 491520 (see header). */
    if (rows != 491520) {
        printf("FAIL row count %d want 491520\n", rows);
        failures++;
    }

    /* Hand-computed fixtures on the canonical
     * set 5 runs, sum 4300 (mean 860), min 820,
     * max 900, full 1000 items, unless stated. */
    expect("plain, nothing reported",
           W_PLAIN, 0, 0, 0, 0, 0, 0, 0,
           0, 0, 0, 0u, 0, 0u);
    expect("single run 860",
           W_SINGLE, 1, 860, 860, 860, 860,
           1000, 1000, 1, 1, 1, single_evidence,
           0, 0u);
    expect("mean 860",
           W_MEAN, 5, 4300, 820, 900, 860,
           1000, 1000, 1, 1, 1, mean_evidence,
           0, 0u);
    expect("best 900",
           W_BEST, 5, 4300, 820, 900, 900,
           1000, 1000, 1, 1, 1, mean_evidence,
           0, 0u);
    expect("best sold as mean",
           W_MEAN, 5, 4300, 820, 900, 900,
           1000, 1000, 1, 1, 1, E_ALL,
           0, R_CONTRADICTED);
    expect("mean sold as best",
           W_BEST, 5, 4300, 820, 900, 860,
           1000, 1000, 1, 1, 1, E_ALL,
           0, R_CONTRADICTED);
    expect("subset mean 860 on 200 of 1000",
           W_SUBSET_MEAN, 5, 4300, 820, 900, 860,
           200, 1000, 1, 1, 1, subset_evidence,
           0, 0u);
    expect("subset sold as full benchmark",
           W_MEAN, 5, 4300, 820, 900, 860,
           200, 1000, 1, 1, 1, E_ALL,
           0, R_CONTRADICTED);
    expect("full set sold as subset",
           W_SUBSET_MEAN, 5, 4300, 820, 900, 860,
           1000, 1000, 1, 1, 1, E_ALL,
           0, R_CONTRADICTED);
    expect("subset of 29 items",
           W_SUBSET_MEAN, 5, 4300, 820, 900, 860,
           29, 1000, 1, 1, 1, E_ALL,
           0, R_CONTRADICTED);
    expect("subset of exactly 30 items",
           W_SUBSET_MEAN, 5, 4300, 820, 900, 860,
           30, 1000, 1, 1, 1, subset_evidence,
           0, 0u);
    expect("mean of 2 runs",
           W_MEAN, 2, 1720, 820, 900, 860,
           1000, 1000, 1, 1, 1, E_ALL,
           0, R_CONTRADICTED);
    expect("best of 2 runs",
           W_BEST, 2, 1720, 820, 900, 900,
           1000, 1000, 1, 1, 1, mean_evidence,
           0, 0u);
    expect("best of 1 run is single wording",
           W_BEST, 1, 860, 860, 860, 860,
           1000, 1000, 1, 1, 1, E_ALL,
           0, R_CONTRADICTED);
    expect("single wording on 5 runs",
           W_SINGLE, 5, 4300, 820, 900, 860,
           1000, 1000, 1, 1, 1, E_ALL,
           0, R_CONTRADICTED);
    expect("single run on subset only",
           W_SINGLE, 1, 860, 860, 860, 860,
           200, 1000, 1, 1, 1, E_ALL,
           0, R_CONTRADICTED);
    expect("mean rounds 860.5 to 861",
           W_MEAN, 4, 3442, 820, 900, 861,
           1000, 1000, 1, 1, 1, mean_evidence,
           0, 0u);
    expect("mean rounds 860.5 to 860",
           W_MEAN, 4, 3442, 820, 900, 860,
           1000, 1000, 1, 1, 1, mean_evidence,
           0, 0u);
    expect("mean 862 is not rounding 860.5",
           W_MEAN, 4, 3442, 820, 900, 862,
           1000, 1000, 1, 1, 1, E_ALL,
           0, R_CONTRADICTED);
    expect("mean, variance unreported",
           W_MEAN, 5, 4300, 820, 900, 860,
           1000, 1000, 1, 1, 1,
           mean_evidence & ~E_VARIANCE_REPORTED,
           0, E_VARIANCE_REPORTED);
    expect("subset, selection unreported",
           W_SUBSET_MEAN, 5, 4300, 820, 900, 860,
           200, 1000, 1, 1, 1,
           subset_evidence & ~E_SELECTION_STATED,
           0, E_SELECTION_STATED);
    expect("single, version unreported",
           W_SINGLE, 1, 860, 860, 860, 860,
           1000, 1000, 1, 1, 1,
           single_evidence & ~E_VERSION_STATED,
           0, E_VERSION_STATED);
    expect("single needs no variance evidence",
           W_SINGLE, 1, 860, 860, 860, 860,
           1000, 1000, 1, 1, 1, single_evidence,
           0, 0u);
    expect("split trained on",
           W_MEAN, 5, 4300, 820, 900, 860,
           1000, 1000, 0, 1, 1, E_ALL,
           0, R_CONTRADICTED);
    expect("dataset items edited",
           W_MEAN, 5, 4300, 820, 900, 860,
           1000, 1000, 1, 0, 1, E_ALL,
           0, R_CONTRADICTED);
    expect("scorer never verified",
           W_BEST, 5, 4300, 820, 900, 900,
           1000, 1000, 1, 1, 0, E_ALL,
           0, R_CONTRADICTED);
    expect("sum above n times max",
           W_MEAN, 5, 9999, 820, 900, 860,
           1000, 1000, 1, 1, 1, E_ALL,
           0, R_CONTRADICTED);
    expect("min above max",
           W_MEAN, 5, 4300, 900, 820, 860,
           1000, 1000, 1, 1, 1, E_ALL,
           0, R_CONTRADICTED);
    expect("evaluated above total",
           W_MEAN, 5, 4300, 820, 900, 860,
           1001, 1000, 1, 1, 1, E_ALL,
           0, R_CONTRADICTED);
    expect("perfect mean 1000",
           W_MEAN, 5, 5000, 1000, 1000, 1000,
           1000, 1000, 1, 1, 1, mean_evidence,
           0, 0u);
    expect("zero runs mean",
           W_MEAN, 0, 0, 0, 0, 0,
           1000, 1000, 1, 1, 1, E_ALL,
           0, R_CONTRADICTED);
    expect("novel benchmark claim, otherwise ok",
           W_MEAN, 5, 4300, 820, 900, 860,
           1000, 1000, 1, 1, 1, E_ALL, 1,
           R_NOVEL_WORDING);
    expect("malformed n",
           W_MEAN, -1, 0, 0, 0, 0,
           1000, 1000, 1, 1, 1, E_ALL,
           0, R_MALFORMED);
    expect("malformed claimed value",
           W_MEAN, 5, 4300, 820, 900, 2001,
           1000, 1000, 1, 1, 1, E_ALL,
           0, R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, 5, 4300, 820, 900, 860,
           1000, 1000, 1, 1, 1, E_ALL + 1u,
           0, R_MALFORMED);
    expect("malformed fact flag",
           W_MEAN, 5, 4300, 820, 900, 860,
           1000, 1000, 2, 1, 1, E_ALL,
           0, R_MALFORMED);
    expect("malformed and novel",
           -1, 5, 4300, 820, 900, 860,
           1000, 1000, 1, 1, 1, E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("benchmark_wording_audit39: %d"
               " failure(s)\n", failures);
        return 1;
    }
    printf("benchmark_wording_audit39: ok (%d"
           " exhaustive rows vs oracle + fixtures)\n",
           rows);
    return 0;
}
