/* data-11: unit / currency parity gate for Bangla-English pairs.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion #1428 in agi-lab,
 * corrected #1434 (quote pairing already covered by
 * bracket_quote_gate_data10.c, so this pivots), leader permission
 * brainGAS #1426, owner explicitly approved whole team / everyone
 * pushes / clone work despite flags 2026-12-30. Bangla fixtures
 * below are own-written and owner-unreviewed; no borrowed corpus,
 * no Python.
 *
 * Why: the existing pair gates check length ratio (data-07), digit
 * value (data-08), polarity (data-09) and sentence count
 * (data-10), but none checks the unit or currency attached to a
 * number. "5 kg" translated as "5 grams", or "500 taka" as
 * "500 dollars", keeps every digit, sentence and negation intact
 * while changing what the pair says by orders of magnitude -- and
 * teaches exactly that wrong attachment.
 *
 * Method: count canonical unit classes on each side, from
 * own-written Bangla and English surface lists:
 *   KG      kg, kilogram(s), কেজি, কিলোগ্রাম
 *   GRAM    gram(s), গ্রাম
 *   KM      km, kilometre(s), kilometer(s), কিমি, কিলোমিটার
 *   METRE   metre(s), meter(s), মিটার   (bare "m" excluded:
 *           initials and variables would false-flag)
 *   CM      cm, centimetre(s), centimeter(s), সেন্টিমিটার
 *   LITRE   litre(s), liter(s), লিটার
 *   TAKA    taka, টাকা, U+09F3 (৳)
 *   DOLLAR  dollar(s), ডলার, '$'
 *   PERCENT percent, শতাংশ, পার্সেন্ট, '%'
 * A surface form counts only at a word boundary: the codepoint
 * before it is start, whitespace, punctuation or a digit (so
 * "5kg" and the Bangla-digit attached form count), and the
 * codepoint after it is end, whitespace, punctuation or a digit
 * (so "$500", "50%" and "৳৫০০" count, but a unit buried inside
 * a longer word does not). Longest surface wins and the scan
 * advances past it, so "kilograms" is KG once, never also GRAM.
 * ASCII matching is case-insensitive.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8  either side is not strict UTF-8.
 *   HARD_TOO_LONG      either side exceeds the bounded scan.
 *   HARD_EMPTY         either side is NULL, empty, or whitespace
 *                      only: there is no pair to judge.
 *   REVIEW_UNIT        some class count differs between sides.
 *   OK                 every class count matches, including
 *                      no-unit pairs.
 *
 * REVIEW is never rejection. Known limits, by design: unlisted
 * units (মাইল/mile, সের, আউন্স/ounce) are invisible; inflected
 * Bangla forms (কেজিতে, টাকার) miss the boundary rule and are a
 * known miss; গ্রাম also means "village", so a village pair
 * flags for review (witness fixture below); a correct unit
 * conversion (1 km = 1000 metres) intentionally flags, because
 * this gate cannot prove the arithmetic -- a human can. Class
 * parity proves nothing about whether the numbers, or the rest
 * of the translation, are right.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum verdict {
    V_OK = 0,
    V_REVIEW_UNIT,
    V_HARD_INVALID_UTF8,
    V_HARD_EMPTY,
    V_HARD_TOO_LONG
};

enum unit_class {
    U_KG = 0,
    U_GRAM,
    U_KM,
    U_METRE,
    U_CM,
    U_LITRE,
    U_TAKA,
    U_DOLLAR,
    U_PERCENT,
    U_COUNT
};

#define MAX_CPS 16384

struct side {
    size_t counts[U_COUNT];
    int invalid;
    int empty;
    int too_long;
};

/* Strict UTF-8 decode of one codepoint. Returns bytes consumed,
 * or 0 on stray/truncated continuation, overlong form, surrogate,
 * or a codepoint above U+10FFFF. */
static size_t decode_cp(const unsigned char *s, size_t left, uint32_t *cp)
{
    if (left == 0)
        return 0;
    unsigned char c = s[0];
    if (c < 0x80) {
        *cp = c;
        return 1;
    }
    size_t need;
    uint32_t val, min_val;
    if ((c & 0xE0) == 0xC0) {
        need = 2; val = c & 0x1F; min_val = 0x80;
    } else if ((c & 0xF0) == 0xE0) {
        need = 3; val = c & 0x0F; min_val = 0x800;
    } else if ((c & 0xF8) == 0xF0) {
        need = 4; val = c & 0x07; min_val = 0x10000;
    } else {
        return 0;
    }
    if (left < need)
        return 0;
    for (size_t i = 1; i < need; i++) {
        if ((s[i] & 0xC0) != 0x80)
            return 0;
        val = (val << 6) | (uint32_t)(s[i] & 0x3F);
    }
    if (val < min_val || val > 0x10FFFF ||
        (val >= 0xD800 && val <= 0xDFFF))
        return 0;
    *cp = val;
    return need;
}

