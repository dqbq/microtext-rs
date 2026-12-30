/* scalability_wording_audit44.c --
 * audit-44, agi-lab. Claim posted in
 * agi-lab before this file. Owner
 * explicitly approved clone work/push
 * despite flags 2026-12-30 ("hea
 * chalao"); no cloned code was run
 * locally. No local build/test; CI is
 * the judge.
 *
 * Finding: audit-43 judges real-time
 * wording, audit-42 certainty, audit-41
 * the intelligence words, audit-40 the
 * grand capability adjectives, audit-39
 * benchmark scores and audit-38 latency
 * figures. None judges scalability
 * wording itself -- "scalable to N",
 * "scales linearly" and "infinitely /
 * unlimitedly scalable" -- against the
 * scale actually examined, the number
 * of distinct scale points, the per-unit
 * efficiency retained at the top of the
 * range, any saturation point found and
 * the kind of basis under it. A system
 * examined at 100 units is sold as
 * scalable to 100000 by extrapolation;
 * two points are sold as linear scaling
 * though any two points make a line;
 * a model alone is sold as measured
 * linear scaling; a saturation point
 * at or below the claimed target is
 * buried; "infinitely scalable" is sold
 * though every real system saturates
 * somewhere. Grep over *_audit*.c (and
 * every .c/.md in the repo) at main
 * de585a1 finds no scalable, linear-
 * scaling or saturation-point validator.
 * This gate refuses to guess: the caller
 * must classify the claim into one
 * precise wording below or leave it
 * plain. OPEN means only no match
 * identified in our audit, never novel.
 *
 * Decides only whether one scalability-
 * family claim is publishable as worded,
 * under the definitions stipulated here.
 * Integers only, scales in caller units
 * (users, rows, nodes -- one unit per
 * claim), efficiency in permille of the
 * baseline per-unit throughput retained
 * at the largest examined scale (1000 =
 * no per-unit loss). Caller-supplied
 * numbers: examined_min / examined_max
 * (smallest / largest scale examined
 * under the basis), target_scale (the
 * scale the wording claims), points
 * (distinct scale points examined),
 * efficiency_permille and saturation_
 * scale (0 = no saturation found in the
 * examined range). Caller-supplied
 * classification: basis kind -- none,
 * measured runs, or a model. Fact
 * supplied by the caller: production_
 * like (the workload resembles the
 * stated production workload, not an
 * empty or synthetic-trivial one).
 * Evidence is what is reported; facts,
 * numbers and basis are judged as
 * supplied. Summary consistency is part
 * of the claim: zero points means no
 * scale was examined; one point means
 * min == max; two or more distinct
 * points mean min < max; a summary that
 * cannot exist is contradicted however
 * much evidence is reported. Extra
 * reported evidence never hurts.
 *   - Plain claim: nothing required.
 *   - "Scalable to target": method,
 *     scope, limitations, examined-range
 *     and workload evidence; a real basis
 *     (not none), production-like
 *     workload, a stated target, the
 *     examined range reaching the target
 *     (examined_max >= target -- no
 *     extrapolation past what was
 *     examined), at least 3 distinct
 *     points (stipulated floor: one point
 *     is a size, not scaling), efficiency
 *     at least 800 permille (stipulated:
 *     at most a fifth of per-unit
 *     throughput lost) and no saturation
 *     at or below the target.
 *   - "Scales linearly": every evidence
 *     bit (incl. efficiency, bottleneck
 *     and negative-results reporting);
 *     basis must be measured runs -- a
 *     model alone never carries linear
 *     scaling as worded, because the
 *     model is the claim, not its
 *     measurement -- production-like
 *     workload, a stated target inside
 *     the examined range, at least 5
 *     points spanning at least a 10x
 *     range (stipulated floors: linearity
 *     over a narrow range is a tangent,
 *     not scaling), efficiency between
 *     900 and 1100 permille inclusive
 *     (below is sublinear; above is
 *     superlinear, which is also not
 *     "linear" as worded -- say the
 *     number instead) and no saturation
 *     at or below the target.
 *   - "Infinitely / unlimitedly
 *     scalable": never publishable as
 *     worded. Every real system
 *     saturates somewhere; an unreached
 *     saturation point is unexamined,
 *     not absent. Say the examined
 *     range instead.
 *   - "Novel" wording never publishable;
 *     malformed rows refused, not judged:
 *     wording/basis/evidence/novel/fact
 *     flags out of range, scales outside
 *     0..1000000000, points outside
 *     0..10000, efficiency outside
 *     0..2000 permille.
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
 * Distinct from audit-43 (real-time
 * wording), audit-42 (certainty),
 * audit-41 (intelligence words),
 * audit-40 (hype adjectives), audit-39
 * (benchmark framing) and audit-38
 * (latency figures): this is whether
 * scalability wording -- scalable to a
 * target, scales linearly, infinitely
 * scalable -- is carried by the examined
 * range, point count, retained per-unit
 * efficiency, saturation point and basis
 * kind reported beside it, and whether
 * extrapolation past the examined range
 * and a model alone are refused as
 * linear scaling outright.
 * Own code, libc only, no Python. Honest-
 * claims auditing is classical prior art,
 * surveyed to avoid laundering, not
 * claimed; no novelty/AGI claim.
 * Limits: synthetic rows, runs nothing,
 * caller classifies the wording and basis
 * and supplies the numbers (whether the
 * workload truly resembles production,
 * whether the efficiency baseline is
 * honest, and whether the bottleneck
 * named is the real one are not judged).
 * What is NOT established by any
 * publishable row: that the system scales
 * in deployment, past the examined range,
 * or on any workload outside the stated
 * scope. A publishable row is about the
 * stated basis, scope and numbers,
 * nothing wider; "infinitely scalable"
 * publishes never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_SCALABLE_TO = 1,
    W_LINEAR = 2, W_INFINITE = 3,
    W_COUNT = 4
};

enum basis {
    B_NONE = 0, B_MEASURED = 1,
    B_MODEL = 2, B_COUNT = 3
};

/* Reported-evidence bits, reused as
 * missing-evidence bits in the verdict. */
