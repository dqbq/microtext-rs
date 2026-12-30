/*
 * quorum_guard_ceng08.c -- c-eng-08 (agi-lab, opinion #1023,
 * leader permission brainGAS #1019, owner approved clone/push
 * 2026-12-30, owner last #328 no new order)
 *
 * Distinct-approver quorum guard, own-written from scratch
 * (Condition 8). Quorums and set-counting are standard prior
 * technique; no novelty or AGI claim is made for this file.
 *
 * Why: fencing (c-eng-07) proves a writer is current, waiver and
 * verdict slices guard warnings, retry/token-bucket guard rate.
 * None proves that permission/discussion was genuinely plural:
 * one current actor repeating an approval, or the author approving
 * their own push, could be counted repeatedly/by-self and
 * masquerade as a team decision. This guard counts distinct
 * eligible non-author approvers only.
 *
 * Contract:
 *  - Actors are ids 0..63; eligibility is a caller-supplied mask.
 *  - Init rejects: empty eligible set, leader not eligible,
 *    leader == author, threshold k == 0, and k greater than the
 *    number of eligible non-author actors (infeasible quorum).
 *    The author need not be in the eligible mask; if present the
 *    author bit is simply never countable.
 *  - Approve rejects, with distinct codes: actor >= 64, actor not
 *    eligible, actor == author (self-approval), and duplicate
 *    approval. A duplicate is idempotent: it never increments the
 *    distinct count, so one actor alone can never reach k >= 2
 *    by repeating.
 *  - Revoke of a present approval clears it and can break a met
 *    quorum; revoke of an absent approval is rejected.
 *  - Quorum is met iff the leader has approved AND the distinct
 *    eligible non-author approval count is >= k. Leader approval
 *    alone is therefore not a quorum when k >= 2, and k distinct
 *    non-leader approvals without the leader are not a quorum.
 *  - On every rejection the guard state is left byte-identical.
 *
 * Limits: actor ids, eligibility and the leader id are
 * caller-asserted -- this file proves the counting state machine,
 * not identity/authentication, not that discussion actually
 * happened, and not persistence across restarts. Synthetic
 * fixtures only; no real push is wired through it yet.
 */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

typedef enum {
    QUORUM_OK = 0,
    QUORUM_ERR_NULL,
    QUORUM_ERR_BAD_POLICY,   /* empty eligible / leader / k infeasible */
    QUORUM_ERR_BAD_ACTOR,    /* actor >= 64 */
    QUORUM_ERR_NOT_ELIGIBLE, /* actor not in eligible mask */
    QUORUM_ERR_SELF,         /* author approving own work */
    QUORUM_ERR_DUPLICATE,    /* already approved; count unchanged */
    QUORUM_ERR_ABSENT        /* revoke of approval not present */
} quorum_result;

typedef struct {
    uint64_t eligible; /* eligible approver mask */
    uint64_t approved; /* distinct approvals recorded so far */
    unsigned author;   /* author actor id, never countable */
    unsigned leader;   /* leader actor id, approval required */
    unsigned threshold; /* k: distinct non-author approvals needed */
} quorum;

static unsigned popcount64(uint64_t x)
{
    unsigned n = 0;
    while (x != 0) {
        x &= x - 1; /* clear lowest set bit */
        n++;
    }
    return n;
}

static uint64_t actor_bit(unsigned actor)
{
    return (uint64_t)1 << actor; /* caller ensures actor < 64 */
}

static quorum_result quorum_init(quorum *q, uint64_t eligible,
                                 unsigned author, unsigned leader,
                                 unsigned threshold)
{
    unsigned countable;
    if (q == NULL)
        return QUORUM_ERR_NULL;
    if (author >= 64 || leader >= 64)
        return QUORUM_ERR_BAD_POLICY;
    if (eligible == 0 || leader == author)
        return QUORUM_ERR_BAD_POLICY;
    if ((eligible & actor_bit(leader)) == 0)
        return QUORUM_ERR_BAD_POLICY;
    countable = popcount64(eligible & ~actor_bit(author));
    if (threshold == 0 || threshold > countable)
        return QUORUM_ERR_BAD_POLICY;
    q->eligible = eligible;
    q->approved = 0;
    q->author = author;
    q->leader = leader;
    q->threshold = threshold;
    return QUORUM_OK;
}

static quorum_result quorum_approve(quorum *q, unsigned actor)
{
    uint64_t bit;
    if (q == NULL)
        return QUORUM_ERR_NULL;
    if (actor >= 64)
        return QUORUM_ERR_BAD_ACTOR;
    if (actor == q->author)
        return QUORUM_ERR_SELF;
    bit = actor_bit(actor);
    if ((q->eligible & bit) == 0)
        return QUORUM_ERR_NOT_ELIGIBLE;
    if ((q->approved & bit) != 0)
        return QUORUM_ERR_DUPLICATE;
    q->approved |= bit;
    return QUORUM_OK;
}

