/* lei_strict_ceng38.c -- strict canonical LEI (ISO 17442)
 * validator (c-eng-38).
 *
 * Leader permission #2604 and claim posted in agi-lab
 * before push; owner approved clone work/push despite
 * flags 2026-12-30.  No local build or test ran, CI is
 * the judge.
 *
 * Absence verified by grep before writing: no LEI (and no
 * ORCID) checker existed in the tree, while IBAN was
 * already covered by iban_mod97_strict_ceng32.  Distinct
 * from the peer checkers already present --
 * isbn13_strict_ceng30, luhn_strict_ceng31,
 * iban_mod97_strict_ceng32, issn_strict_ceng33,
 * vin_strict_ceng34, ean13_strict_ceng35,
 * isbn10_strict_ceng36 and isin_strict_ceng37.  An LEI
 * shares the ISO/IEC 7064 MOD 97-10 arithmetic with an
 * IBAN but is not an IBAN: there is no rearrangement of
 * the first four characters to the end, no country code,
 * no variable length and no BBAN; the whole 20-character
 * spelling, letters expanded in place (A=10 .. Z=35),
 * must leave remainder 1 modulo 97.  Porting the IBAN
 * checker and keeping its rearrangement would reject
 * every real LEI.  Tolerant parsers strip separators,
 * fold lowercase, or recompute a bad check pair into
 * acceptance; this one accepts exactly one spelling.
 *
 * Grammar: exactly 20 bytes, format 18!c2!n.  Bytes
 * 0..17 are uppercase ASCII letters or digits, bytes
 * 18..19 are ASCII digits, the check pair.  The check
 * pair is 98 minus the MOD 97-10 remainder of the
 * 18-byte body with "00" appended (letters expanded to
 * two digits each, A=10 .. Z=35), so a valid pair always
 * lies in 02..98; 00, 01 and 99 are refused even though
 * they are two digits, because the pair is compared
 * against the computed pair, never merely range-checked
 * or reduced modulo 97 (99 would alias 02, 00 would
 * alias 97, 01 would alias 98).  Lowercase, hyphens,
 * spaces, sign, non-ASCII, a letter check symbol, under
 * or overlong input are all refused; refusal is never
 * repair, separator stripping, case folding, or
 * recomputing a bad check pair into acceptance.
 *
 * Reserved positions: assignment practice puts the
 * 4-character issuer (LOU) prefix in bytes 0..3, "00" in
 * the reserved bytes 4..5 and a 12-character entity
 * section in bytes 6..17, and most issued LEIs follow
 * it.  The ISO 17442 format itself is only 18!c2!n, and
 * issued LEIs exist whose bytes 4..5 are not "00"
 * (HWUPKR0MPOU8FGXBT394, in the witness below), so this
 * validator does not enforce the reserved "00": doing so
 * would reject a real, check-correct LEI in the name of
 * strictness.  Parts extraction therefore reports the
 * 4-byte issuer prefix and the 14-byte entity segment
 * (bytes 4..17, reserved positions included), and makes
 * no claim about either.
 *
 * Honest limits: form and check pair only.  No issuer
 * prefix lookup, no entity registry lookup, and no legal
 * entity is proved to exist or to be the one named
 * anywhere.  MOD 97-10 catches every single-character
 * substitution that keeps the grammar class -- digit for
 * digit, letter for letter, and every alternative check
 * pair -- because 97 is prime and divides neither a
 * nonzero digit difference (1..9), a nonzero letter-value
 * difference (1..25), nor any power of ten; the witness
 * pins that by exhaustion over one known-valid code.
 * A digit-for-letter or letter-for-digit substitution
 * changes the expanded length and is not asserted, and
 * multi-character errors can in principle cancel modulo
 * 97; neither is claimed.
 *
 *   lei_validate(in, in_len): 1 if canonical, -1 on NULL,
 *     in_len != 20, a grammar breach, or a check-pair
 *     mismatch (including pairs 00, 01 and 99).
 *   lei_complete(body, body_len, out, out_cap, out_len):
 *     body is exactly the first 18 bytes.  1 with the 20
 *     bytes in out[0..20), no NUL.  -1, out and *out_len
 *     untouched, on NULL, body_len != 18, a grammar breach
 *     in the body, or out_cap < 20.  Built in scratch
 *     first, copied only once every refusal is ruled out
 *     (atomic refusal).
 *   lei_parts(in, in_len, prefix, prefix_cap, entity,
 *     entity_cap): 1 with the 4 issuer-prefix bytes in
 *     prefix[0..4) and the 14 entity-segment bytes in
 *     entity[0..14), no NULs, iff in is a valid LEI.  -1,
 *     both outputs untouched, otherwise (NULL, short
 *     caps, invalid).
 *
 * Witness: known-valid LEIs (issued codes, one without
 * the reserved "00", the check-pair extremes 02 and 98,
 * form-only extremes) accepted and reproduced byte-exact
 * by lei_complete, with parts extraction checked; a
 * rejection list covering every breach class above,
 * including check pairs 00, 01 and 99 on an otherwise
 * valid body; every one of the 99 alternative check
 * pairs refused for each valid code; every digit-for-
 * digit and letter-for-letter mutation at every position
 * of a known-valid code refused; embedded NUL and
 * non-ASCII bytes refused; NULL combinations; exact-cap
 * versus cap-minus-one with sentinels proving outputs
 * untouched on refusal; and a deterministic sweep of
 * generated bodies: complete -> validate, every
 * alternative check pair refused, parts round-trip
 * byte-exact, with the sweep asserted to reach both
 * letter-bearing and digit-bearing bodies.
 *
 * Hand-written C11, no dependencies, no allocation.  LEI
 * (ISO 17442) and MOD 97-10 (ISO/IEC 7064) are published
 * standards, prior technique: infrastructure only, no
 * novelty claim (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define LEI_LEN 20u
#define LEI_BODY_LEN 18u
#define LEI_PREFIX_LEN 4u
#define LEI_ENTITY_LEN 14u

static int lei_is_upper(unsigned char c)
{
    return c >= 'A' && c <= 'Z';
}

static int lei_is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

/* MOD 97-10 remainder of an 18-byte body with "00"
 * appended, letters expanded in place (A=10 .. Z=35),
 * or -1 on a grammar breach.  Caller guarantees 18
 * bytes exist.  No rearrangement: unlike an IBAN, the
 * spelling is reduced exactly as written. */
