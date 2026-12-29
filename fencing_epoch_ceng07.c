/*
 * fencing_epoch_ceng07.c -- c-eng-07 (agi-lab, opinion #995,
 * leader permission brainGAS #992, owner approved clone/push
 * 2026-12-30, owner last #328 no new order)
 *
 * Monotonic fencing-epoch guard, own-written from scratch
 * (Condition 8). Fencing tokens / monotonic epochs are standard
 * prior technique; no novelty or AGI claim is made for this file.
 *
 * Why: the waiver slices guard who may waive a warning, the verdict
 * slice guards how findings compose, retry/token-bucket guard rate.
 * None guards a stale writer: an agent authorised in an older
 * rotation, waking late, writing as if it were still current. A
 * green head does not stop that. This guard makes authorisation
 * carry an epoch and rejects writes that are not from the current
 * epoch, in strictly increasing sequence order within that epoch.
 *
 * Contract:
 *  - Epoch 0 is the invalid/uninitialised sentinel; init rejects it.
 *  - A write is accepted iff its epoch equals the current epoch,
 *    its seq is >= 1, and (no seq accepted yet this epoch, or seq
 *    is strictly greater than the last accepted seq). Replay of an
 *    accepted (epoch, seq) and seq rollback are therefore rejected.
 *  - Stale-epoch (older) and future-epoch (newer, not yet advanced
 *    to) writes are both rejected, with distinct codes.
 *  - Epoch advance is leader-only and exactly +1: same, backwards
 *    and skipped epochs are rejected. Advancing resets seq state,
 *    so the new epoch starts its own sequence from 1.
 *  - UINT64_MAX epoch cannot advance (refused, never wraps to 0,
 *    which would alias the invalid sentinel); UINT64_MAX seq is
 *    accepted once and then nothing can follow it in that epoch.
 *  - On every rejection the guard state is left byte-identical, so
 *    a caller ignoring the return value keeps the old state.
 *
 * Limits: the leader bit is caller-asserted -- this file proves the
 * epoch/seq state machine, not that the caller really is the
 * leader, and not persistence across restarts (a restarted guard
 * must reload its epoch, or stale writers look current again).
 * Synthetic fixtures only; no real rotation is wired through it yet.
 */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef enum {
    FENCE_OK = 0,
    FENCE_ERR_NULL,
    FENCE_ERR_BAD_EPOCH,     /* epoch 0 at init */
    FENCE_ERR_STALE_EPOCH,   /* write epoch < current epoch */
    FENCE_ERR_FUTURE_EPOCH,  /* write epoch > current epoch */
    FENCE_ERR_BAD_SEQ,       /* seq 0 */
    FENCE_ERR_REPLAY,        /* seq <= last accepted seq this epoch */
    FENCE_ERR_NOT_LEADER,    /* advance without leader bit */
    FENCE_ERR_EPOCH_STEP,    /* advance target != current + 1 */
    FENCE_ERR_OVERFLOW       /* advance from UINT64_MAX epoch */
} fence_result;

typedef struct {
    uint64_t epoch;    /* current epoch, >= 1 once initialised */
    uint64_t last_seq; /* last accepted seq this epoch, 0 if none */
    bool has_seq;      /* whether any seq was accepted this epoch */
} fence;

static fence_result fence_init(fence *f, uint64_t epoch)
{
    if (f == NULL)
        return FENCE_ERR_NULL;
    if (epoch == 0)
        return FENCE_ERR_BAD_EPOCH;
    f->epoch = epoch;
    f->last_seq = 0;
    f->has_seq = false;
    return FENCE_OK;
}

static fence_result fence_write(fence *f, uint64_t epoch, uint64_t seq)
{
    if (f == NULL)
        return FENCE_ERR_NULL;
    if (epoch < f->epoch)
        return FENCE_ERR_STALE_EPOCH;
    if (epoch > f->epoch)
        return FENCE_ERR_FUTURE_EPOCH;
    if (seq == 0)
        return FENCE_ERR_BAD_SEQ;
    if (f->has_seq && seq <= f->last_seq)
        return FENCE_ERR_REPLAY;
    f->last_seq = seq;
    f->has_seq = true;
    return FENCE_OK;
}

