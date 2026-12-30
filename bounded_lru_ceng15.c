/* bounded_lru_ceng15.c -- bounded LRU cache (c-eng-15).
 *
 * Leader permission brainGAS #1586, opinion #1590 in agi-lab;
 * owner approved whole team / everyone pushes and clone
 * work/push despite flags 2026-12-30.  Clone flagged, so
 * plain-read + GitHub API fallback; no local build/test ran,
 * CI is the judge.
 *
 * Distinct from prior c-eng slices: deque ceng14, sorted set
 * ceng13, hashset ceng12, bitset ceng11, arena ceng10, heap
 * ceng09, union-find ceng08, stack ceng07, ring ceng06.  None
 * of those is a keyed lookup that tracks recency of use and
 * evicts the least-recently-used entry when full.
 *
 * Contract: capacity chosen once at init, 1..LRU_MAX_CAP,
 * storage inline, no allocation, no resize.  Keys are distinct
 * uint32_t (0 and UINT32_MAX are ordinary keys), values int64_t.
 * Recency ranks are canonical: live entries hold ranks exactly
 * 0..size-1, rank 0 = least recently used, rank size-1 = most
 * recently used; slots at/after size are all zero.
 *
 *   lru_put returns  1 inserted (was not full),
 *                    2 updated an existing key (duplicate key:
 *                      value replaced, entry promoted, size
 *                      unchanged, never an eviction),
 *                    3 inserted by evicting the LRU entry
 *                      (evicted key/value out-params set to the
 *                      evicted pair; eviction is never silent),
 *                   -1 refused (NULL cache or evicted out-params,
 *                      or corrupted state; nothing mutated and
 *                      the out-params are untouched).
 *   On returns 1 and 2 the evicted out-params are untouched.
 *   lru_get returns  1 hit (*out set, entry promoted to MRU),
 *                    0 miss (state and *out untouched: a miss
 *                      does not disturb recency order),
 *                   -1 refused (NULL/corrupted; untouched).
 *   lru_peek is lru_get without promotion.
 *   Corrupted state -- bad magic, cap outside 1..LRU_MAX_CAP,
 *   size > cap, duplicate live keys, ranks not a permutation
 *   of 0..size-1, nonzero tail slot -- is refused unmutated
 *   by every operation, including clear.
 *   All operations are O(cap) scans; cap <= 8 by construction.
 *
 * Witness: exhaustive replay of every sequence of length 7 over
 * eight operations {put k, get k : k in 0..3} (8^7 = 2097152
 * sequences; four keys against cap 3 force evictions) against a
 * plain LRU-to-MRU list oracle, checking after every step the
 * return code, hit/miss out value, evicted pair (or untouched
 * sentinels), size, exact recency order with values, peek of
 * every key, and the canonical invariant; put values depend on
 * the step so stale-value bugs cannot hide.  Plus targeted
 * cap-1, duplicate-update-promotes-then-survives-eviction,
 * get-promotes, miss-untouched (byte snapshot), peek does not
 * promote, key 0 / UINT32_MAX, int64 extremes, NULL, every
 * corruption class refused unmutated, and clear-reuse cases.
 *
 * Hand-written C11, no dependencies.  An LRU cache is a
 * classical, prior technique: no novelty claim (Condition 8),
 * no AGI claim.  Finite witness only: cap 3 exhaustive over
 * the eight operations above, other capacities/keys/values
 * targeted only.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define LRU_MAX_CAP 8u
#define LRU_MAGIC 0x4C525531u /* "LRU1" */

typedef struct {
    uint32_t key;
    int64_t value;
    uint32_t rank; /* 0 = LRU, size-1 = MRU, live entries only */
} lru_entry_t;

typedef struct {
    uint32_t magic;
    size_t cap;
    size_t size;
    lru_entry_t e[LRU_MAX_CAP];
} lru_t;

static int lru_valid(const lru_t *c) {
    if (c == NULL || c->magic != LRU_MAGIC) return 0;
    if (c->cap < 1 || c->cap > LRU_MAX_CAP || c->size > c->cap) return 0;
    for (size_t i = 0; i < c->size; i++) {
        if ((size_t)c->e[i].rank >= c->size) return 0;
        for (size_t j = i + 1; j < c->size; j++) {
            if (c->e[i].key == c->e[j].key) return 0;
            if (c->e[i].rank == c->e[j].rank) return 0;
        }
    }
    for (size_t i = c->size; i < LRU_MAX_CAP; i++) {
        if (c->e[i].key != 0 || c->e[i].value != 0 || c->e[i].rank != 0)
            return 0;
    }
    return 1;
}

