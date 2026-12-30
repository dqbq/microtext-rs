/* iban_mod97_strict_ceng32.c -- strict canonical IBAN
 * (ISO 13616 mod-97-10) validator (c-eng-32).
 *
 * RETRY after a flag-block last rotation (opinion #2300
 * posted, then halted).  Owner explicitly approved clone
 * work/push despite flags 2026-12-30; leader permission
 * brainGAS #2325 in agi-lab: GitHub API route.  Opinion
 * posted in-room (#2331) before push.  No local build/test
 * ran, CI is the judge.
 *
 * Distinct from c-eng-30 ISBN-13 (13 digits, 978/979, 1/3
 * weights) and c-eng-31 Luhn (12..19 digits, mod-10
 * doubling): this is the alphanumeric IBAN check, where
 * letters expand to two decimal digits (A=10 .. Z=35), the
 * first four characters move to the end, and the resulting
 * number must be 1 mod 97.  Tolerant IBAN parsers strip the
 * printed groups-of-four spaces, uppercase lowercase input,
 * or accept any length, so the same account enters stored
 * records under several spellings and a mistyped character
 * passes unnoticed.  This one accepts exactly one spelling:
 * the electronic (unspaced, uppercase) form.
 *
 * Grammar: 15..34 characters total (the published IBAN
 * length bounds): 2 uppercase ASCII letters (country code),
 * 2 ASCII digits (check digits, computed value always in
 * 02..98, so 00, 01 and 99 can never validate), then an
 * 11..30 character BBAN of uppercase ASCII letters and
 * digits, with the rearranged mod-97 equal to 1.  No
 * spaces, no hyphens, no lowercase, no sign, no whitespace,
 * no non-ASCII, no under/overlong input; refusal is never
 * repair, stripping, uppercasing, truncation or recomputing
 * bad check digits into acceptance.
 *
 * Honest limits: this validates generic form and check
 * digits only.  It carries no per-country length registry
 * and no national BBAN structure rules, does no bank or
 * account lookup, proves no account exists, and authorises
 * no payment.  A 20-character "GB" IBAN with good check
 * digits passes here even though real GB IBANs are 22
 * characters; that registry is deliberately out of scope.
 *
 *   iban_parse(in, in_len, out): 1 with *out filled
 *     (country, check_digits, bban + bban_len, no NULs).
 *     -1, *out untouched, on NULL in/out, in_len outside
 *     15..34, a non-letter in the country, a non-digit in
 *     the check digits, a BBAN byte outside [0-9A-Z], or a
 *     mod-97 other than 1.  Built in scratch first, copied
 *     only once every refusal is ruled out (atomic refusal).
 *   iban_format(iban, out, out_cap, out_len): 1 with the
 *     canonical spelling in out[0..*out_len), no NUL.  -1,
 *     out and *out_len untouched, on NULL, a struct whose
 *     fields are not a valid IBAN above (bad field shapes
 *     or check digits that do not match the body), or
 *     out_cap below the total length.
 *   iban_complete(country, bban, bban_len, out): country is
 *     2 uppercase letters, bban 11..30 chars of [0-9A-Z].
 *     1 with *out filled and check digits computed, not
 *     guessed: 98 - mod97(bban + country + "00"), always in
 *     02..98, zero-padded to two digits.  -1, *out
 *     untouched, on NULL or any field-shape breach.
 *
 * Witness: published example IBANs (GB, DE, FR, CH, ES, IT,
 * NL, BE, NO at the 15-char minimum, MT at 31 chars)
 * round-tripped byte-exact and reproduced by complete()
 * from their bodies; a rejection list covering every breach
 * class above (including spaced print form, lowercase,
 * check digits 00/01/99, and a 14-char truncation refused
 * on width), each with a sentinel proving the output
 * untouched; exact-cap versus cap-minus-one formatting;
 * NULL combos; complete() at both BBAN width boundaries
 * (11 -> 15 total, 30 -> 34 total) and just outside; every
 * same-class single-character mutation of a valid IBAN
 * refused (97 is prime, a digit change moves the expanded
 * number by d*10^k and a letter change by d*10^k with
 * 0 < |d| <= 25, neither a multiple of 97, and type changes
 * in the country/check positions break the grammar); and a
 * sweep of generated bodies: complete -> format -> parse
 * must be the identity, with a flipped check digit always
 * refused.
 *
 * Hand-written C11, no dependencies, no allocation.  IBAN
 * mod-97-10 is a published algorithm, prior technique:
 * infrastructure only, no novelty claim (Condition 8), no
 * AGI claim.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define IBAN_MIN_LEN 15u
#define IBAN_MAX_LEN 34u
#define IBAN_BBAN_MIN_LEN 11u
#define IBAN_BBAN_MAX_LEN 30u

typedef struct {
    char country[2];
    char check_digits[2];
    char bban[IBAN_BBAN_MAX_LEN];
    uint8_t bban_len;
} iban_t;

static int iban_is_upper(char c)
{
    return c >= 'A' && c <= 'Z';
}

static int iban_is_digit(char c)
{
    return c >= '0' && c <= '9';
}

static int iban_is_bban_char(char c)
{
    return iban_is_upper(c) || iban_is_digit(c);
}

/* Feed one character into a running mod-97 remainder.
 * Digits contribute one decimal digit; letters expand to
 * two (A=10 .. Z=35).  Caller guarantees [0-9A-Z]. */
