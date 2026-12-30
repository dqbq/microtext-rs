/* sedol_strict_ceng42.c -- strict canonical SEDOL
 * validator (c-eng-42).
 *
 * Opinion/plan posted in agi-lab before push; owner
 * approved clone work/push despite flags 2026-12-30,
 * leader permission posted.  No local build or test
 * ran, CI is the judge.
 *
 * Absence verified by grep of the tree at ce9820e
 * before writing: no SEDOL checker existed, while the
 * suggested alternatives were already taken --
 * iban_mod97_strict_ceng32 and lei_strict_ceng38.
 * Distinct from the peer checkers already present --
 * uuid_strict_ceng25, isbn13_strict_ceng30,
 * luhn_strict_ceng31, iban_mod97_strict_ceng32,
 * issn_strict_ceng33, vin_strict_ceng34,
 * ean13_strict_ceng35, isbn10_strict_ceng36,
 * isin_strict_ceng37, lei_strict_ceng38,
 * orcid_strict_ceng39, cas_rn_strict_ceng40 and
 * cusip_strict_ceng41.  In particular this is not
 * CUSIP (no even-position doubling, no digit-sum
 * fold, no '*@#' symbols, vowels refused rather than
 * valued) and not ISIN (no country prefix, no Luhn
 * over an expanded digit string; a GB/IE ISIN may
 * embed a SEDOL, but embedding is not identity).
 * Tolerant parsers uppercase lowercase input, strip
 * hyphens or spaces, accept vowels, accept a letter
 * check character, or recompute a bad check digit
 * into acceptance; this one accepts exactly one
 * spelling, the canonical seven-character form.
 *
 * Grammar (strict issued form): exactly 7 bytes.
 * The six body bytes are either all ASCII digits
 * (the legacy numeric range) or a consonant letter
 * followed by five bytes each an ASCII digit or a
 * consonant letter (the alpha range issued after
 * the numeric space filled).  A digit-first body
 * containing a letter was never an issued form and
 * is refused, even when its weighted sum would
 * satisfy the check digit.  The vowels 'A', 'E',
 * 'I', 'O' and 'U' are never used in a SEDOL and
 * are refused at every body position; 'Y' is a
 * consonant here and is allowed.  Byte 6, the check
 * character, is an ASCII digit.  Lowercase, hyphens,
 * spaces, any other punctuation, padding, sign,
 * letters in the check position, non-ASCII, embedded
 * NUL, under or overlong input are all refused;
 * refusal is never repair, case folding, separator
 * stripping, vowel substitution, or recomputing a
 * bad check digit into acceptance.
 *
 * Check digit: each body character has a value --
 * digits at face value, letters at 9 plus alphabet
 * position, so 'B' is 11 and 'Z' is 35, with the
 * vowel positions kept as gaps in the numbering
 * ('D' is 13, 'F' is 15, 'H' is 17, 'J' is 19)
 * even though vowels themselves are refused.  The
 * six values are weighted 1, 3, 1, 7, 3, 9 in body
 * order; the check digit is (10 - (sum mod 10))
 * mod 10, which makes the weighted total including
 * the check digit (weight 1) a multiple of 10.
 * Example, synthetic body 123456: 1 + 6 + 3 + 28 +
 * 15 + 54 = 107, so the check digit is 3.  Example,
 * synthetic body BCDFGH: values 11, 12, 13, 15, 16,
 * 17 give 11 + 36 + 13 + 105 + 48 + 153 = 366, so
 * the check digit is 4.
 *
 * Honest limits: form and check digit only.  No
 * registry (SEDOL Masterfile) lookup, and no
 * security is proved to exist, to be listed, or to
 * be the one named anywhere; every witness below is
 * synthetic.  The mod-10 sum is lossy and the
 * witness pins it rather than hiding it: at a
 * weight-1 position, raising a character's value by
 * exactly 10 leaves the check digit unchanged, so
 * body B10000 (11 + 3 = 14) and body L10000
 * (21 + 3 = 24) share check digit 6 and that
 * substitution is not caught.  Any single
 * substitution moving the weighted sum by a multiple
 * of 10 likewise slips through, and multi-character
 * errors can cancel modulo 10.  Every alternative
 * check digit is of course refused.  The strict
 * issued-form grammar is deliberately narrower than
 * tolerant validators: a digit-first letter-mixed
 * body is refused even with a matching check digit,
 * because that shape was never issued.
 *
 *   sedol_validate(in, in_len): 1 if canonical, -1
 *     on NULL, in_len other than 7, a grammar breach,
 *     or a check-digit mismatch.
 *   sedol_complete(body, body_len, out, out_cap,
 *     out_len): body is exactly the 6 body characters.
 *     1 with the canonical seven bytes in
 *     out[0..*out_len), no NUL.  -1, out and *out_len
 *     untouched, on NULL, body_len other than 6, a
 *     body character outside the grammar, or out_cap
 *     too small.  Built in scratch first, copied only
 *     once every refusal is ruled out (atomic refusal).
 *   sedol_kind(in, in_len): 1 for a valid legacy
 *     numeric SEDOL, 2 for a valid alpha SEDOL, -1
 *     for anything sedol_validate refuses.  The kind
 *     is a form classification only; it proves no
 *     issue date and no registry entry.
 *
 * Witness: hand-computed synthetic codes covering
 * the all-zero and all-nine legacy extremes,
 * sequential legacy digits, alpha bodies with digits
 * and with consonants only, the maximum letter 'Z',
 * 'Y' as an allowed consonant, and a mixed alpha
 * body, reproduced byte-exact by sedol_complete
 * from their bodies with kind classification checked;
 * a rejection list covering every breach class
 * above, including lowercase, separator, vowel and
 * digit-first-mixed spellings whose check digit
 * would match after repair; every one of the nine
 * alternative check digits refused for each valid
 * code; the documented +10-at-weight-1 collision
 * asserted, not hidden; embedded NUL and non-ASCII
 * bytes refused; NULL combinations; exact-cap versus
 * cap-minus-one with sentinels proving outputs
 * untouched on refusal; and a deterministic sweep
 * of generated bodies over both issued forms:
 * complete -> validate, every alternative check
 * digit refused, kind round-trip, with the sweep
 * asserted to reach both '0' and '9' check digits,
 * both kinds, a digit inside an alpha body, and a
 * consonant beyond the first alpha position.
 *
 * Hand-written C11, no dependencies, no allocation.
 * The SEDOL format and its check digit are published
 * prior technique: infrastructure only, no novelty
 * claim (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define SEDOL_LEN 7u
#define SEDOL_BODY_LEN 6u

#define SEDOL_KIND_LEGACY 1
#define SEDOL_KIND_ALPHA 2

static const unsigned sedol_weights[SEDOL_BODY_LEN] = {
    1u, 3u, 1u, 7u, 3u, 9u
};

/* Value of a body character, or -1 outside the
 * grammar.  Vowels are refused, but their alphabet
 * positions stay as gaps in the letter values. */
