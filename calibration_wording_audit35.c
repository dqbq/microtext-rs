/* calibration_wording_audit35.c -- audit-35, agi-lab.
 * Leader permission #2198; opinions posted in agi-lab
 * as #2207 and #2214 before this file. Owner explicitly
 * approved clone work/push despite flags 2026-12-30;
 * the clone was execution-risk flagged, so this file is
 * published via the GitHub API route and no cloned code
 * was run. No local build/test; CI is the judge.
 *
 * Finding: audit-34 judges uniqueness wording (whether
 * the searched universe supports first/only), audit-19
 * significance and no-effect wording, audit-20 percentage
 * arithmetic, and audit-29 the sample-to-population step.
 * None judges probability-calibration wording. A score
 * can rank cases well while its numbers are not honest
 * probabilities ("90% risk" events happening 10% of the
 * time), and one well-behaved bin can be sold as
 * calibrated across the whole range while another bin is
 * badly off. Ranking is not calibration, and a bin is
 * not the range. OPEN means only no match identified in
 * our audit, never novel.
 *
 * Decides only whether one calibration-family claim is
 * publishable as worded, under the definitions stipulated
 * here. Integers only, permille (1000 = 100%):
 * claimed_permille and observed_permille describe one
 * named bin (events scored near the claimed value, and
 * how often they actually happened); tolerance_permille
 * is the predeclared allowed error; worst_bin_error is
 * the largest error over the checked bins;
 * min_bin_n is the smallest checked bin's case count
 * (for the single-bin wording, that bin's count);
 * bins_checked and coverage_permille say how much of
 * the claimed range was actually checked. Facts supplied
 * by the caller: ranking_measured (a discrimination /
 * ranking metric was computed), held_out (calibration
 * was measured on data not used to fit or recalibrate),
 * population_match (the measured population is the
 * claimed population), drift_checked (a current drift
 * check was done). Evidence is what is reported; facts
 * and numbers are judged as supplied.
 *   - Plain claim: nothing required.
 *   - "Score" / ranking wording ("scores higher",
 *     "ranks risk"): score-defined and population-stated
 *     evidence; ranking actually measured on the claimed
 *     population. Calibration numbers are irrelevant
 *     here by design: a miscalibrated score may still
 *     rank, and this wording must not smuggle in a
 *     probability reading.
 *   - "Calibrated in this bin" ("scored near 70%,
 *     happened about 70% of the time"): bin, n,
 *     tolerance, held-out and population evidence;
 *     held out, population matches, at least 30 cases
 *     in the bin, tolerance at most 100 permille, and
 *     |claimed - observed| within tolerance. Range,
 *     ranking and drift are not required: one bin makes
 *     no range claim.
 *   - "Calibrated across the range" ("the probabilities
 *     are calibrated"): score, bin, n, tolerance,
 *     held-out, range and population evidence; the bin
 *     conditions plus at least 5 checked bins covering
 *     at least 900 permille of the claimed range, and
 *     the worst checked bin within tolerance. The named
 *     bin must also be within tolerance, so an
 *     inconsistent summary (small worst-bin error beside
 *     a bad named bin) cannot launder the claim.
 *   - "Decision-ready probability" ("use 70% as the
 *     probability"): every evidence kind; the range
 *     conditions with full 1000 permille coverage,
 *     tolerance at most 50 permille, and a current drift
 *     check. Ranking is still not required: a calibrated
 *     base-rate forecast can be an honest probability
 *     while ranking nothing, so decision-ready does not
 *     license score wording, and score wording does not
 *     license any calibrated wording. Calibration and
 *     discrimination are sibling properties, not rungs.
 * Tolerance caps are part of the wording: widening the
 * tolerance until the error fits (tolerance laundering)
 * is contradicted however much evidence is reported.
 * Publishable decision-ready licenses across-range and
 * in-bin as worded; publishable across-range licenses
 * in-bin. Extra reported evidence never hurts.
 *   - "Novel" wording never publishable; malformed rows
 *     refused, not judged: wording/evidence/novel/fact
 *     flags out of range, permille values outside
 *     0..1000, min_bin_n outside 0..1000000, bins_checked
 *     outside 0..1000.
 * Exhaustive grid: 5 wordings x 24 numeric/fact tuples
 * x 256 evidence masks x novel. Row count, multiplied
 * out in full: 5 x 24 = 120, 120 x 256 = 30720,
 * 30720 x 2 = 61440 rows, against an oracle that
 * restates the rules as required-evidence, tolerance-cap,
 * minimum-bins and minimum-coverage tables per wording,
 * plus hand-computed fixtures.
 * Distinct from audit-34 (uniqueness over a searched
 * universe), audit-19 (significance / no-effect),
 * audit-20 (percentage units) and audit-29 (sample to
 * population): this is whether a number worded as a
 * probability has earned that reading, in one bin or
 * across the range. Own code, libc only, no Python.
 * Calibration reasoning is classical prior art, surveyed
 * to avoid laundering, not claimed; no novelty/AGI claim.
 * Limits: synthetic rows, runs nothing, caller classifies
 * the wording and supplies the numbers (whether bins were
 * chosen to hide a bad region, whether the tolerance was
 * truly predeclared, and whether 30 cases / 5 bins /
 * 900 permille coverage are adequate for a given domain
 * are not judged; the thresholds are this gate's
 * stipulated definitions). What is NOT established by any
 * publishable row: that the underlying probability is
 * true for the next case.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_SCORE = 1, W_BIN = 2,
    W_RANGE = 3, W_DECISION = 4, W_COUNT = 5
};

/* Reported-evidence bits, reused as missing-evidence
 * bits in the verdict. */
