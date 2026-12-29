/*
 * overflow_guard_ceng04.c -- c-eng-04 (agi-lab, leader permission #723)
 *
 * Checked size_t arithmetic and span bounds guards, own-written from
 * scratch (Condition 8). Checked arithmetic is standard practice; no
 * novelty claim is made for this file.
 *
 * Why: input-structure checkers (stable ids, strict UTF-8, multiset
 * overlap) say nothing about arithmetic. A count/length sum that wraps
 * size_t silently turns a bounds check into a pass: offset+len can wrap
 * to a small value that looks in-range. These helpers make the wrap
 * case an explicit failure instead.
 *
 * Contract: on failure the output parameter is left untouched, so a
 * caller that ignores the return value keeps its old capacity/length
 * rather than a wrapped one. (Callers should still check the return.)
 */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/* *out = a + b, or false (out untouched) if that would wrap. */
static bool checked_add_size(size_t a, size_t b, size_t *out)
{
    if (b > SIZE_MAX - a)
        return false;
    *out = a + b;
    return true;
}

/* *out = a * b, or false (out untouched) if that would wrap. */
static bool checked_mul_size(size_t a, size_t b, size_t *out)
{
    if (a != 0 && b > SIZE_MAX / a)
        return false;
    *out = a * b;
    return true;
}

/*
 * True iff the span [offset, offset+len) lies inside [0, total).
 * Written as len <= total - offset (after offset <= total) so no
 * intermediate sum can wrap: span_within(SIZE_MAX, 1, SIZE_MAX) is
 * false, where the naive offset + len <= total would wrap to 0 and
 * wrongly pass. A zero-length span at offset == total is inside.
 */
static bool span_within(size_t offset, size_t len, size_t total)
{
    if (offset > total)
        return false;
    return len <= total - offset;
}

/*
 * Capacity growth by doubling from cur until it holds needed elements.
 * Starts at 8 from empty. If doubling would overflow size_t, falls
 * back to exactly needed (which is representable by construction)
 * instead of wrapping to a small capacity. Never returns less than
 * needed and never shrinks cur.
 */
static size_t grow_capacity(size_t cur, size_t needed)
{
    size_t cap = cur != 0 ? cur : 8;
    if (needed <= cur)
        return cur;
    while (cap < needed) {
        if (cap > SIZE_MAX / 2) {
            cap = needed;
            break;
        }
        cap *= 2;
    }
    return cap;
}

/*
 * Byte size for a grown capacity: grow, then checked-multiply by the
 * element size. False (out untouched) if the byte count would wrap,
 * e.g. SIZE_MAX elements of 2 bytes each.
 */
static bool capacity_bytes(size_t cur, size_t needed, size_t elem_size,
                           size_t *out)
{
    size_t cap = grow_capacity(cur, needed);
    return checked_mul_size(cap, elem_size, out);
}

static int failures;

#define CHECK(cond)                                                     \
    do {                                                                \
        if (!(cond)) {                                                  \
            printf("FAIL line %d: %s\n", __LINE__, #cond);              \
            failures++;                                                 \
        }                                                               \
    } while (0)

int main(void)
{
    size_t out;

    /* checked_add_size: ordinary, edge, and wrap cases. */
    out = 111;
    CHECK(checked_add_size(2, 3, &out) && out == 5);
    CHECK(checked_add_size(SIZE_MAX, 0, &out) && out == SIZE_MAX);
    out = 222;
    CHECK(!checked_add_size(SIZE_MAX, 1, &out) && out == 222);
    CHECK(!checked_add_size(SIZE_MAX - 4, 5, &out) && out == 222);
    CHECK(checked_add_size(SIZE_MAX - 4, 4, &out) && out == SIZE_MAX);

    /* checked_mul_size: ordinary, zero, and wrap cases. */
    CHECK(checked_mul_size(6, 7, &out) && out == 42);
    CHECK(checked_mul_size(0, SIZE_MAX, &out) && out == 0);
    CHECK(checked_mul_size(SIZE_MAX, 1, &out) && out == SIZE_MAX);
    out = 333;
    CHECK(!checked_mul_size(SIZE_MAX, 2, &out) && out == 333);
    CHECK(!checked_mul_size(SIZE_MAX / 2 + 1, 2, &out) && out == 333);
    CHECK(checked_mul_size(SIZE_MAX / 2, 2, &out) &&
          out == SIZE_MAX - 1);

    /* span_within: inside, at the edge, past it, and the wrap trap. */
    CHECK(span_within(0, 10, 10));
    CHECK(span_within(9, 1, 10));
    CHECK(span_within(10, 0, 10));
    CHECK(span_within(0, 0, 0));
    CHECK(!span_within(10, 1, 10));
    CHECK(!span_within(11, 0, 10));
    CHECK(!span_within(5, SIZE_MAX, 10));
    CHECK(!span_within(SIZE_MAX, 1, SIZE_MAX));
    CHECK(span_within(SIZE_MAX, 0, SIZE_MAX));

    /* grow_capacity: from empty, no shrink, doubling, overflow cap. */
    CHECK(grow_capacity(0, 1) == 8);
    CHECK(grow_capacity(0, 8) == 8);
    CHECK(grow_capacity(0, 9) == 16);
    CHECK(grow_capacity(8, 8) == 8);
    CHECK(grow_capacity(8, 9) == 16);
    CHECK(grow_capacity(16, 100) == 128);
    CHECK(grow_capacity(128, 3) == 128);
    CHECK(grow_capacity(SIZE_MAX / 2 + 1, SIZE_MAX) == SIZE_MAX);
    CHECK(grow_capacity(0, SIZE_MAX) == SIZE_MAX);

    /* capacity_bytes: grown bytes, and element-size wrap rejection. */
    CHECK(capacity_bytes(16, 100, 8, &out) && out == 1024);
    CHECK(capacity_bytes(0, 1, 1, &out) && out == 8);
    out = 444;
    CHECK(!capacity_bytes(0, SIZE_MAX, 2, &out) && out == 444);
    CHECK(capacity_bytes(0, SIZE_MAX, 1, &out) && out == SIZE_MAX);

    if (failures != 0) {
        printf("c-eng-04 overflow guard: %d FAILURES\n", failures);
        return 1;
    }
    printf("c-eng-04 overflow guard: ALL CHECKS PASS "
           "(add/mul wrap rejected, span wrap trap closed, "
           "growth capped at needed on overflow)\n");
    return 0;
}
