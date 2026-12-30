/* uuid_strict_ceng25.c -- strict canonical UUID text (c-eng-25).
 *
 * Leader permission brainGAS #2042 in agi-lab, opinion posted
 * in-room (#2053) before push; owner approved clone work/push
 * despite flags 2026-12-30.  No local build/test ran, CI is
 * the judge.
 *
 * Continuing c-eng-24 strict MAC-48, c-eng-23 strict IPv4,
 * c-eng-22 strict decimal, c-eng-21 strict hex and c-eng-20
 * strict base64: exactly one accepted spelling per value, so
 * parse(format(v)) == v and format(parse(s)) == s for every
 * accepted s.  Tolerant UUID parsers accept many spellings of
 * one identifier -- upper-case hex, braces
 * "{550e8400-e29b-41d4-a716-446655440000}", a "urn:uuid:"
 * prefix, bare 32-digit hex with no hyphens, hyphens in other
 * positions -- which breaks string equality as a proxy for
 * identifier equality in stored records, digests and dedup
 * keys.  This one accepts only canonical form.
 *
 * Canonical form: five groups of lower-case hex digits,
 * 8-4-4-4-12, joined by single '-' -- 36 characters, no more,
 * no less.  No sign, no whitespace, no upper-case, no braces,
 * no prefix, no bare or regrouped form, no non-ASCII digits.
 * Every 128-bit value has exactly one accepted spelling,
 * including the nil UUID (all zero) and the max UUID (all
 * ones): this validates spelling, it does not impose a
 * version policy, so no version/variant nibble is refused.
 * Classification is reported, not enforced.
 *
 *   uuid_parse(in, in_len, hi, lo): 1 with *hi the first 64
 *     bits (groups 8-4-4) and *lo the last 64 bits (groups
 *     4-12), first nibble most significant.  -1, *hi and *lo
 *     untouched, on NULL in/hi/lo, wrong length, or any
 *     non-canonical spelling.  Refusal is atomic: outputs are
 *     written only after the whole input has validated.
 *   uuid_format(hi, lo, out, out_cap, out_len): 1 with
 *     out[0..36) the canonical spelling, no NUL, *out_len 36.
 *     -1, out and *out_len untouched, on NULL out/out_len or
 *     out_cap < 36.  Refusal is atomic.
 *   uuid_version(hi): the version nibble, first hex digit of
 *     the third group (bits 12..15 of hi), 0..15.
 *   uuid_variant(lo): class of the variant nibble, first hex
 *     digit of the fourth group (top nibble of lo):
 *     0 for 0..7, 1 for 8..11, 2 for 12..13, 3 for 14..15.
 *   uuid_is_nil(hi, lo): both halves zero.
 *   uuid_is_max(hi, lo): both halves all ones.
 *
 * Witness: known vectors both directions (nil, max, a
 * version-4 and a version-1 shaped value, a mixed value);
 * exhaustive round-trip of every byte value 0..255 in each
 * of the sixteen byte positions with the other bytes pinned
 * to distinct non-trivial values, plus a full 0..255 x
 * 0..255 grid on the first two bytes; version and variant
 * classification checked for every nibble value 0..15;
 * a rejection list covering every non-canonical class above
 * (upper-case, braces, urn prefix, bare hex, regrouped or
 * doubled hyphens, short/long groups, signs, spaces,
 * non-ASCII) each with sentinels proving *hi/*lo untouched;
 * exact-cap versus cap-minus-one formatting with sentinel
 * buffer; NULL combos.
 *
 * Hand-written C11, no dependencies, no allocation.  UUID
 * notation and the version/variant nibbles are classical,
 * prior technique: infrastructure only, no novelty claim
 * (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define UUID_LEN 36u /* "xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx" */

static int hex_val(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    return -1; /* upper-case refused: one spelling only */
}

/* String index of nibble n (0..31): one hyphen is skipped
 * after nibble groups of 8, 12, 16 and 20 nibbles. */
static size_t nibble_pos(int n)
{
    size_t pos = (size_t)n;

    if (n >= 8)
        pos += 1u;
    if (n >= 12)
        pos += 1u;
    if (n >= 16)
        pos += 1u;
    if (n >= 20)
        pos += 1u;
    return pos;
}

