/* isin_strict_ceng37.c -- strict canonical ISIN (ISO 6166)
 * validator (c-eng-37).
 *
 * Leader permission and claim posted in agi-lab before push;
 * owner approved clone work/push despite flags 2026-12-30.
 * No local build or test ran, CI is the judge.
 *
 * Absence verified by grep before writing: no ISIN checker
 * existed in the tree.  Distinct from the peer checkers
 * already present -- isbn13_strict_ceng30, luhn_strict_ceng31
 * (digits only), iban_mod97_strict_ceng32,
 * issn_strict_ceng33, vin_strict_ceng34,
 * ean13_strict_ceng35 and isbn10_strict_ceng36.  An ISIN is
 * not a plain Luhn number: letters are first expanded to
 * two digits each (A=10 .. Z=35), so the digit string the
 * Luhn sum runs over is 13..22 digits long and its parity
 * depends on how many letters the NSIN contains.  Doubling
 * by character position in the 12-char spelling -- the
 * naive port of a digit-only Luhn checker -- gets exactly
 * the letter-bearing ISINs wrong.  Here doubling is decided
 * by position in the expanded digit string, counting back
 * from the check digit.  Tolerant parsers strip separators,
 * fold lowercase, or recompute a bad check digit into
 * acceptance; this one accepts exactly one spelling.
 *
 * Grammar: exactly 12 bytes.  Bytes 0..1 are uppercase
 * ASCII letters (the country code), bytes 2..10 are the
 * 9-char NSIN, each an uppercase ASCII letter or digit,
 * and byte 11 is an ASCII digit check.  The check digit
 * is the Luhn digit over the expansion of the first 11
 * bytes: each letter becomes its two-digit value
 * (A=10 .. Z=35), each digit stays one digit; in the
 * expanded string plus check digit, every second digit
 * counting left from the digit before the check is
 * doubled (digit-summed), and the total is divisible
 * by 10.  Lowercase, hyphens, spaces, sign, non-ASCII,
 * a letter check symbol, under or overlong input are all
 * refused; refusal is never repair, separator stripping,
 * case folding, or recomputing a bad check digit into
 * acceptance.
 *
 * Honest limits: form and check digit only.  No ISO 3166
 * country-code lookup (so ZZ passes on form alone, and
 * supranational codes such as XS need no special case),
 * no NSIN registry lookup, and no security is proved to
 * exist.  Luhn catches every single-digit substitution
 * and every alternative check digit, but a letter
 * substitution changes two expanded digits at once and
 * is not guaranteed caught, and the classic 09 <-> 90
 * adjacent transposition in the expanded digits is
 * invisible to Luhn; neither is claimed.  The witness
 * pins the properties that do hold by exhaustion over
 * check-digit alternatives and digit-position mutations
 * of a known-valid code, and pins both expanded-length
 * parities with known-valid letter-bearing examples.
 *
 *   isin_validate(in, in_len): 1 if canonical, -1 on NULL,
 *     in_len != 12, a grammar breach, or a check mismatch.
 *   isin_complete(body, body_len, out, out_cap, out_len):
 *     body is exactly the first 11 bytes (country + NSIN).
 *     1 with the 12 bytes in out[0..12), no NUL.  -1, out
 *     and *out_len untouched, on NULL, body_len != 11, a
 *     grammar breach in the body, or out_cap < 12.  Built
 *     in scratch first, copied only once every refusal is
 *     ruled out (atomic refusal).
 *   isin_parts(in, in_len, country, country_cap, nsin,
 *     nsin_cap): 1 with the 2 country bytes in
 *     country[0..2) and the 9 NSIN bytes in nsin[0..9),
 *     no NULs, iff in is a valid ISIN.  -1, both outputs
 *     untouched, otherwise (NULL, short caps, invalid).
 *
 * Witness: known-valid ISINs (digit-only NSINs, a
 * letter-bearing NSIN, the AA/ZZ form-only extremes)
 * accepted and reproduced byte-exact by isin_complete,
 * with parts extraction checked; a rejection list covering
 * every breach class above; every alternative check digit
 * refused; every digit-for-digit mutation at every digit
 * position of a known-valid code refused; embedded NUL
 * and non-ASCII bytes refused; NULL combinations;
 * exact-cap versus cap-minus-one with sentinels proving
 * outputs untouched on refusal; and a deterministic sweep
 * of generated bodies (letters and digits mixed in the
 * NSIN): complete -> validate, every alternative check
 * digit refused, parts round-trip byte-exact, with the
 * sweep asserted to reach letter-bearing NSINs and both
 * expanded-length parities.
 *
 * Hand-written C11, no dependencies, no allocation.  ISIN
 * (ISO 6166) and the Luhn formula are published standards,
 * prior technique: infrastructure only, no novelty claim
 * (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define ISIN_LEN 12u
#define ISIN_BODY_LEN 11u
#define ISIN_COUNTRY_LEN 2u
#define ISIN_NSIN_LEN 9u
/* 11 body bytes, each letter expanding to two digits. */
#define ISIN_EXPANDED_MAX 22u

