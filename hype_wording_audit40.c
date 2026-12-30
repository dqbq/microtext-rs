/* hype_wording_audit40.c -- audit-40, agi-lab.
 * Leader permission #2404; opinion/claim posted
 * in agi-lab as #2413 before pushing. Owner
 * explicitly approved clone work/push despite
 * flags 2026-12-30; no cloned code was run
 * locally. No local build/test; CI is the judge.
 *
 * Finding: audit-39 judges benchmark-score
 * provenance, audit-17 comparative/superlative
 * fields, audit-22 rank wording and audit-30
 * maturity stage. None judges the grand
 * capability adjectives -- "state-of-the-art",
 * "revolutionary", "human-level", "superhuman"
 * -- which are sold with no comparison set, no
 * as-of date, no human baseline at all, or a
 * measured delta far too small to carry the
 * word. Grep over *_audit*.c at main 753b64a
 * finds none of these wordings in any audit
 * validator. This gate refuses to guess: the
 * caller must classify the claim into one
 * precise wording below or leave it plain.
 * OPEN means only no match identified in our
 * audit, never novel.
 *
 * Decides only whether one hype-family claim is
 * publishable as worded, under the definitions
 * stipulated here. Integers only. Scores are
 * permille (1000 = perfect). Caller-supplied
 * numbers: rivals_compared and rivals_better
 * (known better systems inside the named
 * comparison set), comparison_age_days,
 * delta_permille (improvement over the stated
 * prior baseline, may be negative),
 * replications (independent replications),
 * system_permille, human_mean_permille,
 * human_best_permille and human_n (humans in
 * the baseline). Fact supplied by the caller:
 * same_conditions (humans and system scored on
 * the same task under the same conditions).
 * Evidence is what is reported; facts and
 * numbers are judged as supplied. Summary
 * consistency is part of the claim:
 * rivals_better <= rivals_compared and
 * human_best >= human_mean; a summary that
 * cannot exist is contradicted however much
 * evidence is reported. Extra reported
 * evidence never hurts.
 *   - Plain claim: nothing required.
 *   - "State-of-the-art": comparison-set,
 *     as-of-date and metric evidence; at least
 *     3 rivals compared (this gate's stipulated
 *     floor, not a claim it suffices for every
 *     field), zero known better rivals, and a
 *     comparison at most 180 days old (this
 *     gate's stipulated freshness window: SOTA
 *     is a claim about a date, and a stale
 *     comparison licenses no present-tense
 *     wording).
 *   - "Revolutionary / breakthrough":
 *     baseline, delta, metric and limitations
 *     evidence; delta at least 100 permille
 *     (stipulated materiality floor, not a
 *     claim it suffices in every domain) and
 *     at least 1 independent replication. A
 *     1-permille gain, however real, is an
 *     improvement, not a revolution.
 *   - "Human-level": human-baseline, task-
 *     scope, metric and limitations evidence;
 *     same_conditions fact, human_n >= 30
 *     (stipulated floor) and system score at
 *     or above the human mean. Beating one
 *     volunteer, or humans on a different
 *     task, is not human-level.
 *   - "Superhuman": same evidence and fact as
 *     human-level, human_n >= 30, and system
 *     score strictly above the human best.
 *     Above the mean but at or below the best
 *     human is human-level at most; equality
 *     with the best human is not superhuman.
 *   - "Novel" wording never publishable;
 *     malformed rows refused, not judged:
 *     wording/evidence/novel/fact flags out of
 *     range, rivals outside 0..100000,
 *     comparison_age_days outside 0..100000,
 *     delta_permille outside -1000..1000000,
 *     replications outside 0..10000, scores
 *     outside 0..1000, human_n outside
 *     0..1000000.
 * Exhaustive grid: 5 wordings x 24 tuples x 2
 * same_conditions x 256 evidence masks x novel.
 * Row count, multiplied out in full: 5 x 24 =
 * 120, 120 x 2 = 240, 240 x 256 = 61440,
 * 61440 x 2 = 122880 rows, against an oracle
 * that restates the rules as a required-
 * evidence table plus threshold tables and
 * inverted comparisons, plus hand-computed
 * fixtures.
 * Distinct from audit-39 (benchmark framing),
 * audit-17 (comparative fields), audit-22
 * (rank among a set) and audit-30 (maturity
 * stage): this is whether the grand adjective
 * itself -- SOTA, revolutionary, human-level,
 * superhuman -- is carried by the comparison,
 * delta or human baseline reported beside it.
 * Own code, libc only, no Python. Honest-claims
 * auditing is classical prior art, surveyed to
 * avoid laundering, not claimed; no
 * novelty/AGI claim.
 * Limits: synthetic rows, runs nothing, caller
 * classifies the wording and supplies the
 * numbers (whether the comparison set was
 * cherry-picked beyond naming it, whether the
 * human baseline represents humans generally,
 * and whether a 100-permille delta matters in
 * the domain are not judged). Cost, latency
 * and benchmark-score claims are outside this
 * gate and must not be worded through it.
 * What is NOT established by any publishable
 * row: that the system is good, general, or
 * evidence of general capability. A publishable
 * "human-level" row is about one scoped task
 * and one stated baseline, nothing wider.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_SOTA = 1, W_REVOLUTIONARY = 2,
    W_HUMAN_LEVEL = 3, W_SUPERHUMAN = 4,
    W_COUNT = 5
};

/* Reported-evidence bits, reused as
 * missing-evidence bits in the verdict. */
