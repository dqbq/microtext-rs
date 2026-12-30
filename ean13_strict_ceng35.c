/* ean13_strict_ceng35.c -- strict canonical EAN-13
 * (GS1 GTIN-13) validator with UPC-A embedding (c-eng-35).
 *
 * Leader permission #2483 in agi-lab, claim/opinion posted
 * in-room before push; owner approved clone work/push
 * despite flags 2026-12-30.  No local build or test ran,
 * CI is the judge.
 *
 * Absence verified by grep before writing: no EAN-13, UPC,
 * IMEI or GTIN checker existed in the tree.  Distinct from
 * the peer checkers already present -- isbn13_strict_ceng30
 * (978/979 Bookland prefix only, numeric value, so leading
 * zeroes are impossible), luhn_strict_ceng31 (mod-10 digit
 * doubling), iban_mod97_strict_ceng32, issn_strict_ceng33
 * and vin_strict_ceng34 (mod-11 transliteration), and from
 * mac48/uuid/semver c-eng-24..26.  This one is string-keyed
 * precisely because leading zeroes are significant: an
 * EAN-13 starting with 0 is the canonical embedding of a
 * 12-digit UPC-A, and dropping that zero silently changes
 * the key.  Tolerant barcode parsers strip spaces/hyphens,
 * accept 12 digits as if 13, or skip the check digit; this
 * one accepts exactly one spelling.
 *
 * Grammar: exactly 13 ASCII digits; digits at even
 * zero-based positions weigh 1, odd positions weigh 3, and
 * the weighted sum of all 13 (check digit included, weight
 * 1) is divisible by 10.  No prefix restriction (978/979
 * Bookland codes are valid EAN-13s here but get no special
 * treatment), no spaces, hyphens, sign, non-ASCII, under or
 * overlong input; refusal is never repair, zero-padding a
 * 12-digit input, truncation, or recomputing a bad check
 * digit into acceptance.
 *
 * Honest limits: form and check digit only.  No GS1 company
 * prefix registry lookup, so 0000000000000 passes on form
 * alone and no product is proved to exist.  Every single
 * digit substitution is caught (weights 1 and 3 are both
 * invertible mod 10), but an adjacent transposition of two
 * digits differing by exactly 5 is NOT caught: swapping
 * neighbours changes the sum by 2*(a-b), a multiple of 10
 * exactly when |a-b| = 5.  The witness pins that limit
 * explicitly instead of pretending otherwise.
 *
 *   ean13_validate(in, in_len): 1 if canonical, -1 on NULL,
 *     in_len != 13, a non-digit byte, or a check mismatch.
 *   ean13_complete(body, body_len, out, out_cap, out_len):
 *     body is exactly the first 12 digits.  1 with the 13
 *     digits in out[0..13), no NUL, check digit computed as
 *     (10 - weighted_sum(body) % 10) % 10.  -1, out and
 *     *out_len untouched, on NULL, body_len != 12, a
 *     non-digit, or out_cap < 13.  Built in scratch first,
 *     copied only once every refusal is ruled out (atomic
 *     refusal).
 *   ean13_to_upca(in, in_len, out, out_cap, out_len): 1
 *     with the 12-digit UPC-A in out[0..12) iff in is a
 *     valid EAN-13 whose first digit is '0' (the check
 *     digit carries over unchanged: UPC-A weights its 12
 *     digits 3,1,3,1..., which is exactly the EAN-13
 *     weighting shifted by the leading zero).  -1, outputs
 *     untouched, otherwise -- a valid EAN-13 not starting
 *     with 0 has no UPC-A form and is refused, never
 *     truncated.
 *   ean13_from_upca(in, in_len, out, out_cap, out_len): 1
 *     with '0' prepended iff in is a valid UPC-A (exactly
 *     12 digits, 3/1-weighted sum divisible by 10).  -1,
 *     outputs untouched, otherwise; a 12-digit string with
 *     a bad UPC-A check is refused, not completed into a
 *     different code.
 *
 * Witness: known-valid EAN-13s (including the all-zero
 * form, a UPC-A embedding, and the 999... ceiling)
 * accepted and reproduced byte-exact by ean13_complete;
 * a rejection list covering every breach class above;
 * every alternative check digit refused; every single
 * digit mutation at every position refused; the
 * differ-by-5 adjacent transposition shown to pass,
 * pinning the honest limit, while other adjacent
 * transpositions are refused; UPC-A round-trip both ways
 * plus refusal of non-zero-leading EAN-13s and bad-check
 * UPC-As; NULL combos; exact-cap versus cap-minus-one
 * with sentinels proving outputs untouched on refusal;
 * and a deterministic sweep of generated bodies:
 * complete -> validate, every alternative check refused,
 * and leading-zero bodies round-trip through UPC-A.
 *
 * Hand-written C11, no dependencies, no allocation.  EAN-13
 * and UPC-A are published standards, prior technique:
 * infrastructure only, no novelty claim (Condition 8), no
 * AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define EAN13_LEN 13u
#define EAN13_BODY_LEN 12u
#define UPCA_LEN 12u

/* Check digit for a 12-digit body, or -1 if any byte is
 * not an ASCII digit.  Caller guarantees 12 bytes exist. */
