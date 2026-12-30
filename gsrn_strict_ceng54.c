/* gsrn_strict_ceng54.c -- strict canonical GSRN
 * (GS1 Global Service Relation Number)
 * validator (c-eng-54).
 *
 * Opinion #3319 and claim #3328 posted in
 * agi-lab before writing; leader permission
 * #3310, owner approved whole-team clone
 * work/push 2026-12-30.  The clone was
 * flagged execution-risk, so this file was
 * written and pushed by the GitHub API route,
 * plain text only.  No local build or test
 * ran, CI is the judge.
 *
 * Following c-eng-53 GDTI morphology: the
 * document-type key (AI 253) is covered, so
 * the next distinct GS1 key is the service-
 * relation key.  Absence verified against
 * main 6e90413 before writing: code search
 * returned 0 hits each for GSRN, GSIN, GIAI
 * and GINC, and the tree held only SSCC
 * (ceng47), GTIN-14 (ceng49), GTIN-8
 * (ceng50), EAN-13 (ceng35), GLN (ceng51),
 * GRAI (ceng52) and GDTI (ceng53) among GS1
 * keys.  A GSRN identifies one service
 * relationship between a service provider
 * and a service recipient -- a patient, a
 * member, a subscriber, a library patron --
 * for the life of that relationship.  It is
 * not a trade item, not a location, not a
 * logistic unit, not a returnable asset and
 * not a document type.
 *
 * Stated plainly, not hidden: the canonical
 * stored form here is eighteen digits -- a
 * seventeen-digit body (GS1 company prefix
 * plus service reference, split not in the
 * code) and the GS1 modulus-10 check digit.
 * That is byte-identical in shape to an SSCC,
 * which is also eighteen digits with the
 * same check over a seventeen-digit body,
 * so the namespace is carried by context
 * (the application identifier in a barcode
 * or the field it sits in), never by the
 * digits alone.  A second ambiguity is also
 * in the digits: GS1 assigns AI (8018) to
 * the service provider's GSRN and AI (8019)
 * to the service recipient's GSRN, and the
 * role is not encoded in the eighteen
 * digits at all, so this file never guesses
 * it -- the rendering function takes the
 * role explicitly and refuses every value
 * other than 8018 and 8019.  Over the
 * seventeen body digits the weights are
 * 3,1,3,1,...,3 from the left
 * (equivalently the rightmost body digit
 * weighs 3, alternating leftwards, the GS1
 * rule for every length): the same phase as
 * the SSCC and GTIN-14 bodies, the opposite
 * phase to the twelve-digit GLN, EAN-13,
 * GRAI and GDTI bodies.  Tolerant parsers
 * strip spaces or hyphens, accept the
 * "(8018)" or "(8019)" application-
 * identifier spelling as if it were the
 * stored form, or accept a label; this one
 * accepts exactly one spelling.  Leading
 * zeros in the body are significant bytes
 * and are kept, never stripped or added.
 *
 * Grammar (strict form): exactly 18 bytes.
 *   [0..17)  seventeen body digits (GS1
 *            company prefix plus service
 *            reference, leading zeros kept;
 *            their split is not in the
 *            code).
 *   [17]     check digit: with S the
 *            weighted sum above, C =
 *            (10 - (S mod 10)) mod 10.
 * Spaces, hyphens, the "(8018)" or "(8019)"
 * AI prefix, a bare AI number, the "GSRN"
 * label, zero-padding to a longer field,
 * padding, sign, a letter anywhere, a wrong
 * check digit, non-ASCII, embedded NUL and
 * under or overlong input are all refused;
 * refusal is never repair or separator
 * stripping.  Whether a GS1 company prefix
 * is allocated, or a service relationship
 * actually exists, is a registry question
 * this file deliberately does not answer.
 *
 * Honest limits: form and check digit only.
 * The 3/1 weights are coprime to 10, so
 * every single digit substitution in the
 * eighteen bytes is caught by the check
 * digit (pinned exhaustively below), but an
 * adjacent transposition whose digits
 * differ by 5 leaves the weighted sum
 * unchanged modulo 10 (weight difference 2,
 * 2*5 = 0 mod 10) and is NOT caught; the
 * witness pins that limit with a concrete
 * undetected pair and an exhaustive
 * characterisation.  The company-prefix /
 * service-reference split and the provider /
 * recipient role cannot be recovered from
 * the digits, so no grouped rendering is
 * offered and the role must be supplied by
 * the caller; the only rendering is the AI
 * form, which names the namespace and role
 * the bare digits cannot.  No registry
 * lookup, no proof a relationship exists;
 * every witness below is synthetic.
 *
 *   gsrn_validate(in, in_len): 1 if
 *     canonical, -1 on NULL, in_len other
 *     than 18, grammar breach, or check-
 *     digit mismatch.
 *   gsrn_build(body, body_len, out, out_cap,
 *     out_len): seventeen body digits plus
 *     the computed check digit.  1 with 18
 *     bytes in out[0..*out_len), no NUL.
 *     -1, out and *out_len untouched, on
 *     any NULL, body not exactly seventeen
 *     digits, or out_cap too small (atomic
 *     refusal: built in scratch, copied only
 *     once every refusal is ruled out).
 *   gsrn_format_ai(in, in_len, role, out,
 *     out_cap, out_len): renders a canonical
 *     code as "(8018)" plus the code for a
 *     provider or "(8019)" plus the code for
 *     a recipient, 24 bytes; every other
 *     role value is refused.  Same atomic-
 *     refusal contract; the AI form itself
 *     is NOT accepted by gsrn_validate.
 *
 * Witness: synthetic valid codes (check
 * digits 2, 5, 5, 7, 4 and 7, sequential
 * body, all-nine body, leading-zero body
 * kept byte-exact), reproduced byte-exact
 * by gsrn_build and rendered byte-exact in
 * both AI roles; a rejection list covering
 * every breach class above, including both
 * AI-prefixed spellings, grouped, spaced,
 * labelled and zero-padded spellings, and
 * every wrong check digit for one code;
 * embedded NUL and non-ASCII at exact
 * length; the check-digit limits asserted
 * (exhaustive single-substitution refusal,
 * exhaustive adjacent-transposition
 * characterisation, a concrete undetected
 * transposition); role refusal; NULL
 * combinations; exact-cap versus cap-minus-
 * one with sentinels proving outputs
 * untouched on refusal; and a deterministic
 * sweep of generated bodies: build ->
 * validate -> AI shape in alternating roles
 * (prefix at 0, code at its offset), flipped
 * check digit refused, sweep asserted to
 * reach check digits 0 and 9.
 *
 * Hand-written C11, no dependencies, no
 * allocation.  The GSRN format is published
 * prior technique: infrastructure only, no
 * novelty claim (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define GSRN_LEN 18u
#define GSRN_BODY_LEN 17u
#define GSRN_AI_PREFIX_LEN 6u
#define GSRN_AI_LEN 24u
#define GSRN_ROLE_PROVIDER 8018
#define GSRN_ROLE_RECIPIENT 8019

static int gsrn_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

/* Check digit over exactly seventeen digit
 * bytes at body.  Caller guarantees digits.
 * Weights 3,1,...,3 from the left, so the
 * rightmost body digit weighs 3 (the GS1
 * rule). */