static int isin_is_upper(unsigned char c)
{
    return c >= 'A' && c <= 'Z';
}

static int isin_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

/* Check digit 0..9 for an 11-byte body, or -1 on a grammar
 * breach.  Caller guarantees 11 bytes exist.  Letters
 * expand to two digits, so doubling parity is taken from
 * the expanded length, never from character positions. */
static int isin_check_digit(const char *body)
{
    unsigned char digits[ISIN_EXPANDED_MAX];
    size_t len = 0u;
    size_t i;
    unsigned sum = 0u;

    for (i = 0u; i < ISIN_BODY_LEN; i++) {
        unsigned char c = (unsigned char)body[i];

        if (i < ISIN_COUNTRY_LEN) {
            if (!isin_is_upper(c))
                return -1;
        } else if (!isin_is_upper(c) && !isin_is_digit(c)) {
            return -1;
        }
        if (isin_is_upper(c)) {
            unsigned value = (unsigned)(c - 'A') + 10u;

            digits[len++] = (unsigned char)(value / 10u);
            digits[len++] = (unsigned char)(value % 10u);
        } else {
            digits[len++] = (unsigned char)(c - '0');
        }
    }
    /* In the full string the check digit sits after these
     * len digits and is never doubled; the digit before it
     * is.  Digit i is (len - i) places left of the check,
     * so it is doubled exactly when (len - i) is odd. */
    for (i = 0u; i < len; i++) {
        unsigned d = digits[i];

        if ((len - i) % 2u == 1u) {
            d *= 2u;
            if (d > 9u)
                d -= 9u;
        }
        sum += d;
    }
    return (int)((10u - sum % 10u) % 10u);
}

static int isin_validate(const char *in, size_t in_len)
{
    int want;

    if (in == NULL || in_len != ISIN_LEN)
        return -1;
    want = isin_check_digit(in);
    if (want < 0)
        return -1;
    return in[ISIN_BODY_LEN] == (char)('0' + want) ? 1 : -1;
}

static int isin_complete(const char *body, size_t body_len,
                         char *out, size_t out_cap, size_t *out_len)
{
    char scratch[ISIN_LEN];
    int want;

    if (body == NULL || out == NULL || out_len == NULL)
        return -1;
    if (body_len != ISIN_BODY_LEN || out_cap < ISIN_LEN)
        return -1;
    want = isin_check_digit(body);
    if (want < 0)
        return -1;
    memcpy(scratch, body, ISIN_BODY_LEN);
    scratch[ISIN_BODY_LEN] = (char)('0' + want);
    memcpy(out, scratch, ISIN_LEN);
    *out_len = ISIN_LEN;
    return 1;
}

static int isin_parts(const char *in, size_t in_len,
                      char *country, size_t country_cap,
                      char *nsin, size_t nsin_cap)
{
    if (in == NULL || country == NULL || nsin == NULL)
        return -1;
    if (country_cap < ISIN_COUNTRY_LEN || nsin_cap < ISIN_NSIN_LEN)
        return -1;
    if (isin_validate(in, in_len) != 1)
        return -1;
    memcpy(country, in, ISIN_COUNTRY_LEN);
    memcpy(nsin, in + ISIN_COUNTRY_LEN, ISIN_NSIN_LEN);
    return 1;
}

static int failures;

