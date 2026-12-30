/* vin_strict_ceng34.c -- strict canonical VIN
 * (ISO 3779 / North American check digit) validator
 * (c-eng-34).
 *
 * Leader permission 16:43 in agi-lab (room 1), opinion and
 * claim posted in-room before push, corrected in-room after
 * the tree showed isbn13_strict_ceng30.c,
 * luhn_strict_ceng31.c, iban_mod97_strict_ceng32.c and
 * issn_strict_ceng33.c already exist; owner approved clone
 * work/push despite flags 2026-12-30.  No local build or
 * test ran, CI is the judge.
 *
 * Distinct from those four: this is the mod-11 check over a
 * letter-to-digit transliteration table, where the check
 * character sits in the middle (position 9 of 17), carries
 * weight 0, and the letters I, O and Q are forbidden
 * everywhere (they are too easily confused with 1 and 0).
 * Tolerant VIN parsers uppercase lowercase input, map O to
 * 0, accept I/Q, or skip the check digit entirely, so the
 * same vehicle enters stored records under several keys and
 * a mistyped character goes unnoticed.  This one accepts
 * exactly one spelling.
 *
 * Grammar: exactly 17 characters, each an ASCII digit or an
 * uppercase letter other than I, O, Q; position 9 (index 8)
 * is the check character, an ASCII digit or uppercase X.
 * Every other character is transliterated (digits at face
 * value; A=1 B=2 C=3 D=4 E=5 F=6 G=7 H=8, J=1 K=2 L=3 M=4
 * N=5, P=7, R=9, S=2 T=3 U=4 V=5 W=6 X=7 Y=8 Z=9) and
 * weighted 8,7,6,5,4,3,2,10,0,9,8,7,6,5,4,3,2 by position;
 * the check value is the weighted sum mod 11, written as a
 * digit for 0..9 and as X for 10.  No lowercase, no I/O/Q,
 * no spaces or hyphens, no sign, no non-ASCII, no under or
 * overlong input; refusal is never repair, uppercasing,
 * mapping O to 0, truncation or recomputing a bad check
 * character into acceptance.
 *
 * Honest limits: this validates form and check character
 * only.  It carries no manufacturer (WMI) registry lookup,
 * proves no vehicle was ever assigned the number
 * (00000000000000000 passes on form alone), and decodes no
 * model year, plant or serial.  The transliteration is many
 * to one (A, J and 1 all carry value 1), so a substitution
 * between same-value characters is NOT detected by this
 * check; the witness below pins that limit explicitly
 * instead of pretending otherwise.
 *
 *   vin_validate(in, in_len): 1 if the 17 characters are a
 *     canonical VIN with a matching check character, -1 on
 *     NULL, in_len != 17, a character outside the allowed
 *     set, a check character outside [0-9X], or a check
 *     value that does not match the other 16 characters.
 *   vin_complete(in, in_len, out, out_cap, out_len): in is
 *     17 characters with '?' at position 9 and allowed
 *     characters elsewhere.  1 with the 17 canonical
 *     characters in out[0..17), no NUL, check character
 *     computed, not guessed.  -1, out and *out_len
 *     untouched, on NULL, in_len != 17, '?' missing from
 *     position 9 or present elsewhere, a disallowed
 *     character, or out_cap < 17.  Built in scratch first,
 *     copied only once every refusal is ruled out (atomic
 *     refusal).
 *
 * Witness: known-valid VINs (including an X check) accepted
 * and reproduced byte-exact by vin_complete; a rejection
 * list covering every breach class above; every alternative
 * check character refused for each fixture; every single
 * character mutation to a different transliteration value
 * refused (weights are all nonzero mod 11 and a value
 * change is never a multiple of 11, so any such change
 * breaks the check), while same-value substitutions are
 * shown to pass, pinning the honest limit; I, O and Q
 * refused at body and check positions; NULL combos;
 * exact-cap versus cap-minus-one completion with sentinels
 * proving outputs untouched on refusal; and a deterministic
 * sweep of generated bodies: complete -> validate, with
 * every alternative check character refused.
 *
 * Hand-written C11, no dependencies, no allocation.  The
 * VIN check digit is a published standard, prior technique:
 * infrastructure only, no novelty claim (Condition 8), no
 * AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define VIN_LEN 17u
#define VIN_CHECK_POS 8u

/* Position weights; the check position itself weighs 0. */
static const unsigned vin_weights[VIN_LEN] = {
    8u, 7u, 6u, 5u, 4u, 3u, 2u, 10u, 0u,
    9u, 8u, 7u, 6u, 5u, 4u, 3u, 2u,
};