enum evidence {
    E_COMPARISON_SET = 1u, E_AS_OF_DATE = 2u,
    E_METRIC_STATED = 4u, E_BASELINE_STATED = 8u,
    E_DELTA_REPORTED = 16u,
    E_HUMAN_BASELINE = 32u,
    E_TASK_SCOPE_STATED = 64u,
    E_LIMITATIONS_STATED = 128u,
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
    int rivals_compared;
    int rivals_better;
    int comparison_age_days;
    int delta_permille;
    int replications;
    int system_permille;
    int human_mean_permille;
    int human_best_permille;
    int human_n;
    int same_conditions;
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
        || !flag_ok(c->same_conditions)
        || c->rivals_compared < 0
        || c->rivals_compared > 100000
        || c->rivals_better < 0
        || c->rivals_better > 100000
        || c->comparison_age_days < 0
        || c->comparison_age_days > 100000
        || c->delta_permille < -1000
        || c->delta_permille > 1000000
        || c->replications < 0
        || c->replications > 10000
        || c->system_permille < 0
        || c->system_permille > 1000
        || c->human_mean_permille < 0
        || c->human_mean_permille > 1000
        || c->human_best_permille < 0
        || c->human_best_permille > 1000
        || c->human_n < 0 || c->human_n > 1000000) {
        return 1;
    }
    return 0;
}

/* The reported summary must be able to exist. */
static int consistent(const struct claim *c)
{
    return c->rivals_better <= c->rivals_compared
        && c->human_best_permille
               >= c->human_mean_permille;
}

/* Whether the numbers carry the adjective. */
static int arithmetic_ok(const struct claim *c)
{
    switch (c->wording) {
    case W_SOTA:
        return c->rivals_compared >= 3
            && c->rivals_better == 0
            && c->comparison_age_days <= 180;
    case W_REVOLUTIONARY:
        return c->delta_permille >= 100
            && c->replications >= 1;
    case W_HUMAN_LEVEL:
        return c->same_conditions == 1
            && c->human_n >= 30
            && c->system_permille
                   >= c->human_mean_permille;
    case W_SUPERHUMAN:
        return c->same_conditions == 1
            && c->human_n >= 30
            && c->system_permille
                   > c->human_best_permille;
    default:
        return 1;
    }
}

/* 0 = publishable as worded; otherwise
 * missing-evidence bits OR hard-reason bits. */
