/* bounded_hashset_ceng12.c -- bounded open-addressing hash set
 * (c-eng-12).
 *
 * Leader permission #1465, opinion #1475 in agi-lab.  Distinct from
 * c-eng-11 bounded bitset rank/select, c-eng-10 arena, c-eng-09
 * heap, c-eng-08 union-find, c-eng-07 stack, c-eng-06 ring: none of
 * those is a hash table, and none has to answer what deletion does
 * to a probe chain.
 *
 * Why: a fixed-capacity membership set with no allocation and no
 * resize is only honest if "full" is a distinct, visible outcome --
 * never a silent drop or eviction -- and if deletion cannot break
 * lookups for keys that probed past the deleted slot.  Tombstones
 * are the price of that second property, so they are tested, not
 * assumed.
 *
 * Contract: capacity is exactly HASHSET_CAP slots, linear probing
 * from home slot (key % HASHSET_CAP), no allocation, no resize, no
 * hidden state.  insert returns HASHSET_INSERTED, HASHSET_PRESENT
 * (already there -- reported even when the table is full, and even
 * when a tombstone was passed on the way), HASHSET_FULL (every slot
 * occupied by another key; nothing mutated, nothing evicted), or
 * HASHSET_REFUSED (NULL set).  A tombstone is reused only after the
 * probe proves the key absent, so reuse can never create a
 * duplicate.  contains probes past tombstones and stops only at a
 * truly empty slot or after a full cycle.  delete of an absent key
 * is a no-op returning 0; deleting a present key leaves a tombstone
 * and returns 1; NULL returns -1.
 *
 * Witness: exhaustive replay of every insert/delete sequence of
 * length 6 over keys 0..5 (12^6 = 2985984 sequences) against a
 * boolean-array reference model, checking after every step the
 * return code, contains for all six keys, and size; plus targeted
 * full-table, tombstone-reuse, all-tombstone, collision-cluster
 * (keys congruent mod 8), wrap-around, and NULL-refusal cases.
 *
 * Hand-written C11, no dependencies.  Open addressing with linear
 * probing and tombstone deletion is a classical, prior technique:
 * no novelty claim (Condition 8), no AGI claim.  Finite witness
 * only: capacity 8 and keys 0..5 exhaustive; larger capacities and
 * key ranges are unproven.  CI is the judge; no local build ran.
 */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define HASHSET_CAP 8u

typedef enum {
    SLOT_EMPTY = 0,
    SLOT_OCCUPIED = 1,
    SLOT_TOMBSTONE = 2
} SlotState;

typedef enum {
    HASHSET_REFUSED = -1,
    HASHSET_FULL = 0,
    HASHSET_INSERTED = 1,
    HASHSET_PRESENT = 2
} HashsetInsert;

typedef struct {
    uint32_t key[HASHSET_CAP];
    SlotState state[HASHSET_CAP];
    size_t size;
} BoundedHashset;

static void hashset_empty(BoundedHashset *hs)
{
    if (hs != NULL) {
        memset(hs, 0, sizeof *hs);
    }
}

static size_t hashset_size(const BoundedHashset *hs)
{
    return hs == NULL ? 0u : hs->size;
}

static bool hashset_is_full(const BoundedHashset *hs)
{
    return hs != NULL && hs->size == HASHSET_CAP;
}

static HashsetInsert hashset_insert(BoundedHashset *hs, uint32_t key)
{
    size_t home, probe, first_tombstone;
    bool have_tombstone = false;

    if (hs == NULL) {
        return HASHSET_REFUSED;
    }
    home = (size_t)(key % HASHSET_CAP);
    first_tombstone = 0u;
    for (probe = 0u; probe < HASHSET_CAP; probe++) {
        size_t slot = (home + probe) % HASHSET_CAP;
        if (hs->state[slot] == SLOT_OCCUPIED && hs->key[slot] == key) {
            return HASHSET_PRESENT;
        }
        if (hs->state[slot] == SLOT_TOMBSTONE && !have_tombstone) {
            have_tombstone = true;
            first_tombstone = slot;
        }
        if (hs->state[slot] == SLOT_EMPTY) {
            size_t target = have_tombstone ? first_tombstone : slot;
            hs->key[target] = key;
            hs->state[target] = SLOT_OCCUPIED;
            hs->size++;
            return HASHSET_INSERTED;
        }
    }
    /* Full cycle, key absent: reuse a tombstone if one exists. */
    if (have_tombstone) {
        hs->key[first_tombstone] = key;
        hs->state[first_tombstone] = SLOT_OCCUPIED;
        hs->size++;
        return HASHSET_INSERTED;
    }
    return HASHSET_FULL;
}

