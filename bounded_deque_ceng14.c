/* bounded_deque_ceng14.c -- bounded double-ended queue (c-eng-14).
 *
 * Leader permission brainGAS #1540, opinion #1545, discussion
 * #1550 in agi-lab; owner last #328, owner approved whole team /
 * everyone pushes and clone work/push despite flags 2026-12-30.
 * Clone flagged, so plain-read + GitHub API fallback; no local
 * build/test ran, CI is the judge.
 *
 * Distinct from prior c-eng slices: ring ceng06 is a single-ended
 * FIFO overwrite/refuse buffer, stack ceng07 is LIFO only, heap
 * ceng09 orders by priority, sorted-set ceng13 orders by key,
 * hashset/bitset/arena/union-find answer membership/allocation/
 * connectivity.  None offers insertion and removal at BOTH ends
 * with front-to-back order as the contract.
 *
 * Contract: capacity chosen once at init, 1..DEQUE_MAX_CAP,
 * storage inline, no allocation, no resize, no eviction.
 * push_front/push_back return 1 stored, 0 full (nothing mutated),
 * -1 refused (NULL or corrupted state: cap out of range,
 * size > cap, head >= cap).  pop_front/pop_back/peek_front/
 * peek_back return 1 with *out set, 0 empty (*out untouched),
 * -1 refused (NULL deque/out or corrupted; *out untouched).
 * Refused and full/empty operations never mutate the deque.
 * All four end operations are O(1) index arithmetic.
 *
 * Witness: exhaustive replay of every sequence of length 7 over
 * six operations {push_front 0, push_front 1, push_back 0,
 * push_back 1, pop_front, pop_back} (6^7 = 279936 sequences) on
 * a cap-3 deque against a plain array-list reference model,
 * checking after every step the return code, size, exact
 * front-to-back contents, and both peeks; plus targeted cap-1,
 * full-refusal-untouched (byte snapshot), empty-pop/peek
 * out-untouched, wraparound order, int64 extremes, NULL,
 * corrupted-state refusal, and clear-reuse cases.
 *
 * Hand-written C11, no dependencies.  A circular-buffer deque is
 * a classical, prior technique: no novelty claim (Condition 8),
 * no AGI claim.  Finite witness only: cap 3 exhaustive over the
 * six operations above, other capacities/values targeted only.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define DEQUE_MAX_CAP 8u

typedef struct {
    int64_t buf[DEQUE_MAX_CAP];
    size_t cap;
    size_t head; /* index of front element when size > 0 */
    size_t size;
} deque_t;

static int deque_valid(const deque_t *d) {
    return d != NULL && d->cap >= 1 && d->cap <= DEQUE_MAX_CAP &&
           d->size <= d->cap && d->head < d->cap;
}

static int deque_init(deque_t *d, size_t cap) {
    if (d == NULL || cap < 1 || cap > DEQUE_MAX_CAP) return -1;
    memset(d, 0, sizeof *d);
    d->cap = cap;
    return 1;
}

static int deque_push_back(deque_t *d, int64_t v) {
    if (!deque_valid(d)) return -1;
    if (d->size == d->cap) return 0;
    d->buf[(d->head + d->size) % d->cap] = v;
    d->size++;
    return 1;
}

static int deque_push_front(deque_t *d, int64_t v) {
    if (!deque_valid(d)) return -1;
    if (d->size == d->cap) return 0;
    d->head = (d->head + d->cap - 1) % d->cap;
    d->buf[d->head] = v;
    d->size++;
    return 1;
}

static int deque_pop_front(deque_t *d, int64_t *out) {
    if (!deque_valid(d) || out == NULL) return -1;
    if (d->size == 0) return 0;
    *out = d->buf[d->head];
    d->head = (d->head + 1) % d->cap;
    d->size--;
    return 1;
}

