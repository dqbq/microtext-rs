/* decimal_strict_ceng22.c -- strict canonical decimal int64 (c-eng-22).
 *
 * Leader permission brainGAS #1925 in agi-lab, opinion #1936
 * posted in-room before push; owner approved clone work/push
 * despite flags 2026-12-30.  No local build/test ran, CI is
 * the judge.
 *
 * Continuing c-eng-21 strict hex and c-eng-20 strict base64:
 * exactly one accepted spelling per value, so for every int64
 * v, parse(format(v)) == v, and for every accepted string s,
 * format(parse(s)) == s.  Tolerant decimal parsers (strtoll
 * and friends) accept many spellings of one number -- "+1",
 * "01", " 1", "1 ", "-0" -- which breaks string equality as
 * a proxy for numeric equality in identifiers, digests and
 * stored records.  This one accepts only the canonical form.
 *
 * Canonical form: optional '-' (only for negative values),
 * then either a single '0', or [1-9][0-9]*.  No '+', no
 * leading zeros, no "-0", no whitespace, no '_' or ','
 * grouping, no decimal point, exponent or base prefix, no
 * non-ASCII digits.  Range is the full int64 range; anything
 * past INT64_MIN / INT64_MAX is refused, never clamped or
 * wrapped.
 *
 *   decimal_parse(in, in_len, out): 1 with *out the value.
 *     -1, *out untouched, on NULL in/out, empty input, any
 *     non-canonical spelling, or overflow.  The magnitude is
 *     accumulated in uint64 against the exact sign-dependent
 *     limit, so INT64_MIN parses exactly and one past either
 *     end is refused.  Refusal is atomic: *out is written
 *     only after the whole input has validated.
 *   decimal_format(v, out, out_cap, out_len): 1 with
 *     out[0..*out_len) the canonical spelling, no NUL
 *     terminator.  -1, out and *out_len untouched, on NULL
 *     out/out_len or out_cap too small; the length is known
 *     before any byte is written, so refusal is atomic.
 *
 * Witness: known vectors both directions including both
 * int64 endpoints and one inside each; exhaustive round-trip
 * of every value in [-200000, 200000] with re-format identity
 * (canonical form is a fixed point); powers-of-ten boundaries
 * 10^k and 10^k - 1, both signs, k = 1..18; a rejection list
 * covering every non-canonical class above plus one-past-each
 * -end overflow, each with a sentinel proving *out untouched;
 * exact-cap versus cap-minus-one formatting with sentinel
 * buffer; NULL argument combos.
 *
 * Hand-written C11, no dependencies, no allocation.  Decimal
 * notation is a classical, prior technique: infrastructure
 * only, no novelty claim (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static int decimal_parse(const char *in, size_t in_len, int64_t *out)
{
    size_t i = 0;
    int neg = 0;
    uint64_t limit, mag = 0;

    if (in == NULL || out == NULL)
        return -1;
    if (in_len == 0 || in_len > 20u)
        return -1; /* longest canonical form is INT64_MIN: 20 */
    if (in[0] == '-') {
        neg = 1;
        i = 1;
        if (in_len == 1)
            return -1; /* bare "-" */
    }
    /* First digit: '0' is canonical only as the whole string,
     * and never with a sign ("-0" refused above by length). */
    if (in[i] < '0' || in[i] > '9')
        return -1; /* '+', whitespace, prefix, non-ASCII, ... */
    if (in[i] == '0' && (neg || in_len != 1))
        return -1; /* "-0", "01", "00": leading zero */
    limit = neg ? (uint64_t)INT64_MAX + 1u : (uint64_t)INT64_MAX;
    for (; i < in_len; i++) {
        uint64_t digit;
        if (in[i] < '0' || in[i] > '9')
            return -1; /* '_', ',', '.', 'e', space, ... */
        digit = (uint64_t)(in[i] - '0');
        if (mag > (limit - digit) / 10u)
            return -1; /* overflow: refused, never wrapped */
        mag = mag * 10u + digit;
    }
    if (neg && mag == (uint64_t)INT64_MAX + 1u)
        *out = INT64_MIN;
    else if (neg)
        *out = -(int64_t)mag;
    else
        *out = (int64_t)mag;
    return 1;
}

static int decimal_format(int64_t v, char *out, size_t out_cap,
                          size_t *out_len)
{
    char rev[19]; /* digits of the magnitude, least first */
    size_t ndig = 0, need, pos = 0;
    uint64_t mag;

    if (out == NULL || out_len == NULL)
        return -1;
    mag = v < 0 ? (uint64_t)(-(v + 1)) + 1u : (uint64_t)v;
    do {
        rev[ndig++] = (char)('0' + (int)(mag % 10u));
        mag /= 10u;
    } while (mag > 0);
    need = ndig + (v < 0 ? 1u : 0u);
    if (out_cap < need)
        return -1; /* refused before any write: atomic */
    if (v < 0)
        out[pos++] = '-';
    while (ndig > 0)
        out[pos++] = rev[--ndig];
    *out_len = need;
    return 1;
}

