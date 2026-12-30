/* trend_wording_audit26.c -- audit-26, agi-lab.
 * Opinion #1869, leader permission #1862, owner
 * explicitly approved clone work/push despite flags
 * 2026-12-30. Fresh clone
 * ~/workspace/audit26-micro-1203; no local build/test,
 * CI is the judge.
 *
 * Finding: existing audit guards cover comparative
 * baseline (audit-17), causal wording (audit-18),
 * significance wording (audit-19), percentage wording
 * (audit-20), average wording (audit-21), rank wording
 * (audit-22), zero-failure wording (audit-23), extremal
 * wording (audit-24) and majority wording (audit-25).
 * None covers trend wording: an endpoint rise that
 * dipped on the way, or a single two-point jump, is
 * routinely sold as an "upward trend", and equal
 * endpoints after going up and back are sold as
 * "steady". OPEN means only no match identified in
 * our audit, never novel.
 *
 * Decides only whether one trend-family claim is
 * publishable as worded. Integers only: n points in
 * the series, first and last values, and the step
 * breakdown (up / down / flat steps, summing to n-1).
 *   - Plain claim: nothing required.
 *   - "Rose overall" / "ended higher": endpoint only,
 *     last > first. A dip on the way does not deny
 *     this wording, and more up-steps than down-steps
 *     does not establish it (small rises, one big
 *     fall ends lower).
 *   - "Upward trend" / "rising throughout" (never
 *     fell): n >= 3, zero down-steps, at least one
 *     up-step. A two-point jump is a rise, not a
 *     trend; one down-step contradicts "throughout"
 *     however far the endpoint rose. Flat steps are
 *     allowed: never fell is not rose at every step.
 *   - "Downward trend" / "falling throughout":
 *     symmetric, n >= 3, zero up-steps, at least one
 *     down-step.
 *   - "Steady throughout" / "unchanged throughout":
 *     n >= 3 and every step flat. Equal endpoints
 *     with up- and down-steps are contradicted: it
 *     moved and came back, it was not steady.
 * Evidence: points (the series values), window and
 * metric/units for every non-plain wording, plus the
 * step breakdown for the throughout wordings, which
 * cannot be judged from endpoints alone. Extra
 * reported evidence never hurts.
 *   - "Novel" wording never publishable; malformed
 *     rows refused, not judged: wording/evidence/novel
 *     out of range, n outside 2..1000000, first/last
 *     outside +-1000000000, a step count negative or
 *     the steps not summing to n-1, or steps that deny
 *     the endpoints (no down-step but ended lower, no
 *     up-step but ended higher, all flat but endpoints
 *     differ, ended higher with no up-step, ended
 *     lower with no down-step).
 * Exhaustive grid: 5 wordings x 16 series tuples x 16
 * evidence masks x novel. Row count, multiplied out
 * in full: 5 x 16 = 80, 80 x 16 = 1280, 1280 x 2 =
 * 2560 rows, against an oracle that restates the
 * rules as a required-evidence mask plus sign and
 * step-count predicates, plus hand-computed fixtures.
 * Distinct from audit-17 (comparative against a
 * baseline), audit-21 (which average) and audit-24
 * (which order statistic): this is endpoints versus
 * the path between them, and that a rise is not a
 * trend. Own code, libc only, no Python. Monotone
 * series and endpoint-versus-path are classical prior
 * art, surveyed to avoid laundering, not claimed; no
 * novelty/AGI claim. Limits: synthetic rows, reads no
 * registry or claims file, caller classifies the
 * wording (whether "trend" in a given sentence means
 * never-fell or merely fitted slope is not judged --
 * a fitted-slope claim is a different wording this
 * guard does not license) and supplies n, endpoints
 * and steps (their correctness, cherry-picked window
 * endpoints, seasonality and sampling gaps are not
 * judged -- the window evidence is what lets a reader
 * see that). Wording and arithmetic invariants only;
 * what is NOT established by any publishable row:
 * that the trend will continue, is large, or matters.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_ROSE = 1, W_TREND_UP = 2,
    W_TREND_DOWN = 3, W_STEADY = 4, W_COUNT = 5
};

/* Reported-evidence bits, reused as missing-evidence
 * bits in the verdict. */
enum evidence {
    E_POINTS = 1u, E_WINDOW = 2u, E_METRIC = 4u,
    E_STEPS = 8u, E_ALL = 15u
};

/* Hard refusal reasons, above the evidence bits. */
enum reason {
    R_CONTRADICTED = 16u,  /* series denies wording */
    R_NOVEL_WORDING = 32u,
    R_MALFORMED = 64u
};

struct claim {
    int wording;
    long points;   /* n */
    long first;
    long last;
    long up;       /* steps that rose */
    long down;     /* steps that fell */
    long flat;     /* steps unchanged */
    unsigned evidence;
    int novel;
};