/* -1 refused (NULL), otherwise 0 or 1. */
static int hashset_contains(const BoundedHashset *hs, uint32_t key)
{
    size_t home, probe;

    if (hs == NULL) {
        return -1;
    }
    home = (size_t)(key % HASHSET_CAP);
    for (probe = 0u; probe < HASHSET_CAP; probe++) {
        size_t slot = (home + probe) % HASHSET_CAP;
        if (hs->state[slot] == SLOT_EMPTY) {
            return 0;
        }
        if (hs->state[slot] == SLOT_OCCUPIED && hs->key[slot] == key) {
            return 1;
        }
        /* Tombstones and other keys: keep probing. */
    }
    return 0;
}

/* -1 refused (NULL), 1 deleted, 0 absent (no-op). */
static int hashset_delete(BoundedHashset *hs, uint32_t key)
{
    size_t home, probe;

    if (hs == NULL) {
        return -1;
    }
    home = (size_t)(key % HASHSET_CAP);
    for (probe = 0u; probe < HASHSET_CAP; probe++) {
        size_t slot = (home + probe) % HASHSET_CAP;
        if (hs->state[slot] == SLOT_EMPTY) {
            return 0;
        }
        if (hs->state[slot] == SLOT_OCCUPIED && hs->key[slot] == key) {
            hs->state[slot] = SLOT_TOMBSTONE;
            hs->size--;
            return 1;
        }
    }
    return 0;
}

static int failures = 0;
static long checks = 0;

#define CHECK(cond)                                                     \
    do {                                                                \
        checks++;                                                       \
        if (!(cond)) {                                                  \
            if (failures < 20) {                                        \
                printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);  \
            }                                                           \
            failures++;                                                 \
        }                                                               \
    } while (0)

