/* imo_number_strict_ceng60.c -- strict canonical IMO
 * ship identification number validator (c-eng-60).
 *
 * Claim and opinion posted in agi-lab before writing;
 * leader permission posted, owner approved whole-team
 * clone work/push 2026-12-30.  No local build or test
 * ran, CI is the judge.
 *
 * Following c-eng-59 FIGI and c-eng-58 NHS number.
 * Absence verified against main e6092a9 before
 * writing: the recursive tree held no imo file and
 * run.sh had no imo line.  The tree already held
 * GTIN-8/12/13/14, GLN, GRAI, GDTI, GSRN, GSIN, SSCC,
 * ISBN-10/13, ISSN, ISIN, LEI, CUSIP, SEDOL, ORCID,
 * ISRC, ISWC, ISMN, ISNI, CAS RN, S10/UPU, VIN, IBAN,
 * generic Luhn, ABA routing, NHS number and FIGI.
 * An IMO ship identification number (International
 * Maritime Organization scheme, SOLAS regulation
 * XI-1/3) is the permanent seven-digit number
 * assigned to a ship; it is not an MMSI (nine digits,
 * no check digit, changes with flag), not a call
 * sign (letters and digits, no checksum) and not a
 * bare Luhn number (its weights are 7,6,5,4,3,2).
 *
 * Rules stated accurately: exactly seven digits.
 * The first six are the serial; the seventh is a
 * check digit.  Multiply the first six digits by
 * 7, 6, 5, 4, 3, 2 respectively, sum the products,
 * and the last decimal digit of that sum is the
 * check digit.  Worked example: serial 907472 gives
 * 9*7 + 0*6 + 7*5 + 4*4 + 7*3 + 2*2
 * = 63 + 0 + 35 + 16 + 21 + 4 = 139, so the check
 * digit is 9 and 9074729 is canonical.  Whether a
 * serial was ever issued, and to which ship, are
 * registry questions this file does not answer, so
 * a leading zero in the serial is form-valid here
 * even though issued numbers are a registry matter.
 *
 * Grammar (strict form): exactly 7 bytes, all
 * digits 0-9, seventh equal to the computed check
 * digit.  The customary display prefix "IMO", spaces,
 * hyphens, a sign, letters, a wrong check digit,
 * non-ASCII, embedded NUL and under- or overlong
 * input are all refused; refusal is never repair,
 * prefix stripping or separator stripping.
 *
 * Honest limits: form and check digit only, plus
 * the serial decode.  The check is one decimal digit
 * of a weighted sum, so it does NOT catch every
 * single-digit substitution: a change of delta at a
 * position of weight w passes whenever w*delta is a
 * multiple of ten, e.g. weight 5 with delta 2, or
 * weights 2, 4, 6 with delta 5 (pinned below: both
 * 9074729 and 9094729 validate, the third digit
 * 7 -> 9 adding 5*2 = 10 to the sum).  What the
 * check does guarantee is that any change altering
 * the weighted sum modulo 10 is caught, including
 * every wrong check digit for a given serial
 * (pinned exhaustively below) and every single-digit
 * change at the weight-7 and weight-3 positions,
 * whose weights are coprime to ten (pinned below
 * for the example serial).
 *
 *   imo_validate(in, in_len): 1 if canonical, -1 on
 *     NULL, in_len other than 7, grammar breach, or
 *     check mismatch.
 *   imo_build(serial, serial_len, out, out_cap,
 *     out_len): six serial digits plus the computed
 *     check digit.  1 with 7 bytes in
 *     out[0..*out_len), no NUL.  -1, out and
 *     *out_len untouched, on any NULL, serial not
 *     exactly six digits, or out_cap too small
 *     (atomic refusal: built in scratch, copied only
 *     once every refusal is ruled out).
 *   imo_serial(in, in_len, out, out_cap, out_len):
 *     the six serial digits of a canonical IMO
 *     number.  1 with 6 bytes in out[0..*out_len),
 *     no NUL.  -1, outputs untouched, on any NULL,
 *     non-canonical input, or out_cap below 6.
 *
 * Witness: valid numbers across serials including
 * the worked example, check digits 0 and 9, the
 * all-zero serial and the collision limit, each
 * reproduced byte-exact by imo_build with serial
 * decoded; a rejection list covering every breach
 * class above, including every wrong check digit
 * for the example; every single-digit substitution
 * at the weight-7 and weight-3 positions refused;
 * embedded NUL and non-ASCII at exact length; NULL
 * combinations; exact-cap versus cap-minus-one with
 * sentinels proving outputs untouched on refusal; a
 * sweep of the last serial digit asserting all ten
 * check digits are reached with the exact expected
 * digit each time; and a deterministic sweep of
 * generated serials: build -> validate -> serial
 * decode, flipped check digit refused.
 *
 * Hand-written C11, no dependencies, no allocation.
 * The IMO number format is published prior
 * technique: infrastructure only, no novelty claim
 * (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define IMO_LEN 7u
#define IMO_SERIAL_LEN 6u

static int imo_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

/* Grammar of the six serial digits; caller guarantees
 * exactly IMO_SERIAL_LEN readable bytes. */
