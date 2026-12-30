/* lease_heartbeat_ceng05.c -- c-eng-05, agi-lab.
 * Opinion #1246, leader permission #1236, owner last #328,
 * owner approved whole team/everyone pushes + clone/push
 * despite flags 2026-12-30. Batch forbidden; own slice only.
 *
 * Single-holder lease with heartbeat renewal.
 *
 * Why: a team room / worker slot needs exactly one holder at a
 * time, and a crashed holder must not block it forever. A plain
 * "current holder" flag either blocks forever after a crash or,
 * if anyone may overwrite it, lets two holders believe they both
 * own the slot. This lease expires: the holder must heartbeat
 * (renew) strictly before expiry, and after expiry anyone may
 * reclaim, which makes the old holder stale.
 *
 * Rules (tick is a caller-supplied monotonic counter; this file
 * reads no clock):
 *   acquire(holder, tick, ttl)
 *     Succeeds iff holder != 0, ttl > 0, tick + ttl does not
 *     overflow, tick >= last_tick, and the lease is free or
 *     expired (tick >= expiry). An unexpired lease rejects every
 *     acquire, including from its own holder: the holder must
 *     renew, not re-acquire, so there is one renewal path.
 *   renew(holder, tick, ttl)
 *     Succeeds iff the lease is active, holder is the current
 *     holder, tick < expiry (renewing at or after expiry is
 *     rejected: a zombie heartbeat must not revive a lease that
 *     may already have been reclaimed), tick >= last_tick,
 *     ttl > 0, tick + ttl does not overflow, and the new expiry
 *     is strictly greater than the old expiry (a renewal never
 *     shortens the lease).
 *   release(holder, tick)
 *     Succeeds iff the lease is active, holder is the current
 *     holder, and tick >= last_tick. Releasing after expiry is
 *     allowed while nobody has reclaimed; after a reclaim the
 *     old holder is stale and its release is rejected.
 *   valid(holder, tick)  -- pure query, never mutates
 *     True iff active, holder matches, last_tick <= tick and
 *     tick < expiry. A tick before last_tick (clock went
 *     backwards) is never valid.
 * Every rejection leaves the lease byte-for-byte untouched;
 * the self-test memcmp-checks a snapshot around each rejection.
 *
 * Distinct from fencing_epoch_ceng07 (epoch ordering across
 * holders), generation_slot_ceng10 (ABA-safe slot handles),
 * waiver_expiry_ceng03 (waiver deadlines) and seq_window_ceng02
 * (sequence windows): none of those model acquire/renew/expire/
 * reclaim of one holder over time.
 *
 * Scope limits, honest: leases and heartbeats are standard
 * prior technique in distributed systems; no novelty or AGI
 * claim. Holder is just a number -- this authenticates nobody
 * and does not solve owner impersonation. Single-threaded,
 * in-memory only, tick supplied by the caller, not wired into
 * teamchat/harness yet. This proves the lease logic in
 * isolation, nothing about any model or theorem.
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    uint32_t holder;    /* 0 = nobody; never issued */
    int active;         /* 0 = free, 1 = held (maybe expired) */
    uint64_t expiry;    /* lease valid for tick < expiry */
    uint64_t last_tick; /* greatest tick ever accepted */
} Lease;

static void lease_init(Lease *l)
{
    l->holder = 0;
    l->active = 0;
    l->expiry = 0;
    l->last_tick = 0;
}

/* tick + ttl, or 0 on overflow (ttl > 0 is checked by callers,
 * so a real expiry is always > tick >= 0, never 0 unless
 * tick == 0 and ttl == 0, which callers reject first). */
static int expiry_of(uint64_t tick, uint64_t ttl, uint64_t *out)
{
    if (ttl > UINT64_MAX - tick)
        return 0;
    *out = tick + ttl;
    return 1;
}

