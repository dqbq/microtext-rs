/* clock_hms_strict_ceng28.c -- strict HH:MM:SS clock (c-eng-28).
 *
 * Leader permission brainGAS #2164 in agi-lab, opinion posted
 * in-room (#2175) before push; owner approved clone work/push
 * despite flags 2026-12-30.  No local build/test ran, CI is
 * the judge.
 *
 * Distinct from c-eng-27 endian and c-eng-26 semver, and from
 * the earlier strict ipv4/mac48/uuid/decimal/hex/base64
 * slices: exactly one accepted spelling per time of day, so
 * format(parse(s)) == s for every accepted s.  Tolerant time
 * parsers accept "7:05:09", "24:00:00", "23:59:60" (leap
 * second), "12:60:00", "12:00", " 12:00:00" and "+12:00:00",
 * which breaks string equality as a proxy for time equality
 * in stored records, digests and dedup keys.  This one
 * accepts only the fixed-width grammar below.
 *
 * Grammar: HH ":" MM ":" SS, exactly 8 chars, each field
 * exactly two decimal digits.  HH in 00..23, MM and SS in
 * 00..59.  No sign, no whitespace, no fractional part, no
 * timezone suffix, no non-ASCII, no partial or overlong
 * input; refusal is never truncation or clamping.
 *
 *   clock_hms_parse(in, in_len, out_seconds): 1 with
 *     *out_seconds = HH*3600 + MM*60 + SS, bounded to
 *     0..86399.  -1, *out_seconds untouched, on NULL in/out,
 *     in_len != 8, a non-digit where a digit belongs, a
 *     missing colon, or an out-of-range field.  Digit
 *     accumulation is checked against the field bound before
 *     each step, so no intermediate can overflow.
 *   clock_hms_format(seconds, out, out_cap, out_len): 1 with
 *     the canonical 8-char spelling in out[0..8), no NUL.
 *     -1, out and *out_len untouched, on NULL, seconds >
 *     86399, or out_cap < 8.
 *   clock_hms_add(seconds, delta, out_seconds): 1 with the
 *     time of day delta seconds later, wrapping modulo
 *     86400 in both directions.  delta is int32_t; the sum
 *     is formed in int64_t and reduced with a Euclidean
 *     remainder, so INT32_MIN/INT32_MAX deltas cannot
 *     overflow.  -1, *out_seconds untouched, on NULL out or
 *     seconds > 86399.
 *
 * Witness: valid spellings with known second counts
 * round-tripped byte-exact; a rejection list covering every
 * breach class above, each with a sentinel proving the
 * output untouched; exact-cap versus cap-minus-one
 * formatting with sentinel buffer; NULL combos; wrap-add
 * boundary cases including extreme deltas; and a full sweep
 * of all 86400 seconds format -> parse -> identity.
 *
 * Hand-written C11, no dependencies, no allocation.  Clock
 * arithmetic is classical, prior technique: infrastructure
 * only, no novelty claim (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define CLOCK_HMS_LEN 8u
#define CLOCK_SECONDS_PER_DAY 86400u

static int is_digit(char c) { return c >= '0' && c <= '9'; }

/* Parse one two-digit field at in[pos..pos+2), refusing any
 * value above max_field.  The bound is checked before the
 * accumulation step that could cross it: the first digit
 * alone must not already force the field over the bound
 * (tens digit > max_field/10), and the final value is
 * checked exactly.  All arithmetic stays within 0..99. */
static int parse_field(const char *in, size_t pos, uint32_t max_field,
                       uint32_t *value)
{
    uint32_t tens, ones, v;

    if (!is_digit(in[pos]) || !is_digit(in[pos + 1u]))
        return -1;
    tens = (uint32_t)(in[pos] - '0');
    ones = (uint32_t)(in[pos + 1u] - '0');
    if (tens > max_field / 10u)
        return -1; /* even ones == 0 would exceed the bound */
    v = tens * 10u + ones;
    if (v > max_field)
        return -1;
    *value = v;
    return 0;
}