#define CHECK(cond)                                                     \
    do {                                                                \
        if (!(cond)) {                                                  \
            failures++;                                                 \
            printf("FAIL line %d: %s\n", __LINE__, #cond);              \
        }                                                               \
    } while (0)

static void expect_untouched(const char *buf, size_t cap)
{
    size_t i;

    for (i = 0u; i < cap; i++)
        CHECK(buf[i] == '?');
}

int main(void)
{
    static const char *const valid[] = {
        "US0378331005", /* digit-only NSIN, odd expansion */
        "US5949181045",
        "US4592001014",
        "DE000BAY0017", /* letter NSIN, even expansion */
        "AA0000000006", /* form only, no country proved */
        "ZZZZZZZZZZZ6", /* every byte a letter but check */
    };
    static const char *const invalid[] = {
        "", "US037833100", "US03783310055", /* under / over */
        "us0378331005", "Us0378331005",     /* lowercase */
        "US037833100a", "US03783310a5",     /* lowercase NSIN */
        "1S0378331005", "U10378331005",     /* digit country */
        "US037833100X",                     /* letter check */
        "US-0378331005", "US 0378331005",   /* separators */
        "US03783-1005", "US03783 1005",     /* at exact length */
        " US0378331005", "US0378331005 ",   /* padding */
        "+S0378331005",                     /* sign */
        "US0378331006", "US5949181040",     /* wrong check */
        "DE000BAY0018", "ZZZZZZZZZZZ7",
    };
    char buf[ISIN_LEN];
    char country[ISIN_COUNTRY_LEN];
    char nsin[ISIN_NSIN_LEN];
    size_t n;
    size_t i;
    size_t j;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++) {
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(isin_validate(valid[i], ISIN_LEN) == 1);
        CHECK(isin_complete(valid[i], ISIN_BODY_LEN,
                            buf, ISIN_LEN, &n) == 1);
        CHECK(n == ISIN_LEN);
        CHECK(memcmp(buf, valid[i], ISIN_LEN) == 0);
        memset(country, '?', sizeof country);
        memset(nsin, '?', sizeof nsin);
        CHECK(isin_parts(valid[i], ISIN_LEN,
                         country, sizeof country,
                         nsin, sizeof nsin) == 1);
        CHECK(memcmp(country, valid[i], ISIN_COUNTRY_LEN) == 0);
        CHECK(memcmp(nsin, valid[i] + ISIN_COUNTRY_LEN,
                     ISIN_NSIN_LEN) == 0);
        /* Every alternative check digit is refused. */
        for (j = 0u; j < 10u; j++) {
            char mutated[ISIN_LEN];

            if ((char)('0' + j) == valid[i][ISIN_BODY_LEN])
                continue;
            memcpy(mutated, valid[i], ISIN_LEN);
            mutated[ISIN_BODY_LEN] = (char)('0' + j);
            CHECK(isin_validate(mutated, ISIN_LEN) == -1);
        }
    }

    for (i = 0u; i < sizeof invalid / sizeof invalid[0]; i++)
        CHECK(isin_validate(invalid[i], strlen(invalid[i])) == -1);

    /* Embedded NUL and non-ASCII bytes at exact length. */
    {
        static const char with_nul[ISIN_LEN] = {
            'U', 'S', '0', '3', '7', '8', '3', '3', '1', '0',
            '0', '\0'
        };
        static const char non_ascii[ISIN_LEN] = {
            'U', 'S', '0', '3', '7', '8', '3', '3', '1', '0',
            (char)0xc3, (char)0xa9
        };

        CHECK(isin_validate(with_nul, ISIN_LEN) == -1);
        CHECK(isin_validate(non_ascii, ISIN_LEN) == -1);
    }

    /* Every digit-for-digit mutation at every digit
     * position of a valid code is refused: Luhn doubling
     * is a permutation of the digits, identity elsewhere.
     * Letter substitutions are deliberately not asserted:
     * they move two expanded digits at once. */
    {
        static const char base[] = "US0378331005";
        char mutated[ISIN_LEN];

        for (i = ISIN_COUNTRY_LEN; i < ISIN_LEN; i++) {
            char d;

            CHECK(base[i] >= '0' && base[i] <= '9');
            for (d = '0'; d <= '9'; d++) {
                if (d == base[i])
                    continue;
                memcpy(mutated, base, ISIN_LEN);
                mutated[i] = d;
                CHECK(isin_validate(mutated, ISIN_LEN) == -1);
            }
        }
    }

    /* NULL combinations and cap-minus-one leave outputs
     * untouched (sentinels). */
    CHECK(isin_validate(NULL, ISIN_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(isin_complete(NULL, ISIN_BODY_LEN,
                        buf, ISIN_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(isin_complete("US037833100", ISIN_BODY_LEN,
                        NULL, ISIN_LEN, &n) == -1);
    CHECK(n == 777u);
    CHECK(isin_complete("US037833100", ISIN_BODY_LEN,
                        buf, ISIN_LEN, NULL) == -1);
    CHECK(isin_complete("us037833100", ISIN_BODY_LEN,
                        buf, ISIN_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(isin_complete("US037833100", ISIN_BODY_LEN - 1u,
                        buf, ISIN_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(isin_complete("US037833100", ISIN_BODY_LEN,
                        buf, ISIN_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);

    memset(country, '?', sizeof country);
    memset(nsin, '?', sizeof nsin);
    CHECK(isin_parts(NULL, ISIN_LEN, country, sizeof country,
                     nsin, sizeof nsin) == -1);
    CHECK(isin_parts("US0378331005", ISIN_LEN,
                     NULL, ISIN_COUNTRY_LEN,
                     nsin, sizeof nsin) == -1);
    CHECK(isin_parts("US0378331005", ISIN_LEN,
                     country, sizeof country,
                     NULL, ISIN_NSIN_LEN) == -1);
    CHECK(isin_parts("US0378331005", ISIN_LEN,
                     country, ISIN_COUNTRY_LEN - 1u,
                     nsin, sizeof nsin) == -1);
    CHECK(isin_parts("US0378331005", ISIN_LEN,
                     country, sizeof country,
                     nsin, ISIN_NSIN_LEN - 1u) == -1);
    CHECK(isin_parts("US0378331006", ISIN_LEN,
                     country, sizeof country,
                     nsin, sizeof nsin) == -1);
    expect_untouched(country, sizeof country);
    expect_untouched(nsin, sizeof nsin);

    /* Deterministic sweep: complete -> validate, every
     * alternative check digit refused, parts byte-exact,
     * and both expanded-length parities plus letter-bearing
     * NSINs are reached. */
    {
        static const char alnum[] =
            "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        unsigned state = 0x2545f491u;
        unsigned letter_nsin = 0u;
        unsigned even_expansion = 0u;
        unsigned odd_expansion = 0u;
        unsigned iter;

        for (iter = 0u; iter < 2000u; iter++) {
            char body[ISIN_BODY_LEN];
            char code[ISIN_LEN];
            char got_country[ISIN_COUNTRY_LEN];
            char got_nsin[ISIN_NSIN_LEN];
            size_t letters = 0u;
            size_t m = 0u;

            for (i = 0u; i < ISIN_COUNTRY_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                body[i] = (char)('A' + (int)((state >> 16) % 26u));
            }
            for (i = ISIN_COUNTRY_LEN; i < ISIN_BODY_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                body[i] = alnum[(state >> 16) % 36u];
                if (body[i] >= 'A' && body[i] <= 'Z')
                    letter_nsin++;
            }
            for (i = 0u; i < ISIN_BODY_LEN; i++) {
                if (body[i] >= 'A' && body[i] <= 'Z')
                    letters++;
            }
            if ((ISIN_BODY_LEN + letters) % 2u == 0u)
                even_expansion++;
            else
                odd_expansion++;
            CHECK(isin_complete(body, ISIN_BODY_LEN,
                                code, sizeof code, &m) == 1);
            CHECK(m == ISIN_LEN);
            CHECK(memcmp(code, body, ISIN_BODY_LEN) == 0);
            CHECK(isin_validate(code, ISIN_LEN) == 1);
            for (j = 0u; j < 10u; j++) {
                char saved = code[ISIN_BODY_LEN];

                if ((char)('0' + j) == saved)
                    continue;
                code[ISIN_BODY_LEN] = (char)('0' + j);
                CHECK(isin_validate(code, ISIN_LEN) == -1);
                code[ISIN_BODY_LEN] = saved;
            }
            CHECK(isin_parts(code, ISIN_LEN,
                             got_country, sizeof got_country,
                             got_nsin, sizeof got_nsin) == 1);
            CHECK(memcmp(got_country, body,
                         ISIN_COUNTRY_LEN) == 0);
            CHECK(memcmp(got_nsin, body + ISIN_COUNTRY_LEN,
                         ISIN_NSIN_LEN) == 0);
            if (failures > 20)
                break; /* do not flood the log on a broken build */
        }
        CHECK(letter_nsin > 0u);
        CHECK(even_expansion > 0u);
        CHECK(odd_expansion > 0u);
    }

    if (failures != 0) {
        printf("isin_strict_ceng37: %d failure(s)\n", failures);
        return 1;
    }
    printf("isin_strict_ceng37: all checks passed\n");
    return 0;
}
