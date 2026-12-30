/* reliability_wording_audit45.c --
 * audit-45, agi-lab. Claim posted in
 * agi-lab before this file. Owner
 * explicitly approved clone work/push
 * despite flags 2026-12-30; no cloned
 * code was run locally. No local
 * build/test; CI is the judge.
 *
 * Finding: audit-44 judges scalability
 * wording, audit-43 real-time, audit-42
 * certainty (including "guaranteed" and
 * "100%" as certainty words), audit-41
 * the intelligence words, audit-40 the
 * grand capability adjectives, audit-39
 * benchmark scores, audit-38 latency
 * figures and audit-23 zero-failure
 * wording. None judges reliability /
 * uptime wording itself -- "99.9%
 * uptime", "highly available / five
 * nines" and "always available / 100%
 * uptime / never down" -- against the
 * observation window, the downtime
 * actually observed inside it, the
 * incident count, the maintenance
 * minutes excluded from the figure and
 * the kind of basis under it. A weekend
 * with no outage is sold as 99.99%
 * uptime though the window cannot even
 * resolve that figure; an SLA target is
 * sold as measured uptime; planned
 * maintenance is excluded without
 * saying so; "always available" is sold
 * though no finite window proves it.
 * Grep over *_audit*.c (and every .c in
 * the repo) at main 9a280bc finds no
 * uptime, availability, five-nines,
 * highly-available, always-available or
 * reliability validator. This gate
 * refuses to guess: the caller must
 * classify the claim into one precise
 * wording below or leave it plain. OPEN
 * means only no match identified in our
 * audit, never novel.
 *
 * Decides only whether one reliability-
 * family claim is publishable as worded,
 * under the definitions stipulated here.
 * Integers only, times in minutes,
 * claimed availability in parts per
 * 100000 (99900 = 99.9%, 99990 = 99.99%,
 * 99999 = 99.999%, 100000 = 100%).
 * Caller-supplied numbers: window_min
 * (observation window), downtime_min
 * (unplanned downtime observed inside
 * the window), claimed_p100k,
 * incidents (distinct downtime
 * incidents inside the window) and
 * excluded_min (planned-maintenance
 * minutes excluded from the figure,
 * inside the window and disjoint from
 * downtime). Caller-supplied
 * classification: basis kind -- none,
 * measured production, or a target /
 * model (an SLA goal, a vendor figure,
 * a staging run). Fact supplied by the
 * caller: production_like (real
 * production traffic, not an idle or
 * synthetic-trivial deployment).
 * Evidence is what is reported; facts,
 * numbers and basis are judged as
 * supplied. Summary consistency is part
 * of the claim: downtime and excluded
 * minutes lie inside the window and do
 * not overlap; zero downtime means zero
 * incidents and downtime above zero
 * means at least one incident; a
 * summary that cannot exist is
 * contradicted however much evidence is
 * reported. Extra reported evidence
 * never hurts.
 *   - Plain claim: nothing required.
 *   - "X% uptime": method, scope,
 *     limitations, window and exclusions
 *     evidence; basis must be measured
 *     production -- a target or model
 *     alone never carries an uptime
 *     figure as worded, because the
 *     target is the claim, not its
 *     measurement -- production-like
 *     traffic, a claimed figure between
 *     90000 and 99999 inclusive, a window
 *     of at least 43200 minutes (30 days,
 *     stipulated floor: a shorter window
 *     cannot carry a monthly uptime
 *     figure) and observed availability
 *     at or above the claimed figure,
 *     compared in exact integers:
 *     (window - downtime) * 100000 >=
 *     claimed * window.
 *   - "Highly available": every evidence
 *     bit (incl. downtime definition,
 *     incident reporting and negative
 *     results); measured production
 *     basis, production-like traffic, a
 *     claimed figure of at least 99900
 *     (99.9%, stipulated floor for the
 *     words) and at most 99999, a window
 *     of at least 129600 minutes (90
 *     days, stipulated: "highly" is a
 *     quarter's behaviour, not a good
 *     month) and observed availability
 *     at or above the claimed figure.
 *   - "Always available / 100% uptime /
 *     never down": never publishable as
 *     worded. No finite window proves
 *     the next minute; an unobserved
 *     outage is unexamined, not absent.
 *     Say the window and the observed
 *     figure instead.
 *   - "Novel" wording never publishable;
 *     malformed rows refused, not judged:
 *     wording/basis/evidence/novel/fact
 *     flags out of range, minutes outside
 *     0..100000000, claimed outside
 *     0..100000, incidents outside
 *     0..1000000.
 * Exhaustive grid: 4 wordings x 24 tuples
 * x 2 production_like x 256 evidence
 * masks x novel. Row count, multiplied
 * out in full: 4 x 24 = 96, 96 x 2 =
 * 192, 192 x 256 = 49152, 49152 x 2 =
 * 98304 rows, against an oracle that
 * restates the rules as a required-
 * evidence table plus inverted
 * comparisons, plus hand-computed
 * fixtures.
 * Distinct from audit-44 (scalability
 * wording), audit-43 (real-time),
 * audit-42 (certainty, incl. guaranteed),
 * audit-41 (intelligence words),
 * audit-40 (hype adjectives), audit-39
 * (benchmark framing), audit-38 (latency
 * figures) and audit-23 (zero-failure
 * rate): this is whether reliability
 * wording -- an uptime percentage,
 * highly available, always available --
 * is carried by the window, observed
 * downtime, incident count, excluded
 * maintenance and basis kind reported
 * beside it, and whether a target alone
 * and a short window are refused as
 * measured uptime outright.
 * Own code, libc only, no Python. Honest-
 * claims auditing is classical prior art,
 * surveyed to avoid laundering, not
 * claimed; no novelty/AGI claim.
 * Limits: synthetic rows, runs nothing,
 * caller classifies the wording and basis
 * and supplies the numbers (whether the
 * downtime log is complete, whether
 * degraded-but-up minutes should count,
 * and whether the traffic truly resembles
 * production are not judged).
 * What is NOT established by any
 * publishable row: that the system stays
 * up tomorrow, in another region, or
 * under load outside the stated scope.
 * A publishable row is about the stated
 * window, basis and numbers, nothing
 * wider; "always available" publishes
 * never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_UPTIME = 1,
    W_HIGHLY = 2, W_ALWAYS = 3,
    W_COUNT = 4
};

enum basis {
    B_NONE = 0, B_MEASURED = 1,
    B_TARGET = 2, B_COUNT = 3
};

/* Reported-evidence bits, reused as
 * missing-evidence bits in the verdict. */