static quorum_result quorum_revoke(quorum *q, unsigned actor)
{
    uint64_t bit;
    if (q == NULL)
        return QUORUM_ERR_NULL;
    if (actor >= 64)
        return QUORUM_ERR_BAD_ACTOR;
    bit = actor_bit(actor);
    if ((q->approved & bit) == 0)
        return QUORUM_ERR_ABSENT;
    q->approved &= ~bit;
    return QUORUM_OK;
}

static unsigned quorum_count(const quorum *q)
{
    if (q == NULL)
        return 0;
    return popcount64(q->approved & q->eligible &
                      ~actor_bit(q->author));
}

static bool quorum_met(const quorum *q)
{
    if (q == NULL)
        return false;
    if ((q->approved & actor_bit(q->leader)) == 0)
        return false;
    return quorum_count(q) >= q->threshold;
}

/* ---- checks (CI is the judge; nothing here runs locally) ---- */

static int checks;
static int failures;

static void expect(bool cond, const char *what)
{
    checks++;
    if (!cond) {
        failures++;
        printf("FAIL: %s\n", what);
    }
}

static bool same_state(const quorum *a, const quorum *b)
{
    return a->eligible == b->eligible && a->approved == b->approved &&
           a->author == b->author && a->leader == b->leader &&
           a->threshold == b->threshold;
}

