/* majority_wording_audit25.c -- audit-25, agi-lab.
 * Opinion #1840, leader permission brainGAS #1831, owner
 * approved whole team / everyone pushes and explicitly
 * approved clone work/push despite flags 2026-12-30.
 * Fresh clone ~/workspace/audit25-micro-1139 at 47b4532;
 * plain read only, no local build/test, CI is the judge.
 *
 * Finding: existing audit guards cover comparative
 * baseline (audit-17), causal wording (audit-18),
 * significance wording (audit-19), percentage wording
 * (audit-20), average wording (audit-21), rank wording
 * (audit-22), zero-failure wording (audit-23) and
 * extremal wording (audit-24), among others. None
 * covers majority wording (no majority / minority /
 * plurality guard in the ledger): a plurality -- the
 * largest single group, say 40 of 100 against a
 * runner-up of 35 -- is routinely sold as "most" or
 * "the majority", exactly half is neither a majority
 * nor a minority, and a tie for largest is not a sole
 * plurality. OPEN means only no match identified in
 * our audit, never novel.
 *
 * Decides only whether one majority-family claim is
 * publishable as worded. Integers only: k in the named
 * group, n total, runner_up the largest other group.
 *   - Plain claim: nothing required.
 *   - "Majority" / "most" / "more than half": only if
 *     2k > n, strictly. Exactly half is contradicted,
 *     and so is any plurality at or below half, however
 *     far ahead of the runner-up it sits.
 *   - "Plurality" / "largest group": only if
 *     k > runner_up, strictly; a tie for largest is
 *     contradicted (that is "joint largest", a
 *     different wording). A majority also satisfies
 *     this, since runner_up <= n - k < k there, so
 *     majority implies plurality but never conversely.
 *   - "Minority" / "only a minority": only if 2k < n,
 *     strictly; exactly half is contradicted.
 *   - "Half" / "exactly half" / "split evenly": only
 *     if 2k == n; with odd n no k can ever satisfy it.
 *   Evidence: counts (k of n), population (who the
 *   denominator covers) and window for every non-plain
 *   wording, plus the runner-up / breakdown for
 *   plurality, which cannot be judged from k and n
 *   alone. Majority, minority and half need no
 *   runner-up: they are settled against the rest
 *   combined. Extra reported evidence never hurts.
 *   - "Novel" wording never publishable; malformed
 *     rows refused, not judged: wording/evidence/novel
 *     out of range, n outside 1..1000000, k outside
 *     0..n, runner_up outside 0..n-k (the other groups
 *     sum to n-k, so none can exceed it), or
 *     runner_up == 0 while n-k > 0 (some other group
 *     exists, so the largest of them is at least 1).
 * Exhaustive grid: 5 wordings x 14 (k, n, runner_up)
 * tuples x 16 evidence masks x novel. Row count,
 * multiplied out in full: 5 x 14 = 70, 70 x 16 = 1120,
 * 1120 x 2 = 2240 rows, against an oracle that restates
 * the rules as a required-evidence mask plus comparison
 * of k against the rest combined (n-k) instead of 2k
 * against n, plus hand-computed fixtures.
 * Distinct from audit-20 (which percentage, of what),
 * audit-22 (rank set and ties among ranked items) and
 * audit-24 (which order statistic a wording names):
 * this is where k sits against half of n and against
 * the runner-up, and that plurality is not majority.
 * Own code, libc only, no Python. Majority, plurality
 * and strict-versus-weak inequality are classical prior
 * art, surveyed to avoid laundering, not claimed; no
 * novelty/AGI claim. Limits: synthetic rows, reads no
 * registry or claims file, caller classifies the
 * wording (whether "most" in a given sentence means
 * majority or merely largest is not judged) and
 * supplies k, n and runner_up (their correctness,
 * whether the population was cherry-picked, and
 * non-response / abstentions folded into n are not
 * judged -- the population evidence is what lets a
 * reader see that). Wording and arithmetic invariants
 * only; what is NOT established by any publishable
 * row: that the majority is large, stable, or
 * representative of anyone outside the population.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_MAJORITY = 1, W_PLURALITY = 2,
    W_MINORITY = 3, W_HALF = 4, W_COUNT = 5
};

/* Reported-evidence bits, reused as missing-evidence
 * bits in the verdict. */
enum evidence {
    E_COUNTS = 1u, E_POPULATION = 2u, E_WINDOW = 4u,
    E_RUNNER_UP = 8u, E_ALL = 15u
};

/* Hard refusal reasons, above the evidence bits. */
enum reason {
    R_CONTRADICTED = 16u,  /* counts deny the wording */
    R_NOVEL_WORDING = 32u,
    R_MALFORMED = 64u
};

struct claim {
    int wording;
    long group;      /* k */
    long total;      /* n */
    long runner_up;  /* largest other group */
    unsigned evidence;
    int novel;
};