static int malformed(const struct claim *c)
{
    if (c->wording < 0 || c->wording >= W_COUNT
        || c->evidence > E_ALL
        || (c->novel != 0 && c->novel != 1)
        || c->points < 2 || c->points > 1000000L
        || c->first < -1000000000L
        || c->first > 1000000000L
        || c->last < -1000000000L
        || c->last > 1000000000L
        || c->up < 0 || c->down < 0 || c->flat < 0
        || c->up + c->down + c->flat != c->points - 1) {
        return 1;
    }
    /* Steps and endpoints must agree. */
    if (c->down == 0 && c->up > 0 && c->last <= c->first) {
        return 1;
    }
    if (c->up == 0 && c->down > 0 && c->last >= c->first) {
        return 1;
    }
    if (c->up == 0 && c->down == 0
        && c->last != c->first) {
        return 1;
    }
    if (c->last > c->first && c->up == 0) {
        return 1;
    }
    if (c->last < c->first && c->down == 0) {
        return 1;
    }
    return 0;
}

/* 0 = publishable as worded; otherwise missing-evidence
 * bits OR hard-reason bits. */
static unsigned audit_trend(const struct claim *c)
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
        verdict = (E_POINTS | E_WINDOW | E_METRIC)
            & ~c->evidence;
        if (c->last <= c->first) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_TREND_UP:
        verdict = E_ALL & ~c->evidence;
        if (c->points < 3 || c->down != 0
            || c->up == 0) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_TREND_DOWN:
        verdict = E_ALL & ~c->evidence;
        if (c->points < 3 || c->up != 0
            || c->down == 0) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    default: /* W_STEADY */
        verdict = E_ALL & ~c->evidence;
        if (c->points < 3 || c->up != 0
            || c->down != 0) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    }
}

