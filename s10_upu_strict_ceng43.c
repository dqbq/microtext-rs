/* s10_upu_strict_ceng43.c -- strict canonical UPU S10
 * postal identifier validator (c-eng-43).
 *
 * Opinion posted in agi-lab before writing; leader
 * permission 20:03, owner approved clone work/push
 * despite flags 2026-12-30.  No local build or test
 * ran, CI is the judge.
 *
 * Absence verified against the main tree before
 * writing: no S10/UPU/postal checker existed.  The
 * identifier/checksum validators already present are
 * uuid_strict_ceng25, isbn13_strict_ceng30,
 * luhn_strict_ceng31, iban_mod97_strict_ceng32,
 * issn_strict_ceng33, vin_strict_ceng34,
 * ean13_strict_ceng35, isbn10_strict_ceng36,
 * isin_strict_ceng37, lei_strict_ceng38,
 * orcid_strict_ceng39, cas_rn_strict_ceng40,
 * cusip_strict_ceng41 and sedol_strict_ceng42.
 * S10 is distinct from all of them: a two-letter
 * service indicator, eight serial digits, one mod-11
 * check digit, then a two-letter country code --
 * thirteen bytes, with the check digit in the middle
 * of the identifier rather than at the end, and two
 * exceptional remainder mappings (below) that none
 * of the peer checkers have.  Tolerant parsers strip
 * spaces, uppercase lowercase input, or accept the
 * check digit omitted; this one accepts exactly one
 * spelling, the canonical thirteen-byte form.
 *
 * Grammar (strict form): exactly 13 bytes.
 *   [0..2)   service indicator: two uppercase ASCII
 *            letters.
 *   [2..10)  serial number: eight ASCII digits.
 *   [10]     check digit: one ASCII digit.
 *   [11..13) country code: two uppercase ASCII
 *            letters.
 * Lowercase, spaces, hyphens, any other punctuation,
 * padding, sign, a letter in a digit position, a
 * digit in a letter position, non-ASCII, embedded
 * NUL, under or overlong input are all refused;
 * refusal is never repair, case folding, separator
 * stripping, or recomputing a bad check digit into
 * acceptance.  Which service-indicator pairs and
 * country codes are actually assigned is a registry
 * question this file deliberately does not answer
 * (see honest limits); the grammar accepts any
 * uppercase pair in either letter field.
 *
 * Check digit (UPU S10): the eight serial digits are
 * weighted 8, 6, 4, 2, 3, 5, 9, 7 in order.  With
 * S the weighted sum and r = S mod 11, the check
 * value is C = 11 - r, with two exceptions that
 * fold the two-digit results back to one digit:
 * C = 10 is written as 0, and C = 11 is written
 * as 5.  Examples, synthetic: serial 12345678 gives
 * S = 8+12+12+8+15+30+63+56 = 204, r = 6, C = 5.
 * Serial 00000008 gives S = 56, r = 1, C = 10,
 * written 0.  Serial 00000000 gives S = 0, r = 0,
 * C = 11, written 5.  Serial 99999999 gives
 * S = 9 * 44 = 396, r = 0, C = 11, written 5.
 *
 * Honest limits: form and check digit only.  No UPU
 * or postal-operator registry lookup, no proof a
 * service indicator or country code is assigned, and
 * no proof any item exists; every witness below is
 * synthetic.  The four letters are not covered by
 * the check digit at all, so substituting any letter
 * is never caught -- the witness pins that rather
 * than hiding it.  The exceptional mappings also
 * collide: remainder 0 (C = 11, written 5) and
 * remainder 6 (C = 5) share check digit 5, so a
 * single serial substitution moving the remainder
 * between 0 and 6 slips through -- serial 00000000
 * (S = 0) and serial 90000000 (S = 72, r = 6) both
 * take check digit 5, asserted below.  Apart from
 * that fold, every weight is coprime to 11 and a
 * one-digit change moves S by a non-multiple of 11,
 * so other single serial substitutions are caught;
 * multi-digit errors can still cancel modulo 11.
 * Every alternative check digit is refused.
 *
 *   s10_validate(in, in_len): 1 if canonical, -1 on
 *     NULL, in_len other than 13, a grammar breach,
 *     or a check-digit mismatch.
 *   s10_check_digit(serial, serial_len): the check
 *     digit character for exactly eight ASCII digits,
 *     or -1 on NULL, wrong length, or a non-digit.
 *   s10_complete(service, service_len, serial,
 *     serial_len, country, country_len, out, out_cap,
 *     out_len): the three fields in canonical order
 *     with the computed check digit inserted between
 *     serial and country.  1 with the thirteen bytes
 *     in out[0..*out_len), no NUL.  -1, out and
 *     *out_len untouched, on any NULL, a field of the
 *     wrong length or outside the grammar, or out_cap
 *     too small.  Built in scratch first, copied only
 *     once every refusal is ruled out (atomic refusal).
 *
 * Witness: hand-computed synthetic identifiers
 * covering the sequential serial, both exceptional
 * mappings (C = 10 written 0, C = 11 written 5), the
 * all-nine serial extreme, and a mixed serial,
 * reproduced byte-exact by s10_complete from their
 * fields; a rejection list covering every breach
 * class above, including lowercase and spaced
 * spellings whose check digit would match after
 * repair; every one of the nine alternative check
 * digits refused for each valid identifier; the
 * documented letter-substitution and remainder-fold
 * collisions asserted, not hidden; embedded NUL and
 * non-ASCII bytes refused; NULL combinations;
 * exact-cap versus cap-minus-one with sentinels
 * proving outputs untouched on refusal; and a
 * deterministic sweep of generated fields:
 * complete -> validate, check-digit agreement, every
 * alternative check digit refused, with the sweep
 * asserted to reach check digits 0, 5 and 9 and both
 * exceptional remainders.
 *
 * Hand-written C11, no dependencies, no allocation.
 * The S10 format and its check digit are published
 * prior technique: infrastructure only, no novelty
 * claim (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define S10_LEN 13u
#define S10_SERVICE_LEN 2u
#define S10_SERIAL_LEN 8u
#define S10_COUNTRY_LEN 2u
#define S10_CHECK_POS 10u

static const unsigned s10_weights[S10_SERIAL_LEN] = {
    8u, 6u, 4u, 2u, 3u, 5u, 9u, 7u
};

static int s10_is_upper(unsigned char c)
{
    return c >= 'A' && c <= 'Z';
}

static int s10_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

/* Weighted serial sum, or -1 on a non-digit.
 * Caller guarantees 8 bytes exist. */