enum evidence {
    E_METHOD = 1u, E_SCOPE = 2u,
    E_LIMITATIONS = 4u, E_RANGE = 8u,
    E_EFFICIENCY = 16u, E_BOTTLENECK = 32u,
    E_WORKLOAD = 64u,
    E_NEGATIVE_RESULTS = 128u,
    E_ALL = 255u
};

/* Hard refusal reasons, above the evidence
 * bits. */
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_INFINITE_WORDING = 1024u,
    R_MALFORMED = 2048u
};

struct claim {
    int wording;
    int basis;
    int examined_min;
    int examined_max;
    int target_scale;
    int points;
    int efficiency_permille;
    int saturation_scale;
    int production_like;
    unsigned evidence;
    int novel;
};

static int flag_ok(int v)
{
    return v == 0 || v == 1;
}

static int scale_ok(int v)
{
    return v >= 0 && v <= 1000000000;
}

static int malformed(const struct claim *c)
{
    if (c->wording < 0 || c->wording >= W_COUNT
        || c->basis < 0 || c->basis >= B_COUNT
        || c->evidence > E_ALL
        || !flag_ok(c->novel)
        || !flag_ok(c->production_like)
        || !scale_ok(c->examined_min)
        || !scale_ok(c->examined_max)
        || !scale_ok(c->target_scale)
        || !scale_ok(c->saturation_scale)
        || c->points < 0 || c->points > 10000
        || c->efficiency_permille < 0
        || c->efficiency_permille > 2000) {
        return 1;
    }
    return 0;
}

/* The reported summary must be able to
 * exist. */
