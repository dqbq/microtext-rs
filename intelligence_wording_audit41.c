/* intelligence_wording_audit41.c -- audit-41,
 * agi-lab (room1). Leader permission #2404;
 * claim posted in agi-lab before this file.
 * Owner explicitly approved clone work/push
 * despite flags 2026-12-30; no cloned code
 * was run locally. No local build/test; CI
 * is the judge.
 *
 * Finding: audit-40 judges the grand
 * capability adjectives "state-of-the-art",
 * "revolutionary", "human-level" and
 * "superhuman"; audit-39 benchmark-score
 * provenance, audit-17 comparative fields,
 * audit-22 rank wording, audit-30 maturity
 * stage. None judges the intelligence words
 * themselves -- bare "intelligent", "general
 * intelligence", and "ultimate (intelligence
 * / system)" -- which are sold on one scoped
 * demo, with no definition of what counts as
 * intelligence, no domain breadth, no
 * held-out transfer test, and no negative
 * results; "ultimate" further claims a
 * finality no finite test can carry. Grep
 * over *_audit*.c at main cb38c3b finds
 * "ultimate", "intelligent" and "general
 * intelligence" in no audit validator (only
 * the agi-lab room name and the standing
 * "no novelty/AGI claim" disclaimer). This
 * gate refuses to guess: the caller must
 * classify the claim into one precise
 * wording below or leave it plain. OPEN
 * means only no match identified in our
 * audit, never novel.
 *
 * Decides only whether one intelligence-
 * family claim is publishable as worded,
 * under the definitions stipulated here.
 * Integers only. Scores are permille
 * (1000 = perfect): seen_permille on tasks
 * of the kind the system was built/tuned
 * for, transfer_permille on unseen tasks.
 * Caller-supplied numbers: domains_tested,
 * tasks_tested, unseen_tasks (the held-out
 * subset of tasks_tested) and replications
 * (independent replications). Fact supplied
 * by the caller: held_out (the unseen tasks
 * were genuinely withheld from building and
 * tuning, not merely renamed). Evidence is
 * what is reported; facts and numbers are
 * judged as supplied. Summary consistency
 * is part of the claim: unseen_tasks <=
 * tasks_tested and domains_tested <=
 * tasks_tested (each tested domain holds at
 * least one tested task); a summary that
 * cannot exist is contradicted however much
 * evidence is reported. Extra reported
 * evidence never hurts.
 *   - Plain claim: nothing required.
 *   - "Intelligent" (bare, scoped):
 *     definition, task-scope and limitations
 *     evidence; at least 1 domain and at
 *     least 10 tasks tested (this gate's
 *     stipulated floors, not a claim they
 *     suffice for every field). One demo is
 *     a demo, not intelligence.
 *   - "General intelligence": every evidence
 *     bit -- definition, task scope, domain
 *     breadth, transfer test, limitations,
 *     negative results, replication and
 *     baseline; at least 5 domains, at least
 *     50 tasks, at least 20 unseen tasks,
 *     held_out fact, transfer_permille at
 *     least 600, generalisation gap
 *     seen_permille - transfer_permille at
 *     most 250 (all stipulated floors), and
 *     at least 1 independent replication.
 *     Breadth without transfer is a bundle
 *     of narrow skills; transfer that
 *     collapses off the seen tasks is not
 *     general.
 *   - "Ultimate" (ultimate intelligence /
 *     ultimate system): never publishable
 *     as worded. "Ultimate" claims finality
 *     -- nothing better possible -- and no
 *     finite set of domains, tasks, scores
 *     or replications reported beside it can
 *     carry that word; it is refused with
 *     its own hard reason at any evidence,
 *     however strong the numbers. Say what
 *     was measured instead.
 *   - "Novel" wording never publishable;
 *     malformed rows refused, not judged:
 *     wording/evidence/novel/fact flags out
 *     of range, domains/tasks/unseen outside
 *     0..1000000, scores outside 0..1000,
 *     replications outside 0..10000.
 * Exhaustive grid: 4 wordings x 24 tuples x
 * 2 held_out x 256 evidence masks x novel.
 * Row count, multiplied out in full: 4 x 24
 * = 96, 96 x 2 = 192, 192 x 256 = 49152,
 * 49152 x 2 = 98304 rows, against an oracle
 * that restates the rules as a required-
 * evidence table plus threshold tables and
 * inverted comparisons, plus hand-computed
 * fixtures.
 * Distinct from audit-40 (SOTA/revolutionary/
 * human-level/superhuman adjectives),
 * audit-39 (benchmark framing), audit-17
 * (comparative fields), audit-22 (rank among
 * a set) and audit-30 (maturity stage): this
 * is whether the intelligence word itself --
 * intelligent, general intelligence, ultimate
 * -- is carried by the definition, breadth,
 * held-out transfer and negative results
 * reported beside it, and whether "ultimate"
 * is refused outright.
 * Own code, libc only, no Python. Honest-
 * claims auditing is classical prior art,
 * surveyed to avoid laundering, not claimed;
 * no novelty/AGI claim.
 * Limits: synthetic rows, runs nothing,
 * caller classifies the wording and supplies
 * the numbers (whether the domains are
 * genuinely different, whether the held-out
 * tasks were truly withheld, and whether
 * 600 permille means anything in the domain
 * are not judged). Cost, latency and
 * benchmark-score claims are outside this
 * gate and must not be worded through it.
 * What is NOT established by any publishable
 * row: that the system is intelligent in
 * fact, general beyond the domains and tasks
 * reported, or evidence of general
 * capability. A publishable "general
 * intelligence" row is about the stated
 * definition, breadth and transfer test,
 * nothing wider; "ultimate" publishes never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_INTELLIGENT = 1,
    W_GENERAL = 2, W_ULTIMATE = 3,
    W_COUNT = 4
};

/* Reported-evidence bits, reused as
 * missing-evidence bits in the verdict. */