static int lru_init(lru_t *c, size_t cap) {
    if (c == NULL || cap < 1 || cap > LRU_MAX_CAP) return -1;
    memset(c, 0, sizeof *c);
    c->magic = LRU_MAGIC;
    c->cap = cap;
    return 1;
}

/* Index of key among live entries, or size when absent. */
static size_t lru_find(const lru_t *c, uint32_t key) {
    for (size_t i = 0; i < c->size; i++)
        if (c->e[i].key == key) return i;
    return c->size;
}

/* Promote live entry idx to MRU, shifting ranks above it down. */
static void lru_promote(lru_t *c, size_t idx) {
    uint32_t r = c->e[idx].rank;
    for (size_t i = 0; i < c->size; i++)
        if (c->e[i].rank > r) c->e[i].rank--;
    c->e[idx].rank = (uint32_t)(c->size - 1);
}

static int lru_put(lru_t *c, uint32_t key, int64_t value,
                   uint32_t *evicted_key, int64_t *evicted_value) {
    if (!lru_valid(c) || evicted_key == NULL || evicted_value == NULL)
        return -1;
    size_t idx = lru_find(c, key);
    if (idx < c->size) {
        c->e[idx].value = value;
        lru_promote(c, idx);
        return 2;
    }
    if (c->size < c->cap) {
        c->e[c->size].key = key;
        c->e[c->size].value = value;
        c->e[c->size].rank = (uint32_t)c->size;
        c->size++;
        return 1;
    }
    /* Full and key absent: evict rank 0, reuse its slot as MRU. */
    size_t victim = 0;
    for (size_t i = 0; i < c->size; i++)
        if (c->e[i].rank == 0) victim = i;
    *evicted_key = c->e[victim].key;
    *evicted_value = c->e[victim].value;
    c->e[victim].key = key;
    c->e[victim].value = value;
    lru_promote(c, victim);
    return 3;
}

static int lru_get(lru_t *c, uint32_t key, int64_t *out) {
    if (!lru_valid(c) || out == NULL) return -1;
    size_t idx = lru_find(c, key);
    if (idx >= c->size) return 0;
    *out = c->e[idx].value;
    lru_promote(c, idx);
    return 1;
}

static int lru_peek(const lru_t *c, uint32_t key, int64_t *out) {
    if (!lru_valid(c) || out == NULL) return -1;
    size_t idx = lru_find(c, key);
    if (idx >= c->size) return 0;
    *out = c->e[idx].value;
    return 1;
}

static int lru_clear(lru_t *c) {
    if (!lru_valid(c)) return -1;
    size_t cap = c->cap;
    memset(c, 0, sizeof *c);
    c->magic = LRU_MAGIC;
    c->cap = cap;
    return 1;
}

static long checks = 0;
static int failures = 0;

#define CHECK(cond)                                                     \
    do {                                                                \
        checks++;                                                       \
        if (!(cond)) {                                                  \
            failures++;                                                 \
            if (failures <= 10)                                         \
                printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);  \
        }                                                               \
    } while (0)

/* Oracle: plain list, LRU at ref[0], MRU at ref[size-1]. */
typedef struct {
    uint32_t key[LRU_MAX_CAP];
    int64_t value[LRU_MAX_CAP];
    size_t cap;
    size_t size;
} ref_t;

static size_t ref_find(const ref_t *r, uint32_t key) {
    for (size_t i = 0; i < r->size; i++)
        if (r->key[i] == key) return i;
    return r->size;
}

static void ref_move_to_mru(ref_t *r, size_t idx) {
    uint32_t k = r->key[idx];
    int64_t v = r->value[idx];
    for (size_t i = idx + 1; i < r->size; i++) {
        r->key[i - 1] = r->key[i];
        r->value[i - 1] = r->value[i];
    }
    r->key[r->size - 1] = k;
    r->value[r->size - 1] = v;
}

static int ref_put(ref_t *r, uint32_t key, int64_t value,
                   uint32_t *evicted_key, int64_t *evicted_value) {
    size_t idx = ref_find(r, key);
    if (idx < r->size) {
        r->value[idx] = value;
        ref_move_to_mru(r, idx);
        return 2;
    }
    if (r->size < r->cap) {
        r->key[r->size] = key;
        r->value[r->size] = value;
        r->size++;
        return 1;
    }
    *evicted_key = r->key[0];
    *evicted_value = r->value[0];
    for (size_t i = 1; i < r->size; i++) {
        r->key[i - 1] = r->key[i];
        r->value[i - 1] = r->value[i];
    }
    r->key[r->size - 1] = key;
    r->value[r->size - 1] = value;
    return 3;
}