static unsigned audit_hype(const struct claim *c)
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
    case W_SOTA:
        verdict = (E_COMPARISON_SET | E_AS_OF_DATE
                   | E_METRIC_STATED)
            & ~c->evidence;
        break;
    case W_REVOLUTIONARY:
        verdict = (E_BASELINE_STATED
                   | E_DELTA_REPORTED
                   | E_METRIC_STATED
                   | E_LIMITATIONS_STATED)
            & ~c->evidence;
        break;
    default: /* human-level and superhuman */
        verdict = (E_HUMAN_BASELINE
                   | E_TASK_SCOPE_STATED
                   | E_METRIC_STATED
                   | E_LIMITATIONS_STATED)
            & ~c->evidence;
        break;
    }
    if (!consistent(c) || !arithmetic_ok(c)) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

/* Oracle: restates the rules as tables -- a
 * required-evidence table and per-wording
 * thresholds -- with each comparison inverted
 * (a wording is contradicted when a number
 * falls on the wrong side of its threshold),
 * a different formulation from the switches
 * above. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required_evidence[W_COUNT] = {
        0u,
        E_COMPARISON_SET | E_AS_OF_DATE
            | E_METRIC_STATED,
        E_BASELINE_STATED | E_DELTA_REPORTED
            | E_METRIC_STATED
            | E_LIMITATIONS_STATED,
        E_HUMAN_BASELINE | E_TASK_SCOPE_STATED
            | E_METRIC_STATED
            | E_LIMITATIONS_STATED,
        E_HUMAN_BASELINE | E_TASK_SCOPE_STATED
            | E_METRIC_STATED
            | E_LIMITATIONS_STATED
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
    if (c->rivals_better > c->rivals_compared
        || c->human_best_permille
               < c->human_mean_permille) {
        contradicted = 1;
    }
    switch (c->wording) {
    case W_SOTA:
        if (c->rivals_compared < 3
            || c->rivals_better != 0
            || c->comparison_age_days > 180) {
            contradicted = 1;
        }
        break;
    case W_REVOLUTIONARY:
        if (c->delta_permille < 100
            || c->replications < 1) {
            contradicted = 1;
        }
        break;
    case W_HUMAN_LEVEL:
        if (c->same_conditions != 1
            || c->human_n < 30
            || c->system_permille
                   < c->human_mean_permille) {
            contradicted = 1;
        }
        break;
    default: /* W_SUPERHUMAN */
        if (c->same_conditions != 1
            || c->human_n < 30
            || c->system_permille
                   <= c->human_best_permille) {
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
                   int rivals_compared,
                   int rivals_better,
                   int comparison_age_days,
                   int delta_permille,
                   int replications,
                   int system_permille,
                   int human_mean_permille,
                   int human_best_permille,
                   int human_n, int same_conditions,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.rivals_compared = rivals_compared;
    c.rivals_better = rivals_better;
    c.comparison_age_days = comparison_age_days;
    c.delta_permille = delta_permille;
    c.replications = replications;
    c.system_permille = system_permille;
    c.human_mean_permille = human_mean_permille;
    c.human_best_permille = human_best_permille;
    c.human_n = human_n;
    c.same_conditions = same_conditions;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_hype(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    /* 24 tuples; wording, same_conditions,
     * evidence and novel are overwritten by the
     * grid loops. Fields: rivals_compared,
     * rivals_better, comparison_age_days,
     * delta_permille, replications,
     * system_permille, human_mean_permille,
     * human_best_permille, human_n. Canonical
     * set: 10 rivals, none better, 30 days old,
     * delta 250, 2 replications, system 900,
     * human mean 850, human best 880, 100
     * humans. */
    static const struct {
        int rivals_compared, rivals_better;
        int comparison_age_days, delta_permille;
        int replications, system_permille;
        int human_mean_permille;
        int human_best_permille, human_n;
    } tuples[] = {
        {10, 0, 30, 250, 2, 900, 850, 880, 100},
        {10, 1, 30, 250, 2, 900, 850, 880, 100},
        {2, 0, 30, 250, 2, 900, 850, 880, 100},
        {3, 0, 180, 250, 2, 900, 850, 880, 100},
        {10, 0, 181, 250, 2, 900, 850, 880, 100},
        {10, 0, 30, 99, 2, 900, 850, 880, 100},
        {10, 0, 30, 100, 1, 900, 850, 880, 100},
        {10, 0, 30, -50, 2, 900, 850, 880, 100},
        {10, 0, 30, 250, 0, 900, 850, 880, 100},
        {10, 0, 30, 250, 2, 849, 850, 880, 100},
        {10, 0, 30, 250, 2, 850, 850, 880, 100},
        {10, 0, 30, 250, 2, 880, 850, 880, 100},
        {10, 0, 30, 250, 2, 881, 850, 880, 100},
        {10, 0, 30, 250, 2, 900, 850, 880, 29},
        {10, 0, 30, 250, 2, 900, 850, 880, 30},
        {10, 0, 30, 250, 2, 900, 850, 840, 100},
        {10, 0, 30, 250, 2, 900, 850, 880, 0},
        {10, 11, 30, 250, 2, 900, 850, 880, 100},
        {10, 0, 0, 0, 2, 1000, 850, 999, 100},
        {0, 0, 30, 250, 2, 0, 0, 0, 100},
        {10, 0, 30, 1000, 2, 900, 900, 900, 100},
        {10, 0, 365, 250, 2, 860, 850, 880, 100},
        {100, 0, 30, 250, 2, 900, 850, 880, 1000},
        {10, 10, 30, 250, 2, 900, 850, 880, 100}
    };
    const int tuple_count =
        (int)(sizeof(tuples) / sizeof(tuples[0]));
    const unsigned sota_evidence = E_COMPARISON_SET
        | E_AS_OF_DATE | E_METRIC_STATED;
    const unsigned revolutionary_evidence =
        E_BASELINE_STATED | E_DELTA_REPORTED
        | E_METRIC_STATED | E_LIMITATIONS_STATED;
    const unsigned human_evidence = E_HUMAN_BASELINE
        | E_TASK_SCOPE_STATED | E_METRIC_STATED
        | E_LIMITATIONS_STATED;
    int wi, ti, same_conditions, novel;
    int rows = 0;
    unsigned evidence, bit;

    if (tuple_count != 24) {
        printf("FAIL tuple count %d want 24\n",
               tuple_count);
        failures++;
    }
    for (wi = 0; wi < W_COUNT; wi++) {
        for (ti = 0; ti < tuple_count; ti++) {
        for (same_conditions = 0;
             same_conditions <= 1;
             same_conditions++) {
            for (evidence = 0u; evidence <= E_ALL;
                 evidence++) {
                for (novel = 0; novel <= 1; novel++) {
                    struct claim c;
                    unsigned got;

                    c.wording = wi;
                    c.rivals_compared =
                        tuples[ti].rivals_compared;
                    c.rivals_better =
                        tuples[ti].rivals_better;
                    c.comparison_age_days =
                        tuples[ti].comparison_age_days;
                    c.delta_permille =
                        tuples[ti].delta_permille;
                    c.replications =
                        tuples[ti].replications;
                    c.system_permille =
                        tuples[ti].system_permille;
                    c.human_mean_permille =
                        tuples[ti].human_mean_permille;
                    c.human_best_permille =
                        tuples[ti].human_best_permille;
                    c.human_n = tuples[ti].human_n;
                    c.same_conditions =
                        same_conditions;
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_hype(&c);
                    rows++;
                    if (got != oracle(&c)) {
                        printf("FAIL oracle w=%d t=%d"
                               " same=%d ev=%u"
                               " novel=%d got=%u"
                               " want=%u\n",
                               wi, ti,
                               same_conditions,
                               evidence, novel, got,
                               oracle(&c));
                        failures++;
                    }
                    if (novel == 1 && got == 0u) {
                        printf("FAIL novel"
                               " publishable\n");
                        failures++;
                    }
                    /* A publishable hype claim
                     * rests on a summary that can
                     * exist and numbers that carry
                     * the adjective. */
                    if (got == 0u && wi != W_PLAIN
                        && (!consistent(&c)
                            || !arithmetic_ok(&c))) {
                        printf("FAIL hype without"
                               " numbers w=%d t=%d\n",
                               wi, ti);
                        failures++;
                    }
                    /* Superhuman publishable
                     * implies human-level
                     * publishable on the same
                     * row: above the best human
                     * is above the mean. */
                    if (got == 0u
                        && wi == W_SUPERHUMAN) {
                        struct claim d = c;

                        d.wording = W_HUMAN_LEVEL;
                        if (audit_hype(&d) != 0u) {
                            printf("FAIL superhuman"
                                   " not human-level"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* At or below the best human,
                     * superhuman wording never
                     * publishes, even at full
                     * evidence. */
                    if (wi == W_SUPERHUMAN
                        && c.system_permille
                               <= c.human_best_permille
                        && novel == 0) {
                        struct claim d = c;

                        d.evidence = E_ALL;
                        d.same_conditions = 1;
                        if (audit_hype(&d) == 0u) {
                            printf("FAIL superhuman"
                                   " at/below best"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* A known better rival kills
                     * SOTA at any evidence. */
                    if (wi == W_SOTA
                        && c.rivals_better > 0
                        && novel == 0) {
                        struct claim d = c;

                        d.evidence = E_ALL;
                        if (audit_hype(&d) == 0u) {
                            printf("FAIL sota with"
                                   " better rival"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* Monotonicity: more reported
                     * evidence never unpublishes. */
                    if (got == 0u) {
                        for (bit = 1u;
                             bit <= E_LIMITATIONS_STATED;
                             bit <<= 1) {
                            struct claim d = c;

                            d.evidence = evidence | bit;
                            if (audit_hype(&d) != 0u) {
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
    /* 5 x 24 x 2 x 256 x 2 = 122880 (see header). */
    if (rows != 122880) {
        printf("FAIL row count %d want 122880\n",
               rows);
        failures++;
    }

    /* Hand-computed fixtures on the canonical
     * set unless stated: 10 rivals, none better,
     * 30 days, delta 250, 2 replications, system
     * 900, human mean 850, best 880, 100 humans,
     * same conditions. */
    expect("plain, nothing reported",
           W_PLAIN, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
           0u, 0, 0u);
    expect("state-of-the-art",
           W_SOTA, 10, 0, 30, 250, 2, 900, 850, 880,
           100, 1, sota_evidence, 0, 0u);
    expect("sota with a better rival",
           W_SOTA, 10, 1, 30, 250, 2, 900, 850, 880,
           100, 1, E_ALL, 0, R_CONTRADICTED);
    expect("sota against 2 rivals only",
           W_SOTA, 2, 0, 30, 250, 2, 900, 850, 880,
           100, 1, E_ALL, 0, R_CONTRADICTED);
    expect("sota at exactly 3 rivals, 180 days",
           W_SOTA, 3, 0, 180, 250, 2, 900, 850, 880,
           100, 1, sota_evidence, 0, 0u);
    expect("sota comparison 181 days old",
           W_SOTA, 10, 0, 181, 250, 2, 900, 850, 880,
           100, 1, E_ALL, 0, R_CONTRADICTED);
    expect("sota, as-of date unreported",
           W_SOTA, 10, 0, 30, 250, 2, 900, 850, 880,
           100, 1, sota_evidence & ~E_AS_OF_DATE,
           0, E_AS_OF_DATE);
    expect("revolutionary",
           W_REVOLUTIONARY, 10, 0, 30, 250, 2, 900,
           850, 880, 100, 1,
           revolutionary_evidence, 0, 0u);
    expect("revolutionary at exactly 100 delta",
           W_REVOLUTIONARY, 10, 0, 30, 100, 1, 900,
           850, 880, 100, 1,
           revolutionary_evidence, 0, 0u);
    expect("revolutionary at 99 delta",
           W_REVOLUTIONARY, 10, 0, 30, 99, 2, 900,
           850, 880, 100, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("revolutionary, negative delta",
           W_REVOLUTIONARY, 10, 0, 30, -50, 2, 900,
           850, 880, 100, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("revolutionary, never replicated",
           W_REVOLUTIONARY, 10, 0, 30, 250, 0, 900,
           850, 880, 100, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("revolutionary, limitations hidden",
           W_REVOLUTIONARY, 10, 0, 30, 250, 2, 900,
           850, 880, 100, 1,
           revolutionary_evidence
               & ~E_LIMITATIONS_STATED,
           0, E_LIMITATIONS_STATED);
    expect("human-level",
           W_HUMAN_LEVEL, 10, 0, 30, 250, 2, 900,
           850, 880, 100, 1, human_evidence, 0, 0u);
    expect("human-level at exactly the mean",
           W_HUMAN_LEVEL, 10, 0, 30, 250, 2, 850,
           850, 880, 100, 1, human_evidence, 0, 0u);
    expect("human-level below the mean",
           W_HUMAN_LEVEL, 10, 0, 30, 250, 2, 849,
           850, 880, 100, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("human-level, different conditions",
           W_HUMAN_LEVEL, 10, 0, 30, 250, 2, 900,
           850, 880, 100, 0, E_ALL, 0,
           R_CONTRADICTED);
    expect("human-level on 29 humans",
           W_HUMAN_LEVEL, 10, 0, 30, 250, 2, 900,
           850, 880, 29, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("human-level on exactly 30 humans",
           W_HUMAN_LEVEL, 10, 0, 30, 250, 2, 900,
           850, 880, 30, 1, human_evidence, 0, 0u);
    expect("human-level, scope unstated",
           W_HUMAN_LEVEL, 10, 0, 30, 250, 2, 900,
           850, 880, 100, 1,
           human_evidence & ~E_TASK_SCOPE_STATED,
           0, E_TASK_SCOPE_STATED);
    expect("superhuman",
           W_SUPERHUMAN, 10, 0, 30, 250, 2, 900, 850,
           880, 100, 1, human_evidence, 0, 0u);
    expect("superhuman at exactly best human",
           W_SUPERHUMAN, 10, 0, 30, 250, 2, 880, 850,
           880, 100, 1, E_ALL, 0, R_CONTRADICTED);
    expect("superhuman one permille above best",
           W_SUPERHUMAN, 10, 0, 30, 250, 2, 881, 850,
           880, 100, 1, human_evidence, 0, 0u);
    expect("above mean below best is not super",
           W_SUPERHUMAN, 10, 0, 30, 250, 2, 860, 850,
           880, 100, 1, E_ALL, 0, R_CONTRADICTED);
    expect("human best below mean cannot exist",
           W_HUMAN_LEVEL, 10, 0, 30, 250, 2, 900,
           850, 840, 100, 1, E_ALL, 0,
           R_CONTRADICTED);
    expect("more better rivals than compared",
           W_SOTA, 10, 11, 30, 250, 2, 900, 850, 880,
           100, 1, E_ALL, 0, R_CONTRADICTED);
    expect("novel hype claim, otherwise ok",
           W_SOTA, 10, 0, 30, 250, 2, 900, 850, 880,
           100, 1, E_ALL, 1, R_NOVEL_WORDING);
    expect("malformed score",
           W_HUMAN_LEVEL, 10, 0, 30, 250, 2, 1001,
           850, 880, 100, 1, E_ALL, 0, R_MALFORMED);
    expect("malformed delta",
           W_REVOLUTIONARY, 10, 0, 30, -1001, 2, 900,
           850, 880, 100, 1, E_ALL, 0, R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, 10, 0, 30, 250, 2, 900, 850, 880,
           100, 1, E_ALL + 1u, 0, R_MALFORMED);
    expect("malformed fact flag",
           W_HUMAN_LEVEL, 10, 0, 30, 250, 2, 900,
           850, 880, 100, 2, E_ALL, 0, R_MALFORMED);
    expect("malformed and novel",
           -1, 10, 0, 30, 250, 2, 900, 850, 880,
           100, 1, E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("hype_wording_audit40: %d"
               " failure(s)\n", failures);
        return 1;
    }
    printf("hype_wording_audit40: ok (%d"
           " exhaustive rows vs oracle + fixtures)\n",
           rows);
    return 0;
}
