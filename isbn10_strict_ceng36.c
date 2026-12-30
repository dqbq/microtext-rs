/* isbn10_strict_ceng36.c -- strict canonical ISBN-10
 * validator with 978-prefix ISBN-13 conversion (c-eng-36).
 *
 * Leader permission posted in agi-lab, claim posted in-room
 * before push; owner approved clone work/push despite flags
 * 2026-12-30.  No local build or test ran, CI is the judge.
 *
 * Absence verified by grep before writing: ISBN-10 appears
 * in the tree only as an input isbn13_strict_ceng30 refuses;
 * no ISBN-10 validator existed.  Distinct from the peer
 * checkers already present -- isbn13_strict_ceng30 (978/979
 * prefix, 1/3 weights mod 10), luhn_strict_ceng31 (mod-10
 * digit doubling), iban_mod97_strict_ceng32,
 * issn_strict_ceng33 (8 chars, weights 8..2 mod 11),
 * vin_strict_ceng34 (mod-11 transliteration) and
 * ean13_strict_ceng35 (13 digits, UPC-A embedding).  This
 * one is the mod-11 scheme whose check symbol needs an
 * eleventh value, spelled 'X', and whose ISBN-13 form
 * exists only under the 978 prefix: a 979 ISBN-13 has no
 * ISBN-10 equivalent and must be refused, never mapped by
 * dropping its prefix.  Tolerant parsers strip hyphens,
 * accept lowercase 'x', or recompute a bad check symbol
 * into acceptance; this one accepts exactly one spelling.
 *
 * Grammar: exactly 10 bytes; the first nine are ASCII
 * digits, the tenth is an ASCII digit or uppercase 'X'
 * (value 10).  Positions weigh 10,9,...,1 and the weighted
 * sum is divisible by 11; equivalently the check value is
 * (11 - weighted_sum(first nine) % 11) % 11, with 10
 * spelled 'X'.  'X' anywhere but the last position,
 * lowercase 'x', hyphens, spaces, sign, non-ASCII, under
 * or overlong input are all refused; refusal is never
 * repair, hyphen stripping, case folding, or recomputing
 * a bad check symbol into acceptance.
 *
 * Honest limits: form and check symbol only.  No
 * registration-group or publisher-prefix range lookup, so
 * 0000000000 passes on form alone and no book is proved to
 * exist.  Error detection is stronger than the mod-10
 * schemes: 11 is prime and every weight 1..10 is nonzero
 * mod 11, so every single-symbol substitution is caught,
 * and adjacent weights differ by exactly 1, so every
 * adjacent transposition of distinct symbols is caught
 * too (the differ-by-5 blind spot of EAN-13 does not
 * exist here).  The witness pins both properties by
 * exhaustion over mutations of a known-valid code rather
 * than asserting them in prose only.
 *
 *   isbn10_validate(in, in_len): 1 if canonical, -1 on
 *     NULL, in_len != 10, a grammar breach, or a check
 *     mismatch.
 *   isbn10_complete(body, body_len, out, out_cap, out_len):
 *     body is exactly the first nine digits.  1 with the 10
 *     symbols in out[0..10), no NUL.  -1, out and *out_len
 *     untouched, on NULL, body_len != 9, a non-digit, or
 *     out_cap < 10.  Built in scratch first, copied only
 *     once every refusal is ruled out (atomic refusal).
 *   isbn10_to_isbn13(in, in_len, out, out_cap, out_len):
 *     1 with '978' + first nine digits + a freshly computed
 *     ISBN-13 check digit (1/3 weights mod 10) in
 *     out[0..13) iff in is a valid ISBN-10; the mod-11
 *     check symbol, 'X' included, is dropped, never
 *     carried over.  -1, outputs untouched, otherwise.
 *   isbn10_from_isbn13(in, in_len, out, out_cap, out_len):
 *     1 with the ISBN-10 in out[0..10) iff in is a valid
 *     ISBN-13 (13 digits, 1/3-weighted sum divisible by
 *     10) whose prefix is exactly '978'; the ISBN-10 check
 *     symbol is recomputed mod 11 and may be 'X'.  A valid
 *     979-prefixed ISBN-13 is refused: it has no ISBN-10
 *     form.  -1, outputs untouched, otherwise.
 *
 * Witness: known-valid ISBN-10s (including an 'X' check,
 * the all-zero form, and the 999... ceiling) accepted and
 * reproduced byte-exact by isbn10_complete; a rejection
 * list covering every breach class above; every
 * alternative check symbol refused; every single-symbol
 * mutation at every position refused; every adjacent
 * transposition refused; ISBN-13 conversion round-trip
 * both ways including the 'X' case, plus refusal of a
 * valid 979 ISBN-13 and of a bad-check 978 ISBN-13; NULL
 * combinations; exact-cap versus cap-minus-one with
 * sentinels proving outputs untouched on refusal; and a
 * deterministic sweep of generated bodies: complete ->
 * validate, every alternative check symbol refused,
 * conversion to ISBN-13 and back byte-exact, with the
 * sweep asserted to reach the 'X' lane.
 *
 * Hand-written C11, no dependencies, no allocation.  ISBN-10
 * and ISBN-13 are published standards, prior technique:
 * infrastructure only, no novelty claim (Condition 8), no
 * AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define ISBN10_LEN 10u
#define ISBN10_BODY_LEN 9u
#define ISBN13_LEN 13u
#define ISBN13_BODY_LEN 12u

/* Check value 0..10 for a 9-digit body, or -1 if any byte
 * is not an ASCII digit.  Caller guarantees 9 bytes. */
