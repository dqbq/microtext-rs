/* issn_strict_ceng33.c -- strict canonical ISSN
 * (ISO 3297) validator (c-eng-33).
 *
 * Leader permission brainGAS #2364 in agi-lab, opinions
 * posted in-room (#2370, corrected #2377 after the repo
 * tree showed uuid_strict_ceng25.c already exists) before
 * push; owner approved clone work/push despite flags
 * 2026-12-30.  No local build/test ran, CI is the judge.
 *
 * Distinct from c-eng-32 IBAN (mod-97 over an alphanumeric
 * rearrangement), c-eng-31 Luhn (mod-10 doubling) and
 * c-eng-30 ISBN-13 (1/3 weights, 978/979 prefix): this is
 * the mod-11 weighted check where the check value 10 is
 * written as the letter X.  Tolerant ISSN parsers strip the
 * hyphen, accept a lowercase x, or skip the check character
 * entirely, so "00280836", "1050-124x" and a mistyped final
 * character all enter stored records as different (or
 * wrong) keys for the same serial.  This one accepts
 * exactly one spelling.
 *
 * Grammar: exactly 9 characters, dddd-dddC -- seven ASCII
 * digits, a hyphen at position 4 and nowhere else, and a
 * check character C that is an ASCII digit or uppercase X.
 * The first seven digits carry weights 8,7,6,5,4,3,2; the
 * check value is (11 - weighted_sum % 11) % 11, written as
 * a digit for 0..9 and as X for 10.  No missing or extra
 * hyphen, no spaces, no lowercase x, no sign, no
 * whitespace, no non-ASCII, no under/overlong input;
 * refusal is never repair, stripping, uppercasing,
 * truncation or recomputing a bad check character into
 * acceptance.
 *
 * Honest limits: this validates form and check character
 * only.  It carries no ISSN registry lookup, proves no
 * serial was ever assigned the number (0000-0000 passes on
 * form alone), and says nothing about title, publisher or
 * medium (print versus electronic ISSNs share this form).
 *
 * Values are packed as body * 11 + check_value, where body
 * is the seven digits as a number (0..9999999, leading
 * zeros restored by formatting) and check_value is 0..10.
 *
 *   issn_parse(in, in_len, out_value): 1 with *out_value
 *     the packed value.  -1, *out_value untouched, on NULL
 *     in/out, in_len != 9, a hyphen missing or misplaced, a
 *     non-digit in the seven body positions, a check
 *     character outside [0-9X], or a check value that does
 *     not match the body.
 *   issn_format(value, out, out_cap, out_len): 1 with the
 *     9 canonical characters in out[0..9), no NUL.  -1, out
 *     and *out_len untouched, on NULL, a packed value whose
 *     body exceeds 9999999 or whose check value does not
 *     match its body, or out_cap < 9.  Built in scratch
 *     first, copied only once every refusal is ruled out
 *     (atomic refusal).
 *   issn_complete(body, out_value): body is the seven
 *     digits as a number (0..9999999).  1 with the packed
 *     value, check value computed, not guessed.  -1,
 *     *out_value untouched, on NULL out or body > 9999999.
 *
 * Witness: known-valid ISSNs (including an X check) round-
 * tripped byte-exact; a rejection list covering every
 * breach class above, each with a sentinel proving the
 * output untouched; exact-cap versus cap-minus-one
 * formatting; NULL combos; complete() at both body
 * boundaries and just outside; every alternative check
 * character refused for each fixture; every single body
 * digit mutation refused (weights 2..8 are all nonzero
 * mod 11 and a digit change is never a multiple of 11, so
 * any one changed digit breaks the check); and a strided
 * sweep of bodies: complete -> format -> parse -> identity,
 * with the formatted check character verified against the
 * grammar independently of the packed value.
 *
 * Hand-written C11, no dependencies, no allocation.  ISSN
 * is a published standard, prior technique: infrastructure
 * only, no novelty claim (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define ISSN_LEN 9u
#define ISSN_BODY_DIGITS 7u
#define ISSN_BODY_MAX 9999999u
#define ISSN_HYPHEN_POS 4u

/* Check value (0..10) for a body; caller guarantees
 * body <= ISSN_BODY_MAX so digit extraction is exact. */