static int failures = 0;

#define CHECK(cond)                                                     \
    do {                                                                \
        if (!(cond)) {                                                  \
            fprintf(stderr, "decimal_strict_ceng22 FAIL %s:%d: %s\n",   \
                    __FILE__, __LINE__, #cond);                         \
            failures++;                                                 \
        }                                                               \
    } while (0)

/* Format v, parse it back, re-format: value and spelling are
 * both fixed points of the round trip. */
static void check_round_trip(int64_t v)
{
    char buf[20], buf2[20];
    size_t len = 0, len2 = 0;
    int64_t back = 0;

    CHECK(decimal_format(v, buf, sizeof buf, &len) == 1);
    CHECK(decimal_parse(buf, len, &back) == 1);
    CHECK(back == v);
    CHECK(decimal_format(back, buf2, sizeof buf2, &len2) == 1);
    CHECK(len2 == len && memcmp(buf, buf2, len) == 0);
}

static void check_vector(int64_t v, const char *spelling)
{
    char buf[20];
    size_t len = 0, want = strlen(spelling);
    int64_t back = 0;

    CHECK(decimal_format(v, buf, sizeof buf, &len) == 1);
    CHECK(len == want && memcmp(buf, spelling, want) == 0);
    CHECK(decimal_parse(spelling, want, &back) == 1);
    CHECK(back == v);
}

static void check_rejected(const char *s)
{
    int64_t out = 424242; /* sentinel: must survive refusal */

    CHECK(decimal_parse(s, strlen(s), &out) == -1);
    CHECK(out == 424242);
}

int main(void)
{
    static const char *const rejected[] = {
        "", "-", "+1", "+0", " 1", "1 ", "\t1", "1\n",
        "01", "00", "007", "-0", "-01", "--1", "1-",
        "1_000", "1,000", "1.0", "1e3", "1E3", "0x10", "0b1",
        "9223372036854775808",   /* INT64_MAX + 1 */
        "-9223372036854775809",  /* INT64_MIN - 1 */
        "99999999999999999999",  /* 20 digits, over range */
        "100000000000000000000", /* 21 digits, over length */
        "\xd9\xa1\xd9\xa2",      /* Arabic-Indic digits */
        "\xef\xbc\x91\xef\xbc\x92", /* fullwidth digits */
        "inf", "nan", "1a", "a1",
    };
    size_t i;
    int64_t v;
    uint64_t p;

    check_vector(0, "0");
    check_vector(1, "1");
    check_vector(-1, "-1");
    check_vector(9, "9");
    check_vector(10, "10");
    check_vector(-10, "-10");
    check_vector(123456789, "123456789");
    check_vector(-987654321, "-987654321");
    check_vector(INT64_MAX, "9223372036854775807");
    check_vector(INT64_MAX - 1, "9223372036854775806");
    check_vector(INT64_MIN, "-9223372036854775808");
    check_vector(INT64_MIN + 1, "-9223372036854775807");

    for (v = -200000; v <= 200000; v++)
        check_round_trip(v);

    /* Powers of ten and one below, both signs: digit-count
     * boundaries are where formatters usually slip. */
    p = 10;
    while (p <= (uint64_t)INT64_MAX) {
        check_round_trip((int64_t)p);
        check_round_trip((int64_t)(p - 1u));
        check_round_trip(-(int64_t)p);
        check_round_trip(-(int64_t)(p - 1u));
        if (p > (uint64_t)INT64_MAX / 10u)
            break;
        p *= 10u;
    }
    check_round_trip(INT64_MAX);
    check_round_trip(INT64_MIN);

    for (i = 0; i < sizeof rejected / sizeof rejected[0]; i++)
        check_rejected(rejected[i]);

    /* Atomic format refusal: cap one short, sentinel intact. */
    {
        char buf[20];
        size_t len = 777;
        memset(buf, 'S', sizeof buf);
        CHECK(decimal_format(INT64_MIN, buf, 19, &len) == -1);
        CHECK(len == 777);
        for (i = 0; i < sizeof buf; i++)
            CHECK(buf[i] == 'S');
        CHECK(decimal_format(INT64_MIN, buf, 20, &len) == 1);
        CHECK(len == 20);
        len = 777;
        CHECK(decimal_format(0, buf, 0, &len) == -1);
        CHECK(len == 777);
    }

    /* NULL argument combos. */
    {
        char buf[20];
        size_t len = 0;
        int64_t out = 424242;
        CHECK(decimal_parse(NULL, 1, &out) == -1 && out == 424242);
        CHECK(decimal_parse("1", 1, NULL) == -1);
        CHECK(decimal_format(1, NULL, sizeof buf, &len) == -1);
        CHECK(decimal_format(1, buf, sizeof buf, NULL) == -1);
    }

    if (failures != 0) {
        fprintf(stderr, "decimal_strict_ceng22: %d failure(s)\n",
                failures);
        return 1;
    }
    printf("decimal_strict_ceng22 ok\n");
    return 0;
}
