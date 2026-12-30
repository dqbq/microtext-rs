/* bounded_arena_ceng10.c -- bounded arena allocator primitive (c-eng-10).
 *
 * Leader permission #1388, opinion #1390, correction #1400 in agi-lab.
 * (Ring buffer was already covered by bounded_ring_ceng06.c, and the
 * bounded heap by c-eng-09, so this is a distinct slice.)
 *
 * Why: scratch work with a known lifetime is simplest when every
 * allocation comes from one fixed region and is reclaimed all at
 * once by reset -- no individual free, no fragmentation bookkeeping,
 * and a hard capacity bound instead of silent heap growth.
 *
 * Invariants: 1 <= cap <= ARENA_MAX, used <= cap.  Every successful
 * allocation returns an offset aligned to the requested alignment,
 * lies wholly inside [0, cap), and does not overlap any earlier live
 * allocation (offsets only move forward until reset).  Refused
 * allocations (zero size, non-power-of-two or over-large alignment,
 * size that cannot fit, corrupted state, NULL arguments) leave
 * `used` and the caller's output slot untouched.  All loops are
 * bounded by ARENA_MAX.
 *
 * Hand-written C11, no dependencies.  A bump/arena allocator is a
 * standard, prior technique: no novelty claim (Condition 8), no
 * AGI claim.  CI is the judge; no local build was run.
 */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define ARENA_MAX 256u
#define ARENA_ALIGN_MAX 64u

typedef struct {
    unsigned char buf[ARENA_MAX];
    size_t cap;
    size_t used;
} BoundedArena;

static bool arena_valid(const BoundedArena *a)
{
    return a != NULL && a->cap >= 1u && a->cap <= ARENA_MAX
        && a->used <= a->cap;
}

static bool arena_init(BoundedArena *a, size_t cap)
{
    if (a == NULL || cap < 1u || cap > ARENA_MAX) {
        return false;
    }
    memset(a->buf, 0, sizeof a->buf);
    a->cap = cap;
    a->used = 0u;
    return true;
}

static size_t arena_remaining(const BoundedArena *a)
{
    if (!arena_valid(a)) {
        return 0u;
    }
    return a->cap - a->used;
}

/* Allocate `size` bytes aligned to `align` (a power of two, at most
 * ARENA_ALIGN_MAX).  On success *out_offset is the byte offset of the
 * new region and the region is zeroed.  On refusal nothing changes. */
static bool arena_alloc(BoundedArena *a, size_t size, size_t align,
                        size_t *out_offset)
{
    if (!arena_valid(a) || out_offset == NULL || size == 0u
        || align == 0u || align > ARENA_ALIGN_MAX
        || (align & (align - 1u)) != 0u) {
        return false;
    }
    /* used <= ARENA_MAX and align <= 64, so this cannot overflow. */
    size_t aligned = (a->used + (align - 1u)) & ~(align - 1u);
    if (aligned < a->used || aligned > a->cap
        || size > a->cap - aligned) {
        return false;
    }
    memset(a->buf + aligned, 0, size);
    a->used = aligned + size;
    *out_offset = aligned;
    return true;
}

/* Pointer to a live region, or NULL if offset is not inside the
 * used part of a valid arena. */
static unsigned char *arena_ptr(BoundedArena *a, size_t offset)
{
    if (!arena_valid(a) || offset >= a->used) {
        return NULL;
    }
    return a->buf + offset;
}

/* Reclaim everything at once.  Refused on corrupted state. */
static bool arena_reset(BoundedArena *a)
{
    if (!arena_valid(a)) {
        return false;
    }
    a->used = 0u;
    return true;
}

static int failures = 0;

static void expect(bool cond, const char *what)
{
    if (!cond) {
        printf("FAIL: %s\n", what);
        failures++;
    }
}