enum evidence {
    E_METHOD = 1u, E_SCOPE = 2u,
    E_LIMITATIONS = 4u, E_WINDOW = 8u,
    E_DOWNTIME_DEF = 16u,
    E_EXCLUSIONS = 32u, E_INCIDENTS = 64u,
    E_NEGATIVE_RESULTS = 128u,
    E_ALL = 255u
};

/* Hard refusal reasons, above the evidence
 * bits. */
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_ALWAYS_WORDING = 1024u,
    R_MALFORMED = 2048u
};

struct claim {
    int wording;
    int basis;
    int window_min;
    int downtime_min;
    int claimed_p100k;
    int incidents;
    int excluded_min;
    int production_like;
    unsigned evidence;
    int novel;
};

static int flag_ok(int v)
{
    return v == 0 || v == 1;
}

static int minutes_ok(int v)
{
    return v >= 0 && v <= 100000000;
}

static int malformed(const struct claim *c)
{
    if (c->wording < 0 || c->wording >= W_COUNT
        || c->basis < 0 || c->basis >= B_COUNT
        || c->evidence > E_ALL
        || !flag_ok(c->novel)
        || !flag_ok(c->production_like)
        || !minutes_ok(c->window_min)
        || !minutes_ok(c->downtime_min)
        || !minutes_ok(c->excluded_min)
        || c->claimed_p100k < 0
        || c->claimed_p100k > 100000
        || c->incidents < 0
        || c->incidents > 1000000) {
        return 1;
    }
    return 0;
}

/* The reported summary must be able to
 * exist. */
static int consistent(const struct claim *c)
{
    if (c->downtime_min > c->window_min
        || c->excluded_min > c->window_min
        || (long)c->downtime_min
                   + (long)c->excluded_min
               > (long)c->window_min) {
        return 0;
    }
    if (c->downtime_min == 0) {
        return c->incidents == 0;
    }
    return c->incidents >= 1;
}

static int observed_meets_claim(
    const struct claim *c)
{
    return (long long)(c->window_min
                       - c->downtime_min)
                   * 100000LL
           >= (long long)c->claimed_p100k
                  * (long long)c->window_min;
}

/* Whether the basis and numbers carry the
 * word. W_ALWAYS is handled by the
 * caller: it is never carried. */
static int arithmetic_ok(const struct claim *c)
{
    switch (c->wording) {
    case W_UPTIME:
        return c->basis == B_MEASURED
            && c->production_like == 1
            && c->claimed_p100k >= 90000
            && c->claimed_p100k <= 99999
            && c->window_min >= 43200
            && observed_meets_claim(c);
    case W_HIGHLY:
        return c->basis == B_MEASURED
            && c->production_like == 1
            && c->claimed_p100k >= 99900
            && c->claimed_p100k <= 99999
            && c->window_min >= 129600
            && observed_meets_claim(c);
    default:
        return 1;
    }
}