static int clock_hms_parse(const char *in, size_t in_len,
                           uint32_t *out_seconds)
{
    uint32_t hh, mm, ss;

    if (in == NULL || out_seconds == NULL)
        return -1;
    if (in_len != CLOCK_HMS_LEN)
        return -1; /* partial and overlong both refused */
    if (in[2] != ':' || in[5] != ':')
        return -1;
    if (parse_field(in, 0u, 23u, &hh) != 0)
        return -1;
    if (parse_field(in, 3u, 59u, &mm) != 0)
        return -1;
    if (parse_field(in, 6u, 59u, &ss) != 0)
        return -1;

    /* hh <= 23, mm/ss <= 59, so this is <= 86399: no overflow. */
    *out_seconds = hh * 3600u + mm * 60u + ss;
    return 1;
}

static int clock_hms_format(uint32_t seconds, char *out, size_t out_cap,
                            size_t *out_len)
{
    char buf[CLOCK_HMS_LEN];
    uint32_t hh, mm, ss;

    if (out == NULL || out_len == NULL)
        return -1;
    if (seconds >= CLOCK_SECONDS_PER_DAY)
        return -1;
    if (out_cap < CLOCK_HMS_LEN)
        return -1; /* out and *out_len untouched */

    hh = seconds / 3600u;
    mm = (seconds % 3600u) / 60u;
    ss = seconds % 60u;
    buf[0] = (char)('0' + (hh / 10u));
    buf[1] = (char)('0' + (hh % 10u));
    buf[2] = ':';
    buf[3] = (char)('0' + (mm / 10u));
    buf[4] = (char)('0' + (mm % 10u));
    buf[5] = ':';
    buf[6] = (char)('0' + (ss / 10u));
    buf[7] = (char)('0' + (ss % 10u));
    memcpy(out, buf, CLOCK_HMS_LEN);
    *out_len = CLOCK_HMS_LEN;
    return 1;
}

