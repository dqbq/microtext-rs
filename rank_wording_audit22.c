/* rank_wording_audit22.c -- audit-22, agi-lab.
 * Opinion #1718, leader permission brainGAS #1702, owner
 * approved whole team / everyone pushes and explicitly
 * approved clone work/push despite flags 2026-12-30. Fresh
 * clone ~/workspace/audit22-micro-1043 at 5f43481 was
 * execution-risk flagged, so this was plain-read only and
 * published via GitHub API fallback; no repo code run
 * locally, no local build/test, CI is the judge.
 *
 * Finding (plain read of dqbq/microtext-rs main, no local
 * build): existing audit guards cover implication direction
 * (audit-14), quantifier strength (audit-15), existence
 * versus construction (audit-16), comparative baseline
 * (audit-17), causal wording (audit-18), significance
 * wording (audit-19), percentage wording (audit-20) and
 * average wording (audit-21), among others. None covers
 * rank wording: "the fastest" with no comparison set, no
 * metric and no date, "ranked #1" in a set of one, a sole
 * superlative held jointly with a tied rival, or "the only
 * one that passes" after checking 2 of 5 eligible entries
 * all pass those gates. OPEN means only no match
 * identified in our audit, never novel.
 *
 * Decides only whether one rank claim is publishable as
 * worded. All values are integers. rank is the subject's
 * rank k (1 is top), set_size is the comparison set size
 * N, universe is the total eligible count U (N <= U), and
 * tied is how many entries share the subject's score,
 * subject included, so the tied block occupies ranks
 * k..k+tied-1 inside the set.
 *   - Plain claim (no rank wording): nothing required.
 *   - "Ranked #k": comparison set, metric and date
 *     reported; #1 of 1 is vacuous and refused; when
 *     tied > 1 the tie must be disclosed.
 *   - "Best / fastest / #1" (sole superlative): set,
 *     metric and date reported AND k == 1 AND N >= 2
 *     (beating nobody is vacuous) AND tied == 1 (a joint
 *     top is not a sole superlative, disclosed or not;
 *     "joint fastest" is different wording, out of scope).
 *   - "The only one that ...": set, metric and date
 *     reported AND k == 1 AND tied == 1 AND N == U (the
 *     check was exhaustive over the eligible universe;
 *     checking a subset cannot support "only") AND
 *     U >= 2 (only one of one is vacuous).
 *   - "Novel" wording never publishable; malformed rows
 *     refused: wording/evidence/novel out of range, any
 *     count outside 1..1000000, k > N, N > U, tied > N,
 *     or a tied block running past the set
 *     (k + tied - 1 > N).
 * Extra reported evidence never hurts (checked).
 * Exhaustive grid: 4 wordings x 12 (k, N, U, tied) tuples
 * x 16 evidence masks x novel. Row count, multiplied out
 * in full: 4 x 12 = 48, 48 x 16 = 768, 768 x 2 = 1536
 * rows, against an oracle that restates the rules as a
 * required-evidence mask plus a hard-reason table, plus
 * hand-computed fixtures.
 * Distinct from audit-17 (what a comparison is measured
 * against), audit-15 (how many cases evidence covers) and
 * audit-21 (which average "average" means): this is what
 * set a rank was taken in, whether a superlative is sole
 * or joint, and whether "only" was checked exhaustively.
 * Own code, libc only, no Python. Standard prior technique
 * under Condition 8, surveyed to avoid laundering, not
 * claimed; no novelty/AGI claim. Limits: synthetic rows,
 * reads no registry/claims file, caller classifies the
 * wording and supplies k/N/U/tied, ranking direction
 * (lower-is-better) and score validity are not judged,
 * "joint best" and "top-k percent" wordings are out of
 * scope, and a publishable rank can still rest on a
 * rigged comparison set -- wording and arithmetic
 * invariants only.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_RANKED = 1, W_BEST = 2, W_ONLY = 3,
    W_COUNT = 4
};

/* Reported-evidence bits, reused as missing-evidence
 * reasons. */