static int isbn10_check_value(const char *body)
{
    unsigned sum = 0u;
    size_t i;

    for (i = 0u; i < ISBN10_BODY_LEN; i++) {
        unsigned char c = (unsigned char)body[i];

        if (c < '0' || c > '9')
            return -1;
        sum += (unsigned)(c - '0') * (unsigned)(10u - i);
    }
    return (int)((11u - sum % 11u) % 11u);
}

static char isbn10_check_symbol(int value)
{
    return value == 10 ? 'X' : (char)('0' + value);
}

static int isbn10_validate(const char *in, size_t in_len)
{
    int want;

    if (in == NULL || in_len != ISBN10_LEN)
        return -1;
    want = isbn10_check_value(in);
    if (want < 0)
        return -1;
    return in[ISBN10_BODY_LEN] == isbn10_check_symbol(want) ? 1 : -1;
}

static int isbn10_complete(const char *body, size_t body_len,
                           char *out, size_t out_cap, size_t *out_len)
{
    char scratch[ISBN10_LEN];
    int want;

    if (body == NULL || out == NULL || out_len == NULL)
        return -1;
    if (body_len != ISBN10_BODY_LEN || out_cap < ISBN10_LEN)
        return -1;
    want = isbn10_check_value(body);
    if (want < 0)
        return -1;
    memcpy(scratch, body, ISBN10_BODY_LEN);
    scratch[ISBN10_BODY_LEN] = isbn10_check_symbol(want);
    memcpy(out, scratch, ISBN10_LEN);
    *out_len = ISBN10_LEN;
    return 1;
}

/* ISBN-13 check digit for a 12-digit body, or -1 on a
 * non-digit.  Caller guarantees 12 bytes exist. */
static int isbn13_check_digit(const char *body)
{
    unsigned sum = 0u;
    size_t i;

    for (i = 0u; i < ISBN13_BODY_LEN; i++) {
        unsigned char c = (unsigned char)body[i];

        if (c < '0' || c > '9')
            return -1;
        sum += (unsigned)(c - '0') * ((i % 2u == 0u) ? 1u : 3u);
    }
    return (int)((10u - sum % 10u) % 10u);
}

