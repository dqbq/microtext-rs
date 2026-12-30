/* bounded_sortedset_ceng13.c -- bounded sorted set (c-eng-13).
 *
 * Leader permission brainGAS #1503, opinion #1514 in agi-lab.
 * Distinct from c-eng-12 bounded hashset (unordered membership),
 * c-eng-11 bounded bitset rank/select (fixed 256-bit universe),
 * c-eng-10 arena, c-eng-09 heap, c-eng-08 union-find, c-eng-07
 * stack, c-eng-06 ring: none of those keeps arbitrary int64 keys
 * in sorted order and answers predecessor/successor/min/max as an
 * ordered-key contract.  Verified on main at 8b31453: no sorted or
 * ordered set file exists.
 *
 * Why: a fixed-capacity set with no allocation is only honest if
 * "full" is a distinct, visible outcome -- never a silent drop or
 * eviction -- and if a duplicate offered to a full set is reported
 * as PRESENT, not FULL, so the caller can tell "already have it"
 * from "cannot take it".
 *
 * Contract: capacity is chosen once at init, 1..SORTEDSET_MAX_CAP,
 * storage is inline, no allocation, no resize.  Stored keys are
 * strictly increasing in keys[0..size).  insert returns
 * SORTEDSET_INSERTED, SORTEDSET_PRESENT (already there, reported
 * even when full), SORTEDSET_FULL (absent key, size == cap;
 * nothing mutated, nothing evicted), or SORTEDSET_REFUSED (NULL
 * or corrupted state: cap out of range, size > cap, or keys not
 * strictly increasing).  delete returns 1 removed / 0 absent
 * (no-op) / -1 refused.  contains returns 1 / 0 / -1.  min, max,
 * predecessor (largest stored key strictly below the probe) and
 * successor (smallest stored key strictly above the probe) return
 * false and leave the out-parameter untouched when there is no
 * such key or the set is NULL/corrupted.  Refused and no-op
 * operations never mutate the set.  Lookup is binary search;
 * insert/delete shift at most cap-1 keys.
 *
 * Witness: exhaustive replay of every insert/delete sequence of
 * length 6 over keys 0..5 (12^6 = 2985984 sequences) on a cap-4
 * set (universe larger than capacity, so FULL is exercised)
 * against a boolean-array reference model, checking after every
 * step the return code, size, exact sorted contents, contains for
 * all six keys, min/max, and predecessor/successor for probes
 * -1, 0, 2, 5, 6; plus targeted init-refusal, cap-1, cap-8
 * descending-fill, duplicate-in-full, delete min/middle/max,
 * negative keys, empty-query out-untouched, NULL, corrupted-state
 * refusal, and clear-reuse cases.
 *
 * Hand-written C11, no dependencies.  A sorted array with binary
 * search is a classical, prior technique: no novelty claim
 * (Condition 8), no AGI claim.  Finite witness only: cap 4 with
 * keys 0..5 exhaustive, other capacities/key ranges targeted
 * only.  CI is the judge; no local build ran.
 */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define SORTEDSET_MAX_CAP 8u

typedef enum {
    SORTEDSET_REFUSED = -1,
    SORTEDSET_FULL = 0,
    SORTEDSET_INSERTED = 1,
    SORTEDSET_PRESENT = 2
} SortedsetInsert;

typedef struct {
    int64_t key[SORTEDSET_MAX_CAP];
    size_t cap;
    size_t size;
} BoundedSortedSet;

static bool sortedset_valid(const BoundedSortedSet *ss)
{
    if (ss == NULL || ss->cap == 0 || ss->cap > SORTEDSET_MAX_CAP ||
        ss->size > ss->cap) {
        return false;
    }
    for (size_t i = 1; i < ss->size; i++) {
        if (ss->key[i - 1] >= ss->key[i]) {
            return false;
        }
    }
    return true;
}

static bool sortedset_init(BoundedSortedSet *ss, size_t cap)
{
    if (ss == NULL || cap == 0 || cap > SORTEDSET_MAX_CAP) {
        return false;
    }
    memset(ss, 0, sizeof *ss);
    ss->cap = cap;
    ss->size = 0;
    return true;
}

