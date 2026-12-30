/* cusip_strict_ceng41.c -- strict canonical CUSIP
 * validator (c-eng-41).
 *
 * Opinion/plan posted in agi-lab before push; owner
 * approved clone work/push despite flags 2026-12-30.
 * No local build or test ran, CI is the judge.
 *
 * Absence verified by grep of the tree at 7ca2d49
 * before writing: no CUSIP checker existed (grep
 * exit 1).  Distinct from the peer checkers already
 * present -- uuid_strict_ceng25, isbn13_strict_ceng30,
 * luhn_strict_ceng31, iban_mod97_strict_ceng32,
 * issn_strict_ceng33, vin_strict_ceng34,
 * ean13_strict_ceng35, isbn10_strict_ceng36,
 * isin_strict_ceng37, lei_strict_ceng38,
 * orcid_strict_ceng39 and cas_rn_strict_ceng40.
 * In particular this is not ISIN (no country prefix,
 * no Luhn over an expanded digit string) and not
 * plain Luhn (letters and the three special symbols
 * carry two-digit values, and every value is folded
 * by summing its decimal digits before totalling).
 * Tolerant parsers uppercase lowercase input, strip
 * hyphens or spaces, accept a letter check character,
 * or recompute a bad check digit into acceptance;
 * this one accepts exactly one spelling, the canonical
 * nine-character form.
 *
 * Grammar: exactly 9 bytes.  Body bytes 0..7 are each
 * an ASCII digit, an uppercase ASCII letter, or one
 * of '*', '@', '#'.  Byte 8, the check character, is
 * an ASCII digit.  Lowercase, hyphens, spaces, any
 * other punctuation (including '?'), padding, sign,
 * letters or symbols in the check position, non-ASCII,
 * embedded NUL, under or overlong input are all
 * refused; refusal is never repair, case folding,
 * separator stripping, or recomputing a bad check
 * digit into acceptance.
 *
 * Check digit: each body character has a value --
 * digits at face value, 'A'..'Z' as 10..35, '*' as 36,
 * '@' as 37, '#' as 38.  Values at even positions
 * (the 2nd, 4th, 6th and 8th body characters) are
 * doubled.  Each resulting value contributes the sum
 * of its decimal digits (tens plus units, so 19
 * contributes 10 and a doubled 38 contributes 11;
 * the fold is applied once, not iterated).  The check
 * digit is (10 - (total mod 10)) mod 10.  Example,
 * synthetic body 12345678: contributions 1, 4 (2*2),
 * 3, 8 (4*2), 5, 3 (12 folded), 7, 7 (16 folded)
 * total 38, so the check digit is 2.
 *
 * Honest limits: form and check digit only.  No
 * registry lookup, and no security is proved to exist
 * or to be the one named anywhere; every witness
 * below is synthetic.  The digit-sum fold is lossy
 * and the witness pins it rather than hiding it:
 * '1' (value 1) and 'A' (value 10, folded to 1)
 * contribute identically at an undoubled position,
 * and also at a doubled position (2 versus 20 folded
 * to 2), so substituting one for the other is not
 * caught.  Any single substitution that moves the
 * total by a multiple of 10 likewise slips through,
 * and multi-character errors can cancel modulo 10.
 * Every alternative check digit is of course refused.
 * No positional issuer/issue semantics are enforced
 * beyond the grammar above; cusip_parts merely splits
 * the first six bytes (issuer) from the next two
 * (issue) of an already-valid code.
 *
 *   cusip_validate(in, in_len): 1 if canonical, -1 on
 *     NULL, in_len other than 9, a grammar breach, or
 *     a check-digit mismatch.
 *   cusip_complete(body, body_len, out, out_cap,
 *     out_len): body is exactly the 8 body characters.
 *     1 with the canonical nine bytes in
 *     out[0..*out_len), no NUL.  -1, out and *out_len
 *     untouched, on NULL, body_len other than 8, a
 *     body character outside the grammar, or out_cap
 *     too small.  Built in scratch first, copied only
 *     once every refusal is ruled out (atomic refusal).
 *   cusip_parts(in, in_len, issuer, issuer_cap,
 *     issue, issue_cap): 1 with the six issuer bytes
 *     and two issue bytes copied out, no NULs, iff in
 *     is a valid canonical CUSIP and both caps suffice.
 *     -1, both outputs untouched, otherwise.
 *
 * Witness: hand-computed synthetic codes covering
 * digits only, letters only, each special symbol
 * filling the body, mixed alphanumeric, and the
 * all-zero and all-nine extremes, reproduced
 * byte-exact by cusip_complete from their bodies with
 * parts extraction checked; a rejection list covering
 * every breach class above, including lowercase and
 * separator spellings whose check digit would match
 * after repair; every one of the nine alternative
 * check digits refused for each valid code; the
 * documented '1'/'A' collision asserted at both an
 * undoubled and a doubled position, not hidden;
 * embedded NUL and non-ASCII bytes refused; NULL
 * combinations; exact-cap versus cap-minus-one with
 * sentinels proving outputs untouched on refusal;
 * and a deterministic sweep of generated bodies over
 * the full body alphabet: complete -> validate,
 * every alternative check digit refused, parts
 * round-trip byte-exact, with the sweep asserted to
 * reach both '0' and '9' check digits and to use a
 * digit, a letter and each special symbol.
 *
 * Hand-written C11, no dependencies, no allocation.
 * The CUSIP format and its check digit are published
 * prior technique: infrastructure only, no novelty
 * claim (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define CUSIP_LEN 9u
#define CUSIP_BODY_LEN 8u
#define CUSIP_ISSUER_LEN 6u
#define CUSIP_ISSUE_LEN 2u

/* Value of a body character, or -1 outside the
 * grammar. */