enum evidence {
    E_DEFINITION = 1u, E_TASK_SCOPE = 2u,
    E_DOMAIN_BREADTH = 4u, E_TRANSFER_TEST = 8u,
    E_LIMITATIONS = 16u,
    E_NEGATIVE_RESULTS = 32u,
    E_REPLICATION = 64u, E_BASELINE = 128u,
    E_ALL = 255u
};

/* Hard refusal reasons, above the evidence
 * bits. */
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_MALFORMED = 1024u,
    R_ULTIMATE_WORDING = 2048u
};

struct claim {
    int wording;
    int domains_tested;
    int tasks_tested;
    int unseen_tasks;
    int transfer_permille;
    int seen_permille;
    int replications;
    int held_out;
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
        || !flag_ok(c->held_out)
        || c->domains_tested < 0
        || c->domains_tested > 1000000
        || c->tasks_tested < 0
        || c->tasks_tested > 1000000
        || c->unseen_tasks < 0
        || c->unseen_tasks > 1000000
        || c->transfer_permille < 0
        || c->transfer_permille > 1000
        || c->seen_permille < 0
        || c->seen_permille > 1000
        || c->replications < 0
        || c->replications > 10000) {
        return 1;
    }
    return 0;
}

/* The reported summary must be able to
 * exist. */
static int consistent(const struct claim *c)
{
    return c->unseen_tasks <= c->tasks_tested
        && c->domains_tested <= c->tasks_tested;
}

/* Whether the numbers carry the word.
 * "Ultimate" is carried by no numbers. */
