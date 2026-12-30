/* sscc_strict_ceng47.c -- strict canonical SSCC
 * (Serial Shipping Container Code, GS1 General
 * Specifications) validator (c-eng-47).
 *
 * Opinion and claim posted in agi-lab before
 * writing; leader permission #2969, owner approved
 * clone work/push despite flags 2026-12-30.  The
 * clone was flagged, so it was read as plain text
 * only and this file is pushed via the GitHub API
 * non-force, preserving peer lines.  No local build
 * or test ran, CI is the judge.
 *
 * Absence verified against main head 8e127f0 before
 * writing: grep -i for SSCC over *.c/*.sh returned
 * 0 files (GLN likewise 0).  The named candidates
 * were already present -- isbn13 ceng30, isbn10
 * ceng36, issn ceng33, orcid ceng39, isrc ceng44,
 * iswc ceng45, ismn ceng46 -- and DOI, though
 * unguarded, has no check digit and a variable
 * suffix, a poor strict-canonical fit, so none was
 * duplicated.  SSCC is distinct from peer identifier
 * validators: eighteen digits identifying a logistic
 * unit (a pallet/carton as shipped, not a product,
 * work, recording or publication), an extension
 * digit, a GS1 company prefix plus serial reference
 * whose split is variable-length, and the GS1
 * modulus-10 check digit.  Over the seventeen body
 * digits the weights are 3,1,3,1,... from the left
 * (equivalently the rightmost body digit weighs 3,
 * alternating leftwards, the GS1 rule for every
 * length): C = (10 - (S mod 10)) mod 10.  Because
 * the body length is odd, the weight phase is the
 * opposite of the thirteen-digit ISMN/EAN case.
 * Tolerant parsers strip spaces/hyphens or accept
 * the "(00)" application-identifier prefix used in
 * barcodes; this one accepts exactly one spelling,
 * the canonical eighteen-byte stored form.
 *
 * Grammar (strict form): exactly 18 bytes.
 *   [0]      extension digit, '0'..'9'.
 *   [1..17)  GS1 company prefix and serial
 *            reference, sixteen ASCII digits,
 *            leading zeros kept; their split is
 *            not in the code.
 *   [17]     check digit per the formula above.
 * Spaces, hyphens, the "SSCC" label, the "(00)"
 * barcode prefix, padding, sign, a letter among the
 * digits, a wrong check digit, non-ASCII, embedded
 * NUL, under or overlong input are all refused;
 * refusal is never repair or separator stripping.
 * Whether a company prefix is allocated, or a
 * serial actually issued, is a registry question
 * this file deliberately does not answer.
 *
 * Honest limits: form and check digit only.  The
 * 3/1 weights are coprime to 10, so every single
 * digit substitution is caught (pinned exhaustively
 * below), but an adjacent transposition whose
 * digits differ by 5 leaves the weighted sum
 * unchanged modulo 10 (weight difference 2,
 * 2*5 = 0 mod 10) and is NOT caught; the witness
 * pins that characterisation rather than hiding it.
 * The company-prefix/serial split cannot be
 * recovered from the eighteen digits without the
 * GS1 prefix tables, so the rendering below groups
 * only the extension and check digits --
 * X-XXXXXXXXXXXXXXXX-C -- and does not claim to be
 * the official variable grouping.  No registry
 * lookup, no proof a logistic unit exists; every
 * witness below is synthetic.
 *
 *   sscc_validate(in, in_len): 1 if canonical, -1
 *     on NULL, in_len other than 18, grammar
 *     breach, or check-digit mismatch.
 *   sscc_build(body, body_len, out, out_cap,
 *     out_len): seventeen body digits (extension,
 *     prefix, serial) + computed check digit.  1
 *     with eighteen bytes in out[0..*out_len), no
 *     NUL.  -1, out and *out_len untouched, on any
 *     NULL, body not exactly seventeen digits, or
 *     out_cap too small (atomic refusal: built in
 *     scratch, copied only once every refusal is
 *     ruled out).
 *   sscc_format_display(in, in_len, out, out_cap,
 *     out_len): renders a canonical code as the
 *     twenty-byte extension-grouped form
 *     X-XXXXXXXXXXXXXXXX-C.  Same atomic-refusal
 *     contract; the grouped form itself is NOT
 *     accepted by sscc_validate.
 *
 * Witness: synthetic valid codes (all-zero and
 * all-nine bodies, sequential body, check digit 0),
 * reproduced byte-exact by sscc_build and rendered
 * byte-exact by sscc_format_display; a rejection
 * list covering every breach class above, including
 * grouped, spaced, labelled and "(00)"-prefixed
 * spellings and every wrong check digit for one
 * code; embedded NUL and non-ASCII at exact length;
 * the check-digit limits asserted (exhaustive
 * single-substitution refusal at every position,
 * exhaustive adjacent-transposition characterisation
 * over the whole code, plus a concrete undetected
 * transposition); NULL combinations; exact-cap
 * versus cap-minus-one with sentinels proving
 * outputs untouched on refusal; and a deterministic
 * sweep of generated bodies: build -> validate ->
 * display shape (separators at 1/18, fields at
 * their offsets), flipped check digit refused,
 * sweep asserted to reach check digits 0 and 9.
 *
 * Hand-written C11, no dependencies, no allocation.
 * The SSCC format is published prior technique:
 * infrastructure only, no novelty claim
 * (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define SSCC_LEN 18u
#define SSCC_BODY_LEN 17u
#define SSCC_DISPLAY_LEN 20u

static int sscc_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

/* Check digit over exactly seventeen digit bytes at
 * body.  Caller guarantees digits.  Weights
 * 3,1,3,1,... from the left, so the rightmost body
 * digit weighs 3 (the GS1 rule). */
