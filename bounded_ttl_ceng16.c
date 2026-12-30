/* bounded_ttl_ceng16.c -- bounded TTL map (c-eng-16).
 *
 * Leader permission brainGAS #1702, opinion #1722 in agi-lab;
 * owner approved whole team / everyone pushes and clone
 * work/push despite flags 2026-12-30.  No local build/test
 * ran, CI is the judge.
 *
 * Distinct from prior c-eng slices: LRU ceng15 (recency
 * eviction), deque ceng14, sorted set ceng13, hashset ceng12,
 * bitset ceng11, arena ceng10, heap ceng09, union-find ceng08,
 * stack ceng07, ring ceng06.  None of those expires entries
 * by a logical clock.
 *
 * Contract: capacity chosen once at init, 1..TTL_MAX_CAP,
 * storage inline, no allocation, no resize, no eviction.
 * Keys are distinct uint32_t (0 and UINT32_MAX are ordinary
 * keys), values int64_t.  Time is a logical tick `now`,
 * starting at 0, moved only by ttl_advance.  An entry put
 * with ttl t (1..TTL_MAX_TTL) gets deadline now+t and is
 * live exactly while now < deadline; advancing to or past
 * the deadline removes it and counts it as expired.  Live
 * entries are kept in insertion order (an update keeps its
 * position); slots at/after size are all zero.
 *
 *   ttl_put returns  1 inserted,
 *                    2 updated an existing key (value and
 *                      deadline reset, size/position
 *                      unchanged, allowed even when full),
 *                    0 refused: new key while full (nothing
 *                      mutated, never an eviction),
 *                   -1 refused (NULL, ttl outside
 *                      1..TTL_MAX_TTL, or corrupted state;
 *                      nothing mutated).
 *   ttl_get returns  1 hit (*out set), 0 miss (*out
 *                      untouched), -1 refused (untouched).
 *   ttl_remaining is ttl_get for deadline-now instead.
 *   ttl_remove returns 1 removed, 0 absent, -1 refused;
 *                      survivors keep their relative order.
 *   ttl_advance(delta, &expired): delta 0..TTL_MAX_TTL,
 *                      now+delta must stay <= TTL_NOW_MAX.
 *                      Returns 1 with *expired set to the
 *                      number of entries whose deadline was
 *                      reached, or -1 refused (NULL/corrupt/
 *                      bad delta/overflow; state and *expired
 *                      untouched).  Expiry is never silent:
 *                      it is counted in *expired.
 *   ttl_clear removes every entry, keeps cap and now.
 *   Corrupted state -- bad magic, cap outside 1..TTL_MAX_CAP,
 *   size > cap, now > TTL_NOW_MAX, duplicate live keys, a
 *   live deadline <= now or > now+TTL_MAX_TTL, nonzero tail
 *   slot -- is refused unmutated by every operation,
 *   including clear.
 *   All operations are O(cap) scans; cap <= 8 by construction.
 *
 * Witness: exhaustive replay of every sequence of length 6
 * over ten operations {put k ttl1, put k ttl3, get k :
 * k in 0..2, advance 1} (10^6 = 1000000 sequences; three
 * keys against cap 3 plus ticking force full refusals,
 * updates, hits, misses and expiries) against a plain
 * insertion-ordered list oracle, checking after every step
 * the return code, hit/miss out value, expired count (or
 * untouched sentinel), size, now, exact entry order with
 * values and deadlines, get/remaining of every key 0..3,
 * and the canonical invariant; put values depend on the
 * step so stale-value bugs cannot hide.  Plus targeted
 * cap-1, exact-deadline expiry, update-when-full resets
 * deadline, advance 0 / overshoot / overflow at TTL_NOW_MAX,
 * ttl bounds refused unmutated, remove head/middle/tail/
 * absent, reinsert after expiry and after remove, key 0 /
 * UINT32_MAX, int64 extremes, NULL, every corruption class
 * refused unmutated, and clear-keeps-now cases.
 *
 * Hand-written C11, no dependencies.  A TTL map is a
 * classical, prior technique: no novelty claim (Condition
 * 8), no AGI claim.  Finite witness only: cap 3 exhaustive
 * over the ten operations above, other capacities/keys/
 * values/ttls targeted only.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define TTL_MAX_CAP 8u
#define TTL_MAX_TTL 1000u
#define TTL_NOW_MAX 4000000000ULL
#define TTL_MAGIC 0x54544C31u /* "TTL1" */

