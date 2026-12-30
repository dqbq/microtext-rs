/* forecast_wording_audit27.c -- audit-27, agi-lab.
 * Opinion #1902, leader permission #1894, owner
 * explicitly approved clone work/push despite flags
 * 2026-12-30. Fresh clone
 * ~/workspace/.rot1219-audit27; no local build/test,
 * CI is the judge.
 *
 * Finding: audit-26 trend wording judges only the
 * observed past (rose overall / trend throughout /
 * steady). None of the wording guards (audit-17..26)
 * covers the step from past to future: a series that
 * rose is routinely sold as "will rise", an expected
 * rise as a certain one, and a mere possibility
 * ("may") as an expectation. OPEN means only no
 * match identified in our audit, never novel.
 *
 * Decides only whether one forecast-family claim is
 * publishable as worded. Integers only: past_change
 * (observed change over the stated window),
 * pred_change (forecast change over the horizon),
 * halfwidth (uncertainty interval is pred_change
 * plus/minus halfwidth), prob_permille (stated
 * probability of a rise, 0..1000), horizon_days.
 *   - Plain claim: nothing required.
 *   - "Rose" (observed): past evidence, and
 *     past_change > 0. This wording says nothing
 *     about the future.
 *   - "May rise" / "could rise": model+assumptions,
 *     horizon and uncertainty evidence; horizon >= 1,
 *     prob > 0 and the interval reaches above zero
 *     (pred + halfwidth > 0). A negative central
 *     forecast whose interval crosses zero may still
 *     rise; an interval entirely at or below zero
 *     contradicts even "may".
 *   - "Expected to rise": model, horizon, uncertainty
 *     and probability evidence; horizon >= 1,
 *     pred_change > 0 and prob > 500 permille (more
 *     likely than not; exactly 500 is a coin flip,
 *     not an expectation).
 *   - "Will rise" (unqualified certainty): model,
 *     horizon, uncertainty and probability evidence;
 *     horizon >= 1, prob == 1000 and the whole
 *     interval above zero (pred - halfwidth > 0; an
 *     interval merely touching zero contradicts
 *     certainty). A past rise is neither required nor
 *     sufficient: past evidence alone leaves every
 *     forecast evidence bit missing, and no past
 *     change, however large, turns prob 900 or a
 *     zero-crossing interval into "will".
 * Extra reported evidence never hurts. Evidence is
 * what is reported; the numbers are supplied by the
 * caller either way and judged as supplied.
 *   - "Novel" wording never publishable; malformed
 *     rows refused, not judged: wording/evidence/
 *     novel out of range, past/pred outside
 *     +-1000000000, halfwidth outside 0..1000000000,
 *     prob outside 0..1000, horizon outside
 *     0..36500. (Horizon 0 on a forecast wording is
 *     judged, and contradicted: no future interval
 *     is being forecast.)
 * Exhaustive grid: 5 wordings x 16 tuples x 32
 * evidence masks x novel. Row count, multiplied out
 * in full: 5 x 16 = 80, 80 x 32 = 2560, 2560 x 2 =
 * 5120 rows, against an oracle that restates the
 * rules as a required-evidence mask plus sign and
 * interval predicates, plus hand-computed fixtures.
 * Distinct from audit-26 (observed endpoints versus
 * path) and audit-19 (significance of an observed
 * difference): this is past versus future, and the
 * strength ladder may < expected < will. Own code,
 * libc only, no Python. Forecast uncertainty and
 * prediction intervals are classical prior art,
 * surveyed to avoid laundering, not claimed; no
 * novelty/AGI claim. Limits: synthetic rows, reads
 * no registry or claims file, caller classifies the
 * wording and supplies the numbers (whether the
 * model is any good, whether prob is calibrated,
 * whether the interval has the stated coverage, and
 * whether "will" in a given sentence is a forecast
 * or a scheduled fact are not judged). Wording and
 * arithmetic invariants only; what is NOT
 * established by any publishable row: that the rise
 * will happen, is large, or matters.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_ROSE = 1, W_MAY = 2,
    W_EXPECTED = 3, W_WILL = 4, W_COUNT = 5
};

/* Reported-evidence bits, reused as missing-evidence
 * bits in the verdict. */
enum evidence {
    E_PAST = 1u, E_MODEL = 2u, E_HORIZON = 4u,
    E_UNCERTAINTY = 8u, E_PROBABILITY = 16u,
    E_ALL = 31u
};

/* Hard refusal reasons, above the evidence bits. */
enum reason {
    R_CONTRADICTED = 32u,  /* numbers deny wording */
    R_NOVEL_WORDING = 64u,
    R_MALFORMED = 128u
};

struct claim {
    int wording;
    long past_change;
    long pred_change;
    long halfwidth;
    long prob_permille;
    long horizon_days;
    unsigned evidence;
    int novel;
};