static int sscc_check_digit(const char *body)
{
    unsigned sum = 0u;
    size_t i;

    for (i = 0u; i < SSCC_BODY_LEN; i++)
        sum += ((i % 2u == 0u) ? 3u : 1u) *
               (unsigned)(body[i] - '0');
    return (int)((10u - (sum % 10u)) % 10u);
}

static int sscc_validate(const char *in, size_t in_len)
{
    size_t i;

    if (in == NULL || in_len != SSCC_LEN)
        return -1;
    for (i = 0u; i < SSCC_LEN; i++)
        if (!sscc_is_digit((unsigned char)in[i]))
            return -1;
    if (in[17] - '0' != sscc_check_digit(in))
        return -1;
    return 1;
}

static int sscc_build(const char *body, size_t body_len,
                      char *out, size_t out_cap,
                      size_t *out_len)
{
    char scratch[SSCC_LEN] = {0};
    size_t i;

    if (body == NULL || out == NULL || out_len == NULL)
        return -1;
    if (body_len != SSCC_BODY_LEN)
        return -1;
    if (out_cap < SSCC_LEN)
        return -1;
    for (i = 0u; i < SSCC_BODY_LEN; i++)
        if (!sscc_is_digit((unsigned char)body[i]))
            return -1;
    memcpy(scratch, body, SSCC_BODY_LEN);
    scratch[17] = (char)('0' + sscc_check_digit(body));
    memcpy(out, scratch, SSCC_LEN);
    *out_len = SSCC_LEN;
    return 1;
}