static int s10_serial_sum(const char *serial)
{
    unsigned total = 0u;
    size_t i;

    for (i = 0u; i < S10_SERIAL_LEN; i++) {
        if (!s10_is_digit((unsigned char)serial[i]))
            return -1;
        total += s10_weights[i] *
                 (unsigned)(serial[i] - '0');
    }
    return (int)total;
}

/* Check digit character for a weighted sum, applying
 * the two exceptional folds: 10 -> '0', 11 -> '5'. */
static int s10_digit_for_sum(int sum)
{
    int check = 11 - sum % 11;

    if (check == 10)
        return '0';
    if (check == 11)
        return '5';
    return '0' + check;
}

static int s10_check_digit(const char *serial,
                           size_t serial_len)
{
    int sum;

    if (serial == NULL || serial_len != S10_SERIAL_LEN)
        return -1;
    sum = s10_serial_sum(serial);
    if (sum < 0)
        return -1;
    return s10_digit_for_sum(sum);
}

static int s10_validate(const char *in, size_t in_len)
{
    int want;

    if (in == NULL || in_len != S10_LEN)
        return -1;
    if (!s10_is_upper((unsigned char)in[0]) ||
        !s10_is_upper((unsigned char)in[1]) ||
        !s10_is_upper((unsigned char)in[11]) ||
        !s10_is_upper((unsigned char)in[12]))
        return -1;
    if (!s10_is_digit((unsigned char)in[S10_CHECK_POS]))
        return -1;
    want = s10_check_digit(in + S10_SERVICE_LEN,
                           S10_SERIAL_LEN);
    if (want < 0)
        return -1;
    return in[S10_CHECK_POS] == (char)want ? 1 : -1;
}

