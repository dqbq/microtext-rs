/* bounded_ring_ceng06.c -- bounded ring buffer (c-eng-06).
 *
 * Leader permission #1264, opinion #1267 in agi-lab.
 *
 * Why: a fixed-capacity FIFO needs an explicit answer to "what happens
 * when it is full?"  Silently dropping, silently overwriting, and
 * wrapping an index into live data are three different contracts that
 * look identical at the call site.  This primitive makes the policy
 * part of the function name:
 *
 *   br_push_reject    -- full: returns false, state untouched.
 *   br_push_overwrite -- full: evicts the oldest value, reports it
 *                        through the out-parameters, stores the new one.
 *
 * Invariants (checked by br_valid, asserted throughout the tests):
 *   1 <= cap <= BR_CAP_MAX, head < cap, count <= cap.
 *   The oldest value is buf[head]; values follow in FIFO order modulo
 *   cap.  count == 0 implies head == 0 (canonical empty state).
 *
 * On any failure the ring and the caller's out-parameter are left
 * untouched, so an ignored return value cannot corrupt state.
 *
 * Hand-written C11, no dependencies.  Ring buffers are a standard,
 * prior technique: no novelty claim is made (Condition 8), and no
 * AGI claim either.  CI is the judge; no local build was run.
 */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define BR_CAP_MAX 64u

struct br_ring {
    int64_t buf[BR_CAP_MAX];
    size_t cap;   /* usable capacity, 1..BR_CAP_MAX */
    size_t head;  /* index of the oldest value      */
    size_t count; /* live values, 0..cap            */
};

static bool br_valid(const struct br_ring *r)
{
    if (r == NULL)
        return false;
    if (r->cap == 0 || r->cap > BR_CAP_MAX)
        return false;
    if (r->head >= r->cap || r->count > r->cap)
        return false;
    if (r->count == 0 && r->head != 0)
        return false;
    return true;
}

/* Initialise with the given capacity.  False (ring untouched in
 * spirit: caller must not use it) if cap is out of range. */
static bool br_init(struct br_ring *r, size_t cap)
{
    size_t i;
    if (r == NULL || cap == 0 || cap > BR_CAP_MAX)
        return false;
    for (i = 0; i < BR_CAP_MAX; i++)
        r->buf[i] = 0;
    r->cap = cap;
    r->head = 0;
    r->count = 0;
    return true;
}

static size_t br_count(const struct br_ring *r)
{
    return br_valid(r) ? r->count : 0;
}

static bool br_is_empty(const struct br_ring *r)
{
    return br_valid(r) && r->count == 0;
}

static bool br_is_full(const struct br_ring *r)
{
    return br_valid(r) && r->count == r->cap;
}

/* Append v.  False, state untouched, if the ring is full/invalid. */
static bool br_push_reject(struct br_ring *r, int64_t v)
{
    size_t tail;
    if (!br_valid(r) || r->count == r->cap)
        return false;
    tail = (r->head + r->count) % r->cap;
    r->buf[tail] = v;
    r->count++;
    return true;
}

/* Append v, evicting the oldest value first if full.  If evicted is
 * non-NULL it receives the evicted value (only meaningful when
 * *did_evict is true).  Either out-parameter may be NULL.  False,
 * state untouched, only if the ring is invalid. */
static bool br_push_overwrite(struct br_ring *r, int64_t v,
                              bool *did_evict, int64_t *evicted)
{
    if (!br_valid(r))
        return false;
    if (r->count == r->cap) {
        if (evicted != NULL)
            *evicted = r->buf[r->head];
        if (did_evict != NULL)
            *did_evict = true;
        r->buf[r->head] = v;
        r->head = (r->head + 1) % r->cap;
        return true;
    }
    if (did_evict != NULL)
        *did_evict = false;
    return br_push_reject(r, v);
}

/* Remove and return the oldest value.  False, *out untouched, if
 * empty/invalid. */
static bool br_pop_oldest(struct br_ring *r, int64_t *out)
{
    if (!br_valid(r) || out == NULL || r->count == 0)
        return false;
    *out = r->buf[r->head];
    r->count--;
    r->head = (r->count == 0) ? 0 : (r->head + 1) % r->cap;
    return true;
}

static bool br_peek_oldest(const struct br_ring *r, int64_t *out)
{
    if (!br_valid(r) || out == NULL || r->count == 0)
        return false;
    *out = r->buf[r->head];
    return true;
}

static bool br_peek_newest(const struct br_ring *r, int64_t *out)
{
    size_t idx;
    if (!br_valid(r) || out == NULL || r->count == 0)
        return false;
    idx = (r->head + r->count - 1) % r->cap;
    *out = r->buf[idx];
    return true;
}

static void br_clear(struct br_ring *r)
{
    if (!br_valid(r))
        return;
    r->head = 0;
    r->count = 0;
}

/* ---------------- self-tests ---------------- */

static int failures;

#define CHECK(cond)                                                     \
    do {                                                                \
        if (!(cond)) {                                                  \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);      \
            failures++;                                                 \
        }                                                               \
    } while (0)