static int sedol_value(unsigned char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'A' && c <= 'Z') {
        if (c == 'A' || c == 'E' || c == 'I' ||
            c == 'O' || c == 'U')
            return -1;
        return 10 + (c - 'A');
    }
    return -1;
}

/* Check digit character for a 6-byte body, or -1 on
 * a character outside the grammar or a body shape
 * that was never issued (digit-first with a letter
 * later).  Caller guarantees 6 bytes exist. */
static int sedol_check_digit(const char *body)
{
    unsigned total = 0u;
    int alpha = 0;
    size_t i;

    if (body[0] >= 'A' && body[0] <= 'Z')
        alpha = 1;
    for (i = 0u; i < SEDOL_BODY_LEN; i++) {
        int value = sedol_value((unsigned char)body[i]);

        if (value < 0)
            return -1;
        if (!alpha && body[i] >= 'A' && body[i] <= 'Z')
            return -1; /* digit-first letter mix */
        total += sedol_weights[i] * (unsigned)value;
    }
    return '0' + (int)((10u - total % 10u) % 10u);
}

static int sedol_validate(const char *in, size_t in_len)
{
    int want;

    if (in == NULL || in_len != SEDOL_LEN)
        return -1;
    if (in[SEDOL_LEN - 1u] < '0' || in[SEDOL_LEN - 1u] > '9')
        return -1;
    want = sedol_check_digit(in);
    if (want < 0)
        return -1;
    return in[SEDOL_LEN - 1u] == (char)want ? 1 : -1;
}