enum evidence {
    E_SCORE_DEFINED = 1u, E_BIN_REPORTED = 2u,
    E_N_REPORTED = 4u, E_TOLERANCE_STATED = 8u,
    E_HELDOUT_DESCRIBED = 16u, E_RANGE_REPORTED = 32u,
    E_POPULATION_STATED = 64u, E_DRIFT_REPORTED = 128u,
    E_ALL = 255u
};

/* Hard refusal reasons, above the evidence bits. */
enum reason {
    R_CONTRADICTED = 256u,  /* facts/numbers deny wording */
    R_NOVEL_WORDING = 512u,
    R_MALFORMED = 1024u
};

struct claim {
    int wording;
    int claimed_permille;
    int observed_permille;
    int tolerance_permille;
    int worst_bin_error_permille;
    int min_bin_n;
    int bins_checked;
    int coverage_permille;
    int ranking_measured;
    int held_out;
    int population_match;
    int drift_checked;
    unsigned evidence;
    int novel;
};

static int flag_ok(int v)
{
    return v == 0 || v == 1;
}

static int permille_ok(int v)
{
    return v >= 0 && v <= 1000;
}

static int malformed(const struct claim *c)
{
    if (c->wording < 0 || c->wording >= W_COUNT
        || c->evidence > E_ALL
        || !flag_ok(c->novel)
        || !flag_ok(c->ranking_measured)
        || !flag_ok(c->held_out)
        || !flag_ok(c->population_match)
        || !flag_ok(c->drift_checked)
        || !permille_ok(c->claimed_permille)
        || !permille_ok(c->observed_permille)
        || !permille_ok(c->tolerance_permille)
        || !permille_ok(c->worst_bin_error_permille)
        || !permille_ok(c->coverage_permille)
        || c->min_bin_n < 0 || c->min_bin_n > 1000000
        || c->bins_checked < 0 || c->bins_checked > 1000) {
        return 1;
    }
    return 0;
}

static int bin_error(const struct claim *c)
{
    int d = c->claimed_permille - c->observed_permille;

    return d < 0 ? -d : d;
}

/* 0 = publishable as worded; otherwise missing-evidence
 * bits OR hard-reason bits. */
