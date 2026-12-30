/* orcid_strict_ceng39.c -- strict canonical ORCID iD
 * validator (c-eng-39).
 *
 * Leader permission #2637 in agi-lab, re-claim posted
 * there before push; owner approved clone work/push
 * despite flags 2026-12-30.  No local build or test
 * ran, CI is the judge.
 *
 * Absence verified by grep before writing: the only
 * mention of ORCID in the tree was a comment in
 * lei_strict_ceng38.c noting no ORCID checker existed.
 * Distinct from the peer checkers already present --
 * isbn13_strict_ceng30, luhn_strict_ceng31,
 * iban_mod97_strict_ceng32, issn_strict_ceng33,
 * vin_strict_ceng34, ean13_strict_ceng35,
 * isbn10_strict_ceng36, isin_strict_ceng37 and
 * lei_strict_ceng38.  ORCID shares the ISO/IEC 7064
 * family with ISSN and ISBN-10 but uses neither of
 * their weightings: ISSN weights its seven body digits
 * 8..2, ISBN-10 weights its nine body digits 10..2,
 * while ORCID's MOD 11-2 recurrence doubles the running
 * total after every one of its fifteen body digits, so
 * a body digit's effective weight is a power of two
 * modulo 11.  Porting either peer would reject real
 * ORCID iDs.  Tolerant parsers strip hyphens, accept the
 * bare 16-character form or the https://orcid.org/ URI,
 * fold a lowercase x, or recompute a bad check character
 * into acceptance; this one accepts exactly one
 * spelling, the canonical hyphenated display form.
 *
 * Grammar: exactly 19 bytes, four groups of four
 * separated by single ASCII hyphens at bytes 4, 9 and
 * 14.  The first fifteen significant characters (bytes
 * 0..3, 5..8, 10..13, 15..17) are ASCII digits; byte 18
 * is the check character, an ASCII digit or uppercase
 * 'X' (value 10).  No letter may appear in the body, so
 * an 'X' anywhere but byte 18 is refused, and a
 * lowercase 'x' is refused even at byte 18.  The bare
 * 16-character form, the URI form, spaces, padding,
 * sign, non-ASCII, embedded NUL, under or overlong
 * input are all refused; refusal is never repair,
 * separator stripping, case folding, or recomputing a
 * bad check character into acceptance.
 *
 * Check character, ISO/IEC 7064 MOD 11-2 as ORCID
 * specifies it: total = 0; for each of the fifteen body
 * digits, total = (total + digit) * 2; remainder =
 * total mod 11; result = (12 - remainder) mod 11; the
 * check character is 'X' when result is 10, else the
 * digit result.  The implementation reduces total
 * modulo 11 at every step, which is the same remainder:
 * addition and doubling commute with reduction mod 11,
 * and only the final remainder is ever read.
 *
 * Allocated ranges are not enforced.  ORCID has issued
 * iDs from successive blocks (0000-0001-5xxx onwards,
 * later 0000-0002, 0000-0003 and 0009 ranges), and the
 * block boundaries are registry policy that has already
 * moved once; a form validator that hard-codes today's
 * blocks would reject tomorrow's issued iDs, the same
 * reason lei_strict_ceng38 does not enforce the
 * reserved "00".  Form-only extremes below (all-zero
 * body, all-nine body) are therefore accepted as form
 * and prove nothing about issuance.
 *
 * Honest limits: form and check character only.  No
 * registry lookup, and no researcher is proved to exist
 * or to be the person named anywhere.  MOD 11-2 catches
 * every single body-digit substitution, because a digit
 * changed by a nonzero delta in -9..9 moves the final
 * remainder by delta times a power of two modulo 11,
 * and 11 (prime) divides neither factor; it catches
 * every alternative check character and every adjacent
 * body transposition of unequal digits, whose weights
 * differ by a factor of two.  The witness pins the
 * substitution claim by exhaustion over one known-valid
 * iD.  What it does not catch is pinned too: weights
 * repeat with period 10 modulo 11 (2^10 = 1024 = 1 mod
 * 11), so transposing body digits ten positions apart
 * leaves the check character unchanged, and the witness
 * asserts such a transposed spelling still validates --
 * a documented limit of the scheme, not a bug to fix by
 * inventing a stronger check than ORCID defines.
 * Multi-character errors can likewise cancel modulo 11;
 * neither is claimed.
 *
 *   orcid_validate(in, in_len): 1 if canonical, -1 on
 *     NULL, in_len != 19, a grammar breach, or a check
 *     character mismatch.
 *   orcid_complete(body, body_len, out, out_cap,
 *     out_len): body is exactly the fifteen body digits,
 *     no hyphens.  1 with the 19 hyphenated bytes in
 *     out[0..19), no NUL.  -1, out and *out_len
 *     untouched, on NULL, body_len != 15, a non-digit in
 *     the body, or out_cap < 19.  Built in scratch first,
 *     copied only once every refusal is ruled out
 *     (atomic refusal).
 *   orcid_bare(in, in_len, out, out_cap): 1 with the 16
 *     significant characters (fifteen digits and the
 *     check character, hyphens removed) in out[0..16),
 *     no NUL, iff in is a valid canonical iD.  -1, out
 *     untouched, otherwise (NULL, out_cap < 16, invalid).
 *     Extraction only: the bare form is never accepted
 *     back by orcid_validate.
 *
 * Witness: known-valid iDs (the published example
 * 0000-0002-1825-0097, check-character extremes 0 and
 * X, form-only extremes, a hand-computed sequential
 * body) accepted, reproduced byte-exact by
 * orcid_complete from their body digits, with bare
 * extraction checked; a rejection list covering every
 * breach class above, including the bare form, the URI
 * form and lowercase x; every one of the ten alternative
 * check characters refused for each valid iD; every
 * single body-digit substitution and every hyphen
 * replacement refused for a known-valid iD; the
 * distance-10 transposition limit asserted, not hidden;
 * embedded NUL and non-ASCII bytes refused; NULL
 * combinations; exact-cap versus cap-minus-one with
 * sentinels proving outputs untouched on refusal; and a
 * deterministic sweep of generated bodies: complete ->
 * validate, every alternative check character refused,
 * bare round-trip byte-exact, with the sweep asserted
 * to reach both 'X' and '0' check characters.
 *
 * Hand-written C11, no dependencies, no allocation.
 * ORCID iD and MOD 11-2 (ISO/IEC 7064) are published
 * standards, prior technique: infrastructure only, no
 * novelty claim (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define ORCID_LEN 19u
#define ORCID_BODY_LEN 15u
#define ORCID_BARE_LEN 16u

static int orcid_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

/* Byte offset of significant character i (0..15) in the
 * hyphenated spelling: groups of four, hyphens at bytes
 * 4, 9 and 14. */