static int sedol_complete(const char *body, size_t body_len,
                          char *out, size_t out_cap,
                          size_t *out_len)
{
    char scratch[SEDOL_LEN] = {0};
    int want;

    if (body == NULL || out == NULL || out_len == NULL)
        return -1;
    if (body_len != SEDOL_BODY_LEN)
        return -1;
    want = sedol_check_digit(body);
    if (want < 0)
        return -1;
    if (out_cap < SEDOL_LEN)
        return -1;
    memcpy(scratch, body, SEDOL_BODY_LEN);
    scratch[SEDOL_BODY_LEN] = (char)want;
    memcpy(out, scratch, SEDOL_LEN);
    *out_len = SEDOL_LEN;
    return 1;
}

static int sedol_kind(const char *in, size_t in_len)
{
    if (sedol_validate(in, in_len) != 1)
        return -1;
    return (in[0] >= 'A' && in[0] <= 'Z')
               ? SEDOL_KIND_ALPHA
               : SEDOL_KIND_LEGACY;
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
        "0000000", /* legacy all zero, sum 0, check 0 */
        "1234563", /* legacy sequential, sum 107 */
        "9999994", /* legacy all nine, sum 216 */
        "B000010", /* alpha, sum 11 + 9 = 20, check 0 */
        "BCDFGH4", /* consonants only, sum 366 */
        "ZZZZZZ0", /* maximum letter, sum 840 */
        "YYYYYY4", /* Y is a consonant, sum 816 */
        "B2F3M56", /* mixed alpha, sum 164 */
    };
    static const int valid_kind[] = {
        SEDOL_KIND_LEGACY, SEDOL_KIND_LEGACY,
        SEDOL_KIND_LEGACY, SEDOL_KIND_ALPHA,
        SEDOL_KIND_ALPHA, SEDOL_KIND_ALPHA,
        SEDOL_KIND_ALPHA, SEDOL_KIND_ALPHA,
    };
    static const char *const invalid[] = {
        "", "123456",       /* under: body only */
        "12345633",         /* over, two check digits */
        "1234564",          /* wrong check digit */
        "123456X",          /* letter check */
        "b000010",          /* lowercase, check would
                               match after folding */
        "B0000-0",          /* hyphen separator */
        "B00 010",          /* space separator */
        "A000000",          /* vowel first; check 0 would
                               match if A were valued */
        "BE00007",          /* vowel inside; check 7 would
                               match if E were valued */
        "1B00006",          /* digit-first letter mix;
                               check 6 would match if
                               that shape were issued */
        "B0000?0",          /* '?' not in grammar */
        "B0000*0",          /* CUSIP symbol, not SEDOL */
        "B0000.0",          /* dot */
        " B000010",         /* padding (over) */
        "+123456",          /* sign in body (over) */
        "123456 ",          /* space as check */
        "1234563 ",         /* trailing space (over) */
    };
    char buf[SEDOL_LEN] = {0};
    size_t n = 0u;
    size_t i;

    CHECK(sizeof valid / sizeof valid[0] ==
          sizeof valid_kind / sizeof valid_kind[0]);

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++) {
        char c;

        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(sedol_validate(valid[i], SEDOL_LEN) == 1);
        CHECK(sedol_kind(valid[i], SEDOL_LEN) ==
              valid_kind[i]);
        CHECK(sedol_complete(valid[i], SEDOL_BODY_LEN,
                             buf, sizeof buf, &n) == 1);
        CHECK(n == SEDOL_LEN);
        CHECK(memcmp(buf, valid[i], SEDOL_LEN) == 0);
        /* Every one of the nine alternative check digits
         * is refused, and kind refuses with it. */
        for (c = '0'; c <= '9'; c++) {
            char mutated[SEDOL_LEN] = {0};

            if (c == valid[i][SEDOL_LEN - 1u])
                continue;
            memcpy(mutated, valid[i], SEDOL_LEN);
            mutated[SEDOL_LEN - 1u] = c;
            CHECK(sedol_validate(mutated, SEDOL_LEN) == -1);
            CHECK(sedol_kind(mutated, SEDOL_LEN) == -1);
        }
    }

    for (i = 0u; i < sizeof invalid / sizeof invalid[0]; i++) {
        CHECK(sedol_validate(invalid[i],
                             strlen(invalid[i])) == -1);
        CHECK(sedol_kind(invalid[i],
                         strlen(invalid[i])) == -1);
    }

    /* Every vowel is refused at the first body
     * position and inside an alpha body, by complete
     * as well as by validate. */
    {
        static const char vowels[] = "AEIOU";
        size_t v;

        for (v = 0u; v < sizeof vowels - 1u; v++) {
            char body[SEDOL_BODY_LEN] = {0};

            memcpy(body, "B00000", SEDOL_BODY_LEN);
            body[0] = vowels[v];
            memset(buf, '?', sizeof buf);
            n = 777u;
            CHECK(sedol_complete(body, SEDOL_BODY_LEN,
                                 buf, sizeof buf, &n) == -1);
            expect_untouched(buf, sizeof buf);
            CHECK(n == 777u);
            memcpy(body, "B00000", SEDOL_BODY_LEN);
            body[3] = vowels[v];
            CHECK(sedol_complete(body, SEDOL_BODY_LEN,
                                 buf, sizeof buf, &n) == -1);
            expect_untouched(buf, sizeof buf);
            CHECK(n == 777u);
        }
    }

    /* Embedded NUL and non-ASCII bytes at exact length. */
    {
        char with_nul[SEDOL_LEN] = {0};
        char non_ascii[SEDOL_LEN] = {0};

        memcpy(with_nul, "1234563", SEDOL_LEN);
        with_nul[3] = '\0';
        memcpy(non_ascii, "B000010", SEDOL_LEN);
        non_ascii[1] = (char)0xc3;
        non_ascii[2] = (char)0xa9;
        CHECK(sedol_validate(with_nul, SEDOL_LEN) == -1);
        CHECK(sedol_validate(non_ascii, SEDOL_LEN) == -1);
    }

    /* Documented limit, asserted not hidden: at the
     * weight-1 first position, 'B' (11) and 'L' (21)
     * differ by exactly 10, so bodies B10000 (sum 14)
     * and L10000 (sum 24) share check digit 6 and
     * that substitution is not caught. */
    CHECK(sedol_validate("B100006", SEDOL_LEN) == 1);
    CHECK(sedol_validate("L100006", SEDOL_LEN) == 1);

    /* NULL combinations and cap-minus-one leave outputs
     * untouched (sentinels). */
    CHECK(sedol_validate(NULL, SEDOL_LEN) == -1);
    CHECK(sedol_kind(NULL, SEDOL_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(sedol_complete(NULL, SEDOL_BODY_LEN,
                         buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(sedol_complete("123456", SEDOL_BODY_LEN,
                         NULL, SEDOL_LEN, &n) == -1);
    CHECK(n == 777u);
    CHECK(sedol_complete("123456", SEDOL_BODY_LEN,
                         buf, sizeof buf, NULL) == -1);
    CHECK(sedol_complete("12345", 5u,
                         buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(sedol_complete("1234567", 7u,
                         buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(sedol_complete("b00001", SEDOL_BODY_LEN,
                         buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(sedol_complete("1B0000", SEDOL_BODY_LEN,
                         buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(sedol_complete("123456", SEDOL_BODY_LEN,
                         buf, SEDOL_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds. */
    CHECK(sedol_complete("123456", SEDOL_BODY_LEN,
                         buf, SEDOL_LEN, &n) == 1);
    CHECK(n == SEDOL_LEN);
    CHECK(memcmp(buf, "1234563", SEDOL_LEN) == 0);

    /* Deterministic sweep over both issued forms
     * (legacy: 10 digits per position; alpha: a
     * consonant first, then digits or consonants --
     * 10 digits + 21 consonants = 31 symbols):
     * complete -> validate, every alternative check
     * digit refused, kind round-trip, and both '0'
     * and '9' check digits, both kinds, a digit inside
     * an alpha body and a later consonant are reached. */
    {
        static const char digits[] = "0123456789";
        static const char consonants[] =
            "BCDFGHJKLMNPQRSTVWXYZ";
        static const char alpha_rest[] =
            "0123456789BCDFGHJKLMNPQRSTVWXYZ";
        unsigned state = 0x2545f491u;
        unsigned zero_checks = 0u;
        unsigned nine_checks = 0u;
        unsigned kinds_seen = 0u;
        unsigned alpha_digit_seen = 0u;
        unsigned later_consonant_seen = 0u;
        unsigned iter;

        CHECK(sizeof digits - 1u == 10u);
        CHECK(sizeof consonants - 1u == 21u);
        CHECK(sizeof alpha_rest - 1u == 31u);
        for (iter = 0u; iter < 6000u; iter++) {
            char body[SEDOL_BODY_LEN] = {0};
            char code[SEDOL_LEN] = {0};
            size_t m = 0u;
            char c;
            int alpha = (iter % 2u == 1u);

            for (i = 0u; i < SEDOL_BODY_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                if (!alpha)
                    body[i] = digits[(state >> 16) % 10u];
                else if (i == 0u)
                    body[i] =
                        consonants[(state >> 16) % 21u];
                else
                    body[i] =
                        alpha_rest[(state >> 16) % 31u];
                if (alpha && i > 0u &&
                    body[i] >= '0' && body[i] <= '9')
                    alpha_digit_seen = 1u;
                if (alpha && i > 0u &&
                    body[i] >= 'A' && body[i] <= 'Z')
                    later_consonant_seen = 1u;
            }
            CHECK(sedol_complete(body, SEDOL_BODY_LEN,
                                 code, sizeof code, &m) == 1);
            CHECK(m == SEDOL_LEN);
            CHECK(memcmp(code, body, SEDOL_BODY_LEN) == 0);
            if (code[SEDOL_LEN - 1u] == '0')
                zero_checks++;
            if (code[SEDOL_LEN - 1u] == '9')
                nine_checks++;
            CHECK(sedol_validate(code, SEDOL_LEN) == 1);
            CHECK(sedol_kind(code, SEDOL_LEN) ==
                  (alpha ? SEDOL_KIND_ALPHA
                         : SEDOL_KIND_LEGACY));
            kinds_seen |= alpha ? 2u : 1u;
            for (c = '0'; c <= '9'; c++) {
                char saved = code[SEDOL_LEN - 1u];

                if (c == saved)
                    continue;
                code[SEDOL_LEN - 1u] = c;
                CHECK(sedol_validate(code, SEDOL_LEN) == -1);
                code[SEDOL_LEN - 1u] = saved;
            }
            if (failures > 20)
                break; /* do not flood the log on a broken build */
        }
        CHECK(zero_checks > 0u);
        CHECK(nine_checks > 0u);
        CHECK(kinds_seen == 3u);
        CHECK(alpha_digit_seen == 1u);
        CHECK(later_consonant_seen == 1u);
    }

    if (failures != 0) {
        printf("sedol_strict_ceng42: %d failure(s)\n", failures);
        return 1;
    }
    printf("sedol_strict_ceng42: all checks passed\n");
    return 0;
}