static unsigned audit_calibration(const struct claim *c)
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
    case W_SCORE:
        verdict = (E_SCORE_DEFINED | E_POPULATION_STATED)
            & ~c->evidence;
        if (!c->ranking_measured || !c->population_match) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_BIN:
        verdict = (E_BIN_REPORTED | E_N_REPORTED
                   | E_TOLERANCE_STATED
                   | E_HELDOUT_DESCRIBED
                   | E_POPULATION_STATED)
            & ~c->evidence;
        if (!c->held_out || !c->population_match
            || c->min_bin_n < 30
            || c->tolerance_permille > 100
            || bin_error(c) > c->tolerance_permille) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_RANGE:
        verdict = (E_SCORE_DEFINED | E_BIN_REPORTED
                   | E_N_REPORTED | E_TOLERANCE_STATED
                   | E_HELDOUT_DESCRIBED | E_RANGE_REPORTED
                   | E_POPULATION_STATED)
            & ~c->evidence;
        if (!c->held_out || !c->population_match
            || c->min_bin_n < 30
            || c->bins_checked < 5
            || c->coverage_permille < 900
            || c->tolerance_permille > 100
            || bin_error(c) > c->tolerance_permille
            || c->worst_bin_error_permille
                   > c->tolerance_permille) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    default: /* W_DECISION */
        verdict = E_ALL & ~c->evidence;
        if (!c->held_out || !c->population_match
            || !c->drift_checked
            || c->min_bin_n < 30
            || c->bins_checked < 5
            || c->coverage_permille < 1000
            || c->tolerance_permille > 50
            || bin_error(c) > c->tolerance_permille
            || c->worst_bin_error_permille
                   > c->tolerance_permille) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    }
}

