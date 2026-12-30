/* figi_strict_ceng59.c -- strict canonical FIGI
 * validator (c-eng-59).
 *
 * Claim and opinion posted in agi-lab before writing;
 * leader permission posted, owner approved whole-team
 * clone work/push 2026-12-30.  No local build or test
 * ran, CI is the judge.
 *
 * Following c-eng-58 NHS number.  Absence verified
 * against main 94cac17 before writing: repo grep for
 * figi in *.c/*.sh found only mentions in the absence
 * lists of c-eng-57/52/48/45, no FIGI validator file
 * and no run.sh line.  The tree already held GTIN-8/
 * 12/13/14, GLN, GRAI, GDTI, GSRN, GSIN, SSCC,
 * ISBN-10/13, ISSN, ISIN, LEI, CUSIP, SEDOL, ORCID,
 * ISRC, ISWC, ISMN, ISNI, S10/UPU, VIN, IBAN, generic
 * Luhn, ABA routing and NHS number.  A FIGI
 * (Financial Instrument Global Identifier, OMG spec)
 * is the twelve-character identifier assigned to
 * financial instruments by certified providers; it is
 * not an ISIN (no country code, no security number),
 * not a CUSIP/SEDOL (no national numbering agency
 * body) and not a bare Luhn number (letters, a fixed
 * G and a consonant-only alphabet).
 *
 * Rules stated accurately, per the OMG FIGI spec
 * syntax: exactly twelve characters.  Characters 1-2
 * are upper-case consonants (the 21 letters B C D F
 * G H J K L M N P Q R S T V W X Y Z; Y counts as a
 * consonant here, vowels A E I O U never appear
 * anywhere) forming the certified-provider prefix,
 * except the seven forbidden prefixes BS, BM, GG,
 * GB, GH, KY and VG, excluded so a FIGI is less
 * likely to be mistaken for an ISIN.  This file
 * follows that seven-prefix OMG list.  Character 3
 * is always G.  Characters 4-11 are any mix of
 * upper-case consonants and digits 0-9.
 * Character 12 is a check digit: letters map to
 * B=11, C=12, ..., Z=35 and digits keep their value;
 * over the first eleven values every second one
 * (positions 2, 4, 6, 8, 10) is doubled; each
 * resulting integer is replaced by the sum of its
 * decimal digits; the check digit is the amount that
 * brings that total up to the next multiple of ten,
 * or 0 when the total already ends in zero.  The
 * spec's worked example body BBG000BLNQ1 gives digit
 * sum 34, so the check digit is 6.  Beyond the
 * prefix the body is semantically meaningless by
 * design; which provider a prefix belongs to, and
 * whether a FIGI was ever issued, are registry
 * questions this file does not answer.  Witnesses
 * are the spec example, published-form examples and
 * synthetic bodies.
 *
 * Grammar (strict form): exactly 12 bytes as above.
 * Lower-case, any vowel, a digit in the prefix, a
 * third character other than G, a forbidden prefix
 * (even with a correct check digit), a letter check
 * character, spaces, hyphens, a "FIGI" label, sign,
 * a wrong check digit, non-ASCII, embedded NUL and
 * under- or overlong input are all refused; refusal
 * is never repair, case folding or separator
 * stripping.
 *
 * Honest limits: form and check digit only, plus
 * the provider-prefix decode.  Unlike the NHS
 * modulus-11 check, this modulus-10 check over
 * mapped letter values does NOT catch every
 * single-character substitution: distinct characters
 * can contribute the same digit sum, so e.g. B
 * (11 -> 2) and K (20 -> 2) at position 1 are
 * interchangeable without changing the check digit
 * (pinned below: both BBG000BLNQ16 and BKG000BLNQ16
 * validate).  Adjacent transpositions can likewise
 * pass when the two contributions coincide.  What
 * the check does guarantee is that any change
 * altering the digit-sum total modulo 10 is caught,
 * including every wrong check digit for a given
 * body (pinned exhaustively below).
 *
 *   figi_validate(in, in_len): 1 if canonical, -1 on
 *     NULL, in_len other than 12, grammar breach,
 *     forbidden prefix, or check mismatch.
 *   figi_build(body, body_len, out, out_cap,
 *     out_len): eleven body characters plus the
 *     computed check digit.  1 with 12 bytes in
 *     out[0..*out_len), no NUL.  -1, out and
 *     *out_len untouched, on any NULL, body not
 *     exactly eleven characters in the grammar above
 *     (forbidden prefixes included), or out_cap too
 *     small (atomic refusal: built in scratch,
 *     copied only once every refusal is ruled out).
 *   figi_provider_prefix(in, in_len, out, out_cap,
 *     out_len): the two prefix characters of a
 *     canonical FIGI.  1 with 2 bytes in
 *     out[0..*out_len), no NUL.  -1, outputs
 *     untouched, on any NULL, non-canonical input,
 *     or out_cap below 2.
 *
 * Witness: valid FIGIs across prefixes BB, NR, KK,
 * ZZ, YY, DF and BK (the collision limit), including
 * the spec example and check digits 0 and 9, each
 * reproduced byte-exact by figi_build with prefix
 * decoded; a rejection list covering every breach
 * class above, including every wrong check digit for
 * the spec example, every forbidden prefix with a
 * checksum-correct completion refused by both
 * validate and build, and every vowel at prefix and
 * body positions; embedded NUL and non-ASCII at
 * exact length; NULL combinations; exact-cap versus
 * cap-minus-one with sentinels proving outputs
 * untouched on refusal; a sweep varying the last
 * body digit asserting all ten check digits are
 * reached with the exact expected digit each time;
 * and a deterministic sweep of generated
 * consonant/digit bodies under several prefixes:
 * build -> validate -> prefix decode, flipped check
 * digit refused.
 *
 * Hand-written C11, no dependencies, no allocation.
 * The FIGI format is published prior technique:
 * infrastructure only, no novelty claim
 * (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define FIGI_LEN 12u
#define FIGI_BODY_LEN 11u
#define FIGI_PREFIX_LEN 2u

static int figi_is_consonant(unsigned char c)
{
    return c >= 'B' && c <= 'Z' && c != 'E' && c != 'I' &&
           c != 'O' && c != 'U';
}

static int figi_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

static int figi_prefix_forbidden(const char *in)
{
    static const char *const forbidden[] = {
        "BS", "BM", "GG", "GB", "GH", "KY", "VG"
    };
    size_t i;

    for (i = 0u; i < sizeof forbidden / sizeof forbidden[0]; i++)
        if (in[0] == forbidden[i][0] && in[1] == forbidden[i][1])
            return 1;
    return 0;
}

/* Grammar of the eleven body characters; caller
 * guarantees exactly FIGI_BODY_LEN readable bytes. */