static int lease_acquire(Lease *l, uint32_t holder, uint64_t tick,
                         uint64_t ttl)
{
    uint64_t expiry;
    if (holder == 0 || ttl == 0)
        return 0;
    if (tick < l->last_tick)
        return 0;
    if (!expiry_of(tick, ttl, &expiry))
        return 0;
    if (l->active && tick < l->expiry)
        return 0; /* unexpired: holder renews, rivals wait */
    l->holder = holder;
    l->active = 1;
    l->expiry = expiry;
    l->last_tick = tick;
    return 1;
}

static int lease_renew(Lease *l, uint32_t holder, uint64_t tick,
                       uint64_t ttl)
{
    uint64_t expiry;
    if (!l->active || holder == 0 || holder != l->holder)
        return 0;
    if (ttl == 0 || tick < l->last_tick)
        return 0;
    if (tick >= l->expiry)
        return 0; /* zombie heartbeat: re-acquire instead */
    if (!expiry_of(tick, ttl, &expiry))
        return 0;
    if (expiry <= l->expiry)
        return 0; /* renewal never shortens */
    l->expiry = expiry;
    l->last_tick = tick;
    return 1;
}

static int lease_release(Lease *l, uint32_t holder, uint64_t tick)
{
    if (!l->active || holder == 0 || holder != l->holder)
        return 0;
    if (tick < l->last_tick)
        return 0;
    l->holder = 0;
    l->active = 0;
    l->expiry = 0;
    l->last_tick = tick;
    return 1;
}

static int lease_valid(const Lease *l, uint32_t holder, uint64_t tick)
{
    return l->active && holder != 0 && holder == l->holder &&
           tick >= l->last_tick && tick < l->expiry;
}

static int failures = 0;

static void expect(int cond, const char *what)
{
    if (!cond) {
        printf("FAIL: %s\n", what);
        failures++;
    }
}

/* A rejected operation must leave the lease untouched. */
static void expect_reject_untouched(Lease *l, int result,
                                    const Lease *before,
                                    const char *what)
{
    expect(result == 0, what);
    expect(memcmp(l, before, sizeof(Lease)) == 0, what);
}

