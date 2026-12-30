/* bounded_bitset_ceng11.c -- bounded bitset with rank/select (c-eng-11).
 *
 * Leader permission #1426, opinion #1435, discussion #1441 in agi-lab.
 * Distinct from c-eng-10 bounded arena, c-eng-09 bounded heap,
 * c-eng-08 union-find, c-eng-06 bounded ring: none of those is a
 * membership/occupancy set, and none offers rank/select.
 *
 * Why: every bounded structure in this repo eventually needs to know
 * which of a fixed number of slots are taken, and rank/select is the
 * bridge from such a set to a dense index (the k-th taken slot, or
 * how many taken slots lie below i) without a hash table, without
 * allocation, and with a hard capacity bound.
 *
 * Contract: capacity is exactly BITSET_CAP bits in BITSET_WORDS
 * words, no allocation, no hidden state.  set/clear/test refuse
 * NULL and any index >= BITSET_CAP without mutating anything.
 * rank(i) counts set bits strictly below i, defined for
 * 0 <= i <= BITSET_CAP (so rank(BITSET_CAP) == popcount).
 * select(k) is the index of the k-th set bit (0-based), refused
 * when k >= popcount, leaving the output slot untouched.
 * Set operations write through a temporary, so the output may alias
 * either input.  All loops are bounded by BITSET_CAP.
 *
 * Invariants checked below, exhaustively where small enough:
 * rank(select(k)) == k for every valid k, select(rank(i)) == i for
 * every set i, popcount == rank(BITSET_CAP), subset antisymmetry,
 * De Morgan on the bounded universe, |A u B| + |A n B| == |A| + |B|,
 * difference disjoint from the subtrahend, idempotent set/clear,
 * and refusal leaving the bits byte-identical.
 *
 * Hand-written C11, no dependencies.  A bitset with rank/select is a
 * classical, prior technique: no novelty claim (Condition 8), no
 * AGI claim.  CI is the judge; no local build was run.
 */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define BITSET_CAP 256u
#define BITSET_WORDS (BITSET_CAP / 64u)

typedef struct {
    uint64_t w[BITSET_WORDS];
} BoundedBitset;

static void bitset_empty(BoundedBitset *bs)
{
    if (bs != NULL) {
        memset(bs->w, 0, sizeof bs->w);
    }
}

static void bitset_full(BoundedBitset *bs)
{
    if (bs != NULL) {
        memset(bs->w, 0xFF, sizeof bs->w);
    }
}

static bool bitset_set(BoundedBitset *bs, size_t i)
{
    if (bs == NULL || i >= BITSET_CAP) {
        return false;
    }
    bs->w[i / 64u] |= (uint64_t)1u << (i % 64u);
    return true;
}

static bool bitset_clear(BoundedBitset *bs, size_t i)
{
    if (bs == NULL || i >= BITSET_CAP) {
        return false;
    }
    bs->w[i / 64u] &= ~((uint64_t)1u << (i % 64u));
    return true;
}

/* -1 refused (NULL or out of range), otherwise 0 or 1. */
static int bitset_test(const BoundedBitset *bs, size_t i)
{
    if (bs == NULL || i >= BITSET_CAP) {
        return -1;
    }
    return (bs->w[i / 64u] >> (i % 64u)) & (uint64_t)1u ? 1 : 0;
}

static size_t word_popcount(uint64_t x)
{
    size_t n = 0u;
    while (x != 0u) {
        x &= x - 1u; /* clear lowest set bit */
        n++;
    }
    return n;
}

static size_t bitset_popcount(const BoundedBitset *bs)
{
    size_t n = 0u;
    size_t j;
    if (bs == NULL) {
        return 0u;
    }
    for (j = 0u; j < BITSET_WORDS; j++) {
        n += word_popcount(bs->w[j]);
    }
    return n;
}

/* Set bits strictly below i; i may equal BITSET_CAP. */
static bool bitset_rank(const BoundedBitset *bs, size_t i, size_t *out)
{
    size_t n = 0u;
    size_t j;
    if (bs == NULL || out == NULL || i > BITSET_CAP) {
        return false;
    }
    for (j = 0u; j < i / 64u; j++) {
        n += word_popcount(bs->w[j]);
    }
    if (i % 64u != 0u) {
        uint64_t mask = ((uint64_t)1u << (i % 64u)) - 1u;
        n += word_popcount(bs->w[i / 64u] & mask);
    }
    *out = n;
    return true;
}