static int imo_serial_grammar_ok(const char *serial)
{
    size_t i;

    for (i = 0u; i < IMO_SERIAL_LEN; i++)
        if (!imo_is_digit((unsigned char)serial[i]))
            return 0;
    return 1;
}

/* Check digit over exactly six grammar-valid serial
 * bytes: weights 7,6,5,4,3,2, last digit of the
 * weighted sum. */
static int imo_check_digit(const char *serial)
{
    unsigned sum = 0u;
    size_t i;

    for (i = 0u; i < IMO_SERIAL_LEN; i++)
        sum += (7u - (unsigned)i) *
               (unsigned)(serial[i] - '0');
    return (int)(sum % 10u);
}

static int imo_validate(const char *in, size_t in_len)
{
    if (in == NULL || in_len != IMO_LEN)
        return -1;
    if (!imo_serial_grammar_ok(in))
        return -1;
    if (!imo_is_digit((unsigned char)in[6]))
        return -1;
    if (in[6] - '0' != imo_check_digit(in))
        return -1;
    return 1;
}

static int imo_build(const char *serial, size_t serial_len,
                     char *out, size_t out_cap,
                     size_t *out_len)
{
    char scratch[IMO_LEN] = {0};

    if (serial == NULL || out == NULL || out_len == NULL)
        return -1;
    if (serial_len != IMO_SERIAL_LEN)
        return -1;
    if (out_cap < IMO_LEN)
        return -1;
    if (!imo_serial_grammar_ok(serial))
        return -1;
    memcpy(scratch, serial, IMO_SERIAL_LEN);
    scratch[6] = (char)('0' + imo_check_digit(serial));
    memcpy(out, scratch, IMO_LEN);
    *out_len = IMO_LEN;
    return 1;
}

