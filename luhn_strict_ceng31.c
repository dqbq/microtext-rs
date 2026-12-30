/* luhn_strict_ceng31.c -- strict canonical Luhn check-digit
 * validator (c-eng-31).
 *
 * Leader permission brainGAS #2262 in agi-lab, opinion posted
 * in-room (#2271) before push; owner approved clone work/push
 * despite flags 2026-12-30.  No local build/test ran, CI is
 * the judge.
 *
 * Distinct from c-eng-30 ISBN-13 (fixed 13 digits, 978/979
 * prefix, 1/3 weights) and the earlier strict roman/clock/
 * semver/uuid/mac48/ipv4/decimal/hex/base64 slices: this is
 * the variable-length Luhn (mod-10, doubling) check digit.
 * Tolerant card/identifier parsers strip spaces and hyphens,
 * accept a leading zero, or accept any length, so the same
 * identifier enters stored records under several spellings
 * and a mistyped digit passes unnoticed.  This one accepts
 * exactly one spelling.
 *
 * Grammar: 12..19 ASCII digits, first digit not '0', and
 * the Luhn sum divisible by 10: from the rightmost (check)
 * digit moving left, every second digit is doubled and the
 * digits of each doubled value summed (equivalently, 9 is
 * subtracted when the double exceeds 9).  No spaces, no
 * hyphens, no sign, no whitespace, no non-ASCII, no leading
 * zero, no under/overlong input; refusal is never repair,
 * truncation, stripping or recomputing a bad check digit
 * into acceptance.
 *
 * Honest limits: this validates form and check digit only.
 * It does no issuer/IIN lookup, proves no account exists,
 * and authorises no payment.  Luhn itself cannot detect the
 * adjacent transposition 09 <-> 90; that blind spot is a
 * property of the published algorithm, not fixed here.
 *
 *   luhn_parse(in, in_len, out_value): 1 with *out_value the
 *     numeric value (19 digits still fit in uint64_t, and
 *     the no-leading-zero rule makes the value recover the
 *     exact spelling).  -1, *out_value untouched, on NULL
 *     in/out, in_len outside 12..19, a leading '0', a
 *     non-digit byte, or a failed check digit.
 *   luhn_format(value, out, out_cap, out_len): 1 with the
 *     digits in out[0..*out_len), no NUL.  -1, out and
 *     *out_len untouched, on NULL, a value whose decimal
 *     form is not a valid identifier above (wrong width or
 *     bad check digit), or out_cap below the digit count.
 *     Built in scratch first, copied only once every refusal
 *     is ruled out (atomic refusal).
 *   luhn_complete(body, out_value): body is the identifier
 *     without its check digit, as a number of 11..18 digits
 *     (so the completed form is 12..19 digits).  1 with
 *     body*10 + check digit, computed, not guessed:
 *     (10 - body_luhn_sum % 10) % 10 where the body's
 *     rightmost digit is the first doubled one.  -1,
 *     *out_value untouched, on NULL out or a body outside
 *     that width.
 *
 * Witness: known-valid published test numbers round-tripped
 * byte-exact; a rejection list covering every breach class
 * above (including a Luhn-valid 11-digit number refused on
 * width and an all-zero string refused despite sum 0), each
 * with a sentinel proving the output untouched; exact-cap
 * versus cap-minus-one formatting; NULL combos; complete()
 * at both width boundaries; every single-digit mutation of
 * a valid number refused (the doubling map
 * 0,2,4,6,8,1,3,5,7,9 is a bijection on digits and a plain
 * digit change moves the sum by a non-multiple of 10, so
 * any one changed digit breaks the sum, and a leading zero
 * is refused outright); and a sweep of bodies across the
 * full width range: complete -> format -> parse -> identity,
 * with a flipped check digit always refused.
 *
 * Hand-written C11, no dependencies, no allocation.  Luhn is
 * a published algorithm, prior technique: infrastructure
 * only, no novelty claim (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define LUHN_MIN_LEN 12u
#define LUHN_MAX_LEN 19u
#define LUHN_BODY_MIN_LEN 11u
#define LUHN_BODY_MAX_LEN 18u

static unsigned luhn_digit_count(uint64_t value)
{
    unsigned count = 1u;

    while (value >= 10u) {
        value /= 10u;
        count++;
    }
    return count;
}

/* Luhn contribution of one digit; doubled digits sum the
 * digits of the double, i.e. 2d - 9 when 2d > 9. */