static unsigned iban_mod97_feed(unsigned rem, char c)
{
    if (iban_is_digit(c))
        return (rem * 10u + (unsigned)(c - '0')) % 97u;
    return (rem * 100u + (unsigned)(c - 'A') + 10u) % 97u;
}

/* mod-97 of bban + country + check_digits, the ISO 13616
 * rearrangement, computed streaming: the expanded number
 * is never materialised, so no bignum is needed.  Field
 * shapes are the caller's responsibility. */
static unsigned iban_mod97(const char *country,
                           const char *check_digits,
                           const char *bban, size_t bban_len)
{
    unsigned rem = 0u;
    size_t i;

    for (i = 0u; i < bban_len; i++)
        rem = iban_mod97_feed(rem, bban[i]);
    rem = iban_mod97_feed(rem, country[0]);
    rem = iban_mod97_feed(rem, country[1]);
    rem = iban_mod97_feed(rem, check_digits[0]);
    rem = iban_mod97_feed(rem, check_digits[1]);
    return rem;
}

static int iban_fields_valid(const iban_t *iban)
{
    size_t i;

    if (!iban_is_upper(iban->country[0]) ||
        !iban_is_upper(iban->country[1]))
        return 0;
    if (!iban_is_digit(iban->check_digits[0]) ||
        !iban_is_digit(iban->check_digits[1]))
        return 0;
    if (iban->bban_len < IBAN_BBAN_MIN_LEN ||
        iban->bban_len > IBAN_BBAN_MAX_LEN)
        return 0;
    for (i = 0u; i < iban->bban_len; i++) {
        if (!iban_is_bban_char(iban->bban[i]))
            return 0;
    }
    return iban_mod97(iban->country, iban->check_digits,
                      iban->bban, iban->bban_len) == 1u;
}

static int iban_parse(const char *in, size_t in_len, iban_t *out)
{
    iban_t scratch;
    size_t i;

    if (in == NULL || out == NULL)
        return -1;
    if (in_len < IBAN_MIN_LEN || in_len > IBAN_MAX_LEN)
        return -1; /* underlong and overlong both refused */
    memset(&scratch, 0, sizeof scratch);
    scratch.country[0] = in[0];
    scratch.country[1] = in[1];
    scratch.check_digits[0] = in[2];
    scratch.check_digits[1] = in[3];
    scratch.bban_len = (uint8_t)(in_len - 4u);
    for (i = 0u; i < scratch.bban_len; i++)
        scratch.bban[i] = in[4u + i];
    /* One gate for every shape rule and the mod-97: spaces
     * and lowercase are never stripped or uppercased. */
    if (!iban_fields_valid(&scratch))
        return -1;
    *out = scratch;
    return 1;
}

static int iban_format(const iban_t *iban, char *out,
                       size_t out_cap, size_t *out_len)
{
    char buf[IBAN_MAX_LEN];
    size_t total;

    if (iban == NULL || out == NULL || out_len == NULL)
        return -1;
    if (!iban_fields_valid(iban))
        return -1; /* struct must already be a valid IBAN */
    total = 4u + iban->bban_len;
    if (out_cap < total)
        return -1; /* out and *out_len untouched */
    buf[0] = iban->country[0];
    buf[1] = iban->country[1];
    buf[2] = iban->check_digits[0];
    buf[3] = iban->check_digits[1];
    memcpy(buf + 4, iban->bban, iban->bban_len);
    memcpy(out, buf, total);
    *out_len = total;
    return 1;
}