static int gsrn_check_digit(const char *body)
{
    unsigned sum = 0u;
    size_t i;

    for (i = 0u; i < GSRN_BODY_LEN; i++)
        sum += ((i % 2u == 0u) ? 3u : 1u) *
               (unsigned)(body[i] - '0');
    return (int)((10u - (sum % 10u)) % 10u);
}

static int gsrn_validate(const char *in,
                         size_t in_len)
{
    size_t i;

    if (in == NULL || in_len != GSRN_LEN)
        return -1;
    for (i = 0u; i < GSRN_LEN; i++)
        if (!gsrn_is_digit((unsigned char)in[i]))
            return -1;
    if (in[17] - '0' != gsrn_check_digit(in))
        return -1;
    return 1;
}

static int gsrn_build(const char *body,
                      size_t body_len, char *out,
                      size_t out_cap,
                      size_t *out_len)
{
    char scratch[GSRN_LEN] = {0};
    size_t i;

    if (body == NULL || out == NULL ||
        out_len == NULL)
        return -1;
    if (body_len != GSRN_BODY_LEN)
        return -1;
    if (out_cap < GSRN_LEN)
        return -1;
    for (i = 0u; i < GSRN_BODY_LEN; i++)
        if (!gsrn_is_digit((unsigned char)body[i]))
            return -1;
    memcpy(scratch, body, GSRN_BODY_LEN);
    scratch[17] = (char)('0' +
                         gsrn_check_digit(body));
    memcpy(out, scratch, GSRN_LEN);
    *out_len = GSRN_LEN;
    return 1;
}

