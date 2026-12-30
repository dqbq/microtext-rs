/* mac48_strict_ceng24.c -- strict canonical MAC-48 (c-eng-24).
 *
 * Leader permission brainGAS #2003 in agi-lab, opinion posted
 * in-room (#2010) before push; owner approved clone work/push
 * despite flags 2026-12-30.  No local build/test ran, CI is
 * the judge.
 *
 * Continuing c-eng-23 strict IPv4, c-eng-22 strict decimal,
 * c-eng-21 strict hex and c-eng-20 strict base64: exactly one
 * accepted spelling per value, so parse(format(v)) == v and
 * format(parse(s)) == s for every accepted s.  Tolerant MAC
 * parsers accept many spellings of one address -- upper-case
 * hex, hyphen groups "aa-bb-cc-dd-ee-ff", Cisco dotted form
 * "aabb.ccdd.eeff", bare "aabbccddeeff", single-digit groups
 * "a:b:c:d:e:f", "0x" prefixes -- which breaks string equality
 * as a proxy for address equality in allow lists, digests and
 * stored records.  This one accepts only canonical form.
 *
 * Canonical form: six octets, each exactly two lower-case hex
 * digits, joined by single ':' -- 17 characters, no more, no
 * less.  No sign, no whitespace, no upper-case, no hyphen/dot
 * separators, no short or EUI-64 (eight-group) forms, no empty
 * group, no non-ASCII digits.
 *
 *   mac48_parse(in, in_len, out): 1 with *out the 48-bit
 *     address, first octet most significant.  -1, *out
 *     untouched, on NULL in/out, wrong length, or any
 *     non-canonical spelling.  Refusal is atomic: *out is
 *     written only after the whole input has validated.
 *   mac48_format(v, out, out_cap, out_len): 1 with
 *     out[0..17) the canonical spelling, no NUL, *out_len 17.
 *     -1, out and *out_len untouched, on NULL out/out_len,
 *     out_cap < 17, or v above the 48-bit range (refused,
 *     never truncated).  Refusal is atomic.
 *   mac48_is_multicast(v): low bit of first octet (I/G bit).
 *   mac48_is_local(v): second bit of first octet (U/L bit).
 *   mac48_is_broadcast(v): all 48 bits set.
 *     The three predicates are total over uint64_t: bits above
 *     bit 47 are ignored by multicast/local and make broadcast
 *     false, since such a v is not a MAC-48 address at all.
 *
 * Witness: known vectors both directions (zero, broadcast,
 * multicast 01:00:5e:.., locally administered 02:.., a mixed
 * address); exhaustive round-trip of every octet value 0..255
 * in each of the six positions with the other octets pinned
 * to distinct non-trivial values, plus a full 0..255 x 0..255
 * grid on the first two octets; classification checked for
 * every first-octet value 0..255 against the bit definitions;
 * a rejection list covering every non-canonical class above
 * (upper-case, hyphen, Cisco dot, bare hex, single/three-digit
 * groups, five/eight groups, 0x, signs, spaces, trailing
 * colon, non-ASCII) each with a sentinel proving *out
 * untouched; exact-cap versus cap-minus-one formatting and
 * over-range refusal with sentinel buffer; NULL combos.
 *
 * Hand-written C11, no dependencies, no allocation.  MAC-48
 * notation and the I/G and U/L bits are classical, prior
 * technique: infrastructure only, no novelty claim
 * (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define MAC48_MAX UINT64_C(0xffffffffffff)
#define MAC48_LEN 17u /* "aa:bb:cc:dd:ee:ff" */

static int hex_val(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    return -1; /* upper-case refused: one spelling only */
}

static int mac48_parse(const char *in, size_t in_len, uint64_t *out)
{
    uint64_t addr = 0;
    int part;

    if (in == NULL || out == NULL)
        return -1;
    if (in_len != MAC48_LEN)
        return -1; /* short, bare, EUI-64, padded: all refused */
    for (part = 0; part < 6; part++) {
        size_t i = (size_t)part * 3u;
        int hi = hex_val(in[i]);
        int lo = hex_val(in[i + 1u]);

        if (hi < 0 || lo < 0)
            return -1;
        if (part < 5 && in[i + 2u] != ':')
            return -1; /* hyphen/dot/space separator refused */
        addr = (addr << 8) | (uint64_t)((hi << 4) | lo);
    }
    *out = addr;
    return 1;
}

