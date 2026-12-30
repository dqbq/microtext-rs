/* circuit_breaker_ceng03.c -- c-eng-03, agi-lab.
 * Opinion #1178, leader permission #1169, owner approved whole
 * team / everyone pushes and explicitly approved clone work/push
 * despite flags 2026-12-30. Individual slice, batch forbidden.
 *
 * When a downstream keeps failing, retrying every call wastes the
 * caller's budget and hammers the thing that is already down.
 * This guard counts *consecutive* failures while CLOSED; at the
 * configured threshold it trips OPEN and refuses calls until a
 * caller-supplied cooldown tick. At/after that tick exactly one
 * probe call is admitted (HALF_OPEN): a second concurrent probe
 * is refused, probe success closes the breaker and clears the
 * failure streak, probe failure re-opens it for a fresh cooldown
 * measured from the failure tick. A success while CLOSED clears
 * the streak, so isolated failures separated by successes never
 * trip it.
 *
 * Time is a caller-supplied int64 tick (no wall clock, fully
 * deterministic). Non-monotonic ticks are refused untouched --
 * a clock going backwards must not resurrect a cooldown early.
 * open_until saturates at INT64_MAX instead of overflowing.
 * Recording a result while OPEN (no probe was admitted) or
 * before init is refused untouched, apart from the rejection
 * counter on a live guard. Trip/rejection counters saturate at
 * UINT32_MAX instead of wrapping.
 *
 * Distinct from retry_budget_ceng08 (how many attempts one
 * operation may make), token_bucket_ceng04 (call rate),
 * hysteresis_guard_ceng02 (two-threshold output state) and
 * quorum_guard_ceng08 (voting): none of those own a
 * closed/open/half-open admission state with a single probe.
 * Own code from scratch, libc only, no Python. Circuit-breaker
 * admission is a standard prior technique; under Condition 8 it
 * is infrastructure guarding, not a model mechanism, and no
 * novelty/AGI claim is made. Limits: single-threaded, caller
 * owns tick units and must record every admitted call's result
 * (a forgotten probe wedges HALF_OPEN by design), fixed
 * synthetic fixtures, proves nothing about any real downstream.
 * No local build; CI is judge.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum cb_state { CB_CLOSED = 0, CB_OPEN = 1, CB_HALF_OPEN = 2 };

struct circuit_breaker {
    uint32_t threshold;    /* consecutive failures that trip it */
    int64_t cooldown;      /* ticks OPEN before a probe is due */
    int state;             /* enum cb_state */
    int valid;             /* a configuration was accepted */
    uint32_t failures;     /* current consecutive-failure streak */
    int64_t open_until;    /* first tick a probe may be admitted */
    int64_t last_tick;     /* last accepted tick (monotonicity) */
    int have_tick;         /* last_tick is meaningful */
    uint32_t trips;        /* times it opened, saturating */
    uint32_t rejected;     /* refused calls/results, saturating */
};

static void sat_inc(uint32_t *p)
{
    if (*p != UINT32_MAX)
        (*p)++;
}

/* Accept only threshold >= 1 and cooldown > 0. A refused config
 * on a live guard leaves it running with its old settings; on a
 * never-initialised struct it writes nothing. A successful
 * (re)config starts CLOSED with a clear streak. */
static int cb_init(struct circuit_breaker *cb, uint32_t threshold,
                   int64_t cooldown)
{
    if (threshold == 0 || cooldown <= 0) {
        if (cb->valid)
            sat_inc(&cb->rejected);
        return -1;
    }
    memset(cb, 0, sizeof(*cb));
    cb->threshold = threshold;
    cb->cooldown = cooldown;
    cb->state = CB_CLOSED;
    cb->valid = 1;
    return 0;
}

/* Shared tick gate: refuse uninitialised guards and backwards
 * ticks without touching state. On accept, remember the tick. */