/* Index of the k-th set bit, 0-based; refused if k >= popcount. */
static bool bitset_select(const BoundedBitset *bs, size_t k, size_t *out)
{
    size_t j;
    if (bs == NULL || out == NULL) {
        return false;
    }
    for (j = 0u; j < BITSET_WORDS; j++) {
        size_t c = word_popcount(bs->w[j]);
        if (k < c) {
            uint64_t x = bs->w[j];
            size_t b;
            for (b = 0u; b < 64u; b++) {
                if ((x >> b) & (uint64_t)1u) {
                    if (k == 0u) {
                        *out = j * 64u + b;
                        return true;
                    }
                    k--;
                }
            }
            return false; /* unreachable: k < c counted the bits */
        }
        k -= c;
    }
    return false;
}

static bool bitset_union(const BoundedBitset *a, const BoundedBitset *b,
                         BoundedBitset *out)
{
    BoundedBitset tmp;
    size_t j;
    if (a == NULL || b == NULL || out == NULL) {
        return false;
    }
    for (j = 0u; j < BITSET_WORDS; j++) {
        tmp.w[j] = a->w[j] | b->w[j];
    }
    *out = tmp;
    return true;
}

static bool bitset_intersect(const BoundedBitset *a, const BoundedBitset *b,
                             BoundedBitset *out)
{
    BoundedBitset tmp;
    size_t j;
    if (a == NULL || b == NULL || out == NULL) {
        return false;
    }
    for (j = 0u; j < BITSET_WORDS; j++) {
        tmp.w[j] = a->w[j] & b->w[j];
    }
    *out = tmp;
    return true;
}

/* a \ b */
static bool bitset_difference(const BoundedBitset *a, const BoundedBitset *b,
                              BoundedBitset *out)
{
    BoundedBitset tmp;
    size_t j;
    if (a == NULL || b == NULL || out == NULL) {
        return false;
    }
    for (j = 0u; j < BITSET_WORDS; j++) {
        tmp.w[j] = a->w[j] & ~b->w[j];
    }
    *out = tmp;
    return true;
}

/* Complement within the bounded universe [0, BITSET_CAP). */
static bool bitset_complement(const BoundedBitset *a, BoundedBitset *out)
{
    BoundedBitset tmp;
    size_t j;
    if (a == NULL || out == NULL) {
        return false;
    }
    for (j = 0u; j < BITSET_WORDS; j++) {
        tmp.w[j] = ~a->w[j];
    }
    *out = tmp;
    return true;
}

static bool bitset_equal(const BoundedBitset *a, const BoundedBitset *b)
{
    if (a == NULL || b == NULL) {
        return false;
    }
    return memcmp(a->w, b->w, sizeof a->w) == 0;
}

static bool bitset_subset(const BoundedBitset *a, const BoundedBitset *b)
{
    size_t j;
    if (a == NULL || b == NULL) {
        return false;
    }
    for (j = 0u; j < BITSET_WORDS; j++) {
        if ((a->w[j] & ~b->w[j]) != 0u) {
            return false;
        }
    }
    return true;
}

static bool bitset_is_empty(const BoundedBitset *bs)
{
    return bs != NULL && bitset_popcount(bs) == 0u;
}

static bool bitset_is_full(const BoundedBitset *bs)
{
    return bs != NULL && bitset_popcount(bs) == BITSET_CAP;
}

static int failures = 0;

#define CHECK(cond)                                                     \
    do {                                                                \
        if (!(cond)) {                                                  \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);       \
            failures++;                                                 \
        }                                                               \
    } while (0)