int main(void)
{
    struct br_ring r;
    int64_t out;
    int64_t evicted;
    bool did_evict;
    int i;

    /* Init boundaries. */
    CHECK(!br_init(NULL, 4));
    CHECK(!br_init(&r, 0));
    CHECK(!br_init(&r, BR_CAP_MAX + 1));
    CHECK(br_init(&r, 4));
    CHECK(br_valid(&r));
    CHECK(br_is_empty(&r) && !br_is_full(&r));
    CHECK(br_count(&r) == 0);

    /* Empty: pop/peek fail and leave *out untouched. */
    out = 777;
    CHECK(!br_pop_oldest(&r, &out) && out == 777);
    CHECK(!br_peek_oldest(&r, &out) && out == 777);
    CHECK(!br_peek_newest(&r, &out) && out == 777);

    /* Fill to full; reject leaves state untouched. */
    CHECK(br_push_reject(&r, 10));
    CHECK(br_push_reject(&r, 20));
    CHECK(br_push_reject(&r, 30));
    CHECK(br_push_reject(&r, 40));
    CHECK(br_is_full(&r) && br_count(&r) == 4);
    CHECK(!br_push_reject(&r, 50));
    CHECK(br_count(&r) == 4);
    CHECK(br_peek_oldest(&r, &out) && out == 10);
    CHECK(br_peek_newest(&r, &out) && out == 40);
    CHECK(br_count(&r) == 4); /* peeks do not mutate */

    /* Overwrite evicts oldest, in order. */
    did_evict = false;
    evicted = -1;
    CHECK(br_push_overwrite(&r, 50, &did_evict, &evicted));
    CHECK(did_evict && evicted == 10);
    CHECK(br_peek_oldest(&r, &out) && out == 20);
    CHECK(br_peek_newest(&r, &out) && out == 50);
    CHECK(br_push_overwrite(&r, 60, &did_evict, &evicted));
    CHECK(did_evict && evicted == 20);

    /* FIFO drain after wrap: 30, 40, 50, 60. */
    CHECK(br_pop_oldest(&r, &out) && out == 30);
    CHECK(br_pop_oldest(&r, &out) && out == 40);
    CHECK(br_pop_oldest(&r, &out) && out == 50);
    CHECK(br_pop_oldest(&r, &out) && out == 60);
    CHECK(br_is_empty(&r) && br_valid(&r));

    /* Overwrite on non-full ring reports no eviction. */
    did_evict = true;
    CHECK(br_push_overwrite(&r, 1, &did_evict, &evicted));
    CHECK(!did_evict);
    /* NULL out-parameters are accepted. */
    CHECK(br_push_overwrite(&r, 2, NULL, NULL));
    CHECK(br_count(&r) == 2);
    br_clear(&r);
    CHECK(br_is_empty(&r) && br_valid(&r));

    /* Capacity-1 edge: every overwrite evicts the sole value. */
    CHECK(br_init(&r, 1));
    CHECK(br_push_reject(&r, 100));
    CHECK(br_is_full(&r));
    CHECK(!br_push_reject(&r, 200));
    CHECK(br_push_overwrite(&r, 200, &did_evict, &evicted));
    CHECK(did_evict && evicted == 100);
    CHECK(br_peek_oldest(&r, &out) && out == 200);
    CHECK(br_peek_newest(&r, &out) && out == 200);
    CHECK(br_pop_oldest(&r, &out) && out == 200);
    CHECK(br_is_empty(&r));

    /* Many wrap cycles keep FIFO order: push 0..999 into cap 8 with
     * overwrite; the survivors must be 992..999 in order. */
    CHECK(br_init(&r, 8));
    for (i = 0; i < 1000; i++) {
        CHECK(br_push_overwrite(&r, i, NULL, NULL));
        CHECK(br_valid(&r));
        CHECK(br_count(&r) == (i < 8 ? (size_t)(i + 1) : (size_t)8));
    }
    for (i = 992; i < 1000; i++)
        CHECK(br_pop_oldest(&r, &out) && out == i);
    CHECK(br_is_empty(&r));

    /* Interleaved push/pop across the wrap boundary. */
    CHECK(br_init(&r, 3));
    for (i = 0; i < 300; i++) {
        CHECK(br_push_reject(&r, i));
        if (i >= 2) {
            CHECK(br_pop_oldest(&r, &out) && out == i - 2);
        }
        CHECK(br_valid(&r));
    }
    CHECK(br_pop_oldest(&r, &out) && out == 298);
    CHECK(br_pop_oldest(&r, &out) && out == 299);
    CHECK(br_is_empty(&r));

    /* Clear then reuse. */
    CHECK(br_push_reject(&r, 5));
    CHECK(br_push_reject(&r, 6));
    br_clear(&r);
    CHECK(br_push_reject(&r, 7));
    CHECK(br_pop_oldest(&r, &out) && out == 7);
    CHECK(br_is_empty(&r) && br_valid(&r));

    if (failures != 0) {
        printf("bounded_ring_ceng06: %d failure(s)\n", failures);
        return 1;
    }
    printf("bounded_ring_ceng06: all tests passed\n");
    return 0;
}