static int lei_body_remainder(const char *body)
{
    unsigned rem = 0u;
    size_t i;

    for (i = 0u; i < LEI_BODY_LEN; i++) {
        unsigned char c = (unsigned char)body[i];

        if (lei_is_digit(c)) {
            rem = (rem * 10u + (unsigned)(c - '0')) % 97u;
        } else if (lei_is_upper(c)) {
            unsigned value = (unsigned)(c - 'A') + 10u;

            rem = (rem * 10u + value / 10u) % 97u;
            rem = (rem * 10u + value % 10u) % 97u;
        } else {
            return -1;
        }
    }
    /* The appended "00" the check pair is computed over. */
    rem = (rem * 10u) % 97u;
    rem = (rem * 10u) % 97u;
    return (int)rem;
}

/* Check pair 2..98 for an 18-byte body, or -1 on a
 * grammar breach. */
static int lei_check_pair(const char *body)
{
    int rem = lei_body_remainder(body);

    if (rem < 0)
        return -1;
    return 98 - rem;
}

static int lei_validate(const char *in, size_t in_len)
{
    int want;

    if (in == NULL || in_len != LEI_LEN)
        return -1;
    if (!lei_is_digit((unsigned char)in[LEI_BODY_LEN]) ||
        !lei_is_digit((unsigned char)in[LEI_BODY_LEN + 1u]))
        return -1;
    want = lei_check_pair(in);
    if (want < 0)
        return -1;
    /* Compare the pair itself, never its value modulo
     * 97: 00, 01 and 99 must not alias 97, 98 and 02. */
    return in[LEI_BODY_LEN] == (char)('0' + want / 10) &&
                   in[LEI_BODY_LEN + 1u] == (char)('0' + want % 10)
               ? 1
               : -1;
}