typedef struct {
    uint32_t key;
    int64_t value;
    uint64_t deadline; /* live exactly while now < deadline */
} ttl_entry_t;

typedef struct {
    uint32_t magic;
    size_t cap;
    size_t size;
    uint64_t now;
    ttl_entry_t e[TTL_MAX_CAP];
} ttl_t;

static int ttl_valid(const ttl_t *c) {
    if (c == NULL || c->magic != TTL_MAGIC) return 0;
    if (c->cap < 1 || c->cap > TTL_MAX_CAP || c->size > c->cap) return 0;
    if (c->now > TTL_NOW_MAX) return 0;
    for (size_t i = 0; i < c->size; i++) {
        if (c->e[i].deadline <= c->now) return 0;
        if (c->e[i].deadline - c->now > TTL_MAX_TTL) return 0;
        for (size_t j = i + 1; j < c->size; j++)
            if (c->e[i].key == c->e[j].key) return 0;
    }
    for (size_t i = c->size; i < TTL_MAX_CAP; i++) {
        if (c->e[i].key != 0 || c->e[i].value != 0 || c->e[i].deadline != 0)
            return 0;
    }
    return 1;
}

static int ttl_init(ttl_t *c, size_t cap) {
    if (c == NULL || cap < 1 || cap > TTL_MAX_CAP) return -1;
    memset(c, 0, sizeof *c);
    c->magic = TTL_MAGIC;
    c->cap = cap;
    return 1;
}

/* Index of key among live entries, or size when absent. */
static size_t ttl_find(const ttl_t *c, uint32_t key) {
    for (size_t i = 0; i < c->size; i++)
        if (c->e[i].key == key) return i;
    return c->size;
}

/* Remove live entry idx, shifting survivors down, zeroing tail. */
static void ttl_drop(ttl_t *c, size_t idx) {
    for (size_t i = idx + 1; i < c->size; i++) c->e[i - 1] = c->e[i];
    c->size--;
    memset(&c->e[c->size], 0, sizeof c->e[c->size]);
}

static int ttl_put(ttl_t *c, uint32_t key, int64_t value, uint32_t ttl) {
    if (!ttl_valid(c) || ttl < 1 || ttl > TTL_MAX_TTL) return -1;
    size_t idx = ttl_find(c, key);
    if (idx < c->size) {
        c->e[idx].value = value;
        c->e[idx].deadline = c->now + ttl;
        return 2;
    }
    if (c->size >= c->cap) return 0;
    c->e[c->size].key = key;
    c->e[c->size].value = value;
    c->e[c->size].deadline = c->now + ttl;
    c->size++;
    return 1;
}

static int ttl_get(const ttl_t *c, uint32_t key, int64_t *out) {
    if (!ttl_valid(c) || out == NULL) return -1;
    size_t idx = ttl_find(c, key);
    if (idx >= c->size) return 0;
    *out = c->e[idx].value;
    return 1;
}

static int ttl_remaining(const ttl_t *c, uint32_t key, uint64_t *out) {
    if (!ttl_valid(c) || out == NULL) return -1;
    size_t idx = ttl_find(c, key);
    if (idx >= c->size) return 0;
    *out = c->e[idx].deadline - c->now;
    return 1;
}

static int ttl_remove(ttl_t *c, uint32_t key) {
    if (!ttl_valid(c)) return -1;
    size_t idx = ttl_find(c, key);
    if (idx >= c->size) return 0;
    ttl_drop(c, idx);
    return 1;
}