static int malformed(const struct claim *c)
{
    if (c->wording < 0 || c->wording >= W_COUNT
        || c->evidence > E_ALL
        || (c->novel != 0 && c->novel != 1)
        || c->past_change < -1000000000L
        || c->past_change > 1000000000L
        || c->pred_change < -1000000000L
        || c->pred_change > 1000000000L
        || c->halfwidth < 0
        || c->halfwidth > 1000000000L
        || c->prob_permille < 0
        || c->prob_permille > 1000L
        || c->horizon_days < 0
        || c->horizon_days > 36500L) {
        return 1;
    }
    return 0;
}

/* 0 = publishable as worded; otherwise missing-evidence
 * bits OR hard-reason bits. */
static unsigned audit_forecast(const struct claim *c)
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
    case W_ROSE:
        verdict = E_PAST & ~c->evidence;
        if (c->past_change <= 0) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_MAY:
        verdict = (E_MODEL | E_HORIZON
                   | E_UNCERTAINTY) & ~c->evidence;
        if (c->horizon_days < 1
            || c->prob_permille <= 0
            || c->pred_change + c->halfwidth <= 0) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_EXPECTED:
        verdict = (E_MODEL | E_HORIZON
                   | E_UNCERTAINTY | E_PROBABILITY)
            & ~c->evidence;
        if (c->horizon_days < 1
            || c->pred_change <= 0
            || c->prob_permille <= 500L) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    default: /* W_WILL */
        verdict = (E_MODEL | E_HORIZON
                   | E_UNCERTAINTY | E_PROBABILITY)
            & ~c->evidence;
        if (c->horizon_days < 1
            || c->prob_permille != 1000L
            || c->pred_change - c->halfwidth <= 0) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    }
}