static int malformed(const struct claim *c)
{
    if (c->wording < 0 || c->wording >= W_COUNT
        || c->evidence > E_ALL
        || (c->novel != 0 && c->novel != 1)
        || c->total < 1 || c->total > 1000000L
        || c->group < 0 || c->group > c->total
        || c->runner_up < 0
        || c->runner_up > c->total - c->group) {
        return 1;
    }
    if (c->total - c->group > 0 && c->runner_up == 0) {
        return 1;
    }
    return 0;
}

/* 0 = publishable as worded; otherwise missing-evidence
 * bits OR hard-reason bits. */
static unsigned audit_majority(const struct claim *c)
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
    case W_MAJORITY:
        verdict = (E_COUNTS | E_POPULATION | E_WINDOW)
            & ~c->evidence;
        if (2 * c->group <= c->total) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_PLURALITY:
        verdict = E_ALL & ~c->evidence;
        if (c->group <= c->runner_up) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    case W_MINORITY:
        verdict = (E_COUNTS | E_POPULATION | E_WINDOW)
            & ~c->evidence;
        if (2 * c->group >= c->total) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    default: /* W_HALF */
        verdict = (E_COUNTS | E_POPULATION | E_WINDOW)
            & ~c->evidence;
        if (2 * c->group != c->total) {
            verdict |= R_CONTRADICTED;
        }
        return verdict;
    }
}

/* Oracle: restates the rules as a required-evidence mask
 * per wording, comparing k with the rest combined
 * (n-k) rather than 2k with n. */
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT] = {
        0u,
        E_COUNTS | E_POPULATION | E_WINDOW,
        E_ALL,
        E_COUNTS | E_POPULATION | E_WINDOW,
        E_COUNTS | E_POPULATION | E_WINDOW
    };
    long rest;
    int holds;
    unsigned verdict;

    if (malformed(c)) {
        return R_MALFORMED
            | (c->novel == 1 ? R_NOVEL_WORDING : 0u);
    }
    if (c->novel == 1) {
        return R_NOVEL_WORDING;
    }
    rest = c->total - c->group;
    switch (c->wording) {
    case W_MAJORITY:
        holds = c->group > rest;
        break;
    case W_PLURALITY:
        holds = c->group > c->runner_up;
        break;
    case W_MINORITY:
        holds = c->group < rest;
        break;
    case W_HALF:
        holds = c->group == rest;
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
                   long k, long n, long runner_up,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.group = k;
    c.total = n;
    c.runner_up = runner_up;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_majority(&c);
    if (got != want) {
        printf("FAIL fixture %s got=%u want=%u\n",
               name, got, want);
        failures++;
    }
}