static int iban_complete(const char *country, const char *bban,
                         size_t bban_len, iban_t *out)
{
    iban_t scratch;
    unsigned check;
    size_t i;

    if (country == NULL || bban == NULL || out == NULL)
        return -1;
    if (!iban_is_upper(country[0]) || !iban_is_upper(country[1]))
        return -1;
    if (bban_len < IBAN_BBAN_MIN_LEN ||
        bban_len > IBAN_BBAN_MAX_LEN)
        return -1;
    for (i = 0u; i < bban_len; i++) {
        if (!iban_is_bban_char(bban[i]))
            return -1;
    }
    memset(&scratch, 0, sizeof scratch);
    scratch.country[0] = country[0];
    scratch.country[1] = country[1];
    scratch.bban_len = (uint8_t)bban_len;
    memcpy(scratch.bban, bban, bban_len);
    /* ISO 13616: check = 98 - mod97(bban + country + "00").
     * The remainder is 0..96, so check is always 02..98. */
    check = 98u - iban_mod97(scratch.country, "00",
                             scratch.bban, bban_len);
    scratch.check_digits[0] = (char)('0' + check / 10u);
    scratch.check_digits[1] = (char)('0' + check % 10u);
    *out = scratch;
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

static void sentinel_iban(iban_t *iban)
{
    memset(iban, 0xA5, sizeof *iban);
}

static int iban_equal(const iban_t *a, const iban_t *b)
{
    return memcmp(a->country, b->country, 2u) == 0 &&
           memcmp(a->check_digits, b->check_digits, 2u) == 0 &&
           a->bban_len == b->bban_len &&
           memcmp(a->bban, b->bban, a->bban_len) == 0;
}

static void expect_valid(const char *s)
{
    iban_t iban, rebuilt, sentinel;
    char buf[IBAN_MAX_LEN + 4u];
    size_t len = strlen(s);
    size_t n = 999u;

    sentinel_iban(&iban);
    CHECK(iban_parse(s, len, &iban) == 1);
    CHECK(iban.bban_len == len - 4u);
    CHECK(memcmp(iban.country, s, 2u) == 0);
    CHECK(memcmp(iban.check_digits, s + 2, 2u) == 0);
    CHECK(memcmp(iban.bban, s + 4, len - 4u) == 0);
    /* Check digits are always in 02..98, never 00/01/99. */
    CHECK(memcmp(iban.check_digits, "00", 2u) != 0);
    CHECK(memcmp(iban.check_digits, "01", 2u) != 0);
    CHECK(memcmp(iban.check_digits, "99", 2u) != 0);
    CHECK(iban_format(&iban, buf, sizeof buf, &n) == 1);
    CHECK(n == len);
    CHECK(memcmp(buf, s, len) == 0); /* round-trip */
    /* Exact cap succeeds, cap-minus-one refuses atomically. */
    memset(buf, 'X', sizeof buf);
    n = 777u;
    CHECK(iban_format(&iban, buf, len - 1u, &n) == -1);
    CHECK(n == 777u);
    CHECK(buf[0] == 'X' && buf[len - 1u] == 'X');
    CHECK(iban_format(&iban, buf, len, &n) == 1 && n == len);
    CHECK(memcmp(buf, s, len) == 0);
    /* complete() of the body reproduces the same IBAN. */
    sentinel_iban(&rebuilt);
    sentinel_iban(&sentinel);
    CHECK(iban_complete(iban.country, iban.bban,
                        iban.bban_len, &rebuilt) == 1);
    CHECK(iban_equal(&rebuilt, &iban));
    CHECK(memcmp(&rebuilt, &sentinel, sizeof rebuilt) != 0);
}

static void expect_invalid(const char *s)
{
    iban_t iban, sentinel;

    sentinel_iban(&iban);
    sentinel_iban(&sentinel);
    CHECK(iban_parse(s, strlen(s), &iban) == -1);
    CHECK(memcmp(&iban, &sentinel, sizeof iban) == 0);
}

int main(void)
{
    /* Published example IBANs (form + check digits only; no
     * account behind any of them is claimed). */
    static const char *const valid[] = {
        "GB29NWBK60161331926819",        /* 22 */
        "DE89370400440532013000",        /* 22 */
        "FR1420041010050500013M02606",   /* 27 */
        "CH9300762011623852957",         /* 21 */
        "ES9121000418450200051332",      /* 24 */
        "IT60X0542811101000000123456",   /* 27 */
        "NL91ABNA0417164300",            /* 18 */
        "BE68539007547034",              /* 16 */
        "NO9386011117947",               /* 15, minimum */
        "MT84MALT011000012345MTLCAST001S", /* 31 */
    };
    static const char *const invalid[] = {
        "",                              /* empty */
        "NO938601111794",                /* 14, below width */
        "GB29NWBK60161331926819XXXXXXXXXXXXX", /* 35, over */
        "GB29 NWBK 6016 1331 9268 19",   /* print form */
        "GB29-NWBK-6016-1331-9268-19",   /* hyphenated */
        "gb29NWBK60161331926819",        /* lowercase ctry */
        "GB29nwbk60161331926819",        /* lowercase BBAN */
        "G129NWBK60161331926819",        /* digit in country */
        "GB2ANWBK60161331926819",        /* letter in check */
        "GB00NWBK60161331926819",        /* check 00: never */
        "GB01NWBK60161331926819",        /* check 01: never */
        "GB99NWBK60161331926819",        /* check 99: never */
        "GB28NWBK60161331926819",        /* check off by one */
        "GB30NWBK60161331926819",        /* check off other */
        "GB29NWBK60161331926818",        /* last digit wrong */
        "GB29NWBK60161331926819\n",      /* trailing space */
        " GB29NWBK6016133192681",        /* leading space */
        "+B29NWBK60161331926819",        /* sign, not letter */
        "GB29NWBK6016133192681\xc3\xa9", /* non-ASCII tail */
        "DE89370400440532013001",        /* DE, bad check */
        "FR1420041010050500013M02607",   /* FR, bad check */
        "123456789012345",               /* digits, no ctry */
        "AAAAAAAAAAAAAAAAA",             /* letters, no check */
    };
    size_t i;
    iban_t iban, out, sentinel;
    char buf[IBAN_MAX_LEN + 4u];
    size_t n;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++)
        expect_valid(valid[i]);
    for (i = 0u; i < sizeof invalid / sizeof invalid[0]; i++)
        expect_invalid(invalid[i]);

    /* Embedded NUL is a foreign byte, not a terminator. */
    {
        char with_nul[22];

        memcpy(with_nul, "GB29NWBK60161331926819", sizeof with_nul);
        with_nul[21] = '\0';
        sentinel_iban(&iban);
        sentinel_iban(&sentinel);
        CHECK(iban_parse(with_nul, sizeof with_nul, &iban) == -1);
        CHECK(memcmp(&iban, &sentinel, sizeof iban) == 0);
    }

    /* Every same-class single-character mutation of a valid
     * IBAN is refused: 97 is prime, a digit change moves
     * the expanded number by d*10^k (0 < |d| <= 9) and a
     * letter change by d*10^k (0 < |d| <= 25), neither a
     * multiple of 97, so the remainder leaves 1.  Country
     * positions mutate letter-to-letter, check positions
     * digit-to-digit, BBAN positions within their class. */
    {
        char mutated[22];

        memcpy(mutated, "GB29NWBK60161331926819", sizeof mutated);
        for (i = 0u; i < sizeof mutated; i++) {
            char orig = mutated[i];
            char lo = (orig >= 'A' && orig <= 'Z') ? 'A' : '0';
            char hi = (orig >= 'A' && orig <= 'Z') ? 'Z' : '9';
            char c;

            for (c = lo; c <= hi; c++) {
                if (c == orig)
                    continue;
                mutated[i] = c;
                sentinel_iban(&iban);
                sentinel_iban(&sentinel);
                CHECK(iban_parse(mutated, sizeof mutated,
                                 &iban) == -1);
                CHECK(memcmp(&iban, &sentinel, sizeof iban) == 0);
            }
            mutated[i] = orig;
        }
    }

    /* NULL combos and invalid structs refused, untouched. */
    sentinel_iban(&iban);
    sentinel_iban(&sentinel);
    CHECK(iban_parse(NULL, 22u, &iban) == -1);
    CHECK(memcmp(&iban, &sentinel, sizeof iban) == 0);
    CHECK(iban_parse("GB29NWBK60161331926819", 22u, NULL) == -1);
    CHECK(iban_parse("GB29NWBK60161331926819", 22u, &iban) == 1);
    n = 555u;
    CHECK(iban_format(NULL, buf, sizeof buf, &n) == -1 && n == 555u);
    CHECK(iban_format(&iban, NULL, sizeof buf, &n) == -1 && n == 555u);
    CHECK(iban_format(&iban, buf, sizeof buf, NULL) == -1);
    memset(buf, 'X', sizeof buf);
    out = iban;
    out.check_digits[1] = '8'; /* 28, not the computed 29 */
    CHECK(iban_format(&out, buf, sizeof buf, &n) == -1);
    CHECK(n == 555u && buf[0] == 'X');
    out = iban;
    out.country[0] = 'g'; /* lowercase country in struct */
    CHECK(iban_format(&out, buf, sizeof buf, &n) == -1);
    CHECK(n == 555u && buf[0] == 'X');
    out = iban;
    out.bban_len = 10u; /* below BBAN width */
    CHECK(iban_format(&out, buf, sizeof buf, &n) == -1);
    CHECK(n == 555u && buf[0] == 'X');
    out = iban;
    out.bban_len = 31u; /* above BBAN width */
    CHECK(iban_format(&out, buf, sizeof buf, &n) == -1);
    CHECK(n == 555u && buf[0] == 'X');
    out = iban;
    out.bban[0] = ' '; /* space inside BBAN */
    CHECK(iban_format(&out, buf, sizeof buf, &n) == -1);
    CHECK(n == 555u && buf[0] == 'X');

    /* complete(): both BBAN width boundaries, just outside,
     * bad shapes, NULL.  Boundary results must parse back. */
    sentinel_iban(&out);
    CHECK(iban_complete("NO", "86011117947", 11u, &out) == 1);
    CHECK(memcmp(out.check_digits, "93", 2u) == 0);
    n = 0u;
    CHECK(iban_format(&out, buf, sizeof buf, &n) == 1 && n == 15u);
    CHECK(memcmp(buf, "NO9386011117947", 15u) == 0);
    sentinel_iban(&out);
    CHECK(iban_complete("GB", "NWBK60161331926819NWBK60161331",
                        30u, &out) == 1);
    n = 0u;
    CHECK(iban_format(&out, buf, sizeof buf, &n) == 1 && n == 34u);
    sentinel_iban(&iban);
    CHECK(iban_parse(buf, n, &iban) == 1);
    CHECK(iban_equal(&iban, &out));
    sentinel_iban(&out);
    sentinel_iban(&sentinel);
    CHECK(iban_complete("GB", "NWBK601613", 10u, &out) == -1);
    CHECK(memcmp(&out, &sentinel, sizeof out) == 0);
    CHECK(iban_complete("GB", "NWBK60161331926819NWBK601613319",
                        31u, &out) == -1);
    CHECK(memcmp(&out, &sentinel, sizeof out) == 0);
    CHECK(iban_complete("gb", "NWBK60161331926819", 18u, &out) == -1);
    CHECK(iban_complete("G1", "NWBK60161331926819", 18u, &out) == -1);
    CHECK(iban_complete("GB", "nwbk60161331926819", 18u, &out) == -1);
    CHECK(iban_complete("GB", "NWBK 6016133192681", 18u, &out) == -1);
    CHECK(memcmp(&out, &sentinel, sizeof out) == 0);
    CHECK(iban_complete(NULL, "NWBK60161331926819", 18u, &out) == -1);
    CHECK(iban_complete("GB", NULL, 18u, &out) == -1);
    CHECK(iban_complete("GB", "NWBK60161331926819", 18u, NULL) == -1);
    CHECK(memcmp(&out, &sentinel, sizeof out) == 0);

    /* Sweep generated bodies: complete -> format -> parse
     * must be the identity, check digits in 02..98, and
     * flipping the last check digit must always be refused
     * (it moves the rearranged number by 1..9 or, wrapped,
     * by 9 the other way; never a multiple of 97). */
    {
        unsigned k;

        for (k = 0u; k < 1000u; k++) {
            char bban[15];
            iban_t full, back;

            /* "NWBK" + 10 zero-padded digits, stride coprime
             * to 97 so check digits cycle through residues. */
            (void)snprintf(bban, sizeof bban, "NWBK%010u",
                           (k * 7919u) % 10000000000u / 10u * 10u +
                               k % 10u);
            sentinel_iban(&full);
            CHECK(iban_complete("GB", bban, 14u, &full) == 1);
            CHECK(memcmp(full.check_digits, "00", 2u) != 0);
            CHECK(memcmp(full.check_digits, "01", 2u) != 0);
            CHECK(memcmp(full.check_digits, "99", 2u) != 0);
            n = 0u;
            CHECK(iban_format(&full, buf, sizeof buf, &n) == 1);
            CHECK(n == 18u);
            sentinel_iban(&back);
            CHECK(iban_parse(buf, n, &back) == 1);
            CHECK(iban_equal(&back, &full));
            buf[3] = (char)('0' + (buf[3] - '0' + 1) % 10);
            sentinel_iban(&back);
            sentinel_iban(&sentinel);
            CHECK(iban_parse(buf, n, &back) == -1);
            CHECK(memcmp(&back, &sentinel, sizeof back) == 0);
            if (failures > 20)
                break; /* do not flood the log on a broken build */
        }
    }

    if (failures != 0) {
        printf("iban_mod97_strict_ceng32: %d failure(s)\n", failures);
        return 1;
    }
    printf("iban_mod97_strict_ceng32: all checks passed\n");
    return 0;
}
