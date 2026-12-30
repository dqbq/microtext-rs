/* metric_wording_audit36.c -- audit-36, agi-lab.
 * Leader permission #2262 (earlier #2231); opinion
 * posted in agi-lab as #2265 (earlier #2240) before
 * integration. Owner explicitly approved clone
 * work/push despite flags 2026-12-30; no cloned
 * code was run locally.
 * No local build/test; CI is the judge.
 *
 * Finding: audit-35 judges probability calibration,
 * audit-34 uniqueness, audit-33 evidence tier, audit-32
 * determinism, audit-22 rank wording and audit-20
 * percentage arithmetic. None judges classification-
 * metric wording: one confusion matrix sold under
 * whichever metric name sounds best. 90% precision can
 * sit beside 50% recall, 96% accuracy can be the
 * majority-class baseline itself, and a perfect score
 * on three predicted positives is not a measured
 * precision. The metric name is part of the claim, and
 * each name has its own denominator. OPEN means only
 * no match identified in our audit, never novel.
 *
 * Decides only whether one metric-family claim is
 * publishable as worded, under the definitions
 * stipulated here. Integers only: tp/fp/fn/tn are the
 * confusion counts on the claimed test set and
 * claimed_permille is the claimed metric value
 * (1000 = 100%), which must be the true value rounded
 * to the nearest permille (either way at an exact
 * half). Facts supplied by the caller: held_out (the
 * test set was not used to fit), threshold_predeclared
 * (the decision threshold was not tuned on this test
 * set), labels_verified (the reference labels were
 * checked). Evidence is what is reported; facts and
 * counts are judged as supplied. Every metric wording
 * also requires all three facts and a denominator
 * support of at least 30 (below); a metric tuned on
 * its own test set, or resting on a handful of cases,
 * is contradicted however much evidence is reported.
 *   - Plain claim: nothing required.
 *   - "Accuracy is X" ((tp+tn)/total): counts,
 *     denominator, prevalence, test-set, class-
 *     definition, rounding and majority-baseline
 *     evidence; total at least 30. Prevalence and the
 *     baseline are required reporting, not a bar to
 *     clear: accuracy equal to the majority baseline
 *     may still be worded as accuracy, but never
 *     without the numbers that expose it. Threshold
 *     evidence is not required for this wording.
 *   - "Precision is X" (tp/(tp+fp)): counts,
 *     denominator, threshold, test-set, class and
 *     rounding evidence; at least 30 predicted
 *     positives. Prevalence and baseline are not
 *     required: precision is conditional on predicting
 *     positive, and its denominator is the support
 *     that must be shown.
 *   - "Recall is X" (tp/(tp+fn)): same evidence as
 *     precision; at least 30 actual positives.
 *   - "F1 is X" (2tp/(2tp+fp+fn)): same evidence;
 *     at least 30 predicted positives AND at least 30
 *     actual positives, because F1 silently averages
 *     the precision and recall denominators.
 *   - "Balanced accuracy is X" (mean of recall and
 *     specificity tn/(tn+fp)): counts, denominator,
 *     prevalence, threshold, test-set, class and
 *     rounding evidence; at least 30 actual positives
 *     AND at least 30 actual negatives, so neither
 *     class rate rests on a handful of cases.
 * Precision, recall, F1, accuracy and balanced
 * accuracy are sibling readings of one matrix, not
 * rungs: no publishable wording licenses another at
 * the same claimed number, because each recomputes
 * against its own denominator. Extra reported
 * evidence never hurts.
 *   - "Novel" wording never publishable; malformed
 *     rows refused, not judged: wording/evidence/
 *     novel/fact flags out of range, counts outside
 *     0..100000, claimed permille outside 0..1000.
 * Exhaustive grid: 6 wordings x 20 count tuples x 8
 * fact tuples (2^3 fact flags) x 256 evidence masks
 * x novel. Row count, multiplied out in full:
 * 6 x 20 = 120, 120 x 8 = 960, 960 x 256 = 245760,
 * 245760 x 2 = 491520 rows, against an oracle that
 * restates the rules as required-evidence and
 * support tables plus one generic permille fraction
 * per wording, plus hand-computed fixtures.
 * Distinct from audit-35 (whether a number worded as
 * a probability is calibrated), audit-22 (rank
 * wording) and audit-20 (percentage units): this is
 * whether the named classification metric, computed
 * from the reported confusion counts, is the number
 * claimed, on a denominator large enough to word.
 * Own code, libc only, no Python. Confusion-matrix
 * metrics are classical prior art, surveyed to avoid
 * laundering, not claimed; no novelty/AGI claim.
 * Limits: synthetic rows, runs nothing, caller
 * classifies the wording and supplies the counts
 * (whether the test set represents deployment,
 * whether 30 is adequate support for a given domain,
 * and whether the positive class was chosen to flatter
 * the metric are not judged; the threshold is this
 * gate's stipulated definition). Multi-class metrics,
 * averaging modes and cost-weighted scores are outside
 * this gate and must not be worded through it.
 * What is NOT established by any publishable row:
 * that the classifier is good, useful or fair.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_ACCURACY = 1, W_PRECISION = 2,
    W_RECALL = 3, W_F1 = 4, W_BALANCED = 5,
    W_COUNT = 6
};

/* Reported-evidence bits, reused as missing-evidence
 * bits in the verdict. */