enum {
    E_SET = 1u, E_METRIC = 2u, E_DATE = 4u, E_TIES = 8u,
    E_ALL = 15u
};
enum {
    R_RANK = 16u, R_VACUOUS = 32u, R_TIE = 64u,
    R_SCOPE = 128u, R_MALFORMED = 256u,
    R_NOVEL_WORDING = 512u
};

struct claim {
    int wording;
    long rank;      /* k, 1 is top */
    long set_size;  /* N, comparison set */
    long universe;  /* U, total eligible */
    long tied;      /* entries sharing subject's score */
    unsigned evidence;
    int novel;
};

static int malformed(const struct claim *c)
{
    if (c->wording < 0 || c->wording >= W_COUNT)
        return 1;
    if (c->evidence & ~E_ALL)
        return 1;
    if (c->novel != 0 && c->novel != 1)
        return 1;
    if (c->rank < 1 || c->rank > 1000000)
        return 1;
    if (c->set_size < 1 || c->set_size > 1000000)
        return 1;
    if (c->universe < 1 || c->universe > 1000000)
        return 1;
    if (c->tied < 1 || c->tied > 1000000)
        return 1;
    if (c->rank > c->set_size)
        return 1;
    if (c->set_size > c->universe)
        return 1;
    if (c->tied > c->set_size)
        return 1;
    if (c->rank + c->tied - 1 > c->set_size)
        return 1;
    return 0;
}

static unsigned audit_rank(const struct claim *c)
{
    unsigned reasons = 0u;
    unsigned required;

    if (c->novel == 1)
        reasons |= R_NOVEL_WORDING;
    if (malformed(c))
        return reasons | R_MALFORMED;
    if (c->wording == W_PLAIN)
        return reasons;

    required = E_SET | E_METRIC | E_DATE;
    if (c->wording == W_RANKED && c->tied > 1)
        required |= E_TIES;
    reasons |= required & ~c->evidence;

    if (c->wording == W_RANKED) {
        if (c->rank == 1 && c->set_size == 1)
            reasons |= R_VACUOUS;
    } else if (c->wording == W_BEST) {
        if (c->rank != 1)
            reasons |= R_RANK;
        if (c->set_size < 2)
            reasons |= R_VACUOUS;
        if (c->tied != 1)
            reasons |= R_TIE;
    } else { /* W_ONLY */
        if (c->rank != 1)
            reasons |= R_RANK;
        if (c->tied != 1)
            reasons |= R_TIE;
        if (c->set_size != c->universe)
            reasons |= R_SCOPE;
        if (c->universe < 2)
            reasons |= R_VACUOUS;
    }
    return reasons;
}

/* Oracle: same rules restated as a required-evidence mask
 * per wording plus an independent hard-reason table. */
static unsigned oracle(const struct claim *c)
{
    unsigned reasons = 0u;
    unsigned required = 0u;
    int bad = 0;

    if (c->novel == 1)
        reasons |= R_NOVEL_WORDING;
    if (c->wording < 0 || c->wording >= W_COUNT)
        bad = 1;
    if ((c->evidence & ~E_ALL) != 0u)
        bad = 1;
    if (c->novel != 0 && c->novel != 1)
        bad = 1;
    if (c->rank < 1 || c->set_size < 1 || c->universe < 1
        || c->tied < 1)
        bad = 1;
    if (c->rank > 1000000 || c->set_size > 1000000
        || c->universe > 1000000 || c->tied > 1000000)
        bad = 1;
    if (c->rank > c->set_size || c->set_size > c->universe
        || c->tied > c->set_size)
        bad = 1;
    if (c->rank + c->tied - 1 > c->set_size)
        bad = 1;
    if (bad)
        return reasons | R_MALFORMED;

    switch (c->wording) {
    case W_PLAIN:
        required = 0u;
        break;
    case W_RANKED:
        required = E_SET | E_METRIC | E_DATE
            | (c->tied > 1 ? E_TIES : 0u);
        if (c->set_size == 1)
            reasons |= R_VACUOUS;
        break;
    case W_BEST:
        required = E_SET | E_METRIC | E_DATE;
        if (c->rank > 1)
            reasons |= R_RANK;
        if (c->set_size == 1)
            reasons |= R_VACUOUS;
        if (c->tied > 1)
            reasons |= R_TIE;
        break;
    default: /* W_ONLY */
        required = E_SET | E_METRIC | E_DATE;
        if (c->rank > 1)
            reasons |= R_RANK;
        if (c->tied > 1)
            reasons |= R_TIE;
        if (c->set_size < c->universe)
            reasons |= R_SCOPE;
        if (c->universe == 1)
            reasons |= R_VACUOUS;
        break;
    }
    /* Ranked #1 of 1 is the only vacuous ranked row; the
     * oracle's set_size == 1 test reaches it because
     * malformed() already forced rank <= set_size, so
     * rank == 1 there. */
    reasons |= required & ~c->evidence;
    return reasons;
}