static int mac48_format(uint64_t v, char *out, size_t out_cap,
                        size_t *out_len)
{
    static const char digits[] = "0123456789abcdef";
    size_t pos = 0;
    int part;

    if (out == NULL || out_len == NULL)
        return -1;
    if (v > MAC48_MAX)
        return -1; /* refused, never truncated to 48 bits */
    if (out_cap < MAC48_LEN)
        return -1; /* refused before any write: atomic */
    for (part = 0; part < 6; part++) {
        unsigned octet =
            (unsigned)((v >> (40 - 8 * part)) & UINT64_C(0xff));

        if (part > 0)
            out[pos++] = ':';
        out[pos++] = digits[octet >> 4];
        out[pos++] = digits[octet & 0xfu];
    }
    *out_len = MAC48_LEN;
    return 1;
}

static int mac48_is_multicast(uint64_t v)
{
    return (int)((v >> 40) & UINT64_C(1));
}

static int mac48_is_local(uint64_t v)
{
    return (int)((v >> 41) & UINT64_C(1));
}

static int mac48_is_broadcast(uint64_t v)
{
    return v == MAC48_MAX;
}

static int failures = 0;

#define CHECK(cond)                                                     \
    do {                                                                \
        if (!(cond)) {                                                  \
            fprintf(stderr, "mac48_strict_ceng24 FAIL %s:%d: %s\n",     \
                    __FILE__, __LINE__, #cond);                         \
            failures++;                                                 \
        }                                                               \
    } while (0)

static void check_round_trip(uint64_t v)
{
    char buf[MAC48_LEN], buf2[MAC48_LEN];
    size_t len = 0, len2 = 0;
    uint64_t back = 0;

    CHECK(mac48_format(v, buf, sizeof buf, &len) == 1);
    CHECK(len == MAC48_LEN);
    CHECK(mac48_parse(buf, len, &back) == 1);
    CHECK(back == v);
    CHECK(mac48_format(back, buf2, sizeof buf2, &len2) == 1);
    CHECK(len2 == len && memcmp(buf, buf2, len) == 0);
}

static void check_vector(uint64_t v, const char *spelling)
{
    char buf[MAC48_LEN];
    size_t len = 0, want = strlen(spelling);
    uint64_t back = 0;

    CHECK(want == MAC48_LEN);
    CHECK(mac48_format(v, buf, sizeof buf, &len) == 1);
    CHECK(len == want && memcmp(buf, spelling, want) == 0);
    CHECK(mac48_parse(spelling, want, &back) == 1);
    CHECK(back == v);
}

static void check_rejected(const char *s)
{
    uint64_t out = UINT64_C(0xdeadbeefcafef00d); /* sentinel */

    CHECK(mac48_parse(s, strlen(s), &out) == -1);
    CHECK(out == UINT64_C(0xdeadbeefcafef00d));
}

int main(void)
{
    static const char *const rejected[] = {
        "", "aa:bb:cc:dd:ee", /* five groups */
        "aa:bb:cc:dd:ee:ff:00:11", /* EUI-64: eight groups */
        "AA:BB:CC:DD:EE:FF", "Aa:bb:cc:dd:ee:ff", /* upper */
        "aa-bb-cc-dd-ee-ff", /* hyphen groups */
        "aabb.ccdd.eeff", /* Cisco dotted */
        "aabbccddeeff", /* bare hex */
        "a:b:c:d:e:f", /* single-digit groups */
        "aaa:bb:cc:dd:ee:ff", /* three-digit group */
        "aa:bb:cc:dd:ee:f", "aa:bb:cc:dd:ee:fff",
        "aa::cc:dd:ee:ff", "aa:bb:cc:dd:ee:", ":aa:bb:cc:dd:ee",
        "0xaa:bb:cc:dd:ee:ff", "+aa:bb:cc:dd:ee:ff",
        " aa:bb:cc:dd:ee:ff", "aa:bb:cc:dd:ee:ff ",
        "aa: bb:cc:dd:ee:ff", "aa:bb:cc:dd:ee:ff\n",
        "gg:bb:cc:dd:ee:ff", "aa:bb:cc:dd:ee:fg",
        "aa;bb;cc;dd;ee;ff", "aa/bb/cc/dd/ee/ff",
        "\xd9\xa1a:bb:cc:dd:ee:ff", /* Arabic-Indic digit */
        "\xef\xbd\x81a:bb:cc:dd:ee:ff", /* fullwidth a */
        "aa:bb:cc:dd:ee:ff:00", "ff:ff:ff:ff:ff:fg",
    };
    size_t i;
    unsigned a, b;
    int part;

    check_vector(UINT64_C(0x000000000000), "00:00:00:00:00:00");
    check_vector(UINT64_C(0xffffffffffff), "ff:ff:ff:ff:ff:ff");
    check_vector(UINT64_C(0x01005e000001), "01:00:5e:00:00:01");
    check_vector(UINT64_C(0x020000000001), "02:00:00:00:00:01");
    check_vector(UINT64_C(0xa1b2c3d4e5f6), "a1:b2:c3:d4:e5:f6");
    check_vector(UINT64_C(0x001122334455), "00:11:22:33:44:55");
    check_vector(UINT64_C(0xdeadbeefcafe), "de:ad:be:ef:ca:fe");

    /* Classification vectors, then every first octet. */
    CHECK(mac48_is_broadcast(UINT64_C(0xffffffffffff)) == 1);
    CHECK(mac48_is_broadcast(UINT64_C(0xfffffffffffe)) == 0);
    CHECK(mac48_is_broadcast(UINT64_C(0x1ffffffffffff)) == 0);
    CHECK(mac48_is_multicast(UINT64_C(0x01005e000001)) == 1);
    CHECK(mac48_is_multicast(UINT64_C(0x020000000001)) == 0);
    CHECK(mac48_is_local(UINT64_C(0x020000000001)) == 1);
    CHECK(mac48_is_local(UINT64_C(0x01005e000001)) == 0);
    CHECK(mac48_is_local(UINT64_C(0x030000000000)) == 1);
    CHECK(mac48_is_multicast(UINT64_C(0x030000000000)) == 1);
    for (a = 0; a <= 255u; a++) {
        uint64_t v = ((uint64_t)a << 40) | UINT64_C(0x5a5a5a5a5a);
        CHECK(mac48_is_multicast(v) == (int)(a & 1u));
        CHECK(mac48_is_local(v) == (int)((a >> 1) & 1u));
        CHECK(mac48_is_broadcast(v) == (a == 255u &&
              (v & UINT64_C(0xffffffffff)) ==
              UINT64_C(0xffffffffff)));
    }

    /* Every octet value in each position, others pinned to
     * distinct values so a position slip cannot hide. */
    for (part = 0; part < 6; part++) {
        for (a = 0; a <= 255u; a++) {
            uint64_t base = UINT64_C(0x112233445566);
            uint64_t mask = UINT64_C(0xff) << (40 - 8 * part);
            check_round_trip((base & ~mask) |
                             ((uint64_t)a << (40 - 8 * part)));
        }
    }
    /* Full grid on the first two octets. */
    for (a = 0; a <= 255u; a++)
        for (b = 0; b <= 255u; b++)
            check_round_trip(((uint64_t)a << 40) |
                             ((uint64_t)b << 32) |
                             UINT64_C(0x5aa55aa5));

    for (i = 0; i < sizeof rejected / sizeof rejected[0]; i++)
        check_rejected(rejected[i]);

    /* Atomic format refusal: cap one short, sentinel intact;
     * over-range value refused, never truncated. */
    {
        char buf[MAC48_LEN];
        size_t len = 777;
        memset(buf, 'S', sizeof buf);
        CHECK(mac48_format(MAC48_MAX, buf, MAC48_LEN - 1u,
                           &len) == -1);
        CHECK(len == 777);
        for (i = 0; i < sizeof buf; i++)
            CHECK(buf[i] == 'S');
        CHECK(mac48_format(MAC48_MAX + 1u, buf, sizeof buf,
                           &len) == -1);
        CHECK(len == 777);
        for (i = 0; i < sizeof buf; i++)
            CHECK(buf[i] == 'S');
        CHECK(mac48_format(UINT64_MAX, buf, sizeof buf,
                           &len) == -1);
        CHECK(mac48_format(MAC48_MAX, buf, sizeof buf,
                           &len) == 1);
        CHECK(len == MAC48_LEN);
    }

    /* NULL argument combos. */
    {
        char buf[MAC48_LEN];
        size_t len = 0;
        uint64_t out = UINT64_C(0xdeadbeefcafef00d);
        CHECK(mac48_parse(NULL, MAC48_LEN, &out) == -1);
        CHECK(out == UINT64_C(0xdeadbeefcafef00d));
        CHECK(mac48_parse("aa:bb:cc:dd:ee:ff", MAC48_LEN,
                          NULL) == -1);
        CHECK(mac48_format(1u, NULL, sizeof buf, &len) == -1);
        CHECK(mac48_format(1u, buf, sizeof buf, NULL) == -1);
    }

    if (failures != 0) {
        fprintf(stderr, "mac48_strict_ceng24: %d failure(s)\n",
                failures);
        return 1;
    }
    printf("mac48_strict_ceng24 ok\n");
    return 0;
}