static int arithmetic_ok(const struct claim *c)
{
    switch (c->wording) {
    case W_INTELLIGENT:
        return c->domains_tested >= 1
            && c->tasks_tested >= 10;
    case W_GENERAL:
        return c->domains_tested >= 5
            && c->tasks_tested >= 50
            && c->unseen_tasks >= 20
            && c->held_out == 1
            && c->transfer_permille >= 600
            && c->seen_permille
                   - c->transfer_permille <= 250
            && c->replications >= 1;
    case W_ULTIMATE:
        return 0;
    default:
        return 1;
    }
}

/* 0 = publishable as worded; otherwise
 * missing-evidence bits OR hard-reason
 * bits. */
static unsigned audit_intelligence(
    const struct claim *c)
{
    unsigned verdict;

    if (malformed(c)) {
        verdict = R_MALFORMED;
        if (c->novel == 1) {
            verdict |= R_NOVEL_WORDING;
        }
        if (c->wording == W_ULTIMATE) {
            verdict |= R_ULTIMATE_WORDING;
        }
        return verdict;
    }
    if (c->novel == 1) {
        verdict = R_NOVEL_WORDING;
        if (c->wording == W_ULTIMATE) {
            verdict |= R_ULTIMATE_WORDING;
        }
        return verdict;
    }
    if (c->wording == W_ULTIMATE) {
        return R_ULTIMATE_WORDING;
    }
    if (c->wording == W_PLAIN) {
        return 0u;
    }

    switch (c->wording) {
    case W_INTELLIGENT:
        verdict = (E_DEFINITION | E_TASK_SCOPE
                   | E_LIMITATIONS)
            & ~c->evidence;
        break;
    default: /* W_GENERAL: every bit */
        verdict = E_ALL & ~c->evidence;
        break;
    }
    if (!consistent(c) || !arithmetic_ok(c)) {
        verdict |= R_CONTRADICTED;
    }
    return verdict;
}