static unsigned issn_check_value(uint32_t body)
{
    unsigned sum = 0u;
    unsigned i;

    /* From the right the body digits carry weights
     * 2,3,4,5,6,7,8 (8 down to 2 from the left). */
    for (i = 0u; i < ISSN_BODY_DIGITS; i++) {
        sum += (unsigned)(body % 10u) * (2u + i);
        body /= 10u;
    }
    return (11u - sum % 11u) % 11u;
}

static int issn_value_valid(uint32_t value)
{
    uint32_t body = value / 11u;
    unsigned check = (unsigned)(value % 11u);

    if (body > ISSN_BODY_MAX)
        return 0;
    return check == issn_check_value(body);
}

static int issn_parse(const char *in, size_t in_len,
                      uint32_t *out_value)
{
    uint32_t body = 0u;
    unsigned check;
    size_t i;

    if (in == NULL || out_value == NULL)
        return -1;
    if (in_len != ISSN_LEN)
        return -1; /* hyphenless and overlong both refused */
    if (in[ISSN_HYPHEN_POS] != '-')
        return -1; /* the one hyphen, exactly here */
    for (i = 0u; i < ISSN_LEN; i++) {
        if (i == ISSN_HYPHEN_POS || i == ISSN_LEN - 1u)
            continue;
        if (in[i] < '0' || in[i] > '9')
            return -1; /* letters/spaces/signs never stripped */
        body = body * 10u + (uint32_t)(in[i] - '0');
    }
    if (in[ISSN_LEN - 1u] >= '0' && in[ISSN_LEN - 1u] <= '9')
        check = (unsigned)(in[ISSN_LEN - 1u] - '0');
    else if (in[ISSN_LEN - 1u] == 'X')
        check = 10u;
    else
        return -1; /* lowercase x and everything else refused */
    if (check != issn_check_value(body))
        return -1; /* bad check character */
    *out_value = body * 11u + (uint32_t)check;
    return 1;
}

static int issn_format(uint32_t value, char *out, size_t out_cap,
                       size_t *out_len)
{
    char buf[ISSN_LEN];
    uint32_t body;
    unsigned check;
    unsigned i;

    if (out == NULL || out_len == NULL)
        return -1;
    if (!issn_value_valid(value))
        return -1;
    if (out_cap < ISSN_LEN)
        return -1; /* out and *out_len untouched */
    body = value / 11u;
    check = (unsigned)(value % 11u);
    buf[ISSN_HYPHEN_POS] = '-';
    buf[ISSN_LEN - 1u] =
        (check == 10u) ? 'X' : (char)('0' + (int)check);
    /* Seven body digits right to left, skipping the hyphen
     * slot: positions 7,6,5 then 3,2,1,0. */
    for (i = 0u; i < ISSN_BODY_DIGITS; i++) {
        size_t pos = (i < 3u) ? (7u - i) : (6u - i);

        buf[pos] = (char)('0' + (int)(body % 10u));
        body /= 10u;
    }
    memcpy(out, buf, ISSN_LEN);
    *out_len = ISSN_LEN;
    return 1;
}

static int issn_complete(uint32_t body, uint32_t *out_value)
{
    if (out_value == NULL)
        return -1;
    if (body > ISSN_BODY_MAX)
        return -1;
    *out_value = body * 11u + (uint32_t)issn_check_value(body);
    return 1;
}

static int failures;