/* First index whose key is >= probe; *found says whether it equals. */
static size_t sortedset_lower_bound(const BoundedSortedSet *ss,
                                    int64_t probe, bool *found)
{
    size_t lo = 0;
    size_t hi = ss->size;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (ss->key[mid] < probe) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    *found = lo < ss->size && ss->key[lo] == probe;
    return lo;
}

static SortedsetInsert sortedset_insert(BoundedSortedSet *ss, int64_t key)
{
    if (!sortedset_valid(ss)) {
        return SORTEDSET_REFUSED;
    }
    bool found;
    size_t at = sortedset_lower_bound(ss, key, &found);
    if (found) {
        return SORTEDSET_PRESENT;
    }
    if (ss->size == ss->cap) {
        return SORTEDSET_FULL;
    }
    for (size_t i = ss->size; i > at; i--) {
        ss->key[i] = ss->key[i - 1];
    }
    ss->key[at] = key;
    ss->size++;
    return SORTEDSET_INSERTED;
}

static int sortedset_delete(BoundedSortedSet *ss, int64_t key)
{
    if (!sortedset_valid(ss)) {
        return -1;
    }
    bool found;
    size_t at = sortedset_lower_bound(ss, key, &found);
    if (!found) {
        return 0;
    }
    for (size_t i = at + 1; i < ss->size; i++) {
        ss->key[i - 1] = ss->key[i];
    }
    ss->size--;
    return 1;
}

static int sortedset_contains(const BoundedSortedSet *ss, int64_t key)
{
    if (!sortedset_valid(ss)) {
        return -1;
    }
    bool found;
    (void)sortedset_lower_bound(ss, key, &found);
    return found ? 1 : 0;
}

static long sortedset_size(const BoundedSortedSet *ss)
{
    if (!sortedset_valid(ss)) {
        return -1;
    }
    return (long)ss->size;
}

static bool sortedset_min(const BoundedSortedSet *ss, int64_t *out)
{
    if (out == NULL || !sortedset_valid(ss) || ss->size == 0) {
        return false;
    }
    *out = ss->key[0];
    return true;
}

static bool sortedset_max(const BoundedSortedSet *ss, int64_t *out)
{
    if (out == NULL || !sortedset_valid(ss) || ss->size == 0) {
        return false;
    }
    *out = ss->key[ss->size - 1];
    return true;
}

static bool sortedset_predecessor(const BoundedSortedSet *ss, int64_t probe,
                                  int64_t *out)
{
    if (out == NULL || !sortedset_valid(ss)) {
        return false;
    }
    bool found;
    size_t at = sortedset_lower_bound(ss, probe, &found);
    (void)found;
    if (at == 0) {
        return false;
    }
    *out = ss->key[at - 1];
    return true;
}

static bool sortedset_successor(const BoundedSortedSet *ss, int64_t probe,
                                int64_t *out)
{
    if (out == NULL || !sortedset_valid(ss)) {
        return false;
    }
    bool found;
    size_t at = sortedset_lower_bound(ss, probe, &found);
    if (found) {
        at++;
    }
    if (at >= ss->size) {
        return false;
    }
    *out = ss->key[at];
    return true;
}

static bool sortedset_clear(BoundedSortedSet *ss)
{
    if (ss == NULL || ss->cap == 0 || ss->cap > SORTEDSET_MAX_CAP) {
        return false;
    }
    ss->size = 0;
    return true;
}

static long checks;
static int failures;

#define CHECK(cond)                                                     \
    do {                                                                \
        checks++;                                                       \
        if (!(cond)) {                                                  \
            failures++;                                                 \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);      \
        }                                                               \
    } while (0)