int main(void)
{
    BoundedHashset hs, snap;
    uint32_t k;
    size_t seq, step;

    /* NULL refusals mutate nothing. */
    hashset_empty(&hs);
    CHECK(hashset_size(&hs) == 0u);
    CHECK(!hashset_is_full(&hs));
    CHECK(hashset_insert(NULL, 1u) == HASHSET_REFUSED);
    CHECK(hashset_contains(NULL, 1u) == -1);
    CHECK(hashset_delete(NULL, 1u) == -1);
    CHECK(hashset_size(NULL) == 0u);
    CHECK(!hashset_is_full(NULL));
    hashset_empty(NULL); /* must not crash */

    /* Absent delete is a no-op; duplicate insert is PRESENT. */
    CHECK(hashset_delete(&hs, 42u) == 0);
    CHECK(hashset_insert(&hs, 42u) == HASHSET_INSERTED);
    snap = hs;
    CHECK(hashset_insert(&hs, 42u) == HASHSET_PRESENT);
    CHECK(memcmp(&hs, &snap, sizeof hs) == 0);
    CHECK(hashset_contains(&hs, 42u) == 1);
    CHECK(hashset_delete(&hs, 42u) == 1);
    CHECK(hashset_contains(&hs, 42u) == 0);
    CHECK(hashset_delete(&hs, 42u) == 0);
    CHECK(hashset_size(&hs) == 0u);

    /* Collision cluster: keys congruent mod 8 share home slot 0.
     * Deleting the middle of the chain must not hide the tail, and
     * reinsertion must reuse the tombstone without duplicating. */
    hashset_empty(&hs);
    CHECK(hashset_insert(&hs, 0u) == HASHSET_INSERTED);
    CHECK(hashset_insert(&hs, 8u) == HASHSET_INSERTED);
    CHECK(hashset_insert(&hs, 16u) == HASHSET_INSERTED);
    CHECK(hashset_delete(&hs, 8u) == 1);
    CHECK(hashset_contains(&hs, 16u) == 1); /* probes past tombstone */
    CHECK(hashset_contains(&hs, 8u) == 0);
    CHECK(hashset_insert(&hs, 16u) == HASHSET_PRESENT); /* not dup */
    CHECK(hashset_size(&hs) == 2u);
    CHECK(hashset_insert(&hs, 24u) == HASHSET_INSERTED); /* reuses */
    CHECK(hashset_size(&hs) == 3u);
    CHECK(hashset_contains(&hs, 0u) == 1);
    CHECK(hashset_contains(&hs, 24u) == 1);
    CHECK(hashset_delete(&hs, 0u) == 1);
    CHECK(hashset_contains(&hs, 16u) == 1);
    CHECK(hashset_contains(&hs, 24u) == 1);

    /* Wrap-around cluster: home slot 7 wraps to slots 0 and 1. */
    hashset_empty(&hs);
    CHECK(hashset_insert(&hs, 7u) == HASHSET_INSERTED);
    CHECK(hashset_insert(&hs, 15u) == HASHSET_INSERTED);
    CHECK(hashset_insert(&hs, 23u) == HASHSET_INSERTED);
    CHECK(hashset_delete(&hs, 15u) == 1);
    CHECK(hashset_contains(&hs, 23u) == 1);
    CHECK(hashset_contains(&hs, 15u) == 0);
    CHECK(hashset_size(&hs) == 2u);

    /* Full table: 8 distinct keys fill it, a 9th is FULL (never
     * silently dropped or evicting), a duplicate still reports
     * PRESENT, deleting frees exactly one slot, and the 9th key
     * then inserts by reusing the tombstone. */
    hashset_empty(&hs);
    for (k = 0u; k < HASHSET_CAP; k++) {
        CHECK(hashset_insert(&hs, k) == HASHSET_INSERTED);
    }
    CHECK(hashset_is_full(&hs));
    CHECK(hashset_size(&hs) == HASHSET_CAP);
    snap = hs;
    CHECK(hashset_insert(&hs, 8u) == HASHSET_FULL);
    CHECK(memcmp(&hs, &snap, sizeof hs) == 0); /* full mutates nil */
    CHECK(hashset_insert(&hs, 3u) == HASHSET_PRESENT);
    CHECK(memcmp(&hs, &snap, sizeof hs) == 0);
    for (k = 0u; k < HASHSET_CAP; k++) {
        CHECK(hashset_contains(&hs, k) == 1);
    }
    CHECK(hashset_contains(&hs, 8u) == 0);
    CHECK(hashset_delete(&hs, 3u) == 1);
    CHECK(hashset_size(&hs) == HASHSET_CAP - 1u);
    CHECK(hashset_insert(&hs, 8u) == HASHSET_INSERTED);
    CHECK(hashset_is_full(&hs));
    CHECK(hashset_contains(&hs, 8u) == 1);
    CHECK(hashset_contains(&hs, 3u) == 0);
    CHECK(hashset_insert(&hs, 11u) == HASHSET_FULL);

    /* All tombstones: fill, delete everything, lookups still
     * terminate absent after a full cycle, and a fresh insert
     * reuses a tombstone instead of reporting FULL. */
    hashset_empty(&hs);
    for (k = 0u; k < HASHSET_CAP; k++) {
        CHECK(hashset_insert(&hs, k * 8u) == HASHSET_INSERTED);
    }
    for (k = 0u; k < HASHSET_CAP; k++) {
        CHECK(hashset_delete(&hs, k * 8u) == 1);
    }
    CHECK(hashset_size(&hs) == 0u);
    for (k = 0u; k < HASHSET_CAP; k++) {
        CHECK(hashset_contains(&hs, k * 8u) == 0);
    }
    CHECK(hashset_insert(&hs, 100u) == HASHSET_INSERTED);
    CHECK(hashset_contains(&hs, 100u) == 1);
    CHECK(hashset_size(&hs) == 1u);

    /* Extreme keys: home slot arithmetic must not overflow. */
    hashset_empty(&hs);
    CHECK(hashset_insert(&hs, UINT32_MAX) == HASHSET_INSERTED);
    CHECK(hashset_insert(&hs, UINT32_MAX - 8u) == HASHSET_INSERTED);
    CHECK(hashset_contains(&hs, UINT32_MAX) == 1);
    CHECK(hashset_delete(&hs, UINT32_MAX) == 1);
    CHECK(hashset_contains(&hs, UINT32_MAX - 8u) == 1);
    CHECK(hashset_contains(&hs, UINT32_MAX) == 0);

    /* Exhaustive: every sequence of 6 insert/delete operations
     * over keys 0..5 (12^6 sequences) against a boolean-array
     * reference model.  Return codes, membership of every key,
     * and size are checked after every single step, so any
     * tombstone, duplicate, or size drift is caught at the step
     * that introduces it.  Capacity 8 > 6 keys, so FULL must
     * never occur here; the targeted cases above cover FULL. */
    for (seq = 0u; seq < 2985984u; seq++) {
        bool model[6] = {false, false, false, false, false, false};
        size_t model_size = 0u;
        size_t code = seq;
        hashset_empty(&hs);
        for (step = 0u; step < 6u; step++) {
            size_t op = code % 12u;
            uint32_t key = (uint32_t)(op % 6u);
            bool is_insert = op < 6u;
            size_t j;
            code /= 12u;
            if (is_insert) {
                HashsetInsert got = hashset_insert(&hs, key);
                if (model[key]) {
                    CHECK(got == HASHSET_PRESENT);
                } else {
                    CHECK(got == HASHSET_INSERTED);
                    model[key] = true;
                    model_size++;
                }
            } else {
                int got = hashset_delete(&hs, key);
                if (model[key]) {
                    CHECK(got == 1);
                    model[key] = false;
                    model_size--;
                } else {
                    CHECK(got == 0);
                }
            }
            CHECK(hashset_size(&hs) == model_size);
            for (j = 0u; j < 6u; j++) {
                CHECK(hashset_contains(&hs, (uint32_t)j)
                      == (model[j] ? 1 : 0));
            }
        }
    }

    if (failures != 0) {
        printf("bounded-hashset-ceng12: %d failures of %ld checks\n",
               failures, checks);
        return 1;
    }
    printf("bounded-hashset-ceng12-ok cap=%u sequences=%u checks=%ld\n",
           HASHSET_CAP, 2985984u, checks);
    return 0;
}