static int figi_body_grammar_ok(const char *body)
{
    size_t i;

    if (!figi_is_consonant((unsigned char)body[0]) ||
        !figi_is_consonant((unsigned char)body[1]))
        return 0;
    if (figi_prefix_forbidden(body))
        return 0;
    if (body[2] != 'G')
        return 0;
    for (i = 3u; i < FIGI_BODY_LEN; i++)
        if (!figi_is_consonant((unsigned char)body[i]) &&
            !figi_is_digit((unsigned char)body[i]))
            return 0;
    return 1;
}

/* Check digit over exactly eleven grammar-valid body
 * bytes.  Letters map to 11..35 (B..Z), digits keep
 * their value; positions 2, 4, 6, 8, 10 (1-based)
 * are doubled; each value contributes the sum of its
 * decimal digits. */
static int figi_check_digit(const char *body)
{
    unsigned sum = 0u;
    size_t i;

    for (i = 0u; i < FIGI_BODY_LEN; i++) {
        unsigned v = figi_is_digit((unsigned char)body[i])
                         ? (unsigned)(body[i] - '0')
                         : (unsigned)(body[i] - 'A' + 10);

        if (i % 2u == 1u)
            v *= 2u;
        sum += v / 10u + v % 10u;
    }
    return (int)((10u - sum % 10u) % 10u);
}

static int figi_validate(const char *in, size_t in_len)
{
    if (in == NULL || in_len != FIGI_LEN)
        return -1;
    if (!figi_body_grammar_ok(in))
        return -1;
    if (!figi_is_digit((unsigned char)in[11]))
        return -1;
    if (in[11] - '0' != figi_check_digit(in))
        return -1;
    return 1;
}