static int clock_hms_add(uint32_t seconds, int32_t delta,
                         uint32_t *out_seconds)
{
    int64_t total, rem;

    if (out_seconds == NULL)
        return -1;
    if (seconds >= CLOCK_SECONDS_PER_DAY)
        return -1;
    /* seconds <= 86399 and delta is int32_t: the int64_t sum
     * is exact for every delta, including INT32_MIN. */
    total = (int64_t)seconds + (int64_t)delta;
    rem = total % (int64_t)CLOCK_SECONDS_PER_DAY;
    if (rem < 0)
        rem += (int64_t)CLOCK_SECONDS_PER_DAY; /* Euclidean */
    *out_seconds = (uint32_t)rem;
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

static void expect_valid(const char *s, uint32_t want_seconds)
{
    uint32_t seconds = SENTINEL;
    char buf[CLOCK_HMS_LEN + 4u];
    size_t n = 999u;

    CHECK(clock_hms_parse(s, strlen(s), &seconds) == 1);
    CHECK(seconds == want_seconds);
    CHECK(clock_hms_format(seconds, buf, sizeof buf, &n) == 1);
    CHECK(n == CLOCK_HMS_LEN);
    CHECK(memcmp(buf, s, CLOCK_HMS_LEN) == 0); /* round-trip */
    /* Exact cap succeeds, cap-minus-one refuses atomically. */
    memset(buf, 'X', sizeof buf);
    n = 777u;
    CHECK(clock_hms_format(seconds, buf, CLOCK_HMS_LEN - 1u, &n) == -1);
    CHECK(n == 777u);
    CHECK(buf[0] == 'X' && buf[CLOCK_HMS_LEN - 1u] == 'X');
    CHECK(clock_hms_format(seconds, buf, CLOCK_HMS_LEN, &n) == 1 &&
          n == CLOCK_HMS_LEN);
    CHECK(memcmp(buf, s, CLOCK_HMS_LEN) == 0);
}

static void expect_invalid(const char *s)
{
    uint32_t seconds = SENTINEL;

    CHECK(clock_hms_parse(s, strlen(s), &seconds) == -1);
    CHECK(seconds == SENTINEL); /* untouched on refusal */
}

int main(void)
{
    static const struct {
        const char *s;
        uint32_t seconds;
    } valid[] = {
        {"00:00:00", 0u},     {"00:00:01", 1u},
        {"00:01:00", 60u},    {"01:00:00", 3600u},
        {"07:05:09", 25509u}, {"12:00:00", 43200u},
        {"19:59:59", 71999u}, {"23:59:59", 86399u},
        {"23:00:00", 82800u}, {"00:59:59", 3599u},
    };
    static const char *const invalid[] = {
        "",           "12:00",      "12:00:0",    "12:00:000",
        "7:05:09",    "24:00:00",   "29:00:00",   "99:00:00",
        "12:60:00",   "12:99:00",   "12:00:60",   "23:59:60",
        "12:00:99",   " 12:00:00",  "12:00:00 ",  "+12:00:00",
        "-12:00:00",  "12-00-00",   "12.00.00",   "12::00:00",
        "12:0000",    "120000",     "ab:cd:ef",   "12:0a:00",
        "12:00:0a",   "12:00:00Z",  "12:00:00.5", "12:00:00+06",
        "\x31\x32:00:0\xc3", /* non-ASCII byte in a digit slot */
    };
    size_t i;
    uint32_t seconds, out;
    char buf[16];
    size_t n;

    for (i = 0; i < sizeof valid / sizeof valid[0]; i++)
        expect_valid(valid[i].s, valid[i].seconds);
    for (i = 0; i < sizeof invalid / sizeof invalid[0]; i++)
        expect_invalid(invalid[i]);

    /* Embedded NUL is a non-digit, not a terminator: the
     * length, not the NUL, bounds the input. */
    {
        static const char with_nul[8] = {'1', '2', ':', '0',
                                         '0', ':', '0', '\0'};
        seconds = SENTINEL;
        CHECK(clock_hms_parse(with_nul, sizeof with_nul, &seconds) == -1);
        CHECK(seconds == SENTINEL);
    }

    /* NULL combos refused, outputs untouched. */
    seconds = SENTINEL;
    CHECK(clock_hms_parse(NULL, CLOCK_HMS_LEN, &seconds) == -1);
    CHECK(seconds == SENTINEL);
    CHECK(clock_hms_parse("12:00:00", CLOCK_HMS_LEN, NULL) == -1);
    n = 555u;
    CHECK(clock_hms_format(0u, NULL, sizeof buf, &n) == -1 && n == 555u);
    CHECK(clock_hms_format(0u, buf, sizeof buf, NULL) == -1);
    memset(buf, 'X', sizeof buf);
    CHECK(clock_hms_format(CLOCK_SECONDS_PER_DAY, buf, sizeof buf,
                           &n) == -1);
    CHECK(n == 555u && buf[0] == 'X');
    CHECK(clock_hms_format(UINT32_MAX, buf, sizeof buf, &n) == -1);
    CHECK(n == 555u && buf[0] == 'X');

    /* Wrap-add: forward, backward, whole days, extremes. */
    out = SENTINEL;
    CHECK(clock_hms_add(86399u, 1, &out) == 1 && out == 0u);
    CHECK(clock_hms_add(0u, -1, &out) == 1 && out == 86399u);
    CHECK(clock_hms_add(43200u, 86400, &out) == 1 && out == 43200u);
    CHECK(clock_hms_add(43200u, -86400, &out) == 1 && out == 43200u);
    CHECK(clock_hms_add(0u, 0, &out) == 1 && out == 0u);
    /* INT32_MAX mod 86400 = 2147483647 - 24855*86400 = 11647. */
    CHECK(clock_hms_add(0u, INT32_MAX, &out) == 1 && out == 11647u);
    /* INT32_MIN mod 86400 (Euclidean) = 86400 - 11648 = 74752. */
    CHECK(clock_hms_add(0u, INT32_MIN, &out) == 1 && out == 74752u);
    out = SENTINEL;
    CHECK(clock_hms_add(CLOCK_SECONDS_PER_DAY, 1, &out) == -1);
    CHECK(out == SENTINEL);
    CHECK(clock_hms_add(0u, 1, NULL) == -1);

    /* Full sweep: every second of the day formats to a
     * spelling that parses back to itself. */
    for (seconds = 0u; seconds < CLOCK_SECONDS_PER_DAY; seconds++) {
        uint32_t back = SENTINEL;
        n = 0u;
        CHECK(clock_hms_format(seconds, buf, sizeof buf, &n) == 1);
        CHECK(n == CLOCK_HMS_LEN);
        CHECK(clock_hms_parse(buf, n, &back) == 1);
        CHECK(back == seconds);
        if (failures > 20)
            break; /* do not flood the log on a broken build */
    }

    if (failures != 0) {
        printf("clock_hms_strict_ceng28: %d failure(s)\n", failures);
        return 1;
    }
    printf("clock_hms_strict_ceng28: all checks passed\n");
    return 0;
}