int main(void)
{
    /* (k, n, runner_up) tuples: majority, plurality
     * only, tie, exactly half, bare majority on odd n,
     * minority on odd n, zero, unanimous, million-scale
     * half and bare majority. */
    static const long tuples[][3] = {
        {60, 100, 30},
        {50, 100, 50},
        {40, 100, 35},
        {40, 100, 40},
        {51, 101, 50},
        {50, 101, 51},
        {1, 2, 1},
        {1, 3, 1},
        {2, 3, 1},
        {0, 10, 10},
        {10, 10, 0},
        {1, 1, 0},
        {500000, 1000000, 500000},
        {500001, 1000000, 499999}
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
                    c.group = tuples[ti][0];
                    c.total = tuples[ti][1];
                    c.runner_up = tuples[ti][2];
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_majority(&c);
                    rows++;
                    if (got != oracle(&c)) {
                        printf("FAIL oracle w=%d"
                               " t=%d ev=%u novel=%d"
                               " got=%u want=%u\n",
                               wi, ti, evidence, novel,
                               got, oracle(&c));
                        failures++;
                    }
                    /* Novel wording never
                     * publishes. */
                    if (novel == 1 && got == 0u) {
                        printf("FAIL novel"
                               " publishable\n");
                        failures++;
                    }
                    /* Publishable majority is strict:
                     * never exactly half, never a mere
                     * plurality. */
                    if (wi == W_MAJORITY && got == 0u
                        && 2 * c.group <= c.total) {
                        printf("FAIL majority"
                               " invariant\n");
                        failures++;
                    }
                    /* Publishable plurality beats the
                     * runner-up strictly: no ties. */
                    if (wi == W_PLURALITY && got == 0u
                        && c.group <= c.runner_up) {
                        printf("FAIL plurality"
                               " invariant\n");
                        failures++;
                    }
                    /* Majority and minority wordings
                     * never both publish on one row,
                     * and half excludes both. */
                    if (got == 0u && wi != W_PLAIN
                        && wi != W_PLURALITY) {
                        struct claim d = c;
                        int other;

                        for (other = W_MAJORITY;
                             other < W_COUNT;
                             other++) {
                            if (other == wi
                                || other
                                       == W_PLURALITY) {
                                continue;
                            }
                            d.wording = other;
                            if (audit_majority(&d)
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
                    /* Majority implies plurality on
                     * the same counts (with the extra
                     * runner-up evidence reported). */
                    if (wi == W_MAJORITY && got == 0u) {
                        struct claim d = c;

                        d.wording = W_PLURALITY;
                        d.evidence = E_ALL;
                        if (audit_majority(&d) != 0u) {
                            printf("FAIL majority"
                                   " implies plurality"
                                   " t=%d\n", ti);
                            failures++;
                        }
                    }
                    /* Monotonicity: more reported
                     * evidence never unpublishes. */
                    if (got == 0u) {
                        for (bit = 1u;
                             bit <= E_RUNNER_UP;
                             bit <<= 1) {
                            struct claim d = c;

                            d.evidence = evidence | bit;
                            if (audit_majority(&d)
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
    /* 5 x 14 x 16 x 2 = 2240 (see header). */
    if (rows != 2240) {
        printf("FAIL row count %d want 2240\n", rows);
        failures++;
    }

    /* Hand-computed fixtures. */
    expect("plain, nothing reported",
           W_PLAIN, 40, 100, 35, 0u, 0, 0u);
    expect("majority 60/100, evidence reported",
           W_MAJORITY, 60, 100, 30,
           E_COUNTS | E_POPULATION | E_WINDOW, 0, 0u);
    expect("plurality 40/100 sold as majority",
           W_MAJORITY, 40, 100, 35, E_ALL, 0,
           R_CONTRADICTED);
    expect("plurality 40/100 as plurality",
           W_PLURALITY, 40, 100, 35, E_ALL, 0, 0u);
    expect("plurality, runner-up unreported",
           W_PLURALITY, 40, 100, 35,
           E_COUNTS | E_POPULATION | E_WINDOW, 0,
           E_RUNNER_UP);
    expect("exactly half is not a majority",
           W_MAJORITY, 50, 100, 50, E_ALL, 0,
           R_CONTRADICTED);
    expect("exactly half is not a minority",
           W_MINORITY, 50, 100, 50, E_ALL, 0,
           R_CONTRADICTED);
    expect("exactly half as half",
           W_HALF, 50, 100, 50,
           E_COUNTS | E_POPULATION | E_WINDOW, 0, 0u);
    expect("tie for largest is not sole plurality",
           W_PLURALITY, 40, 100, 40, E_ALL, 0,
           R_CONTRADICTED);
    expect("bare majority 51/101",
           W_MAJORITY, 51, 101, 50,
           E_COUNTS | E_POPULATION | E_WINDOW, 0, 0u);
    expect("50/101 is a minority, not half",
           W_MINORITY, 50, 101, 51,
           E_COUNTS | E_POPULATION | E_WINDOW, 0, 0u);
    expect("half impossible on odd n",
           W_HALF, 50, 101, 51, E_ALL, 0,
           R_CONTRADICTED);
    expect("minority 40/100",
           W_MINORITY, 40, 100, 35,
           E_COUNTS | E_POPULATION | E_WINDOW, 0, 0u);
    expect("majority, nothing reported",
           W_MAJORITY, 60, 100, 30, 0u, 0,
           E_COUNTS | E_POPULATION | E_WINDOW);
    expect("unanimous is a majority",
           W_MAJORITY, 10, 10, 0,
           E_COUNTS | E_POPULATION | E_WINDOW, 0, 0u);
    expect("unanimous is a plurality",
           W_PLURALITY, 10, 10, 0, E_ALL, 0, 0u);
    expect("zero is a minority",
           W_MINORITY, 0, 10, 10,
           E_COUNTS | E_POPULATION | E_WINDOW, 0, 0u);
    expect("zero is not a plurality",
           W_PLURALITY, 0, 10, 10, E_ALL, 0,
           R_CONTRADICTED);
    expect("single member is a majority",
           W_MAJORITY, 1, 1, 0,
           E_COUNTS | E_POPULATION | E_WINDOW, 0, 0u);
    expect("million-scale half is not a majority",
           W_MAJORITY, 500000, 1000000, 500000,
           E_ALL, 0, R_CONTRADICTED);
    expect("million-scale bare majority",
           W_MAJORITY, 500001, 1000000, 499999,
           E_COUNTS | E_POPULATION | E_WINDOW, 0, 0u);
    expect("novel majority claim, otherwise correct",
           W_MAJORITY, 60, 100, 30, E_ALL, 1,
           R_NOVEL_WORDING);
    expect("malformed wording",
           W_COUNT, 60, 100, 30, E_ALL, 0, R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, 60, 100, 30, E_ALL + 1u, 0,
           R_MALFORMED);
    expect("k above n refused, not judged",
           W_MAJORITY, 101, 100, 0, E_ALL, 0,
           R_MALFORMED);
    expect("runner-up above rest refused",
           W_PLURALITY, 40, 100, 61, E_ALL, 0,
           R_MALFORMED);
    expect("runner-up zero while others exist",
           W_PLURALITY, 40, 100, 0, E_ALL, 0,
           R_MALFORMED);
    expect("zero total refused, not judged",
           W_MAJORITY, 0, 0, 0, E_ALL, 0, R_MALFORMED);
    expect("malformed and novel",
           -1, 60, 100, 30, E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("majority_wording_audit25: %d"
               " failure(s)\n", failures);
        return 1;
    }
    printf("majority_wording_audit25: ok (%d"
           " exhaustive rows vs oracle + fixtures)\n",
           rows);
    return 0;
}