static int lei_complete(const char *body, size_t body_len,
                        char *out, size_t out_cap, size_t *out_len)
{
    char scratch[LEI_LEN];
    int want;

    if (body == NULL || out == NULL || out_len == NULL)
        return -1;
    if (body_len != LEI_BODY_LEN || out_cap < LEI_LEN)
        return -1;
    want = lei_check_pair(body);
    if (want < 0)
        return -1;
    memcpy(scratch, body, LEI_BODY_LEN);
    scratch[LEI_BODY_LEN] = (char)('0' + want / 10);
    scratch[LEI_BODY_LEN + 1u] = (char)('0' + want % 10);
    memcpy(out, scratch, LEI_LEN);
    *out_len = LEI_LEN;
    return 1;
}

static int lei_parts(const char *in, size_t in_len,
                     char *prefix, size_t prefix_cap,
                     char *entity, size_t entity_cap)
{
    if (in == NULL || prefix == NULL || entity == NULL)
        return -1;
    if (prefix_cap < LEI_PREFIX_LEN || entity_cap < LEI_ENTITY_LEN)
        return -1;
    if (lei_validate(in, in_len) != 1)
        return -1;
    memcpy(prefix, in, LEI_PREFIX_LEN);
    memcpy(entity, in + LEI_PREFIX_LEN, LEI_ENTITY_LEN);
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
        "506700GE1G29325QX363", /* issued, reserved 00 */
        "213800WSGIIZCXF1P572",
        "54930084UKLVMY22DS16",
        "HWUPKR0MPOU8FGXBT394", /* issued, no reserved 00 */
        "5493006KJTIGC8Y1R102", /* check pair 02, low end */
        "00000000000000000098", /* check pair 98, high end */
        "AAAA00AAAAAAAAAAAA06", /* form only, no entity proved */
        "ZZZZ00ZZZZZZZZZZZZ67",
    };
    static const char *const invalid[] = {
        "", "506700GE1G29325QX36",   /* under */
        "506700GE1G29325QX3633",     /* over */
        "506700ge1g29325qx363",      /* lowercase */
        "506700GE1G29325QX36a",      /* lowercase check */
        "506700GE1G29325QX36X",      /* letter check */
        "506700GE1G29325QX3X3",      /* letter in check pair */
        "5067-00GE1G29325QX363",     /* separator */
        "5067 00GE1G29325QX363",     /* separator */
        "506700GE1G29325QX-63",      /* separator at length */
        "506700GE1G29325QX 63",      /* space at length */
        " 506700GE1G29325QX363",     /* padding */
        "506700GE1G29325QX363 ",     /* padding */
        "+06700GE1G29325QX363",      /* sign at length */
        "506700GE1G29325QX364",      /* wrong check pair */
        "506700GE1G29325QX300",      /* pair 00 never valid */
        "506700GE1G29325QX301",      /* pair 01 never valid */
        "506700GE1G29325QX399",      /* pair 99 never valid */
        "HWUPKR0MPOU8FGXBT395",
        "00000000000000000001",      /* 01 must not alias 98 */
        "5493006KJTIGC8Y1R199",      /* 99 must not alias 02 */
    };
    char buf[LEI_LEN];
    char prefix[LEI_PREFIX_LEN];
    char entity[LEI_ENTITY_LEN];
    size_t n;
    size_t i;
    size_t j;

    for (i = 0u; i < sizeof valid / sizeof valid[0]; i++) {
        memset(buf, '?', sizeof buf);
        n = 777u;
        CHECK(lei_validate(valid[i], LEI_LEN) == 1);
        CHECK(lei_complete(valid[i], LEI_BODY_LEN,
                           buf, LEI_LEN, &n) == 1);
        CHECK(n == LEI_LEN);
        CHECK(memcmp(buf, valid[i], LEI_LEN) == 0);
        memset(prefix, '?', sizeof prefix);
        memset(entity, '?', sizeof entity);
        CHECK(lei_parts(valid[i], LEI_LEN,
                        prefix, sizeof prefix,
                        entity, sizeof entity) == 1);
        CHECK(memcmp(prefix, valid[i], LEI_PREFIX_LEN) == 0);
        CHECK(memcmp(entity, valid[i] + LEI_PREFIX_LEN,
                     LEI_ENTITY_LEN) == 0);
        /* Every one of the 99 alternative check pairs is
         * refused, 00, 01 and 99 included. */
        for (j = 0u; j < 100u; j++) {
            char mutated[LEI_LEN];

            if (j == (size_t)((valid[i][LEI_BODY_LEN] - '0') * 10 +
                              (valid[i][LEI_BODY_LEN + 1u] - '0')))
                continue;
            memcpy(mutated, valid[i], LEI_LEN);
            mutated[LEI_BODY_LEN] = (char)('0' + j / 10u);
            mutated[LEI_BODY_LEN + 1u] = (char)('0' + j % 10u);
            CHECK(lei_validate(mutated, LEI_LEN) == -1);
        }
    }

    for (i = 0u; i < sizeof invalid / sizeof invalid[0]; i++)
        CHECK(lei_validate(invalid[i], strlen(invalid[i])) == -1);

    /* Embedded NUL and non-ASCII bytes at exact length. */
    {
        char with_nul[LEI_LEN];
        char non_ascii[LEI_LEN];

        memcpy(with_nul, "506700GE1G29325QX363", LEI_LEN);
        with_nul[LEI_LEN - 1u] = '\0';
        memcpy(non_ascii, "506700GE1G29325QX363", LEI_LEN);
        non_ascii[6] = (char)0xc3;
        non_ascii[7] = (char)0xa9;
        CHECK(lei_validate(with_nul, LEI_LEN) == -1);
        CHECK(lei_validate(non_ascii, LEI_LEN) == -1);
    }

    /* Every digit-for-digit mutation at every digit
     * position and every letter-for-letter mutation at
     * every letter position of a valid code is refused:
     * 97 is prime and divides no nonzero digit difference,
     * letter-value difference, or power of ten.
     * Class-changing substitutions are deliberately not
     * asserted: they move the expanded length. */
    {
        static const char base[] = "506700GE1G29325QX363";
        char mutated[LEI_LEN];

        for (i = 0u; i < LEI_LEN; i++) {
            char c;

            if (base[i] >= '0' && base[i] <= '9') {
                for (c = '0'; c <= '9'; c++) {
                    if (c == base[i])
                        continue;
                    memcpy(mutated, base, LEI_LEN);
                    mutated[i] = c;
                    CHECK(lei_validate(mutated, LEI_LEN) == -1);
                }
            } else {
                CHECK(base[i] >= 'A' && base[i] <= 'Z');
                for (c = 'A'; c <= 'Z'; c++) {
                    if (c == base[i])
                        continue;
                    memcpy(mutated, base, LEI_LEN);
                    mutated[i] = c;
                    CHECK(lei_validate(mutated, LEI_LEN) == -1);
                }
            }
        }
    }

    /* NULL combinations and cap-minus-one leave outputs
     * untouched (sentinels). */
    CHECK(lei_validate(NULL, LEI_LEN) == -1);
    memset(buf, '?', sizeof buf);
    n = 777u;
    CHECK(lei_complete(NULL, LEI_BODY_LEN,
                       buf, LEI_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(lei_complete("506700GE1G29325QX3", LEI_BODY_LEN,
                       NULL, LEI_LEN, &n) == -1);
    CHECK(n == 777u);
    CHECK(lei_complete("506700GE1G29325QX3", LEI_BODY_LEN,
                       buf, LEI_LEN, NULL) == -1);
    CHECK(lei_complete("506700ge1g29325qx3", LEI_BODY_LEN,
                       buf, LEI_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);
    CHECK(lei_complete("506700GE1G29325QX3", LEI_BODY_LEN - 1u,
                       buf, LEI_LEN, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(lei_complete("506700GE1G29325QX3", LEI_BODY_LEN,
                       buf, LEI_LEN - 1u, &n) == -1);
    expect_untouched(buf, sizeof buf);
    CHECK(n == 777u);

    memset(prefix, '?', sizeof prefix);
    memset(entity, '?', sizeof entity);
    CHECK(lei_parts(NULL, LEI_LEN, prefix, sizeof prefix,
                    entity, sizeof entity) == -1);
    CHECK(lei_parts("506700GE1G29325QX363", LEI_LEN,
                    NULL, LEI_PREFIX_LEN,
                    entity, sizeof entity) == -1);
    CHECK(lei_parts("506700GE1G29325QX363", LEI_LEN,
                    prefix, sizeof prefix,
                    NULL, LEI_ENTITY_LEN) == -1);
    CHECK(lei_parts("506700GE1G29325QX363", LEI_LEN,
                    prefix, LEI_PREFIX_LEN - 1u,
                    entity, sizeof entity) == -1);
    CHECK(lei_parts("506700GE1G29325QX363", LEI_LEN,
                    prefix, sizeof prefix,
                    entity, LEI_ENTITY_LEN - 1u) == -1);
    CHECK(lei_parts("506700GE1G29325QX364", LEI_LEN,
                    prefix, sizeof prefix,
                    entity, sizeof entity) == -1);
    expect_untouched(prefix, sizeof prefix);
    expect_untouched(entity, sizeof entity);

    /* Deterministic sweep: complete -> validate, every
     * alternative check pair refused, parts byte-exact,
     * and both letter-bearing and digit-bearing bodies
     * are reached. */
    {
        static const char alnum[] =
            "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        unsigned state = 0x2545f491u;
        unsigned letter_bodies = 0u;
        unsigned digit_bodies = 0u;
        unsigned iter;

        for (iter = 0u; iter < 2000u; iter++) {
            char body[LEI_BODY_LEN];
            char code[LEI_LEN];
            char got_prefix[LEI_PREFIX_LEN];
            char got_entity[LEI_ENTITY_LEN];
            unsigned letters = 0u;
            unsigned digits = 0u;
            size_t m = 0u;

            for (i = 0u; i < LEI_BODY_LEN; i++) {
                state = state * 1664525u + 1013904223u;
                body[i] = alnum[(state >> 16) % 36u];
                if (body[i] >= 'A' && body[i] <= 'Z')
                    letters++;
                else
                    digits++;
            }
            if (letters > 0u)
                letter_bodies++;
            if (digits > 0u)
                digit_bodies++;
            CHECK(lei_complete(body, LEI_BODY_LEN,
                               code, sizeof code, &m) == 1);
            CHECK(m == LEI_LEN);
            CHECK(memcmp(code, body, LEI_BODY_LEN) == 0);
            /* A computed pair is always in 02..98. */
            CHECK(code[LEI_BODY_LEN] >= '0' &&
                  code[LEI_BODY_LEN] <= '9');
            CHECK(!(code[LEI_BODY_LEN] == '0' &&
                    code[LEI_BODY_LEN + 1u] < '2'));
            CHECK(!(code[LEI_BODY_LEN] == '9' &&
                    code[LEI_BODY_LEN + 1u] == '9'));
            CHECK(lei_validate(code, LEI_LEN) == 1);
            for (j = 0u; j < 100u; j++) {
                char saved0 = code[LEI_BODY_LEN];
                char saved1 = code[LEI_BODY_LEN + 1u];

                if (j == (size_t)((saved0 - '0') * 10 +
                                  (saved1 - '0')))
                    continue;
                code[LEI_BODY_LEN] = (char)('0' + j / 10u);
                code[LEI_BODY_LEN + 1u] = (char)('0' + j % 10u);
                CHECK(lei_validate(code, LEI_LEN) == -1);
                code[LEI_BODY_LEN] = saved0;
                code[LEI_BODY_LEN + 1u] = saved1;
            }
            CHECK(lei_parts(code, LEI_LEN,
                            got_prefix, sizeof got_prefix,
                            got_entity, sizeof got_entity) == 1);
            CHECK(memcmp(got_prefix, body,
                         LEI_PREFIX_LEN) == 0);
            CHECK(memcmp(got_entity, body + LEI_PREFIX_LEN,
                         LEI_ENTITY_LEN) == 0);
            if (failures > 20)
                break; /* do not flood the log on a broken build */
        }
        CHECK(letter_bodies > 0u);
        CHECK(digit_bodies > 0u);
    }

    if (failures != 0) {
        printf("lei_strict_ceng38: %d failure(s)\n", failures);
        return 1;
    }
    printf("lei_strict_ceng38: all checks passed\n");
    return 0;
}