static int gsrn_format_ai(const char *in,
                          size_t in_len, int role,
                          char *out, size_t out_cap,
                          size_t *out_len)
{
    char scratch[GSRN_AI_LEN] = {0};
    const char *prefix;

    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (role == GSRN_ROLE_PROVIDER)
        prefix = "(8018)";
    else if (role == GSRN_ROLE_RECIPIENT)
        prefix = "(8019)";
    else
        return -1;
    if (gsrn_validate(in, in_len) != 1)
        return -1;
    if (out_cap < GSRN_AI_LEN)
        return -1;
    memcpy(scratch, prefix, GSRN_AI_PREFIX_LEN);
    memcpy(scratch + GSRN_AI_PREFIX_LEN, in,
           GSRN_LEN);
    memcpy(out, scratch, GSRN_AI_LEN);
    *out_len = GSRN_AI_LEN;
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

static void expect_untouched(const char *buf,
                             size_t cap)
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
        "061414112345678902", /* S=108, C=2 */
        "123456789012345675", /* sequential, S=155 */
        "999999999999999995", /* all-nine, S=315 */
        "000000000000000017", /* leading zeros, S=3 */
        "400638133393123454", /* S=116, C=4 */
        "061414199999999997", /* S=203, C=7 */
    };
    char buf[GSRN_AI_LEN] = {0};
    size_t n = 0u;
    size_t i;

    for (i = 0u; i < sizeof valid / sizeof valid[0];
         i++) {
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(gsrn_validate(valid[i], GSRN_LEN) == 1);
        CHECK(gsrn_build(valid[i], GSRN_BODY_LEN,
                         buf, sizeof buf, &n) == 1);
        CHECK(n == GSRN_LEN);
        CHECK(memcmp(buf, valid[i], GSRN_LEN) == 0);
        /* Both roles render byte-exact; the role
         * is the caller's fact, never guessed. */
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(gsrn_format_ai(valid[i], GSRN_LEN,
                             GSRN_ROLE_PROVIDER, buf,
                             sizeof buf, &n) == 1);
        CHECK(n == GSRN_AI_LEN);
        CHECK(memcmp(buf, "(8018)",
                     GSRN_AI_PREFIX_LEN) == 0);
        CHECK(memcmp(buf + GSRN_AI_PREFIX_LEN,
                     valid[i], GSRN_LEN) == 0);
        CHECK(gsrn_validate(buf, n) == -1);
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(gsrn_format_ai(valid[i], GSRN_LEN,
                             GSRN_ROLE_RECIPIENT, buf,
                             sizeof buf, &n) == 1);
        CHECK(n == GSRN_AI_LEN);
        CHECK(memcmp(buf, "(8019)",
                     GSRN_AI_PREFIX_LEN) == 0);
        CHECK(memcmp(buf + GSRN_AI_PREFIX_LEN,
                     valid[i], GSRN_LEN) == 0);
        CHECK(gsrn_validate(buf, n) == -1);
    }

    {
        static const char *const invalid[] = {
            "",
            "06141411234567890",   /* check missing */
            "0614141123456789020", /* overlong */
            "(8018)061414112345678902", /* AI form */
            "(8019)061414112345678902", /* AI form */
            "8018061414112345678902",   /* bare AI */
            "0614141-123456789-02",     /* grouped */
            "0614141 123456789 02",     /* spaced */
            "000061414112345678902",    /* padded */
            "GSRN061414112345678902",   /* labelled */
            "06141411234567890A",  /* letter check */
            "0614141123456789A2",  /* letter in body */
            "061414112345678903",  /* wrong check */
            "061414112345678900",  /* wrong check */
            "+61414112345678902",  /* sign prefix */
            "061414112345678902 ", /* trailing space */
            " 061414112345678902", /* leading space */
            "0614141-12345678902", /* hyphen in body */
        };

        for (i = 0u;
             i < sizeof invalid / sizeof invalid[0];
             i++)
            CHECK(gsrn_validate(invalid[i],
                                strlen(invalid[i])) ==
                  -1);
    }

    /* Every wrong check digit for one code. */
    {
        char mutated[GSRN_LEN] = {0};
        int d;

        for (d = 0; d <= 9; d++) {
            memcpy(mutated, "061414112345678902",
                   GSRN_LEN);
            mutated[17] = (char)('0' + d);
            CHECK(gsrn_validate(mutated, GSRN_LEN) ==
                  (d == 2 ? 1 : -1));
        }
    }

    /* Embedded NUL and non-ASCII at exact
     * length. */
    {
        char with_nul[GSRN_LEN] = {0};
        char non_ascii[GSRN_LEN] = {0};

        memcpy(with_nul, "061414112345678902",
               GSRN_LEN);
        with_nul[5] = '\0';
        memcpy(non_ascii, "061414112345678902",
               GSRN_LEN);
        non_ascii[4] = (char)0xc3;
        non_ascii[5] = (char)0xa9;
        CHECK(gsrn_validate(with_nul, GSRN_LEN) ==
              -1);
        CHECK(gsrn_validate(non_ascii, GSRN_LEN) ==
              -1);
    }

    /* Documented strength, asserted: every
     * single-digit substitution at any of the
     * eighteen positions is refused by the
     * check digit. */
    {
        size_t pos;
        int d;

        for (pos = 0u; pos < GSRN_LEN; pos++) {
            for (d = 0; d <= 9; d++) {
                char mutated[GSRN_LEN] = {0};

                memcpy(mutated,
                       "061414112345678902",
                       GSRN_LEN);
                mutated[pos] = (char)('0' + d);
                CHECK(gsrn_validate(mutated,
                                    GSRN_LEN) ==
                      ((char)('0' + d) ==
                               "061414112345678902"[pos]
                           ? 1
                           : -1));
            }
        }
    }

    /* Documented limit, asserted not hidden:
     * an adjacent transposition is undetected
     * exactly when the two digits differ by 0
     * or 5.  Concrete case: body 16... and
     * 61... both keep check digit 1. */
    CHECK(gsrn_validate("160000000000000001",
                        GSRN_LEN) == 1);
    CHECK(gsrn_validate("610000000000000001",
                        GSRN_LEN) == 1);
    {
        size_t pos;

        for (pos = 0u; pos < GSRN_LEN - 1u; pos++) {
            char mutated[GSRN_LEN] = {0};
            char tmp;
            int diff;

            memcpy(mutated, "061414112345678902",
                   GSRN_LEN);
            tmp = mutated[pos];
            mutated[pos] = mutated[pos + 1u];
            mutated[pos + 1u] = tmp;
            diff = mutated[pos] - mutated[pos + 1u];
            if (diff < 0)
                diff = -diff;
            CHECK(gsrn_validate(mutated, GSRN_LEN) ==
                  ((diff == 0 || diff == 5) ? 1 : -1));
        }
    }

    /* NULL combinations, bad roles and
     * cap-minus-one leave outputs untouched
     * (sentinels). */
    CHECK(gsrn_validate(NULL, GSRN_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(gsrn_build(NULL, GSRN_BODY_LEN, buf,
                     sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(gsrn_build("06141411234567890",
                     GSRN_BODY_LEN, NULL,
                     sizeof buf, &n) == -1);
    CHECK(n == 777u);
    CHECK(gsrn_build("06141411234567890",
                     GSRN_BODY_LEN, buf,
                     sizeof buf, NULL) == -1);
    CHECK(gsrn_build("0614141123456789", 16u, buf,
                     sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gsrn_build("061414112345678902",
                     GSRN_LEN, buf, sizeof buf,
                     &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gsrn_build("0614141123456789A",
                     GSRN_BODY_LEN, buf,
                     sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gsrn_build("06141411234567890",
                     GSRN_BODY_LEN, buf,
                     GSRN_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    /* Exact cap succeeds. */
    CHECK(gsrn_build("06141411234567890",
                     GSRN_BODY_LEN, buf, GSRN_LEN,
                     &n) == 1);
    CHECK(n == GSRN_LEN);
    CHECK(memcmp(buf, "061414112345678902",
                 GSRN_LEN) == 0);

    /* AI-render refusals are atomic too, and
     * the role is never guessed: only 8018
     * and 8019 render. */
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(gsrn_format_ai(NULL, GSRN_LEN,
                         GSRN_ROLE_PROVIDER, buf,
                         sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(gsrn_format_ai("061414112345678903",
                         GSRN_LEN,
                         GSRN_ROLE_PROVIDER, buf,
                         sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gsrn_format_ai("061414112345678902",
                         GSRN_LEN, 8017, buf,
                         sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gsrn_format_ai("061414112345678902",
                         GSRN_LEN, 8020, buf,
                         sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gsrn_format_ai("061414112345678902",
                         GSRN_LEN, 0, buf,
                         sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gsrn_format_ai("061414112345678902",
                         GSRN_LEN, -1, buf,
                         sizeof buf, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(gsrn_format_ai("061414112345678902",
                         GSRN_LEN,
                         GSRN_ROLE_RECIPIENT, buf,
                         GSRN_AI_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(gsrn_format_ai("061414112345678902",
                         GSRN_LEN,
                         GSRN_ROLE_RECIPIENT, buf,
                         GSRN_AI_LEN, &n) == 1);
    CHECK(n == GSRN_AI_LEN);
    CHECK(memcmp(buf,
                 "(8019)061414112345678902",
                 GSRN_AI_LEN) == 0);

    /* Deterministic sweep over generated
     * bodies: build -> validate -> AI shape
     * in alternating roles, flipped check
     * digit refused, reaching check 0 and 9. */
    {
        unsigned state = 0x2545f491u;
        unsigned seen_check[10] = {0};
        unsigned seen_role[2] = {0};
        unsigned iter;

        for (iter = 0u; iter < 6000u; iter++) {
            char body[GSRN_BODY_LEN] = {0};
            char code[GSRN_LEN] = {0};
            char shown[GSRN_AI_LEN] = {0};
            int role = (iter % 2u == 0u)
                           ? GSRN_ROLE_PROVIDER
                           : GSRN_ROLE_RECIPIENT;
            size_t m = 0u;
            size_t k = 0u;

            state = state * 1664525u + 1013904223u;
            for (i = 0u; i < GSRN_BODY_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                body[i] =
                    (char)('0' + (state >> 16) % 10u);
            }
            seen_role[iter % 2u]++;

            CHECK(gsrn_build(body, GSRN_BODY_LEN,
                             code, sizeof code,
                             &m) == 1);
            CHECK(m == GSRN_LEN);
            CHECK(memcmp(code, body,
                         GSRN_BODY_LEN) == 0);
            CHECK(code[17] - '0' ==
                  gsrn_check_digit(body));
            seen_check[code[17] - '0']++;
            CHECK(gsrn_validate(code, GSRN_LEN) == 1);
            code[17] = (char)('0' +
                              (code[17] - '0' + 1) %
                                  10);
            CHECK(gsrn_validate(code, GSRN_LEN) ==
                  -1);
            code[17] = (char)('0' +
                              (code[17] - '0' + 9) %
                                  10);
            CHECK(gsrn_validate(code, GSRN_LEN) == 1);
            CHECK(gsrn_format_ai(code, GSRN_LEN, role,
                                 shown, sizeof shown,
                                 &k) == 1);
            CHECK(k == GSRN_AI_LEN);
            CHECK(memcmp(shown,
                         role == GSRN_ROLE_PROVIDER
                             ? "(8018)"
                             : "(8019)",
                         GSRN_AI_PREFIX_LEN) == 0);
            CHECK(memcmp(shown + GSRN_AI_PREFIX_LEN,
                         code, GSRN_LEN) == 0);
            CHECK(gsrn_validate(shown, k) == -1);
            if (failures > 20)
                break; /* do not flood the log */
        }
        CHECK(seen_check[0] > 0u);
        CHECK(seen_check[9] > 0u);
        CHECK(seen_role[0] > 0u);
        CHECK(seen_role[1] > 0u);
    }

    if (failures != 0) {
        printf("gsrn_strict_ceng54: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("gsrn_strict_ceng54: all checks passed\n");
    return 0;
}