/* Oracle: restates the rules as per-wording tables --
 * required evidence, tolerance cap, minimum bins and
 * minimum coverage -- a different formulation from the
 * switch above. Plain and score rows carry caps and
 * minima that can never bind, because the calibrated
 * numeric conditions apply only from W_BIN upward and
 * the range conditions only from W_RANGE upward. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required_evidence[W_COUNT] = {
        0u,
        E_SCORE_DEFINED | E_POPULATION_STATED,
        E_BIN_REPORTED | E_N_REPORTED
            | E_TOLERANCE_STATED | E_HELDOUT_DESCRIBED
            | E_POPULATION_STATED,
        E_SCORE_DEFINED | E_BIN_REPORTED | E_N_REPORTED
            | E_TOLERANCE_STATED | E_HELDOUT_DESCRIBED
            | E_RANGE_REPORTED | E_POPULATION_STATED,
        E_ALL
    };
    static const int tolerance_cap[W_COUNT] = {
        1000, 1000, 100, 100, 50
    };
    static const int min_bins[W_COUNT] = {
        0, 0, 0, 5, 5
    };
    static const int min_coverage[W_COUNT] = {
        0, 0, 0, 900, 1000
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
    verdict = required_evidence[c->wording] & ~c->evidence;
    if (c->wording == W_SCORE
        && (!c->ranking_measured
            || !c->population_match)) {
        contradicted = 1;
    }
    if (c->wording >= W_BIN
        && (!c->held_out || !c->population_match
            || c->min_bin_n < 30
            || c->tolerance_permille
                   > tolerance_cap[c->wording]
            || bin_error(c) > c->tolerance_permille)) {
        contradicted = 1;
    }
    if (c->wording >= W_RANGE
        && (c->bins_checked < min_bins[c->wording]
            || c->coverage_permille
                   < min_coverage[c->wording]
            || c->worst_bin_error_permille
                   > c->tolerance_permille)) {
        contradicted = 1;
    }
    if (c->wording == W_DECISION && !c->drift_checked) {
        contradicted = 1;
    }
    if (contradicted) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

static int failures;

static void expect(const char *name, int wording,
                   int claimed, int observed, int tolerance,
                   int worst, int min_bin_n, int bins,
                   int coverage, int ranking, int held_out,
                   int population, int drift,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.claimed_permille = claimed;
    c.observed_permille = observed;
    c.tolerance_permille = tolerance;
    c.worst_bin_error_permille = worst;
    c.min_bin_n = min_bin_n;
    c.bins_checked = bins;
    c.coverage_permille = coverage;
    c.ranking_measured = ranking;
    c.held_out = held_out;
    c.population_match = population;
    c.drift_checked = drift;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_calibration(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    /* 24 numeric/fact tuples; wording, evidence and
     * novel are overwritten by the grid loops. Fields:
     * wording, claimed, observed, tolerance, worst,
     * min_bin_n, bins, coverage, ranking, held_out,
     * population, drift, evidence, novel. */
    static const struct claim tuples[] = {
        {0, 700, 690, 50, 40, 100, 10, 1000, 1, 1, 1, 1, 0, 0},
        {0, 700, 650, 50, 50, 30, 5, 1000, 1, 1, 1, 1, 0, 0},
        {0, 700, 649, 50, 51, 100, 10, 1000, 1, 1, 1, 1, 0, 0},
        {0, 700, 300, 500, 400, 100, 10, 1000, 1, 1, 1, 1, 0, 0},
        {0, 700, 650, 101, 60, 100, 10, 1000, 1, 1, 1, 1, 0, 0},
        {0, 700, 660, 51, 51, 100, 10, 1000, 1, 1, 1, 1, 0, 0},
        {0, 700, 690, 50, 40, 29, 10, 1000, 1, 1, 1, 1, 0, 0},
        {0, 700, 690, 50, 40, 30, 10, 900, 0, 1, 1, 0, 0, 0},
        {0, 700, 690, 50, 40, 100, 4, 1000, 1, 1, 1, 1, 0, 0},
        {0, 700, 690, 50, 40, 100, 5, 900, 1, 1, 1, 1, 0, 0},
        {0, 700, 690, 50, 40, 100, 10, 899, 1, 1, 1, 1, 0, 0},
        {0, 700, 690, 50, 40, 100, 5, 1000, 0, 1, 1, 1, 0, 0},
        {0, 700, 690, 50, 51, 100, 10, 1000, 1, 1, 1, 1, 0, 0},
        {0, 700, 600, 50, 10, 100, 10, 1000, 1, 1, 1, 1, 0, 0},
        {0, 900, 100, 50, 800, 100, 10, 1000, 1, 1, 1, 1, 0, 0},
        {0, 700, 690, 50, 40, 100, 10, 1000, 0, 1, 1, 1, 0, 0},
        {0, 700, 690, 50, 40, 100, 10, 1000, 1, 0, 1, 1, 0, 0},
        {0, 700, 690, 50, 40, 100, 10, 1000, 1, 1, 0, 1, 0, 0},
        {0, 700, 690, 50, 40, 100, 10, 1000, 1, 1, 1, 0, 0, 0},
        {0, 0, 0, 0, 0, 30, 5, 900, 0, 1, 1, 0, 0, 0},
        {0, 1000, 1000, 50, 0, 30, 5, 1000, 0, 1, 1, 1, 0, 0},
        {0, 1000, 899, 100, 101, 30, 5, 1000, 1, 1, 1, 1, 0, 0},
        {0, 500, 500, 10, 10, 0, 0, 0, 1, 1, 1, 1, 0, 0},
        {0, 500, 501, 0, 1, 100, 10, 1000, 1, 1, 1, 1, 0, 0}
    };
    const int tuple_count =
        (int)(sizeof(tuples) / sizeof(tuples[0]));
    int wi, ti, novel, rows = 0;
    unsigned evidence, bit;

    if (tuple_count != 24) {
        printf("FAIL tuple count %d want 24\n",
               tuple_count);
        failures++;
    }
    for (wi = 0; wi < W_COUNT; wi++) {
        for (ti = 0; ti < tuple_count; ti++) {
            for (evidence = 0u; evidence <= E_ALL;
                 evidence++) {
                for (novel = 0; novel <= 1; novel++) {
                    struct claim c = tuples[ti];
                    unsigned got;

                    c.wording = wi;
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_calibration(&c);
                    rows++;
                    if (got != oracle(&c)) {
                        printf("FAIL oracle w=%d t=%d"
                               " ev=%u novel=%d"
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
                    /* Licensing: decision-ready
                     * licenses range and bin;
                     * range licenses bin. Neither
                     * licenses score wording. */
                    if (got == 0u && wi == W_DECISION) {
                        struct claim d = c;

                        d.wording = W_RANGE;
                        if (audit_calibration(&d)
                            != 0u) {
                            printf("FAIL decision"
                                   " does not license"
                                   " range t=%d\n", ti);
                            failures++;
                        }
                        d.wording = W_BIN;
                        if (audit_calibration(&d)
                            != 0u) {
                            printf("FAIL decision"
                                   " does not license"
                                   " bin t=%d\n", ti);
                            failures++;
                        }
                    }
                    if (got == 0u && wi == W_RANGE) {
                        struct claim d = c;

                        d.wording = W_BIN;
                        if (audit_calibration(&d)
                            != 0u) {
                            printf("FAIL range does"
                                   " not license bin"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* Tolerance laundering: a
                     * tolerance above the wording's
                     * cap never publishes, however
                     * well the error fits inside it. */
                    if (wi >= W_BIN
                        && c.tolerance_permille
                               > (wi == W_DECISION
                                      ? 50 : 100)
                        && got == 0u) {
                        printf("FAIL tolerance"
                               " laundering w=%d t=%d\n",
                               wi, ti);
                        failures++;
                    }
                    /* A bad worst bin blocks range
                     * and decision wording even when
                     * the named bin is fine. */
                    if (wi >= W_RANGE
                        && c.worst_bin_error_permille
                               > c.tolerance_permille
                        && got == 0u) {
                        printf("FAIL worst bin"
                               " laundered w=%d t=%d\n",
                               wi, ti);
                        failures++;
                    }
                    /* Score wording stands only on
                     * measured ranking in the claimed
                     * population. */
                    if (got == 0u && wi == W_SCORE
                        && (!c.ranking_measured
                            || !c.population_match)) {
                        printf("FAIL score without"
                               " ranking/population"
                               " t=%d\n", ti);
                        failures++;
                    }
                    /* Monotonicity: more reported
                     * evidence never unpublishes. */
                    if (got == 0u) {
                        for (bit = 1u;
                             bit <= E_DRIFT_REPORTED;
                             bit <<= 1) {
                            struct claim d = c;

                            d.evidence = evidence | bit;
                            if (audit_calibration(&d)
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
    /* 5 x 24 x 256 x 2 = 61440 (see header). */
    if (rows != 61440) {
        printf("FAIL row count %d want 61440\n", rows);
        failures++;
    }

    /* Hand-computed fixtures. */
    expect("plain, nothing reported",
           W_PLAIN, 900, 100, 50, 800, 0, 0, 0,
           0, 0, 0, 0, 0u, 0, 0u);
    expect("score ranks but is miscalibrated",
           W_SCORE, 900, 100, 50, 800, 100, 10, 1000,
           1, 1, 1, 1,
           E_SCORE_DEFINED | E_POPULATION_STATED, 0, 0u);
    expect("score but ranking never measured",
           W_SCORE, 900, 100, 50, 800, 100, 10, 1000,
           0, 1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("score measured on another population",
           W_SCORE, 700, 690, 50, 40, 100, 10, 1000,
           1, 1, 0, 1, E_ALL, 0, R_CONTRADICTED);
    expect("score, population unstated",
           W_SCORE, 700, 690, 50, 40, 100, 10, 1000,
           1, 1, 1, 1, E_SCORE_DEFINED, 0,
           E_POPULATION_STATED);
    expect("calibrated in bin, no range claim",
           W_BIN, 700, 690, 50, 40, 100, 1, 100,
           0, 1, 1, 0,
           E_BIN_REPORTED | E_N_REPORTED
               | E_TOLERANCE_STATED
               | E_HELDOUT_DESCRIBED
               | E_POPULATION_STATED,
           0, 0u);
    expect("bin error exactly at tolerance, n=30",
           W_BIN, 700, 650, 50, 50, 30, 1, 100,
           0, 1, 1, 0,
           E_BIN_REPORTED | E_N_REPORTED
               | E_TOLERANCE_STATED
               | E_HELDOUT_DESCRIBED
               | E_POPULATION_STATED,
           0, 0u);
    expect("bin error one permille over tolerance",
           W_BIN, 700, 649, 50, 51, 100, 10, 1000,
           1, 1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("tolerance widened until error fits",
           W_BIN, 700, 300, 500, 400, 100, 10, 1000,
           1, 1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("bin with only 29 cases",
           W_BIN, 700, 690, 50, 40, 29, 10, 1000,
           1, 1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("calibration measured on fitting data",
           W_BIN, 700, 690, 50, 40, 100, 10, 1000,
           1, 0, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("bin, n unreported",
           W_BIN, 700, 690, 50, 40, 100, 1, 100,
           0, 1, 1, 0,
           E_BIN_REPORTED | E_TOLERANCE_STATED
               | E_HELDOUT_DESCRIBED
               | E_POPULATION_STATED,
           0, E_N_REPORTED);
    expect("calibrated across range, no ranking/drift",
           W_RANGE, 700, 690, 50, 40, 100, 10, 1000,
           0, 1, 1, 0,
           E_SCORE_DEFINED | E_BIN_REPORTED
               | E_N_REPORTED | E_TOLERANCE_STATED
               | E_HELDOUT_DESCRIBED | E_RANGE_REPORTED
               | E_POPULATION_STATED,
           0, 0u);
    expect("one bin sold as calibrated range",
           W_RANGE, 700, 690, 50, 40, 100, 1, 100,
           1, 1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("named bin fine, worst bin over tolerance",
           W_RANGE, 700, 690, 50, 51, 100, 10, 1000,
           1, 1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("same numbers still publish as one bin",
           W_BIN, 700, 690, 50, 51, 100, 10, 1000,
           1, 1, 1, 1,
           E_BIN_REPORTED | E_N_REPORTED
               | E_TOLERANCE_STATED
               | E_HELDOUT_DESCRIBED
               | E_POPULATION_STATED,
           0, 0u);
    expect("range coverage 899 permille",
           W_RANGE, 700, 690, 50, 40, 100, 10, 899,
           1, 1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("range edge: 5 bins, 900 coverage, tol 100",
           W_RANGE, 700, 620, 100, 100, 30, 5, 900,
           0, 1, 1, 0,
           E_SCORE_DEFINED | E_BIN_REPORTED
               | E_N_REPORTED | E_TOLERANCE_STATED
               | E_HELDOUT_DESCRIBED | E_RANGE_REPORTED
               | E_POPULATION_STATED,
           0, 0u);
    expect("decision-ready, calibrated base rate",
           W_DECISION, 700, 690, 50, 40, 100, 10, 1000,
           0, 1, 1, 1, E_ALL, 0, 0u);
    expect("decision-ready but no drift check",
           W_DECISION, 700, 690, 50, 40, 100, 10, 1000,
           1, 1, 1, 0, E_ALL, 0, R_CONTRADICTED);
    expect("decision-ready but coverage 999",
           W_DECISION, 700, 690, 50, 40, 100, 10, 999,
           1, 1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("decision tolerance 51 over its cap",
           W_DECISION, 700, 660, 51, 51, 100, 10, 1000,
           1, 1, 1, 1, E_ALL, 0, R_CONTRADICTED);
    expect("same numbers publish across range",
           W_RANGE, 700, 660, 51, 51, 100, 10, 1000,
           1, 1, 1, 1,
           E_SCORE_DEFINED | E_BIN_REPORTED
               | E_N_REPORTED | E_TOLERANCE_STATED
               | E_HELDOUT_DESCRIBED | E_RANGE_REPORTED
               | E_POPULATION_STATED,
           0, 0u);
    expect("decision-ready, drift unreported",
           W_DECISION, 700, 690, 50, 40, 100, 10, 1000,
           0, 1, 1, 1, E_ALL & ~E_DRIFT_REPORTED, 0,
           E_DRIFT_REPORTED);
    expect("novel decision claim, otherwise ok",
           W_DECISION, 700, 690, 50, 40, 100, 10, 1000,
           0, 1, 1, 1, E_ALL, 1, R_NOVEL_WORDING);
    expect("malformed claimed permille",
           W_BIN, 1001, 690, 50, 40, 100, 10, 1000,
           1, 1, 1, 1, E_ALL, 0, R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, 700, 690, 50, 40, 100, 10, 1000,
           1, 1, 1, 1, E_ALL + 1u, 0, R_MALFORMED);
    expect("malformed fact flag",
           W_SCORE, 700, 690, 50, 40, 100, 10, 1000,
           2, 1, 1, 1, E_ALL, 0, R_MALFORMED);
    expect("malformed and novel",
           -1, 700, 690, 50, 40, 100, 10, 1000,
           1, 1, 1, 1, E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("calibration_wording_audit35: %d"
               " failure(s)\n", failures);
        return 1;
    }
    printf("calibration_wording_audit35: ok (%d"
           " exhaustive rows vs oracle + fixtures)\n",
           rows);
    return 0;
}
