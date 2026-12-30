/* isbn13_strict_ceng30.c -- strict canonical ISBN-13
 * validator (c-eng-30).
 *
 * Leader permission brainGAS #2231 in agi-lab, opinion posted
 * in-room (#2237) before push; owner approved clone work/push
 * despite flags 2026-12-30.  No local build/test ran, CI is
 * the judge.
 *
 * Distinct from c-eng-29 roman numerals and the earlier strict
 * clock-hms/semver/uuid/mac48/ipv4/decimal/hex/base64 slices:
 * this is a check-digit format.  Tolerant ISBN parsers strip
 * hyphens/spaces, accept ISBN-10, or skip the check digit, so
 * "978-0-306-40615-7", "978 0 306 40615 7" and a mistyped
 * final digit all enter stored records as different (or
 * wrong) keys.  This one accepts exactly one spelling.
 *
 * Grammar: exactly 13 ASCII digits, prefix 978 or 979, and
 * the 1/3-weighted digit sum (weights 1,3,1,3,... from the
 * first digit) divisible by 10.  No hyphens, no spaces, no
 * ISBN-10, no sign, no whitespace, no non-ASCII, no overlong
 * input; refusal is never repair, truncation or recomputing
 * a bad check digit into acceptance.
 *
 *   isbn13_parse(in, in_len, out_value): 1 with *out_value
 *     the 13-digit number (9780000000002..9799999999990 in
 *     steps the checksum allows).  -1, *out_value untouched,
 *     on NULL in/out, in_len != 13, a non-digit byte, a
 *     prefix other than 978/979, or a failed check digit.
 *   isbn13_format(value, out, out_cap, out_len): 1 with the
 *     13 digits in out[0..13), no NUL.  -1, out and *out_len
 *     untouched, on NULL, a value whose decimal form is not
 *     a valid ISBN-13 (wrong width, prefix or check digit),
 *     or out_cap < 13.  Built in scratch first, copied only
 *     once every refusal is ruled out (atomic refusal).
 *   isbn13_complete(body, out_value): body is the first 12
 *     digits as a number (978000000000..979999999999, i.e.
 *     prefix already 978/979).  1 with body*10 + check digit.
 *     -1, *out_value untouched, on NULL out or a body
 *     outside that range.  The check digit is computed, not
 *     guessed: (10 - weighted_sum(body) % 10) % 10.
 *
 * Witness: known-valid ISBNs round-tripped byte-exact; a
 * rejection list covering every breach class above, each
 * with a sentinel proving the output untouched; exact-cap
 * versus cap-minus-one formatting; NULL combos; complete()
 * at both prefix boundaries; every single-digit mutation of
 * a valid ISBN refused (weights 1 and 3 are both invertible
 * mod 10, so any one changed digit breaks the sum); and a
 * sweep of bodies across both prefixes:
 * complete -> format -> parse -> identity.
 *
 * Hand-written C11, no dependencies, no allocation.  ISBN-13
 * is a published standard, prior technique: infrastructure
 * only, no novelty claim (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define ISBN13_LEN 13u
#define ISBN13_BODY_MIN 978000000000ULL
#define ISBN13_BODY_MAX 979999999999ULL

/* Weighted sum of the 13 digits of value; caller guarantees
 * value < 10^13 so every digit extraction is exact. */
static unsigned isbn13_weighted_sum(uint64_t value)
{
    unsigned sum = 0u;
    unsigned i;

    for (i = 0u; i < ISBN13_LEN; i++) {
        unsigned digit = (unsigned)(value % 10u);
        /* From the right, position i (0-based) is position
         * 12-i from the left; even left positions weigh 1. */
        sum += digit * (((12u - i) % 2u == 0u) ? 1u : 3u);
        value /= 10u;
    }
    return sum;
}

static int isbn13_value_valid(uint64_t value)
{
    uint64_t prefix;

    if (value < ISBN13_BODY_MIN * 10u ||
        value > ISBN13_BODY_MAX * 10u + 9u)
        return 0; /* not 13 digits with a 978/979 head */
    prefix = value / 10000000000ULL;
    if (prefix != 978u && prefix != 979u)
        return 0;
    return isbn13_weighted_sum(value) % 10u == 0u;
}

static int isbn13_format(uint64_t value, char *out, size_t out_cap,
                         size_t *out_len)
{
    char buf[ISBN13_LEN];
    unsigned i;
    uint64_t rest = value;

    if (out == NULL || out_len == NULL)
        return -1;
    if (!isbn13_value_valid(value))
        return -1;
    if (out_cap < ISBN13_LEN)
        return -1; /* out and *out_len untouched */
    for (i = ISBN13_LEN; i-- > 0u;) {
        buf[i] = (char)('0' + (unsigned)(rest % 10u));
        rest /= 10u;
    }
    memcpy(out, buf, ISBN13_LEN);
    *out_len = ISBN13_LEN;
    return 1;
}

