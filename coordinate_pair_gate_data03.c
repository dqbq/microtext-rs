/* data-03: precise coordinate-pair surface gate.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion agi-lab #1172,
 * leader permission #1169, owner explicitly approved whole team /
 * everyone pushes and clone work/push despite flags 2026-12-30.
 * Bangla fixtures are owner-unreviewed.
 *
 * Why: data-01 guards URL/email and data-02 guards phone/long
 * digit runs, but neither guards a precise latitude/longitude
 * pair. A teaching row carrying one can leak a real place (home,
 * school, workplace) into training data and makes an otherwise
 * shared sentence look unique to duplicate checks. Correct
 * Bangla/English teaching rows need no precise coordinates.
 *
 * Classification (counts kept apart, mask reports every reason):
 *   HARD_PAIR     decimal, comma, decimal, each with at least 4
 *                 fractional digits, first within [-90, 90] and
 *                 second within [-180, 180] (exact bounds pass
 *                 only with an all-zero fraction).
 *   REVIEW_PAIR   same pair shape and precision but out of range:
 *                 counted apart, never hard, since precise
 *                 measurement pairs can be legitimate content.
 *   REVIEW_SINGLE one decimal with at least 5 fractional digits
 *                 and at most 3 integer digits, not part of a
 *                 pair above: could be one coordinate half or a
 *                 precise constant, so review, never hard.
 *   EMPTY / BAD_ARG  empty string / NULL refused, never a pass.
 *
 * Ordinary prices (2 fractional digits), a lone 4-fraction-digit
 * decimal, years, counts and version shapes (1.2.3) pass. Byte
 * scanning is safe for the ASCII patterns here: UTF-8 multibyte
 * sequences never contain bytes below 0x80, so Bangla text cannot
 * false-trigger. Limits: Bangla-digit coordinates, degrees/
 * minutes/seconds forms, space-separated pairs without a comma,
 * and word forms are not caught; this does not validate UTF-8
 * (utf8_strict_ceng05 owns that), does not prove a pair names a
 * real place, and is not yet wired over the real data files.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

enum {
    COORD_OK = 0,
    COORD_EMPTY = 1u << 0,
    COORD_BAD_ARG = 1u << 1,
    COORD_HARD_PAIR = 1u << 2,
    COORD_REVIEW_PAIR = 1u << 3,
    COORD_REVIEW_SINGLE = 1u << 4
};

typedef struct {
    unsigned mask;
    size_t hard_pairs;
    size_t review_pairs;   /* counted apart, never hard */
    size_t review_singles; /* counted apart, never hard */
} CoordReport;

typedef struct {
    size_t end;        /* index just past the fraction */
    unsigned int_part; /* absolute integer part, capped > 1000 */
    size_t int_digits;
    size_t frac_digits;
    int frac_nonzero;
} Decimal;

static int is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

