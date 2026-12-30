/* roman_numeral_strict_ceng29.c -- strict canonical Roman
 * numerals 1..3999 (c-eng-29).
 *
 * Leader permission brainGAS #2198 in agi-lab, opinion posted
 * in-room (#2209) before push; owner approved clone work/push
 * despite flags 2026-12-30, so this slice went by the API
 * route.  No local build/test ran, CI is the judge.
 *
 * Distinct from c-eng-28 clock-hms and the earlier strict
 * semver/uuid/mac48/ipv4/decimal/hex/base64 slices: exactly
 * one accepted spelling per value, so format(parse(s)) == s
 * for every accepted s.  Tolerant Roman parsers accept
 * "IIII", "VV", "IL", "XM", "IXIX" and "MMMM", which breaks
 * string equality as a proxy for value equality in stored
 * records, digests and dedup keys.  This one accepts only
 * the canonical grammar below.
 *
 * Grammar: the canonical subtractive spelling of a value in
 * 1..3999 over I V X L C D M, at most 15 chars (3888 =
 * MMMDCCCLXXXVIII).  No zero (no empty string, no "N"), no
 * sign, no whitespace, no lowercase, no non-ASCII, no
 * overlong input; refusal is never truncation or clamping.
 * Canonicality is proved, not pattern-matched: the scanned
 * value is re-formatted and must reproduce the input byte
 * for byte, so every non-canonical spelling of an in-range
 * value (IIII, VV, IL, IXIX, ...) is refused by construction.
 *
 *   roman_parse(in, in_len, out_value): 1 with *out_value in
 *     1..3999.  -1, *out_value untouched, on NULL in/out,
 *     in_len 0 or > 15, a byte outside IVXLCDM, a scanned
 *     value outside 1..3999, or a non-canonical spelling.
 *     The scan adds/subtracts at most 15 terms of at most
 *     1000, so no intermediate can overflow int32_t.
 *   roman_format(value, out, out_cap, out_len): 1 with the
 *     canonical spelling in out[0..*out_len), no NUL.  -1,
 *     out and *out_len untouched, on NULL, value 0 or
 *     > 3999, or out_cap below the spelling length.  The
 *     spelling is built in a scratch buffer first and copied
 *     only once every refusal is ruled out (atomic refusal).
 *   roman_add(a, b, out_value): 1 with a + b when both are
 *     in 1..3999 and the sum stays <= 3999.  -1,
 *     *out_value untouched, on NULL out, an operand outside
 *     1..3999, or a sum above 3999 (never wraps, never
 *     clamps to MMMCMXCIX).
 *
 * Witness: valid spellings with known values round-tripped
 * byte-exact; a rejection list covering every breach class
 * above, each with a sentinel proving the output untouched;
 * exact-cap versus cap-minus-one formatting with sentinel
 * buffer; NULL combos; add boundaries at 3999; and a full
 * sweep of all 3999 values format -> parse -> identity.
 *
 * Hand-written C11, no dependencies, no allocation.  Roman
 * numerals are classical, prior technique: infrastructure
 * only, no novelty claim (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define ROMAN_MIN 1u
#define ROMAN_MAX 3999u
#define ROMAN_MAX_LEN 15u /* MMMDCCCLXXXVIII */

static int roman_digit_value(char c, uint32_t *value)
{
    switch (c) {
    case 'I': *value = 1u;    return 0;
    case 'V': *value = 5u;    return 0;
    case 'X': *value = 10u;   return 0;
    case 'L': *value = 50u;   return 0;
    case 'C': *value = 100u;  return 0;
    case 'D': *value = 500u;  return 0;
    case 'M': *value = 1000u; return 0;
    default:                  return -1;
    }
}

static int roman_format(uint32_t value, char *out, size_t out_cap,
                        size_t *out_len)
{
    static const struct {
        uint32_t value;
        const char *spelling;
        size_t len;
    } table[] = {
        {1000u, "M", 1u}, {900u, "CM", 2u}, {500u, "D", 1u},
        {400u, "CD", 2u}, {100u, "C", 1u},  {90u, "XC", 2u},
        {50u, "L", 1u},   {40u, "XL", 2u},  {10u, "X", 1u},
        {9u, "IX", 2u},   {5u, "V", 1u},    {4u, "IV", 2u},
        {1u, "I", 1u},
    };
    char buf[ROMAN_MAX_LEN];
    size_t pos = 0u, i;
    uint32_t rest = value;

    if (out == NULL || out_len == NULL)
        return -1;
    if (value < ROMAN_MIN || value > ROMAN_MAX)
        return -1;
    for (i = 0u; i < sizeof table / sizeof table[0]; i++) {
        while (rest >= table[i].value) {
            memcpy(buf + pos, table[i].spelling, table[i].len);
            pos += table[i].len;
            rest -= table[i].value;
        }
    }
    /* pos <= 15 by the 3999 bound; refuse before touching out. */
    if (out_cap < pos)
        return -1; /* out and *out_len untouched */
    memcpy(out, buf, pos);
    *out_len = pos;
    return 1;
}

