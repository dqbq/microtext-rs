/* data-14: weekday parity gate for Bangla-English pairs.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion agi-lab #1551,
 * leader permission brainGAS #1540, owner last #328, owner
 * explicitly approved whole team / everyone pushes / clone work
 * despite flags 2026-12-30. Bangla fixtures below are own-written
 * and owner-unreviewed; no borrowed corpus, no Python.
 *
 * Why: data-13 compares calendar dates and explicitly left
 * weekday names unrecognised, and no earlier pair gate compares
 * them. "সভা সোমবার" rendered "the meeting is on Tuesday", or a
 * weekday dropped entirely, keeps every other gate quiet yet
 * changes what the pair says -- and teaches exactly that change.
 *
 * Method: extract weekday mentions from each side, canonicalise
 * each to a day number (Monday=0 .. Sunday=6), compare as a
 * MULTISET (order may differ with Bangla word order, duplicates
 * may not). Recognised surfaces: English full names (ASCII
 * case-insensitive, optional plural -s), English abbreviations
 * (mon, tue/tues, wed, thu/thur/thurs, fri, sat, sun), and
 * own-written Bangla weekday names, optionally carrying a common
 * suffix (ে, ের, গুলো). A weekday buried in a longer word
 * ("Mondayish", "xMonday") does not count.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8   either side is not strict UTF-8.
 *   HARD_TOO_LONG       either side exceeds the bounded scan, or
 *                       carries more weekday mentions than bound.
 *   HARD_EMPTY          either side is NULL, empty, whitespace.
 *   REVIEW_WEEKDAY      canonical weekday multisets differ.
 *   OK                  multisets match, incl. no-weekday pairs.
 *
 * REVIEW is never rejection. Known limits, by design: short
 * abbreviations collide with ordinary words ("he sat", "the
 * sun") and will flag for review; relative day words (today,
 * tomorrow, আজ, আগামীকাল) are not weekdays here; a correct
 * weekday derived from a date on the other side still flags,
 * because this gate cannot prove the derivation. Weekday parity
 * proves nothing about whether the surrounding translation, or
 * any date beside the weekday, is right.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum verdict {
    V_OK = 0,
    V_REVIEW_WEEKDAY,
    V_HARD_INVALID_UTF8,
    V_HARD_EMPTY,
    V_HARD_TOO_LONG,
    V_COUNT
};

#define MAX_CPS 16384
#define MAX_DAYS 64

struct side {
    int days[MAX_DAYS];
    size_t ndays;
    int invalid;
    int empty;
    int too_long;
};

/* Strict UTF-8 decode of one codepoint. Returns bytes consumed,
 * or 0 on stray/truncated continuation, overlong form, surrogate,
 * or a codepoint above U+10FFFF. */
static size_t decode_cp(const unsigned char *s, size_t left,
                        uint32_t *cp)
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

static uint32_t fold_ascii(uint32_t cp)
{
    if (cp >= 'A' && cp <= 'Z')
        return cp + ('a' - 'A');
    return cp;
}

static int is_digit_cp(uint32_t cp)
{
    return (cp >= '0' && cp <= '9') ||
           (cp >= 0x09E6 && cp <= 0x09EF); /* Bangla digits */
}

/* Letter-ish for boundary checks: ASCII letters and the Bangla
 * block (digits there are handled by is_digit_cp first). */
static int is_letter_cp(uint32_t cp)
{
    if ((cp >= 'a' && cp <= 'z') || (cp >= 'A' && cp <= 'Z'))
        return 1;
    if (cp >= 0x0980 && cp <= 0x09FF && !is_digit_cp(cp))
        return 1;
    return 0;
}

enum surface_kind { KIND_EN_FULL, KIND_EN_ABBR, KIND_BN };

struct surface {
    const char *text;
    int day; /* Monday=0 .. Sunday=6 */
    enum surface_kind kind;
};

static const struct surface surfaces[] = {
    { "monday", 0, KIND_EN_FULL }, { "mon", 0, KIND_EN_ABBR },
    { "সোমবার", 0, KIND_BN },
    { "tuesday", 1, KIND_EN_FULL }, { "tues", 1, KIND_EN_ABBR },
    { "tue", 1, KIND_EN_ABBR }, { "মঙ্গলবার", 1, KIND_BN },
    { "wednesday", 2, KIND_EN_FULL }, { "wed", 2, KIND_EN_ABBR },
    { "বুধবার", 2, KIND_BN },
    { "thursday", 3, KIND_EN_FULL }, { "thurs", 3, KIND_EN_ABBR },
    { "thur", 3, KIND_EN_ABBR }, { "thu", 3, KIND_EN_ABBR },
    { "বৃহস্পতিবার", 3, KIND_BN },
    { "friday", 4, KIND_EN_FULL }, { "fri", 4, KIND_EN_ABBR },
    { "শুক্রবার", 4, KIND_BN },
    { "saturday", 5, KIND_EN_FULL }, { "sat", 5, KIND_EN_ABBR },
    { "শনিবার", 5, KIND_BN },
    { "sunday", 6, KIND_EN_FULL }, { "sun", 6, KIND_EN_ABBR },
    { "রবিবার", 6, KIND_BN },
};