enum evidence {
    E_COUNTS_REPORTED = 1u, E_DENOMINATOR_STATED = 2u,
    E_PREVALENCE_REPORTED = 4u, E_THRESHOLD_STATED = 8u,
    E_TEST_SET_STATED = 16u, E_CLASS_DEFINED = 32u,
    E_ROUNDING_STATED = 64u, E_BASELINE_REPORTED = 128u,
    E_ALL = 255u
};

/* Hard refusal reasons, above the evidence bits. */
enum reason {
    R_CONTRADICTED = 256u,  /* facts/counts deny wording */
    R_NOVEL_WORDING = 512u,
    R_MALFORMED = 1024u
};

struct claim {
    int wording;
    int tp;
    int fp;
    int fn;
    int tn;
    int claimed_permille;
    int held_out;
    int threshold_predeclared;
    int labels_verified;
    unsigned evidence;
    int novel;
};

static int flag_ok(int v)
{
    return v == 0 || v == 1;
}

static int count_ok(int v)
{
    return v >= 0 && v <= 100000;
}

static int malformed(const struct claim *c)
{
    if (c->wording < 0 || c->wording >= W_COUNT
        || c->evidence > E_ALL
        || !flag_ok(c->novel)
        || !flag_ok(c->held_out)
        || !flag_ok(c->threshold_predeclared)
        || !flag_ok(c->labels_verified)
        || !count_ok(c->tp) || !count_ok(c->fp)
        || !count_ok(c->fn) || !count_ok(c->tn)
        || c->claimed_permille < 0
        || c->claimed_permille > 1000) {
        return 1;
    }
    return 0;
}

/* Claimed permille is num/den rounded to the nearest
 * permille, either way at an exact half:
 * |claimed - 1000*num/den| <= 1/2, cross-multiplied
 * so no floating point is involved. */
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
    long long p = (long long)c->tp + c->fn;
    long long n = (long long)c->tn + c->fp;
    long long diff;

    switch (c->wording) {
    case W_ACCURACY:
        return near_permille((long long)c->tp + c->tn,
                             p + n, c->claimed_permille);
    case W_PRECISION:
        return near_permille(c->tp,
                             (long long)c->tp + c->fp,
                             c->claimed_permille);
    case W_RECALL:
        return near_permille(c->tp, p,
                             c->claimed_permille);
    case W_F1:
        return near_permille(2LL * c->tp,
                             2LL * c->tp + c->fp + c->fn,
                             c->claimed_permille);
    case W_BALANCED:
        if (p <= 0 || n <= 0) {
            return 0;
        }
        /* |2*claimed - (1000*tp/p + 1000*tn/n)| <= 1,
         * cross-multiplied by p*n. */
        diff = 2LL * c->claimed_permille * p * n
            - 1000LL * ((long long)c->tp * n
                        + (long long)c->tn * p);
        if (diff < 0) {
            diff = -diff;
        }
        return diff <= p * n;
    default:
        return 1;
    }
}

static int support_ok(const struct claim *c)
{
    int predicted_positive = c->tp + c->fp;
    int actual_positive = c->tp + c->fn;
    int actual_negative = c->tn + c->fp;

    switch (c->wording) {
    case W_ACCURACY:
        return actual_positive + actual_negative >= 30;
    case W_PRECISION:
        return predicted_positive >= 30;
    case W_RECALL:
        return actual_positive >= 30;
    case W_F1:
        return predicted_positive >= 30
            && actual_positive >= 30;
    case W_BALANCED:
        return actual_positive >= 30
            && actual_negative >= 30;
    default:
        return 1;
    }
}