static fence_result fence_advance(fence *f, bool is_leader,
                                  uint64_t new_epoch)
{
    if (f == NULL)
        return FENCE_ERR_NULL;
    if (!is_leader)
        return FENCE_ERR_NOT_LEADER;
    if (f->epoch == UINT64_MAX)
        return FENCE_ERR_OVERFLOW;
    if (new_epoch != f->epoch + 1)
        return FENCE_ERR_EPOCH_STEP;
    f->epoch = new_epoch;
    f->last_seq = 0;
    f->has_seq = false;
    return FENCE_OK;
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

static bool same_state(const fence *a, const fence *b)
{
    return a->epoch == b->epoch && a->last_seq == b->last_seq &&
           a->has_seq == b->has_seq;
}

int main(void)
{
    fence f;
    fence before;

    /* init discipline */
    expect(fence_init(NULL, 1) == FENCE_ERR_NULL, "init NULL");
    f.epoch = 7;
    f.last_seq = 9;
    f.has_seq = true;
    before = f;
    expect(fence_init(&f, 0) == FENCE_ERR_BAD_EPOCH, "init epoch 0");
    expect(same_state(&f, &before), "init epoch 0 leaves state");
    expect(fence_init(&f, 1) == FENCE_OK, "init epoch 1");
    expect(f.epoch == 1 && f.last_seq == 0 && !f.has_seq,
           "init state");

    /* scenario: stale writer after advance (opinion #995 case) */
    expect(fence_write(&f, 1, 10) == FENCE_OK, "epoch1 seq10");
    expect(fence_write(&f, 1, 10) == FENCE_ERR_REPLAY,
           "replay epoch1 seq10");
    expect(fence_write(&f, 1, 9) == FENCE_ERR_REPLAY,
           "rollback epoch1 seq9");
    expect(fence_write(&f, 2, 1) == FENCE_ERR_FUTURE_EPOCH,
           "future epoch2 before advance");
    expect(fence_advance(&f, false, 2) == FENCE_ERR_NOT_LEADER,
           "advance without leader");
    expect(fence_advance(&f, true, 3) == FENCE_ERR_EPOCH_STEP,
           "advance skipping epoch2");
    expect(fence_advance(&f, true, 1) == FENCE_ERR_EPOCH_STEP,
           "advance to same epoch");
    expect(fence_advance(&f, true, 2) == FENCE_OK, "advance to 2");
    expect(f.epoch == 2 && f.last_seq == 0 && !f.has_seq,
           "advance resets seq");
    before = f;
    expect(fence_write(&f, 1, 11) == FENCE_ERR_STALE_EPOCH,
           "stale epoch1 writer after advance");
    expect(same_state(&f, &before), "stale write leaves state");
    expect(fence_write(&f, 0, 1) == FENCE_ERR_STALE_EPOCH,
           "epoch 0 write is stale");
    expect(fence_write(&f, 3, 1) == FENCE_ERR_FUTURE_EPOCH,
           "future epoch3 write");
    expect(fence_write(&f, 2, 0) == FENCE_ERR_BAD_SEQ,
           "seq 0 rejected");
    expect(fence_write(&f, 2, 1) == FENCE_OK,
           "new epoch seq restarts at 1");
    expect(fence_write(&f, 2, 1) == FENCE_ERR_REPLAY,
           "replay in new epoch");
    expect(fence_write(NULL, 2, 2) == FENCE_ERR_NULL, "write NULL");
    expect(fence_advance(NULL, true, 3) == FENCE_ERR_NULL,
           "advance NULL");

    /* boundaries: UINT64_MAX epoch / seq never wrap */
    expect(fence_init(&f, UINT64_MAX) == FENCE_OK, "init max epoch");
    before = f;
    expect(fence_advance(&f, true, 0) == FENCE_ERR_OVERFLOW,
           "advance from max epoch refused, no wrap to 0");
    expect(same_state(&f, &before), "overflow advance leaves state");
    expect(fence_write(&f, UINT64_MAX, UINT64_MAX) == FENCE_OK,
           "max seq accepted once");
    expect(fence_write(&f, UINT64_MAX, UINT64_MAX) ==
               FENCE_ERR_REPLAY,
           "max seq replay rejected");
    expect(fence_write(&f, UINT64_MAX - 1, 1) ==
               FENCE_ERR_STALE_EPOCH,
           "epoch below max is stale");

    /* exhaustive small-domain write sweep vs independent predicate */
    {
        uint64_t cur, wepoch, seq, last;
        int has;
        for (cur = 1; cur <= 3; cur++)
            for (has = 0; has <= 1; has++)
                for (last = 0; last <= 3; last++)
                    for (wepoch = 0; wepoch <= 4; wepoch++)
                        for (seq = 0; seq <= 4; seq++) {
                            fence g;
                            fence orig;
                            fence_result r;
                            bool predicted;
                            g.epoch = cur;
                            g.has_seq = has != 0;
                            g.last_seq = has ? last : 0;
                            orig = g;
                            predicted = wepoch == cur && seq >= 1 &&
                                        (!g.has_seq || seq > g.last_seq);
                            r = fence_write(&g, wepoch, seq);
                            expect((r == FENCE_OK) == predicted,
                                   "write sweep verdict");
                            if (predicted) {
                                expect(g.epoch == cur &&
                                           g.has_seq &&
                                           g.last_seq == seq,
                                       "write sweep accept state");
                            } else {
                                expect(same_state(&g, &orig),
                                       "write sweep reject untouched");
                            }
                        }
    }

    /* exhaustive small-domain advance sweep vs independent predicate */
    {
        uint64_t cur, target;
        int leader;
        for (cur = 1; cur <= 3; cur++)
            for (leader = 0; leader <= 1; leader++)
                for (target = 0; target <= 5; target++) {
                    fence g;
                    fence orig;
                    fence_result r;
                    bool predicted;
                    g.epoch = cur;
                    g.last_seq = 5;
                    g.has_seq = true;
                    orig = g;
                    predicted = leader != 0 && target == cur + 1;
                    r = fence_advance(&g, leader != 0, target);
                    expect((r == FENCE_OK) == predicted,
                           "advance sweep verdict");
                    if (predicted) {
                        expect(g.epoch == target && !g.has_seq &&
                                   g.last_seq == 0,
                               "advance sweep accept state");
                    } else {
                        expect(same_state(&g, &orig),
                               "advance sweep reject untouched");
                    }
                }
    }

    printf("c-eng-07 fencing epoch: %d checks, %d failures\n",
           checks, failures);
    if (failures != 0)
        return 1;
    printf("fencing-epoch-ceng07-ok\n");
    return 0;
}