static int roman_parse(const char *in, size_t in_len,
                       uint32_t *out_value)
{
    char canonical[ROMAN_MAX_LEN];
    size_t canonical_len = 0u, i;
    int32_t total = 0;

    if (in == NULL || out_value == NULL)
        return -1;
    if (in_len == 0u || in_len > ROMAN_MAX_LEN)
        return -1; /* empty (zero) and overlong both refused */
    for (i = 0u; i < in_len; i++) {
        uint32_t cur, next = 0u;

        if (roman_digit_value(in[i], &cur) != 0)
            return -1;
        if (i + 1u < in_len &&
            roman_digit_value(in[i + 1u], &next) != 0)
            return -1;
        /* At most 15 terms of at most 1000: total stays
         * within +-15000, far inside int32_t. */
        if (next > cur)
            total -= (int32_t)cur;
        else
            total += (int32_t)cur;
    }
    if (total < (int32_t)ROMAN_MIN || total > (int32_t)ROMAN_MAX)
        return -1;
    /* Canonicality proof: re-format and demand byte equality,
     * so IIII/VV/IL/IXIX/... never reach the output. */
    if (roman_format((uint32_t)total, canonical,
                     sizeof canonical, &canonical_len) != 1)
        return -1;
    if (canonical_len != in_len ||
        memcmp(canonical, in, in_len) != 0)
        return -1;
    *out_value = (uint32_t)total;
    return 1;
}

static int roman_add(uint32_t a, uint32_t b, uint32_t *out_value)
{
    if (out_value == NULL)
        return -1;
    if (a < ROMAN_MIN || a > ROMAN_MAX ||
        b < ROMAN_MIN || b > ROMAN_MAX)
        return -1;
    if (a > ROMAN_MAX - b)
        return -1; /* sum would pass 3999: refuse, never clamp */
    *out_value = a + b;
    return 1;
}

/* ---------------- witness ---------------- */

static int failures;

#define CHECK(cond)                                                     \
    do {                                                                \
        if (!(cond)) {                                                  \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);      \
            failures++;                                                 \
        }                                                               \
    } while (0)

#define SENTINEL 0xDEADBEEFu

static void expect_valid(const char *s, uint32_t want_value)
{
    uint32_t value = SENTINEL;
    char buf[ROMAN_MAX_LEN + 4u];
    size_t n = 999u, len = strlen(s);

    CHECK(roman_parse(s, len, &value) == 1);
    CHECK(value == want_value);
    CHECK(roman_format(value, buf, sizeof buf, &n) == 1);
    CHECK(n == len);
    CHECK(memcmp(buf, s, len) == 0); /* round-trip */
    /* Exact cap succeeds, cap-minus-one refuses atomically. */
    memset(buf, 'X', sizeof buf);
    n = 777u;
    CHECK(roman_format(value, buf, len - 1u, &n) == -1);
    CHECK(n == 777u);
    CHECK(buf[0] == 'X' && buf[len - 1u] == 'X');
    CHECK(roman_format(value, buf, len, &n) == 1 && n == len);
    CHECK(memcmp(buf, s, len) == 0);
}

static void expect_invalid(const char *s)
{
    uint32_t value = SENTINEL;

    CHECK(roman_parse(s, strlen(s), &value) == -1);
    CHECK(value == SENTINEL); /* untouched on refusal */
}