static int ean13_check_digit(const char *body)
{
    unsigned sum = 0u;
    size_t i;

    for (i = 0u; i < EAN13_BODY_LEN; i++) {
        unsigned char c = (unsigned char)body[i];

        if (c < '0' || c > '9')
            return -1;
        sum += (unsigned)(c - '0') * ((i % 2u == 0u) ? 1u : 3u);
    }
    return (int)((10u - sum % 10u) % 10u);
}

static int ean13_validate(const char *in, size_t in_len)
{
    int want;

    if (in == NULL)
        return -1;
    if (in_len != EAN13_LEN)
        return -1; /* 12-digit UPC-A and overlong refused */
    want = ean13_check_digit(in);
    if (want < 0)
        return -1; /* non-digit in the body */
    if (in[EAN13_BODY_LEN] < '0' || in[EAN13_BODY_LEN] > '9')
        return -1;
    return (in[EAN13_BODY_LEN] - '0' == want) ? 1 : -1;
}

/* UPC-A validity: 12 digits, weights 3,1,3,1... from the
 * first digit, weighted sum divisible by 10. */
static int upca_validate(const char *in, size_t in_len)
{
    unsigned sum = 0u;
    size_t i;

    if (in == NULL || in_len != UPCA_LEN)
        return -1;
    for (i = 0u; i < UPCA_LEN; i++) {
        unsigned char c = (unsigned char)in[i];

        if (c < '0' || c > '9')
            return -1;
        sum += (unsigned)(c - '0') * ((i % 2u == 0u) ? 3u : 1u);
    }
    return (sum % 10u == 0u) ? 1 : -1;
}

static int ean13_complete(const char *body, size_t body_len,
                          char *out, size_t out_cap,
                          size_t *out_len)
{
    char buf[EAN13_LEN];
    int check;

    if (body == NULL || out == NULL || out_len == NULL)
        return -1;
    if (body_len != EAN13_BODY_LEN)
        return -1;
    check = ean13_check_digit(body);
    if (check < 0)
        return -1;
    if (out_cap < EAN13_LEN)
        return -1; /* out and *out_len untouched */
    memcpy(buf, body, EAN13_BODY_LEN);
    buf[EAN13_BODY_LEN] = (char)('0' + check);
    memcpy(out, buf, EAN13_LEN);
    *out_len = EAN13_LEN;
    return 1;
}

static int ean13_to_upca(const char *in, size_t in_len,
                         char *out, size_t out_cap,
                         size_t *out_len)
{
    char buf[UPCA_LEN];

    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (ean13_validate(in, in_len) != 1)
        return -1;
    if (in[0] != '0')
        return -1; /* no UPC-A form; never truncate */
    if (out_cap < UPCA_LEN)
        return -1;
    memcpy(buf, in + 1, UPCA_LEN);
    /* The carried-over check digit must satisfy UPC-A
     * weighting; if it somehow did not, refuse rather
     * than emit an invalid code. */
    if (upca_validate(buf, UPCA_LEN) != 1)
        return -1;
    memcpy(out, buf, UPCA_LEN);
    *out_len = UPCA_LEN;
    return 1;
}