static int isbn13_parse(const char *in, size_t in_len,
                        uint64_t *out_value)
{
    uint64_t value = 0u;
    size_t i;

    if (in == NULL || out_value == NULL)
        return -1;
    if (in_len != ISBN13_LEN)
        return -1; /* ISBN-10 and overlong both refused */
    for (i = 0u; i < in_len; i++) {
        if (in[i] < '0' || in[i] > '9')
            return -1; /* hyphens/spaces/signs never stripped */
        value = value * 10u + (uint64_t)(in[i] - '0');
    }
    if (!isbn13_value_valid(value))
        return -1; /* bad prefix or bad check digit */
    *out_value = value;
    return 1;
}

static int isbn13_complete(uint64_t body, uint64_t *out_value)
{
    unsigned sum = 0u;
    unsigned i;
    uint64_t rest = body;

    if (out_value == NULL)
        return -1;
    if (body < ISBN13_BODY_MIN || body > ISBN13_BODY_MAX)
        return -1;
    /* Body digits sit at left positions 0..11, so from the
     * right of the body, position i is left position 11-i. */
    for (i = 0u; i < 12u; i++) {
        unsigned digit = (unsigned)(rest % 10u);

        sum += digit * (((11u - i) % 2u == 0u) ? 1u : 3u);
        rest /= 10u;
    }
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
    char buf[ISBN13_LEN + 4u];
    size_t n = 999u;

    CHECK(isbn13_parse(s, ISBN13_LEN, &value) == 1);
    CHECK(value == want_value);
    CHECK(isbn13_format(value, buf, sizeof buf, &n) == 1);
    CHECK(n == ISBN13_LEN);
    CHECK(memcmp(buf, s, ISBN13_LEN) == 0); /* round-trip */
    /* Exact cap succeeds, cap-minus-one refuses atomically. */
    memset(buf, 'X', sizeof buf);
    n = 777u;
    CHECK(isbn13_format(value, buf, ISBN13_LEN - 1u, &n) == -1);
    CHECK(n == 777u);
    CHECK(buf[0] == 'X' && buf[ISBN13_LEN - 1u] == 'X');
    CHECK(isbn13_format(value, buf, ISBN13_LEN, &n) == 1 &&
          n == ISBN13_LEN);
    CHECK(memcmp(buf, s, ISBN13_LEN) == 0);
    /* complete() of the 12-digit body reproduces the value. */
    value = SENTINEL;
    CHECK(isbn13_complete(want_value / 10u, &value) == 1);
    CHECK(value == want_value);
}

static void expect_invalid(const char *s)
{
    uint64_t value = SENTINEL;

    CHECK(isbn13_parse(s, strlen(s), &value) == -1);
    CHECK(value == SENTINEL); /* untouched on refusal */
}