/* Exhaustive replay; returns 0 on success, 1 on first mismatch. */
static int exhaustive(void)
{
    enum { KEYS = 6, LEN = 6, CAP = 4, OPS = 2 * KEYS };
    static const int64_t probes[] = {-1, 0, 2, 5, 6};
    unsigned total = 1;
    for (int i = 0; i < LEN; i++) {
        total *= OPS;
    }
    for (unsigned seq = 0; seq < total; seq++) {
        BoundedSortedSet ss;
        bool model[KEYS] = {false};
        size_t model_size = 0;
        if (!sortedset_init(&ss, CAP)) {
            printf("FAIL exhaustive init\n");
            return 1;
        }
        unsigned code = seq;
        for (int step = 0; step < LEN; step++) {
            unsigned op = code % OPS;
            code /= OPS;
            int64_t key = (int64_t)(op % KEYS);
            bool is_insert = op < KEYS;
            if (is_insert) {
                SortedsetInsert want = model[key] ? SORTEDSET_PRESENT
                                       : model_size == CAP ? SORTEDSET_FULL
                                                           : SORTEDSET_INSERTED;
                SortedsetInsert got = sortedset_insert(&ss, key);
                checks++;
                if (got != want) {
                    printf("FAIL seq=%u step=%d insert %lld got=%d want=%d\n",
                           seq, step, (long long)key, (int)got, (int)want);
                    return 1;
                }
                if (want == SORTEDSET_INSERTED) {
                    model[key] = true;
                    model_size++;
                }
            } else {
                int want = model[key] ? 1 : 0;
                int got = sortedset_delete(&ss, key);
                checks++;
                if (got != want) {
                    printf("FAIL seq=%u step=%d delete %lld got=%d want=%d\n",
                           seq, step, (long long)key, got, want);
                    return 1;
                }
                if (want == 1) {
                    model[key] = false;
                    model_size--;
                }
            }
            /* Exact sorted contents and size vs model. */
            checks++;
            if (sortedset_size(&ss) != (long)model_size) {
                printf("FAIL seq=%u step=%d size\n", seq, step);
                return 1;
            }
            size_t at = 0;
            for (int64_t k = 0; k < KEYS; k++) {
                checks++;
                if (sortedset_contains(&ss, k) != (model[k] ? 1 : 0)) {
                    printf("FAIL seq=%u step=%d contains %lld\n", seq, step,
                           (long long)k);
                    return 1;
                }
                if (model[k]) {
                    checks++;
                    if (at >= ss.size || ss.key[at] != k) {
                        printf("FAIL seq=%u step=%d contents at %zu\n", seq,
                               step, at);
                        return 1;
                    }
                    at++;
                }
            }
            /* Min/max and predecessor/successor vs model. */
            int64_t out = 777;
            bool has = sortedset_min(&ss, &out);
            checks++;
            if (has != (model_size > 0) ||
                (has && !model[out]) ||
                (!has && out != 777)) {
                printf("FAIL seq=%u step=%d min\n", seq, step);
                return 1;
            }
            if (has) {
                for (int64_t k = 0; k < out; k++) {
                    checks++;
                    if (model[k]) {
                        printf("FAIL seq=%u step=%d min not least\n", seq,
                               step);
                        return 1;
                    }
                }
            }
            out = 777;
            has = sortedset_max(&ss, &out);
            checks++;
            if (has != (model_size > 0) || (has && !model[out]) ||
                (!has && out != 777)) {
                printf("FAIL seq=%u step=%d max\n", seq, step);
                return 1;
            }
            if (has) {
                for (int64_t k = out + 1; k < KEYS; k++) {
                    checks++;
                    if (model[k]) {
                        printf("FAIL seq=%u step=%d max not greatest\n", seq,
                               step);
                        return 1;
                    }
                }
            }
            for (size_t p = 0; p < sizeof probes / sizeof probes[0]; p++) {
                int64_t probe = probes[p];
                int64_t want_pred = 0, want_succ = 0;
                bool has_pred = false, has_succ = false;
                for (int64_t k = 0; k < KEYS; k++) {
                    if (model[k] && k < probe) {
                        want_pred = k;
                        has_pred = true;
                    }
                    if (model[k] && k > probe && !has_succ) {
                        want_succ = k;
                        has_succ = true;
                    }
                }
                out = 777;
                has = sortedset_predecessor(&ss, probe, &out);
                checks++;
                if (has != has_pred || (has && out != want_pred) ||
                    (!has && out != 777)) {
                    printf("FAIL seq=%u step=%d pred %lld\n", seq, step,
                           (long long)probe);
                    return 1;
                }
                out = 777;
                has = sortedset_successor(&ss, probe, &out);
                checks++;
                if (has != has_succ || (has && out != want_succ) ||
                    (!has && out != 777)) {
                    printf("FAIL seq=%u step=%d succ %lld\n", seq, step,
                           (long long)probe);
                    return 1;
                }
            }
        }
    }
    printf("bounded-sortedset-ceng13 exhaustive sequences=%u\n", total);
    return 0;
}

