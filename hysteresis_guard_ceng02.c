/* hysteresis_guard_ceng02.c -- c-eng-02, agi-lab.
 * Opinion #1142, leader permission #1138, owner approved whole
 * team / everyone pushes and explicitly approved clone work/push
 * despite flags 2026-12-30. Individual slice, batch forbidden.
 *
 * A single-threshold switch flaps: a signal hovering at the trip
 * point toggles the output on every sample, and every toggle can
 * start/stop real work. This guard requires two thresholds with
 * a strict deadband between them (low < high): the output turns
 * ON only at value >= high, turns OFF only at value <= low, and
 * holds its previous state for every value strictly inside the
 * band. Oscillation inside the band therefore causes zero
 * transitions, however long it lasts.
 *
 * Refusals leave state untouched: a configuration with
 * low >= high is rejected without modifying the struct (so a
 * live guard keeps its old thresholds), and updating a guard
 * that was never successfully initialised is rejected rather
 * than guessed at. Comparisons only -- no arithmetic on the
 * sample -- so INT64_MIN/INT64_MAX samples cannot overflow.
 * The transition counter saturates at UINT32_MAX instead of
 * wrapping to a small, misleading number.
 *
 * Distinct from lean threshold-observation boundary work (what
 * one threshold can observe, in Lean), token_bucket_ceng04
 * (rate limiting), retry_budget_ceng08 (attempt budgets) and
 * quorum_guard_ceng08 (voting): none of those own a two-
 * threshold output state or its deadband. Own code from
 * scratch, libc only, no Python. Hysteresis / Schmitt-trigger
 * switching is a standard prior technique; under Condition 8
 * it is infrastructure guarding, not a model mechanism, and no
 * novelty/AGI claim is made. Limits: single-threaded, integer
 * samples only (caller scales), fixed synthetic fixtures,
 * proves nothing about any real signal or actuator. No local
 * build; CI is judge.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct hysteresis {
    int64_t low;           /* turn OFF at value <= low */
    int64_t high;          /* turn ON at value >= high */
    int on;                /* current output state */
    int valid;             /* a configuration was accepted */
    uint32_t transitions;  /* output flips, saturating */
    uint32_t rejected;     /* refused configs/updates */
};

/* Accept a configuration only with a strict deadband. On
 * refusal the struct is left exactly as it was, apart from the
 * rejection counter when it already holds a live guard; a
 * never-initialised struct passed with a bad config stays
 * untouched so the caller can see nothing was half-written.
 * Returns 0 on success, -1 on refusal. A successful (re)config
 * starts OFF: the caller must drive a sample >= high to turn
 * on, never inheriting a stale ON from old thresholds. */
static int hyst_init(struct hysteresis *h, int64_t low, int64_t high)
{
    if (low >= high) {
        if (h->valid && h->rejected != UINT32_MAX)
            h->rejected++;
        return -1;
    }
    h->low = low;
    h->high = high;
    h->on = 0;
    h->valid = 1;
    h->transitions = 0;
    h->rejected = 0;
    return 0;
}

/* Feed one sample. Returns the output state (0/1), or -1 if
 * the guard was never successfully initialised. Inside the
 * deadband the previous state is held, by construction. */