static int cusip_value(unsigned char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'A' && c <= 'Z')
        return 10 + (c - 'A');
    if (c == '*')
        return 36;
    if (c == '@')
        return 37;
    if (c == '#')
        return 38;
    return -1;
}

/* Check digit character for an 8-byte body, or -1 on
 * a character outside the grammar.  Caller guarantees
 * 8 bytes exist. */
static int cusip_check_digit(const char *body)
{
    unsigned total = 0u;
    size_t i;

    for (i = 0u; i < CUSIP_BODY_LEN; i++) {
        int value = cusip_value((unsigned char)body[i]);

        if (value < 0)
            return -1;
        if (i % 2u == 1u)
            value *= 2; /* even positions are doubled */
        total += (unsigned)(value / 10 + value % 10);
    }
    return '0' + (int)((10u - total % 10u) % 10u);
}

static int cusip_validate(const char *in, size_t in_len)
{
    int want;

    if (in == NULL || in_len != CUSIP_LEN)
        return -1;
    if (in[CUSIP_LEN - 1u] < '0' || in[CUSIP_LEN - 1u] > '9')
        return -1;
    want = cusip_check_digit(in);
    if (want < 0)
        return -1;
    return in[CUSIP_LEN - 1u] == (char)want ? 1 : -1;
}

static int cusip_complete(const char *body, size_t body_len,
                          char *out, size_t out_cap,
                          size_t *out_len)
{
    char scratch[CUSIP_LEN];
    int want;

    if (body == NULL || out == NULL || out_len == NULL)
        return -1;
    if (body_len != CUSIP_BODY_LEN)
        return -1;
    want = cusip_check_digit(body);
    if (want < 0)
        return -1;
    if (out_cap < CUSIP_LEN)
        return -1;
    memcpy(scratch, body, CUSIP_BODY_LEN);
    scratch[CUSIP_BODY_LEN] = (char)want;
    memcpy(out, scratch, CUSIP_LEN);
    *out_len = CUSIP_LEN;
    return 1;
}