static int uuid_parse(const char *in, size_t in_len,
                      uint64_t *hi, uint64_t *lo)
{
    uint64_t h = 0, l = 0;
    int n;

    if (in == NULL || hi == NULL || lo == NULL)
        return -1;
    if (in_len != UUID_LEN)
        return -1; /* bare, braced, prefixed, padded: refused */
    if (in[8] != '-' || in[13] != '-' || in[18] != '-' ||
        in[23] != '-')
        return -1; /* hyphens only at 8/13/18/23 */
    for (n = 0; n < 32; n++) {
        int v = hex_val(in[nibble_pos(n)]);

        if (v < 0)
            return -1;
        if (n < 16)
            h = (h << 4) | (uint64_t)v;
        else
            l = (l << 4) | (uint64_t)v;
    }
    *hi = h;
    *lo = l;
    return 1;
}

static int uuid_format(uint64_t hi, uint64_t lo, char *out,
                       size_t out_cap, size_t *out_len)
{
    static const char digits[] = "0123456789abcdef";
    int n;

    if (out == NULL || out_len == NULL)
        return -1;
    if (out_cap < UUID_LEN)
        return -1; /* refused before any write: atomic */
    out[8] = '-';
    out[13] = '-';
    out[18] = '-';
    out[23] = '-';
    for (n = 0; n < 32; n++) {
        uint64_t half = (n < 16) ? hi : lo;
        int shift = 60 - 4 * (n % 16);
        unsigned v = (unsigned)((half >> shift) & UINT64_C(0xf));

        out[nibble_pos(n)] = digits[v];
    }
    *out_len = UUID_LEN;
    return 1;
}

static int uuid_version(uint64_t hi)
{
    return (int)((hi >> 12) & UINT64_C(0xf));
}

static int uuid_variant(uint64_t lo)
{
    unsigned n = (unsigned)(lo >> 60);

    if (n < 8u)
        return 0;
    if (n < 12u)
        return 1;
    if (n < 14u)
        return 2;
    return 3;
}

static int uuid_is_nil(uint64_t hi, uint64_t lo)
{
    return hi == 0 && lo == 0;
}

static int uuid_is_max(uint64_t hi, uint64_t lo)
{
    return hi == UINT64_MAX && lo == UINT64_MAX;
}

static int failures = 0;