static int deque_pop_back(deque_t *d, int64_t *out) {
    if (!deque_valid(d) || out == NULL) return -1;
    if (d->size == 0) return 0;
    *out = d->buf[(d->head + d->size - 1) % d->cap];
    d->size--;
    return 1;
}

static int deque_peek_front(const deque_t *d, int64_t *out) {
    if (!deque_valid(d) || out == NULL) return -1;
    if (d->size == 0) return 0;
    *out = d->buf[d->head];
    return 1;
}

static int deque_peek_back(const deque_t *d, int64_t *out) {
    if (!deque_valid(d) || out == NULL) return -1;
    if (d->size == 0) return 0;
    *out = d->buf[(d->head + d->size - 1) % d->cap];
    return 1;
}

static int deque_clear(deque_t *d) {
    if (!deque_valid(d)) return -1;
    d->head = 0;
    d->size = 0;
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

/* Reference model: plain list, front at ref[0]. */
typedef struct {
    int64_t v[DEQUE_MAX_CAP];
    size_t cap;
    size_t size;
} ref_t;

static int ref_push_back(ref_t *r, int64_t v) {
    if (r->size == r->cap) return 0;
    r->v[r->size++] = v;
    return 1;
}
static int ref_push_front(ref_t *r, int64_t v) {
    if (r->size == r->cap) return 0;
    memmove(&r->v[1], &r->v[0], r->size * sizeof r->v[0]);
    r->v[0] = v;
    r->size++;
    return 1;
}
static int ref_pop_front(ref_t *r, int64_t *out) {
    if (r->size == 0) return 0;
    *out = r->v[0];
    memmove(&r->v[0], &r->v[1], (r->size - 1) * sizeof r->v[0]);
    r->size--;
    return 1;
}
static int ref_pop_back(ref_t *r, int64_t *out) {
    if (r->size == 0) return 0;
    *out = r->v[r->size - 1];
    r->size--;
    return 1;
}

static void check_matches(const deque_t *d, const ref_t *r) {
    int64_t out = 777;
    CHECK(d->size == r->size);
    for (size_t i = 0; i < r->size; i++)
        CHECK(d->buf[(d->head + i) % d->cap] == r->v[i]);
    if (r->size == 0) {
        CHECK(deque_peek_front(d, &out) == 0 && out == 777);
        CHECK(deque_peek_back(d, &out) == 0 && out == 777);
    } else {
        CHECK(deque_peek_front(d, &out) == 1 && out == r->v[0]);
        CHECK(deque_peek_back(d, &out) == 1 && out == r->v[r->size - 1]);
    }
}

int main(void) {
    /* Exhaustive: 6^7 sequences, cap 3. */
    long sequences = 0;
    for (long code = 0; code < 279936L; code++) {
        deque_t d;
        ref_t r;
        long c = code;
        CHECK(deque_init(&d, 3) == 1);
        memset(&r, 0, sizeof r);
        r.cap = 3;
        for (int step = 0; step < 7; step++) {
            int op = (int)(c % 6);
            c /= 6;
            int64_t got = 555, want = 555;
            int grc, wrc;
            switch (op) {
            case 0: grc = deque_push_front(&d, 0); wrc = ref_push_front(&r, 0); break;
            case 1: grc = deque_push_front(&d, 1); wrc = ref_push_front(&r, 1); break;
            case 2: grc = deque_push_back(&d, 0);  wrc = ref_push_back(&r, 0);  break;
            case 3: grc = deque_push_back(&d, 1);  wrc = ref_push_back(&r, 1);  break;
            case 4: grc = deque_pop_front(&d, &got); wrc = ref_pop_front(&r, &want); break;
            default: grc = deque_pop_back(&d, &got); wrc = ref_pop_back(&r, &want); break;
            }
            CHECK(grc == wrc);
            if (op >= 4) CHECK(got == want); /* both 555 when empty */
            check_matches(&d, &r);
        }
        sequences++;
    }
    CHECK(sequences == 279936L);

    /* Targeted cases. */
    deque_t d;
    int64_t out;
    CHECK(deque_init(NULL, 3) == -1);
    CHECK(deque_init(&d, 0) == -1);
    CHECK(deque_init(&d, DEQUE_MAX_CAP + 1) == -1);

    /* Cap 1: both ends are the same slot. */
    CHECK(deque_init(&d, 1) == 1);
    out = 42;
    CHECK(deque_pop_front(&d, &out) == 0 && out == 42);
    CHECK(deque_pop_back(&d, &out) == 0 && out == 42);
    CHECK(deque_push_front(&d, INT64_MIN) == 1);
    CHECK(deque_push_back(&d, 9) == 0);
    CHECK(deque_push_front(&d, 9) == 0);
    CHECK(deque_peek_back(&d, &out) == 1 && out == INT64_MIN);
    CHECK(deque_pop_back(&d, &out) == 1 && out == INT64_MIN);
    CHECK(deque_push_back(&d, INT64_MAX) == 1);
    CHECK(deque_pop_front(&d, &out) == 1 && out == INT64_MAX);

    /* Full refusal leaves the deque byte-identical. */
    CHECK(deque_init(&d, 3) == 1);
    CHECK(deque_push_back(&d, 10) == 1);
    CHECK(deque_push_back(&d, 20) == 1);
    CHECK(deque_push_front(&d, 5) == 1); /* 5 10 20 */
    deque_t snap = d;
    CHECK(deque_push_back(&d, 99) == 0);
    CHECK(deque_push_front(&d, 99) == 0);
    CHECK(memcmp(&d, &snap, sizeof d) == 0);

    /* Wraparound: drain front, refill back, order preserved. */
    CHECK(deque_pop_front(&d, &out) == 1 && out == 5);
    CHECK(deque_pop_front(&d, &out) == 1 && out == 10);
    CHECK(deque_push_back(&d, 30) == 1);
    CHECK(deque_push_front(&d, 15) == 1); /* 15 20 30 */
    CHECK(deque_pop_back(&d, &out) == 1 && out == 30);
    CHECK(deque_pop_front(&d, &out) == 1 && out == 15);
    CHECK(deque_pop_front(&d, &out) == 1 && out == 20);
    out = 42;
    CHECK(deque_peek_front(&d, &out) == 0 && out == 42);

    /* NULL and corrupted-state refusal, out untouched. */
    CHECK(deque_init(&d, 4) == 1);
    CHECK(deque_push_back(&d, 7) == 1);
    out = 42;
    CHECK(deque_push_back(NULL, 1) == -1);
    CHECK(deque_pop_front(NULL, &out) == -1 && out == 42);
    CHECK(deque_pop_front(&d, NULL) == -1);
    CHECK(deque_peek_back(&d, NULL) == -1);
    deque_t bad = d; bad.cap = 0;
    CHECK(deque_push_back(&bad, 1) == -1);
    bad = d; bad.cap = DEQUE_MAX_CAP + 1;
    CHECK(deque_push_front(&bad, 1) == -1);
    bad = d; bad.size = bad.cap + 1;
    CHECK(deque_pop_front(&bad, &out) == -1 && out == 42);
    bad = d; bad.head = bad.cap;
    CHECK(deque_peek_front(&bad, &out) == -1 && out == 42);
    CHECK(deque_clear(NULL) == -1);

    /* Clear and reuse. */
    CHECK(deque_clear(&d) == 1);
    CHECK(d.size == 0);
    CHECK(deque_push_front(&d, -1) == 1);
    CHECK(deque_pop_back(&d, &out) == 1 && out == -1);

    if (failures != 0) {
        printf("bounded_deque_ceng14: %d failures / %ld checks\n",
               failures, checks);
        return 1;
    }
    printf("bounded_deque_ceng14: ok sequences=%ld checks=%ld\n",
           sequences, checks);
    return 0;
}