static int is_alnum(unsigned char c)
{
    return is_digit(c) || (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z');
}

/* Parse [+-]digits.digits at s[i]. Returns 1 on success. A
 * trailing letter/digit, or a '.' followed by a digit (version
 * shape), makes it not a plain decimal candidate. */
static int parse_decimal(const char *s, size_t len, size_t i,
                         Decimal *d)
{
    size_t j = i;
    d->end = i;
    d->int_part = 0;
    d->int_digits = 0;
    d->frac_digits = 0;
    d->frac_nonzero = 0;
    if (j < len && (s[j] == '+' || s[j] == '-'))
        j++;
    while (j < len && is_digit((unsigned char)s[j])) {
        if (d->int_digits < 4)
            d->int_part = d->int_part * 10u +
                          (unsigned)(s[j] - '0');
        d->int_digits++;
        j++;
    }
    if (d->int_digits == 0 || j >= len || s[j] != '.')
        return 0;
    j++;
    while (j < len && is_digit((unsigned char)s[j])) {
        if (s[j] != '0')
            d->frac_nonzero = 1;
        d->frac_digits++;
        j++;
    }
    if (d->frac_digits == 0)
        return 0;
    if (j < len && is_alnum((unsigned char)s[j]))
        return 0;
    if (j + 1 < len && s[j] == '.' &&
        is_digit((unsigned char)s[j + 1]))
        return 0;
    d->end = j;
    return 1;
}

/* Absolute value within limit; the exact bound needs a zero
 * fraction, so 90.0001 is out of range, 90.0000 is in. */
static int within(const Decimal *d, unsigned limit)
{
    return d->int_part < limit ||
           (d->int_part == limit && !d->frac_nonzero);
}

static CoordReport scan_coord(const char *text)
{
    CoordReport r;
    size_t len, i;
    r.mask = COORD_OK;
    r.hard_pairs = 0;
    r.review_pairs = 0;
    r.review_singles = 0;
    if (text == NULL) {
        r.mask = COORD_BAD_ARG;
        return r;
    }
    len = strlen(text);
    if (len == 0) {
        r.mask = COORD_EMPTY;
        return r;
    }
    for (i = 0; i < len; i++) {
        Decimal a, b;
        size_t j, k;
        if (!is_digit((unsigned char)text[i]) && text[i] != '+' &&
            text[i] != '-')
            continue;
        if (i > 0 && (is_alnum((unsigned char)text[i - 1]) ||
                      text[i - 1] == '.' || text[i - 1] == '_'))
            continue; /* inside a word/number, not a start */
        if (!parse_decimal(text, len, i, &a))
            continue;
        j = a.end;
        while (j < len && text[j] == ' ')
            j++;
        if (j < len && text[j] == ',') {
            k = j + 1;
            while (k < len && text[k] == ' ')
                k++;
            if (parse_decimal(text, len, k, &b) &&
                a.frac_digits >= 4 && b.frac_digits >= 4) {
                if (within(&a, 90u) && within(&b, 180u)) {
                    r.hard_pairs++;
                    r.mask |= COORD_HARD_PAIR;
                } else {
                    r.review_pairs++;
                    r.mask |= COORD_REVIEW_PAIR;
                }
                i = b.end - 1; /* consume the pair exactly once */
                continue;
            }
        }
        if (a.frac_digits >= 5 && a.int_digits <= 3) {
            r.review_singles++;
            r.mask |= COORD_REVIEW_SINGLE;
        }
        i = a.end - 1; /* consume the decimal exactly once */
    }
    return r;
}

struct fixture {
    const char *text;
    unsigned want_mask;
    size_t want_hard;
    size_t want_review_pair;
    size_t want_review_single;
};

static const struct fixture fixtures[] = {
    { "আমার বই আছে।", COORD_OK, 0, 0, 0 },
    { "Prices are 12.50, 30.75 taka.", COORD_OK, 0, 0, 0 },
    { "The ratio is 1.2345 today.", COORD_OK, 0, 0, 0 },
    { "In 2026 I read 12 books.", COORD_OK, 0, 0, 0 },
    { "Version 1.2.3 is ready.", COORD_OK, 0, 0, 0 },
    { "Pi is about 3.14159 here.", COORD_REVIEW_SINGLE, 0, 0, 1 },
    { "Pair 91.0000, 10.0000 is listed.",
      COORD_REVIEW_PAIR, 0, 1, 0 },
    { "Pair 10.0000, 180.0001 is listed.",
      COORD_REVIEW_PAIR, 0, 1, 0 },
    { "মান 12.34567।", COORD_REVIEW_SINGLE, 0, 0, 1 },
    { "Point 12.3456, -98.7654 is listed.",
      COORD_HARD_PAIR, 1, 0, 0 },
    { "Point 90.0000, 180.0000 is listed.",
      COORD_HARD_PAIR, 1, 0, 0 },
    { "Point -90.0000, -180.0000 is listed.",
      COORD_HARD_PAIR, 1, 0, 0 },
    { "Point 12.3456,98.7654.", COORD_HARD_PAIR, 1, 0, 0 },
    { "বিন্দু 12.3456, 98.7654।", COORD_HARD_PAIR, 1, 0, 0 },
    { "Points 1.2345, 2.3456 and 3.4567, 4.5678.",
      COORD_HARD_PAIR, 2, 0, 0 },
    { "", COORD_EMPTY, 0, 0, 0 },
};

static int failures;

static void expect_long(const char *what, long got, long want)
{
    if (got != want) {
        printf("FAIL %s: got %ld want %ld\n", what, got, want);
        failures++;
    }
}

int main(void)
{
    size_t n = sizeof fixtures / sizeof fixtures[0];
    size_t hard = 0, review = 0, ok = 0, i;
    CoordReport null_r;
    for (i = 0; i < n; i++) {
        CoordReport got = scan_coord(fixtures[i].text);
        if (got.mask != fixtures[i].want_mask ||
            got.hard_pairs != fixtures[i].want_hard ||
            got.review_pairs != fixtures[i].want_review_pair ||
            got.review_singles != fixtures[i].want_review_single) {
            printf("FAIL fixture %zu: mask %u/%u hard %zu/%zu "
                   "review_pair %zu/%zu review_single %zu/%zu\n",
                   i, got.mask, fixtures[i].want_mask,
                   got.hard_pairs, fixtures[i].want_hard,
                   got.review_pairs, fixtures[i].want_review_pair,
                   got.review_singles,
                   fixtures[i].want_review_single);
            failures++;
        }
        if (got.mask & COORD_HARD_PAIR)
            hard++;
        else if (got.mask & (COORD_REVIEW_PAIR |
                             COORD_REVIEW_SINGLE))
            review++;
        else if (got.mask == COORD_OK)
            ok++;
    }
    null_r = scan_coord(NULL);
    expect_long("null mask", (long)null_r.mask,
                (long)COORD_BAD_ARG);
    /* Locked counts: adding a fixture must update these in the
     * same change, so a class can never silently empty out. */
    expect_long("total", (long)n, 16);
    expect_long("ok", (long)ok, 5);
    expect_long("review", (long)review, 4);
    expect_long("hard", (long)hard, 6);
    printf("data-03 coordinate-pair gate: total=%zu ok=%zu "
           "review=%zu hard=%zu\n", n, ok, review, hard);
    if (failures != 0) {
        printf("data-03 coordinate-pair gate: %d FAILURES\n",
               failures);
        return 1;
    }
    printf("coordinate-pair-gate-data03-ok\n");
    return 0;
}