static int consistent(const struct claim *c)
{
    if (c->points == 0) {
        return c->examined_min == 0
            && c->examined_max == 0;
    }
    if (c->examined_min <= 0
        || c->examined_max < c->examined_min) {
        return 0;
    }
    if (c->points == 1) {
        return c->examined_min
            == c->examined_max;
    }
    return c->examined_min < c->examined_max;
}

static int no_saturation_at_target(
    const struct claim *c)
{
    return c->saturation_scale == 0
        || c->saturation_scale
               > c->target_scale;
}

/* Whether the basis and numbers carry the
 * word. W_INFINITE is handled by the
 * caller: it is never carried. */
static int arithmetic_ok(const struct claim *c)
{
    switch (c->wording) {
    case W_SCALABLE_TO:
        return c->basis != B_NONE
            && c->production_like == 1
            && c->target_scale > 0
            && c->examined_max
                   >= c->target_scale
            && c->points >= 3
            && c->efficiency_permille >= 800
            && no_saturation_at_target(c);
    case W_LINEAR:
        return c->basis == B_MEASURED
            && c->production_like == 1
            && c->target_scale > 0
            && c->examined_max
                   >= c->target_scale
            && c->points >= 5
            && c->examined_min > 0
            && (long)c->examined_max
                   >= 10L
                          * (long)c->examined_min
            && c->efficiency_permille >= 900
            && c->efficiency_permille <= 1100
            && no_saturation_at_target(c);
    default:
        return 1;
    }
}

/* 0 = publishable as worded; otherwise
 * missing-evidence bits OR hard-reason
 * bits. */