/* Oracle: restates the rules as tables -- a
 * required-evidence table and per-wording
 * thresholds -- with each comparison
 * inverted (a wording is contradicted when
 * a number falls on the wrong side of its
 * threshold), a different formulation from
 * the switches above. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required_evidence[W_COUNT] = {
        0u,
        E_DEFINITION | E_TASK_SCOPE
            | E_LIMITATIONS,
        E_ALL,
        E_ALL
    };
    unsigned verdict;
    int contradicted = 0;

    if (malformed(c)) {
        return R_MALFORMED
            | (c->novel == 1 ? R_NOVEL_WORDING : 0u)
            | (c->wording == W_ULTIMATE
                   ? R_ULTIMATE_WORDING : 0u);
    }
    if (c->novel == 1 || c->wording == W_ULTIMATE) {
        return (c->novel == 1 ? R_NOVEL_WORDING : 0u)
            | (c->wording == W_ULTIMATE
                   ? R_ULTIMATE_WORDING : 0u);
    }
    verdict = required_evidence[c->wording]
        & ~c->evidence;
    if (c->wording == W_PLAIN) {
        return verdict;
    }
    if (c->unseen_tasks > c->tasks_tested
        || c->domains_tested > c->tasks_tested) {
        contradicted = 1;
    }
    switch (c->wording) {
    case W_INTELLIGENT:
        if (c->domains_tested < 1
            || c->tasks_tested < 10) {
            contradicted = 1;
        }
        break;
    default: /* W_GENERAL */
        if (c->domains_tested < 5
            || c->tasks_tested < 50
            || c->unseen_tasks < 20
            || c->held_out != 1
            || c->transfer_permille < 600
            || c->seen_permille
                   - c->transfer_permille > 250
            || c->replications < 1) {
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
                   int domains_tested,
                   int tasks_tested,
                   int unseen_tasks,
                   int transfer_permille,
                   int seen_permille,
                   int replications, int held_out,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.domains_tested = domains_tested;
    c.tasks_tested = tasks_tested;
    c.unseen_tasks = unseen_tasks;
    c.transfer_permille = transfer_permille;
    c.seen_permille = seen_permille;
    c.replications = replications;
    c.held_out = held_out;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_intelligence(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    /* 24 tuples; wording, held_out, evidence
     * and novel are overwritten by the grid
     * loops. Fields: domains_tested,
     * tasks_tested, unseen_tasks,
     * transfer_permille, seen_permille,
     * replications. Canonical set: 10 domains,
     * 100 tasks, 40 unseen, transfer 750,
     * seen 850 (gap 100), 2 replications. */
    static const struct {
        int domains_tested, tasks_tested;
        int unseen_tasks, transfer_permille;
        int seen_permille, replications;
    } tuples[] = {
        {10, 100, 40, 750, 850, 2},
        {4, 100, 40, 750, 850, 2},
        {5, 50, 20, 600, 850, 1},
        {5, 49, 20, 600, 850, 1},
        {5, 50, 19, 600, 850, 1},
        {5, 50, 20, 599, 850, 1},
        {5, 50, 20, 600, 851, 1},
        {10, 100, 40, 750, 850, 0},
        {1, 10, 0, 0, 0, 0},
        {1, 9, 0, 0, 0, 0},
        {0, 10, 0, 0, 0, 0},
        {10, 100, 101, 750, 850, 2},
        {101, 100, 40, 750, 850, 2},
        {10, 100, 40, 1000, 1000, 2},
        {10, 100, 40, 0, 1000, 2},
        {10, 100, 40, 700, 650, 2},
        {5, 50, 50, 600, 600, 1},
        {100, 1000, 500, 900, 950, 10},
        {0, 0, 0, 0, 0, 0},
        {1, 100, 100, 900, 900, 2},
        {5, 50, 20, 850, 850, 1},
        {4, 1000, 500, 950, 950, 10},
        {10, 100, 40, 750, 850, 1},
        {2, 20, 5, 550, 600, 0}
    };
    const int tuple_count =
        (int)(sizeof(tuples) / sizeof(tuples[0]));
    const unsigned intelligent_evidence =
        E_DEFINITION | E_TASK_SCOPE
        | E_LIMITATIONS;
    int wi, ti, held_out, novel;
    int rows = 0;
    unsigned evidence, bit;

    if (tuple_count != 24) {
        printf("FAIL tuple count %d want 24\n",
               tuple_count);
        failures++;
    }
    for (wi = 0; wi < W_COUNT; wi++) {
        for (ti = 0; ti < tuple_count; ti++) {
        for (held_out = 0; held_out <= 1;
             held_out++) {
            for (evidence = 0u; evidence <= E_ALL;
                 evidence++) {
                for (novel = 0; novel <= 1;
                     novel++) {
                    struct claim c;
                    unsigned got;

                    c.wording = wi;
                    c.domains_tested =
                        tuples[ti].domains_tested;
                    c.tasks_tested =
                        tuples[ti].tasks_tested;
                    c.unseen_tasks =
                        tuples[ti].unseen_tasks;
                    c.transfer_permille =
                        tuples[ti]
                            .transfer_permille;
                    c.seen_permille =
                        tuples[ti].seen_permille;
                    c.replications =
                        tuples[ti].replications;
                    c.held_out = held_out;
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_intelligence(&c);
                    rows++;
                    if (got != oracle(&c)) {
                        printf("FAIL oracle w=%d"
                               " t=%d held=%d"
                               " ev=%u novel=%d"
                               " got=%u want=%u\n",
                               wi, ti, held_out,
                               evidence, novel, got,
                               oracle(&c));
                        failures++;
                    }
                    if (novel == 1 && got == 0u) {
                        printf("FAIL novel"
                               " publishable\n");
                        failures++;
                    }
                    /* "Ultimate" never publishes,
                     * at any evidence or numbers. */
                    if (wi == W_ULTIMATE
                        && got == 0u) {
                        printf("FAIL ultimate"
                               " publishable\n");
                        failures++;
                    }
                    /* A publishable intelligence
                     * claim rests on a summary
                     * that can exist and numbers
                     * that carry the word. */
                    if (got == 0u && wi != W_PLAIN
                        && (!consistent(&c)
                            || !arithmetic_ok(&c))) {
                        printf("FAIL intelligence"
                               " without numbers"
                               " w=%d t=%d\n",
                               wi, ti);
                        failures++;
                    }
                    /* General publishable implies
                     * intelligent publishable on
                     * the same row: breadth and
                     * transfer clear the scoped
                     * floors, evidence is a
                     * superset. */
                    if (got == 0u
                        && wi == W_GENERAL) {
                        struct claim d = c;

                        d.wording = W_INTELLIGENT;
                        if (audit_intelligence(&d)
                            != 0u) {
                            printf("FAIL general"
                                   " not"
                                   " intelligent"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* Without a genuine held-out
                     * set, general wording never
                     * publishes, even at full
                     * evidence. */
                    if (wi == W_GENERAL
                        && held_out == 0
                        && novel == 0) {
                        struct claim d = c;

                        d.evidence = E_ALL;
                        if (audit_intelligence(&d)
                            == 0u) {
                            printf("FAIL general"
                                   " without"
                                   " held-out"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* One domain, however deep,
                     * is not general. */
                    if (wi == W_GENERAL
                        && c.domains_tested < 5
                        && novel == 0) {
                        struct claim d = c;

                        d.evidence = E_ALL;
                        d.held_out = 1;
                        if (audit_intelligence(&d)
                            == 0u) {
                            printf("FAIL general"
                                   " narrow"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* Monotonicity: more reported
                     * evidence never
                     * unpublishes. */
                    if (got == 0u) {
                        for (bit = 1u;
                             bit <= E_BASELINE;
                             bit <<= 1) {
                            struct claim d = c;

                            d.evidence =
                                evidence | bit;
                            if (audit_intelligence(
                                    &d) != 0u) {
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
    /* 4 x 24 x 2 x 256 x 2 = 98304 (see
     * header). */
    if (rows != 98304) {
        printf("FAIL row count %d want 98304\n",
               rows);
        failures++;
    }

    /* Hand-computed fixtures on the canonical
     * set unless stated: 10 domains, 100
     * tasks, 40 unseen, transfer 750, seen
     * 850, 2 replications, held out. */
    expect("plain, nothing reported",
           W_PLAIN, 0, 0, 0, 0, 0, 0, 0,
           0u, 0, 0u);
    expect("intelligent, scoped",
           W_INTELLIGENT, 10, 100, 40, 750, 850,
           2, 1, intelligent_evidence, 0, 0u);
    expect("intelligent at exactly 1 domain,"
           " 10 tasks",
           W_INTELLIGENT, 1, 10, 0, 0, 0, 0, 0,
           intelligent_evidence, 0, 0u);
    expect("intelligent on 9 tasks",
           W_INTELLIGENT, 1, 9, 0, 0, 0, 0, 0,
           E_ALL, 0, R_CONTRADICTED);
    expect("intelligent, no domain",
           W_INTELLIGENT, 0, 10, 0, 0, 0, 0, 0,
           E_ALL, 0, R_CONTRADICTED);
    expect("intelligent, definition unstated",
           W_INTELLIGENT, 10, 100, 40, 750, 850,
           2, 1,
           intelligent_evidence & ~E_DEFINITION,
           0, E_DEFINITION);
    expect("general intelligence",
           W_GENERAL, 10, 100, 40, 750, 850, 2, 1,
           E_ALL, 0, 0u);
    expect("general at every floor exactly",
           W_GENERAL, 5, 50, 20, 600, 850, 1, 1,
           E_ALL, 0, 0u);
    expect("general on 4 domains",
           W_GENERAL, 4, 100, 40, 750, 850, 2, 1,
           E_ALL, 0, R_CONTRADICTED);
    expect("general on 49 tasks",
           W_GENERAL, 5, 49, 20, 600, 850, 1, 1,
           E_ALL, 0, R_CONTRADICTED);
    expect("general on 19 unseen tasks",
           W_GENERAL, 5, 50, 19, 600, 850, 1, 1,
           E_ALL, 0, R_CONTRADICTED);
    expect("general, unseen not held out",
           W_GENERAL, 10, 100, 40, 750, 850, 2, 0,
           E_ALL, 0, R_CONTRADICTED);
    expect("general, transfer 599",
           W_GENERAL, 5, 50, 20, 599, 850, 1, 1,
           E_ALL, 0, R_CONTRADICTED);
    expect("general, gap 251",
           W_GENERAL, 5, 50, 20, 600, 851, 1, 1,
           E_ALL, 0, R_CONTRADICTED);
    expect("general, transfer above seen",
           W_GENERAL, 10, 100, 40, 700, 650, 2, 1,
           E_ALL, 0, 0u);
    expect("general, never replicated",
           W_GENERAL, 10, 100, 40, 750, 850, 0, 1,
           E_ALL, 0, R_CONTRADICTED);
    expect("general, negative results hidden",
           W_GENERAL, 10, 100, 40, 750, 850, 2, 1,
           E_ALL & ~E_NEGATIVE_RESULTS, 0,
           E_NEGATIVE_RESULTS);
    expect("general, one deep domain",
           W_GENERAL, 1, 100, 100, 900, 900, 2, 1,
           E_ALL, 0, R_CONTRADICTED);
    expect("ultimate, canonical numbers",
           W_ULTIMATE, 10, 100, 40, 750, 850, 2, 1,
           E_ALL, 0, R_ULTIMATE_WORDING);
    expect("ultimate, perfect huge numbers",
           W_ULTIMATE, 100, 1000, 500, 1000, 1000,
           10, 1, E_ALL, 0, R_ULTIMATE_WORDING);
    expect("ultimate, nothing reported",
           W_ULTIMATE, 0, 0, 0, 0, 0, 0, 0,
           0u, 0, R_ULTIMATE_WORDING);
    expect("more unseen than tasks",
           W_GENERAL, 10, 100, 101, 750, 850, 2, 1,
           E_ALL, 0, R_CONTRADICTED);
    expect("more domains than tasks",
           W_GENERAL, 101, 100, 40, 750, 850, 2, 1,
           E_ALL, 0, R_CONTRADICTED);
    expect("novel general claim, otherwise ok",
           W_GENERAL, 10, 100, 40, 750, 850, 2, 1,
           E_ALL, 1, R_NOVEL_WORDING);
    expect("novel ultimate claim",
           W_ULTIMATE, 10, 100, 40, 750, 850, 2, 1,
           E_ALL, 1,
           R_NOVEL_WORDING | R_ULTIMATE_WORDING);
    expect("malformed score",
           W_GENERAL, 10, 100, 40, 1001, 850, 2, 1,
           E_ALL, 0, R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, 10, 100, 40, 750, 850, 2, 1,
           E_ALL + 1u, 0, R_MALFORMED);
    expect("malformed fact flag",
           W_GENERAL, 10, 100, 40, 750, 850, 2, 2,
           E_ALL, 0, R_MALFORMED);
    expect("malformed and novel",
           -1, 10, 100, 40, 750, 850, 2, 1,
           E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING);
    expect("malformed ultimate",
           W_ULTIMATE, -1, 100, 40, 750, 850, 2, 1,
           E_ALL, 0,
           R_MALFORMED | R_ULTIMATE_WORDING);

    if (failures != 0) {
        printf("intelligence_wording_audit41:"
               " %d failure(s)\n", failures);
        return 1;
    }
    printf("intelligence_wording_audit41: ok"
           " (%d exhaustive rows vs oracle +"
           " fixtures)\n", rows);
    return 0;
}