/* Oracle: restates the rules as a required-evidence
 * mask per wording plus sign/step predicates. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT] = {
        0u,
        E_POINTS | E_WINDOW | E_METRIC,
        E_ALL,
        E_ALL,
        E_ALL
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
        holds = c->last - c->first > 0;
        break;
    case W_TREND_UP:
        holds = c->points > 2 && c->down == 0
            && c->up >= 1;
        break;
    case W_TREND_DOWN:
        holds = c->points > 2 && c->up == 0
            && c->down >= 1;
        break;
    case W_STEADY:
        holds = c->points > 2
            && c->flat == c->points - 1;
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
                   long n, long first, long last,
                   long up, long down, long flat,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.points = n;
    c.first = first;
    c.last = last;
    c.up = up;
    c.down = down;
    c.flat = flat;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_trend(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    /* (n, first, last, up, down, flat): monotone up,
     * rise with a dip, rise with flats, monotone down,
     * fall with a bounce, all flat, up-and-back,
     * two-point up/flat/down, endpoint down despite
     * more up-steps, endpoint up despite more
     * down-steps, flat-then-up, flat-then-down,
     * long monotone up, negative values rising. */
    static const long tuples[][6] = {
        {5, 10, 20, 4, 0, 0},
        {5, 10, 18, 3, 1, 0},
        {4, 10, 15, 2, 0, 1},
        {5, 20, 10, 0, 4, 0},
        {5, 20, 12, 1, 3, 0},
        {5, 10, 10, 0, 0, 4},
        {5, 10, 10, 2, 2, 0},
        {2, 10, 11, 1, 0, 0},
        {2, 10, 10, 0, 0, 1},
        {2, 11, 10, 0, 1, 0},
        {5, 10, 9, 3, 1, 0},
        {5, 10, 11, 1, 3, 0},
        {3, 10, 12, 1, 0, 1},
        {3, 12, 10, 0, 1, 1},
        {1000, 0, 999, 999, 0, 0},
        {4, -10, -1, 3, 0, 0}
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
                    c.points = tuples[ti][0];
                    c.first = tuples[ti][1];
                    c.last = tuples[ti][2];
                    c.up = tuples[ti][3];
                    c.down = tuples[ti][4];
                    c.flat = tuples[ti][5];
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_trend(&c);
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
                    /* Publishable trend-up never fell
                     * and is never a two-point jump. */
                    if (wi == W_TREND_UP && got == 0u
                        && (c.down != 0
                            || c.points < 3)) {
                        printf("FAIL trend-up"
                               " invariant\n");
                        failures++;
                    }
                    /* Trend-up implies rose overall
                     * on the same series. */
                    if (wi == W_TREND_UP && got == 0u) {
                        struct claim d = c;

                        d.wording = W_ROSE;
                        if (audit_trend(&d) != 0u) {
                            printf("FAIL trend"
                                   " implies rose"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* Throughout wordings exclude
                     * each other. */
                    if (got == 0u && wi >= W_TREND_UP) {
                        struct claim d = c;
                        int other;

                        for (other = W_TREND_UP;
                             other < W_COUNT;
                             other++) {
                            if (other == wi) {
                                continue;
                            }
                            d.wording = other;
                            if (audit_trend(&d)
                                == 0u) {
                                printf("FAIL"
                                       " exclusivity"
                                       " w=%d other=%d"
                                       " t=%d\n",
                                       wi, other, ti);
                                failures++;
                            }
                        }
                    }
                    /* Steady never publishes as rose. */
                    if (wi == W_STEADY && got == 0u) {
                        struct claim d = c;

                        d.wording = W_ROSE;
                        d.evidence = E_ALL;
                        if (audit_trend(&d) == 0u) {
                            printf("FAIL steady"
                                   " rose t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* Monotonicity: more reported
                     * evidence never unpublishes. */
                    if (got == 0u) {
                        for (bit = 1u; bit <= E_STEPS;
                             bit <<= 1) {
                            struct claim d = c;

                            d.evidence = evidence | bit;
                            if (audit_trend(&d)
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
    /* 5 x 16 x 16 x 2 = 2560 (see header). */
    if (rows != 2560) {
        printf("FAIL row count %d want 2560\n", rows);
        failures++;
    }

    /* Hand-computed fixtures. */
    expect("plain, nothing reported",
           W_PLAIN, 5, 10, 18, 3, 1, 0, 0u, 0, 0u);
    expect("monotone rise as trend",
           W_TREND_UP, 5, 10, 20, 4, 0, 0, E_ALL, 0, 0u);
    expect("rise with a dip sold as trend",
           W_TREND_UP, 5, 10, 18, 3, 1, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("rise with a dip as rose overall",
           W_ROSE, 5, 10, 18, 3, 1, 0,
           E_POINTS | E_WINDOW | E_METRIC, 0, 0u);
    expect("two-point jump is not a trend",
           W_TREND_UP, 2, 10, 11, 1, 0, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("two-point jump as rose",
           W_ROSE, 2, 10, 11, 1, 0, 0,
           E_POINTS | E_WINDOW | E_METRIC, 0, 0u);
    expect("trend, step breakdown unreported",
           W_TREND_UP, 5, 10, 20, 4, 0, 0,
           E_POINTS | E_WINDOW | E_METRIC, 0, E_STEPS);
    expect("rise with flats never fell",
           W_TREND_UP, 4, 10, 15, 2, 0, 1, E_ALL, 0, 0u);
    expect("monotone fall as downward trend",
           W_TREND_DOWN, 5, 20, 10, 0, 4, 0,
           E_ALL, 0, 0u);
    expect("fall with a bounce sold as trend",
           W_TREND_DOWN, 5, 20, 12, 1, 3, 0,
           E_ALL, 0, R_CONTRADICTED);
    expect("all flat as steady throughout",
           W_STEADY, 5, 10, 10, 0, 0, 4, E_ALL, 0, 0u);
    expect("up-and-back is not steady",
           W_STEADY, 5, 10, 10, 2, 2, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("up-and-back did not rise overall",
           W_ROSE, 5, 10, 10, 2, 2, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("two flat points are not steady throughout",
           W_STEADY, 2, 10, 10, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("more up-steps but ended lower",
           W_ROSE, 5, 10, 9, 3, 1, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("more down-steps but ended higher",
           W_ROSE, 5, 10, 11, 1, 3, 0,
           E_POINTS | E_WINDOW | E_METRIC, 0, 0u);
    expect("rose, nothing reported",
           W_ROSE, 5, 10, 20, 4, 0, 0, 0u, 0,
           E_POINTS | E_WINDOW | E_METRIC);
    expect("long monotone rise as trend",
           W_TREND_UP, 1000, 0, 999, 999, 0, 0,
           E_ALL, 0, 0u);
    expect("negative values rising as trend",
           W_TREND_UP, 4, -10, -1, 3, 0, 0,
           E_ALL, 0, 0u);
    expect("novel trend claim, otherwise correct",
           W_TREND_UP, 5, 10, 20, 4, 0, 0, E_ALL, 1,
           R_NOVEL_WORDING);
    expect("malformed wording",
           W_COUNT, 5, 10, 20, 4, 0, 0, E_ALL, 0,
           R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, 5, 10, 20, 4, 0, 0, E_ALL + 1u, 0,
           R_MALFORMED);
    expect("steps not summing to n-1 refused",
           W_TREND_UP, 5, 10, 20, 3, 0, 0, E_ALL, 0,
           R_MALFORMED);
    expect("never fell but ended lower refused",
           W_ROSE, 5, 20, 10, 4, 0, 0, E_ALL, 0,
           R_MALFORMED);
    expect("all flat but endpoints differ refused",
           W_STEADY, 5, 10, 11, 0, 0, 4, E_ALL, 0,
           R_MALFORMED);
    expect("single point refused, not judged",
           W_ROSE, 1, 10, 10, 0, 0, 0, E_ALL, 0,
           R_MALFORMED);
    expect("malformed and novel",
           -1, 5, 10, 20, 4, 0, 0, E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("trend_wording_audit26: %d"
               " failure(s)\n", failures);
        return 1;
    }
    printf("trend_wording_audit26: ok (%d"
           " exhaustive rows vs oracle + fixtures)\n",
           rows);
    return 0;
}