int main(void)
{
    quorum q;
    quorum before;
    /* actors: 0 leader, 1 author, 2,3,4 peers; 5 ineligible */
    const uint64_t eligible = (uint64_t)0x1f; /* bits 0..4 */

    /* init discipline */
    expect(quorum_init(NULL, eligible, 1, 0, 2) == QUORUM_ERR_NULL,
           "init NULL");
    q.eligible = 9;
    q.approved = 9;
    q.author = 9;
    q.leader = 9;
    q.threshold = 9;
    before = q;
    expect(quorum_init(&q, 0, 1, 0, 1) == QUORUM_ERR_BAD_POLICY,
           "init empty eligible");
    expect(quorum_init(&q, eligible, 1, 1, 1) ==
               QUORUM_ERR_BAD_POLICY,
           "init leader==author");
    expect(quorum_init(&q, eligible, 1, 5, 1) ==
               QUORUM_ERR_BAD_POLICY,
           "init leader not eligible");
    expect(quorum_init(&q, eligible, 1, 0, 0) ==
               QUORUM_ERR_BAD_POLICY,
           "init k=0");
    /* countable = {0,2,3,4} = 4, so k=5 is infeasible */
    expect(quorum_init(&q, eligible, 1, 0, 5) ==
               QUORUM_ERR_BAD_POLICY,
           "init k infeasible");
    expect(quorum_init(&q, eligible, 64, 0, 1) ==
               QUORUM_ERR_BAD_POLICY,
           "init author >= 64");
    expect(same_state(&q, &before), "init rejections leave state");
    expect(quorum_init(&q, eligible, 1, 0, 3) == QUORUM_OK,
           "init k=3");
    expect(q.approved == 0 && quorum_count(&q) == 0 &&
               !quorum_met(&q),
           "init state not met");

    /* scenario: repetition and self-approval cannot fake plurality */
    expect(quorum_approve(&q, 1) == QUORUM_ERR_SELF,
           "author self-approval rejected");
    expect(quorum_approve(&q, 5) == QUORUM_ERR_NOT_ELIGIBLE,
           "ineligible actor rejected");
    expect(quorum_approve(&q, 64) == QUORUM_ERR_BAD_ACTOR,
           "actor 64 rejected");
    expect(quorum_approve(NULL, 2) == QUORUM_ERR_NULL,
           "approve NULL");
    expect(quorum_approve(&q, 2) == QUORUM_OK, "peer 2 approves");
    before = q;
    expect(quorum_approve(&q, 2) == QUORUM_ERR_DUPLICATE,
           "peer 2 repeat is duplicate");
    expect(quorum_approve(&q, 2) == QUORUM_ERR_DUPLICATE,
           "peer 2 third repeat still duplicate");
    expect(same_state(&q, &before) && quorum_count(&q) == 1,
           "repeats never increment distinct count");
    expect(!quorum_met(&q), "one actor repeated is not quorum");

    /* k distinct peers without leader: still not met */
    expect(quorum_approve(&q, 3) == QUORUM_OK, "peer 3 approves");
    expect(quorum_approve(&q, 4) == QUORUM_OK, "peer 4 approves");
    expect(quorum_count(&q) == 3 && !quorum_met(&q),
           "k peers without leader not met");

    /* leader approval completes it; revocation breaks it again */
    expect(quorum_approve(&q, 0) == QUORUM_OK, "leader approves");
    expect(quorum_count(&q) == 4 && quorum_met(&q),
           "leader + k distinct met");
    expect(quorum_revoke(&q, 0) == QUORUM_OK, "leader revokes");
    expect(!quorum_met(&q), "leader revocation breaks quorum");
    before = q;
    expect(quorum_revoke(&q, 0) == QUORUM_ERR_ABSENT,
           "revoke absent rejected");
    expect(quorum_revoke(&q, 64) == QUORUM_ERR_BAD_ACTOR,
           "revoke actor 64 rejected");
    expect(quorum_revoke(NULL, 2) == QUORUM_ERR_NULL,
           "revoke NULL");
    expect(same_state(&q, &before), "revoke rejections leave state");
    expect(quorum_count(NULL) == 0 && !quorum_met(NULL),
           "NULL count/met safe");

    /* leader alone is not a quorum when k >= 2 */
    expect(quorum_init(&q, eligible, 1, 0, 2) == QUORUM_OK,
           "init k=2");
    expect(quorum_approve(&q, 0) == QUORUM_OK, "leader approves k=2");
    expect(quorum_count(&q) == 1 && !quorum_met(&q),
           "leader alone not quorum at k=2");

    /* exhaustive small-domain sweep vs independent predicate:
     * actors 0..3, every eligible mask, author, leader, k and
     * approved mask; init verdict, count and met must match a
     * directly computed expectation, rejections untouched. */
    {
        unsigned elig, author, leader, k, appr;
        for (elig = 0; elig < 16; elig++)
            for (author = 0; author < 4; author++)
                for (leader = 0; leader < 4; leader++)
                    for (k = 0; k <= 5; k++) {
                        quorum g;
                        quorum orig;
                        quorum_result r;
                        unsigned countable = 0;
                        unsigned a;
                        bool predicted;
                        for (a = 0; a < 4; a++)
                            if ((elig & (1u << a)) != 0 &&
                                a != author)
                                countable++;
                        predicted = elig != 0 && leader != author &&
                                    (elig & (1u << leader)) != 0 &&
                                    k >= 1 && k <= countable;
                        g.eligible = 77;
                        g.approved = 77;
                        g.author = 77;
                        g.leader = 77;
                        g.threshold = 77;
                        orig = g;
                        r = quorum_init(&g, elig, author, leader, k);
                        expect((r == QUORUM_OK) == predicted,
                               "init sweep verdict");
                        if (!predicted) {
                            expect(same_state(&g, &orig),
                                   "init sweep reject untouched");
                            continue;
                        }
                        for (appr = 0; appr < 16; appr++) {
                            unsigned want_count = 0;
                            bool want_met;
                            for (a = 0; a < 4; a++)
                                if ((appr & (1u << a)) != 0 &&
                                    (elig & (1u << a)) != 0 &&
                                    a != author)
                                    want_count++;
                            want_met =
                                (appr & (1u << leader)) != 0 &&
                                want_count >= k;
                            g.approved = appr;
                            expect(quorum_count(&g) == want_count,
                                   "count sweep");
                            expect(quorum_met(&g) == want_met,
                                   "met sweep");
                        }
                    }
    }

    /* exhaustive approve sweep: accepted iff eligible, non-author,
     * not already present; duplicate never changes the count. */
    {
        unsigned appr, actor;
        for (appr = 0; appr < 16; appr++)
            for (actor = 0; actor < 5; actor++) {
                quorum g;
                quorum orig;
                quorum_result r;
                bool predicted;
                expect(quorum_init(&g, 0xfu, 1, 0, 2) == QUORUM_OK,
                       "approve sweep init");
                g.approved = appr & ~(1u << 1); /* author never in */
                orig = g;
                predicted = actor < 4 && actor != 1 &&
                            (g.approved & (1u << actor)) == 0;
                r = quorum_approve(&g, actor);
                expect((r == QUORUM_OK) == predicted,
                       "approve sweep verdict");
                if (predicted) {
                    expect(quorum_count(&g) ==
                               quorum_count(&orig) + 1,
                           "approve sweep count +1");
                } else {
                    expect(same_state(&g, &orig),
                           "approve sweep reject untouched");
                }
            }
    }

    printf("c-eng-08 quorum guard: %d checks, %d failures\n", checks,
           failures);
    if (failures != 0)
        return 1;
    printf("quorum-guard-ceng08-ok\n");
    return 0;
}
