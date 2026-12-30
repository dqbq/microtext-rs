/* ipv4_strict_ceng23.c -- strict canonical IPv4 dotted-quad (c-eng-23).
 *
 * Leader permission brainGAS #1965 in agi-lab, opinion posted
 * in-room before push; owner approved clone work/push despite
 * flags 2026-12-30.  No local build/test ran, CI is the judge.
 *
 * Continuing c-eng-22 strict decimal, c-eng-21 strict hex and
 * c-eng-20 strict base64: exactly one accepted spelling per
 * value, so parse(format(v)) == v and format(parse(s)) == s
 * for every accepted s.  Tolerant IPv4 parsers (inet_aton and
 * friends) accept many spellings of one address -- "127.1",
 * "0x7f.1", "0177.0.0.1", "2130706433", leading zeros read as
 * octal by some parsers and decimal by others -- which breaks
 * string equality as a proxy for address equality in allow
 * lists, digests and stored records, and is a classic SSRF /
 * filter-bypass seam.  This one accepts only canonical form.
 *
 * Canonical form: four decimal octets joined by single '.',
 * each octet "0" or [1-9][0-9]* with value <= 255, so at most
 * three digits and no leading zero unless the octet is exactly
 * "0".  No sign, no whitespace, no hex/octal prefix, no short
 * forms (fewer than four parts), no trailing dot, no port, no
 * CIDR suffix, no non-ASCII digits, no empty octet.
 *
 *   ipv4_parse(in, in_len, out): 1 with *out the address as
 *     (a<<24)|(b<<16)|(c<<8)|d.  -1, *out untouched, on NULL
 *     in/out, empty input, any non-canonical spelling, octet
 *     > 255, or wrong part count.  Refusal is atomic: *out is
 *     written only after the whole input has validated.
 *   ipv4_format(v, out, out_cap, out_len): 1 with
 *     out[0..*out_len) the canonical spelling, no NUL.  -1,
 *     out and *out_len untouched, on NULL out/out_len or
 *     out_cap too small; length is computed before any byte
 *     is written, so refusal is atomic.
 *
 * Witness: known vectors both directions (0.0.0.0,
 * 255.255.255.255, 127.0.0.1, boundaries 9/10/99/100/249/250/
 * 255 in each position); exhaustive round-trip of every octet
 * value 0..255 in each of the four positions with the other
 * octets pinned to distinct non-trivial values, plus a full
 * 0..255 x 0..255 grid on the first two octets; a rejection
 * list covering every non-canonical class above (short forms,
 * single integer, hex, octal-looking leading zeros, 256+,
 * signs, spaces, trailing dot, port, CIDR, empty parts,
 * non-ASCII digits) each with a sentinel proving *out
 * untouched; exact-cap versus cap-minus-one formatting with
 * sentinel buffer; NULL argument combos.
 *
 * Hand-written C11, no dependencies, no allocation.  IPv4
 * dotted-quad notation is a classical, prior technique:
 * infrastructure only, no novelty claim (Condition 8), no
 * AGI claim.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static int ipv4_parse(const char *in, size_t in_len, uint32_t *out)
{
    size_t i = 0;
    int part;
    uint32_t addr = 0;

    if (in == NULL || out == NULL)
        return -1;
    /* Shortest "0.0.0.0" is 7, longest "255.255.255.255" 15. */
    if (in_len < 7u || in_len > 15u)
        return -1;
    for (part = 0; part < 4; part++) {
        size_t start = i;
        uint32_t octet = 0;

        if (i >= in_len || in[i] < '0' || in[i] > '9')
            return -1; /* empty octet, sign, space, prefix... */
        while (i < in_len && in[i] >= '0' && in[i] <= '9') {
            octet = octet * 10u + (uint32_t)(in[i] - '0');
            if (octet > 255u)
                return -1; /* refused, never wrapped/clamped */
            i++;
            if (i - start > 3u)
                return -1; /* more than three digits */
        }
        if (i - start > 1u && in[start] == '0')
            return -1; /* leading zero: octal ambiguity */
        addr = (addr << 8) | octet;
        if (part < 3) {
            if (i >= in_len || in[i] != '.')
                return -1; /* short form / junk separator */
            i++;
        }
    }
    if (i != in_len)
        return -1; /* trailing dot, port, CIDR, junk */
    *out = addr;
    return 1;
}

static size_t octet_len(uint32_t octet)
{
    if (octet >= 100u)
        return 3u;
    if (octet >= 10u)
        return 2u;
    return 1u;
}

static int ipv4_format(uint32_t v, char *out, size_t out_cap,
                       size_t *out_len)
{
    uint32_t octets[4];
    size_t need = 3u; /* three dots */
    size_t pos = 0;
    int part;

    if (out == NULL || out_len == NULL)
        return -1;
    for (part = 0; part < 4; part++) {
        octets[part] = (v >> (24 - 8 * part)) & 0xffu;
        need += octet_len(octets[part]);
    }
    if (out_cap < need)
        return -1; /* refused before any write: atomic */
    for (part = 0; part < 4; part++) {
        char rev[3];
        size_t ndig = 0;
        uint32_t octet = octets[part];

        if (part > 0)
            out[pos++] = '.';
        do {
            rev[ndig++] = (char)('0' + (int)(octet % 10u));
            octet /= 10u;
        } while (octet > 0u);
        while (ndig > 0u)
            out[pos++] = rev[--ndig];
    }
    *out_len = need;
    return 1;
}