/* Oracle: restates the rules as a required-evidence
 * mask per wording plus interval/sign predicates. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT] = {
        0u,
        E_PAST,
        E_MODEL | E_HORIZON | E_UNCERTAINTY,
        E_MODEL | E_HORIZON | E_UNCERTAINTY
            | E_PROBABILITY,
        E_MODEL | E_HORIZON | E_UNCERTAINTY
            | E_PROBABILITY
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
    case W_ROSE:
        holds = c->past_change > 0;
        break;
    case W_MAY:
        holds = c->horizon_days >= 1
            && c->prob_permille >= 1
            && c->pred_change + c->halfwidth >= 1;
        break;
    case W_EXPECTED:
        holds = c->horizon_days >= 1
            && c->pred_change >= 1
            && c->prob_permille >= 501L;
        break;
    case W_WILL:
        holds = c->horizon_days >= 1
            && c->prob_permille == 1000L
            && c->pred_change - c->halfwidth >= 1;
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
                   long past, long pred, long half,
                   long prob, long horizon,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.past_change = past;
    c.pred_change = pred;
    c.halfwidth = half;
    c.prob_permille = prob;
    c.horizon_days = horizon;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_forecast(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    /* (past, pred, halfwidth, prob, horizon):
     * certain rise, expected but interval crosses,
     * prob 501, prob exactly 500, may-only crossing,
     * interval below zero, prob zero, past fell but
     * certain rise forecast, past rose forecast
     * falls, horizon zero, flat coin flip, interval
     * touching zero, prob 999, long horizon,
     * negative flat, interval upper exactly zero. */
    static const long tuples[][5] = {
        {10, 20, 5, 1000, 30},
        {10, 20, 25, 900, 30},
        {0, 5, 10, 501, 7},
        {0, 5, 10, 500, 7},
        {10, -5, 10, 300, 30},
        {10, -20, 5, 300, 30},
        {0, 5, 1, 0, 30},
        {-10, 20, 5, 1000, 30},
        {10, -20, 5, 100, 30},
        {10, 20, 5, 1000, 0},
        {0, 0, 0, 500, 30},
        {5, 10, 10, 1000, 30},
        {5, 20, 5, 999, 30},
        {100, 1000, 100, 1000, 36500},
        {-5, -1, 0, 0, 1},
        {0, -10, 10, 400, 30}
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
                    c.past_change = tuples[ti][0];
                    c.pred_change = tuples[ti][1];
                    c.halfwidth = tuples[ti][2];
                    c.prob_permille = tuples[ti][3];
                    c.horizon_days = tuples[ti][4];
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_forecast(&c);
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
                    /* Ladder: will => expected => may
                     * on the same numbers/evidence. */
                    if (got == 0u && wi == W_WILL) {
                        struct claim d = c;

                        d.wording = W_EXPECTED;
                        if (audit_forecast(&d) != 0u) {
                            printf("FAIL will implies"
                                   " expected t=%d\n",
                                   ti);
                            failures++;
                        }
                        if (c.prob_permille != 1000L
                            || c.pred_change
                                   - c.halfwidth
                               <= 0) {
                            printf("FAIL will"
                                   " invariant\n");
                            failures++;
                        }
                    }
                    if (got == 0u && wi == W_EXPECTED) {
                        struct claim d = c;

                        d.wording = W_MAY;
                        if (audit_forecast(&d) != 0u) {
                            printf("FAIL expected"
                                   " implies may"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* Past evidence alone never
                     * publishes a forecast wording. */
                    if (wi >= W_MAY && got == 0u
                        && evidence == E_PAST) {
                        printf("FAIL past alone"
                               " forecast\n");
                        failures++;
                    }
                    /* Monotonicity: more reported
                     * evidence never unpublishes. */
                    if (got == 0u) {
                        for (bit = 1u;
                             bit <= E_PROBABILITY;
                             bit <<= 1) {
                            struct claim d = c;

                            d.evidence = evidence | bit;
                            if (audit_forecast(&d)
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
    /* 5 x 16 x 32 x 2 = 5120 (see header). */
    if (rows != 5120) {
        printf("FAIL row count %d want 5120\n", rows);
        failures++;
    }

    /* Hand-computed fixtures. */
    expect("plain, nothing reported",
           W_PLAIN, 10, 20, 5, 1000, 30, 0u, 0, 0u);
    expect("observed rose, past evidence",
           W_ROSE, 10, -20, 5, 100, 30, E_PAST, 0, 0u);
    expect("observed rose, past unreported",
           W_ROSE, 10, 20, 5, 1000, 30, 0u, 0, E_PAST);
    expect("past fell sold as rose",
           W_ROSE, -10, 20, 5, 1000, 30, E_ALL, 0,
           R_CONTRADICTED);
    expect("certain will, interval above zero",
           W_WILL, 10, 20, 5, 1000, 30, E_ALL, 0, 0u);
    expect("past trend alone sold as will",
           W_WILL, 1000000, 20, 25, 900, 30, E_PAST, 0,
           (E_MODEL | E_HORIZON | E_UNCERTAINTY
            | E_PROBABILITY) | R_CONTRADICTED);
    expect("expected is not will, interval crosses",
           W_WILL, 10, 20, 25, 900, 30, E_ALL, 0,
           R_CONTRADICTED);
    expect("same numbers as expected",
           W_EXPECTED, 10, 20, 25, 900, 30, E_ALL, 0,
           0u);
    expect("prob 999 is not certainty",
           W_WILL, 5, 20, 5, 999, 30, E_ALL, 0,
           R_CONTRADICTED);
    expect("interval touching zero is not will",
           W_WILL, 5, 10, 10, 1000, 30, E_ALL, 0,
           R_CONTRADICTED);
    expect("prob 501 expected",
           W_EXPECTED, 0, 5, 10, 501, 7, E_ALL, 0, 0u);
    expect("prob 500 coin flip not expected",
           W_EXPECTED, 0, 5, 10, 500, 7, E_ALL, 0,
           R_CONTRADICTED);
    expect("may, central forecast negative",
           W_MAY, 10, -5, 10, 300, 30,
           E_MODEL | E_HORIZON | E_UNCERTAINTY, 0, 0u);
    expect("may does not imply expected",
           W_EXPECTED, 10, -5, 10, 300, 30, E_ALL, 0,
           R_CONTRADICTED);
    expect("interval below zero denies even may",
           W_MAY, 10, -20, 5, 300, 30, E_ALL, 0,
           R_CONTRADICTED);
    expect("interval upper exactly zero denies may",
           W_MAY, 0, -10, 10, 400, 30, E_ALL, 0,
           R_CONTRADICTED);
    expect("prob zero denies may",
           W_MAY, 0, 5, 1, 0, 30, E_ALL, 0,
           R_CONTRADICTED);
    expect("horizon zero forecast contradicted",
           W_WILL, 10, 20, 5, 1000, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("expected, probability unreported",
           W_EXPECTED, 10, 20, 25, 900, 30,
           E_MODEL | E_HORIZON | E_UNCERTAINTY, 0,
           E_PROBABILITY);
    expect("past fell, certain rise still will",
           W_WILL, -10, 20, 5, 1000, 30, E_ALL, 0, 0u);
    expect("novel forecast, otherwise correct",
           W_WILL, 10, 20, 5, 1000, 30, E_ALL, 1,
           R_NOVEL_WORDING);
    expect("malformed wording",
           W_COUNT, 10, 20, 5, 1000, 30, E_ALL, 0,
           R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, 10, 20, 5, 1000, 30, E_ALL + 1u, 0,
           R_MALFORMED);
    expect("prob above 1000 refused",
           W_EXPECTED, 10, 20, 5, 1001, 30, E_ALL, 0,
           R_MALFORMED);
    expect("negative halfwidth refused",
           W_MAY, 10, 20, -1, 900, 30, E_ALL, 0,
           R_MALFORMED);
    expect("malformed and novel",
           -1, 10, 20, 5, 1000, 30, E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("forecast_wording_audit27: %d"
               " failure(s)\n", failures);
        return 1;
    }
    printf("forecast_wording_audit27: ok (%d"
           " exhaustive rows vs oracle + fixtures)\n",
           rows);
    return 0;
}