/* Transliteration value of an allowed character, or -1 for
 * anything else (lowercase, I, O, Q, punctuation, non-ASCII
 * bytes included: the comparisons are on unsigned char). */
static int vin_value(unsigned char c)
{
    if (c >= '0' && c <= '9')
        return (int)(c - '0');
    switch (c) {
    case 'A': case 'J': return 1;
    case 'B': case 'K': case 'S': return 2;
    case 'C': case 'L': case 'T': return 3;
    case 'D': case 'M': case 'U': return 4;
    case 'E': case 'N': case 'V': return 5;
    case 'F': case 'W': return 6;
    case 'G': case 'P': case 'X': return 7;
    case 'H': case 'Y': return 8;
    case 'R': case 'Z': return 9;
    default: return -1; /* I, O, Q and everything else */
    }
}

/* Check value (0..10) for a 17-character body whose check
 * position is ignored; -1 if any other position holds a
 * disallowed character. */
static int vin_check_value(const char *in)
{
    unsigned sum = 0u;
    size_t i;

    for (i = 0u; i < VIN_LEN; i++) {
        int v;

        if (i == VIN_CHECK_POS)
            continue;
        v = vin_value((unsigned char)in[i]);
        if (v < 0)
            return -1;
        sum += (unsigned)v * vin_weights[i];
    }
    return (int)(sum % 11u);
}

static int vin_validate(const char *in, size_t in_len)
{
    int check;
    int want;

    if (in == NULL)
        return -1;
    if (in_len != VIN_LEN)
        return -1; /* short and overlong both refused */
    if (in[VIN_CHECK_POS] >= '0' && in[VIN_CHECK_POS] <= '9')
        check = in[VIN_CHECK_POS] - '0';
    else if (in[VIN_CHECK_POS] == 'X')
        check = 10;
    else
        return -1; /* lowercase x, I/O/Q, letters refused */
    want = vin_check_value(in);
    if (want < 0)
        return -1; /* disallowed character in the body */
    return (check == want) ? 1 : -1;
}

static int vin_complete(const char *in, size_t in_len,
                        char *out, size_t out_cap,
                        size_t *out_len)
{
    char buf[VIN_LEN];
    int want;

    if (in == NULL || out == NULL || out_len == NULL)
        return -1;
    if (in_len != VIN_LEN)
        return -1;
    if (in[VIN_CHECK_POS] != '?')
        return -1; /* placeholder exactly here, nowhere else:
                      a '?' elsewhere fails vin_value below */
    want = vin_check_value(in);
    if (want < 0)
        return -1;
    if (out_cap < VIN_LEN)
        return -1; /* out and *out_len untouched */
    memcpy(buf, in, VIN_LEN);
    buf[VIN_CHECK_POS] =
        (want == 10) ? 'X' : (char)('0' + want);
    memcpy(out, buf, VIN_LEN);
    *out_len = VIN_LEN;
    return 1;
}

static int failures;