#define CHECK(cond)                                                     \
    do {                                                                \
        if (!(cond)) {                                                  \
            printf("issn_strict_ceng33: FAIL line %d: %s\n",            \
                   __LINE__, #cond);                                    \
            failures++;                                                 \
        }                                                               \
    } while (0)

#define SENTINEL 0xDEADBEEFu

int main(void)
{
    /* Known-valid ISSNs: 0028-0836 (Nature), 0317-8471 and
     * 1050-124X (the standard's own worked examples, the
     * second proving the X check), plus boundary bodies
     * completed by hand: 0000-0000 (sum 0, check 0),
     * 1111-1119 (sum 35, 35 % 11 = 2, check 9) and
     * 9999-9994 (sum 315, 315 % 11 = 7, check 4). */
    static const char *const valid[] = {
        "0028-0836", "0317-8471", "1050-124X",
        "0000-0000", "1111-1119", "9999-9994",
    };
    /* Every breach class: wrong length, hyphen missing /
     * misplaced / doubled, lowercase x, X or letter in the
     * body, spaces, sign, wrong check character (digit and
     * X forms), empty. */
    static const char *const invalid[] = {
        "",           "00280836",  "0028-08360", "002-80836",
        "00288-036",  "0028--836", "0028_0836",  "1050-124x",
        "105X-124X",  "0028-08A6", " 028-0836",  "0028-083 ",
        "+028-0836",  "0028-0837", "0028-083X",  "1050-1240",
        "1050-1249",  "9999-999X", "0000-0001",
    };
    char buf[ISSN_LEN + 4u];
    uint32_t value;
    uint32_t out;
    size_t n;
    size_t k;

    failures = 0;

    /* Valid fixtures: parse, format back byte-exact, and
     * complete() from the body reproduces the same value. */
    for (k = 0u; k < sizeof valid / sizeof valid[0]; k++) {
        uint32_t completed = SENTINEL;

        value = SENTINEL;
        CHECK(issn_parse(valid[k], ISSN_LEN, &value) == 1);
        CHECK(value != SENTINEL);
        memset(buf, 'Y', sizeof buf);
        n = 0u;
        CHECK(issn_format(value, buf, ISSN_LEN, &n) == 1);
        CHECK(n == ISSN_LEN);
        CHECK(memcmp(buf, valid[k], ISSN_LEN) == 0);
        CHECK(buf[ISSN_LEN] == 'Y'); /* nothing past the end */
        CHECK(issn_complete(value / 11u, &completed) == 1);
        CHECK(completed == value);
    }

    /* Invalid fixtures refused, output untouched.  Length
     * is the string's own, so overlong input is refused by
     * length and same-length breaches by grammar/check. */
    for (k = 0u; k < sizeof invalid / sizeof invalid[0]; k++) {
        value = SENTINEL;
        CHECK(issn_parse(invalid[k], strlen(invalid[k]),
                         &value) == -1);
        CHECK(value == SENTINEL);
    }

    /* Every alternative check character refused: for each
     * fixture, all 11 spellings except its own. */
    for (k = 0u; k < sizeof valid / sizeof valid[0]; k++) {
        static const char checks[] = "0123456789X";
        char mutated[ISSN_LEN];
        size_t c;

        memcpy(mutated, valid[k], ISSN_LEN);
        for (c = 0u; c < 11u; c++) {
            if (checks[c] == valid[k][ISSN_LEN - 1u])
                continue;
            mutated[ISSN_LEN - 1u] = checks[c];
            value = SENTINEL;
            CHECK(issn_parse(mutated, ISSN_LEN, &value) == -1);
            CHECK(value == SENTINEL);
        }
    }

    /* Every single body-digit mutation refused. */
    for (k = 0u; k < sizeof valid / sizeof valid[0]; k++) {
        char mutated[ISSN_LEN];
        size_t i;

        memcpy(mutated, valid[k], ISSN_LEN);
        for (i = 0u; i < ISSN_LEN - 1u; i++) {
            char orig;

            if (i == ISSN_HYPHEN_POS)
                continue;
            orig = mutated[i];
            mutated[i] =
                (char)('0' + (orig - '0' + 1) % 10);
            value = SENTINEL;
            CHECK(issn_parse(mutated, ISSN_LEN, &value) == -1);
            CHECK(value == SENTINEL);
            mutated[i] = orig;
        }
    }

    /* NULL combos and invalid format values refused,
     * untouched; cap-minus-one refused, exact cap works. */
    value = SENTINEL;
    CHECK(issn_parse(NULL, ISSN_LEN, &value) == -1);
    CHECK(value == SENTINEL);
    CHECK(issn_parse("0028-0836", ISSN_LEN, NULL) == -1);
    n = 555u;
    memset(buf, 'Y', sizeof buf);
    CHECK(issn_format(28083u * 11u + 6u, NULL, sizeof buf,
                      &n) == -1 && n == 555u);
    CHECK(issn_format(28083u * 11u + 6u, buf, sizeof buf,
                      NULL) == -1);
    CHECK(issn_format(28083u * 11u + 7u, buf, sizeof buf,
                      &n) == -1); /* check mismatch */
    CHECK(n == 555u && buf[0] == 'Y');
    CHECK(issn_format((ISSN_BODY_MAX + 1u) * 11u, buf,
                      sizeof buf, &n) == -1); /* body too big */
    CHECK(n == 555u && buf[0] == 'Y');
    CHECK(issn_format(UINT32_MAX, buf, sizeof buf, &n) == -1);
    CHECK(n == 555u && buf[0] == 'Y');
    CHECK(issn_format(28083u * 11u + 6u, buf, ISSN_LEN - 1u,
                      &n) == -1); /* cap minus one */
    CHECK(n == 555u && buf[0] == 'Y');
    CHECK(issn_format(28083u * 11u + 6u, buf, ISSN_LEN,
                      &n) == 1 && n == ISSN_LEN);
    CHECK(memcmp(buf, "0028-0836", ISSN_LEN) == 0);

    /* complete(): boundaries, just outside, NULL, X body. */
    out = SENTINEL;
    CHECK(issn_complete(0u, &out) == 1 && out == 0u);
    CHECK(issn_complete(ISSN_BODY_MAX, &out) == 1 &&
          out == ISSN_BODY_MAX * 11u + 4u);
    CHECK(issn_complete(1050124u, &out) == 1 &&
          out == 1050124u * 11u + 10u); /* the X check */
    out = SENTINEL;
    CHECK(issn_complete(ISSN_BODY_MAX + 1u, &out) == -1 &&
          out == SENTINEL);
    CHECK(issn_complete(UINT32_MAX, &out) == -1 &&
          out == SENTINEL);
    CHECK(issn_complete(0u, NULL) == -1);

    /* Strided sweep (stride 101, coprime to 11 so check
     * values cycle through all residues including X):
     * complete -> format -> parse is the identity, and the
     * formatted spelling independently satisfies the
     * grammar shape. */
    {
        uint32_t body;
        unsigned x_seen = 0u;

        for (body = 0u; body <= ISSN_BODY_MAX; body += 101u) {
            uint32_t full = SENTINEL, back = SENTINEL;

            CHECK(issn_complete(body, &full) == 1);
            CHECK(full / 11u == body);
            n = 0u;
            CHECK(issn_format(full, buf, sizeof buf, &n) == 1);
            CHECK(n == ISSN_LEN && buf[ISSN_HYPHEN_POS] == '-');
            if (buf[ISSN_LEN - 1u] == 'X')
                x_seen++;
            CHECK(issn_parse(buf, n, &back) == 1);
            CHECK(back == full);
            if (failures > 20)
                break; /* do not flood the log on a broken build */
        }
        CHECK(x_seen > 0u); /* sweep really reached X checks */
    }

    if (failures != 0) {
        printf("issn_strict_ceng33: %d failure(s)\n", failures);
        return 1;
    }
    printf("issn_strict_ceng33: all checks passed\n");
    return 0;
}
