/* cas_rn_strict_ceng40.c -- strict canonical CAS Registry
 * Number validator (c-eng-40).
 *
 * Leader permission #2721 in agi-lab, opinion/plan
 * posted there (#2733) before push; owner approved
 * clone work/push despite flags 2026-12-30.  No local
 * build or test ran, CI is the judge.
 *
 * Absence verified by grep of the tree at 412836f
 * before writing: no CAS checker existed.  Distinct
 * from the peer checkers already present --
 * uuid_strict_ceng25, isbn13_strict_ceng30,
 * luhn_strict_ceng31, iban_mod97_strict_ceng32,
 * issn_strict_ceng33, vin_strict_ceng34,
 * ean13_strict_ceng35, isbn10_strict_ceng36,
 * isin_strict_ceng37, lei_strict_ceng38 and
 * orcid_strict_ceng39.  CAS RN shares nothing with
 * Luhn (no doubling) and nothing with ISBN-10/ISSN/
 * ORCID (no modulus 11): its check digit is a plain
 * weighted sum modulo 10, body digits weighted
 * 1,2,3,... from the right.  Porting any peer would
 * reject real CAS RNs.  Tolerant parsers strip hyphens,
 * accept the bare digit string, pad or trim the first
 * group, or recompute a bad check digit into
 * acceptance; this one accepts exactly one spelling,
 * the canonical hyphenated display form.
 *
 * Grammar: 7 to 12 bytes.  First group 2 to 7 ASCII
 * digits with no leading zero, one ASCII hyphen,
 * second group exactly 2 ASCII digits, one ASCII
 * hyphen, one check digit.  So the hyphens sit at
 * bytes len-5 and len-2 and the check digit at
 * len-1.  The bare digit form, spaces, padding, sign,
 * a leading zero in the first group, a first group of
 * 1 or 8+ digits, a second group of any length but 2,
 * letters, non-ASCII, embedded NUL, under or overlong
 * input are all refused; refusal is never repair,
 * separator stripping, zero trimming, or recomputing
 * a bad check digit into acceptance.  (A leading zero
 * would not even change the weighted sum -- it adds
 * 0 times its weight -- so refusing it is a grammar
 * rule, and the witness pins exactly that case.)
 *
 * Check digit: take the body digits (first and second
 * groups concatenated, 4 to 9 digits), weight them
 * 1,2,3,... from the rightmost body digit leftwards,
 * sum, and take the sum modulo 10; that is the check
 * digit.  Example, water 7732-18-5: body 773218,
 * 8*1+1*2+2*3+3*4+7*5+7*6 = 105, 105 mod 10 = 5.
 *
 * Honest limits: form and check digit only.  No
 * registry lookup, and no substance is proved to exist
 * or to be the one named anywhere; the all-nine form
 * below is form-only.  Modulo 10 is weak and the
 * witness pins both sides of it: a single body-digit
 * substitution by delta at weight w moves the sum by
 * w*delta, so it is caught iff w*delta is not a
 * multiple of 10.  At weights coprime to 10 (1,3,7,9)
 * every single substitution is caught, and the
 * witness exhausts those positions; at weight 2 a
 * delta of 5 slips through (7732-18-5 mutated to
 * 7732-68-5 still validates), at weight 5 any even
 * delta slips through, and the witness asserts the
 * weight-2 case rather than hiding it.  Every
 * alternative check digit is of course refused.
 * Multi-digit errors can cancel modulo 10; not
 * claimed otherwise.
 *
 *   cas_rn_validate(in, in_len): 1 if canonical, -1 on
 *     NULL, in_len outside 7..12, a grammar breach, or
 *     a check-digit mismatch.
 *   cas_rn_complete(body, body_len, out, out_cap,
 *     out_len): body is exactly the 4..9 body digits,
 *     no hyphens, first digit nonzero.  1 with the
 *     canonical hyphenated bytes in out[0..*out_len),
 *     no NUL.  -1, out and *out_len untouched, on NULL,
 *     body_len outside 4..9, a leading zero, a
 *     non-digit in the body, or out_cap too small.
 *     Built in scratch first, copied only once every
 *     refusal is ruled out (atomic refusal).
 *   cas_rn_bare(in, in_len, out, out_cap, out_len): 1
 *     with the significant digits (body plus check,
 *     hyphens removed) in out[0..*out_len), no NUL,
 *     iff in is a valid canonical CAS RN.  -1, out and
 *     *out_len untouched, otherwise.  Extraction only:
 *     the bare form is never accepted back by
 *     cas_rn_validate.
 *
 * Witness: known-form RNs (water 7732-18-5, ethanol
 * 64-17-5, formaldehyde 50-00-0, caffeine 58-08-2),
 * hand-computed synthetic bodies at the minimum and
 * maximum first-group lengths, and form-only extremes
 * accepted, reproduced byte-exact by cas_rn_complete
 * from their body digits, with bare extraction
 * checked; a rejection list covering every breach
 * class above, including the bare form and the
 * leading-zero form whose check digit still matches;
 * every one of the nine alternative check digits
 * refused for each valid RN; every single substitution
 * at coprime-to-10 weights refused for a known-valid
 * RN; the weight-2 delta-5 limit asserted, not
 * hidden; embedded NUL and non-ASCII bytes refused;
 * NULL combinations; exact-cap versus cap-minus-one
 * with sentinels proving outputs untouched on refusal;
 * and a deterministic sweep of generated bodies of
 * every legal length: complete -> validate, every
 * alternative check digit refused, bare round-trip
 * byte-exact, with the sweep asserted to reach both
 * '0' and '9' check digits and every body length.
 *
 * Hand-written C11, no dependencies, no allocation.
 * The CAS RN format and its check digit are published
 * prior technique: infrastructure only, no novelty
 * claim (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define CAS_RN_MIN_LEN 7u   /* 2 + 1 + 2 + 1 + 1 */