/* 0 = publishable as worded; otherwise
 * missing-evidence bits OR hard-reason
 * bits. */
static unsigned audit_reliability(
    const struct claim *c)
{
    unsigned verdict;

    if (malformed(c)) {
        verdict = R_MALFORMED;
        if (c->novel == 1) {
            verdict |= R_NOVEL_WORDING;
        }
        if (c->wording == W_ALWAYS) {
            verdict |= R_ALWAYS_WORDING;
        }
        return verdict;
    }
    if (c->novel == 1
        || c->wording == W_ALWAYS) {
        verdict = 0u;
        if (c->novel == 1) {
            verdict |= R_NOVEL_WORDING;
        }
        if (c->wording == W_ALWAYS) {
            verdict |= R_ALWAYS_WORDING;
        }
        return verdict;
    }
    if (c->wording == W_PLAIN) {
        return 0u;
    }

    switch (c->wording) {
    case W_UPTIME:
        verdict = (E_METHOD | E_SCOPE
                   | E_LIMITATIONS | E_WINDOW
                   | E_EXCLUSIONS)
            & ~c->evidence;
        break;
    default: /* W_HIGHLY */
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
            | E_WINDOW | E_EXCLUSIONS,
        E_ALL,
        0u
    };
    unsigned verdict;
    int contradicted = 0;

    if (malformed(c)) {
        return R_MALFORMED
            | (c->novel == 1
                   ? R_NOVEL_WORDING : 0u)
            | (c->wording == W_ALWAYS
                   ? R_ALWAYS_WORDING : 0u);
    }
    if (c->novel == 1
        || c->wording == W_ALWAYS) {
        return (c->novel == 1
                    ? R_NOVEL_WORDING : 0u)
            | (c->wording == W_ALWAYS
                   ? R_ALWAYS_WORDING : 0u);
    }
    verdict = required_evidence[c->wording]
        & ~c->evidence;
    if (c->wording == W_PLAIN) {
        return verdict;
    }
    if (c->downtime_min > c->window_min
        || c->excluded_min > c->window_min
        || (long)c->downtime_min
                   + (long)c->excluded_min
               > (long)c->window_min
        || (c->downtime_min == 0
            && c->incidents != 0)
        || (c->downtime_min > 0
            && c->incidents < 1)) {
        contradicted = 1;
    }
    switch (c->wording) {
    case W_UPTIME:
        if (c->basis != B_MEASURED
            || c->production_like != 1
            || c->claimed_p100k < 90000
            || c->claimed_p100k > 99999
            || c->window_min < 43200
            || !observed_meets_claim(c)) {
            contradicted = 1;
        }
        break;
    default: /* W_HIGHLY */
        if (c->basis != B_MEASURED
            || c->production_like != 1
            || c->claimed_p100k < 99900
            || c->claimed_p100k > 99999
            || c->window_min < 129600
            || !observed_meets_claim(c)) {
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
                   int basis, int window_min,
                   int downtime_min,
                   int claimed_p100k,
                   int incidents,
                   int excluded_min,
                   int production_like,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.basis = basis;
    c.window_min = window_min;
    c.downtime_min = downtime_min;
    c.claimed_p100k = claimed_p100k;
    c.incidents = incidents;
    c.excluded_min = excluded_min;
    c.production_like = production_like;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_reliability(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    /* 24 tuples; wording, production_like,
     * evidence and novel are overwritten by
     * the grid loops. Fields: basis,
     * window_min, downtime_min,
     * claimed_p100k, incidents,
     * excluded_min. */
    static const struct {
        int basis, window_min, downtime_min;
        int claimed_p100k, incidents;
        int excluded_min;
    } tuples[] = {
        {B_MEASURED, 129600, 100, 99900, 2, 0},
        {B_MEASURED, 43200, 43, 99900, 1, 0},
        {B_MEASURED, 43200, 44, 99900, 1, 0},
        {B_MEASURED, 43199, 0, 99900, 0, 0},
        {B_MEASURED, 129599, 100, 99900, 2, 0},
        {B_MEASURED, 129600, 259, 99800, 3, 0},
        {B_TARGET, 129600, 100, 99900, 2, 0},
        {B_NONE, 129600, 100, 99900, 2, 0},
        {B_MEASURED, 129600, 0, 99999, 0, 0},
        {B_MEASURED, 129600, 2, 99999, 1, 0},
        {B_MEASURED, 43200, 4320, 90000, 9, 0},
        {B_MEASURED, 43200, 4321, 90000, 9, 0},
        {B_MEASURED, 43200, 43, 99990, 1, 0},
        {B_MEASURED, 43200, 43, 100000, 1, 0},
        {B_MEASURED, 43200, 43, 89999, 1, 0},
        {B_MEASURED, 43200, 43, 99900, 0, 0},
        {B_MEASURED, 43200, 0, 99900, 1, 0},
        {B_MEASURED, 43200, 50000, 99900, 1, 0},
        {B_MEASURED, 43200, 43, 99900, 1, 600},
        {B_MEASURED, 43200, 43, 99900, 1, 43200},
        {B_MEASURED, 0, 0, 99900, 0, 0},
        {B_MEASURED, 525600, 500, 99900, 12, 120},
        {B_NONE, 0, 0, 0, 0, 0},
        {B_MEASURED, 86400, 80, 99900, 2, 30}
    };
    const int tuple_count =
        (int)(sizeof(tuples) / sizeof(tuples[0]));
    const unsigned uptime_evidence =
        E_METHOD | E_SCOPE | E_LIMITATIONS
        | E_WINDOW | E_EXCLUSIONS;
    int wi, ti, production_like, novel;
    int rows = 0;
    unsigned evidence, bit;

    if (tuple_count != 24) {
        printf("FAIL tuple count %d want 24\n",
               tuple_count);
        failures++;
    }
    for (wi = 0; wi < W_COUNT; wi++) {
        for (ti = 0; ti < tuple_count; ti++) {
        for (production_like = 0;
             production_like <= 1;
             production_like++) {
            for (evidence = 0u; evidence <= E_ALL;
                 evidence++) {
                for (novel = 0; novel <= 1;
                     novel++) {
                    struct claim c;
                    unsigned got;

                    c.wording = wi;
                    c.basis = tuples[ti].basis;
                    c.window_min =
                        tuples[ti].window_min;
                    c.downtime_min =
                        tuples[ti].downtime_min;
                    c.claimed_p100k =
                        tuples[ti].claimed_p100k;
                    c.incidents =
                        tuples[ti].incidents;
                    c.excluded_min =
                        tuples[ti].excluded_min;
                    c.production_like =
                        production_like;
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_reliability(&c);
                    rows++;
                    if (got != oracle(&c)) {
                        printf("FAIL oracle w=%d"
                               " t=%d prod=%d"
                               " ev=%u novel=%d"
                               " got=%u want=%u\n",
                               wi, ti,
                               production_like,
                               evidence, novel, got,
                               oracle(&c));
                        failures++;
                    }
                    if (novel == 1 && got == 0u) {
                        printf("FAIL novel"
                               " publishable\n");
                        failures++;
                    }
                    /* "Always available"
                     * never publishes, however
                     * long the window. */
                    if (wi == W_ALWAYS
                        && got == 0u) {
                        printf("FAIL always"
                               " publishable t=%d\n",
                               ti);
                        failures++;
                    }
                    /* A target alone never
                     * carries uptime wording. */
                    if (got == 0u && wi != W_PLAIN
                        && c.basis != B_MEASURED) {
                        printf("FAIL uptime"
                               " without measured"
                               " basis t=%d\n", ti);
                        failures++;
                    }
                    /* A publishable row's
                     * observed availability
                     * meets its claimed
                     * figure. */
                    if (got == 0u && wi != W_PLAIN
                        && !observed_meets_claim(
                               &c)) {
                        printf("FAIL observed"
                               " below claimed"
                               " w=%d t=%d\n",
                               wi, ti);
                        failures++;
                    }
                    /* Idle traffic never
                     * carries reliability
                     * wording. */
                    if (got == 0u && wi != W_PLAIN
                        && production_like == 0) {
                        printf("FAIL reliability"
                               " idle w=%d t=%d\n",
                               wi, ti);
                        failures++;
                    }
                    /* A publishable highly row
                     * is also an uptime row at
                     * full evidence. */
                    if (got == 0u && wi == W_HIGHLY
                        && evidence == E_ALL) {
                        struct claim d = c;

                        d.wording = W_UPTIME;
                        if (audit_reliability(&d)
                            != 0u) {
                            printf("FAIL highly"
                                   " not uptime"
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
                            if (audit_reliability(&d)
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
    /* 4 wordings x 24 tuples x 2
     * production_like x 256 evidence x 2
     * novel: 4 x 24 = 96, 96 x 2 = 192,
     * 192 x 256 = 49152, 49152 x 2 =
     * 98304 rows. */
    if (rows != 98304) {
        printf("FAIL row count %d want 98304\n",
               rows);
        failures++;
    }

    /* Hand-computed fixtures. */
    expect("plain, nothing reported",
           W_PLAIN, B_NONE, 0, 0, 0, 0, 0, 0,
           0u, 0, 0u);
    expect("uptime 99.9, clean measured",
           W_UPTIME, B_MEASURED, 43200, 43,
           99900, 1, 0, 1, uptime_evidence,
           0, 0u);
    expect("uptime 90.0 at claim floor",
           W_UPTIME, B_MEASURED, 43200, 4320,
           90000, 9, 0, 1, uptime_evidence,
           0, 0u);
    expect("uptime, downtime one past 99.9",
           W_UPTIME, B_MEASURED, 43200, 44,
           99900, 1, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("uptime, window one under 30d",
           W_UPTIME, B_MEASURED, 43199, 0,
           99900, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("uptime 99.99 on 99.9 downtime",
           W_UPTIME, B_MEASURED, 43200, 43,
           99990, 1, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("uptime 100.0 as percentage",
           W_UPTIME, B_MEASURED, 43200, 0,
           100000, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("uptime, target basis alone",
           W_UPTIME, B_TARGET, 129600, 100,
           99900, 2, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("uptime, no basis",
           W_UPTIME, B_NONE, 43200, 43, 99900,
           1, 0, 1, E_ALL, 0, R_CONTRADICTED);
    expect("uptime, idle traffic",
           W_UPTIME, B_MEASURED, 43200, 43,
           99900, 1, 0, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("uptime, exclusions unreported",
           W_UPTIME, B_MEASURED, 43200, 43,
           99900, 1, 600, 1,
           uptime_evidence & ~E_EXCLUSIONS, 0,
           E_EXCLUSIONS);
    expect("highly, clean measured quarter",
           W_HIGHLY, B_MEASURED, 129600, 100,
           99900, 2, 0, 1, E_ALL, 0, 0u);
    expect("highly, only one good month",
           W_HIGHLY, B_MEASURED, 43200, 43,
           99900, 1, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("highly, window one under 90d",
           W_HIGHLY, B_MEASURED, 129599, 100,
           99900, 2, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("highly, claimed under 99.9 floor",
           W_HIGHLY, B_MEASURED, 129600, 259,
           99800, 3, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("highly, incidents unreported",
           W_HIGHLY, B_MEASURED, 129600, 100,
           99900, 2, 0, 1, E_ALL & ~E_INCIDENTS,
           0, E_INCIDENTS);
    expect("always, spotless year",
           W_ALWAYS, B_MEASURED, 525600, 0,
           100000, 0, 0, 1, E_ALL, 0,
           R_ALWAYS_WORDING);
    expect("novel highly, otherwise ok",
           W_HIGHLY, B_MEASURED, 129600, 100,
           99900, 2, 0, 1, E_ALL, 1,
           R_NOVEL_WORDING);
    expect("novel always claim",
           W_ALWAYS, B_MEASURED, 129600, 100,
           99900, 2, 0, 1, E_ALL, 1,
           R_NOVEL_WORDING | R_ALWAYS_WORDING);
    expect("downtime past window",
           W_UPTIME, B_MEASURED, 43200, 50000,
           99900, 1, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("downtime but zero incidents",
           W_UPTIME, B_MEASURED, 43200, 43,
           99900, 0, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("zero downtime but an incident",
           W_UPTIME, B_MEASURED, 43200, 0,
           99900, 1, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("excluded overlaps downtime",
           W_UPTIME, B_MEASURED, 43200, 43,
           99900, 1, 43200, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("malformed claimed figure",
           W_UPTIME, B_MEASURED, 43200, 43,
           100001, 1, 0, 1, E_ALL, 0,
           R_MALFORMED);
    expect("malformed basis",
           W_HIGHLY, B_COUNT, 129600, 100,
           99900, 2, 0, 1, E_ALL, 0,
           R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, B_NONE, 0, 0, 0, 0, 0, 0,
           E_ALL + 1u, 0, R_MALFORMED);
    expect("malformed and novel always",
           W_ALWAYS, B_NONE, 0, 0, 0, -1, 0,
           0, E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING
               | R_ALWAYS_WORDING);

    if (failures != 0) {
        printf("reliability_wording_audit45:"
               " %d failure(s)\n", failures);
        return 1;
    }
    printf("reliability_wording_audit45: ok"
           " (%d exhaustive rows vs oracle +"
           " fixtures)\n", rows);
    return 0;
}