int main(void)
{
    static const struct {
        const char *s;
        uint32_t value;
    } valid[] = {
        {"I", 1u},           {"II", 2u},      {"III", 3u},
        {"IV", 4u},          {"V", 5u},       {"IX", 9u},
        {"X", 10u},          {"XIV", 14u},    {"XL", 40u},
        {"XLIX", 49u},       {"L", 50u},      {"XC", 90u},
        {"XCIX", 99u},       {"C", 100u},     {"CD", 400u},
        {"CDXLIV", 444u},    {"D", 500u},     {"CM", 900u},
        {"CMXCIX", 999u},    {"M", 1000u},    {"MMXXVI", 2026u},
        {"MMMDCCCLXXXVIII", 3888u},           /* longest, 15 */
        {"MMMCMXCIX", 3999u},                 /* maximum */
    };
    static const char *const invalid[] = {
        "",           "N",          "IIII",       "VV",
        "LL",         "DD",         "XXXX",       "CCCC",
        "MMMM",       "IL",         "IC",         "ID",
        "IM",         "VX",         "VL",         "XD",
        "XM",         "LC",         "DM",         "IXIX",
        "XLXL",       "CDCD",       "CMCM",       "IVI",
        "IXI",        "VIV",        "IIV",        "XXL",
        "CCM",        "MMMCMXCIXI", "iv",         "Iv",
        " IV",        "IV ",        "+IV",        "-IV",
        "I V",        "4",          "IV.",        "IV\n",
        "MMMMMMMMMMMMMMMM", /* 16 chars: overlong */
        "\x49\x56\xc3",     /* non-ASCII byte after IV */
    };
    size_t i;
    uint32_t value, out;
    char buf[ROMAN_MAX_LEN + 4u];
    size_t n;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++)
        expect_valid(valid[i].s, valid[i].value);
    for (i = 0u; i < sizeof invalid / sizeof invalid[0]; i++)
        expect_invalid(invalid[i]);

    /* Embedded NUL is a foreign byte, not a terminator: the
     * length, not the NUL, bounds the input. */
    {
        static const char with_nul[3] = {'I', 'V', '\0'};

        value = SENTINEL;
        CHECK(roman_parse(with_nul, sizeof with_nul, &value) == -1);
        CHECK(value == SENTINEL);
    }

    /* NULL combos and out-of-range format refused, untouched. */
    value = SENTINEL;
    CHECK(roman_parse(NULL, 2u, &value) == -1);
    CHECK(value == SENTINEL);
    CHECK(roman_parse("IV", 2u, NULL) == -1);
    n = 555u;
    CHECK(roman_format(1u, NULL, sizeof buf, &n) == -1 && n == 555u);
    CHECK(roman_format(1u, buf, sizeof buf, NULL) == -1);
    memset(buf, 'X', sizeof buf);
    CHECK(roman_format(0u, buf, sizeof buf, &n) == -1);
    CHECK(n == 555u && buf[0] == 'X');
    CHECK(roman_format(ROMAN_MAX + 1u, buf, sizeof buf, &n) == -1);
    CHECK(n == 555u && buf[0] == 'X');
    CHECK(roman_format(UINT32_MAX, buf, sizeof buf, &n) == -1);
    CHECK(n == 555u && buf[0] == 'X');

    /* Add: exact top, one past, bad operands, NULL. */
    out = SENTINEL;
    CHECK(roman_add(1u, 1u, &out) == 1 && out == 2u);
    CHECK(roman_add(1u, 3998u, &out) == 1 && out == 3999u);
    CHECK(roman_add(3998u, 1u, &out) == 1 && out == 3999u);
    out = SENTINEL;
    CHECK(roman_add(3999u, 1u, &out) == -1 && out == SENTINEL);
    CHECK(roman_add(3999u, 3999u, &out) == -1 && out == SENTINEL);
    CHECK(roman_add(0u, 1u, &out) == -1 && out == SENTINEL);
    CHECK(roman_add(1u, 0u, &out) == -1 && out == SENTINEL);
    CHECK(roman_add(4000u, 1u, &out) == -1 && out == SENTINEL);
    CHECK(roman_add(UINT32_MAX, 1u, &out) == -1 && out == SENTINEL);
    CHECK(roman_add(1u, 1u, NULL) == -1);

    /* Full sweep: every value 1..3999 formats to a spelling
     * of at most 15 chars that parses back to itself. */
    for (value = ROMAN_MIN; value <= ROMAN_MAX; value++) {
        uint32_t back = SENTINEL;

        n = 0u;
        CHECK(roman_format(value, buf, sizeof buf, &n) == 1);
        CHECK(n >= 1u && n <= ROMAN_MAX_LEN);
        CHECK(roman_parse(buf, n, &back) == 1);
        CHECK(back == value);
        if (failures > 20)
            break; /* do not flood the log on a broken build */
    }

    if (failures != 0) {
        printf("roman_numeral_strict_ceng29: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("roman_numeral_strict_ceng29: all checks passed\n");
    return 0;
}