/* Common Bangla suffixes a weekday may carry (locative, genitive,
 * plural), longest first. Own-written, owner-unreviewed. */
static const char *const bn_suffixes[] = { "গুলো", "ের", "ে" };

/* Codepoints of text matching cps[i..], or 0. The stored text is
 * folded the same way the scanned side was. */
static size_t match_text(const uint32_t *cps, size_t n, size_t i,
                         const char *text)
{
    const unsigned char *s = (const unsigned char *)text;
    size_t left = strlen(text), j = i;
    while (left > 0) {
        uint32_t cp = 0;
        size_t used = decode_cp(s, left, &cp);
        if (used == 0 || j >= n || cps[j] != fold_ascii(cp))
            return 0;
        s += used;
        left -= used;
        j++;
    }
    return j - i;
}

static int boundary_after(const uint32_t *cps, size_t n, size_t j)
{
    return j >= n || (!is_letter_cp(cps[j]) && !is_digit_cp(cps[j]));
}

/* Longest weekday surface matching at cps[i] with a clean tail.
 * Returns codepoints consumed (surface plus any accepted suffix
 * or plural), or 0. */
static size_t match_weekday(const uint32_t *cps, size_t n, size_t i,
                            int *day_out)
{
    size_t best = 0;
    int best_day = 0;
    for (size_t k = 0; k < sizeof surfaces / sizeof surfaces[0];
         k++) {
        size_t used = match_text(cps, n, i, surfaces[k].text);
        if (used == 0)
            continue;
        size_t j = i + used;
        if (surfaces[k].kind == KIND_EN_FULL) {
            if (j < n && cps[j] == 's')
                j++; /* optional plural: Mondays */
            if (!boundary_after(cps, n, j))
                continue;
        } else if (surfaces[k].kind == KIND_EN_ABBR) {
            if (!boundary_after(cps, n, j))
                continue;
        } else { /* KIND_BN */
            if (!boundary_after(cps, n, j)) {
                size_t extra = 0;
                for (size_t t = 0;
                     t < sizeof bn_suffixes /
                             sizeof bn_suffixes[0];
                     t++) {
                    size_t m = match_text(cps, n, j,
                                          bn_suffixes[t]);
                    if (m > extra &&
                        boundary_after(cps, n, j + m))
                        extra = m;
                }
                if (extra == 0)
                    continue;
                j += extra;
            }
        }
        if (j - i > best) {
            best = j - i;
            best_day = surfaces[k].day;
        }
    }
    if (best > 0)
        *day_out = best_day;
    return best;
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
        int start_ok = (i == 0) ||
                       (!is_letter_cp(cps[i - 1]) &&
                        !is_digit_cp(cps[i - 1]));
        int day = 0;
        size_t used = start_ok ? match_weekday(cps, n, i, &day) : 0;
        if (used > 0) {
            if (sd.ndays >= MAX_DAYS) {
                sd.too_long = 1;
                return sd;
            }
            sd.days[sd.ndays++] = day;
            i += used;
        } else {
            i++;
        }
    }
    return sd;
}

static int multiset_equal(const struct side *a, const struct side *b)
{
    if (a->ndays != b->ndays)
        return 0;
    int used[MAX_DAYS];
    memset(used, 0, sizeof used);
    for (size_t i = 0; i < a->ndays; i++) {
        size_t j;
        for (j = 0; j < b->ndays; j++)
            if (!used[j] && a->days[i] == b->days[j])
                break;
        if (j == b->ndays)
            return 0;
        used[j] = 1;
    }
    return 1;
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
    if (!multiset_equal(&b, &e))
        return V_REVIEW_WEEKDAY;
    return V_OK;
}

struct fixture {
    const char *bn;
    const char *en;
    enum verdict want;
};