static size_t orcid_offset(size_t i)
{
    return i + i / 4u;
}

/* Check character for fifteen body digits, or -1 on a
 * non-digit.  Caller guarantees 15 bytes exist.  Total
 * is reduced modulo 11 each step; see the header for
 * why the remainder is unchanged. */
static int orcid_check_char(const char *body)
{
    unsigned total = 0u;
    unsigned result;
    size_t i;

    for (i = 0u; i < ORCID_BODY_LEN; i++) {
        unsigned char c = (unsigned char)body[i];

        if (!orcid_is_digit(c))
            return -1;
        total = ((total + (unsigned)(c - '0')) * 2u) % 11u;
    }
    result = (12u - total) % 11u;
    return result == 10u ? 'X' : '0' + (int)result;
}

static int orcid_validate(const char *in, size_t in_len)
{
    char body[ORCID_BODY_LEN];
    size_t i;
    int want;

    if (in == NULL || in_len != ORCID_LEN)
        return -1;
    if (in[4] != '-' || in[9] != '-' || in[14] != '-')
        return -1;
    for (i = 0u; i < ORCID_BODY_LEN; i++)
        body[i] = in[orcid_offset(i)];
    want = orcid_check_char(body);
    if (want < 0)
        return -1;
    /* Byte 18 compared exactly: a lowercase 'x' or a
     * digit aliasing the computed value is refused. */
    return in[ORCID_LEN - 1u] == (char)want ? 1 : -1;
}