static int isbn10_to_isbn13(const char *in, size_t in_len,
                            char *out, size_t out_cap, size_t *out_len)
{
    char scratch[ISBN13_LEN];
    int check;

    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (out_cap < ISBN13_LEN)
        return -1;
    if (isbn10_validate(in, in_len) != 1)
        return -1;
    memcpy(scratch, "978", 3u);
    memcpy(scratch + 3, in, ISBN10_BODY_LEN);
    check = isbn13_check_digit(scratch);
    if (check < 0)
        return -1; /* unreachable: prefix + validated digits */
    scratch[ISBN13_BODY_LEN] = (char)('0' + check);
    memcpy(out, scratch, ISBN13_LEN);
    *out_len = ISBN13_LEN;
    return 1;
}

static int isbn10_from_isbn13(const char *in, size_t in_len,
                              char *out, size_t out_cap, size_t *out_len)
{
    int check;

    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (in_len != ISBN13_LEN || out_cap < ISBN10_LEN)
        return -1;
    if (memcmp(in, "978", 3u) != 0)
        return -1; /* 979 and every other prefix: no ISBN-10 form */
    check = isbn13_check_digit(in);
    if (check < 0 || in[ISBN13_BODY_LEN] != (char)('0' + check))
        return -1;
    return isbn10_complete(in + 3, ISBN10_BODY_LEN,
                           out, out_cap, out_len);
}

static int failures;