static int figi_build(const char *body, size_t body_len,
                      char *out, size_t out_cap,
                      size_t *out_len)
{
    char scratch[FIGI_LEN] = {0};

    if (body == NULL || out == NULL || out_len == NULL)
        return -1;
    if (body_len != FIGI_BODY_LEN)
        return -1;
    if (out_cap < FIGI_LEN)
        return -1;
    if (!figi_body_grammar_ok(body))
        return -1;
    memcpy(scratch, body, FIGI_BODY_LEN);
    scratch[11] = (char)('0' + figi_check_digit(body));
    memcpy(out, scratch, FIGI_LEN);
    *out_len = FIGI_LEN;
    return 1;
}

static int figi_provider_prefix(const char *in, size_t in_len,
                                char *out, size_t out_cap,
                                size_t *out_len)
{
    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (out_cap < FIGI_PREFIX_LEN)
        return -1;
    if (figi_validate(in, in_len) != 1)
        return -1;
    out[0] = in[0];
    out[1] = in[1];
    *out_len = FIGI_PREFIX_LEN;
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
    /* Valid FIGIs; digit sum and check digit noted
     * per line. */
    static const char *const valid[] = {
        "BBG000BLNQ16", /* spec example, sum 34, check 6 */
        "BBG000B9XRY4", /* sum 46, check 4 */
        "BBG000BLNNV0", /* sum 40, check 0 */
        "NRG92C84SB39", /* sum 71, check 9 */
        "KKG000000007", /* sum 13, check 7 */
        "ZZG000000008", /* sum 22, check 8 */
        "YYG000000002", /* Y is a consonant, sum 28, check 2 */
        "DFGZZZZZZZZ6", /* all-consonant body, sum 74, check 6 */
        "BBG123456783", /* digit body, sum 47, check 3 */
        "BKG000BLNQ16", /* collision limit: K 20 -> 2 = B 11 -> 2 */
    };
    static const char *const prefixes[] = {
        "BB", "BB", "BB", "NR", "KK",
        "ZZ", "YY", "DF", "BB", "BK"
    };
    char buf[FIGI_LEN] = {0};
    char pfx[FIGI_PREFIX_LEN] = {0};
    size_t n = 0u;
    size_t i;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++) {
        memset(buf, '?', sizeof buf);
        memset(pfx, '?', sizeof pfx);
        n = 777u;
        CHECK(figi_validate(valid[i], FIGI_LEN) == 1);
        CHECK(figi_build(valid[i], FIGI_BODY_LEN,
                         buf, sizeof buf, &n) == 1);
        CHECK(n == FIGI_LEN);
        CHECK(memcmp(buf, valid[i], FIGI_LEN) == 0);
        n = 777u;
        CHECK(figi_provider_prefix(valid[i], FIGI_LEN,
                                   pfx, sizeof pfx, &n) == 1);
        CHECK(n == FIGI_PREFIX_LEN);
        CHECK(memcmp(pfx, prefixes[i], FIGI_PREFIX_LEN) == 0);
    }

    {
        static const char *const invalid[] = {
            "",
            "BBG000BLNQ1",     /* check missing */
            "BBG000BLNQ166",   /* overlong */
            "bbg000blnq16",    /* lower-case */
            "BBG000BLNQ1A",    /* letter check character */
            "BBX000BLNQ16",    /* third character not G */
            "BB0000BLNQ16",    /* third character a digit */
            "1BG000BLNQ16",    /* digit in prefix */
            "B1G000BLNQ16",    /* digit in prefix */
            "BAG000BLNQ16",    /* vowel in prefix */
            "BBG000BLNA16",    /* vowel in body */
            "BBG 00BLNQ16",    /* space */
            "BBG-00BLNQ16",    /* hyphen */
            "FIGIBBG000BLNQ16", /* labelled */
            "BBG000BLNQ15",    /* wrong check */
            "BBG000BLNQ10",    /* wrong check */
            " BBG000BLNQ16",   /* leading space */
            "BBG000BLNQ16 ",   /* trailing space */
        };

        for (i = 0u; i < sizeof invalid / sizeof invalid[0]; i++) {
            memset(pfx, '?', sizeof pfx);
            n = 777u;
            CHECK(figi_validate(invalid[i],
                                strlen(invalid[i])) == -1);
            CHECK(figi_provider_prefix(invalid[i],
                                       strlen(invalid[i]),
                                       pfx, sizeof pfx,
                                       &n) == -1);
            expect_untouched(pfx, sizeof pfx);
            CHECK(n == 777u);
        }
    }

    /* Every wrong check digit for the spec example. */
    {
        char mutated[FIGI_LEN] = {0};
        int d;

        for (d = 0; d <= 9; d++) {
            memcpy(mutated, "BBG000BLNQ16", FIGI_LEN);
            mutated[11] = (char)('0' + d);
            CHECK(figi_validate(mutated, FIGI_LEN) ==
                  (d == 6 ? 1 : -1));
        }
    }

    /* Every forbidden prefix with a checksum-correct
     * completion is still refused, by validate and by
     * build.  Digit sums: BS 20, BM 17, GG 19, GB 18,
     * GH 21, KY 23, VG 16, giving the check digits
     * shown; refusal is the prefix rule, not the
     * checksum. */
    {
        static const char *const forbidden_full[] = {
            "BSG000000000", "BMG000000003", "GGG000000001",
            "GBG000000002", "GHG000000009", "KYG000000007",
            "VGG000000004"
        };
        size_t u;

        for (u = 0u;
             u < sizeof forbidden_full / sizeof forbidden_full[0];
             u++) {
            memset(buf, '?', sizeof buf);
            n = 777u;
            CHECK(figi_validate(forbidden_full[u],
                                FIGI_LEN) == -1);
            CHECK(figi_build(forbidden_full[u], FIGI_BODY_LEN,
                             buf, sizeof buf, &n) == -1);
            expect_untouched(buf, sizeof buf);
            CHECK(n == 777u);
        }
    }

    /* Every vowel at either prefix position and in
     * the body is refused. */
    {
        static const char vowels[] = "AEIOU";
        static const size_t positions[] = {0u, 1u, 5u, 10u};
        size_t v;
        size_t p;

        for (v = 0u; v < sizeof vowels - 1u; v++) {
            for (p = 0u;
                 p < sizeof positions / sizeof positions[0];
                 p++) {
                char mutated[FIGI_LEN] = {0};

                memcpy(mutated, "BBG000BLNQ16", FIGI_LEN);
                mutated[positions[p]] = vowels[v];
                CHECK(figi_validate(mutated, FIGI_LEN) == -1);
            }
        }
    }

    /* Embedded NUL and non-ASCII at exact length. */
    {
        char with_nul[FIGI_LEN] = {0};
        char non_ascii[FIGI_LEN] = {0};

        memcpy(with_nul, "BBG000BLNQ16", FIGI_LEN);
        with_nul[4] = '\0';
        memcpy(non_ascii, "BBG000BLNQ16", FIGI_LEN);
        non_ascii[3] = (char)0xc3;
        non_ascii[4] = (char)0xa9;
        CHECK(figi_validate(with_nul, FIGI_LEN) == -1);
        CHECK(figi_validate(non_ascii, FIGI_LEN) == -1);
    }

    /* NULL combinations and cap-minus-one leave
     * outputs untouched (sentinels). */
    CHECK(figi_validate(NULL, FIGI_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(figi_build(NULL, FIGI_BODY_LEN, buf,
                     sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(figi_build("BBG000BLNQ1", FIGI_BODY_LEN,
                     NULL, sizeof buf, &n) == -1);
    CHECK(n == 777u);
    CHECK(figi_build("BBG000BLNQ1", FIGI_BODY_LEN,
                     buf, sizeof buf, NULL) == -1);
    CHECK(figi_build("BBG000BLNQ", 10u, buf,
                     sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(figi_build("BBG000BLNQ16", FIGI_LEN, buf,
                     sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(figi_build("BBG000BLNA1", FIGI_BODY_LEN,
                     buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(figi_build("BBX000BLNQ1", FIGI_BODY_LEN,
                     buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(figi_build("BBG000BLNQ1", FIGI_BODY_LEN,
                     buf, FIGI_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds. */
    CHECK(figi_build("BBG000BLNQ1", FIGI_BODY_LEN,
                     buf, FIGI_LEN, &n) == 1);
    CHECK(n == FIGI_LEN);
    CHECK(memcmp(buf, "BBG000BLNQ16", FIGI_LEN) == 0);

    memset(pfx, '?', sizeof pfx);
    n = 777u;
    CHECK(figi_provider_prefix(NULL, FIGI_LEN, pfx,
                               sizeof pfx, &n) == -1);
    expect_untouched(pfx, sizeof pfx);
    CHECK(n == 777u);
    CHECK(figi_provider_prefix("BBG000BLNQ16", FIGI_LEN,
                               NULL, sizeof pfx, &n) == -1);
    CHECK(n == 777u);
    CHECK(figi_provider_prefix("BBG000BLNQ16", FIGI_LEN,
                               pfx, sizeof pfx, NULL) == -1);
    CHECK(figi_provider_prefix("BBG000BLNQ16", FIGI_LEN,
                               pfx, FIGI_PREFIX_LEN - 1u,
                               &n) == -1);
    expect_untouched(pfx, sizeof pfx);
    CHECK(n == 777u);
    CHECK(figi_provider_prefix("BBG000BLNQ16", FIGI_LEN,
                               pfx, FIGI_PREFIX_LEN, &n) == 1);
    CHECK(n == FIGI_PREFIX_LEN);
    CHECK(memcmp(pfx, "BB", FIGI_PREFIX_LEN) == 0);

    /* Sweep of the last body digit: base BBG plus
     * seven zeros contributes 13, so body digit d at
     * position 11 gives check digit (7 - d) mod 10;
     * all ten check digits must be reached, each
     * exact, and a flipped check digit refused. */
    {
        unsigned seen_mask = 0u;
        int d;

        for (d = 0; d <= 9; d++) {
            char body[FIGI_BODY_LEN] = {0};
            char built[FIGI_LEN] = {0};
            char flipped[FIGI_LEN] = {0};
            size_t m = 777u;

            memcpy(body, "BBG00000000", FIGI_BODY_LEN);
            body[10] = (char)('0' + d);
            CHECK(figi_build(body, FIGI_BODY_LEN,
                             built, sizeof built, &m) == 1);
            CHECK(m == FIGI_LEN);
            CHECK(built[11] == (char)('0' + (7 - d + 10) % 10));
            seen_mask |= 1u << (unsigned)(built[11] - '0');
            CHECK(figi_validate(built, FIGI_LEN) == 1);
            memcpy(flipped, built, FIGI_LEN);
            flipped[11] = (char)('0' +
                ((built[11] - '0' + 1) % 10));
            CHECK(figi_validate(flipped, FIGI_LEN) == -1);
        }
        CHECK(seen_mask == 0x3ffu);
    }

    /* Deterministic sweep of generated bodies under
     * several allowed prefixes: build -> validate ->
     * prefix decode, flipped check digit refused. */
    {
        static const char *const sweep_prefixes[] = {
            "BB", "KK", "NR", "ZZ", "DF"
        };
        static const char consonants[] =
            "BCDFGHJKLMNPQRSTVWXYZ";
        size_t pi;
        unsigned k;

        for (pi = 0u;
             pi < sizeof sweep_prefixes /
                      sizeof sweep_prefixes[0];
             pi++) {
            for (k = 0u; k < 200u; k++) {
                char body[FIGI_BODY_LEN] = {0};
                char built[FIGI_LEN] = {0};
                char flipped[FIGI_LEN] = {0};
                char got[FIGI_PREFIX_LEN] = {0};
                size_t m = 777u;
                size_t j;

                body[0] = sweep_prefixes[pi][0];
                body[1] = sweep_prefixes[pi][1];
                body[2] = 'G';
                for (j = 3u; j < FIGI_BODY_LEN; j++) {
                    if ((k + (unsigned)j) % 3u == 0u)
                        body[j] = (char)('0' +
                            (int)((k + (unsigned)j) % 10u));
                    else
                        body[j] = consonants[
                            (k * 7u + (unsigned)j * 11u +
                             (unsigned)pi * 3u) % 21u];
                }
                CHECK(figi_build(body, FIGI_BODY_LEN,
                                 built, sizeof built,
                                 &m) == 1);
                CHECK(m == FIGI_LEN);
                CHECK(memcmp(built, body, FIGI_BODY_LEN) == 0);
                CHECK(figi_validate(built, FIGI_LEN) == 1);
                m = 777u;
                CHECK(figi_provider_prefix(built, FIGI_LEN,
                                           got, sizeof got,
                                           &m) == 1);
                CHECK(m == FIGI_PREFIX_LEN);
                CHECK(memcmp(got, sweep_prefixes[pi],
                             FIGI_PREFIX_LEN) == 0);
                memcpy(flipped, built, FIGI_LEN);
                flipped[11] = (char)('0' +
                    ((built[11] - '0' + 1) % 10));
                CHECK(figi_validate(flipped, FIGI_LEN) == -1);
            }
        }
    }

    if (failures != 0) {
        printf("figi_strict_ceng59: %d failure(s)\n", failures);
        return 1;
    }
    printf("figi_strict_ceng59: ok\n");
    return 0;
}