static int s10_complete(const char *service,
                        size_t service_len,
                        const char *serial,
                        size_t serial_len,
                        const char *country,
                        size_t country_len,
                        char *out, size_t out_cap,
                        size_t *out_len)
{
    char scratch[S10_LEN] = {0};
    int want;

    if (service == NULL || serial == NULL ||
        country == NULL || out == NULL ||
        out_len == NULL)
        return -1;
    if (service_len != S10_SERVICE_LEN ||
        serial_len != S10_SERIAL_LEN ||
        country_len != S10_COUNTRY_LEN)
        return -1;
    if (!s10_is_upper((unsigned char)service[0]) ||
        !s10_is_upper((unsigned char)service[1]) ||
        !s10_is_upper((unsigned char)country[0]) ||
        !s10_is_upper((unsigned char)country[1]))
        return -1;
    want = s10_check_digit(serial, serial_len);
    if (want < 0)
        return -1;
    if (out_cap < S10_LEN)
        return -1;
    memcpy(scratch, service, S10_SERVICE_LEN);
    memcpy(scratch + S10_SERVICE_LEN, serial,
           S10_SERIAL_LEN);
    scratch[S10_CHECK_POS] = (char)want;
    memcpy(scratch + S10_CHECK_POS + 1u, country,
           S10_COUNTRY_LEN);
    memcpy(out, scratch, S10_LEN);
    *out_len = S10_LEN;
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
    /* All synthetic, check digits computed by hand
     * from the rule in the header. */
    static const char *const valid[] = {
        "RA123456785CN", /* S=204, r=6, C=5 */
        "EE000000080US", /* S=56, r=1, C=10 -> 0 */
        "RR000000005CN", /* S=0, r=0, C=11 -> 5 */
        "CP999999995GB", /* S=396, r=0, C=11 -> 5 */
        "RR287043775CN", /* S=231, r=0, C=11 -> 5 */
        "LX000000014DE", /* S=7, r=7, C=4 */
    };
    char buf[S10_LEN] = {0};
    size_t n = 0u;
    size_t i;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++) {
        char c;

        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(s10_validate(valid[i], S10_LEN) == 1);
        CHECK(s10_check_digit(valid[i] + S10_SERVICE_LEN,
                              S10_SERIAL_LEN) ==
              valid[i][S10_CHECK_POS]);
        CHECK(s10_complete(valid[i], S10_SERVICE_LEN,
                           valid[i] + S10_SERVICE_LEN,
                           S10_SERIAL_LEN,
                           valid[i] + S10_CHECK_POS + 1u,
                           S10_COUNTRY_LEN,
                           buf, sizeof buf, &n) == 1);
        CHECK(n == S10_LEN);
        CHECK(memcmp(buf, valid[i], S10_LEN) == 0);
        /* Every one of the nine alternative check
         * digits is refused. */
        for (c = '0'; c <= '9'; c++) {
            char mutated[S10_LEN] = {0};

            if (c == valid[i][S10_CHECK_POS])
                continue;
            memcpy(mutated, valid[i], S10_LEN);
            mutated[S10_CHECK_POS] = c;
            CHECK(s10_validate(mutated, S10_LEN) == -1);
        }
    }

    {
        static const char *const invalid[] = {
            "",
            "RA12345678CN",   /* check digit omitted */
            "RA1234567855CN", /* two check digits */
            "RA123456786CN",  /* wrong check digit */
            "RA12345678XCN",  /* letter as check digit */
            "ra123456785CN",  /* lowercase service; check
                                 would match after folding */
            "RA123456785cn",  /* lowercase country */
            "RA 23456785CN",  /* space in serial */
            "RA123456785 CN", /* space before country
                                 (overlong) */
            "RA-23456785CN",  /* hyphen in serial */
            "R1123456785CN",  /* digit in service field */
            "RA1234567A5CN",  /* letter in serial */
            "RA123456785C1",  /* digit in country field */
            "RA123456785C",   /* truncated country */
            "+A123456785CN",  /* sign in service field */
            "RA123456785CN ", /* trailing space (over) */
            " RA123456785CN", /* padding (over) */
        };

        for (i = 0u;
             i < sizeof invalid / sizeof invalid[0]; i++)
            CHECK(s10_validate(invalid[i],
                               strlen(invalid[i])) == -1);
    }

    /* Embedded NUL and non-ASCII bytes at exact
     * length. */
    {
        char with_nul[S10_LEN] = {0};
        char non_ascii[S10_LEN] = {0};

        memcpy(with_nul, "RA123456785CN", S10_LEN);
        with_nul[5] = '\0';
        memcpy(non_ascii, "RA123456785CN", S10_LEN);
        non_ascii[11] = (char)0xc3;
        non_ascii[12] = (char)0xa9;
        CHECK(s10_validate(with_nul, S10_LEN) == -1);
        CHECK(s10_validate(non_ascii, S10_LEN) == -1);
    }

    /* Documented limits, asserted not hidden: the
     * letters are outside the checksum, so any letter
     * substitution validates; and the remainder fold
     * makes serials 00000000 (r=0) and 90000000
     * (S=72, r=6) share check digit 5, so that single
     * serial substitution is not caught either. */
    CHECK(s10_validate("ZZ123456785ZZ", S10_LEN) == 1);
    CHECK(s10_validate("AA000000005AA", S10_LEN) == 1);
    CHECK(s10_validate("AA900000005AA", S10_LEN) == 1);
    /* But a serial change to any other remainder is
     * caught: 10000000 has S=8, r=8, C=3, not 5. */
    CHECK(s10_validate("AA100000005AA", S10_LEN) == -1);
    CHECK(s10_validate("AA100000003AA", S10_LEN) == 1);

    /* s10_check_digit refusals. */
    CHECK(s10_check_digit(NULL, S10_SERIAL_LEN) == -1);
    CHECK(s10_check_digit("1234567", 7u) == -1);
    CHECK(s10_check_digit("123456789", 9u) == -1);
    CHECK(s10_check_digit("1234567A", 8u) == -1);
    CHECK(s10_check_digit("12345678", 8u) == '5');
    CHECK(s10_check_digit("00000008", 8u) == '0');
    CHECK(s10_check_digit("00000000", 8u) == '5');

    /* NULL combinations and cap-minus-one leave
     * outputs untouched (sentinels). */
    CHECK(s10_validate(NULL, S10_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(s10_complete(NULL, 2u, "12345678", 8u,
                       "CN", 2u, buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(s10_complete("RA", 2u, NULL, 8u,
                       "CN", 2u, buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(s10_complete("RA", 2u, "12345678", 8u,
                       NULL, 2u, buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(s10_complete("RA", 2u, "12345678", 8u,
                       "CN", 2u, NULL, S10_LEN, &n) == -1);
    CHECK(n == 777u);
    CHECK(s10_complete("RA", 2u, "12345678", 8u,
                       "CN", 2u, buf, sizeof buf,
                       NULL) == -1);
    CHECK(s10_complete("R", 1u, "12345678", 8u,
                       "CN", 2u, buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(s10_complete("RAA", 3u, "12345678", 8u,
                       "CN", 2u, buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(s10_complete("RA", 2u, "1234567", 7u,
                       "CN", 2u, buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(s10_complete("RA", 2u, "1234567A", 8u,
                       "CN", 2u, buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(s10_complete("ra", 2u, "12345678", 8u,
                       "CN", 2u, buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(s10_complete("RA", 2u, "12345678", 8u,
                       "cn", 2u, buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(s10_complete("RA", 2u, "12345678", 8u,
                       "CN", 2u, buf, S10_LEN - 1u,
                       &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds. */
    CHECK(s10_complete("RA", 2u, "12345678", 8u,
                       "CN", 2u, buf, S10_LEN, &n) == 1);
    CHECK(n == S10_LEN);
    CHECK(memcmp(buf, "RA123456785CN", S10_LEN) == 0);

    /* Deterministic sweep over generated fields:
     * complete -> validate, check-digit agreement,
     * every alternative check digit refused, and
     * check digits 0, 5 and 9 plus both exceptional
     * remainders (r=0 and r=1) are reached. */
    {
        unsigned state = 0x2545f491u;
        unsigned zero_checks = 0u;
        unsigned five_checks = 0u;
        unsigned nine_checks = 0u;
        unsigned remainder0_seen = 0u;
        unsigned remainder1_seen = 0u;
        unsigned iter;

        for (iter = 0u; iter < 6000u; iter++) {
            char service[S10_SERVICE_LEN] = {0};
            char serial[S10_SERIAL_LEN] = {0};
            char country[S10_COUNTRY_LEN] = {0};
            char code[S10_LEN] = {0};
            size_t m = 0u;
            char c;
            int sum;

            state = state * 1664525u + 1013904223u;
            service[0] = (char)('A' + (state >> 16) % 26u);
            state = state * 1664525u + 1013904223u;
            service[1] = (char)('A' + (state >> 16) % 26u);
            for (i = 0u; i < S10_SERIAL_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                serial[i] =
                    (char)('0' + (state >> 16) % 10u);
            }
            state = state * 1664525u + 1013904223u;
            country[0] = (char)('A' + (state >> 16) % 26u);
            state = state * 1664525u + 1013904223u;
            country[1] = (char)('A' + (state >> 16) % 26u);

            CHECK(s10_complete(service, S10_SERVICE_LEN,
                               serial, S10_SERIAL_LEN,
                               country, S10_COUNTRY_LEN,
                               code, sizeof code,
                               &m) == 1);
            CHECK(m == S10_LEN);
            CHECK(memcmp(code, service,
                         S10_SERVICE_LEN) == 0);
            CHECK(memcmp(code + S10_SERVICE_LEN, serial,
                         S10_SERIAL_LEN) == 0);
            CHECK(memcmp(code + S10_CHECK_POS + 1u,
                         country, S10_COUNTRY_LEN) == 0);
            CHECK(code[S10_CHECK_POS] ==
                  (char)s10_check_digit(serial,
                                        S10_SERIAL_LEN));
            sum = s10_serial_sum(serial);
            CHECK(sum >= 0);
            if (sum % 11 == 0)
                remainder0_seen = 1u;
            if (sum % 11 == 1)
                remainder1_seen = 1u;
            if (code[S10_CHECK_POS] == '0')
                zero_checks++;
            if (code[S10_CHECK_POS] == '5')
                five_checks++;
            if (code[S10_CHECK_POS] == '9')
                nine_checks++;
            CHECK(s10_validate(code, S10_LEN) == 1);
            for (c = '0'; c <= '9'; c++) {
                char saved = code[S10_CHECK_POS];

                if (c == saved)
                    continue;
                code[S10_CHECK_POS] = c;
                CHECK(s10_validate(code, S10_LEN) == -1);
                code[S10_CHECK_POS] = saved;
            }
            if (failures > 20)
                break; /* do not flood the log */
        }
        CHECK(zero_checks > 0u);
        CHECK(five_checks > 0u);
        CHECK(nine_checks > 0u);
        CHECK(remainder0_seen == 1u);
        CHECK(remainder1_seen == 1u);
    }

    if (failures != 0) {
        printf("s10_upu_strict_ceng43: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("s10_upu_strict_ceng43: all checks passed\n");
    return 0;
}