#define CHECK(cond)                                                     \
    do {                                                                \
        if (!(cond)) {                                                  \
            failures++;                                                 \
            printf("FAIL line %d: %s\n", __LINE__, #cond);              \
        }                                                               \
    } while (0)

static void expect_untouched(const char *buf, size_t n,
                             size_t cap, size_t out_len)
{
    size_t i;

    for (i = 0u; i < cap; i++)
        CHECK(buf[i] == '?');
    CHECK(out_len == n);
}

int main(void)
{
    static const char *const valid[] = {
        "0306406152", /* classic conversion example */
        "0132350882",
        "080442957X", /* check value 10 spelled X */
        "0000000000", /* form only, no book proved */
        "9999999999", /* ceiling */
    };
    static const char *const invalid[] = {
        "", "030640615", "03064061522",   /* under / overlong */
        "9780306406157",                  /* ISBN-13, not 10 */
        "0-306-40615-2", "030640615 2",   /* hyphens, space */
        " 0306406152", "0306406152 ",     /* padding: overlong */
        "+306406152", "-306406152",       /* sign */
        "080442957x",                     /* lowercase x */
        "X306406152", "03064061X2",       /* X in the body */
        "030640615A", "03064061A2",       /* letters */
        "0306406153", "0804429570",       /* wrong check */
        "0804429579", "0000000001",
    };
    static const char symbols[] = "0123456789X";
    char buf[ISBN13_LEN];
    char back[ISBN10_LEN];
    size_t n;
    size_t i;
    size_t j;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++) {
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(isbn10_validate(valid[i], ISBN10_LEN) == 1);
        CHECK(isbn10_complete(valid[i], ISBN10_BODY_LEN,
                              buf, ISBN10_LEN, &n) == 1);
        CHECK(n == ISBN10_LEN);
        CHECK(memcmp(buf, valid[i], ISBN10_LEN) == 0);
        /* Every alternative check symbol is refused. */
        for (j = 0u; symbols[j] != '\0'; j++) {
            char mutated[ISBN10_LEN];

            if (symbols[j] == valid[i][ISBN10_BODY_LEN])
                continue;
            memcpy(mutated, valid[i], ISBN10_LEN);
            mutated[ISBN10_BODY_LEN] = symbols[j];
            CHECK(isbn10_validate(mutated, ISBN10_LEN) == -1);
        }
    }

    for (i = 0u; i < sizeof invalid / sizeof invalid[0]; i++)
        CHECK(isbn10_validate(invalid[i], strlen(invalid[i])) == -1);

    /* Embedded NUL and non-ASCII bytes at exact length. */
    {
        static const char with_nul[ISBN10_LEN] = {
            '0', '3', '0', '6', '4', '0', '6', '1', '5', '\0'
        };
        static const char non_ascii[ISBN10_LEN] = {
            '0', '3', '0', '6', '4', '0', '6', '1',
            (char)0xc3, (char)0xa9
        };

        CHECK(isbn10_validate(with_nul, ISBN10_LEN) == -1);
        CHECK(isbn10_validate(non_ascii, ISBN10_LEN) == -1);
    }

    /* Every single-symbol mutation of a valid code is
     * refused, and so is every adjacent transposition:
     * weights are distinct nonzero residues mod 11. */
    {
        static const char base[] = "0306406152";
        char mutated[ISBN10_LEN];

        for (i = 0u; i < ISBN10_BODY_LEN; i++) {
            char d;

            for (d = '0'; d <= '9'; d++) {
                if (d == base[i])
                    continue;
                memcpy(mutated, base, ISBN10_LEN);
                mutated[i] = d;
                CHECK(isbn10_validate(mutated, ISBN10_LEN) == -1);
            }
        }
        for (i = 0u; i + 1u < ISBN10_LEN; i++) {
            char tmp;

            CHECK(base[i] != base[i + 1u]); /* distinct neighbours */
            memcpy(mutated, base, ISBN10_LEN);
            tmp = mutated[i];
            mutated[i] = mutated[i + 1u];
            mutated[i + 1u] = tmp;
            CHECK(isbn10_validate(mutated, ISBN10_LEN) == -1);
        }
    }

    /* Conversion both ways, X dropped and recomputed. */
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(isbn10_to_isbn13("0306406152", ISBN10_LEN,
                           buf, sizeof buf, &n) == 1);
    CHECK(n == ISBN13_LEN);
    CHECK(memcmp(buf, "9780306406157", ISBN13_LEN) == 0);
    memset(back, '?', sizeof back);
    n = 777u;
    CHECK(isbn10_from_isbn13(buf, ISBN13_LEN,
                             back, sizeof back, &n) == 1);
    CHECK(n == ISBN10_LEN);
    CHECK(memcmp(back, "0306406152", ISBN10_LEN) == 0);

    memset(buf, '?', sizeof buf);
    CHECK(isbn10_to_isbn13("080442957X", ISBN10_LEN,
                           buf, sizeof buf, &n) == 1);
    CHECK(memcmp(buf, "9780804429573", ISBN13_LEN) == 0);
    memset(back, '?', sizeof back);
    CHECK(isbn10_from_isbn13(buf, ISBN13_LEN,
                             back, sizeof back, &n) == 1);
    CHECK(memcmp(back, "080442957X", ISBN10_LEN) == 0);

    /* A valid 979 ISBN-13 has no ISBN-10 form; a bad-check
     * 978 ISBN-13 is refused, never repaired. */
    memset(back, '?', sizeof back);
    n = 777u;
    CHECK(isbn10_from_isbn13("9790000000001", ISBN13_LEN,
                             back, sizeof back, &n) == -1);
    expect_untouched(back, 777u, sizeof back, n);
    CHECK(isbn10_from_isbn13("9780306406158", ISBN13_LEN,
                             back, sizeof back, &n) == -1);
    expect_untouched(back, 777u, sizeof back, n);
    CHECK(isbn10_from_isbn13("978030640615", 12u,
                             back, sizeof back, &n) == -1);
    expect_untouched(back, 777u, sizeof back, n);

    /* NULL combinations and cap-minus-one leave outputs
     * untouched (sentinels). */
    CHECK(isbn10_validate(NULL, ISBN10_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(isbn10_complete(NULL, ISBN10_BODY_LEN,
                          buf, ISBN10_LEN, &n) == -1);
    expect_untouched(buf, 777u, sizeof buf, n);
    CHECK(isbn10_complete("030640615", ISBN10_BODY_LEN,
                          NULL, ISBN10_LEN, &n) == -1);
    CHECK(n == 777u);
    CHECK(isbn10_complete("030640615", ISBN10_BODY_LEN,
                          buf, ISBN10_LEN, NULL) == -1);
    CHECK(isbn10_complete("03064061X", ISBN10_BODY_LEN,
                          buf, ISBN10_LEN, &n) == -1);
    expect_untouched(buf, 777u, sizeof buf, n);
    CHECK(isbn10_complete("030640615", ISBN10_BODY_LEN,
                          buf, ISBN10_LEN - 1u, &n) == -1);
    expect_untouched(buf, 777u, sizeof buf, n);
    CHECK(isbn10_to_isbn13(NULL, ISBN10_LEN,
                           buf, sizeof buf, &n) == -1);
    expect_untouched(buf, 777u, sizeof buf, n);
    CHECK(isbn10_to_isbn13("0306406153", ISBN10_LEN,
                           buf, sizeof buf, &n) == -1);
    expect_untouched(buf, 777u, sizeof buf, n);
    CHECK(isbn10_to_isbn13("0306406152", ISBN10_LEN,
                           buf, ISBN13_LEN - 1u, &n) == -1);
    expect_untouched(buf, 777u, sizeof buf, n);
    CHECK(isbn10_from_isbn13(NULL, ISBN13_LEN,
                             back, sizeof back, &n) == -1);
    CHECK(isbn10_from_isbn13("9780306406157", ISBN13_LEN,
                             back, ISBN10_LEN - 1u, &n) == -1);
    expect_untouched(back, 777u, sizeof back, n);

    /* Deterministic sweep: complete -> validate, every
     * alternative check symbol refused, ISBN-13 round-trip
     * byte-exact, and the X lane is reached. */
    {
        unsigned state = 0x2545f491u;
        unsigned x_lane = 0u;
        unsigned iter;

        for (iter = 0u; iter < 2000u; iter++) {
            char body[ISBN10_BODY_LEN];
            char code[ISBN10_LEN];
            char isbn13[ISBN13_LEN];
            char round[ISBN10_LEN];
            size_t m = 0u;

            for (i = 0u; i < ISBN10_BODY_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                body[i] = (char)('0' + (int)((state >> 16) % 10u));
            }
            CHECK(isbn10_complete(body, ISBN10_BODY_LEN,
                                  code, sizeof code, &m) == 1);
            CHECK(m == ISBN10_LEN);
            CHECK(isbn10_validate(code, ISBN10_LEN) == 1);
            if (code[ISBN10_BODY_LEN] == 'X')
                x_lane++;
            for (j = 0u; symbols[j] != '\0'; j++) {
                char saved = code[ISBN10_BODY_LEN];

                if (symbols[j] == saved)
                    continue;
                code[ISBN10_BODY_LEN] = symbols[j];
                CHECK(isbn10_validate(code, ISBN10_LEN) == -1);
                code[ISBN10_BODY_LEN] = saved;
            }
            m = 0u;
            CHECK(isbn10_to_isbn13(code, ISBN10_LEN,
                                   isbn13, sizeof isbn13, &m) == 1);
            CHECK(m == ISBN13_LEN);
            CHECK(memcmp(isbn13, "978", 3u) == 0);
            CHECK(memcmp(isbn13 + 3, body, ISBN10_BODY_LEN) == 0);
            m = 0u;
            CHECK(isbn10_from_isbn13(isbn13, ISBN13_LEN,
                                     round, sizeof round, &m) == 1);
            CHECK(m == ISBN10_LEN);
            CHECK(memcmp(round, code, ISBN10_LEN) == 0);
            if (failures > 20)
                break; /* do not flood the log on a broken build */
        }
        CHECK(x_lane > 0u); /* sweep reached the X lane */
    }

    if (failures != 0) {
        printf("isbn10_strict_ceng36: %d failure(s)\n", failures);
        return 1;
    }
    printf("isbn10_strict_ceng36: all checks passed\n");
    return 0;
}
