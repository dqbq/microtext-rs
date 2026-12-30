/* bounded_heap_ceng09.c -- bounded min-heap primitive (c-eng-09).
 *
 * Leader permission #1355, opinion #1357 and slice #1369 in agi-lab.
 *
 * Why: repeatedly taking the smallest pending item (next deadline,
 * cheapest candidate) needs exact order with refusals -- not silent
 * loss or corruption -- when the store is full, empty, or damaged.
 * Push on a full heap and pop/peek on an empty heap are refused and
 * leave state and the output slot untouched.
 *
 * Invariants: 1 <= cap <= HEAP_MAX, len <= cap, and for every
 * i in [1, len): a[(i-1)/2] <= a[i] (min-heap order, so a[0] is a
 * minimum).  Every operation re-checks the invariant first, so a
 * hand-corrupted array is refused instead of yielding a wrong
 * "minimum".  All loops are bounded by HEAP_MAX.
 *
 * Hand-written C11, no dependencies.  A binary heap is a standard,
 * prior technique: no novelty claim (Condition 8), no AGI claim.
 * CI is the judge; no local build was run.
 */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define HEAP_MAX 64u

typedef struct {
    int64_t a[HEAP_MAX];
    size_t len;
    size_t cap;
} BoundedHeap;

static bool heap_valid(const BoundedHeap *h)
{
    if (h == NULL || h->cap < 1u || h->cap > HEAP_MAX
        || h->len > h->cap) {
        return false;
    }
    for (size_t i = 1u; i < h->len; i++) {
        if (h->a[(i - 1u) / 2u] > h->a[i]) {
            return false;
        }
    }
    return true;
}

static bool heap_init(BoundedHeap *h, size_t cap)
{
    if (h == NULL || cap < 1u || cap > HEAP_MAX) {
        return false;
    }
    h->len = 0u;
    h->cap = cap;
    for (size_t i = 0u; i < HEAP_MAX; i++) {
        h->a[i] = 0;
    }
    return true;
}

static void heap_swap(BoundedHeap *h, size_t i, size_t j)
{
    int64_t tmp = h->a[i];
    h->a[i] = h->a[j];
    h->a[j] = tmp;
}

/* False, state unchanged, when invalid or full. */
static bool heap_push(BoundedHeap *h, int64_t value)
{
    if (!heap_valid(h) || h->len >= h->cap) {
        return false;
    }
    size_t i = h->len;
    h->a[i] = value;
    h->len++;
    while (i > 0u) {
        size_t parent = (i - 1u) / 2u;
        if (h->a[parent] <= h->a[i]) {
            break;
        }
        heap_swap(h, parent, i);
        i = parent;
    }
    return true;
}

/* False, *out untouched, when invalid or empty. */
static bool heap_peek(const BoundedHeap *h, int64_t *out)
{
    if (!heap_valid(h) || out == NULL || h->len == 0u) {
        return false;
    }
    *out = h->a[0];
    return true;
}

/* False, state and *out untouched, when invalid or empty. */
static bool heap_pop(BoundedHeap *h, int64_t *out)
{
    if (!heap_valid(h) || out == NULL || h->len == 0u) {
        return false;
    }
    *out = h->a[0];
    h->len--;
    if (h->len == 0u) {
        return true;
    }
    h->a[0] = h->a[h->len];
    size_t i = 0u;
    for (;;) {
        size_t left = 2u * i + 1u;
        size_t right = left + 1u;
        size_t smallest = i;
        if (left < h->len && h->a[left] < h->a[smallest]) {
            smallest = left;
        }
        if (right < h->len && h->a[right] < h->a[smallest]) {
            smallest = right;
        }
        if (smallest == i) {
            break;
        }
        heap_swap(h, i, smallest);
        i = smallest;
    }
    return true;
}

static bool heap_clear(BoundedHeap *h)
{
    if (!heap_valid(h)) {
        return false;
    }
    h->len = 0u;
    return true;
}

static int failures = 0;

static void expect(bool cond, const char *what)
{
    if (!cond) {
        failures++;
        printf("FAIL: %s\n", what);
    }
}