static int cb_tick(struct circuit_breaker *cb, int64_t now)
{
    if (!cb->valid)
        return -1;
    if (cb->have_tick && now < cb->last_tick) {
        sat_inc(&cb->rejected);
        return -1;
    }
    cb->last_tick = now;
    cb->have_tick = 1;
    return 0;
}

static void cb_open(struct circuit_breaker *cb, int64_t now)
{
    cb->state = CB_OPEN;
    cb->open_until = (now > INT64_MAX - cb->cooldown)
                         ? INT64_MAX
                         : now + cb->cooldown;
    sat_inc(&cb->trips);
}

/* May a call proceed at tick `now`? 1 = admitted, 0 = refused
 * by an OPEN breaker (or a probe already in flight), -1 =
 * uninitialised / backwards tick. Admitting the probe moves
 * OPEN -> HALF_OPEN, so no second probe can slip in. */
static int cb_allow(struct circuit_breaker *cb, int64_t now)
{
    if (cb_tick(cb, now) != 0)
        return -1;
    if (cb->state == CB_CLOSED)
        return 1;
    if (cb->state == CB_OPEN && now >= cb->open_until) {
        cb->state = CB_HALF_OPEN;
        return 1;
    }
    sat_inc(&cb->rejected);
    return 0;
}

/* Record an admitted call's success. CLOSED: clears the streak.
 * HALF_OPEN: probe passed, close. OPEN: no call was admitted,
 * so this is misuse -- refused, state untouched. */
static int cb_success(struct circuit_breaker *cb, int64_t now)
{
    if (cb_tick(cb, now) != 0)
        return -1;
    if (cb->state == CB_OPEN) {
        sat_inc(&cb->rejected);
        return -1;
    }
    cb->state = CB_CLOSED;
    cb->failures = 0;
    return 0;
}

/* Record an admitted call's failure. CLOSED: extend the streak
 * and trip at the threshold. HALF_OPEN: probe failed, re-open
 * for a fresh cooldown from `now`. OPEN: misuse, refused. */
static int cb_failure(struct circuit_breaker *cb, int64_t now)
{
    if (cb_tick(cb, now) != 0)
        return -1;
    if (cb->state == CB_OPEN) {
        sat_inc(&cb->rejected);
        return -1;
    }
    if (cb->state == CB_HALF_OPEN) {
        sat_inc(&cb->failures);
        cb_open(cb, now);
        return 0;
    }
    sat_inc(&cb->failures);
    if (cb->failures >= cb->threshold)
        cb_open(cb, now);
    return 0;
}

static int checks = 0;
static int failures = 0;