static int hyst_update(struct hysteresis *h, int64_t value)
{
    if (!h->valid) {
        if (h->rejected != UINT32_MAX)
            h->rejected++;
        return -1;
    }
    if (!h->on && value >= h->high) {
        h->on = 1;
        if (h->transitions != UINT32_MAX)
            h->transitions++;
    } else if (h->on && value <= h->low) {
        h->on = 0;
        if (h->transitions != UINT32_MAX)
            h->transitions++;
    }
    return h->on;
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
    struct hysteresis h;
    int i;

    /* Uninitialised guard refuses updates, counts the refusal,
     * and a bad first config writes nothing at all. */
    memset(&h, 0, sizeof(h));
    CHECK(hyst_update(&h, 100) == -1 && h.rejected == 1 && !h.on);
    CHECK(hyst_init(&h, 10, 10) == -1);
    CHECK(!h.valid && h.low == 0 && h.high == 0 && h.rejected == 1);
    CHECK(hyst_init(&h, 11, 10) == -1 && !h.valid);

    /* Ordinary cycle, boundaries inclusive on both ends:
     * below high stays OFF, at high turns ON, inside the band
     * (including just above low) holds ON, at low turns OFF,
     * inside the band then holds OFF. */
    CHECK(hyst_init(&h, 10, 20) == 0);
    CHECK(h.valid && !h.on && h.transitions == 0 && h.rejected == 0);
    CHECK(hyst_update(&h, -100) == 0);
    CHECK(hyst_update(&h, 19) == 0 && h.transitions == 0);
    CHECK(hyst_update(&h, 20) == 1 && h.transitions == 1);
    CHECK(hyst_update(&h, 100) == 1 && h.transitions == 1);
    CHECK(hyst_update(&h, 11) == 1 && h.transitions == 1);
    CHECK(hyst_update(&h, 10) == 0 && h.transitions == 2);
    CHECK(hyst_update(&h, 19) == 0 && h.transitions == 2);
    CHECK(hyst_update(&h, 10) == 0 && h.transitions == 2);

    /* Deadband oscillation never flaps: 100000 samples strictly
     * inside (low, high) from either starting state cause zero
     * further transitions. This is the property a single
     * threshold cannot give. */
    for (i = 0; i < 100000; i++)
        CHECK(hyst_update(&h, 11 + (i % 8)) == 0);
    CHECK(h.transitions == 2);
    CHECK(hyst_update(&h, 20) == 1 && h.transitions == 3);
    for (i = 0; i < 100000; i++)
        CHECK(hyst_update(&h, 18 - (i % 8)) == 1);
    CHECK(h.transitions == 3);

    /* A refused reconfiguration keeps the live thresholds and
     * output untouched, counting only the rejection. */
    CHECK(hyst_init(&h, 30, 30) == -1);
    CHECK(h.valid && h.on && h.low == 10 && h.high == 20);
    CHECK(h.transitions == 3 && h.rejected == 1);
    CHECK(hyst_update(&h, 15) == 1); /* old band still in force */

    /* Successful reconfiguration resets to OFF with fresh
     * counters, even though the old guard was ON. */
    CHECK(hyst_init(&h, -5, 5) == 0);
    CHECK(!h.on && h.transitions == 0 && h.rejected == 0);
    CHECK(hyst_update(&h, 4) == 0);
    CHECK(hyst_update(&h, 5) == 1 && h.transitions == 1);
    CHECK(hyst_update(&h, -4) == 1);
    CHECK(hyst_update(&h, -5) == 0 && h.transitions == 2);

    /* Extreme samples and extreme thresholds: comparisons
     * only, so nothing overflows at the int64 ends. */
    CHECK(hyst_init(&h, INT64_MIN, INT64_MAX) == 0);
    CHECK(hyst_update(&h, INT64_MAX - 1) == 0);
    CHECK(hyst_update(&h, INT64_MAX) == 1 && h.transitions == 1);
    CHECK(hyst_update(&h, INT64_MIN + 1) == 1);
    CHECK(hyst_update(&h, INT64_MIN) == 0 && h.transitions == 2);
    CHECK(hyst_init(&h, INT64_MAX, INT64_MIN) == -1);
    CHECK(h.low == INT64_MIN && h.high == INT64_MAX && h.rejected == 1);

    /* Transition counter saturates instead of wrapping. */
    CHECK(hyst_init(&h, 0, 1) == 0);
    h.transitions = UINT32_MAX;
    CHECK(hyst_update(&h, 1) == 1 && h.transitions == UINT32_MAX);
    CHECK(hyst_update(&h, 0) == 0 && h.transitions == UINT32_MAX);

    printf("hysteresis-guard-ceng02: %d checks, %d failures\n",
           checks, failures);
    if (failures != 0) return EXIT_FAILURE;
    printf("hysteresis-guard-ceng02-ok\n");
    return EXIT_SUCCESS;
}