int main(void)
{
    BoundedBitset bs, snap, a, b, u, v, d, c1, c2;
    size_t out, i, k, mask, mask2;
    static const size_t bounds[] = {0u, 63u, 64u, 127u, 128u,
                                    191u, 192u, 255u};
    size_t nb = sizeof bounds / sizeof bounds[0];

    /* NULL and out-of-range refusals mutate nothing. */
    bitset_empty(&bs);
    CHECK(bitset_is_empty(&bs));
    CHECK(!bitset_is_full(&bs));
    CHECK(!bitset_set(NULL, 0u));
    CHECK(!bitset_clear(NULL, 0u));
    CHECK(bitset_test(NULL, 0u) == -1);
    CHECK(bitset_popcount(NULL) == 0u);
    CHECK(!bitset_rank(NULL, 0u, &out));
    CHECK(!bitset_rank(&bs, 0u, NULL));
    CHECK(!bitset_select(NULL, 0u, &out));
    CHECK(!bitset_select(&bs, 0u, NULL));
    CHECK(!bitset_union(NULL, &bs, &u));
    CHECK(!bitset_union(&bs, NULL, &u));
    CHECK(!bitset_union(&bs, &bs, NULL));
    CHECK(!bitset_intersect(NULL, &bs, &u));
    CHECK(!bitset_difference(&bs, NULL, &u));
    CHECK(!bitset_complement(NULL, &u));
    CHECK(!bitset_equal(NULL, &bs));
    CHECK(!bitset_subset(&bs, NULL));
    CHECK(!bitset_is_empty(NULL));
    CHECK(!bitset_is_full(NULL));

    CHECK(bitset_set(&bs, 5u));
    snap = bs;
    out = 777u;
    CHECK(!bitset_set(&bs, BITSET_CAP));
    CHECK(!bitset_set(&bs, (size_t)-1));
    CHECK(!bitset_clear(&bs, BITSET_CAP));
    CHECK(bitset_test(&bs, BITSET_CAP) == -1);
    CHECK(!bitset_rank(&bs, BITSET_CAP + 1u, &out));
    CHECK(out == 777u); /* refused rank leaves output untouched */
    CHECK(!bitset_select(&bs, 1u, &out)); /* only one bit set */
    CHECK(out == 777u); /* refused select leaves output untouched */
    CHECK(bitset_equal(&bs, &snap));

    /* Idempotent set/clear; clear of an unset bit is a no-op success. */
    CHECK(bitset_set(&bs, 5u));
    CHECK(bitset_popcount(&bs) == 1u);
    CHECK(bitset_clear(&bs, 6u));
    CHECK(bitset_popcount(&bs) == 1u);
    CHECK(bitset_clear(&bs, 5u));
    CHECK(bitset_clear(&bs, 5u));
    CHECK(bitset_is_empty(&bs));

    /* Word-boundary indices behave like any other. */
    bitset_empty(&bs);
    for (i = 0u; i < nb; i++) {
        CHECK(bitset_set(&bs, bounds[i]));
        CHECK(bitset_test(&bs, bounds[i]) == 1);
    }
    CHECK(bitset_popcount(&bs) == nb);
    for (k = 0u; k < nb; k++) {
        CHECK(bitset_select(&bs, k, &out));
        CHECK(out == bounds[k]);
        CHECK(bitset_rank(&bs, bounds[k], &out));
        CHECK(out == k);
    }
    CHECK(bitset_rank(&bs, BITSET_CAP, &out));
    CHECK(out == nb);
    CHECK(bitset_rank(&bs, 0u, &out));
    CHECK(out == 0u);

    /* Full set: select(k) == k and rank(i) == i everywhere. */
    bitset_full(&bs);
    CHECK(bitset_is_full(&bs));
    CHECK(bitset_popcount(&bs) == BITSET_CAP);
    for (i = 0u; i <= BITSET_CAP; i++) {
        CHECK(bitset_rank(&bs, i, &out));
        CHECK(out == i);
    }
    for (k = 0u; k < BITSET_CAP; k++) {
        CHECK(bitset_select(&bs, k, &out));
        CHECK(out == k);
    }
    CHECK(!bitset_select(&bs, BITSET_CAP, &out));

    /* Exhaustive: every subset of the first 12 bits.  Rank/select
     * are exact inverses, rank is monotone and steps by exactly the
     * bit at i, and select refuses exactly at k == popcount. */
    for (mask = 0u; mask < (1u << 12); mask++) {
        size_t expect = 0u;
        bitset_empty(&bs);
        for (i = 0u; i < 12u; i++) {
            if ((mask >> i) & 1u) {
                CHECK(bitset_set(&bs, i));
                expect++;
            }
        }
        CHECK(bitset_popcount(&bs) == expect);
        CHECK(bitset_rank(&bs, BITSET_CAP, &out));
        CHECK(out == expect);
        for (k = 0u; k < expect; k++) {
            size_t idx, back;
            CHECK(bitset_select(&bs, k, &idx));
            CHECK(bitset_test(&bs, idx) == 1);
            CHECK(bitset_rank(&bs, idx, &back));
            CHECK(back == k);
        }
        CHECK(!bitset_select(&bs, expect, &out));
        for (i = 0u; i < 12u; i++) {
            size_t r0, r1;
            CHECK(bitset_rank(&bs, i, &r0));
            CHECK(bitset_rank(&bs, i + 1u, &r1));
            CHECK(r1 == r0 + (size_t)bitset_test(&bs, i));
            if (bitset_test(&bs, i) == 1) {
                CHECK(bitset_select(&bs, r0, &out));
                CHECK(out == i);
            }
        }
    }

    /* Exhaustive set algebra over every pair of subsets of 8 bits:
     * De Morgan, inclusion-exclusion, subset antisymmetry, and
     * difference disjointness, on the bounded universe. */
    for (mask = 0u; mask < 256u; mask++) {
        bitset_empty(&a);
        for (i = 0u; i < 8u; i++) {
            if ((mask >> i) & 1u) {
                CHECK(bitset_set(&a, i));
            }
        }
        CHECK(bitset_subset(&a, &a));
        CHECK(bitset_complement(&a, &c1));
        CHECK(bitset_popcount(&a) + bitset_popcount(&c1) == BITSET_CAP);
        CHECK(bitset_complement(&c1, &c2));
        CHECK(bitset_equal(&c2, &a)); /* double complement */
        for (mask2 = 0u; mask2 < 256u; mask2++) {
            bitset_empty(&b);
            for (i = 0u; i < 8u; i++) {
                if ((mask2 >> i) & 1u) {
                    CHECK(bitset_set(&b, i));
                }
            }
            CHECK(bitset_union(&a, &b, &u));
            CHECK(bitset_intersect(&a, &b, &v));
            CHECK(bitset_popcount(&u) + bitset_popcount(&v)
                  == bitset_popcount(&a) + bitset_popcount(&b));
            CHECK(bitset_difference(&a, &b, &d));
            CHECK(bitset_intersect(&d, &b, &c2));
            CHECK(bitset_is_empty(&c2));
            CHECK(bitset_subset(&d, &a));
            CHECK(bitset_subset(&v, &a));
            CHECK(bitset_subset(&a, &u));
            if (bitset_subset(&a, &b) && bitset_subset(&b, &a)) {
                CHECK(bitset_equal(&a, &b));
            }
            /* De Morgan: ~(a u b) == ~a n ~b */
            CHECK(bitset_complement(&u, &c1));
            CHECK(bitset_complement(&a, &c2));
            CHECK(bitset_complement(&b, &d));
            CHECK(bitset_intersect(&c2, &d, &v));
            CHECK(bitset_equal(&c1, &v));
        }
    }

    /* Aliasing: output may be either input. */
    bitset_empty(&a);
    bitset_empty(&b);
    CHECK(bitset_set(&a, 1u));
    CHECK(bitset_set(&b, 2u));
    CHECK(bitset_union(&a, &b, &a));
    CHECK(bitset_popcount(&a) == 2u);
    CHECK(bitset_difference(&a, &b, &a));
    CHECK(bitset_popcount(&a) == 1u);
    CHECK(bitset_test(&a, 1u) == 1);
    CHECK(bitset_complement(&a, &a));
    CHECK(bitset_popcount(&a) == BITSET_CAP - 1u);
    CHECK(bitset_intersect(&a, &a, &a));
    CHECK(bitset_popcount(&a) == BITSET_CAP - 1u);

    if (failures != 0) {
        printf("bounded-bitset-ceng11: %d failures\n", failures);
        return 1;
    }
    printf("bounded-bitset-ceng11-ok cap=%u subsets12=%u pairs8=%u\n",
           BITSET_CAP, 1u << 12, 256u * 256u);
    return 0;
}