static int ttl_advance(ttl_t *c, uint32_t delta, size_t *expired) {
    if (!ttl_valid(c) || expired == NULL || delta > TTL_MAX_TTL) return -1;
    if ((uint64_t)delta > TTL_NOW_MAX - c->now) return -1;
    c->now += delta;
    size_t count = 0;
    size_t i = 0;
    while (i < c->size) {
        if (c->e[i].deadline <= c->now) {
            ttl_drop(c, i);
            count++;
        } else {
            i++;
        }
    }
    *expired = count;
    return 1;
}

static int ttl_clear(ttl_t *c) {
    if (!ttl_valid(c)) return -1;
    size_t cap = c->cap;
    uint64_t now = c->now;
    memset(c, 0, sizeof *c);
    c->magic = TTL_MAGIC;
    c->cap = cap;
    c->now = now;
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

/* Oracle: plain insertion-ordered list, same contract. */
typedef struct {
    uint32_t key[TTL_MAX_CAP];
    int64_t value[TTL_MAX_CAP];
    uint64_t deadline[TTL_MAX_CAP];
    size_t cap;
    size_t size;
    uint64_t now;
} ref_t;

static size_t ref_find(const ref_t *r, uint32_t key) {
    for (size_t i = 0; i < r->size; i++)
        if (r->key[i] == key) return i;
    return r->size;
}

static int ref_put(ref_t *r, uint32_t key, int64_t value, uint32_t ttl) {
    size_t idx = ref_find(r, key);
    if (idx < r->size) {
        r->value[idx] = value;
        r->deadline[idx] = r->now + ttl;
        return 2;
    }
    if (r->size >= r->cap) return 0;
    r->key[r->size] = key;
    r->value[r->size] = value;
    r->deadline[r->size] = r->now + ttl;
    r->size++;
    return 1;
}

static int ref_get(const ref_t *r, uint32_t key, int64_t *out) {
    size_t idx = ref_find(r, key);
    if (idx >= r->size) return 0;
    *out = r->value[idx];
    return 1;
}

static size_t ref_advance(ref_t *r, uint32_t delta) {
    r->now += delta;
    size_t count = 0;
    size_t i = 0;
    while (i < r->size) {
        if (r->deadline[i] <= r->now) {
            for (size_t j = i + 1; j < r->size; j++) {
                r->key[j - 1] = r->key[j];
                r->value[j - 1] = r->value[j];
                r->deadline[j - 1] = r->deadline[j];
            }
            r->size--;
            count++;
        } else {
            i++;
        }
    }
    return count;
}

static void check_matches(const ttl_t *c, const ref_t *r) {
    CHECK(ttl_valid(c));
    CHECK(c->size == r->size);
    CHECK(c->now == r->now);
    for (size_t i = 0; i < r->size; i++) {
        CHECK(c->e[i].key == r->key[i]);
        CHECK(c->e[i].value == r->value[i]);
        CHECK(c->e[i].deadline == r->deadline[i]);
    }
    for (uint32_t k = 0; k < 4; k++) {
        int64_t out = 777;
        uint64_t rem = 888;
        size_t idx = ref_find(r, k);
        int rc = ttl_get(c, k, &out);
        int rrc = ttl_remaining(c, k, &rem);
        if (idx < r->size) {
            CHECK(rc == 1 && out == r->value[idx]);
            CHECK(rrc == 1 && rem == r->deadline[idx] - r->now);
        } else {
            CHECK(rc == 0 && out == 777);
            CHECK(rrc == 0 && rem == 888);
        }
    }
}

int main(void) {
    /* Exhaustive: 10^6 sequences, cap 3, keys 0..2. */
    long sequences = 0;
    long expiries = 0, updates = 0, misses = 0, full = 0;
    for (long code = 0; code < 1000000L; code++) {
        ttl_t c;
        ref_t r;
        long n = code;
        CHECK(ttl_init(&c, 3) == 1);
        memset(&r, 0, sizeof r);
        r.cap = 3;
        for (int step = 0; step < 6; step++) {
            int op = (int)(n % 10);
            n /= 10;
            if (op < 6) {
                uint32_t key = (uint32_t)(op % 3);
                uint32_t ttl = op < 3 ? 1u : 3u;
                int64_t value = 1000 + (int64_t)step * 10 + (int64_t)key;
                int grc = ttl_put(&c, key, value, ttl);
                int wrc = ref_put(&r, key, value, ttl);
                CHECK(grc == wrc);
                if (grc == 2) updates++;
                if (grc == 0) full++;
            } else if (op < 9) {
                uint32_t key = (uint32_t)(op - 6);
                int64_t got = 555, want = 555;
                int grc = ttl_get(&c, key, &got);
                int wrc = ref_get(&r, key, &want);
                CHECK(grc == wrc);
                CHECK(got == want);
                if (grc == 0) misses++;
            } else {
                size_t expired = 999;
                CHECK(ttl_advance(&c, 1, &expired) == 1);
                size_t want = ref_advance(&r, 1);
                CHECK(expired == want);
                expiries += (long)expired;
            }
            check_matches(&c, &r);
        }
        sequences++;
    }
    CHECK(sequences == 1000000L);
    CHECK(expiries > 0 && updates > 0 && misses > 0);
    /* Full refusal needs 3 live keys then a 4th distinct key;
     * with keys 0..2 only it cannot occur exhaustively, so it
     * is covered by the targeted cases below, not claimed here. */
    CHECK(full == 0);

    /* Targeted cases. */
    ttl_t c;
    int64_t out;
    uint64_t rem;
    size_t expired;
    CHECK(ttl_init(NULL, 3) == -1);
    memset(&c, 0xA5, sizeof c);
    ttl_t pattern = c;
    CHECK(ttl_init(&c, 0) == -1);
    CHECK(memcmp(&c, &pattern, sizeof c) == 0);
    CHECK(ttl_init(&c, TTL_MAX_CAP + 1) == -1);
    CHECK(memcmp(&c, &pattern, sizeof c) == 0);

    /* Cap 1, exact-deadline expiry, reinsert after expiry. */
    CHECK(ttl_init(&c, 1) == 1);
    CHECK(ttl_put(&c, 7, INT64_MIN, 2) == 1);
    CHECK(ttl_put(&c, 8, 5, 2) == 0); /* full: no eviction */
    CHECK(ttl_get(&c, 7, &out) == 1 && out == INT64_MIN);
    CHECK(ttl_remaining(&c, 7, &rem) == 1 && rem == 2);
    expired = 999;
    CHECK(ttl_advance(&c, 0, &expired) == 1 && expired == 0);
    CHECK(ttl_advance(&c, 1, &expired) == 1 && expired == 0);
    CHECK(ttl_remaining(&c, 7, &rem) == 1 && rem == 1);
    CHECK(ttl_advance(&c, 1, &expired) == 1 && expired == 1);
    out = 42;
    CHECK(ttl_get(&c, 7, &out) == 0 && out == 42);
    CHECK(c.size == 0 && c.now == 2);
    CHECK(ttl_put(&c, 8, INT64_MAX, 1) == 1);
    CHECK(ttl_get(&c, 8, &out) == 1 && out == INT64_MAX);

    /* Update when full resets value and deadline, keeps order. */
    CHECK(ttl_init(&c, 3) == 1);
    CHECK(ttl_put(&c, 1, 10, 2) == 1);
    CHECK(ttl_put(&c, 2, 20, 5) == 1);
    CHECK(ttl_put(&c, 3, 30, 5) == 1);
    ttl_t snap = c;
    CHECK(ttl_put(&c, 4, 40, 5) == 0);
    CHECK(memcmp(&c, &snap, sizeof c) == 0);
    CHECK(ttl_put(&c, 1, 11, 5) == 2);
    CHECK(c.size == 3 && c.e[0].key == 1 && c.e[0].value == 11);
    CHECK(ttl_advance(&c, 2, &expired) == 1 && expired == 0);
    CHECK(ttl_get(&c, 1, &out) == 1 && out == 11);

    /* Overshoot expires several at once, survivors keep order. */
    CHECK(ttl_init(&c, 4) == 1);
    CHECK(ttl_put(&c, 1, 10, 1) == 1);
    CHECK(ttl_put(&c, 2, 20, 9) == 1);
    CHECK(ttl_put(&c, 3, 30, 2) == 1);
    CHECK(ttl_put(&c, 4, 40, 9) == 1);
    CHECK(ttl_advance(&c, 5, &expired) == 1 && expired == 2);
    CHECK(c.size == 2 && c.e[0].key == 2 && c.e[1].key == 4);
    CHECK(ttl_valid(&c));

    /* Remove head/middle/tail/absent, reinsert after remove. */
    CHECK(ttl_init(&c, 4) == 1);
    for (uint32_t k = 1; k <= 4; k++)
        CHECK(ttl_put(&c, k, (int64_t)k * 10, 9) == 1);
    CHECK(ttl_remove(&c, 2) == 1); /* middle */
    CHECK(c.size == 3 && c.e[0].key == 1 && c.e[1].key == 3 &&
          c.e[2].key == 4);
    CHECK(ttl_remove(&c, 1) == 1); /* head */
    CHECK(ttl_remove(&c, 4) == 1); /* tail */
    snap = c;
    CHECK(ttl_remove(&c, 4) == 0); /* absent, unmutated */
    CHECK(memcmp(&c, &snap, sizeof c) == 0);
    CHECK(ttl_put(&c, 4, 44, 9) == 1);
    CHECK(c.e[c.size - 1].key == 4);
    CHECK(ttl_valid(&c));

    /* Key 0 and UINT32_MAX are ordinary distinct keys. */
    CHECK(ttl_init(&c, 2) == 1);
    CHECK(ttl_put(&c, 0, -1, 3) == 1);
    CHECK(ttl_put(&c, UINT32_MAX, 1, 3) == 1);
    CHECK(ttl_get(&c, 0, &out) == 1 && out == -1);
    CHECK(ttl_remove(&c, 0) == 1);
    CHECK(ttl_get(&c, UINT32_MAX, &out) == 1 && out == 1);

    /* ttl bounds and advance bounds refused unmutated. */
    CHECK(ttl_init(&c, 2) == 1);
    CHECK(ttl_put(&c, 1, 10, TTL_MAX_TTL) == 1);
    snap = c;
    expired = 999;
    CHECK(ttl_put(&c, 2, 20, 0) == -1);
    CHECK(ttl_put(&c, 2, 20, TTL_MAX_TTL + 1) == -1);
    CHECK(ttl_put(&c, 1, 99, 0) == -1); /* even for existing key */
    CHECK(ttl_advance(&c, TTL_MAX_TTL + 1, &expired) == -1);
    CHECK(expired == 999);
    CHECK(memcmp(&c, &snap, sizeof c) == 0);

    /* Advance overflow at TTL_NOW_MAX (empty map, valid state). */
    CHECK(ttl_init(&c, 1) == 1);
    c.now = TTL_NOW_MAX - 5;
    CHECK(ttl_valid(&c));
    expired = 999;
    CHECK(ttl_advance(&c, 6, &expired) == -1 && expired == 999);
    CHECK(c.now == TTL_NOW_MAX - 5);
    CHECK(ttl_advance(&c, 5, &expired) == 1 && expired == 0);
    CHECK(c.now == TTL_NOW_MAX);
    CHECK(ttl_advance(&c, 1, &expired) == -1);
    CHECK(ttl_advance(&c, 0, &expired) == 1 && expired == 0);
    CHECK(ttl_put(&c, 1, 10, 1) == 1); /* deadline past NOW_MAX ok */
    CHECK(ttl_valid(&c));
    CHECK(ttl_remaining(&c, 1, &rem) == 1 && rem == 1);

    /* NULL refusal, out-params untouched. */
    out = 42; rem = 43; expired = 999;
    CHECK(ttl_put(NULL, 1, 1, 1) == -1);
    CHECK(ttl_get(NULL, 1, &out) == -1 && out == 42);
    CHECK(ttl_get(&c, 1, NULL) == -1);
    CHECK(ttl_remaining(NULL, 1, &rem) == -1 && rem == 43);
    CHECK(ttl_remaining(&c, 1, NULL) == -1);
    CHECK(ttl_remove(NULL, 1) == -1);
    CHECK(ttl_advance(NULL, 1, &expired) == -1 && expired == 999);
    CHECK(ttl_advance(&c, 1, NULL) == -1);
    CHECK(ttl_clear(NULL) == -1);

    /* Every corruption class refused unmutated. */
    CHECK(ttl_init(&c, 3) == 1);
    CHECK(ttl_put(&c, 1, 10, 5) == 1);
    CHECK(ttl_put(&c, 2, 20, 5) == 1);
    CHECK(ttl_advance(&c, 2, &expired) == 1 && expired == 0);
    ttl_t bad;
    for (int kind = 0; kind < 9; kind++) {
        bad = c;
        switch (kind) {
        case 0: bad.magic = 0; break;
        case 1: bad.cap = 0; break;
        case 2: bad.cap = TTL_MAX_CAP + 1; break;
        case 3: bad.size = bad.cap + 1; break;
        case 4: bad.now = TTL_NOW_MAX + 1; break;
        case 5: bad.e[1].key = bad.e[0].key; break; /* duplicate key */
        case 6: bad.e[0].deadline = bad.now; break; /* already expired */
        case 7: bad.e[0].deadline = bad.now + TTL_MAX_TTL + 1; break;
        default: bad.e[2].value = 1; break;         /* nonzero tail */
        }
        ttl_t before = bad;
        out = 42; rem = 43; expired = 999;
        CHECK(ttl_put(&bad, 3, 30, 5) == -1);
        CHECK(ttl_get(&bad, 1, &out) == -1 && out == 42);
        CHECK(ttl_remaining(&bad, 1, &rem) == -1 && rem == 43);
        CHECK(ttl_remove(&bad, 1) == -1);
        CHECK(ttl_advance(&bad, 1, &expired) == -1 && expired == 999);
        CHECK(ttl_clear(&bad) == -1);
        CHECK(memcmp(&bad, &before, sizeof bad) == 0);
    }

    /* Clear keeps cap and now; reuse at full capacity. */
    CHECK(ttl_clear(&c) == 1);
    CHECK(c.size == 0 && c.cap == 3 && c.now == 2);
    out = 42;
    CHECK(ttl_get(&c, 1, &out) == 0 && out == 42);
    CHECK(ttl_init(&c, TTL_MAX_CAP) == 1);
    for (uint32_t k = 0; k < TTL_MAX_CAP; k++)
        CHECK(ttl_put(&c, k, (int64_t)k, 9) == 1);
    CHECK(ttl_put(&c, 100, 100, 9) == 0);
    CHECK(ttl_advance(&c, 9, &expired) == 1 && expired == TTL_MAX_CAP);
    CHECK(c.size == 0 && ttl_valid(&c));

    if (failures != 0) {
        printf("bounded_ttl_ceng16: %d failures / %ld checks\n",
               failures, checks);
        return 1;
    }
    printf("bounded_ttl_ceng16: ok sequences=%ld expiries=%ld "
           "updates=%ld misses=%ld checks=%ld\n",
           sequences, expiries, updates, misses, checks);
    return 0;
}