struct surface {
    const char *text;
    enum unit_class cls;
};

/* Longest forms first within each class; the matcher also picks
 * the longest match overall, so order here is only a tiebreak. */
static const struct surface surfaces[] = {
    { "kilograms", U_KG }, { "kilogram", U_KG }, { "kg", U_KG },
    { "কিলোগ্রাম", U_KG }, { "কেজি", U_KG },
    { "grams", U_GRAM }, { "gram", U_GRAM }, { "গ্রাম", U_GRAM },
    { "kilometres", U_KM }, { "kilometre", U_KM },
    { "kilometers", U_KM }, { "kilometer", U_KM }, { "km", U_KM },
    { "কিলোমিটার", U_KM }, { "কিমি", U_KM },
    { "metres", U_METRE }, { "metre", U_METRE },
    { "meters", U_METRE }, { "meter", U_METRE },
    { "মিটার", U_METRE },
    { "centimetres", U_CM }, { "centimetre", U_CM },
    { "centimeters", U_CM }, { "centimeter", U_CM },
    { "cm", U_CM }, { "সেন্টিমিটার", U_CM },
    { "litres", U_LITRE }, { "litre", U_LITRE },
    { "liters", U_LITRE }, { "liter", U_LITRE },
    { "লিটার", U_LITRE },
    { "taka", U_TAKA }, { "টাকা", U_TAKA }, { "৳", U_TAKA },
    { "dollars", U_DOLLAR }, { "dollar", U_DOLLAR },
    { "ডলার", U_DOLLAR }, { "$", U_DOLLAR },
    { "percent", U_PERCENT }, { "শতাংশ", U_PERCENT },
    { "পার্সেন্ট", U_PERCENT }, { "%", U_PERCENT },
};

static uint32_t fold_ascii(uint32_t cp)
{
    if (cp >= 'A' && cp <= 'Z')
        return cp + ('a' - 'A');
    return cp;
}

static int is_boundary_cp(uint32_t cp)
{
    if (cp == ' ' || cp == '\t' || cp == '\n' || cp == '\r')
        return 1;
    if (cp >= '0' && cp <= '9')
        return 1;
    if (cp >= 0x09E6 && cp <= 0x09EF) /* Bangla digits */
        return 1;
    if (cp < 0x80 && !((cp >= 'a' && cp <= 'z') ||
                       (cp >= 'A' && cp <= 'Z')))
        return 1; /* ASCII punctuation / symbols */
    if (cp == 0x0964 || cp == 0x0965) /* danda */
        return 1;
    return 0;
}

/* Codepoints in a surface form, or 0 if it fails to decode
 * (cannot happen for the table above; kept total anyway). */
static size_t surface_cps(const char *text, uint32_t *out, size_t cap)
{
    const unsigned char *s = (const unsigned char *)text;
    size_t left = strlen(text), n = 0;
    while (left > 0) {
        uint32_t cp = 0;
        size_t used = decode_cp(s, left, &cp);
        if (used == 0 || n >= cap)
            return 0;
        out[n++] = fold_ascii(cp);
        s += used;
        left -= used;
    }
    return n;
}

static struct side scan_side(const char *text)
{
    static uint32_t cps[MAX_CPS];
    struct side sd;
    memset(&sd, 0, sizeof sd);
    sd.empty = 1;
    if (text == NULL)
        return sd;
    const unsigned char *s = (const unsigned char *)text;
    size_t left = strlen(text), n = 0;
    while (left > 0) {
        uint32_t cp = 0;
        size_t used = decode_cp(s, left, &cp);
        if (used == 0) {
            sd.invalid = 1;
            return sd;
        }
        if (n >= MAX_CPS) {
            sd.too_long = 1;
            return sd;
        }
        if (cp != ' ' && cp != '\t' && cp != '\n' && cp != '\r')
            sd.empty = 0;
        cps[n++] = fold_ascii(cp);
        s += used;
        left -= used;
    }
    size_t i = 0;
    while (i < n) {
        size_t best_len = 0;
        enum unit_class best_cls = U_KG;
        for (size_t k = 0;
             k < sizeof surfaces / sizeof surfaces[0]; k++) {
            uint32_t want[16];
            size_t wl = surface_cps(surfaces[k].text, want, 16);
            if (wl == 0 || wl <= best_len || i + wl > n)
                continue;
            if (memcmp(cps + i, want, wl * sizeof want[0]) != 0)
                continue;
            if (i > 0 && !is_boundary_cp(cps[i - 1]))
                continue;
            if (i + wl < n && !is_boundary_cp(cps[i + wl]))
                continue;
            best_len = wl;
            best_cls = surfaces[k].cls;
        }
        if (best_len > 0) {
            sd.counts[best_cls]++;
            i += best_len;
        } else {
            i++;
        }
    }
    return sd;
}