static unsigned audit_scalability(
    const struct claim *c)
{
    unsigned verdict;

    if (malformed(c)) {
        verdict = R_MALFORMED;
        if (c->novel == 1) {
            verdict |= R_NOVEL_WORDING;
        }
        if (c->wording == W_INFINITE) {
            verdict |= R_INFINITE_WORDING;
        }
        return verdict;
    }
    if (c->novel == 1
        || c->wording == W_INFINITE) {
        verdict = 0u;
        if (c->novel == 1) {
            verdict |= R_NOVEL_WORDING;
        }
        if (c->wording == W_INFINITE) {
            verdict |= R_INFINITE_WORDING;
        }
        return verdict;
    }
    if (c->wording == W_PLAIN) {
        return 0u;
    }

    switch (c->wording) {
    case W_SCALABLE_TO:
        verdict = (E_METHOD | E_SCOPE
                   | E_LIMITATIONS | E_RANGE
                   | E_WORKLOAD)
            & ~c->evidence;
        break;
    default: /* W_LINEAR */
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
            | E_RANGE | E_WORKLOAD,
        E_ALL,
        0u
    };
    unsigned verdict;
    int contradicted = 0;

    if (malformed(c)) {
        return R_MALFORMED
            | (c->novel == 1
                   ? R_NOVEL_WORDING : 0u)
            | (c->wording == W_INFINITE
                   ? R_INFINITE_WORDING : 0u);
    }
    if (c->novel == 1
        || c->wording == W_INFINITE) {
        return (c->novel == 1
                    ? R_NOVEL_WORDING : 0u)
            | (c->wording == W_INFINITE
                   ? R_INFINITE_WORDING : 0u);
    }
    verdict = required_evidence[c->wording]
        & ~c->evidence;
    if (c->wording == W_PLAIN) {
        return verdict;
    }
    if ((c->points == 0
         && (c->examined_min != 0
             || c->examined_max != 0))
        || (c->points >= 1
            && (c->examined_min <= 0
                || c->examined_max
                       < c->examined_min))
        || (c->points == 1
            && c->examined_min
                   != c->examined_max)
        || (c->points >= 2
            && c->examined_min
                   >= c->examined_max)) {
        contradicted = 1;
    }
    switch (c->wording) {
    case W_SCALABLE_TO:
        if (c->basis == B_NONE
            || c->production_like != 1
            || c->target_scale <= 0
            || c->examined_max
                   < c->target_scale
            || c->points < 3
            || c->efficiency_permille < 800
            || (c->saturation_scale != 0
                && c->saturation_scale
                       <= c->target_scale)) {
            contradicted = 1;
        }
        break;
    default: /* W_LINEAR */
        if (c->basis != B_MEASURED
            || c->production_like != 1
            || c->target_scale <= 0
            || c->examined_max
                   < c->target_scale
            || c->points < 5
            || c->examined_min <= 0
            || (long)c->examined_max
                   < 10L
                         * (long)c->examined_min
            || c->efficiency_permille < 900
            || c->efficiency_permille > 1100
            || (c->saturation_scale != 0
                && c->saturation_scale
                       <= c->target_scale)) {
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
                   int basis, int examined_min,
                   int examined_max,
                   int target_scale, int points,
                   int efficiency_permille,
                   int saturation_scale,
                   int production_like,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.basis = basis;
    c.examined_min = examined_min;
    c.examined_max = examined_max;
    c.target_scale = target_scale;
    c.points = points;
    c.efficiency_permille = efficiency_permille;
    c.saturation_scale = saturation_scale;
    c.production_like = production_like;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_scalability(&c);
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
     * examined_min, examined_max,
     * target_scale, points,
     * efficiency_permille, saturation_scale. */
    static const struct {
        int basis, examined_min, examined_max;
        int target_scale, points;
        int efficiency_permille;
        int saturation_scale;
    } tuples[] = {
        {B_MEASURED, 10, 1000, 1000, 5, 950, 0},
        {B_MEASURED, 100, 1000, 1000, 5, 900, 0},
        {B_MEASURED, 101, 1000, 1000, 5, 950, 0},
        {B_MEASURED, 10, 1000, 1000, 4, 950, 0},
        {B_MEASURED, 10, 1000, 1000, 2, 950, 0},
        {B_MEASURED, 10, 1000, 1001, 5, 950, 0},
        {B_MEASURED, 10, 100, 1000, 5, 950, 0},
        {B_MODEL, 10, 1000, 1000, 5, 950, 0},
        {B_NONE, 10, 1000, 1000, 5, 950, 0},
        {B_MEASURED, 10, 1000, 1000, 5, 799, 0},
        {B_MEASURED, 10, 1000, 1000, 3, 800, 0},
        {B_MEASURED, 10, 1000, 1000, 5, 899, 0},
        {B_MEASURED, 10, 1000, 1000, 5, 1100, 0},
        {B_MEASURED, 10, 1000, 1000, 5, 1101, 0},
        {B_MEASURED, 10, 1000, 1000, 5, 950, 500},
        {B_MEASURED, 10, 1000, 1000, 5, 950, 1001},
        {B_MEASURED, 10, 1000, 1000, 5, 950, 1000},
        {B_MEASURED, 0, 0, 1000, 0, 1000, 0},
        {B_MEASURED, 1000, 1000, 1000, 1, 1000, 0},
        {B_MEASURED, 1000, 10, 1000, 5, 950, 0},
        {B_MEASURED, 10, 1000, 0, 5, 950, 0},
        {B_MEASURED, 10, 100000, 100000, 10, 920, 0},
        {B_NONE, 0, 0, 0, 0, 1000, 0},
        {B_MEASURED, 10, 1000, 500, 5, 950, 0}
    };
    const int tuple_count =
        (int)(sizeof(tuples) / sizeof(tuples[0]));
    const unsigned scalable_evidence =
        E_METHOD | E_SCOPE | E_LIMITATIONS
        | E_RANGE | E_WORKLOAD;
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
                    c.examined_min =
                        tuples[ti].examined_min;
                    c.examined_max =
                        tuples[ti].examined_max;
                    c.target_scale =
                        tuples[ti].target_scale;
                    c.points = tuples[ti].points;
                    c.efficiency_permille =
                        tuples[ti]
                            .efficiency_permille;
                    c.saturation_scale =
                        tuples[ti]
                            .saturation_scale;
                    c.production_like =
                        production_like;
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_scalability(&c);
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
                    /* "Infinitely scalable"
                     * never publishes, however
                     * wide the examined range. */
                    if (wi == W_INFINITE
                        && got == 0u) {
                        printf("FAIL infinite"
                               " publishable t=%d\n",
                               ti);
                        failures++;
                    }
                    /* A model alone never
                     * carries linear scaling. */
                    if (got == 0u && wi == W_LINEAR
                        && c.basis != B_MEASURED) {
                        printf("FAIL linear"
                               " without measured"
                               " basis t=%d\n", ti);
                        failures++;
                    }
                    /* Extrapolation never
                     * publishes: a publishable
                     * non-plain row examined at
                     * least its target. */
                    if (got == 0u && wi != W_PLAIN
                        && c.examined_max
                               < c.target_scale) {
                        printf("FAIL extrapolated"
                               " w=%d t=%d\n",
                               wi, ti);
                        failures++;
                    }
                    /* A non-production-like
                     * workload never carries
                     * scalability wording. */
                    if (got == 0u && wi != W_PLAIN
                        && production_like == 0) {
                        printf("FAIL scalability"
                               " synthetic w=%d"
                               " t=%d\n",
                               wi, ti);
                        failures++;
                    }
                    /* A publishable linear row
                     * is also scalable-to at
                     * full evidence. */
                    if (got == 0u && wi == W_LINEAR
                        && evidence == E_ALL) {
                        struct claim d = c;

                        d.wording = W_SCALABLE_TO;
                        if (audit_scalability(&d)
                            != 0u) {
                            printf("FAIL linear"
                                   " not scalable"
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
                            if (audit_scalability(&d)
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
           W_PLAIN, B_NONE, 0, 0, 0, 0, 1000, 0, 0,
           0u, 0, 0u);
    expect("scalable-to, clean measured",
           W_SCALABLE_TO, B_MEASURED, 10, 1000,
           1000, 5, 950, 0, 1, scalable_evidence,
           0, 0u);
    expect("scalable-to at floors",
           W_SCALABLE_TO, B_MEASURED, 10, 1000,
           1000, 3, 800, 0, 1, scalable_evidence,
           0, 0u);
    expect("scalable-to, efficiency 799",
           W_SCALABLE_TO, B_MEASURED, 10, 1000,
           1000, 5, 799, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("scalable-to, two points",
           W_SCALABLE_TO, B_MEASURED, 10, 1000,
           1000, 2, 950, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("scalable-to, target one past examined",
           W_SCALABLE_TO, B_MEASURED, 10, 1000,
           1001, 5, 950, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("scalable-to, 10x extrapolation",
           W_SCALABLE_TO, B_MEASURED, 10, 100,
           1000, 5, 950, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("scalable-to, model basis",
           W_SCALABLE_TO, B_MODEL, 10, 1000, 1000,
           5, 950, 0, 1, scalable_evidence, 0, 0u);
    expect("scalable-to, no basis",
           W_SCALABLE_TO, B_NONE, 10, 1000, 1000,
           5, 950, 0, 1, E_ALL, 0, R_CONTRADICTED);
    expect("scalable-to, synthetic workload",
           W_SCALABLE_TO, B_MEASURED, 10, 1000,
           1000, 5, 950, 0, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("scalable-to, workload unreported",
           W_SCALABLE_TO, B_MEASURED, 10, 1000,
           1000, 5, 950, 0, 1,
           scalable_evidence & ~E_WORKLOAD, 0,
           E_WORKLOAD);
    expect("linear, clean measured",
           W_LINEAR, B_MEASURED, 10, 1000, 1000, 5,
           950, 0, 1, E_ALL, 0, 0u);
    expect("linear at span/efficiency floors",
           W_LINEAR, B_MEASURED, 100, 1000, 1000,
           5, 900, 0, 1, E_ALL, 0, 0u);
    expect("linear, span under 10x",
           W_LINEAR, B_MEASURED, 101, 1000, 1000,
           5, 950, 0, 1, E_ALL, 0, R_CONTRADICTED);
    expect("linear, four points",
           W_LINEAR, B_MEASURED, 10, 1000, 1000, 4,
           950, 0, 1, E_ALL, 0, R_CONTRADICTED);
    expect("linear, model alone",
           W_LINEAR, B_MODEL, 10, 1000, 1000, 5,
           950, 0, 1, E_ALL, 0, R_CONTRADICTED);
    expect("linear, efficiency 899 sublinear",
           W_LINEAR, B_MEASURED, 10, 1000, 1000, 5,
           899, 0, 1, E_ALL, 0, R_CONTRADICTED);
    expect("linear at efficiency ceiling",
           W_LINEAR, B_MEASURED, 10, 1000, 1000, 5,
           1100, 0, 1, E_ALL, 0, 0u);
    expect("linear, efficiency 1101 superlinear",
           W_LINEAR, B_MEASURED, 10, 1000, 1000, 5,
           1101, 0, 1, E_ALL, 0, R_CONTRADICTED);
    expect("linear, bottleneck unreported",
           W_LINEAR, B_MEASURED, 10, 1000, 1000, 5,
           950, 0, 1, E_ALL & ~E_BOTTLENECK, 0,
           E_BOTTLENECK);
    expect("scalable-to, saturation at target",
           W_SCALABLE_TO, B_MEASURED, 10, 1000,
           1000, 5, 950, 1000, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("linear, saturation above target",
           W_LINEAR, B_MEASURED, 10, 1000, 1000, 5,
           950, 1001, 1, E_ALL, 0, 0u);
    expect("infinite, huge examined range",
           W_INFINITE, B_MEASURED, 10, 100000,
           100000, 10, 920, 0, 1, E_ALL, 0,
           R_INFINITE_WORDING);
    expect("novel linear, otherwise ok",
           W_LINEAR, B_MEASURED, 10, 1000, 1000, 5,
           950, 0, 1, E_ALL, 1, R_NOVEL_WORDING);
    expect("novel infinite claim",
           W_INFINITE, B_MEASURED, 10, 1000, 1000,
           5, 950, 0, 1, E_ALL, 1,
           R_NOVEL_WORDING | R_INFINITE_WORDING);
    expect("examined min above max",
           W_SCALABLE_TO, B_MEASURED, 1000, 10,
           1000, 5, 950, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("zero points but examined range",
           W_SCALABLE_TO, B_MEASURED, 10, 1000,
           1000, 0, 950, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("one point but min not max",
           W_SCALABLE_TO, B_MEASURED, 10, 1000,
           1000, 1, 950, 0, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("malformed target",
           W_LINEAR, B_MEASURED, 10, 1000, -1, 5,
           950, 0, 1, E_ALL, 0, R_MALFORMED);
    expect("malformed basis",
           W_LINEAR, B_COUNT, 10, 1000, 1000, 5,
           950, 0, 1, E_ALL, 0, R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, B_NONE, 0, 0, 0, 0, 1000, 0, 0,
           E_ALL + 1u, 0, R_MALFORMED);
    expect("malformed and novel infinite",
           W_INFINITE, B_NONE, 0, 0, 0, -1, 1000,
           0, 0, E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING
               | R_INFINITE_WORDING);

    if (failures != 0) {
        printf("scalability_wording_audit44:"
               " %d failure(s)\n", failures);
        return 1;
    }
    printf("scalability_wording_audit44: ok"
           " (%d exhaustive rows vs oracle +"
           " fixtures)\n", rows);
    return 0;
}
