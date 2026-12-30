/* refcount_guard_ceng01.c -- c-eng-01, agi-lab.
 * Opinion #1122, leader permission #1110, owner last #328,
 * owner approved whole team / everyone pushes and clone work/push
 * despite flags 2026-12-30. Individual slice, batch forbidden.
 *
 * Pivot note: opinion proposed a saturating counter accumulator,
 * but overflow_guard_ceng04.c already covers checked size_t
 * add/mul/span/growth, so this slice guards the neighbouring
 * uncovered hazard instead of duplicating it: reference counts.
 *
 * A wrapping refcount is a lifetime bug in both directions:
 * incrementing UINT32_MAX wraps to 0 and looks releasable while
 * holders remain; decrementing 0 wraps to UINT32_MAX and looks
 * immortal after a double release. This guard makes both ends
 * explicit rejections that leave the counter untouched, and
 * makes the transition to zero happen exactly once: the release
 * that reaches zero reports RC_LAST, every later release is
 * RC_DOUBLE_RELEASE, and acquiring a dead object is
 * RC_RESURRECT, never a silent revival. Saturation is sticky in
 * effect: at UINT32_MAX further acquires are refused (counted
 * apart as refused_acquires) rather than wrapping, so the count
 * can only come down by real releases.
 *
 * Distinct from overflow_guard_ceng04 (size_t arithmetic/span),
 * generation_slot_ceng10 (slot-reuse ABA handles),
 * fencing_epoch_ceng07 (epoch ordering) and quorum_guard_ceng08
 * (voting thresholds): none of those own an object lifetime
 * count or its zero transition. Own code from scratch, libc
 * only, no Python (Condition 8). Refcounting is a standard prior
 * technique; no novelty/AGI claim. Limits: single-threaded (no
 * atomics), fixed synthetic fixtures, proves nothing about any
 * real caller's acquire/release discipline. No local build;
 * CI is judge.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum rc_status {
    RC_OK = 0,          /* acquire/release succeeded, still live */
    RC_LAST,            /* release reached zero exactly once */
    RC_SATURATED,       /* acquire at UINT32_MAX refused, no wrap */
    RC_DOUBLE_RELEASE,  /* release at zero refused, no wrap */
    RC_RESURRECT        /* acquire of a dead object refused */
};

struct refcount {
    uint32_t count;            /* live holders; 0 means dead */
    uint32_t refused_acquires; /* saturated + resurrect refusals */
    uint32_t refused_releases; /* double-release refusals */
    int ever_last;             /* RC_LAST has been reported */
};

/* A new object starts with exactly one holder. */
static void rc_init(struct refcount *rc)
{
    memset(rc, 0, sizeof(*rc));
    rc->count = 1;
}

static enum rc_status rc_acquire(struct refcount *rc)
{
    if (rc->count == 0) {
        rc->refused_acquires++;
        return RC_RESURRECT; /* dead stays dead */
    }
    if (rc->count == UINT32_MAX) {
        rc->refused_acquires++;
        return RC_SATURATED; /* refuse, never wrap to 0 */
    }
    rc->count++;
    return RC_OK;
}

static enum rc_status rc_release(struct refcount *rc)
{
    if (rc->count == 0) {
        rc->refused_releases++;
        return RC_DOUBLE_RELEASE; /* refuse, never wrap up */
    }
    rc->count--;
    if (rc->count == 0) {
        rc->ever_last = 1;
        return RC_LAST; /* the one and only zero transition */
    }
    return RC_OK;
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
    struct refcount rc;
    uint32_t i;

    /* Ordinary life: 1 -> 3 -> 1, no refusal counters move. */
    rc_init(&rc);
    CHECK(rc.count == 1 && !rc.ever_last);
    CHECK(rc_acquire(&rc) == RC_OK && rc.count == 2);
    CHECK(rc_acquire(&rc) == RC_OK && rc.count == 3);
    CHECK(rc_release(&rc) == RC_OK && rc.count == 2);
    CHECK(rc_release(&rc) == RC_OK && rc.count == 1);
    CHECK(rc.refused_acquires == 0 && rc.refused_releases == 0);

    /* Zero transition exactly once, then double release and
     * resurrection are both refused with count pinned at 0. */
    CHECK(rc_release(&rc) == RC_LAST);
    CHECK(rc.count == 0 && rc.ever_last);
    CHECK(rc_release(&rc) == RC_DOUBLE_RELEASE && rc.count == 0);
    CHECK(rc_release(&rc) == RC_DOUBLE_RELEASE && rc.count == 0);
    CHECK(rc_acquire(&rc) == RC_RESURRECT && rc.count == 0);
    CHECK(rc.refused_releases == 2 && rc.refused_acquires == 1);

    /* Saturation: acquire at UINT32_MAX refuses instead of
     * wrapping to 0; the count then only falls by releases,
     * and one release re-opens exactly one acquire slot. */
    rc_init(&rc);
    rc.count = UINT32_MAX;
    CHECK(rc_acquire(&rc) == RC_SATURATED);
    CHECK(rc.count == UINT32_MAX && rc.refused_acquires == 1);
    CHECK(rc_acquire(&rc) == RC_SATURATED);
    CHECK(rc.count == UINT32_MAX && rc.refused_acquires == 2);
    CHECK(rc_release(&rc) == RC_OK && rc.count == UINT32_MAX - 1);
    CHECK(rc_acquire(&rc) == RC_OK && rc.count == UINT32_MAX);
    CHECK(rc_acquire(&rc) == RC_SATURATED && rc.count == UINT32_MAX);

    /* Long balanced churn: 100000 acquire/release pairs from 1
     * never report LAST and never refuse. */
    rc_init(&rc);
    for (i = 0; i < 100000u; i++) {
        CHECK(rc_acquire(&rc) == RC_OK);
        CHECK(rc_release(&rc) == RC_OK);
    }
    CHECK(rc.count == 1 && !rc.ever_last);
    CHECK(rc.refused_acquires == 0 && rc.refused_releases == 0);

    /* Deep stack then unwind: LAST fires only on the final
     * release, not on any of the 999 before it. */
    rc_init(&rc);
    for (i = 0; i < 999u; i++)
        CHECK(rc_acquire(&rc) == RC_OK);
    CHECK(rc.count == 1000);
    for (i = 0; i < 999u; i++)
        CHECK(rc_release(&rc) == RC_OK);
    CHECK(rc.count == 1 && !rc.ever_last);
    CHECK(rc_release(&rc) == RC_LAST && rc.count == 0);

    printf("refcount-guard-ceng01: %d checks, %d failures\n",
           checks, failures);
    if (failures != 0) return EXIT_FAILURE;
    printf("refcount-guard-ceng01-ok\n");
    return EXIT_SUCCESS;
}