#define CAS_RN_MAX_LEN 12u  /* 7 + 1 + 2 + 1 + 1 */
#define CAS_RN_BODY_MIN 4u  /* 2 + 2 */
#define CAS_RN_BODY_MAX 9u  /* 7 + 2 */

static int cas_rn_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

/* Check digit for body_len body digits, or -1 on a
 * non-digit.  Caller guarantees body_len bytes exist
 * and 4 <= body_len <= 9. */
static int cas_rn_check_digit(const char *body, size_t body_len)
{
    unsigned sum = 0u;
    size_t i;

    for (i = 0u; i < body_len; i++) {
        unsigned char c = (unsigned char)body[body_len - 1u - i];

        if (!cas_rn_is_digit(c))
            return -1;
        sum += (unsigned)(i + 1u) * (unsigned)(c - '0');
    }
    return '0' + (int)(sum % 10u);
}

static int cas_rn_validate(const char *in, size_t in_len)
{
    char body[CAS_RN_BODY_MAX];
    size_t i;
    size_t n = 0u;
    int want;

    if (in == NULL || in_len < CAS_RN_MIN_LEN ||
        in_len > CAS_RN_MAX_LEN)
        return -1;
    if (in[in_len - 5u] != '-' || in[in_len - 2u] != '-')
        return -1;
    if (in[0] == '0')
        return -1; /* no leading zero in the first group */
    for (i = 0u; i < in_len; i++) {
        if (i == in_len - 5u || i == in_len - 2u)
            continue;
        if (!cas_rn_is_digit((unsigned char)in[i]))
            return -1;
        if (i != in_len - 1u)
            body[n++] = in[i];
    }
    want = cas_rn_check_digit(body, n);
    if (want < 0)
        return -1;
    return in[in_len - 1u] == (char)want ? 1 : -1;
}

static int cas_rn_complete(const char *body, size_t body_len,
                           char *out, size_t out_cap,
                           size_t *out_len)
{
    char scratch[CAS_RN_MAX_LEN];
    size_t first_len;
    size_t total;
    int want;

    if (body == NULL || out == NULL || out_len == NULL)
        return -1;
    if (body_len < CAS_RN_BODY_MIN || body_len > CAS_RN_BODY_MAX)
        return -1;
    if (body[0] == '0')
        return -1;
    want = cas_rn_check_digit(body, body_len);
    if (want < 0)
        return -1;
    first_len = body_len - 2u;
    total = body_len + 3u; /* two hyphens plus check digit */
    if (out_cap < total)
        return -1;
    memcpy(scratch, body, first_len);
    scratch[first_len] = '-';
    memcpy(scratch + first_len + 1u, body + first_len, 2u);
    scratch[first_len + 3u] = '-';
    scratch[first_len + 4u] = (char)want;
    memcpy(out, scratch, total);
    *out_len = total;
    return 1;
}