static int ean13_from_upca(const char *in, size_t in_len,
                           char *out, size_t out_cap,
                           size_t *out_len)
{
    char buf[EAN13_LEN];

    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (upca_validate(in, in_len) != 1)
        return -1; /* bad check refused, not repaired */
    if (out_cap < EAN13_LEN)
        return -1;
    buf[0] = '0';
    memcpy(buf + 1, in, UPCA_LEN);
    if (ean13_validate(buf, EAN13_LEN) != 1)
        return -1;
    memcpy(out, buf, EAN13_LEN);
    *out_len = EAN13_LEN;
    return 1;
}

/* ---------------- witness ---------------- */

static int failures;

#define CHECK(cond)                                                \
    do {                                                           \
        if (!(cond)) {                                             \
            printf("ean13_strict_ceng35: FAIL line %d: %s\n",      \
                   __LINE__, #cond);                               \
            failures++;                                            \
        }                                                          \
    } while (0)

int main(void)
{
    /* Known-valid: 4006381333931 and 5901234123457 are the
     * classic worked examples; 0036000291452 embeds UPC-A
     * 036000291452; 1234567890128 by hand (body sum 92);
     * all-zero form; 9999999999994 ceiling (body sum 216);
     * 1000000000009 (body sum 1). */
    static const char *const valid[] = {
        "4006381333931",
        "5901234123457",
        "0036000291452",
        "1234567890128",
        "0000000000000",
        "9999999999994",
        "1000000000009",
    };
    static const char *const invalid[] = {
        "",
        "400638133393",    /* 12 digits: UPC-A, not EAN-13 */
        "40063813339311",  /* 14 digits */
        "036000291452",    /* valid UPC-A, still not EAN-13 */
        "4006381333932",   /* check digit off by one */
        "4006381333930",   /* check digit off the other way */
        "5901234123458",   /* wrong check */
        "4006381333 31",   /* space in body, 13 chars */
        "40063813339 1",   /* space before check digit */
        "400638133393 ",   /* trailing space */
        " 006381333931",   /* leading space */
        "40063813339-1",   /* hyphen, 13 chars */
        "+006381333931",   /* sign */
        "400638133393a",   /* letter check */
        "40063813339a1",   /* letter in body */
        "400638133393\n",  /* newline */
        "\x34\x30\x30\x36\x33\x38\x31\x33\x33\x33\x39\x33\xc3",
    };
    char buf[EAN13_LEN + 4u];
    char upc[UPCA_LEN + 4u];
    size_t n;
    size_t k;

    failures = 0;

    /* Valid fixtures accepted; complete() from the 12-digit
     * body reproduces each byte-exact, writing nothing past
     * the end. */
    for (k = 0u; k < sizeof valid / sizeof valid[0]; k++) {
        CHECK(ean13_validate(valid[k], EAN13_LEN) == 1);
        memset(buf, 'Y', sizeof buf);
        n = 0u;
        CHECK(ean13_complete(valid[k], EAN13_BODY_LEN, buf,
                             EAN13_LEN, &n) == 1);
        CHECK(n == EAN13_LEN);
        CHECK(memcmp(buf, valid[k], EAN13_LEN) == 0);
        CHECK(buf[EAN13_LEN] == 'Y'); /* nothing past the end */
    }

    for (k = 0u; k < sizeof invalid / sizeof invalid[0]; k++)
        CHECK(ean13_validate(invalid[k],
                             strlen(invalid[k])) == -1);

    /* Embedded NUL is a foreign byte, not a terminator. */
    {
        char with_nul[EAN13_LEN];

        memcpy(with_nul, "4006381333931", EAN13_LEN);
        with_nul[12] = '\0';
        CHECK(ean13_validate(with_nul, sizeof with_nul) == -1);
        memcpy(with_nul, "4006381333931", EAN13_LEN);
        with_nul[0] = '\0';
        CHECK(ean13_validate(with_nul, sizeof with_nul) == -1);
    }

    /* Every alternative check digit refused, and every
     * single-digit mutation at every position refused:
     * weights 1 and 3 are invertible mod 10. */
    for (k = 0u; k < sizeof valid / sizeof valid[0]; k++) {
        char mutated[EAN13_LEN];
        size_t i;
        char d;

        memcpy(mutated, valid[k], EAN13_LEN);
        for (i = 0u; i < EAN13_LEN; i++) {
            char orig = mutated[i];

            for (d = '0'; d <= '9'; d++) {
                if (d == orig)
                    continue;
                mutated[i] = d;
                CHECK(ean13_validate(mutated, EAN13_LEN) == -1);
            }
            mutated[i] = orig;
        }
    }

    /* The honest limit, pinned: adjacent transposition of
     * digits differing by exactly 5 passes (16... <-> 61...
     * with the same check digit), while an adjacent
     * transposition differing by 1 is refused. */
    {
        char swapped[EAN13_LEN];
        char orig_check;

        n = 0u;
        CHECK(ean13_complete("160000000000", EAN13_BODY_LEN,
                             buf, sizeof buf, &n) == 1);
        CHECK(ean13_validate(buf, EAN13_LEN) == 1);
        orig_check = buf[EAN13_BODY_LEN];
        memcpy(swapped, buf, EAN13_LEN);
        swapped[0] = '6';
        swapped[1] = '1'; /* differ by 5: undetected */
        CHECK(swapped[EAN13_BODY_LEN] == orig_check);
        CHECK(ean13_validate(swapped, EAN13_LEN) == 1);
        n = 0u;
        CHECK(ean13_complete("120000000000", EAN13_BODY_LEN,
                             buf, sizeof buf, &n) == 1);
        memcpy(swapped, buf, EAN13_LEN);
        swapped[0] = '2';
        swapped[1] = '1'; /* differ by 1: caught */
        CHECK(ean13_validate(swapped, EAN13_LEN) == -1);
    }

    /* UPC-A embedding both ways, byte-exact. */
    n = 0u;
    memset(upc, 'Y', sizeof upc);
    CHECK(ean13_to_upca("0036000291452", EAN13_LEN, upc,
                        UPCA_LEN, &n) == 1);
    CHECK(n == UPCA_LEN);
    CHECK(memcmp(upc, "036000291452", UPCA_LEN) == 0);
    CHECK(upc[UPCA_LEN] == 'Y');
    n = 0u;
    CHECK(ean13_from_upca("036000291452", UPCA_LEN, buf,
                          EAN13_LEN, &n) == 1);
    CHECK(n == EAN13_LEN);
    CHECK(memcmp(buf, "0036000291452", EAN13_LEN) == 0);
    /* All-zero EAN-13 embeds the all-zero UPC-A. */
    n = 0u;
    CHECK(ean13_to_upca("0000000000000", EAN13_LEN, upc,
                        UPCA_LEN, &n) == 1);
    CHECK(memcmp(upc, "000000000000", UPCA_LEN) == 0);

    /* Refusals leave outputs untouched: non-zero-leading
     * EAN-13 has no UPC-A form; bad-check UPC-A is not
     * repaired; wrong lengths refused both ways. */
    n = 555u;
    memset(buf, 'Y', sizeof buf);
    memset(upc, 'Y', sizeof upc);
    CHECK(ean13_to_upca("4006381333931", EAN13_LEN, upc,
                        sizeof upc, &n) == -1 && n == 555u);
    CHECK(upc[0] == 'Y');
    CHECK(ean13_to_upca("0036000291453", EAN13_LEN, upc,
                        sizeof upc, &n) == -1 && n == 555u);
    CHECK(ean13_from_upca("036000291453", UPCA_LEN, buf,
                          sizeof buf, &n) == -1 && n == 555u);
    CHECK(buf[0] == 'Y');
    CHECK(ean13_from_upca("0036000291452", EAN13_LEN, buf,
                          sizeof buf, &n) == -1 && n == 555u);
    CHECK(ean13_to_upca("036000291452", UPCA_LEN, upc,
                        sizeof upc, &n) == -1 && n == 555u);
    /* Cap-minus-one refused atomically, exact cap works. */
    CHECK(ean13_to_upca("0036000291452", EAN13_LEN, upc,
                        UPCA_LEN - 1u, &n) == -1 && n == 555u);
    CHECK(upc[0] == 'Y');
    CHECK(ean13_from_upca("036000291452", UPCA_LEN, buf,
                          EAN13_LEN - 1u, &n) == -1 && n == 555u);
    CHECK(buf[0] == 'Y');
    CHECK(ean13_complete("400638133393", EAN13_BODY_LEN, buf,
                         EAN13_LEN - 1u, &n) == -1 && n == 555u);
    CHECK(buf[0] == 'Y');

    /* NULL combos and complete() refusals, untouched. */
    CHECK(ean13_validate(NULL, EAN13_LEN) == -1);
    CHECK(ean13_complete(NULL, EAN13_BODY_LEN, buf,
                         sizeof buf, &n) == -1 && n == 555u);
    CHECK(ean13_complete("400638133393", EAN13_BODY_LEN, NULL,
                         sizeof buf, &n) == -1 && n == 555u);
    CHECK(ean13_complete("400638133393", EAN13_BODY_LEN, buf,
                         sizeof buf, NULL) == -1);
    CHECK(ean13_complete("40063813339", 11u, buf, sizeof buf,
                         &n) == -1 && n == 555u);
    CHECK(ean13_complete("4006381333931", EAN13_LEN, buf,
                         sizeof buf, &n) == -1 && n == 555u);
    CHECK(ean13_complete("40063813339a", EAN13_BODY_LEN, buf,
                         sizeof buf, &n) == -1 && n == 555u);
    CHECK(buf[0] == 'Y');
    CHECK(ean13_to_upca(NULL, EAN13_LEN, upc, sizeof upc,
                        &n) == -1 && n == 555u);
    CHECK(ean13_from_upca(NULL, UPCA_LEN, buf, sizeof buf,
                          &n) == -1 && n == 555u);
    CHECK(ean13_to_upca("0036000291452", EAN13_LEN, NULL,
                        sizeof upc, &n) == -1 && n == 555u);
    CHECK(ean13_from_upca("036000291452", UPCA_LEN, buf,
                          sizeof buf, NULL) == -1);

    /* Deterministic sweep of generated bodies: complete ->
     * validate, every alternative check digit refused, and
     * leading-zero bodies round-trip EAN-13 -> UPC-A ->
     * EAN-13 byte-exact.  The sweep must really reach
     * leading-zero bodies. */
    {
        unsigned zero_lead = 0u;
        unsigned t;

        for (t = 0u; t < 10000u; t++) {
            char body[EAN13_BODY_LEN];
            size_t i;
            char d;

            for (i = 0u; i < EAN13_BODY_LEN; i++)
                body[i] = (char)('0' + (t * 7u + (unsigned)i * 3u
                                        + (unsigned)i * (unsigned)i)
                                       % 10u);
            if (t % 10u == 0u)
                body[0] = '0'; /* force UPC-A-embeddable lane */
            n = 0u;
            CHECK(ean13_complete(body, EAN13_BODY_LEN, buf,
                                 sizeof buf, &n) == 1);
            CHECK(n == EAN13_LEN);
            CHECK(ean13_validate(buf, n) == 1);
            for (d = '0'; d <= '9'; d++) {
                char saved = buf[EAN13_BODY_LEN];

                if (d == saved)
                    continue;
                buf[EAN13_BODY_LEN] = d;
                CHECK(ean13_validate(buf, EAN13_LEN) == -1);
                buf[EAN13_BODY_LEN] = saved;
            }
            if (buf[0] == '0') {
                char back[EAN13_LEN];
                size_t m = 0u;
                size_t p = 0u;

                zero_lead++;
                CHECK(ean13_to_upca(buf, EAN13_LEN, upc,
                                    sizeof upc, &m) == 1);
                CHECK(m == UPCA_LEN);
                CHECK(ean13_from_upca(upc, m, back,
                                      sizeof back, &p) == 1);
                CHECK(p == EAN13_LEN);
                CHECK(memcmp(back, buf, EAN13_LEN) == 0);
            }
            if (failures > 20)
                break; /* do not flood the log on a broken build */
        }
        CHECK(zero_lead > 0u); /* sweep reached UPC-A lane */
    }

    if (failures != 0) {
        printf("ean13_strict_ceng35: %d failure(s)\n", failures);
        return 1;
    }
    printf("ean13_strict_ceng35: all checks passed\n");
    return 0;
}