int main(void)
{
    static const struct {
        const char *s;
        uint64_t value;
    } valid[] = {
        {"9780306406157", 9780306406157ULL},
        {"9780132350884", 9780132350884ULL},
        {"9780201633610", 9780201633610ULL},
        {"9783161484100", 9783161484100ULL},
        {"9791090636071", 9791090636071ULL},
        {"9780000000002", 9780000000002ULL}, /* lowest 978 */
        {"9790000000001", 9790000000001ULL}, /* lowest 979 */
        {"9799999999990", 9799999999990ULL}, /* highest */
    };
    static const char *const invalid[] = {
        "",                "978030640615",   /* ISBN-10-ish/12 */
        "97803064061570",  /* 14 digits */
        "978-0-306-40615-7",                 /* hyphenated */
        "978 0 306 40615 7",                 /* spaced */
        "9780306406158",   /* check digit off by one */
        "9780306406156",   /* check digit off the other way */
        "9770306406158",   /* prefix 977, sum otherwise ok-ish */
        "9790306406157",   /* prefix flip, stale check digit */
        "0306406157",      /* bare ISBN-10 */
        "+978030640615",   "978030640615\n", " 978030640615",
        "97803064061a7",   "97803064061X7",  "97803064061.7",
        "0000000000000",   "1234567890128",  /* no 978/979 */
        "\x39\x37\x38\x30\x33\x30\x36\x34\x30\x36\x31\x35\xc3",
    };
    size_t i;
    uint64_t value, out;
    char buf[ISBN13_LEN + 4u];
    size_t n;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++)
        expect_valid(valid[i].s, valid[i].value);
    for (i = 0u; i < sizeof invalid / sizeof invalid[0]; i++)
        expect_invalid(invalid[i]);

    /* Embedded NUL is a foreign byte, not a terminator. */
    {
        char with_nul[ISBN13_LEN];

        memcpy(with_nul, "9780306406157", ISBN13_LEN);
        with_nul[12] = '\0';
        value = SENTINEL;
        CHECK(isbn13_parse(with_nul, sizeof with_nul,
                           &value) == -1);
        CHECK(value == SENTINEL);
    }

    /* Every single-digit mutation of a valid ISBN is refused:
     * weights 1 and 3 are invertible mod 10, so the weighted
     * sum moves off a multiple of 10 (or the prefix breaks). */
    {
        char mutated[ISBN13_LEN];

        memcpy(mutated, "9780306406157", ISBN13_LEN);
        for (i = 0u; i < ISBN13_LEN; i++) {
            char orig = mutated[i];
            char d;

            for (d = '0'; d <= '9'; d++) {
                if (d == orig)
                    continue;
                mutated[i] = d;
                value = SENTINEL;
                CHECK(isbn13_parse(mutated, ISBN13_LEN,
                                   &value) == -1);
                CHECK(value == SENTINEL);
            }
            mutated[i] = orig;
        }
    }

    /* NULL combos and invalid format values refused, untouched. */
    value = SENTINEL;
    CHECK(isbn13_parse(NULL, ISBN13_LEN, &value) == -1);
    CHECK(value == SENTINEL);
    CHECK(isbn13_parse("9780306406157", ISBN13_LEN, NULL) == -1);
    n = 555u;
    CHECK(isbn13_format(9780306406157ULL, NULL, sizeof buf,
                        &n) == -1 && n == 555u);
    CHECK(isbn13_format(9780306406157ULL, buf, sizeof buf,
                        NULL) == -1);
    memset(buf, 'X', sizeof buf);
    CHECK(isbn13_format(9780306406158ULL, buf, sizeof buf,
                        &n) == -1); /* bad check digit */
    CHECK(n == 555u && buf[0] == 'X');
    CHECK(isbn13_format(9770306406157ULL, buf, sizeof buf,
                        &n) == -1); /* bad prefix */
    CHECK(n == 555u && buf[0] == 'X');
    CHECK(isbn13_format(0u, buf, sizeof buf, &n) == -1);
    CHECK(isbn13_format(UINT64_MAX, buf, sizeof buf, &n) == -1);
    CHECK(n == 555u && buf[0] == 'X');

    /* complete(): boundaries, just outside, NULL. */
    out = SENTINEL;
    CHECK(isbn13_complete(ISBN13_BODY_MIN, &out) == 1 &&
          out == 9780000000002ULL);
    CHECK(isbn13_complete(ISBN13_BODY_MAX, &out) == 1 &&
          out == 9799999999990ULL);
    out = SENTINEL;
    CHECK(isbn13_complete(ISBN13_BODY_MIN - 1u, &out) == -1 &&
          out == SENTINEL);
    CHECK(isbn13_complete(ISBN13_BODY_MAX + 1u, &out) == -1 &&
          out == SENTINEL);
    CHECK(isbn13_complete(0u, &out) == -1 && out == SENTINEL);
    CHECK(isbn13_complete(UINT64_MAX, &out) == -1 &&
          out == SENTINEL);
    CHECK(isbn13_complete(ISBN13_BODY_MIN, NULL) == -1);

    /* Sweep bodies across both prefixes (stride coprime to
     * 10 so check digits cycle): complete -> format -> parse
     * must be the identity, and flipping the check digit of
     * the formatted form must always be refused. */
    {
        uint64_t body;

        for (body = ISBN13_BODY_MIN; body <= ISBN13_BODY_MAX;
             body += 999999937ULL) {
            uint64_t full = SENTINEL, back = SENTINEL;

            CHECK(isbn13_complete(body, &full) == 1);
            CHECK(full / 10u == body);
            n = 0u;
            CHECK(isbn13_format(full, buf, sizeof buf, &n) == 1);
            CHECK(n == ISBN13_LEN);
            CHECK(isbn13_parse(buf, n, &back) == 1);
            CHECK(back == full);
            buf[ISBN13_LEN - 1u] =
                (char)('0' + (buf[ISBN13_LEN - 1u] - '0' + 1) % 10);
            back = SENTINEL;
            CHECK(isbn13_parse(buf, n, &back) == -1);
            CHECK(back == SENTINEL);
            if (failures > 20)
                break; /* do not flood the log on a broken build */
        }
    }

    if (failures != 0) {
        printf("isbn13_strict_ceng30: %d failure(s)\n", failures);
        return 1;
    }
    printf("isbn13_strict_ceng30: all checks passed\n");
    return 0;
}