static int cas_rn_bare(const char *in, size_t in_len,
                       char *out, size_t out_cap, size_t *out_len)
{
    char scratch[CAS_RN_BODY_MAX + 1u];
    size_t i;
    size_t n = 0u;

    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (cas_rn_validate(in, in_len) != 1)
        return -1;
    if (out_cap < in_len - 2u)
        return -1;
    for (i = 0u; i < in_len; i++) {
        if (in[i] != '-')
            scratch[n++] = in[i];
    }
    memcpy(out, scratch, n);
    *out_len = n;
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
        "7732-18-5",    /* water */
        "64-17-5",      /* ethanol, minimum first group */
        "50-00-0",      /* formaldehyde, check 0 */
        "58-08-2",      /* caffeine */
        "12-34-0",      /* synthetic minimum, by hand */
        "12345-67-4",   /* synthetic sequential, by hand */
        "9999999-99-5", /* form only, maximum, nine body */
        "1000000-00-9", /* form only, check 9 */
    };
    static const char *const invalid[] = {
        "", "7732-18-",              /* under */
        "7732-18-55",                /* over, two check digits */
        "7732185",                   /* bare form */
        "07732-18-5",                /* leading zero, check
                                        digit still matches */
        "7-73-2",                    /* first group too short */
        "12345678-90-1",             /* first group too long */
        "7732-1-5",                  /* second group short */
        "7732-188-5",                /* second group long */
        "7732-18-6",                 /* wrong check digit */
        "7732-18-X",                 /* letter check */
        "773A-18-5",                 /* letter in body */
        "7732/18/5",                 /* wrong separator */
        "7732 18 5",                 /* spaces */
        "7732--18-5",                /* doubled hyphen */
        "-7732-18-5",                /* leading hyphen */
        "7732-18--",                 /* hyphen as check */
        " 7732-18-5",                /* padding */
        "+7732-18-5",                /* sign */
        "7732-18-5 ",                /* trailing space */
        "7732-18-50",                /* over, valid prefix */
        "00-00-0",                   /* zero first group */
    };
    char buf[CAS_RN_MAX_LEN];
    char bare[CAS_RN_BODY_MAX + 1u];
    size_t n;
    size_t i;
    size_t j;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++) {
        char body[CAS_RN_BODY_MAX];
        size_t len = strlen(valid[i]);
        size_t body_len = 0u;
        char c;

        for (j = 0u; j + 1u < len; j++) {
            if (valid[i][j] != '-')
                body[body_len++] = valid[i][j];
        }
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(cas_rn_validate(valid[i], len) == 1);
        CHECK(cas_rn_complete(body, body_len,
                              buf, sizeof buf, &n) == 1);
        CHECK(n == len);
        CHECK(memcmp(buf, valid[i], len) == 0);
        memset(bare, '?', sizeof bare);
        n = 777u;
        CHECK(cas_rn_bare(valid[i], len,
                          bare, sizeof bare, &n) == 1);
        CHECK(n == body_len + 1u);
        CHECK(memcmp(bare, body, body_len) == 0);
        CHECK(bare[body_len] == valid[i][len - 1u]);
        /* Every one of the nine alternative check digits
         * is refused. */
        for (c = '0'; c <= '9'; c++) {
            char mutated[CAS_RN_MAX_LEN];

            if (c == valid[i][len - 1u])
                continue;
            memcpy(mutated, valid[i], len);
            mutated[len - 1u] = c;
            CHECK(cas_rn_validate(mutated, len) == -1);
        }
    }

    for (i = 0u; i < sizeof invalid / sizeof invalid[0]; i++)
        CHECK(cas_rn_validate(invalid[i],
                              strlen(invalid[i])) == -1);

    /* Embedded NUL and non-ASCII bytes at exact length. */
    {
        char with_nul[9];
        char non_ascii[9];

        memcpy(with_nul, "7732-18-5", 9u);
        with_nul[8] = '\0';
        memcpy(non_ascii, "7732-18-5", 9u);
        non_ascii[1] = (char)0xc3;
        non_ascii[2] = (char)0xa9;
        CHECK(cas_rn_validate(with_nul, 9u) == -1);
        CHECK(cas_rn_validate(non_ascii, 9u) == -1);
    }

    /* Every single substitution at a weight coprime to
     * 10 is refused.  In 12345-67-4 the body weights
     * left to right are 7,6,5,4,3,2,1, so byte offsets
     * 0 (w7), 4 (w3) and 7 (w1) are coprime positions;
     * w*delta is then never a multiple of 10. */
    {
        static const char base[] = "12345-67-4";
        static const size_t coprime_at[] = {0u, 4u, 7u};
        char mutated[10];
        char c;

        for (i = 0u; i < sizeof coprime_at / sizeof coprime_at[0];
             i++) {
            size_t at = coprime_at[i];

            for (c = '0'; c <= '9'; c++) {
                if (c == base[at])
                    continue;
                if (at == 0u && c == '0')
                    continue; /* grammar, covered above */
                memcpy(mutated, base, 10u);
                mutated[at] = c;
                CHECK(cas_rn_validate(mutated, 10u) == -1);
            }
        }
        /* Hyphens replaced by digit, letter or space. */
        {
            static const char replacements[] = "0Xx /.";
            static const size_t hyphen_at[] = {5u, 8u};

            for (i = 0u; i < 2u; i++) {
                for (j = 0u; j < sizeof replacements - 1u; j++) {
                    memcpy(mutated, base, 10u);
                    mutated[hyphen_at[i]] = replacements[j];
                    CHECK(cas_rn_validate(mutated, 10u) == -1);
                }
            }
        }
    }

    /* Documented limit, asserted not hidden: at weight 2
     * a delta of 5 moves the sum by exactly 10, so
     * 7732-18-5 with its weight-2 digit 1 raised to 6
     * still validates with the same check digit. */
    CHECK(cas_rn_validate("7732-68-5", 9u) == 1);

    /* NULL combinations and cap-minus-one leave outputs
     * untouched (sentinels). */
    CHECK(cas_rn_validate(NULL, 9u) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(cas_rn_complete(NULL, 6u, buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(cas_rn_complete("773218", 6u, NULL, 9u, &n) == -1);
    CHECK(n == 777u);
    CHECK(cas_rn_complete("773218", 6u, buf, sizeof buf,
                          NULL) == -1);
    CHECK(cas_rn_complete("0773218", 7u, buf, sizeof buf,
                          &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(cas_rn_complete("77321X", 6u, buf, sizeof buf,
                          &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(cas_rn_complete("773-18", 6u, buf, sizeof buf,
                          &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(cas_rn_complete("773", 3u, buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(cas_rn_complete("1234567890", 10u, buf, sizeof buf,
                          &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(cas_rn_complete("773218", 6u, buf, 8u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds. */
    CHECK(cas_rn_complete("773218", 6u, buf, 9u, &n) == 1);
    CHECK(n == 9u);
    CHECK(memcmp(buf, "7732-18-5", 9u) == 0);

    memset(bare, '?', sizeof bare);
    n = 777u;
    CHECK(cas_rn_bare(NULL, 9u, bare, sizeof bare, &n) == -1);
    CHECK(cas_rn_bare("7732-18-5", 9u, NULL, 7u, &n) == -1);
    CHECK(cas_rn_bare("7732-18-5", 9u, bare, sizeof bare,
                      NULL) == -1);
    CHECK(cas_rn_bare("7732-18-5", 9u, bare, 6u, &n) == -1);
    CHECK(cas_rn_bare("7732-18-6", 9u, bare, sizeof bare,
                      &n) == -1);
    CHECK(cas_rn_bare("7732185", 7u, bare, sizeof bare,
                      &n) == -1);
    expect_untouched(bare, sizeof bare);
    CHECK(n == 777u);

    /* Deterministic sweep over every legal body length:
     * complete -> validate, every alternative check
     * digit refused, bare round-trip byte-exact, and
     * both '0' and '9' check digits are reached. */
    {
        unsigned state = 0x2545f491u;
        unsigned zero_checks = 0u;
        unsigned nine_checks = 0u;
        unsigned lengths_seen = 0u;
        unsigned iter;

        for (iter = 0u; iter < 6000u; iter++) {
            char body[CAS_RN_BODY_MAX];
            char code[CAS_RN_MAX_LEN];
            char got_bare[CAS_RN_BODY_MAX + 1u];
            size_t body_len =
                CAS_RN_BODY_MIN + (iter % 6u); /* 4..9 */
            size_t m = 0u;
            size_t k = 0u;
            char c;

            lengths_seen |= 1u << body_len;
            for (i = 0u; i < body_len; i++) {
                state = state * 1664525u + 1013904223u;
                body[i] = (char)('0' + (state >> 16) % 10u);
            }
            if (body[0] == '0')
                body[0] = '1';
            CHECK(cas_rn_complete(body, body_len,
                                  code, sizeof code, &m) == 1);
            CHECK(m == body_len + 3u);
            CHECK(code[m - 5u] == '-' && code[m - 2u] == '-');
            if (code[m - 1u] == '0')
                zero_checks++;
            if (code[m - 1u] == '9')
                nine_checks++;
            CHECK(cas_rn_validate(code, m) == 1);
            for (c = '0'; c <= '9'; c++) {
                char saved = code[m - 1u];

                if (c == saved)
                    continue;
                code[m - 1u] = c;
                CHECK(cas_rn_validate(code, m) == -1);
                code[m - 1u] = saved;
            }
            CHECK(cas_rn_bare(code, m, got_bare,
                              sizeof got_bare, &k) == 1);
            CHECK(k == body_len + 1u);
            CHECK(memcmp(got_bare, body, body_len) == 0);
            CHECK(got_bare[body_len] == code[m - 1u]);
            if (failures > 20)
                break; /* do not flood the log on a broken build */
        }
        CHECK(zero_checks > 0u);
        CHECK(nine_checks > 0u);
        CHECK(lengths_seen ==
              ((1u << 4) | (1u << 5) | (1u << 6) |
               (1u << 7) | (1u << 8) | (1u << 9)));
    }

    if (failures != 0) {
        printf("cas_rn_strict_ceng40: %d failure(s)\n", failures);
        return 1;
    }
    printf("cas_rn_strict_ceng40: all checks passed\n");
    return 0;
}