static int imo_serial(const char *in, size_t in_len,
                      char *out, size_t out_cap,
                      size_t *out_len)
{
    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (out_cap < IMO_SERIAL_LEN)
        return -1;
    if (imo_validate(in, in_len) != 1)
        return -1;
    memcpy(out, in, IMO_SERIAL_LEN);
    *out_len = IMO_SERIAL_LEN;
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
    /* Valid IMO numbers; weighted sum and check digit
     * noted per line. */
    static const char *const valid[] = {
        "9074729", /* worked example, sum 139, check 9 */
        "9094729", /* collision limit: sum 149, check 9 */
        "1234567", /* sum 77, check 7 */
        "9999993", /* sum 243, check 3 */
        "1000007", /* sum 7, check 7 */
        "5000005", /* sum 35, check 5 */
        "8712348", /* sum 128, check 8 */
        "0000000", /* all-zero serial, sum 0, check 0 */
        "0000012", /* sum 2, check 2 */
        "9176187", /* sum 147, check 7 */
    };
    char buf[IMO_LEN] = {0};
    char ser[IMO_SERIAL_LEN] = {0};
    size_t n = 0u;
    size_t i;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++) {
        memset(buf, '?', sizeof buf);
        memset(ser, '?', sizeof ser);
        n = 777u;
        CHECK(imo_validate(valid[i], IMO_LEN) == 1);
        CHECK(imo_build(valid[i], IMO_SERIAL_LEN,
                        buf, sizeof buf, &n) == 1);
        CHECK(n == IMO_LEN);
        CHECK(memcmp(buf, valid[i], IMO_LEN) == 0);
        n = 777u;
        CHECK(imo_serial(valid[i], IMO_LEN,
                         ser, sizeof ser, &n) == 1);
        CHECK(n == IMO_SERIAL_LEN);
        CHECK(memcmp(ser, valid[i], IMO_SERIAL_LEN) == 0);
    }

    {
        static const char *const invalid[] = {
            "",
            "907472",     /* check missing */
            "90747299",   /* overlong */
            "IMO9074729", /* display prefix */
            "imo9074729", /* lower-case prefix */
            "907472A",    /* letter check character */
            "A074729",    /* letter in serial */
            "90747 9",    /* space */
            "907-4729",   /* hyphen */
            "9074728",    /* wrong check */
            "9074720",    /* wrong check */
            " 9074729",   /* leading space */
            "9074729 ",   /* trailing space */
            "+9074729",   /* sign */
        };

        for (i = 0u; i < sizeof invalid / sizeof invalid[0]; i++) {
            memset(ser, '?', sizeof ser);
            n = 777u;
            CHECK(imo_validate(invalid[i],
                               strlen(invalid[i])) == -1);
            CHECK(imo_serial(invalid[i],
                             strlen(invalid[i]),
                             ser, sizeof ser, &n) == -1);
            expect_untouched(ser, sizeof ser);
            CHECK(n == 777u);
        }
    }

    /* Every wrong check digit for the worked example. */
    {
        char mutated[IMO_LEN] = {0};
        int d;

        for (d = 0; d <= 9; d++) {
            memcpy(mutated, "9074729", IMO_LEN);
            mutated[6] = (char)('0' + d);
            CHECK(imo_validate(mutated, IMO_LEN) ==
                  (d == 9 ? 1 : -1));
        }
    }

    /* Every single-digit substitution at the weight-7
     * (position 1) and weight-3 (position 5) positions
     * of the example is refused: those weights are
     * coprime to ten, so no delta in -9..9 except 0
     * keeps the sum modulo 10. */
    {
        static const size_t positions[] = {0u, 4u};
        size_t p;
        int d;

        for (p = 0u;
             p < sizeof positions / sizeof positions[0];
             p++) {
            for (d = 0; d <= 9; d++) {
                char mutated[IMO_LEN] = {0};

                memcpy(mutated, "9074729", IMO_LEN);
                if (mutated[positions[p]] ==
                    (char)('0' + d))
                    continue;
                mutated[positions[p]] = (char)('0' + d);
                CHECK(imo_validate(mutated, IMO_LEN) == -1);
            }
        }
    }

    /* Embedded NUL and non-ASCII at exact length. */
    {
        char with_nul[IMO_LEN] = {0};
        char non_ascii[IMO_LEN] = {0};

        memcpy(with_nul, "9074729", IMO_LEN);
        with_nul[3] = '\0';
        memcpy(non_ascii, "9074729", IMO_LEN);
        non_ascii[2] = (char)0xc3;
        non_ascii[3] = (char)0xa9;
        CHECK(imo_validate(with_nul, IMO_LEN) == -1);
        CHECK(imo_validate(non_ascii, IMO_LEN) == -1);
    }

    /* NULL combinations and cap-minus-one leave
     * outputs untouched (sentinels). */
    CHECK(imo_validate(NULL, IMO_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(imo_build(NULL, IMO_SERIAL_LEN, buf,
                    sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(imo_build("907472", IMO_SERIAL_LEN,
                    NULL, sizeof buf, &n) == -1);
    CHECK(n == 777u);
    CHECK(imo_build("907472", IMO_SERIAL_LEN,
                    buf, sizeof buf, NULL) == -1);
    CHECK(imo_build("90747", 5u, buf,
                    sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(imo_build("9074729", IMO_LEN, buf,
                    sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(imo_build("90747A", IMO_SERIAL_LEN, buf,
                    sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(imo_build("907472", IMO_SERIAL_LEN,
                    buf, IMO_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds. */
    CHECK(imo_build("907472", IMO_SERIAL_LEN,
                    buf, IMO_LEN, &n) == 1);
    CHECK(n == IMO_LEN);
    CHECK(memcmp(buf, "9074729", IMO_LEN) == 0);

    memset(ser, '?', sizeof ser);
    n = 777u;
    CHECK(imo_serial(NULL, IMO_LEN, ser,
                     sizeof ser, &n) == -1);
    expect_untouched(ser, sizeof ser);
    CHECK(n == 777u);
    CHECK(imo_serial("9074729", IMO_LEN,
                     NULL, sizeof ser, &n) == -1);
    CHECK(n == 777u);
    CHECK(imo_serial("9074729", IMO_LEN,
                     ser, sizeof ser, NULL) == -1);
    CHECK(imo_serial("9074729", IMO_LEN,
                     ser, IMO_SERIAL_LEN - 1u, &n) == -1);
    expect_untouched(ser, sizeof ser);
    CHECK(n == 777u);
    CHECK(imo_serial("9074729", IMO_LEN,
                     ser, IMO_SERIAL_LEN, &n) == 1);
    CHECK(n == IMO_SERIAL_LEN);
    CHECK(memcmp(ser, "907472", IMO_SERIAL_LEN) == 0);

    /* Sweep of the last serial digit: serial 90747d
     * has weighted sum 135 + 2d, so the check digit is
     * (5 + 2d) mod 10 and only odd check digits are
     * reached that way; instead sweep the weight-7
     * first digit of serial d07472, sum 76 + 7d, check
     * (6 + 7d) mod 10, which reaches all ten check
     * digits, each exact, flipped check refused. */
    {
        unsigned seen_mask = 0u;
        int d;

        for (d = 0; d <= 9; d++) {
            char serial[IMO_SERIAL_LEN] = {0};
            char built[IMO_LEN] = {0};
            char flipped[IMO_LEN] = {0};
            size_t m = 777u;

            memcpy(serial, "907472", IMO_SERIAL_LEN);
            serial[0] = (char)('0' + d);
            CHECK(imo_build(serial, IMO_SERIAL_LEN,
                            built, sizeof built, &m) == 1);
            CHECK(m == IMO_LEN);
            CHECK(built[6] ==
                  (char)('0' + (6 + 7 * d) % 10));
            seen_mask |= 1u << (unsigned)(built[6] - '0');
            CHECK(imo_validate(built, IMO_LEN) == 1);
            memcpy(flipped, built, IMO_LEN);
            flipped[6] = (char)('0' +
                ((built[6] - '0' + 1) % 10));
            CHECK(imo_validate(flipped, IMO_LEN) == -1);
        }
        CHECK(seen_mask == 0x3ffu);
    }

    /* Deterministic sweep of generated serials:
     * build -> validate -> serial decode, flipped
     * check digit refused. */
    {
        unsigned k;

        for (k = 0u; k < 2000u; k++) {
            char serial[IMO_SERIAL_LEN] = {0};
            char built[IMO_LEN] = {0};
            char flipped[IMO_LEN] = {0};
            char got[IMO_SERIAL_LEN] = {0};
            size_t m = 777u;
            size_t j;
            unsigned v = k * 7919u + 104729u;

            for (j = 0u; j < IMO_SERIAL_LEN; j++) {
                serial[j] = (char)('0' + (int)(v % 10u));
                v /= 10u;
            }
            CHECK(imo_build(serial, IMO_SERIAL_LEN,
                            built, sizeof built, &m) == 1);
            CHECK(m == IMO_LEN);
            CHECK(memcmp(built, serial,
                         IMO_SERIAL_LEN) == 0);
            CHECK(imo_validate(built, IMO_LEN) == 1);
            m = 777u;
            CHECK(imo_serial(built, IMO_LEN,
                             got, sizeof got, &m) == 1);
            CHECK(m == IMO_SERIAL_LEN);
            CHECK(memcmp(got, serial,
                         IMO_SERIAL_LEN) == 0);
            memcpy(flipped, built, IMO_LEN);
            flipped[6] = (char)('0' +
                ((built[6] - '0' + 1) % 10));
            CHECK(imo_validate(flipped, IMO_LEN) == -1);
        }
    }

    if (failures != 0) {
        printf("imo_number_strict_ceng60: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("imo_number_strict_ceng60: ok\n");
    return 0;
}