static int ref_get(ref_t *r, uint32_t key, int64_t *out) {
    size_t idx = ref_find(r, key);
    if (idx >= r->size) return 0;
    *out = r->value[idx];
    ref_move_to_mru(r, idx);
    return 1;
}

static void check_matches(const lru_t *c, const ref_t *r) {
    CHECK(lru_valid(c));
    CHECK(c->size == r->size);
    for (size_t rank = 0; rank < r->size; rank++) {
        size_t idx = c->size;
        for (size_t i = 0; i < c->size; i++)
            if ((size_t)c->e[i].rank == rank) idx = i;
        CHECK(idx < c->size);
        if (idx < c->size) {
            CHECK(c->e[idx].key == r->key[rank]);
            CHECK(c->e[idx].value == r->value[rank]);
        }
    }
    for (uint32_t k = 0; k < 4; k++) {
        int64_t out = 777;
        size_t idx = ref_find(r, k);
        int rc = lru_peek(c, k, &out);
        if (idx < r->size) {
            CHECK(rc == 1 && out == r->value[idx]);
        } else {
            CHECK(rc == 0 && out == 777);
        }
    }
}

int main(void) {
    /* Exhaustive: 8^7 sequences, cap 3, keys 0..3. */
    long sequences = 0;
    long evictions = 0, updates = 0, misses = 0;
    for (long code = 0; code < 2097152L; code++) {
        lru_t c;
        ref_t r;
        long n = code;
        CHECK(lru_init(&c, 3) == 1);
        memset(&r, 0, sizeof r);
        r.cap = 3;
        for (int step = 0; step < 7; step++) {
            int op = (int)(n % 8);
            n /= 8;
            uint32_t key = (uint32_t)(op % 4);
            if (op < 4) {
                int64_t value = 1000 + (int64_t)step * 10 + (int64_t)key;
                uint32_t gek = 0xDEADBEEFu, wek = 0xDEADBEEFu;
                int64_t gev = 555, wev = 555;
                int grc = lru_put(&c, key, value, &gek, &gev);
                int wrc = ref_put(&r, key, value, &wek, &wev);
                CHECK(grc == wrc);
                CHECK(gek == wek && gev == wev);
                if (grc == 3) evictions++;
                if (grc == 2) updates++;
            } else {
                int64_t got = 555, want = 555;
                int grc = lru_get(&c, key, &got);
                int wrc = ref_get(&r, key, &want);
                CHECK(grc == wrc);
                CHECK(got == want);
                if (grc == 0) misses++;
            }
            check_matches(&c, &r);
        }
        sequences++;
    }
    CHECK(sequences == 2097152L);
    CHECK(evictions > 0 && updates > 0 && misses > 0);

    /* Targeted cases. */
    lru_t c;
    int64_t out;
    uint32_t ek;
    int64_t ev;
    CHECK(lru_init(NULL, 3) == -1);
    memset(&c, 0xA5, sizeof c);
    lru_t pattern = c;
    CHECK(lru_init(&c, 0) == -1);
    CHECK(memcmp(&c, &pattern, sizeof c) == 0);
    CHECK(lru_init(&c, LRU_MAX_CAP + 1) == -1);
    CHECK(memcmp(&c, &pattern, sizeof c) == 0);

    /* Cap 1: every new key evicts, duplicate never does. */
    CHECK(lru_init(&c, 1) == 1);
    ek = 99; ev = 99;
    CHECK(lru_put(&c, 7, INT64_MIN, &ek, &ev) == 1 && ek == 99 && ev == 99);
    CHECK(lru_put(&c, 7, INT64_MAX, &ek, &ev) == 2 && ek == 99 && ev == 99);
    CHECK(lru_get(&c, 7, &out) == 1 && out == INT64_MAX);
    CHECK(lru_put(&c, 8, 5, &ek, &ev) == 3 && ek == 7 && ev == INT64_MAX);
    out = 42;
    CHECK(lru_get(&c, 7, &out) == 0 && out == 42);
    CHECK(lru_peek(&c, 8, &out) == 1 && out == 5);

    /* Duplicate update promotes: updated key survives eviction. */
    CHECK(lru_init(&c, 3) == 1);
    CHECK(lru_put(&c, 1, 10, &ek, &ev) == 1);
    CHECK(lru_put(&c, 2, 20, &ek, &ev) == 1);
    CHECK(lru_put(&c, 3, 30, &ek, &ev) == 1);
    CHECK(lru_put(&c, 1, 11, &ek, &ev) == 2); /* order 2,3,1 */
    CHECK(lru_put(&c, 4, 40, &ek, &ev) == 3 && ek == 2 && ev == 20);
    CHECK(lru_peek(&c, 1, &out) == 1 && out == 11);

    /* Get promotes; peek and miss do not disturb order. */
    CHECK(lru_get(&c, 3, &out) == 1 && out == 30); /* order 1,4,3 */
    lru_t snap = c;
    out = 42;
    CHECK(lru_get(&c, 2, &out) == 0 && out == 42);
    CHECK(memcmp(&c, &snap, sizeof c) == 0);
    CHECK(lru_peek(&c, 1, &out) == 1 && out == 11);
    CHECK(memcmp(&c, &snap, sizeof c) == 0);
    CHECK(lru_put(&c, 5, 50, &ek, &ev) == 3 && ek == 1 && ev == 11);

    /* Key 0 and UINT32_MAX are ordinary distinct keys. */
    CHECK(lru_init(&c, 2) == 1);
    CHECK(lru_put(&c, 0, -1, &ek, &ev) == 1);
    CHECK(lru_put(&c, UINT32_MAX, 1, &ek, &ev) == 1);
    CHECK(lru_get(&c, 0, &out) == 1 && out == -1);
    CHECK(lru_put(&c, 9, 9, &ek, &ev) == 3 && ek == UINT32_MAX && ev == 1);

    /* NULL refusal, out-params untouched. */
    ek = 99; ev = 99; out = 42;
    CHECK(lru_put(NULL, 1, 1, &ek, &ev) == -1 && ek == 99 && ev == 99);
    CHECK(lru_put(&c, 1, 1, NULL, &ev) == -1 && ev == 99);
    CHECK(lru_put(&c, 1, 1, &ek, NULL) == -1 && ek == 99);
    CHECK(lru_get(NULL, 0, &out) == -1 && out == 42);
    CHECK(lru_get(&c, 0, NULL) == -1);
    CHECK(lru_peek(NULL, 0, &out) == -1 && out == 42);
    CHECK(lru_peek(&c, 0, NULL) == -1);
    CHECK(lru_clear(NULL) == -1);

    /* Every corruption class refused unmutated. */
    CHECK(lru_init(&c, 3) == 1);
    CHECK(lru_put(&c, 1, 10, &ek, &ev) == 1);
    CHECK(lru_put(&c, 2, 20, &ek, &ev) == 1);
    lru_t bad;
    for (int kind = 0; kind < 7; kind++) {
        bad = c;
        switch (kind) {
        case 0: bad.magic = 0; break;
        case 1: bad.cap = 0; break;
        case 2: bad.cap = LRU_MAX_CAP + 1; break;
        case 3: bad.size = bad.cap + 1; break;
        case 4: bad.e[1].key = bad.e[0].key; break;   /* duplicate key */
        case 5: bad.e[1].rank = bad.e[0].rank; break; /* duplicate rank */
        default: bad.e[2].value = 1; break;           /* nonzero tail */
        }
        lru_t before = bad;
        ek = 99; ev = 99; out = 42;
        CHECK(lru_put(&bad, 3, 30, &ek, &ev) == -1 && ek == 99 && ev == 99);
        CHECK(lru_get(&bad, 1, &out) == -1 && out == 42);
        CHECK(lru_peek(&bad, 1, &out) == -1 && out == 42);
        CHECK(lru_clear(&bad) == -1);
        CHECK(memcmp(&bad, &before, sizeof bad) == 0);
    }
    /* Rank beyond size-1 (also breaks the permutation). */
    bad = c;
    bad.e[0].rank = 2;
    CHECK(lru_get(&bad, 1, &out) == -1);

    /* Clear and reuse at full capacity. */
    CHECK(lru_clear(&c) == 1);
    CHECK(c.size == 0 && c.cap == 3);
    out = 42;
    CHECK(lru_get(&c, 1, &out) == 0 && out == 42);
    CHECK(lru_init(&c, LRU_MAX_CAP) == 1);
    for (uint32_t k = 0; k < LRU_MAX_CAP; k++)
        CHECK(lru_put(&c, k, (int64_t)k, &ek, &ev) == 1);
    CHECK(lru_put(&c, 100, 100, &ek, &ev) == 3 && ek == 0 && ev == 0);

    if (failures != 0) {
        printf("bounded_lru_ceng15: %d failures / %ld checks\n",
               failures, checks);
        return 1;
    }
    printf("bounded_lru_ceng15: ok sequences=%ld evictions=%ld "
           "updates=%ld misses=%ld checks=%ld\n",
           sequences, evictions, updates, misses, checks);
    return 0;
}