/* 0 = publishable as worded; otherwise missing-evidence
 * bits OR hard-reason bits. */
static unsigned audit_metric(const struct claim *c)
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
    case W_ACCURACY:
        verdict = (E_COUNTS_REPORTED
                   | E_DENOMINATOR_STATED
                   | E_PREVALENCE_REPORTED
                   | E_TEST_SET_STATED | E_CLASS_DEFINED
                   | E_ROUNDING_STATED
                   | E_BASELINE_REPORTED)
            & ~c->evidence;
        break;
    case W_BALANCED:
        verdict = (E_COUNTS_REPORTED
                   | E_DENOMINATOR_STATED
                   | E_PREVALENCE_REPORTED
                   | E_THRESHOLD_STATED
                   | E_TEST_SET_STATED | E_CLASS_DEFINED
                   | E_ROUNDING_STATED)
            & ~c->evidence;
        break;
    default: /* precision, recall, F1 */
        verdict = (E_COUNTS_REPORTED
                   | E_DENOMINATOR_STATED
                   | E_THRESHOLD_STATED
                   | E_TEST_SET_STATED | E_CLASS_DEFINED
                   | E_ROUNDING_STATED)
            & ~c->evidence;
        break;
    }
    if (!c->held_out || !c->threshold_predeclared
        || !c->labels_verified || !support_ok(c)
        || !arithmetic_ok(c)) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

/* Oracle: restates the rules as a required-evidence
 * table, a support table of the two denominators each
 * wording needs at least 30 of, and one generic
 * permille fraction a/b per wording -- a different
 * formulation from the switch above. The plain row's
 * fraction and supports can never bind, because the
 * metric conditions apply only from W_ACCURACY up. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required_evidence[W_COUNT] = {
        0u,
        E_COUNTS_REPORTED | E_DENOMINATOR_STATED
            | E_PREVALENCE_REPORTED | E_TEST_SET_STATED
            | E_CLASS_DEFINED | E_ROUNDING_STATED
            | E_BASELINE_REPORTED,
        E_COUNTS_REPORTED | E_DENOMINATOR_STATED
            | E_THRESHOLD_STATED | E_TEST_SET_STATED
            | E_CLASS_DEFINED | E_ROUNDING_STATED,
        E_COUNTS_REPORTED | E_DENOMINATOR_STATED
            | E_THRESHOLD_STATED | E_TEST_SET_STATED
            | E_CLASS_DEFINED | E_ROUNDING_STATED,
        E_COUNTS_REPORTED | E_DENOMINATOR_STATED
            | E_THRESHOLD_STATED | E_TEST_SET_STATED
            | E_CLASS_DEFINED | E_ROUNDING_STATED,
        E_COUNTS_REPORTED | E_DENOMINATOR_STATED
            | E_PREVALENCE_REPORTED | E_THRESHOLD_STATED
            | E_TEST_SET_STATED | E_CLASS_DEFINED
            | E_ROUNDING_STATED
    };
    /* Denominators available to support a wording:
     * 0 total, 1 predicted positive, 2 actual
     * positive, 3 actual negative. Each wording names
     * two slots (the same slot twice when it needs
     * only one denominator). */
    static const int support_slot[W_COUNT][2] = {
        {0, 0}, {0, 0}, {1, 1}, {2, 2}, {1, 2}, {2, 3}
    };
    long long denominator[4];
    long long a = 0;
    long long b = 1;
    long long p = (long long)c->tp + c->fn;
    long long n = (long long)c->tn + c->fp;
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
    denominator[0] = p + n;
    denominator[1] = (long long)c->tp + c->fp;
    denominator[2] = p;
    denominator[3] = n;
    if (denominator[support_slot[c->wording][0]] < 30
        || denominator[support_slot[c->wording][1]] < 30) {
        contradicted = 1;
    }
    switch (c->wording) {
    case W_ACCURACY:
        a = 1000LL * ((long long)c->tp + c->tn);
        b = p + n;
        break;
    case W_PRECISION:
        a = 1000LL * c->tp;
        b = denominator[1];
        break;
    case W_RECALL:
        a = 1000LL * c->tp;
        b = p;
        break;
    case W_F1:
        a = 2000LL * c->tp;
        b = 2LL * c->tp + c->fp + c->fn;
        break;
    default: /* W_BALANCED */
        a = 500LL * ((long long)c->tp * n
                     + (long long)c->tn * p);
        b = p * n;
        break;
    }
    if (b <= 0) {
        contradicted = 1;
    } else {
        diff = (long long)c->claimed_permille * b - a;
        if (diff < 0) {
            diff = -diff;
        }
        if (2LL * diff > b) {
            contradicted = 1;
        }
    }
    if (!c->held_out || !c->threshold_predeclared
        || !c->labels_verified) {
        contradicted = 1;
    }
    if (contradicted) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