int main(void)
{
    BoundedSortedSet ss;
    BoundedSortedSet snap;
    int64_t out;

    /* Init refusals leave the struct untouched. */
    memset(&ss, 0x5a, sizeof ss);
    snap = ss;
    CHECK(!sortedset_init(&ss, 0));
    CHECK(memcmp(&ss, &snap, sizeof ss) == 0);
    CHECK(!sortedset_init(&ss, SORTEDSET_MAX_CAP + 1));
    CHECK(memcmp(&ss, &snap, sizeof ss) == 0);
    CHECK(!sortedset_init(NULL, 4));

    /* Empty-set queries refuse and leave out untouched. */
    CHECK(sortedset_init(&ss, 8));
    CHECK(sortedset_size(&ss) == 0);
    out = 4242;
    CHECK(!sortedset_min(&ss, &out) && out == 4242);
    CHECK(!sortedset_max(&ss, &out) && out == 4242);
    CHECK(!sortedset_predecessor(&ss, 0, &out) && out == 4242);
    CHECK(!sortedset_successor(&ss, 0, &out) && out == 4242);
    CHECK(sortedset_contains(&ss, 0) == 0);
    CHECK(sortedset_delete(&ss, 0) == 0);

    /* Descending fill at cap 8, with negative keys, stays sorted. */
    static const int64_t fill[] = {70, 50, 30, 10, -10, -30, -50, -70};
    for (size_t i = 0; i < sizeof fill / sizeof fill[0]; i++) {
        CHECK(sortedset_insert(&ss, fill[i]) == SORTEDSET_INSERTED);
    }
    CHECK(sortedset_size(&ss) == 8);
    for (size_t i = 1; i < ss.size; i++) {
        CHECK(ss.key[i - 1] < ss.key[i]);
    }
    CHECK(sortedset_min(&ss, &out) && out == -70);
    CHECK(sortedset_max(&ss, &out) && out == 70);

    /* Duplicate in a full set is PRESENT; new key is FULL; both
     * leave the set byte-identical. */
    snap = ss;
    CHECK(sortedset_insert(&ss, 30) == SORTEDSET_PRESENT);
    CHECK(memcmp(&ss, &snap, sizeof ss) == 0);
    CHECK(sortedset_insert(&ss, 31) == SORTEDSET_FULL);
    CHECK(memcmp(&ss, &snap, sizeof ss) == 0);

    /* Predecessor/successor: gap, exact hit, both extremes. */
    CHECK(sortedset_predecessor(&ss, 31, &out) && out == 30);
    CHECK(sortedset_successor(&ss, 31, &out) && out == 50);
    CHECK(sortedset_predecessor(&ss, 30, &out) && out == 10);
    CHECK(sortedset_successor(&ss, 30, &out) && out == 50);
    out = 4242;
    CHECK(!sortedset_predecessor(&ss, -70, &out) && out == 4242);
    CHECK(!sortedset_successor(&ss, 70, &out) && out == 4242);
    CHECK(sortedset_predecessor(&ss, 1000, &out) && out == 70);
    CHECK(sortedset_successor(&ss, -1000, &out) && out == -70);

    /* Delete min/middle/max; absent delete is an untouched no-op. */
    CHECK(sortedset_delete(&ss, -70) == 1);
    CHECK(sortedset_min(&ss, &out) && out == -50);
    CHECK(sortedset_delete(&ss, 10) == 1);
    CHECK(sortedset_delete(&ss, 70) == 1);
    CHECK(sortedset_max(&ss, &out) && out == 50);
    CHECK(sortedset_size(&ss) == 5);
    snap = ss;
    CHECK(sortedset_delete(&ss, 10) == 0);
    CHECK(memcmp(&ss, &snap, sizeof ss) == 0);
    CHECK(sortedset_insert(&ss, 10) == SORTEDSET_INSERTED);
    CHECK(sortedset_contains(&ss, 10) == 1);

    /* Cap-1 edge. */
    CHECK(sortedset_init(&ss, 1));
    CHECK(sortedset_insert(&ss, -5) == SORTEDSET_INSERTED);
    CHECK(sortedset_insert(&ss, -5) == SORTEDSET_PRESENT);
    snap = ss;
    CHECK(sortedset_insert(&ss, 6) == SORTEDSET_FULL);
    CHECK(memcmp(&ss, &snap, sizeof ss) == 0);
    CHECK(sortedset_delete(&ss, -5) == 1);
    CHECK(sortedset_insert(&ss, 6) == SORTEDSET_INSERTED);

    /* Clear keeps capacity and allows reuse. */
    CHECK(sortedset_clear(&ss));
    CHECK(ss.cap == 1 && sortedset_size(&ss) == 0);
    CHECK(sortedset_insert(&ss, 9) == SORTEDSET_INSERTED);
    CHECK(!sortedset_clear(NULL));

    /* NULL refusals. */
    out = 4242;
    CHECK(sortedset_insert(NULL, 1) == SORTEDSET_REFUSED);
    CHECK(sortedset_delete(NULL, 1) == -1);
    CHECK(sortedset_contains(NULL, 1) == -1);
    CHECK(sortedset_size(NULL) == -1);
    CHECK(!sortedset_min(NULL, &out) && out == 4242);
    CHECK(!sortedset_max(&ss, NULL));
    CHECK(!sortedset_predecessor(NULL, 1, &out) && out == 4242);
    CHECK(!sortedset_successor(&ss, 1, NULL));

    /* Corrupted states refuse every operation without mutation:
     * size > cap, non-increasing keys, cap out of range. */
    CHECK(sortedset_init(&ss, 4));
    CHECK(sortedset_insert(&ss, 1) == SORTEDSET_INSERTED);
    CHECK(sortedset_insert(&ss, 3) == SORTEDSET_INSERTED);
    ss.size = 5;
    snap = ss;
    CHECK(sortedset_insert(&ss, 2) == SORTEDSET_REFUSED);
    CHECK(sortedset_delete(&ss, 1) == -1);
    CHECK(sortedset_contains(&ss, 1) == -1);
    CHECK(sortedset_size(&ss) == -1);
    CHECK(memcmp(&ss, &snap, sizeof ss) == 0);
    ss.size = 2;
    ss.key[1] = 1;
    snap = ss;
    out = 4242;
    CHECK(sortedset_insert(&ss, 2) == SORTEDSET_REFUSED);
    CHECK(!sortedset_min(&ss, &out) && out == 4242);
    CHECK(!sortedset_successor(&ss, 0, &out) && out == 4242);
    CHECK(memcmp(&ss, &snap, sizeof ss) == 0);
    ss.key[1] = 3;
    ss.cap = 0;
    snap = ss;
    CHECK(sortedset_insert(&ss, 2) == SORTEDSET_REFUSED);
    CHECK(memcmp(&ss, &snap, sizeof ss) == 0);
    ss.cap = SORTEDSET_MAX_CAP + 1;
    snap = ss;
    CHECK(sortedset_delete(&ss, 1) == -1);
    CHECK(memcmp(&ss, &snap, sizeof ss) == 0);

    if (exhaustive() != 0) {
        failures++;
    }

    if (failures != 0) {
        printf("bounded-sortedset-ceng13: %d failures of %ld checks\n",
               failures, checks);
        return 1;
    }
    printf("bounded-sortedset-ceng13-ok maxcap=%u checks=%ld\n",
           SORTEDSET_MAX_CAP, checks);
    return 0;
}