static int orcid_complete(const char *body, size_t body_len,
                          char *out, size_t out_cap,
                          size_t *out_len)
{
    char scratch[ORCID_LEN];
    size_t i;
    int want;

    if (body == NULL || out == NULL || out_len == NULL)
        return -1;
    if (body_len != ORCID_BODY_LEN || out_cap < ORCID_LEN)
        return -1;
    want = orcid_check_char(body);
    if (want < 0)
        return -1;
    for (i = 0u; i < ORCID_BODY_LEN; i++)
        scratch[orcid_offset(i)] = body[i];
    scratch[4] = '-';
    scratch[9] = '-';
    scratch[14] = '-';
    scratch[ORCID_LEN - 1u] = (char)want;
    memcpy(out, scratch, ORCID_LEN);
    *out_len = ORCID_LEN;
    return 1;
}

static int orcid_bare(const char *in, size_t in_len,
                      char *out, size_t out_cap)
{
    char scratch[ORCID_BARE_LEN];
    size_t i;

    if (in == NULL || out == NULL)
        return -1;
    if (out_cap < ORCID_BARE_LEN)
        return -1;
    if (orcid_validate(in, in_len) != 1)
        return -1;
    for (i = 0u; i < ORCID_BARE_LEN; i++)
        scratch[i] = in[orcid_offset(i)];
    memcpy(out, scratch, ORCID_BARE_LEN);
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
        "0000-0002-1825-0097", /* published ORCID example */
        "0000-0000-0000-0001", /* form only, zero body */
        "0000-0000-0000-001X", /* check X, low body */
        "0000-0000-0000-0060", /* check 0 */
        "0000-0000-0000-0079", /* check 9 */
        "1234-5678-9012-3451", /* sequential body, by hand */
        "9999-9999-9999-9994", /* form only, nine body */
    };
    static const char *const invalid[] = {
        "", "0000-0002-1825-009",        /* under */
        "0000-0002-1825-00977",          /* over */
        "0000000218250097",              /* bare form */
        "https://orcid.org/0000-0002-1825-0097", /* URI */
        "0000-0000-0000-001x",           /* lowercase x */
        "0000-0002-1825-0098",           /* wrong check */
        "0000-0002-1825-009X",           /* X for a digit */
        "0000-0000-0000-0010",           /* digit for X */
        "0000-0002-182X-0097",           /* X in body */
        "0000-0002-1825-009A",           /* letter check */
        "00000-0002-1825-0097",          /* hyphen shifted */
        "0000_0002_1825_0097",           /* wrong separator */
        "0000 0002 1825 0097",           /* spaces */
        "0000--0002-1825-0097",          /* doubled hyphen */
        "-000-0002-1825-0097",           /* leading hyphen */
        "0000-0002-1825-009-",           /* hyphen as check */
        " 000-0002-1825-0097",           /* padding */
        "+000-0002-1825-0097",           /* sign */
        "0000-0002-1825-0097 ",          /* trailing space */
        "0000-0002-1825-00970",          /* over, valid prefix */
    };
    static const char check_alphabet[] = "0123456789X";
    char buf[ORCID_LEN];
    char bare[ORCID_BARE_LEN];
    size_t n;
    size_t i;
    size_t j;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++) {
        char body[ORCID_BODY_LEN];

        for (j = 0u; j < ORCID_BODY_LEN; j++)
            body[j] = valid[i][orcid_offset(j)];
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(orcid_validate(valid[i], ORCID_LEN) == 1);
        CHECK(orcid_complete(body, ORCID_BODY_LEN,
                             buf, ORCID_LEN, &n) == 1);
        CHECK(n == ORCID_LEN);
        CHECK(memcmp(buf, valid[i], ORCID_LEN) == 0);
        memset(bare, '?', sizeof bare);
        CHECK(orcid_bare(valid[i], ORCID_LEN,
                         bare, sizeof bare) == 1);
        CHECK(memcmp(bare, body, ORCID_BODY_LEN) == 0);
        CHECK(bare[ORCID_BARE_LEN - 1u] ==
              valid[i][ORCID_LEN - 1u]);
        /* Every one of the ten alternative check
         * characters is refused. */
        for (j = 0u; j < sizeof check_alphabet - 1u; j++) {
            char mutated[ORCID_LEN];

            if (check_alphabet[j] == valid[i][ORCID_LEN - 1u])
                continue;
            memcpy(mutated, valid[i], ORCID_LEN);
            mutated[ORCID_LEN - 1u] = check_alphabet[j];
            CHECK(orcid_validate(mutated, ORCID_LEN) == -1);
        }
    }

    for (i = 0u; i < sizeof invalid / sizeof invalid[0]; i++)
        CHECK(orcid_validate(invalid[i],
                             strlen(invalid[i])) == -1);

    /* Embedded NUL and non-ASCII bytes at exact length. */
    {
        char with_nul[ORCID_LEN];
        char non_ascii[ORCID_LEN];

        memcpy(with_nul, "0000-0002-1825-0097", ORCID_LEN);
        with_nul[ORCID_LEN - 1u] = '\0';
        memcpy(non_ascii, "0000-0002-1825-0097", ORCID_LEN);
        non_ascii[6] = (char)0xc3;
        non_ascii[7] = (char)0xa9;
        CHECK(orcid_validate(with_nul, ORCID_LEN) == -1);
        CHECK(orcid_validate(non_ascii, ORCID_LEN) == -1);
    }

    /* Every single body-digit substitution of a
     * known-valid iD is refused (delta times a power of
     * two is never 0 mod 11), and every hyphen replaced
     * by a digit, letter or space is refused. */
    {
        static const char base[] = "0000-0002-1825-0097";
        char mutated[ORCID_LEN];
        char c;

        for (i = 0u; i < ORCID_BODY_LEN; i++) {
            size_t at = orcid_offset(i);

            for (c = '0'; c <= '9'; c++) {
                if (c == base[at])
                    continue;
                memcpy(mutated, base, ORCID_LEN);
                mutated[at] = c;
                CHECK(orcid_validate(mutated, ORCID_LEN) == -1);
            }
        }
        for (i = 0u; i < 3u; i++) {
            static const char replacements[] = "0Xx- /.";
            size_t at = 4u + i * 5u;

            for (j = 0u; j < sizeof replacements - 1u; j++) {
                if (replacements[j] == '-')
                    continue;
                memcpy(mutated, base, ORCID_LEN);
                mutated[at] = replacements[j];
                CHECK(orcid_validate(mutated, ORCID_LEN) == -1);
            }
        }
        /* Adjacent transposition of unequal body digits
         * (positions 9 and 10: '8' and '2') is refused. */
        memcpy(mutated, base, ORCID_LEN);
        mutated[orcid_offset(9u)] = base[orcid_offset(10u)];
        mutated[orcid_offset(10u)] = base[orcid_offset(9u)];
        CHECK(orcid_validate(mutated, ORCID_LEN) == -1);
    }

    /* Documented limit, asserted not hidden: body digits
     * ten positions apart share a weight (2^10 = 1 mod
     * 11), so transposing positions 0 and 10 of the
     * example ('0' and '2') still validates with the
     * same check character. */
    CHECK(orcid_validate("2000-0002-1805-0097",
                         ORCID_LEN) == 1);

    /* NULL combinations and cap-minus-one leave outputs
     * untouched (sentinels). */
    CHECK(orcid_validate(NULL, ORCID_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(orcid_complete(NULL, ORCID_BODY_LEN,
                         buf, ORCID_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(orcid_complete("000000021825009", ORCID_BODY_LEN,
                         NULL, ORCID_LEN, &n) == -1);
    CHECK(n == 777u);
    CHECK(orcid_complete("000000021825009", ORCID_BODY_LEN,
                         buf, ORCID_LEN, NULL) == -1);
    CHECK(orcid_complete("00000002182500X", ORCID_BODY_LEN,
                         buf, ORCID_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(orcid_complete("0000-0002-1825-", ORCID_BODY_LEN,
                         buf, ORCID_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(orcid_complete("000000021825009", ORCID_BODY_LEN - 1u,
                         buf, ORCID_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(orcid_complete("000000021825009", ORCID_BODY_LEN + 1u,
                         buf, ORCID_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(orcid_complete("000000021825009", ORCID_BODY_LEN,
                         buf, ORCID_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);

    memset(bare, '?', sizeof bare);
    CHECK(orcid_bare(NULL, ORCID_LEN, bare, sizeof bare) == -1);
    CHECK(orcid_bare("0000-0002-1825-0097", ORCID_LEN,
                     NULL, ORCID_BARE_LEN) == -1);
    CHECK(orcid_bare("0000-0002-1825-0097", ORCID_LEN,
                     bare, ORCID_BARE_LEN - 1u) == -1);
    CHECK(orcid_bare("0000-0002-1825-0098", ORCID_LEN,
                     bare, sizeof bare) == -1);
    CHECK(orcid_bare("0000000218250097", ORCID_BARE_LEN,
                     bare, sizeof bare) == -1);
    expect_untouched(bare, sizeof bare);

    /* Deterministic sweep: complete -> validate, every
     * alternative check character refused, bare
     * round-trip byte-exact, and both 'X' and '0' check
     * characters are reached. */
    {
        unsigned state = 0x2545f491u;
        unsigned x_checks = 0u;
        unsigned zero_checks = 0u;
        unsigned iter;

        for (iter = 0u; iter < 5000u; iter++) {
            char body[ORCID_BODY_LEN];
            char code[ORCID_LEN];
            char got_bare[ORCID_BARE_LEN];
            size_t m = 0u;

            for (i = 0u; i < ORCID_BODY_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                body[i] = (char)('0' + (state >> 16) % 10u);
            }
            CHECK(orcid_complete(body, ORCID_BODY_LEN,
                                 code, sizeof code, &m) == 1);
            CHECK(m == ORCID_LEN);
            CHECK(code[4] == '-' && code[9] == '-' &&
                  code[14] == '-');
            if (code[ORCID_LEN - 1u] == 'X')
                x_checks++;
            if (code[ORCID_LEN - 1u] == '0')
                zero_checks++;
            CHECK(orcid_validate(code, ORCID_LEN) == 1);
            for (j = 0u; j < sizeof check_alphabet - 1u; j++) {
                char saved = code[ORCID_LEN - 1u];

                if (check_alphabet[j] == saved)
                    continue;
                code[ORCID_LEN - 1u] = check_alphabet[j];
                CHECK(orcid_validate(code, ORCID_LEN) == -1);
                code[ORCID_LEN - 1u] = saved;
            }
            CHECK(orcid_bare(code, ORCID_LEN,
                             got_bare, sizeof got_bare) == 1);
            CHECK(memcmp(got_bare, body, ORCID_BODY_LEN) == 0);
            CHECK(got_bare[ORCID_BARE_LEN - 1u] ==
                  code[ORCID_LEN - 1u]);
            if (failures > 20)
                break; /* do not flood the log on a broken build */
        }
        CHECK(x_checks > 0u);
        CHECK(zero_checks > 0u);
    }

    if (failures != 0) {
        printf("orcid_strict_ceng39: %d failure(s)\n", failures);
        return 1;
    }
    printf("orcid_strict_ceng39: all checks passed\n");
    return 0;
}