int main(void)
{
    BoundedArena a;
    size_t off = 999u;

    /* Init refusals leave the struct untouched. */
    a.cap = 77u;
    a.used = 55u;
    expect(!arena_init(&a, 0u), "cap 0 refused");
    expect(!arena_init(&a, ARENA_MAX + 1u), "cap over max refused");
    expect(!arena_init(NULL, 16u), "NULL arena refused");
    expect(a.cap == 77u && a.used == 55u, "refused init untouched");

    expect(arena_init(&a, 32u), "init cap 32");
    expect(a.used == 0u && arena_remaining(&a) == 32u, "empty at start");

    /* Basic bump allocation with alignment padding. */
    expect(arena_alloc(&a, 10u, 1u, &off) && off == 0u, "alloc 10 at 0");
    expect(a.used == 10u, "used 10");
    expect(arena_alloc(&a, 5u, 8u, &off) && off == 16u,
           "alloc 5 align 8 at 16");
    expect(off % 8u == 0u && a.used == 21u, "aligned, used 21");
    expect(arena_remaining(&a) == 11u, "remaining 11");

    /* Regions are distinct, writable, and zeroed on allocation. */
    unsigned char *p0 = arena_ptr(&a, 0u);
    unsigned char *p1 = arena_ptr(&a, 16u);
    expect(p0 != NULL && p1 != NULL && p1 - p0 == 16, "distinct regions");
    if (p0 != NULL && p1 != NULL) {
        expect(p0[0] == 0u && p1[0] == 0u && p1[4] == 0u, "zeroed");
        p0[0] = 0xABu;
        p0[9] = 0xCDu;
        p1[0] = 0xEFu;
        expect(p0[0] == 0xABu && p0[9] == 0xCDu && p1[0] == 0xEFu,
               "writes do not overlap");
    }
    expect(arena_ptr(&a, 21u) == NULL, "ptr at used refused");
    expect(arena_ptr(&a, 1000u) == NULL, "ptr past cap refused");
    expect(arena_ptr(NULL, 0u) == NULL, "ptr NULL refused");

    /* Every refusal leaves used and the output slot untouched. */
    off = 4242u;
    expect(!arena_alloc(&a, 0u, 1u, &off), "size 0 refused");
    expect(!arena_alloc(&a, 1u, 0u, &off), "align 0 refused");
    expect(!arena_alloc(&a, 1u, 3u, &off), "align 3 refused");
    expect(!arena_alloc(&a, 1u, 6u, &off), "align 6 refused");
    expect(!arena_alloc(&a, 1u, ARENA_ALIGN_MAX * 2u, &off),
           "align over max refused");
    expect(!arena_alloc(&a, 12u, 1u, &off), "over-capacity refused");
    expect(!arena_alloc(&a, SIZE_MAX, 1u, &off), "huge size refused");
    expect(!arena_alloc(&a, 1u, 1u, NULL), "NULL out refused");
    expect(!arena_alloc(NULL, 1u, 1u, &off), "NULL arena alloc refused");
    expect(a.used == 21u && off == 4242u, "refusals untouched");

    /* Exact fit to the end, then full. */
    expect(arena_alloc(&a, 11u, 1u, &off) && off == 21u, "exact fit");
    expect(a.used == 32u && arena_remaining(&a) == 0u, "full");
    off = 4242u;
    expect(!arena_alloc(&a, 1u, 1u, &off), "alloc on full refused");
    expect(a.used == 32u && off == 4242u, "full refusal untouched");

    /* Alignment padding alone can make a request not fit. */
    expect(arena_reset(&a) && a.used == 0u, "reset reclaims all");
    expect(arena_alloc(&a, 30u, 1u, &off) && off == 0u, "alloc 30");
    off = 4242u;
    expect(!arena_alloc(&a, 1u, 8u, &off),
           "aligned start 32 leaves no room");
    expect(a.used == 30u && off == 4242u, "padding refusal untouched");

    /* After reset the same space is handed out again from offset 0. */
    expect(arena_reset(&a), "second reset");
    expect(arena_alloc(&a, 4u, 4u, &off) && off == 0u, "reuse from 0");

    /* Corrupted state is refused, never trusted. */
    a.used = a.cap + 1u;
    off = 4242u;
    expect(!arena_alloc(&a, 1u, 1u, &off), "corrupted alloc refused");
    expect(!arena_reset(&a), "corrupted reset refused");
    expect(arena_remaining(&a) == 0u, "corrupted remaining 0");
    expect(off == 4242u, "corrupted refusal untouched");

    /* Exhaustive small sweep: for every cap 1..64, repeatedly alloc
     * 3 bytes align 4 until refusal; offsets strictly increase, stay
     * aligned and in bounds, and the final refusal is genuine (the
     * aligned next start plus 3 exceeds cap). */
    for (size_t cap = 1u; cap <= 64u; cap++) {
        BoundedArena b;
        expect(arena_init(&b, cap), "sweep init");
        size_t prev = 0u;
        bool first = true;
        for (;;) {
            size_t o = 9999u;
            if (!arena_alloc(&b, 3u, 4u, &o)) {
                size_t aligned = (b.used + 3u) & ~(size_t)3u;
                expect(o == 9999u, "sweep refusal untouched");
                expect(aligned > cap || 3u > cap - aligned,
                       "sweep refusal genuine");
                break;
            }
            expect(o % 4u == 0u, "sweep offset aligned");
            expect(o + 3u <= cap && b.used == o + 3u, "sweep in bounds");
            expect(first || o > prev, "sweep offsets increase");
            first = false;
            prev = o;
        }
        expect(arena_valid(&b), "sweep invariant holds");
        expect(arena_reset(&b) && b.used == 0u, "sweep reset");
    }

    if (failures != 0) {
        printf("bounded_arena_ceng10: %d failure(s)\n", failures);
        return 1;
    }
    printf("bounded_arena_ceng10: PASS\n");
    return 0;
}