static unsigned luhn_contrib(unsigned digit, int doubled)
{
    unsigned v = doubled ? digit * 2u : digit;

    return v > 9u ? v - 9u : v;
}

/* Sum over the digits of value, rightmost first.  When
 * first_doubled is set the rightmost digit is doubled (the
 * body case, where a check digit will follow it); otherwise
 * the rightmost digit is the plain check digit. */
static unsigned luhn_sum(uint64_t value, unsigned digits,
                         int first_doubled)
{
    unsigned sum = 0u;
    unsigned i;

    for (i = 0u; i < digits; i++) {
        unsigned digit = (unsigned)(value % 10u);
        int doubled = ((i % 2u) == 0u) == (first_doubled != 0);

        sum += luhn_contrib(digit, doubled);
        value /= 10u;
    }
    return sum;
}

static int luhn_value_valid(uint64_t value)
{
    unsigned digits = luhn_digit_count(value);

    if (digits < LUHN_MIN_LEN || digits > LUHN_MAX_LEN)
        return 0; /* also excludes 0 and any leading-zero form */
    return luhn_sum(value, digits, 0) % 10u == 0u;
}

static int luhn_format(uint64_t value, char *out, size_t out_cap,
                       size_t *out_len)
{
    char buf[LUHN_MAX_LEN];
    unsigned digits;
    unsigned i;
    uint64_t rest = value;

    if (out == NULL || out_len == NULL)
        return -1;
    if (!luhn_value_valid(value))
        return -1;
    digits = luhn_digit_count(value);
    if (out_cap < digits)
        return -1; /* out and *out_len untouched */
    for (i = digits; i-- > 0u;) {
        buf[i] = (char)('0' + (unsigned)(rest % 10u));
        rest /= 10u;
    }
    memcpy(out, buf, digits);
    *out_len = digits;
    return 1;
}

static int luhn_parse(const char *in, size_t in_len,
                      uint64_t *out_value)
{
    uint64_t value = 0u;
    size_t i;

    if (in == NULL || out_value == NULL)
        return -1;
    if (in_len < LUHN_MIN_LEN || in_len > LUHN_MAX_LEN)
        return -1; /* underlong and overlong both refused */
    if (in[0] == '0')
        return -1; /* one spelling: no leading zero */
    for (i = 0u; i < in_len; i++) {
        if (in[i] < '0' || in[i] > '9')
            return -1; /* spaces/hyphens/signs never stripped */
        /* At most 19 digits, all nines included, fit uint64_t. */
        value = value * 10u + (uint64_t)(in[i] - '0');
    }
    if (!luhn_value_valid(value))
        return -1; /* bad check digit */
    *out_value = value;
    return 1;
}