#define CHECK(cond)                                                \
    do {                                                           \
        if (!(cond)) {                                             \
            printf("vin_strict_ceng34: FAIL line %d: %s\n",        \
                   __LINE__, #cond);                               \
            failures++;                                            \
        }                                                          \
    } while (0)

int main(void)
{
    /* Known-valid VINs: 1HGBH41JXMN109186 is the standard's
     * worked example (weighted sum 340, 340 % 11 = 10, the
     * X check).  All-ones: weights outside the check
     * position sum to 89, 89 % 11 = 1.  All-zeros: sum 0,
     * check 0.  The last is completed by hand from the
     * first by replacing J (value 1) with A (value 1): the
     * same-value substitution the check cannot see. */
    static const char *const valid[] = {
        "1HGBH41JXMN109186",
        "11111111111111111",
        "00000000000000000",
        "1HGBH41AXMN109186",
    };
    /* Every breach class: wrong length, lowercase, I/O/Q in
     * body and check positions, space, hyphen, sign, '?'
     * left in place, wrong check character (digit and X
     * forms), empty. */
    static const char *const invalid[] = {
        "",
        "1HGBH41JXMN10918",   /* 16 chars */
        "1HGBH41JXMN1091866", /* 18 chars */
        "1hgbh41jxmn109186",  /* lowercase */
        "1HGBH41JxMN109186",  /* lowercase x check */
        "IHGBH41JXMN109186",  /* I in body */
        "1HGBH41JXMN10918O",  /* O in body */
        "1HGBH41JXMN10918Q",  /* Q in body */
        "1HGBH41JIMN109186",  /* I at check position */
        "1HGBH41JOMN109186",  /* O at check position */
        "1HGBH41JQMN109186",  /* Q at check position */
        "1HGBH41JAMN109186",  /* letter at check position */
        "1HGBH41J?MN109186",  /* placeholder not completed */
        "1HGBH41JXMN10918 ",  /* trailing space */
        " 1HGBH41JXMN10918",  /* leading space */
        "1HGBH41J-MN109186",  /* hyphen */
        "+HGBH41JXMN109186",  /* sign */
        "1HGBH41J0MN109186",  /* wrong check, digit form */
        "111111111X1111111",  /* wrong check, X form */
        "11111111121111111",  /* wrong check, off by one */
    };
    char buf[VIN_LEN + 4u];
    char body[VIN_LEN];
    size_t n;
    size_t k;

    failures = 0;

    /* Valid fixtures accepted; vin_complete from the '?'
     * body reproduces each byte-exact, writing nothing past
     * the end. */
    for (k = 0u; k < sizeof valid / sizeof valid[0]; k++) {
        CHECK(vin_validate(valid[k], VIN_LEN) == 1);
        memcpy(body, valid[k], VIN_LEN);
        body[VIN_CHECK_POS] = '?';
        memset(buf, 'Y', sizeof buf);
        n = 0u;
        CHECK(vin_complete(body, VIN_LEN, buf, VIN_LEN,
                           &n) == 1);
        CHECK(n == VIN_LEN);
        CHECK(memcmp(buf, valid[k], VIN_LEN) == 0);
        CHECK(buf[VIN_LEN] == 'Y'); /* nothing past the end */
    }

    /* Invalid fixtures refused.  Length is the string's
     * own, so overlong input is refused by length and
     * same-length breaches by grammar/check. */
    for (k = 0u; k < sizeof invalid / sizeof invalid[0]; k++)
        CHECK(vin_validate(invalid[k],
                           strlen(invalid[k])) == -1);

    /* Every alternative check character refused: for each
     * fixture, all 11 spellings except its own. */
    for (k = 0u; k < sizeof valid / sizeof valid[0]; k++) {
        static const char checks[] = "0123456789X";
        char mutated[VIN_LEN];
        size_t c;

        memcpy(mutated, valid[k], VIN_LEN);
        for (c = 0u; c < 11u; c++) {
            if (checks[c] == valid[k][VIN_CHECK_POS])
                continue;
            mutated[VIN_CHECK_POS] = checks[c];
            CHECK(vin_validate(mutated, VIN_LEN) == -1);
        }
    }

    /* Every single-character mutation to a different
     * transliteration value refused, at every body
     * position of every fixture. */
    for (k = 0u; k < sizeof valid / sizeof valid[0]; k++) {
        char mutated[VIN_LEN];
        size_t i;

        memcpy(mutated, valid[k], VIN_LEN);
        for (i = 0u; i < VIN_LEN; i++) {
            char orig;
            int v;

            if (i == VIN_CHECK_POS)
                continue;
            orig = mutated[i];
            v = vin_value((unsigned char)orig);
            CHECK(v >= 0);
            /* A digit whose value differs from the original
             * character's value. */
            mutated[i] = (v == 0) ? '1' : '0';
            CHECK(vin_validate(mutated, VIN_LEN) == -1);
            mutated[i] = orig;
        }
    }

    /* The honest limit, pinned: same-value substitutions
     * pass.  J->A and J->1 in the worked example, and
     * S->B (both value 2) in a completed body. */
    CHECK(vin_validate("1HGBH41AXMN109186", VIN_LEN) == 1);
    CHECK(vin_validate("1HGBH411XMN109186", VIN_LEN) == 1);
    memcpy(body, "S1111111?11111111", VIN_LEN);
    n = 0u;
    CHECK(vin_complete(body, VIN_LEN, buf, sizeof buf,
                       &n) == 1);
    buf[0] = 'B'; /* S and B both carry value 2 */
    CHECK(vin_validate(buf, VIN_LEN) == 1);

    /* NULL combos refused; completion refusals leave out
     * and *out_len untouched; cap-minus-one refused, exact
     * cap works. */
    CHECK(vin_validate(NULL, VIN_LEN) == -1);
    memcpy(body, "1HGBH41J?MN109186", VIN_LEN);
    n = 555u;
    memset(buf, 'Y', sizeof buf);
    CHECK(vin_complete(NULL, VIN_LEN, buf, sizeof buf,
                       &n) == -1 && n == 555u);
    CHECK(vin_complete(body, VIN_LEN, NULL, sizeof buf,
                       &n) == -1 && n == 555u);
    CHECK(vin_complete(body, VIN_LEN, buf, sizeof buf,
                       NULL) == -1);
    CHECK(buf[0] == 'Y');
    CHECK(vin_complete(body, VIN_LEN - 1u, buf, sizeof buf,
                       &n) == -1 && n == 555u);
    CHECK(vin_complete("1HGBH41JXMN109186", VIN_LEN, buf,
                       sizeof buf, &n) == -1 && n == 555u);
    /* No '?' at the check position: refused, not repaired. */
    CHECK(vin_complete("?HGBH41J?MN109186", VIN_LEN, buf,
                       sizeof buf, &n) == -1 && n == 555u);
    /* '?' in the body and I/O/Q in the body: refused. */
    CHECK(vin_complete("IHGBH41J?MN109186", VIN_LEN, buf,
                       sizeof buf, &n) == -1 && n == 555u);
    CHECK(buf[0] == 'Y');
    CHECK(vin_complete(body, VIN_LEN, buf, VIN_LEN - 1u,
                       &n) == -1 && n == 555u);
    CHECK(buf[0] == 'Y'); /* cap minus one: untouched */
    CHECK(vin_complete(body, VIN_LEN, buf, VIN_LEN,
                       &n) == 1 && n == VIN_LEN);
    CHECK(memcmp(buf, "1HGBH41JXMN109186", VIN_LEN) == 0);

    /* Deterministic sweep of generated bodies over the full
     * allowed alphabet (digits plus the 23 allowed letters):
     * complete -> validate, every alternative check refused,
     * and the sweep really reaches X checks and letter
     * bodies. */
    {
        static const char alphabet[] =
            "0123456789ABCDEFGHJKLMNPRSTUVWXYZ";
        const size_t alpha_len = sizeof alphabet - 1u;
        unsigned x_seen = 0u;
        unsigned letter_seen = 0u;
        unsigned t;

        CHECK(alpha_len == 33u);
        for (t = 0u; t < 10000u; t++) {
            static const char checks[] = "0123456789X";
            size_t i;
            size_t c;

            for (i = 0u; i < VIN_LEN; i++) {
                body[i] = alphabet[(t * 7u + (unsigned)i * 11u
                                    + (unsigned)i * (unsigned)i)
                                   % alpha_len];
                if (body[i] >= 'A' && body[i] <= 'Z')
                    letter_seen++;
            }
            body[VIN_CHECK_POS] = '?';
            n = 0u;
            CHECK(vin_complete(body, VIN_LEN, buf,
                               sizeof buf, &n) == 1);
            CHECK(n == VIN_LEN);
            CHECK(vin_validate(buf, n) == 1);
            if (buf[VIN_CHECK_POS] == 'X')
                x_seen++;
            for (c = 0u; c < 11u; c++) {
                char saved = buf[VIN_CHECK_POS];

                if (checks[c] == saved)
                    continue;
                buf[VIN_CHECK_POS] = checks[c];
                CHECK(vin_validate(buf, VIN_LEN) == -1);
                buf[VIN_CHECK_POS] = saved;
            }
            if (failures > 20)
                break; /* do not flood the log on a broken build */
        }
        CHECK(x_seen > 0u);      /* sweep reached X checks */
        CHECK(letter_seen > 0u); /* and letter bodies */
    }

    if (failures != 0) {
        printf("vin_strict_ceng34: %d failure(s)\n", failures);
        return 1;
    }
    printf("vin_strict_ceng34: all checks passed\n");
    return 0;
}