static int failures = 0;

#define CHECK(cond)                                                     \
    do {                                                                \
        if (!(cond)) {                                                  \
            fprintf(stderr, "ipv4_strict_ceng23 FAIL %s:%d: %s\n",      \
                    __FILE__, __LINE__, #cond);                         \
            failures++;                                                 \
        }                                                               \
    } while (0)

static void check_round_trip(uint32_t v)
{
    char buf[15], buf2[15];
    size_t len = 0, len2 = 0;
    uint32_t back = 0;

    CHECK(ipv4_format(v, buf, sizeof buf, &len) == 1);
    CHECK(ipv4_parse(buf, len, &back) == 1);
    CHECK(back == v);
    CHECK(ipv4_format(back, buf2, sizeof buf2, &len2) == 1);
    CHECK(len2 == len && memcmp(buf, buf2, len) == 0);
}

static void check_vector(uint32_t v, const char *spelling)
{
    char buf[15];
    size_t len = 0, want = strlen(spelling);
    uint32_t back = 0;

    CHECK(ipv4_format(v, buf, sizeof buf, &len) == 1);
    CHECK(len == want && memcmp(buf, spelling, want) == 0);
    CHECK(ipv4_parse(spelling, want, &back) == 1);
    CHECK(back == v);
}

static void check_rejected(const char *s)
{
    uint32_t out = 0xdeadbeefu; /* sentinel: must survive */

    CHECK(ipv4_parse(s, strlen(s), &out) == -1);
    CHECK(out == 0xdeadbeefu);
}

int main(void)
{
    static const char *const rejected[] = {
        "", "0", "127.1", "127.0.1", "2130706433", /* short */
        "1.2.3.4.5", "1.2.3.", ".1.2.3", "1..2.3",
        "1.2..4", "1.2.3..", "..", "....",
        "01.2.3.4", "1.02.3.4", "00.0.0.0", "0177.0.0.1",
        "256.0.0.1", "1.256.0.1", "1.0.0.256", "999.1.1.1",
        "1234.1.1.1", "1.1.1.1234",
        "0x7f.0.0.1", "0x7f000001", "1.2.3.0x4",
        "+1.2.3.4", "-1.2.3.4", "1.2.3.-4",
        " 1.2.3.4", "1.2.3.4 ", "1. 2.3.4", "1.2.3.4\n",
        "1.2.3.4:80", "1.2.3.4/24", "1,2,3,4", "1-2-3-4",
        "a.b.c.d", "1.2.3.a", "1.2.3.4a", "localhost",
        "\xd9\xa1.2.3.4", /* Arabic-Indic digit */
        "\xef\xbc\x91.2.3.4", /* fullwidth digit */
        "1.2.3.04", "255.255.255.2555",
    };
    size_t i;
    uint32_t a, b;
    int part;

    check_vector(0x00000000u, "0.0.0.0");
    check_vector(0xffffffffu, "255.255.255.255");
    check_vector(0x7f000001u, "127.0.0.1");
    check_vector(0x090a6364u, "9.10.99.100");
    check_vector(0xf9fafb00u, "249.250.251.0");
    check_vector(0xc0a80101u, "192.168.1.1");
    check_vector(0x08080808u, "8.8.8.8");
    check_vector(0x01020304u, "1.2.3.4");

    /* Every octet value in each position, others pinned to
     * distinct values so a position slip cannot hide. */
    for (part = 0; part < 4; part++) {
        for (a = 0; a <= 255u; a++) {
            uint32_t base = 0x11223344u;
            uint32_t mask = 0xffu << (24 - 8 * part);
            check_round_trip((base & ~mask) |
                             (a << (24 - 8 * part)));
        }
    }
    /* Full grid on the first two octets. */
    for (a = 0; a <= 255u; a++)
        for (b = 0; b <= 255u; b++)
            check_round_trip((a << 24) | (b << 16) | 0x5au);

    for (i = 0; i < sizeof rejected / sizeof rejected[0]; i++)
        check_rejected(rejected[i]);

    /* Atomic format refusal: cap one short, sentinel intact. */
    {
        char buf[15];
        size_t len = 777;
        memset(buf, 'S', sizeof buf);
        CHECK(ipv4_format(0xffffffffu, buf, 14, &len) == -1);
        CHECK(len == 777);
        for (i = 0; i < sizeof buf; i++)
            CHECK(buf[i] == 'S');
        CHECK(ipv4_format(0xffffffffu, buf, 15, &len) == 1);
        CHECK(len == 15);
        len = 777;
        CHECK(ipv4_format(0u, buf, 6, &len) == -1);
        CHECK(len == 777);
        CHECK(ipv4_format(0u, buf, 7, &len) == 1 && len == 7);
    }

    /* NULL argument combos. */
    {
        char buf[15];
        size_t len = 0;
        uint32_t out = 0xdeadbeefu;
        CHECK(ipv4_parse(NULL, 7, &out) == -1);
        CHECK(out == 0xdeadbeefu);
        CHECK(ipv4_parse("1.2.3.4", 7, NULL) == -1);
        CHECK(ipv4_format(1u, NULL, sizeof buf, &len) == -1);
        CHECK(ipv4_format(1u, buf, sizeof buf, NULL) == -1);
    }

    if (failures != 0) {
        fprintf(stderr, "ipv4_strict_ceng23: %d failure(s)\n",
                failures);
        return 1;
    }
    printf("ipv4_strict_ceng23 ok\n");
    return 0;
}