static int failures;

static void expect(const char *label, int wording, long rank,
                   long set_size, long universe, long tied,
                   unsigned evidence, int novel,
                   unsigned want)
{
    struct claim c;
    unsigned got;

    c.wording = wording;
    c.rank = rank;
    c.set_size = set_size;
    c.universe = universe;
    c.tied = tied;
    c.evidence = evidence;
    c.novel = novel;
    got = audit_rank(&c);
    if (got != want) {
        printf("FAIL fixture %s: got %u want %u\n", label,
               got, want);
        failures++;
    }
    if (oracle(&c) != want) {
        printf("FAIL fixture-oracle %s: got %u want %u\n",
               label, oracle(&c), want);
        failures++;
    }
}

int main(void)
{
    /* (rank, set_size, universe, tied) tuples: sole top,
     * joint top, mid rank, vacuous singleton, subset of a
     * larger universe, tied block ending exactly at the
     * set edge, and one malformed tied block (2,2,2,2:
     * ranks 2..3 in a set of 2). */
    static const long tuples[][4] = {
        {1, 1, 1, 1}, {1, 2, 2, 1}, {1, 2, 5, 1},
        {2, 5, 5, 1}, {1, 5, 5, 2}, {1, 5, 9, 1},
        {3, 5, 5, 3}, {5, 5, 5, 1}, {1, 10, 10, 1},
        {2, 2, 2, 2}, {1, 3, 3, 3}, {4, 4, 7, 1}
    };
    int wi, ti, novel, rows = 0;
    unsigned evidence, bit;

    for (wi = 0; wi < W_COUNT; wi++) {
        for (ti = 0; ti < 12; ti++) {
            for (evidence = 0u; evidence <= E_ALL;
                 evidence++) {
                for (novel = 0; novel <= 1; novel++) {
                    struct claim c;
                    unsigned got;

                    c.wording = wi;
                    c.rank = tuples[ti][0];
                    c.set_size = tuples[ti][1];
                    c.universe = tuples[ti][2];
                    c.tied = tuples[ti][3];
                    c.evidence = evidence;
                    c.novel = novel;
                    got = audit_rank(&c);
                    rows++;
                    if (got != oracle(&c)) {
                        printf("FAIL oracle w=%d t=%d"
                               " ev=%u novel=%d got=%u"
                               " want=%u\n", wi, ti,
                               evidence, novel, got,
                               oracle(&c));
                        failures++;
                    }
                    /* Novel wording never publishes. */
                    if (novel == 1 && got == 0u) {
                        printf("FAIL novel publishable\n");
                        failures++;
                    }
                    /* A publishable sole superlative is
                     * sole top of at least two. */
                    if (wi == W_BEST && got == 0u
                        && (c.rank != 1 || c.set_size < 2
                            || c.tied != 1)) {
                        printf("FAIL best invariant\n");
                        failures++;
                    }
                    /* A publishable "only" was checked
                     * exhaustively. */
                    if (wi == W_ONLY && got == 0u
                        && c.set_size != c.universe) {
                        printf("FAIL only invariant\n");
                        failures++;
                    }
                    /* #1 of 1 never publishes as ranked,
                     * best or only. */
                    if (wi != W_PLAIN && c.set_size == 1
                        && got == 0u) {
                        printf("FAIL singleton rank"
                               " publishable\n");
                        failures++;
                    }
                    /* Monotonicity: reporting more
                     * evidence never turns a publishable
                     * row unpublishable. */
                    if (got == 0u) {
                        for (bit = 1u; bit <= E_TIES;
                             bit <<= 1) {
                            struct claim d = c;
                            d.evidence = evidence | bit;
                            if (audit_rank(&d) != 0u) {
                                printf("FAIL"
                                       " monotonicity"
                                       " w=%d ev=%u"
                                       " bit=%u\n", wi,
                                       evidence, bit);
                                failures++;
                            }
                        }
                    }
                }
            }
        }
    }
    /* 4 x 12 x 16 x 2 = 1536 (see header). */
    if (rows != 1536) {
        printf("FAIL row count %d want 1536\n", rows);
        failures++;
    }

    /* Hand-computed fixtures. */
    expect("plain, nothing reported",
           W_PLAIN, 1, 1, 1, 1, 0u, 0, 0u);
    expect("ranked #3 of 5, set/metric/date reported",
           W_RANKED, 3, 5, 5, 1, E_SET | E_METRIC | E_DATE,
           0, 0u);
    expect("ranked #3 of 5, nothing reported",
           W_RANKED, 3, 5, 5, 1, 0u, 0,
           E_SET | E_METRIC | E_DATE);
    expect("ranked #1 of 1, all reported",
           W_RANKED, 1, 1, 1, 1, E_ALL, 0, R_VACUOUS);
    expect("ranked joint #1 of 5, tie undisclosed",
           W_RANKED, 1, 5, 5, 2, E_SET | E_METRIC | E_DATE,
           0, E_TIES);
    expect("ranked joint #1 of 5, tie disclosed",
           W_RANKED, 1, 5, 5, 2, E_ALL, 0, 0u);
    expect("best of 10, all reported",
           W_BEST, 1, 10, 10, 1, E_SET | E_METRIC | E_DATE,
           0, 0u);
    expect("best, date unreported",
           W_BEST, 1, 10, 10, 1, E_SET | E_METRIC, 0,
           E_DATE);
    expect("best but ranked #2",
           W_BEST, 2, 5, 5, 1, E_ALL, 0, R_RANK);
    expect("best of 1",
           W_BEST, 1, 1, 1, 1, E_ALL, 0, R_VACUOUS);
    expect("sole best but tied with a rival",
           W_BEST, 1, 5, 5, 2, E_ALL, 0, R_TIE);
    expect("only one, checked all 5 of 5",
           W_ONLY, 1, 5, 5, 1, E_SET | E_METRIC | E_DATE,
           0, 0u);
    expect("only one, checked 2 of 5 eligible",
           W_ONLY, 1, 2, 5, 1, E_ALL, 0, R_SCOPE);
    expect("only one but another shares the score",
           W_ONLY, 1, 5, 5, 2, E_ALL, 0, R_TIE);
    expect("only one of one",
           W_ONLY, 1, 1, 1, 1, E_ALL, 0, R_VACUOUS);
    expect("only one but ranked #4 of 4 checked of 7",
           W_ONLY, 4, 4, 7, 1, E_ALL, 0, R_RANK | R_SCOPE);
    expect("best of a subset is fine as worded",
           W_BEST, 1, 2, 5, 1, E_SET | E_METRIC | E_DATE,
           0, 0u);
    expect("novel best claim, otherwise correct",
           W_BEST, 1, 10, 10, 1, E_ALL, 1,
           R_NOVEL_WORDING);
    expect("malformed wording",
           W_COUNT, 1, 5, 5, 1, E_ALL, 0, R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, 1, 5, 5, 1, E_ALL + 1u, 0, R_MALFORMED);
    expect("rank past set size refused, not judged",
           W_RANKED, 6, 5, 5, 1, E_ALL, 0, R_MALFORMED);
    expect("set larger than universe refused",
           W_BEST, 1, 9, 5, 1, E_ALL, 0, R_MALFORMED);
    expect("tied block past set edge refused",
           W_RANKED, 2, 2, 2, 2, E_ALL, 0, R_MALFORMED);
    expect("malformed and novel",
           -1, 1, 5, 5, 1, E_ALL, 1,
           R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("rank_wording_audit22: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("rank_wording_audit22: ok (%d exhaustive rows"
           " vs oracle + fixtures)\n", rows);
    return 0;
}