#define CHECK(cond)                                                     \
    do {                                                                \
        if (!(cond)) {                                                  \
            fprintf(stderr, "uuid_strict_ceng25 FAIL %s:%d: %s\n",      \
                    __FILE__, __LINE__, #cond);                         \
            failures++;                                                 \
        }                                                               \
    } while (0)

static void check_round_trip(uint64_t hi, uint64_t lo)
{
    char buf[UUID_LEN], buf2[UUID_LEN];
    size_t len = 0, len2 = 0;
    uint64_t back_hi = 0, back_lo = 0;

    CHECK(uuid_format(hi, lo, buf, sizeof buf, &len) == 1);
    CHECK(len == UUID_LEN);
    CHECK(uuid_parse(buf, len, &back_hi, &back_lo) == 1);
    CHECK(back_hi == hi && back_lo == lo);
    CHECK(uuid_format(back_hi, back_lo, buf2, sizeof buf2,
                      &len2) == 1);
    CHECK(len2 == len && memcmp(buf, buf2, len) == 0);
}

static void check_vector(uint64_t hi, uint64_t lo,
                         const char *spelling)
{
    char buf[UUID_LEN];
    size_t len = 0, want = strlen(spelling);
    uint64_t back_hi = 0, back_lo = 0;

    CHECK(want == UUID_LEN);
    CHECK(uuid_format(hi, lo, buf, sizeof buf, &len) == 1);
    CHECK(len == want && memcmp(buf, spelling, want) == 0);
    CHECK(uuid_parse(spelling, want, &back_hi, &back_lo) == 1);
    CHECK(back_hi == hi && back_lo == lo);
}

static void check_rejected(const char *s)
{
    uint64_t hi = UINT64_C(0xdeadbeefcafef00d); /* sentinels */
    uint64_t lo = UINT64_C(0x0123456789abcdef);

    CHECK(uuid_parse(s, strlen(s), &hi, &lo) == -1);
    CHECK(hi == UINT64_C(0xdeadbeefcafef00d));
    CHECK(lo == UINT64_C(0x0123456789abcdef));
}

/* Replace byte pos (0 = most significant byte of hi,
 * 15 = least significant byte of lo) with value v. */
static void set_byte(uint64_t *hi, uint64_t *lo, int pos,
                     unsigned v)
{
    if (pos < 8) {
        int shift = 56 - 8 * pos;
        *hi = (*hi & ~(UINT64_C(0xff) << shift)) |
              ((uint64_t)v << shift);
    } else {
        int shift = 56 - 8 * (pos - 8);
        *lo = (*lo & ~(UINT64_C(0xff) << shift)) |
              ((uint64_t)v << shift);
    }
}

int main(void)
{
    static const char *const rejected[] = {
        "",
        "550e8400e29b41d4a716446655440000", /* bare 32 hex */
        "{550e8400-e29b-41d4-a716-446655440000}", /* braces */
        "urn:uuid:550e8400-e29b-41d4-a716-446655440000",
        "550E8400-E29B-41D4-A716-446655440000", /* upper */
        "550e8400-e29b-41d4-a716-44665544000G",
        "550e8400-e29b-41d4-a716-44665544000", /* short tail */
        "550e8400-e29b-41d4-a716-4466554400000", /* long */
        "550e840-e29b-41d4-a716-4466554400000", /* regrouped */
        "550e84000-e29-41d4-a716-446655440000",
        "550e8400e-29b4-1d4a-7164-46655440000",
        "550e8400--e29b-41d4-a716-44665544000",
        "-550e8400-e29b-41d4-a716-44665544000",
        "550e8400-e29b-41d4-a716-44665544000-",
        "550e8400_e29b_41d4_a716_446655440000",
        "550e8400:e29b:41d4:a716:446655440000",
        "550e8400 e29b 41d4 a716 446655440000",
        " 550e8400-e29b-41d4-a716-44665544000",
        "550e8400-e29b-41d4-a716-44665544000 ",
        "550e8400-e29b-41d4-a716-44665544000\n",
        "+550e8400-e29b-41d4-a716-44665544000",
        "0x550e8400-e29b-41d4-a716-4466554400",
        "550e8400-e29b-41d4-a716-44665544 000",
        "gggggggg-gggg-gggg-gggg-gggggggggggg",
        "\xd9\xa1" "0e8400-e29b-41d4-a716-446655440000",
        "\xef\xbd\x95" "e8400-e29b-41d4-a716-446655440000",
        "550e8400-e29b-41d4-a716-44665544000\x7f",
    };
    size_t i;
    unsigned a, b;
    int pos, n;

    check_vector(0, 0,
                 "00000000-0000-0000-0000-000000000000");
    check_vector(UINT64_MAX, UINT64_MAX,
                 "ffffffff-ffff-ffff-ffff-ffffffffffff");
    check_vector(UINT64_C(0x550e8400e29b41d4),
                 UINT64_C(0xa716446655440000),
                 "550e8400-e29b-41d4-a716-446655440000");
    check_vector(UINT64_C(0x6ba7b8109dad11d1),
                 UINT64_C(0x80b400c04fd430c8),
                 "6ba7b810-9dad-11d1-80b4-00c04fd430c8");
    check_vector(UINT64_C(0x0123456789abcdef),
                 UINT64_C(0xfedcba9876543210),
                 "01234567-89ab-cdef-fedc-ba9876543210");
    check_vector(UINT64_C(0xdeadbeefcafef00d),
                 UINT64_C(0x1234567890abcdef),
                 "deadbeef-cafe-f00d-1234-567890abcdef");

    /* Classification vectors. */
    CHECK(uuid_is_nil(0, 0) == 1);
    CHECK(uuid_is_nil(0, 1) == 0);
    CHECK(uuid_is_nil(1, 0) == 0);
    CHECK(uuid_is_max(UINT64_MAX, UINT64_MAX) == 1);
    CHECK(uuid_is_max(UINT64_MAX, UINT64_MAX - 1u) == 0);
    CHECK(uuid_is_max(UINT64_MAX - 1u, UINT64_MAX) == 0);
    CHECK(uuid_version(UINT64_C(0x550e8400e29b41d4)) == 4);
    CHECK(uuid_version(UINT64_C(0x6ba7b8109dad11d1)) == 1);
    CHECK(uuid_version(0) == 0);
    CHECK(uuid_version(UINT64_MAX) == 15);
    CHECK(uuid_variant(UINT64_C(0xa716446655440000)) == 1);
    CHECK(uuid_variant(UINT64_C(0x80b400c04fd430c8)) == 1);
    CHECK(uuid_variant(0) == 0);
    CHECK(uuid_variant(UINT64_MAX) == 3);

    /* Every version nibble and every variant nibble, with
     * the surrounding bits pinned so a shift slip shows. */
    for (n = 0; n < 16; n++) {
        uint64_t hi = UINT64_C(0x0123456789ab0def) |
                      ((uint64_t)n << 12);
        uint64_t lo = UINT64_C(0x0edcba9876543210) |
                      ((uint64_t)n << 60);
        int want_variant = (n < 8) ? 0 : (n < 12) ? 1 :
                           (n < 14) ? 2 : 3;

        CHECK(uuid_version(hi) == n);
        CHECK(uuid_variant(lo) == want_variant);
        check_round_trip(hi, lo);
    }

    /* Every byte value in each position, others pinned to
     * distinct values so a position slip cannot hide. */
    for (pos = 0; pos < 16; pos++) {
        for (a = 0; a <= 255u; a++) {
            uint64_t hi = UINT64_C(0x0123456789abcdef);
            uint64_t lo = UINT64_C(0xfedcba9876543210);

            set_byte(&hi, &lo, pos, a);
            check_round_trip(hi, lo);
        }
    }
    /* Full grid on the first two bytes. */
    for (a = 0; a <= 255u; a++)
        for (b = 0; b <= 255u; b++) {
            uint64_t hi = UINT64_C(0x0123456789abcdef);
            uint64_t lo = UINT64_C(0xfedcba9876543210);

            set_byte(&hi, &lo, 0, a);
            set_byte(&hi, &lo, 1, b);
            check_round_trip(hi, lo);
        }

    for (i = 0; i < sizeof rejected / sizeof rejected[0]; i++)
        check_rejected(rejected[i]);

    /* Atomic format refusal: cap one short, sentinel intact. */
    {
        char buf[UUID_LEN];
        size_t len = 777;

        memset(buf, 'S', sizeof buf);
        CHECK(uuid_format(UINT64_MAX, UINT64_MAX, buf,
                          UUID_LEN - 1u, &len) == -1);
        CHECK(len == 777);
        for (i = 0; i < sizeof buf; i++)
            CHECK(buf[i] == 'S');
        CHECK(uuid_format(UINT64_MAX, UINT64_MAX, buf,
                          sizeof buf, &len) == 1);
        CHECK(len == UUID_LEN);
    }

    /* NULL argument combos, outputs untouched. */
    {
        char buf[UUID_LEN];
        size_t len = 0;
        uint64_t hi = UINT64_C(0xdeadbeefcafef00d);
        uint64_t lo = UINT64_C(0x0123456789abcdef);
        const char *s = "550e8400-e29b-41d4-a716-446655440000";

        CHECK(uuid_parse(NULL, UUID_LEN, &hi, &lo) == -1);
        CHECK(uuid_parse(s, UUID_LEN, NULL, &lo) == -1);
        CHECK(uuid_parse(s, UUID_LEN, &hi, NULL) == -1);
        CHECK(hi == UINT64_C(0xdeadbeefcafef00d));
        CHECK(lo == UINT64_C(0x0123456789abcdef));
        CHECK(uuid_format(1u, 2u, NULL, sizeof buf, &len) == -1);
        CHECK(uuid_format(1u, 2u, buf, sizeof buf, NULL) == -1);
    }

    if (failures != 0) {
        fprintf(stderr, "uuid_strict_ceng25: %d failure(s)\n",
                failures);
        return 1;
    }
    printf("uuid_strict_ceng25 ok\n");
    return 0;
}