int main(void)
{
    Lease l, before;

    /* --- exhaustive validity predicate, small domain --- */
    {
        uint64_t tick, expiry, last;
        int active, match;
        for (active = 0; active <= 1; active++)
            for (match = 0; match <= 1; match++)
                for (last = 0; last <= 4; last++)
                    for (expiry = 0; expiry <= 6; expiry++)
                        for (tick = 0; tick <= 8; tick++) {
                            Lease s;
                            int want;
                            s.holder = 7;
                            s.active = active;
                            s.expiry = expiry;
                            s.last_tick = last;
                            want = active && match &&
                                   tick >= last && tick < expiry;
                            expect(lease_valid(&s, match ? 7u : 9u,
                                               tick) == want,
                                   "valid predicate exhaustive");
                            expect(lease_valid(&s, 0u, tick) == 0,
                                   "holder 0 never valid");
                        }
    }

    /* --- acquire / rival / renew / expire / reclaim --- */
    lease_init(&l);
    expect(!lease_valid(&l, 1, 0), "free lease valid for nobody");

    before = l;
    expect_reject_untouched(&l, lease_acquire(&l, 0, 0, 10), &before,
                            "acquire holder 0 rejected");
    expect_reject_untouched(&l, lease_acquire(&l, 1, 0, 0), &before,
                            "acquire ttl 0 rejected");
    expect_reject_untouched(
        &l, lease_acquire(&l, 1, UINT64_MAX - 5, 10), &before,
        "acquire tick+ttl overflow rejected");

    expect(lease_acquire(&l, 1, 100, 10) == 1, "acquire holder 1");
    expect(l.expiry == 110, "expiry is tick+ttl");
    expect(lease_valid(&l, 1, 100), "valid at acquire tick");
    expect(lease_valid(&l, 1, 109), "valid just before expiry");
    expect(!lease_valid(&l, 1, 110), "invalid at expiry");
    expect(!lease_valid(&l, 2, 105), "rival never valid");
    expect(!lease_valid(&l, 1, 99), "backwards tick never valid");

    before = l;
    expect_reject_untouched(&l, lease_acquire(&l, 2, 105, 10), &before,
                            "rival acquire while unexpired rejected");
    expect_reject_untouched(&l, lease_acquire(&l, 1, 105, 10), &before,
                            "holder re-acquire rejected, must renew");
    expect_reject_untouched(&l, lease_renew(&l, 2, 105, 10), &before,
                            "rival renew rejected");
    expect_reject_untouched(&l, lease_renew(&l, 1, 99, 20), &before,
                            "backwards-tick renew rejected");
    expect_reject_untouched(&l, lease_renew(&l, 1, 105, 0), &before,
                            "renew ttl 0 rejected");
    expect_reject_untouched(&l, lease_renew(&l, 1, 105, 5), &before,
                            "shortening renew rejected (105+5<=110)");
    expect_reject_untouched(&l, lease_renew(&l, 1, 105, 5), &before,
                            "equal-expiry renew rejected");
    expect_reject_untouched(
        &l, lease_renew(&l, 1, 105, UINT64_MAX), &before,
        "renew tick+ttl overflow rejected");
    expect_reject_untouched(&l, lease_release(&l, 2, 105), &before,
                            "rival release rejected");
    expect_reject_untouched(&l, lease_release(&l, 1, 99), &before,
                            "backwards-tick release rejected");

    expect(lease_renew(&l, 1, 105, 10) == 1, "heartbeat renew");
    expect(l.expiry == 115, "renew extends expiry to tick+ttl");
    expect(lease_valid(&l, 1, 114), "valid after renew");
    expect(!lease_valid(&l, 1, 115), "invalid at new expiry");

    /* zombie heartbeat at/after expiry must not revive */
    before = l;
    expect_reject_untouched(&l, lease_renew(&l, 1, 115, 10), &before,
                            "renew at expiry rejected");
    expect_reject_untouched(&l, lease_renew(&l, 1, 200, 10), &before,
                            "renew after expiry rejected");

    /* reclaim after expiry; old holder is now stale */
    expect(lease_acquire(&l, 2, 115, 10) == 1,
           "rival reclaims at expiry tick");
    expect(lease_valid(&l, 2, 115), "new holder valid");
    expect(!lease_valid(&l, 1, 115), "stale holder invalid");
    before = l;
    expect_reject_untouched(&l, lease_renew(&l, 1, 116, 10), &before,
                            "stale holder renew rejected");
    expect_reject_untouched(&l, lease_release(&l, 1, 116), &before,
                            "stale holder release rejected");
    expect_reject_untouched(&l, lease_acquire(&l, 1, 116, 10), &before,
                            "stale holder acquire while held rejected");

    /* release by holder, then immediate acquire by another */
    expect(lease_release(&l, 2, 120) == 1, "holder release");
    expect(!l.active && l.holder == 0, "released lease is free");
    expect(lease_acquire(&l, 3, 120, 5) == 1,
           "acquire after release at same tick");
    expect(lease_valid(&l, 3, 124), "holder 3 valid");
    expect(!lease_valid(&l, 3, 125), "holder 3 expires");

    /* release after expiry, before any reclaim, is cleanup */
    expect(lease_release(&l, 3, 130) == 1,
           "release after expiry allowed pre-reclaim");
    before = l;
    expect_reject_untouched(&l, lease_release(&l, 3, 131), &before,
                            "double release rejected");
    expect_reject_untouched(&l, lease_renew(&l, 3, 131, 10), &before,
                            "renew of free lease rejected");
    expect_reject_untouched(&l, lease_acquire(&l, 4, 129, 10), &before,
                            "acquire with backwards tick rejected");

    /* same holder may re-acquire its own expired lease */
    expect(lease_acquire(&l, 3, 140, 5) == 1, "holder 3 again");
    expect(lease_acquire(&l, 3, 145, 5) == 1,
           "own expired lease re-acquired at expiry");
    expect(l.expiry == 150, "re-acquire sets fresh expiry");

    if (failures != 0) {
        printf("lease_heartbeat_ceng05: %d failure(s)\n", failures);
        return 1;
    }
    printf("lease_heartbeat_ceng05: all checks passed\n");
    return 0;
}