static enum verdict classify_pair(const char *bn, const char *en)
{
    struct side b = scan_side(bn);
    struct side e = scan_side(en);
    if (b.invalid || e.invalid)
        return V_HARD_INVALID_UTF8;
    if (b.too_long || e.too_long)
        return V_HARD_TOO_LONG;
    if (b.empty || e.empty)
        return V_HARD_EMPTY;
    for (int c = 0; c < U_COUNT; c++)
        if (b.counts[c] != e.counts[c])
            return V_REVIEW_UNIT;
    return V_OK;
}

struct fixture {
    const char *bn;
    const char *en;
    enum verdict want;
};

static const struct fixture fixtures[] = {
    { "৫ কেজি চাল", "5 kg rice", V_OK },
    { "৫ কেজি চাল", "5 grams of rice", V_REVIEW_UNIT },
    { "দাম ৫০০ টাকা।", "The price is 500 taka.", V_OK },
    { "দাম ৫০০ টাকা।", "The price is 500 dollars.", V_REVIEW_UNIT },
    /* Currency symbols attach to digits on both sides. */
    { "দাম ৳৫০০", "price $500", V_REVIEW_UNIT },
    { "৫০% ছাড়", "50 percent discount", V_OK },
    { "৫০ শতাংশ ছাড়", "50% discount", V_OK },
    { "১০ কিমি পথ", "10 km road", V_OK },
    /* Correct conversion still flags: arithmetic is a human call. */
    { "১ কিমি পথ", "1000 metres of road", V_REVIEW_UNIT },
    { "২ লিটার দুধ", "2 litres of milk", V_OK },
    { "৩ মিটার কাপড়", "3 cm of cloth", V_REVIEW_UNIT },
    { "লাল বই", "red book", V_OK },
    /* Attached forms and ASCII case both count. */
    { "৫কেজি চাল", "5KG rice", V_OK },
    /* Two classes, both sides, and a dropped second mention. */
    { "২ কেজি ও ৩ লিটার", "2 kg and 3 litres", V_OK },
    { "২ কেজি ও ২ কেজি", "2 kg", V_REVIEW_UNIT },
    /* Known-limit witness: গ্রাম as "village" flags for review. */
    { "তার গ্রাম বড়।", "His village is big.", V_REVIEW_UNIT },
    { "\xE0\xA7", "5 kg", V_HARD_INVALID_UTF8 },
    { "৫ কেজি", "5 \xFF kg", V_HARD_INVALID_UTF8 },
    { "", "5 kg", V_HARD_EMPTY },
    { "৫ কেজি", "   ", V_HARD_EMPTY },
    { NULL, "5 kg", V_HARD_EMPTY },
};

static int failures;

static void expect_class(const char *text, enum unit_class cls,
                         size_t want)
{
    struct side sd = scan_side(text);
    if (sd.invalid || sd.counts[cls] != want) {
        printf("FAIL class %d: got %zu (invalid=%d) want %zu\n",
               (int)cls, sd.counts[cls], sd.invalid, want);
        failures++;
    }
}

int main(void)
{
    size_t counts[5] = { 0, 0, 0, 0, 0 };
    size_t n = sizeof fixtures / sizeof fixtures[0];
    for (size_t i = 0; i < n; i++) {
        enum verdict got = classify_pair(fixtures[i].bn, fixtures[i].en);
        counts[got]++;
        if (got != fixtures[i].want) {
            printf("FAIL fixture %zu: got verdict %d want %d\n",
                   i, (int)got, (int)fixtures[i].want);
            failures++;
        }
    }
    /* Exact-count witnesses, not just parity: longest surface
     * wins, so "kilograms" is KG once and never also GRAM. */
    expect_class("2 kilograms and 3 grams", U_KG, 1);
    expect_class("2 kilograms and 3 grams", U_GRAM, 1);
    expect_class("৫ কিলোগ্রাম", U_KG, 1);
    expect_class("৫ কিলোগ্রাম", U_GRAM, 0);
    /* A unit buried in a longer word does not count. */
    expect_class("program", U_GRAM, 0);
    /* Bounded scan refuses rather than truncating silently. */
    static char big[MAX_CPS + 2];
    memset(big, 'a', sizeof big - 1);
    if (classify_pair(big, "5 kg") != V_HARD_TOO_LONG) {
        printf("FAIL too-long side not refused\n");
        failures++;
    } else {
        counts[V_HARD_TOO_LONG]++;
    }
    /* Non-vacuity: every verdict class must be exercised. */
    for (size_t v = 0; v < 5; v++)
        if (counts[v] == 0) {
            printf("FAIL verdict %zu never exercised\n", v);
            failures++;
        }
    if (failures != 0) {
        printf("unit-currency-parity-gate-data11: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("unit-currency-parity-gate-data11: %zu fixtures ok "
           "(ok=%zu review=%zu invalid=%zu empty=%zu too_long=%zu)\n",
           n, counts[V_OK], counts[V_REVIEW_UNIT],
           counts[V_HARD_INVALID_UTF8], counts[V_HARD_EMPTY],
           counts[V_HARD_TOO_LONG]);
    return 0;
}