#define CHECK(cond)                                                     \
    do {                                                                \
        checks++;                                                       \
        if (!(cond)) {                                                  \
            failures++;                                                 \
            printf("FAIL line %d: %s\n", __LINE__, #cond);              \
        }                                                               \
    } while (0)

int main(void)
{
    struct circuit_breaker cb;

    /* Uninitialised: everything refused, nothing written. Bad
     * first configs write nothing either. */
    memset(&cb, 0, sizeof(cb));
    CHECK(cb_allow(&cb, 0) == -1 && cb_success(&cb, 0) == -1);
    CHECK(cb_failure(&cb, 0) == -1 && !cb.valid && cb.rejected == 0);
    CHECK(cb_init(&cb, 0, 10) == -1 && !cb.valid);
    CHECK(cb_init(&cb, 3, 0) == -1 && !cb.valid);
    CHECK(cb_init(&cb, 3, -5) == -1 && !cb.valid);

    /* Threshold 3, cooldown 10. Isolated failures separated by
     * a success never trip: streak clears on success. */
    CHECK(cb_init(&cb, 3, 10) == 0 && cb.state == CB_CLOSED);
    CHECK(cb_allow(&cb, 100) == 1 && cb_failure(&cb, 100) == 0);
    CHECK(cb_allow(&cb, 101) == 1 && cb_failure(&cb, 101) == 0);
    CHECK(cb.failures == 2 && cb.state == CB_CLOSED && cb.trips == 0);
    CHECK(cb_allow(&cb, 102) == 1 && cb_success(&cb, 102) == 0);
    CHECK(cb.failures == 0 && cb.state == CB_CLOSED);

    /* Three consecutive failures trip it at the third. */
    CHECK(cb_failure(&cb, 103) == 0 && cb_failure(&cb, 104) == 0);
    CHECK(cb.state == CB_CLOSED);
    CHECK(cb_failure(&cb, 105) == 0);
    CHECK(cb.state == CB_OPEN && cb.trips == 1 && cb.open_until == 115);

    /* OPEN refuses calls before the cooldown tick, and results
     * recorded with no admitted call are misuse, untouched. */
    CHECK(cb_allow(&cb, 105) == 0 && cb_allow(&cb, 114) == 0);
    CHECK(cb_success(&cb, 114) == -1 && cb.state == CB_OPEN);
    CHECK(cb_failure(&cb, 114) == -1 && cb.open_until == 115);
    CHECK(cb.rejected == 4);

    /* Backwards tick refused untouched, even past cooldown. */
    CHECK(cb_allow(&cb, 50) == -1 && cb.state == CB_OPEN);
    CHECK(cb.rejected == 5 && cb.last_tick == 114);

    /* At the cooldown tick exactly one probe is admitted; a
     * second is refused while the probe is in flight. */
    CHECK(cb_allow(&cb, 115) == 1 && cb.state == CB_HALF_OPEN);
    CHECK(cb_allow(&cb, 115) == 0 && cb_allow(&cb, 200) == 0);

    /* Probe failure re-opens for a fresh cooldown from the
     * failure tick, not from the original trip. */
    CHECK(cb_failure(&cb, 200) == 0);
    CHECK(cb.state == CB_OPEN && cb.trips == 2 && cb.open_until == 210);
    CHECK(cb_allow(&cb, 209) == 0);
    CHECK(cb_allow(&cb, 210) == 1 && cb.state == CB_HALF_OPEN);

    /* Probe success closes and clears the streak fully. */
    CHECK(cb_success(&cb, 211) == 0);
    CHECK(cb.state == CB_CLOSED && cb.failures == 0);
    CHECK(cb_allow(&cb, 211) == 1);

    /* A refused reconfig leaves the live guard untouched. */
    CHECK(cb_init(&cb, 0, 10) == -1);
    CHECK(cb.valid && cb.threshold == 3 && cb.state == CB_CLOSED);

    /* Threshold 1 trips on the first failure; cooldown near
     * INT64_MAX saturates open_until instead of overflowing,
     * and the probe is due exactly at INT64_MAX. */
    CHECK(cb_init(&cb, 1, 10) == 0);
    CHECK(cb_failure(&cb, INT64_MAX - 3) == 0);
    CHECK(cb.state == CB_OPEN && cb.open_until == INT64_MAX);
    CHECK(cb_allow(&cb, INT64_MAX - 1) == 0);
    CHECK(cb_allow(&cb, INT64_MAX) == 1 && cb.state == CB_HALF_OPEN);
    CHECK(cb_success(&cb, INT64_MAX) == 0 && cb.state == CB_CLOSED);

    /* Trip counter saturates instead of wrapping. */
    CHECK(cb_init(&cb, 1, 1) == 0);
    cb.trips = UINT32_MAX;
    CHECK(cb_failure(&cb, 0) == 0 && cb.trips == UINT32_MAX);
    CHECK(cb.state == CB_OPEN && cb.open_until == 1);

    if (failures != 0) {
        printf("circuit_breaker_ceng03: %d/%d checks FAILED\n",
               failures, checks);
        return EXIT_FAILURE;
    }
    printf("circuit_breaker_ceng03: all %d checks passed\n", checks);
    return EXIT_SUCCESS;
}