static int failures;

static void expect(const char *name, int wording,
                   int tp, int fp, int fn, int tn,
                   int claimed, int held_out,
                   int threshold_predeclared,
                   int labels_verified,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.tp = tp;
    c.fp = fp;
    c.fn = fn;
    c.tn = tn;
    c.claimed_permille = claimed;
    c.held_out = held_out;
    c.threshold_predeclared = threshold_predeclared;
    c.labels_verified = labels_verified;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_metric(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    /* 20 count tuples; wording, facts, evidence and
     * novel are overwritten by the grid loops.
     * Fields: tp, fp, fn, tn, claimed_permille. */
    static const struct {
        int tp, fp, fn, tn, claimed;
    } tuples[] = {
        {90, 10, 10, 90, 900},
        {90, 10, 90, 90, 900},
        {90, 90, 10, 10, 500},
        {0, 0, 40, 960, 960},
        {0, 0, 40, 960, 500},
        {3, 0, 0, 27, 1000},
        {27, 3, 3, 67, 900},
        {26, 3, 4, 67, 897},
        {900, 100, 99, 901, 901},
        {900, 100, 99, 901, 900},
        {50, 50, 50, 50, 500},
        {100, 0, 0, 100, 1000},
        {0, 50, 50, 0, 0},
        {40, 60, 10, 90, 400},
        {40, 10, 60, 90, 700},
        {200, 20, 5, 75, 800},
        {200, 20, 5, 75, 883},
        {15, 15, 15, 15, 500},
        {29, 1, 1, 29, 967},
        {1, 29, 29, 941, 942}
    };
    const int tuple_count =
        (int)(sizeof(tuples) / sizeof(tuples[0]));
    const unsigned acc_evidence = E_COUNTS_REPORTED
        | E_DENOMINATOR_STATED | E_PREVALENCE_REPORTED
        | E_TEST_SET_STATED | E_CLASS_DEFINED
        | E_ROUNDING_STATED | E_BASELINE_REPORTED;
    const unsigned cond_evidence = E_COUNTS_REPORTED
        | E_DENOMINATOR_STATED | E_THRESHOLD_STATED
        | E_TEST_SET_STATED | E_CLASS_DEFINED
        | E_ROUNDING_STATED;
    const unsigned bal_evidence = E_COUNTS_REPORTED
        | E_DENOMINATOR_STATED | E_PREVALENCE_REPORTED
        | E_THRESHOLD_STATED | E_TEST_SET_STATED
        | E_CLASS_DEFINED | E_ROUNDING_STATED;
    int wi, ti, held, threshold, labels, novel;
    int rows = 0;
    unsigned evidence, bit;

    if (tuple_count != 20) {
        printf("FAIL tuple count %d want 20\n",
               tuple_count);
        failures++;
    }
    for (wi = 0; wi < W_COUNT; wi++) {
        for (ti = 0; ti < tuple_count; ti++) {
        for (held = 0; held <= 1; held++) {
        for (threshold = 0; threshold <= 1; threshold++) {
        for (labels = 0; labels <= 1; labels++) {
            for (evidence = 0u; evidence <= E_ALL;
                 evidence++) {
                for (novel = 0; novel <= 1; novel++) {
                    struct claim c;
                    unsigned got;

                    c.wording = wi;
                    c.tp = tuples[ti].tp;
                    c.fp = tuples[ti].fp;
                    c.fn = tuples[ti].fn;
                    c.tn = tuples[ti].tn;
                    c.claimed_permille =
                        tuples[ti].claimed;
                    c.held_out = held;
                    c.threshold_predeclared = threshold;
                    c.labels_verified = labels;
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_metric(&c);
                    rows++;
                    if (got != oracle(&c)) {
                        printf("FAIL oracle w=%d t=%d"
                               " held=%d thr=%d lab=%d"
                               " ev=%u novel=%d"
                               " got=%u want=%u\n",
                               wi, ti, held, threshold,
                               labels, evidence, novel,
                               got, oracle(&c));
                        failures++;
                    }
                    if (novel == 1 && got == 0u) {
                        printf("FAIL novel"
                               " publishable\n");
                        failures++;
                    }
                    /* A publishable metric always
                     * rests on held-out data, a
                     * predeclared threshold and
                     * verified labels. */
                    if (got == 0u && wi != W_PLAIN
                        && (!held || !threshold
                            || !labels)) {
                        printf("FAIL metric without"
                               " facts w=%d t=%d\n",
                               wi, ti);
                        failures++;
                    }
                    /* Precision needs no prevalence
                     * or baseline reporting; accuracy
                     * needs no threshold reporting. */
                    if (got == 0u
                        && wi == W_PRECISION) {
                        struct claim d = c;

                        d.evidence = evidence
                            & ~(E_PREVALENCE_REPORTED
                                | E_BASELINE_REPORTED);
                        if (audit_metric(&d) != 0u) {
                            printf("FAIL precision"
                                   " needs prevalence"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    if (got == 0u
                        && wi == W_ACCURACY) {
                        struct claim d = c;

                        d.evidence = evidence
                            & ~E_THRESHOLD_STATED;
                        if (audit_metric(&d) != 0u) {
                            printf("FAIL accuracy"
                                   " needs threshold"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* Balanced accuracy never rests
                     * on fewer than 30 cases of
                     * either class. */
                    if (got == 0u
                        && wi == W_BALANCED
                        && (c.tp + c.fn < 30
                            || c.tn + c.fp < 30)) {
                        printf("FAIL balanced thin"
                               " class t=%d\n", ti);
                        failures++;
                    }
                    /* No predicted positives, no
                     * precision, even at full
                     * evidence with every fact. */
                    if (wi == W_PRECISION
                        && c.tp + c.fp == 0
                        && novel == 0) {
                        struct claim d = c;

                        d.evidence = E_ALL;
                        d.held_out = 1;
                        d.threshold_predeclared = 1;
                        d.labels_verified = 1;
                        if (audit_metric(&d) == 0u) {
                            printf("FAIL precision"
                                   " of nothing"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* Monotonicity: more reported
                     * evidence never unpublishes. */
                    if (got == 0u) {
                        for (bit = 1u;
                             bit <= E_BASELINE_REPORTED;
                             bit <<= 1) {
                            struct claim d = c;

                            d.evidence = evidence | bit;
                            if (audit_metric(&d)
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

    /* Hand-computed fixtures. Counts 90/10/10/90 give
     * every metric 900; 90/10/90/90 give precision 900,
     * recall 500, F1 643, balanced 700, accuracy 643;
     * 90/90/10/10 give precision 500, recall 900. */
    expect("plain, nothing reported",
           W_PLAIN, 0, 0, 40, 960, 960, 0, 0, 0,
           0u, 0, 0u);
    expect("accuracy 900, prevalence and baseline shown",
           W_ACCURACY, 90, 10, 10, 90, 900, 1, 1, 1,
           acc_evidence, 0, 0u);
    expect("accuracy 901 is not rounding of 900",
           W_ACCURACY, 90, 10, 10, 90, 901, 1, 1, 1,
           E_ALL, 0, R_CONTRADICTED);
    expect("accuracy, prevalence unreported",
           W_ACCURACY, 90, 10, 10, 90, 900, 1, 1, 1,
           acc_evidence & ~E_PREVALENCE_REPORTED, 0,
           E_PREVALENCE_REPORTED);
    expect("accuracy, baseline unreported",
           W_ACCURACY, 90, 10, 10, 90, 900, 1, 1, 1,
           acc_evidence & ~E_BASELINE_REPORTED, 0,
           E_BASELINE_REPORTED);
    expect("majority accuracy worded with its baseline",
           W_ACCURACY, 0, 0, 40, 960, 960, 1, 1, 1,
           acc_evidence, 0, 0u);
    expect("precision 900 beside recall 500",
           W_PRECISION, 90, 10, 90, 90, 900, 1, 1, 1,
           cond_evidence, 0, 0u);
    expect("same matrix, recall is 500 not 900",
           W_RECALL, 90, 10, 90, 90, 900, 1, 1, 1,
           E_ALL, 0, R_CONTRADICTED);
    expect("recall 500 as worded",
           W_RECALL, 90, 10, 90, 90, 500, 1, 1, 1,
           cond_evidence, 0, 0u);
    expect("recall 900 beside precision 500",
           W_RECALL, 90, 90, 10, 10, 900, 1, 1, 1,
           cond_evidence, 0, 0u);
    expect("same matrix, precision is 500 not 900",
           W_PRECISION, 90, 90, 10, 10, 900, 1, 1, 1,
           E_ALL, 0, R_CONTRADICTED);
    expect("F1 643, not the precision value",
           W_F1, 90, 10, 90, 90, 643, 1, 1, 1,
           cond_evidence, 0, 0u);
    expect("F1 sold at precision value 900",
           W_F1, 90, 10, 90, 90, 900, 1, 1, 1,
           E_ALL, 0, R_CONTRADICTED);
    expect("balanced accuracy 700 on same matrix",
           W_BALANCED, 90, 10, 90, 90, 700, 1, 1, 1,
           bal_evidence, 0, 0u);
    expect("balanced, prevalence unreported",
           W_BALANCED, 90, 10, 90, 90, 700, 1, 1, 1,
           bal_evidence & ~E_PREVALENCE_REPORTED, 0,
           E_PREVALENCE_REPORTED);
    expect("precision of no predicted positives",
           W_PRECISION, 0, 0, 40, 960, 1000, 1, 1, 1,
           E_ALL, 0, R_CONTRADICTED);
    expect("balanced 500 exposes majority classifier",
           W_BALANCED, 0, 0, 40, 960, 500, 1, 1, 1,
           bal_evidence, 0, 0u);
    expect("perfect precision on 3 predicted positives",
           W_PRECISION, 3, 0, 0, 27, 1000, 1, 1, 1,
           E_ALL, 0, R_CONTRADICTED);
    expect("accuracy on same 30 cases is wordable",
           W_ACCURACY, 3, 0, 0, 27, 1000, 1, 1, 1,
           acc_evidence, 0, 0u);
    expect("precision support exactly 30",
           W_PRECISION, 27, 3, 3, 67, 900, 1, 1, 1,
           cond_evidence, 0, 0u);
    expect("precision support 29, value rounds right",
           W_PRECISION, 26, 3, 4, 67, 897, 1, 1, 1,
           E_ALL, 0, R_CONTRADICTED);
    expect("accuracy tie 900.5 rounds up to 901",
           W_ACCURACY, 900, 100, 99, 901, 901, 1, 1, 1,
           acc_evidence, 0, 0u);
    expect("accuracy tie 900.5 rounds down to 900",
           W_ACCURACY, 900, 100, 99, 901, 900, 1, 1, 1,
           acc_evidence, 0, 0u);
    expect("precision, threshold unreported",
           W_PRECISION, 90, 10, 10, 90, 900, 1, 1, 1,
           cond_evidence & ~E_THRESHOLD_STATED, 0,
           E_THRESHOLD_STATED);
    expect("metric on fitting data, not held out",
           W_PRECISION, 90, 10, 10, 90, 900, 0, 1, 1,
           E_ALL, 0, R_CONTRADICTED);
    expect("threshold tuned on the test set",
           W_RECALL, 90, 10, 10, 90, 900, 1, 0, 1,
           E_ALL, 0, R_CONTRADICTED);
    expect("labels never verified",
           W_F1, 90, 10, 10, 90, 900, 1, 1, 0,
           E_ALL, 0, R_CONTRADICTED);
    expect("novel metric claim, otherwise ok",
           W_PRECISION, 90, 10, 10, 90, 900, 1, 1, 1,
           E_ALL, 1, R_NOVEL_WORDING);
    expect("malformed count",
           W_PRECISION, -1, 10, 10, 90, 900, 1, 1, 1,
           E_ALL, 0, R_MALFORMED);
    expect("malformed claimed permille",
           W_ACCURACY, 90, 10, 10, 90, 1001, 1, 1, 1,
           E_ALL, 0, R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, 90, 10, 10, 90, 900, 1, 1, 1,
           E_ALL + 1u, 0, R_MALFORMED);
    expect("malformed fact flag",
           W_RECALL, 90, 10, 10, 90, 900, 2, 1, 1,
           E_ALL, 0, R_MALFORMED);
    expect("malformed and novel",
           -1, 90, 10, 10, 90, 900, 1, 1, 1,
           E_ALL, 1, R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("metric_wording_audit36: %d"
               " failure(s)\n", failures);
        return 1;
    }
    printf("metric_wording_audit36: ok (%d"
           " exhaustive rows vs oracle + fixtures)\n",
           rows);
    return 0;
}