int main(void)
{
    BoundedHeap h;
    int64_t out = 777;

    /* Init refusals leave a usable heap untouched. */
    expect(heap_init(&h, 5u), "init cap=5");
    expect(!heap_init(&h, 0u), "init cap=0 refused");
    expect(!heap_init(&h, HEAP_MAX + 1u), "init over max refused");
    expect(!heap_init(NULL, 5u), "init NULL refused");
    expect(h.cap == 5u && h.len == 0u, "failed init untouched");

    /* Empty refusals leave *out untouched. */
    expect(!heap_peek(&h, &out) && out == 777, "peek empty refused");
    expect(!heap_pop(&h, &out) && out == 777 && h.len == 0u,
           "pop empty refused");
    expect(!heap_push(NULL, 1), "push NULL refused");
    expect(!heap_peek(NULL, &out) && out == 777, "peek NULL refused");
    expect(!heap_pop(&h, NULL), "pop NULL out refused");
    expect(!heap_clear(NULL), "clear NULL refused");

    /* Push out of order; peek is the minimum and does not consume. */
    expect(heap_push(&h, 30) && heap_push(&h, 10)
           && heap_push(&h, 20) && heap_push(&h, 10),
           "pushes");
    expect(heap_peek(&h, &out) && out == 10 && h.len == 4u,
           "peek minimum, len kept");
    expect(heap_pop(&h, &out) && out == 10, "pop first 10");
    expect(heap_pop(&h, &out) && out == 10, "pop duplicate 10");
    expect(heap_pop(&h, &out) && out == 20, "pop 20");
    expect(heap_pop(&h, &out) && out == 30, "pop 30");
    expect(h.len == 0u, "drained");

    /* Interleaved push/pop keeps the true minimum each time. */
    expect(heap_push(&h, 5) && heap_push(&h, 1), "interleave push");
    expect(heap_pop(&h, &out) && out == 1, "interleave pop 1");
    expect(heap_push(&h, 0) && heap_push(&h, 9), "interleave push 2");
    expect(heap_pop(&h, &out) && out == 0, "interleave pop 0");
    expect(heap_pop(&h, &out) && out == 5, "interleave pop 5");
    expect(heap_pop(&h, &out) && out == 9, "interleave pop 9");

    /* Full refusal changes nothing; extremes order correctly. */
    expect(heap_init(&h, 3u), "init cap=3");
    expect(heap_push(&h, INT64_MAX) && heap_push(&h, INT64_MIN)
           && heap_push(&h, 0), "push extremes");
    expect(!heap_push(&h, -1) && h.len == 3u, "push full refused");
    expect(heap_pop(&h, &out) && out == INT64_MIN, "pop INT64_MIN");
    expect(heap_pop(&h, &out) && out == 0, "pop zero");
    expect(heap_pop(&h, &out) && out == INT64_MAX, "pop INT64_MAX");

    /* Capacity 1 edge, then clear keeps capacity. */
    expect(heap_init(&h, 1u) && heap_push(&h, -7), "cap=1 push");
    expect(!heap_push(&h, 7) && h.len == 1u, "cap=1 full refused");
    expect(heap_clear(&h) && h.len == 0u && h.cap == 1u, "clear");
    expect(heap_push(&h, 7) && heap_pop(&h, &out) && out == 7,
           "reuse after clear");

    /* Corrupted state is refused, never answered from. */
    expect(heap_init(&h, 4u), "init for corruption");
    expect(heap_push(&h, 1) && heap_push(&h, 2) && heap_push(&h, 3),
           "corruption setup");
    h.a[0] = 99; /* breaks heap order: 99 > children */
    out = 777;
    expect(!heap_peek(&h, &out) && out == 777, "corrupt peek refused");
    expect(!heap_pop(&h, &out) && out == 777 && h.len == 3u,
           "corrupt pop refused");
    expect(!heap_push(&h, 0) && h.len == 3u, "corrupt push refused");
    expect(heap_init(&h, 4u) && heap_push(&h, 1), "reinit after corrupt");
    h.len = 5u; /* len over cap */
    expect(!heap_peek(&h, &out) && out == 777, "len>cap refused");

    /* Max capacity, descending inserts pop in ascending order. */
    expect(heap_init(&h, HEAP_MAX), "init max");
    bool filled = true;
    for (size_t i = 0u; i < HEAP_MAX; i++) {
        filled = filled
            && heap_push(&h, (int64_t)(HEAP_MAX - i));
    }
    expect(filled && h.len == HEAP_MAX, "max filled");
    expect(!heap_push(&h, 0), "max full refused");
    bool ascending = true;
    for (size_t i = 1u; i <= HEAP_MAX; i++) {
        ascending = ascending && heap_pop(&h, &out)
            && out == (int64_t)i;
    }
    expect(ascending && h.len == 0u, "max pops ascending 1..64");

    /* Exhaustive: every length-4 sequence over {0,1,2} (81 cases);
     * pops are non-decreasing and preserve the value multiset. */
    for (unsigned code = 0u; code < 81u; code++) {
        unsigned counts[3] = {0u, 0u, 0u};
        unsigned rest = code;
        expect(heap_init(&h, 4u), "exhaustive init");
        for (unsigned k = 0u; k < 4u; k++) {
            unsigned v = rest % 3u;
            rest /= 3u;
            counts[v]++;
            expect(heap_push(&h, (int64_t)v), "exhaustive push");
        }
        int64_t prev = -1;
        for (unsigned k = 0u; k < 4u; k++) {
            expect(heap_pop(&h, &out), "exhaustive pop");
            expect(out >= prev && out >= 0 && out <= 2,
                   "exhaustive pops non-decreasing");
            if (out >= 0 && out <= 2) {
                counts[(unsigned)out]--;
            }
            prev = out;
        }
        expect(counts[0] == 0u && counts[1] == 0u && counts[2] == 0u
               && h.len == 0u,
               "exhaustive multiset preserved");
    }

    if (failures != 0) {
        printf("bounded-heap-ceng09: %d failure(s)\n", failures);
        return 1;
    }
    printf("bounded-heap-ceng09-ok\n");
    return 0;
}