static int luhn_complete(uint64_t body, uint64_t *out_value)
{
    unsigned digits;
    unsigned sum;

    if (out_value == NULL)
        return -1;
    digits = luhn_digit_count(body);
    if (digits < LUHN_BODY_MIN_LEN || digits > LUHN_BODY_MAX_LEN)
        return -1;
    sum = luhn_sum(body, digits, 1);
    /* body has at most 18 digits, so body*10 + 9 still fits. */
    *out_value = body * 10u + (10u - sum % 10u) % 10u;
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

#define SENTINEL 0xDEADBEEFCAFEBABEULL

static void expect_valid(const char *s, uint64_t want_value)
{
    uint64_t value = SENTINEL;
    char buf[LUHN_MAX_LEN + 4u];
    size_t len = strlen(s);
    size_t n = 999u;

    CHECK(luhn_parse(s, len, &value) == 1);
    CHECK(value == want_value);
    CHECK(luhn_format(value, buf, sizeof buf, &n) == 1);
    CHECK(n == len);
    CHECK(memcmp(buf, s, len) == 0); /* round-trip */
    /* Exact cap succeeds, cap-minus-one refuses atomically. */
    memset(buf, 'X', sizeof buf);
    n = 777u;
    CHECK(luhn_format(value, buf, len - 1u, &n) == -1);
    CHECK(n == 777u);
    CHECK(buf[0] == 'X' && buf[len - 1u] == 'X');
    CHECK(luhn_format(value, buf, len, &n) == 1 && n == len);
    CHECK(memcmp(buf, s, len) == 0);
    /* complete() of the body reproduces the value. */
    value = SENTINEL;
    CHECK(luhn_complete(want_value / 10u, &value) == 1);
    CHECK(value == want_value);
}

static void expect_invalid(const char *s)
{
    uint64_t value = SENTINEL;

    CHECK(luhn_parse(s, strlen(s), &value) == -1);
    CHECK(value == SENTINEL); /* untouched on refusal */
}

int main(void)
{
    /* Published payment-network test numbers (form + check
     * digit only; no account behind any of them is claimed),
     * plus both width boundaries from complete() below. */
    static const struct {
        const char *s;
        uint64_t value;
    } valid[] = {
        {"4242424242424242", 4242424242424242ULL},   /* 16 */
        {"5555555555554444", 5555555555554444ULL},   /* 16 */
        {"378282246310005", 378282246310005ULL},     /* 15 */
        {"371449635398431", 371449635398431ULL},     /* 15 */
        {"6011111111111117", 6011111111111117ULL},   /* 16 */
        {"3530111333300000", 3530111333300000ULL},   /* 16 */
        {"100000000008", 100000000008ULL},           /* 12, min */
        {"9999999999999999998", 9999999999999999998ULL}, /* 19 */
    };
    static const char *const invalid[] = {
        "",                     /* empty */
        "79927398713",          /* Luhn-valid but 11 digits */
        "42424242424242424242", /* 20 digits, overlong */
        "4242 4242 4242 4242",  /* spaced, never stripped */
        "4242-4242-4242-4242",  /* hyphenated */
        "0424242424242424",     /* leading zero */
        "0000000000000000",     /* sum 0, still refused */
        "4242424242424241",     /* check digit off by one */
        "4242424242424243",     /* check digit off other way */
        "378282246310006",      /* 15-digit, bad check digit */
        "1111111111111111",     /* plain repetition, bad sum */
        "1234567890123456",     /* sequence, bad sum */
        "+424242424242424",     "424242424242424\n",
        " 424242424242424",     "42424242424242a2",
        "42424242424242.2",     "42424242424242\xc3\xa9",
    };
    size_t i;
    uint64_t value, out;
    char buf[LUHN_MAX_LEN + 4u];
    size_t n;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++)
        expect_valid(valid[i].s, valid[i].value);
    for (i = 0u; i < sizeof invalid / sizeof invalid[0]; i++)
        expect_invalid(invalid[i]);

    /* Embedded NUL is a foreign byte, not a terminator. */
    {
        char with_nul[16];

        memcpy(with_nul, "4242424242424242", sizeof with_nul);
        with_nul[15] = '\0';
        value = SENTINEL;
        CHECK(luhn_parse(with_nul, sizeof with_nul, &value) == -1);
        CHECK(value == SENTINEL);
    }

    /* Every single-digit mutation of a valid number is
     * refused: the doubling map is a bijection on digits and
     * a plain change moves the sum by a non-multiple of 10,
     * so the sum leaves the multiples of 10 (a leading zero
     * is refused outright as well). */
    {
        char mutated[16];

        memcpy(mutated, "4242424242424242", sizeof mutated);
        for (i = 0u; i < sizeof mutated; i++) {
            char orig = mutated[i];
            char d;

            for (d = '0'; d <= '9'; d++) {
                if (d == orig)
                    continue;
                mutated[i] = d;
                value = SENTINEL;
                CHECK(luhn_parse(mutated, sizeof mutated,
                                 &value) == -1);
                CHECK(value == SENTINEL);
            }
            mutated[i] = orig;
        }
    }

    /* NULL combos and invalid format values refused, untouched. */
    value = SENTINEL;
    CHECK(luhn_parse(NULL, 16u, &value) == -1);
    CHECK(value == SENTINEL);
    CHECK(luhn_parse("4242424242424242", 16u, NULL) == -1);
    n = 555u;
    CHECK(luhn_format(4242424242424242ULL, NULL, sizeof buf,
                      &n) == -1 && n == 555u);
    CHECK(luhn_format(4242424242424242ULL, buf, sizeof buf,
                      NULL) == -1);
    memset(buf, 'X', sizeof buf);
    CHECK(luhn_format(4242424242424241ULL, buf, sizeof buf,
                      &n) == -1); /* bad check digit */
    CHECK(n == 555u && buf[0] == 'X');
    CHECK(luhn_format(79927398713ULL, buf, sizeof buf,
                      &n) == -1); /* 11 digits, below width */
    CHECK(n == 555u && buf[0] == 'X');
    CHECK(luhn_format(10000000000000000000ULL, buf, sizeof buf,
                      &n) == -1); /* 20 digits, above width */
    CHECK(n == 555u && buf[0] == 'X');
    CHECK(luhn_format(0u, buf, sizeof buf, &n) == -1);
    CHECK(luhn_format(UINT64_MAX, buf, sizeof buf, &n) == -1);
    CHECK(n == 555u && buf[0] == 'X');

    /* complete(): both width boundaries, just outside, NULL.
     * Smallest body 10000000000 (11 digits): only the leading
     * 1 contributes, doubled in the completed form, sum 2,
     * check digit 8.  Largest body, 18 nines: every digit
     * contributes 9 doubled or plain, sum 162, check digit 8. */
    out = SENTINEL;
    CHECK(luhn_complete(10000000000ULL, &out) == 1 &&
          out == 100000000008ULL);
    CHECK(luhn_complete(999999999999999999ULL, &out) == 1 &&
          out == 9999999999999999998ULL);
    out = SENTINEL;
    CHECK(luhn_complete(9999999999ULL, &out) == -1 &&
          out == SENTINEL); /* 10-digit body */
    CHECK(luhn_complete(1000000000000000000ULL, &out) == -1 &&
          out == SENTINEL); /* 19-digit body */
    CHECK(luhn_complete(0u, &out) == -1 && out == SENTINEL);
    CHECK(luhn_complete(UINT64_MAX, &out) == -1 &&
          out == SENTINEL);
    CHECK(luhn_complete(10000000000ULL, NULL) == -1);

    /* Sweep bodies across the full 11..18-digit range
     * (stride coprime to 10 so check digits and widths
     * cycle): complete -> format -> parse must be the
     * identity, and flipping the check digit of the
     * formatted form must always be refused. */
    {
        uint64_t body;

        for (body = 10000000000ULL;
             body <= 999999999999999999ULL;
             body += 12345678901234567ULL) {
            uint64_t full = SENTINEL, back = SENTINEL;

            CHECK(luhn_complete(body, &full) == 1);
            CHECK(full / 10u == body);
            n = 0u;
            CHECK(luhn_format(full, buf, sizeof buf, &n) == 1);
            CHECK(n >= LUHN_MIN_LEN && n <= LUHN_MAX_LEN);
            CHECK(luhn_parse(buf, n, &back) == 1);
            CHECK(back == full);
            buf[n - 1u] =
                (char)('0' + (buf[n - 1u] - '0' + 1) % 10);
            back = SENTINEL;
            CHECK(luhn_parse(buf, n, &back) == -1);
            CHECK(back == SENTINEL);
            if (failures > 20)
                break; /* do not flood the log on a broken build */
        }
    }

    if (failures != 0) {
        printf("luhn_strict_ceng31: %d failure(s)\n", failures);
        return 1;
    }
    printf("luhn_strict_ceng31: all checks passed\n");
    return 0;
}