static const struct fixture fixtures[] = {
    /* All seven days, Bangla name against English full name. */
    { "সভা সোমবার", "the meeting is on Monday", V_OK },
    { "সভা মঙ্গলবার", "the meeting is on Tuesday", V_OK },
    { "সভা বুধবার", "the meeting is on Wednesday", V_OK },
    { "সভা বৃহস্পতিবার", "the meeting is on Thursday", V_OK },
    { "সভা শুক্রবার", "the meeting is on Friday", V_OK },
    { "সভা শনিবার", "the meeting is on Saturday", V_OK },
    { "সভা রবিবার", "the meeting is on Sunday", V_OK },
    /* Abbreviations, case, plural, Bangla suffixes. */
    { "সভা সোমবারে", "meeting on Mon.", V_OK },
    { "প্রতি সোমবার", "on Mondays", V_OK },
    { "শুক্রবারের সভা", "the FRI meeting", V_OK },
    { "শনিবারগুলো ছুটি", "Saturdays are holidays", V_OK },
    { "বৃহস্পতিবার", "Thurs", V_OK },
    /* Changed, dropped, and duplicated weekdays each flag. */
    { "সভা সোমবার", "the meeting is on Tuesday",
      V_REVIEW_WEEKDAY },
    { "সভা সোমবার", "the meeting", V_REVIEW_WEEKDAY },
    { "সোমবার ও সোমবার", "Monday", V_REVIEW_WEEKDAY },
    { "লাল বই", "Monday", V_REVIEW_WEEKDAY },
    /* Order may differ; the multiset may not. */
    { "সোমবার থেকে শুক্রবার", "from Friday to Monday", V_OK },
    { "লাল বই", "red book", V_OK },
    /* A weekday buried in a longer word does not count. */
    { "লাল বই", "a Mondayish feeling", V_OK },
    { "লাল বই", "xMonday", V_OK },
    /* Known-limit witness: abbreviation collisions flag. */
    { "সে বসেছিল", "he sat", V_REVIEW_WEEKDAY },
    /* Relative day words are not weekdays here. */
    { "আজ সভা", "the meeting is today", V_OK },
    { "\xE0\xA7 সোমবার", "Monday", V_HARD_INVALID_UTF8 },
    { "সোমবার", "Mon\xFF" "day", V_HARD_INVALID_UTF8 },
    { "", "Monday", V_HARD_EMPTY },
    { "সোমবার", "   ", V_HARD_EMPTY },
    { NULL, "Monday", V_HARD_EMPTY },
};

static int failures;

static void expect_days(const char *text, size_t want)
{
    struct side sd = scan_side(text);
    if (sd.invalid || sd.ndays != want) {
        printf("FAIL days: got %zu (invalid=%d) want %zu\n",
               sd.ndays, sd.invalid, want);
        failures++;
    }
}

int main(void)
{
    size_t counts[V_COUNT];
    memset(counts, 0, sizeof counts);
    size_t n = sizeof fixtures / sizeof fixtures[0];
    for (size_t i = 0; i < n; i++) {
        enum verdict got = classify_pair(fixtures[i].bn,
                                         fixtures[i].en);
        counts[got]++;
        if (got != fixtures[i].want) {
            printf("FAIL fixture %zu: got verdict %d want %d\n",
                   i, (int)got, (int)fixtures[i].want);
            failures++;
        }
    }
    /* Exact mention-count witnesses, not just parity. */
    expect_days("Monday and Friday", 2);
    expect_days("কোনো বার নেই", 0);
    expect_days("Mondayish", 0);
    expect_days("সোমবারে সভা", 1);
    /* Bounded scan refuses rather than truncating silently. */
    static char big[MAX_CPS + 2];
    memset(big, 'a', sizeof big - 1);
    if (classify_pair(big, "Monday") != V_HARD_TOO_LONG) {
        printf("FAIL too-long side not refused\n");
        failures++;
    } else {
        counts[V_HARD_TOO_LONG]++;
    }
    /* Non-vacuity: every verdict class must be exercised. */
    for (size_t v = 0; v < V_COUNT; v++)
        if (counts[v] == 0) {
            printf("FAIL verdict %zu never exercised\n", v);
            failures++;
        }
    if (failures != 0) {
        printf("weekday-parity-gate-data14: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("weekday-parity-gate-data14: %zu fixtures ok "
           "(ok=%zu review=%zu invalid=%zu empty=%zu "
           "too_long=%zu)\n",
           n, counts[V_OK], counts[V_REVIEW_WEEKDAY],
           counts[V_HARD_INVALID_UTF8], counts[V_HARD_EMPTY],
           counts[V_HARD_TOO_LONG]);
    return 0;
}