static int sscc_format_display(const char *in,
                               size_t in_len, char *out,
                               size_t out_cap,
                               size_t *out_len)
{
    char scratch[SSCC_DISPLAY_LEN] = {0};

    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (sscc_validate(in, in_len) != 1)
        return -1;
    if (out_cap < SSCC_DISPLAY_LEN)
        return -1;
    scratch[0] = in[0];
    scratch[1] = '-';
    memcpy(scratch + 2u, in + 1u, 16u);
    scratch[18] = '-';
    scratch[19] = in[17];
    memcpy(out, scratch, SSCC_DISPLAY_LEN);
    *out_len = SSCC_DISPLAY_LEN;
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
    /* Synthetic valid codes; sums S over the
     * seventeen body digits noted per line. */
    static const char *const valid[] = {
        "006141411234567890", /* S=140, C=0 */
        "000000000000000000", /* all-zero body, C=0 */
        "999999999999999995", /* all-nine body, S=315 */
        "123456789012345675", /* sequential, S=155 */
        "100000000000000007", /* S=3, C=7 */
    };
    static const char *const display[] = {
        "0-0614141123456789-0",
        "0-0000000000000000-0",
        "9-9999999999999999-5",
        "1-2345678901234567-5",
        "1-0000000000000000-7",
    };
    char buf[SSCC_DISPLAY_LEN] = {0};
    size_t n = 0u;
    size_t i;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++) {
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(sscc_validate(valid[i], SSCC_LEN) == 1);
        CHECK(sscc_build(valid[i], SSCC_BODY_LEN,
                         buf, SSCC_LEN, &n) == 1);
        CHECK(n == SSCC_LEN);
        CHECK(memcmp(buf, valid[i], SSCC_LEN) == 0);
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(sscc_format_display(valid[i], SSCC_LEN,
                                  buf, sizeof buf,
                                  &n) == 1);
        CHECK(n == SSCC_DISPLAY_LEN);
        CHECK(memcmp(buf, display[i],
                     SSCC_DISPLAY_LEN) == 0);
        /* The grouped form is not the stored form. */
        CHECK(sscc_validate(display[i],
                            SSCC_DISPLAY_LEN) == -1);
    }

    {
        static const char *const invalid[] = {
            "",
            "00614141123456789",   /* check missing */
            "0061414112345678900", /* overlong */
            "0-0614141123456789-0", /* grouped form */
            "(00)006141411234567890", /* barcode AI */
            "00006141411234567890", /* AI digits bare */
            "00614141 1234567890", /* spaced (over) */
            "SSCC006141411234567890", /* labelled */
            "00614141123456789A",  /* letter check */
            "0061414112345678A0",  /* letter in body */
            "006141411234567891",  /* wrong check */
            "006141411234567899",  /* wrong check */
            "+06141411234567890",  /* sign prefix */
            "006141411234567890 ", /* trailing space */
            " 006141411234567890", /* padding (over) */
            "00614141-1234567890", /* hyphen in body */
        };

        for (i = 0u;
             i < sizeof invalid / sizeof invalid[0]; i++)
            CHECK(sscc_validate(invalid[i],
                                strlen(invalid[i])) == -1);
    }

    /* Every wrong check digit for one code. */
    {
        char mutated[SSCC_LEN] = {0};
        int d;

        for (d = 0; d <= 9; d++) {
            memcpy(mutated, "006141411234567890",
                   SSCC_LEN);
            mutated[17] = (char)('0' + d);
            CHECK(sscc_validate(mutated, SSCC_LEN) ==
                  (d == 0 ? 1 : -1));
        }
    }

    /* Embedded NUL and non-ASCII at exact length. */
    {
        char with_nul[SSCC_LEN] = {0};
        char non_ascii[SSCC_LEN] = {0};

        memcpy(with_nul, "006141411234567890",
               SSCC_LEN);
        with_nul[6] = '\0';
        memcpy(non_ascii, "006141411234567890",
               SSCC_LEN);
        non_ascii[4] = (char)0xc3;
        non_ascii[5] = (char)0xa9;
        CHECK(sscc_validate(with_nul, SSCC_LEN) == -1);
        CHECK(sscc_validate(non_ascii, SSCC_LEN) == -1);
    }

    /* Documented strength, asserted: weights 3 and
     * 1 are coprime to 10, so EVERY single-digit
     * substitution at any of the eighteen positions,
     * extension digit included, is refused. */
    {
        size_t pos;
        int d;

        for (pos = 0u; pos < SSCC_LEN; pos++) {
            for (d = 0; d <= 9; d++) {
                char mutated[SSCC_LEN] = {0};

                memcpy(mutated, "006141411234567890",
                       SSCC_LEN);
                mutated[pos] = (char)('0' + d);
                CHECK(sscc_validate(mutated, SSCC_LEN) ==
                      ((char)('0' + d) ==
                               "006141411234567890"[pos]
                           ? 1
                           : -1));
            }
        }
    }

    /* Documented limit, asserted not hidden: an
     * adjacent transposition anywhere in the code
     * is undetected exactly when the two digits
     * differ by 0 or 5.  Concrete case: extension
     * and next digit 05 transposed to 50 keeps
     * check digit 5. */
    CHECK(sscc_validate("050000000000000005",
                        SSCC_LEN) == 1);
    CHECK(sscc_validate("500000000000000005",
                        SSCC_LEN) == 1);
    {
        size_t pos;

        for (pos = 0u; pos < SSCC_LEN - 1u; pos++) {
            char mutated[SSCC_LEN] = {0};
            char tmp;
            int diff;

            memcpy(mutated, "006141411234567890",
                   SSCC_LEN);
            tmp = mutated[pos];
            mutated[pos] = mutated[pos + 1u];
            mutated[pos + 1u] = tmp;
            diff = mutated[pos] - mutated[pos + 1u];
            if (diff < 0)
                diff = -diff;
            CHECK(sscc_validate(mutated, SSCC_LEN) ==
                  ((diff == 0 || diff == 5) ? 1 : -1));
        }
    }

    /* NULL combinations and cap-minus-one leave
     * outputs untouched (sentinels). */
    CHECK(sscc_validate(NULL, SSCC_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(sscc_build(NULL, SSCC_BODY_LEN, buf,
                     SSCC_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(sscc_build("00614141123456789", SSCC_BODY_LEN,
                     NULL, SSCC_LEN, &n) == -1);
    CHECK(n == 777u);
    CHECK(sscc_build("00614141123456789", SSCC_BODY_LEN,
                     buf, SSCC_LEN, NULL) == -1);
    CHECK(sscc_build("0061414112345678", 16u, buf,
                     SSCC_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(sscc_build("006141411234567890", 18u, buf,
                     SSCC_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(sscc_build("0061414112345678A", SSCC_BODY_LEN,
                     buf, SSCC_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(sscc_build("00614141123456789", SSCC_BODY_LEN,
                     buf, SSCC_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds. */
    CHECK(sscc_build("00614141123456789", SSCC_BODY_LEN,
                     buf, SSCC_LEN, &n) == 1);
    CHECK(n == SSCC_LEN);
    CHECK(memcmp(buf, "006141411234567890",
                 SSCC_LEN) == 0);

    /* Display refusals are atomic too. */
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(sscc_format_display(NULL, SSCC_LEN, buf,
                              sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(sscc_format_display("006141411234567891",
                              SSCC_LEN, buf,
                              sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(sscc_format_display("006141411234567890",
                              SSCC_LEN, buf,
                              SSCC_DISPLAY_LEN - 1u,
                              &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(sscc_format_display("006141411234567890",
                              SSCC_LEN, buf,
                              SSCC_DISPLAY_LEN, &n) == 1);
    CHECK(n == SSCC_DISPLAY_LEN);
    CHECK(memcmp(buf, "0-0614141123456789-0",
                 SSCC_DISPLAY_LEN) == 0);

    /* Deterministic sweep over generated bodies:
     * build -> validate -> display shape, flipped
     * check digit refused, reaching check 0 and 9. */
    {
        unsigned state = 0x2545f491u;
        unsigned seen_check[10] = {0};
        unsigned iter;

        for (iter = 0u; iter < 6000u; iter++) {
            char body[SSCC_BODY_LEN] = {0};
            char code[SSCC_LEN] = {0};
            char shown[SSCC_DISPLAY_LEN] = {0};
            size_t m = 0u;
            size_t k = 0u;

            for (i = 0u; i < SSCC_BODY_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                body[i] =
                    (char)('0' + (state >> 16) % 10u);
            }

            CHECK(sscc_build(body, SSCC_BODY_LEN, code,
                             sizeof code, &m) == 1);
            CHECK(m == SSCC_LEN);
            CHECK(memcmp(code, body, SSCC_BODY_LEN) == 0);
            CHECK(code[17] - '0' ==
                  sscc_check_digit(body));
            seen_check[code[17] - '0']++;
            CHECK(sscc_validate(code, SSCC_LEN) == 1);
            code[17] = (char)('0' +
                              (code[17] - '0' + 1) % 10);
            CHECK(sscc_validate(code, SSCC_LEN) == -1);
            code[17] = (char)('0' +
                              (code[17] - '0' + 9) % 10);
            CHECK(sscc_validate(code, SSCC_LEN) == 1);
            CHECK(sscc_format_display(code, SSCC_LEN,
                                      shown, sizeof shown,
                                      &k) == 1);
            CHECK(k == SSCC_DISPLAY_LEN);
            CHECK(shown[0] == code[0] && shown[1] == '-');
            CHECK(shown[18] == '-');
            CHECK(memcmp(shown + 2u, code + 1u, 16u) == 0);
            CHECK(shown[19] == code[17]);
            CHECK(sscc_validate(shown,
                                SSCC_DISPLAY_LEN) == -1);
            if (failures > 20)
                break; /* do not flood the log */
        }
        CHECK(seen_check[0] > 0u);
        CHECK(seen_check[9] > 0u);
    }

    if (failures != 0) {
        printf("sscc_strict_ceng47: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("sscc_strict_ceng47: all checks passed\n");
    return 0;
}