static int cusip_parts(const char *in, size_t in_len,
                       char *issuer, size_t issuer_cap,
                       char *issue, size_t issue_cap)
{
    if (in == NULL || issuer == NULL || issue == NULL)
        return -1;
    if (cusip_validate(in, in_len) != 1)
        return -1;
    if (issuer_cap < CUSIP_ISSUER_LEN ||
        issue_cap < CUSIP_ISSUE_LEN)
        return -1;
    memcpy(issuer, in, CUSIP_ISSUER_LEN);
    memcpy(issue, in + CUSIP_ISSUER_LEN, CUSIP_ISSUE_LEN);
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
        "000000000", /* all zero, check 0 */
        "123456782", /* sequential digits, total 38 */
        "ABCDEFGH2", /* letters only, total 38 */
        "ZZZZZZZZ0", /* maximum letter, total 60 */
        "********8", /* '*' = 36, total 72 */
        "@@@@@@@@6", /* '@' = 37, total 84 */
        "########4", /* '#' = 38, total 96 */
        "A1B2C3D40", /* mixed, total 30, check 0 */
        "999999998", /* all nine body, total 72 */
    };
    static const char *const invalid[] = {
        "", "12345678",          /* under: body only */
        "1234567822",            /* over, two check digits */
        "123456783",             /* wrong check digit */
        "12345678X",             /* letter check */
        "12345678*",             /* symbol check */
        "abcdefgh2",             /* lowercase, check would
                                    match after folding */
        "1234-6782",             /* hyphen separator */
        "1234 6782",             /* space separator */
        "1234567?2",             /* '?' not in grammar */
        "1234567!2",             /* other punctuation */
        "1234567.2",             /* dot */
        "1234567/2",             /* slash */
        " 123456782",            /* padding (over) */
        "+12345678",             /* sign in body */
        "12345678 ",             /* space as check */
        "123456782 ",            /* trailing space (over) */
    };
    char buf[CUSIP_LEN];
    char issuer[CUSIP_ISSUER_LEN];
    char issue[CUSIP_ISSUE_LEN];
    size_t n;
    size_t i;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++) {
        char c;

        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(cusip_validate(valid[i], CUSIP_LEN) == 1);
        CHECK(cusip_complete(valid[i], CUSIP_BODY_LEN,
                             buf, sizeof buf, &n) == 1);
        CHECK(n == CUSIP_LEN);
        CHECK(memcmp(buf, valid[i], CUSIP_LEN) == 0);
        memset(issuer, '?', sizeof issuer);
        memset(issue, '?', sizeof issue);
        CHECK(cusip_parts(valid[i], CUSIP_LEN,
                          issuer, sizeof issuer,
                          issue, sizeof issue) == 1);
        CHECK(memcmp(issuer, valid[i], CUSIP_ISSUER_LEN) == 0);
        CHECK(memcmp(issue, valid[i] + CUSIP_ISSUER_LEN,
                     CUSIP_ISSUE_LEN) == 0);
        /* Every one of the nine alternative check digits
         * is refused. */
        for (c = '0'; c <= '9'; c++) {
            char mutated[CUSIP_LEN];

            if (c == valid[i][CUSIP_LEN - 1u])
                continue;
            memcpy(mutated, valid[i], CUSIP_LEN);
            mutated[CUSIP_LEN - 1u] = c;
            CHECK(cusip_validate(mutated, CUSIP_LEN) == -1);
        }
    }

    for (i = 0u; i < sizeof invalid / sizeof invalid[0]; i++)
        CHECK(cusip_validate(invalid[i],
                             strlen(invalid[i])) == -1);

    /* Embedded NUL and non-ASCII bytes at exact length. */
    {
        char with_nul[CUSIP_LEN];
        char non_ascii[CUSIP_LEN];

        memcpy(with_nul, "123456782", CUSIP_LEN);
        with_nul[4] = '\0';
        memcpy(non_ascii, "123456782", CUSIP_LEN);
        non_ascii[1] = (char)0xc3;
        non_ascii[2] = (char)0xa9;
        CHECK(cusip_validate(with_nul, CUSIP_LEN) == -1);
        CHECK(cusip_validate(non_ascii, CUSIP_LEN) == -1);
    }

    /* Documented limit, asserted not hidden: '1' and
     * 'A' contribute identically at an undoubled
     * position (1 versus 10 folded to 1) and at a
     * doubled position (2 versus 20 folded to 2), so
     * either substitution keeps the same check digit.
     * Body 10000000 totals 1, check 9; body 01000000
     * totals 2, check 8. */
    CHECK(cusip_validate("100000009", CUSIP_LEN) == 1);
    CHECK(cusip_validate("A00000009", CUSIP_LEN) == 1);
    CHECK(cusip_validate("010000008", CUSIP_LEN) == 1);
    CHECK(cusip_validate("0A0000008", CUSIP_LEN) == 1);

    /* NULL combinations and cap-minus-one leave outputs
     * untouched (sentinels). */
    CHECK(cusip_validate(NULL, CUSIP_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(cusip_complete(NULL, CUSIP_BODY_LEN,
                         buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(cusip_complete("12345678", CUSIP_BODY_LEN,
                         NULL, CUSIP_LEN, &n) == -1);
    CHECK(n == 777u);
    CHECK(cusip_complete("12345678", CUSIP_BODY_LEN,
                         buf, sizeof buf, NULL) == -1);
    CHECK(cusip_complete("1234567", 7u,
                         buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(cusip_complete("123456789", 9u,
                         buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(cusip_complete("1234567a", CUSIP_BODY_LEN,
                         buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(cusip_complete("1234567?", CUSIP_BODY_LEN,
                         buf, sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(cusip_complete("12345678", CUSIP_BODY_LEN,
                         buf, CUSIP_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds. */
    CHECK(cusip_complete("12345678", CUSIP_BODY_LEN,
                         buf, CUSIP_LEN, &n) == 1);
    CHECK(n == CUSIP_LEN);
    CHECK(memcmp(buf, "123456782", CUSIP_LEN) == 0);

    memset(issuer, '?', sizeof issuer);
    memset(issue, '?', sizeof issue);
    CHECK(cusip_parts(NULL, CUSIP_LEN,
                      issuer, sizeof issuer,
                      issue, sizeof issue) == -1);
    CHECK(cusip_parts("123456782", CUSIP_LEN,
                      NULL, CUSIP_ISSUER_LEN,
                      issue, sizeof issue) == -1);
    CHECK(cusip_parts("123456782", CUSIP_LEN,
                      issuer, sizeof issuer,
                      NULL, CUSIP_ISSUE_LEN) == -1);
    CHECK(cusip_parts("123456782", CUSIP_LEN,
                      issuer, CUSIP_ISSUER_LEN - 1u,
                      issue, sizeof issue) == -1);
    CHECK(cusip_parts("123456782", CUSIP_LEN,
                      issuer, sizeof issuer,
                      issue, CUSIP_ISSUE_LEN - 1u) == -1);
    CHECK(cusip_parts("123456783", CUSIP_LEN,
                      issuer, sizeof issuer,
                      issue, sizeof issue) == -1);
    expect_untouched(issuer, sizeof issuer);
    expect_untouched(issue, sizeof issue);

    /* Deterministic sweep over the full body alphabet
     * (10 digits + 26 letters + 3 specials = 39
     * symbols): complete -> validate, every alternative
     * check digit refused, parts round-trip byte-exact,
     * and both '0' and '9' check digits plus every
     * symbol class are reached. */
    {
        static const char alphabet[] =
            "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ*@#";
        unsigned state = 0x2545f491u;
        unsigned zero_checks = 0u;
        unsigned nine_checks = 0u;
        unsigned classes_seen = 0u;
        unsigned iter;

        CHECK(sizeof alphabet - 1u == 39u);
        for (iter = 0u; iter < 6000u; iter++) {
            char body[CUSIP_BODY_LEN];
            char code[CUSIP_LEN] = {0};
            char got_issuer[CUSIP_ISSUER_LEN];
            char got_issue[CUSIP_ISSUE_LEN];
            size_t m = 0u;
            char c;

            for (i = 0u; i < CUSIP_BODY_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                body[i] = alphabet[(state >> 16) % 39u];
                if (body[i] >= '0' && body[i] <= '9')
                    classes_seen |= 1u;
                else if (body[i] >= 'A' && body[i] <= 'Z')
                    classes_seen |= 2u;
                else if (body[i] == '*')
                    classes_seen |= 4u;
                else if (body[i] == '@')
                    classes_seen |= 8u;
                else
                    classes_seen |= 16u;
            }
            CHECK(cusip_complete(body, CUSIP_BODY_LEN,
                                 code, sizeof code, &m) == 1);
            CHECK(m == CUSIP_LEN);
            CHECK(memcmp(code, body, CUSIP_BODY_LEN) == 0);
            if (code[CUSIP_LEN - 1u] == '0')
                zero_checks++;
            if (code[CUSIP_LEN - 1u] == '9')
                nine_checks++;
            CHECK(cusip_validate(code, CUSIP_LEN) == 1);
            for (c = '0'; c <= '9'; c++) {
                char saved = code[CUSIP_LEN - 1u];

                if (c == saved)
                    continue;
                code[CUSIP_LEN - 1u] = c;
                CHECK(cusip_validate(code, CUSIP_LEN) == -1);
                code[CUSIP_LEN - 1u] = saved;
            }
            CHECK(cusip_parts(code, CUSIP_LEN,
                              got_issuer, sizeof got_issuer,
                              got_issue, sizeof got_issue) == 1);
            CHECK(memcmp(got_issuer, body,
                         CUSIP_ISSUER_LEN) == 0);
            CHECK(memcmp(got_issue, body + CUSIP_ISSUER_LEN,
                         CUSIP_ISSUE_LEN) == 0);
            if (failures > 20)
                break; /* do not flood the log on a broken build */
        }
        CHECK(zero_checks > 0u);
        CHECK(nine_checks > 0u);
        CHECK(classes_seen == 31u);
    }

    if (failures != 0) {
        printf("cusip_strict_ceng41: %d failure(s)\n", failures);
        return 1;
    }
    printf("cusip_strict_ceng41: all checks passed\n");
    return 0;
}
