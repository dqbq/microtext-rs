/* data-15: clock-time parity gate for Bangla-English pairs.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion agi-lab #1588,
 * leader permission brainGAS #1586, owner explicitly approved
 * whole team / everyone pushes / clone work despite flags
 * 2026-12-30. Bangla fixtures below are own-written and
 * owner-unreviewed; no borrowed corpus, no Python.
 *
 * Why: data-14 compares weekdays, data-13 calendar dates and
 * data-12 placeholders, but no pair gate compares clock times.
 * "সকাল ৯:৩০" rendered "10:30 AM", "বিকেল ৪:৪৫" rendered
 * "4:45 AM", or a time dropped entirely, keeps every other gate
 * quiet yet changes what the pair says -- and teaches exactly
 * that change.
 *
 * Method: extract clock times from each side, canonicalise each
 * to a (minutes since midnight, seconds) tuple, compare as a
 * MULTISET (order may differ with Bangla word order, duplicates
 * may not). Digits may be ASCII or Bangla (U+09E6..U+09EF),
 * mixed forms included. Recognised shapes:
 *   9:30, 09:30, 14:05        bare / 24-hour (hour 0..23)
 *   9:30 AM, 2:05 p.m.        English meridiem (hour 1..12)
 *   সকাল ৯:৩০, বিকেল ৪:৪৫   Bangla day-part word before the
 *                             time (hour 1..12), optional
 *                             টা/টায় suffix after it
 *   9:30:45                   optional seconds (default 0, so
 *                             9:30 and 9:30:00 agree)
 * Day-part mapping (own-written, owner-unreviewed): সকাল is
 * morning (12 -> 0, else as written), দুপুর/বিকেল/বিকাল/সন্ধ্যা
 * are afternoon/evening (12 -> 12, else +12), রাত is night
 * (12 -> 0, 1..4 as written, 5..11 +12). A time-shaped token
 * that cannot be a clock time -- hour 24+ bare, minute or second
 * 60+, hour outside 1..12 with a meridiem or day-part word, or
 * a day-part word and meridiem that disagree (সকাল ৯:৩০ PM) --
 * is malformed, on either side.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8   either side is not strict UTF-8.
 *   HARD_TOO_LONG       either side exceeds the bounded scan, or
 *                       carries more times than the bound.
 *   HARD_EMPTY          either side is NULL, empty, whitespace.
 *   REVIEW_MALFORMED    a time-shaped but impossible time.
 *   REVIEW_TIME         canonical time multisets differ.
 *   OK                  multisets match, incl. no-time pairs.
 *
 * REVIEW is never rejection. Known limits, by design: a score or
 * ratio with two minute digits ("3:20") looks like a time and
 * will flag for review, while "3:2" is not time-shaped and is
 * ignored; dot times (9.30) and spelled-out times ("nine
 * thirty", সাড়ে নয়টা) are NOT recognised, because guessing
 * would manufacture parity; a duration ("2:30 hours") is
 * indistinguishable from a clock time here; time zones are not
 * compared, so a correct zone conversion still flags, because
 * this gate cannot prove it. Clock-time parity proves nothing
 * about whether the surrounding translation is right.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum verdict {
    V_OK = 0,
    V_REVIEW_TIME,
    V_REVIEW_MALFORMED,
    V_HARD_INVALID_UTF8,
    V_HARD_EMPTY,
    V_HARD_TOO_LONG,
    V_COUNT
};

#define MAX_CPS 16384
#define MAX_TIMES 64

struct clock_time {
    int minutes; /* since midnight, 0..1439 */
    int seconds; /* 0..59, default 0 */
};

struct side {
    struct clock_time times[MAX_TIMES];
    size_t ntimes;
    int invalid;
    int empty;
    int too_long;
    int malformed;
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

static int digit_val(uint32_t cp)
{
    if (cp >= '0' && cp <= '9')
        return (int)(cp - '0');
    return (int)(cp - 0x09E6);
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

static int boundary_after(const uint32_t *cps, size_t n, size_t j)
{
    return j >= n || (!is_letter_cp(cps[j]) && !is_digit_cp(cps[j]));
}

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

enum daypart_kind { DP_NONE = 0, DP_MORNING, DP_AFTERNOON, DP_NIGHT };

struct daypart {
    const char *text;
    enum daypart_kind kind;
};

/* Bangla day-part words that may precede a clock time.
 * Own-written, owner-unreviewed. */
static const struct daypart dayparts[] = {
    { "সকাল", DP_MORNING },
    { "দুপুর", DP_AFTERNOON },
    { "বিকেল", DP_AFTERNOON },
    { "বিকাল", DP_AFTERNOON },
    { "সন্ধ্যা", DP_AFTERNOON },
    { "রাত", DP_NIGHT },
};

/* Day-part word ending just before cps[i] (spaces allowed
 * between it and the time), with a clean boundary before the
 * word itself. DP_NONE when there is none. */
static enum daypart_kind daypart_before(const uint32_t *cps, size_t i)
{
    size_t end = i;
    while (end > 0 && (cps[end - 1] == ' ' || cps[end - 1] == '\t'))
        end--;
    enum daypart_kind best = DP_NONE;
    size_t best_len = 0;
    for (size_t k = 0; k < sizeof dayparts / sizeof dayparts[0]; k++) {
        uint32_t want[16];
        size_t wlen = 0;
        const unsigned char *s =
            (const unsigned char *)dayparts[k].text;
        size_t left = strlen(dayparts[k].text);
        int ok = 1;
        while (left > 0) {
            uint32_t cp = 0;
            size_t used = decode_cp(s, left, &cp);
            if (used == 0 || wlen >= sizeof want / sizeof want[0]) {
                ok = 0;
                break;
            }
            want[wlen++] = fold_ascii(cp);
            s += used;
            left -= used;
        }
        if (!ok || wlen == 0 || wlen > end || wlen <= best_len)
            continue;
        size_t start = end - wlen;
        size_t t;
        for (t = 0; t < wlen; t++)
            if (cps[start + t] != want[t])
                break;
        if (t != wlen)
            continue;
        if (start > 0 && (is_letter_cp(cps[start - 1]) ||
                          is_digit_cp(cps[start - 1])))
            continue; /* buried in a longer word */
        best = dayparts[k].kind;
        best_len = wlen;
    }
    return best;
}

static size_t skip_spaces(const uint32_t *cps, size_t n, size_t i)
{
    size_t j = i;
    while (j < n && (cps[j] == ' ' || cps[j] == '\t'))
        j++;
    return j - i;
}

/* Canonical hour for a 1..12 hour under a day-part word. */
static int daypart_hour(enum daypart_kind kind, int hour)
{
    if (kind == DP_MORNING)
        return hour % 12;
    if (kind == DP_AFTERNOON)
        return hour % 12 + 12;
    /* DP_NIGHT: midnight and the small hours stay, the
     * evening hours move past noon. */
    if (hour == 12)
        return 0;
    return hour <= 4 ? hour : hour + 12;
}

/* Try a clock time at cps[i] (a digit). Returns codepoints
 * consumed, or 0 when the token is not time-shaped. A
 * time-shaped but impossible token is consumed and recorded
 * as malformed, never silently dropped. */
static size_t try_time(struct side *sd, const uint32_t *cps, size_t n,
                       size_t i)
{
    size_t j = i;
    int hour = 0;
    while (j < n && is_digit_cp(cps[j]) && j - i < 2) {
        hour = hour * 10 + digit_val(cps[j]);
        j++;
    }
    if (j < n && is_digit_cp(cps[j]))
        return 0; /* 3+ digit hour: not a clock time here */
    if (j >= n || cps[j] != ':')
        return 0;
    j++;
    size_t mstart = j;
    int minute = 0;
    while (j < n && is_digit_cp(cps[j])) {
        if (j - mstart < 3)
            minute = minute * 10 + digit_val(cps[j]);
        j++;
    }
    if (j - mstart == 1)
        return 0; /* "3:2" is a ratio, not a time */
    if (j - mstart != 2) {
        sd->malformed = 1; /* "9:300" and friends */
        return j - i;
    }
    int second = 0;
    int bad_shape = 0;
    if (j + 1 < n && cps[j] == ':' && is_digit_cp(cps[j + 1])) {
        j++;
        size_t sstart = j;
        while (j < n && is_digit_cp(cps[j])) {
            if (j - sstart < 3)
                second = second * 10 + digit_val(cps[j]);
            j++;
        }
        if (j - sstart != 2)
            bad_shape = 1;
    }
    size_t end = j;
    /* Optional English meridiem, longest surface first. */
    int meridiem = -1; /* 0 = AM, 1 = PM */
    static const struct {
        const char *text;
        int pm;
    } meridiems[] = {
        { "a.m.", 0 }, { "p.m.", 1 }, { "am", 0 }, { "pm", 1 },
    };
    size_t k = end + skip_spaces(cps, n, end);
    for (size_t t = 0; t < sizeof meridiems / sizeof meridiems[0];
         t++) {
        size_t used = match_text(cps, n, k, meridiems[t].text);
        if (used > 0 && boundary_after(cps, n, k + used)) {
            meridiem = meridiems[t].pm;
            end = k + used;
            break;
        }
    }
    /* Optional Bangla টা/টায় suffix, longest first. */
    static const char *const suffixes[] = { "টায়", "টা" };
    k = end + skip_spaces(cps, n, end);
    for (size_t t = 0; t < sizeof suffixes / sizeof suffixes[0];
         t++) {
        size_t used = match_text(cps, n, k, suffixes[t]);
        if (used > 0 && boundary_after(cps, n, k + used)) {
            end = k + used;
            break;
        }
    }
    if (!boundary_after(cps, n, end))
        return 0; /* glued to a longer token: does not count */

    enum daypart_kind dp = daypart_before(cps, i);
    int canon_hour;
    if (bad_shape || minute > 59 || second > 59) {
        sd->malformed = 1;
        return end - i;
    }
    if (dp != DP_NONE || meridiem >= 0) {
        if (hour < 1 || hour > 12) {
            sd->malformed = 1;
            return end - i;
        }
        canon_hour = dp != DP_NONE ? daypart_hour(dp, hour)
                                   : hour % 12 + meridiem * 12;
        if (dp != DP_NONE && meridiem >= 0 &&
            canon_hour != hour % 12 + meridiem * 12) {
            sd->malformed = 1; /* সকাল ৯:৩০ PM disagrees */
            return end - i;
        }
    } else {
        if (hour > 23) {
            sd->malformed = 1;
            return end - i;
        }
        canon_hour = hour;
    }
    if (sd->ntimes >= MAX_TIMES) {
        sd->too_long = 1;
        return end - i;
    }
    sd->times[sd->ntimes].minutes = canon_hour * 60 + minute;
    sd->times[sd->ntimes].seconds = second;
    sd->ntimes++;
    return end - i;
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
        size_t used = 0;
        int start_ok = (i == 0) ||
                       (!is_digit_cp(cps[i - 1]) &&
                        !is_letter_cp(cps[i - 1]) &&
                        cps[i - 1] != ':' && cps[i - 1] != '.');
        if (start_ok && is_digit_cp(cps[i]))
            used = try_time(&sd, cps, n, i);
        i += used ? used : 1;
    }
    return sd;
}

static int multiset_equal(const struct side *a, const struct side *b)
{
    if (a->ntimes != b->ntimes)
        return 0;
    int used[MAX_TIMES];
    memset(used, 0, sizeof used);
    for (size_t i = 0; i < a->ntimes; i++) {
        size_t j;
        for (j = 0; j < b->ntimes; j++)
            if (!used[j] &&
                a->times[i].minutes == b->times[j].minutes &&
                a->times[i].seconds == b->times[j].seconds)
                break;
        if (j == b->ntimes)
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
    if (b.malformed || e.malformed)
        return V_REVIEW_MALFORMED;
    if (!multiset_equal(&b, &e))
        return V_REVIEW_TIME;
    return V_OK;
}

struct fixture {
    const char *bn;
    const char *en;
    enum verdict want;
};

static const struct fixture fixtures[] = {
    /* Day-part words against meridiem and 24-hour forms. */
    { "সভা সকাল ৯:৩০", "the meeting is at 9:30 AM", V_OK },
    { "সকাল ৯:৩০টা", "09:30", V_OK },
    { "দুপুর ১২:১৫", "12:15 PM", V_OK },
    { "দুপুর ২:০৫", "2:05 PM", V_OK },
    { "দুপুর ২:০৫", "14:05", V_OK },
    { "বিকেল ৪:৪৫", "16:45", V_OK },
    { "বিকাল ৫:০০", "5:00 PM", V_OK },
    { "সন্ধ্যা ৭:০০", "19:00", V_OK },
    { "রাত ৮:৩০", "8:30 PM", V_OK },
    { "রাত ১২:০০", "12:00 AM", V_OK },
    { "রাত ২:০০", "2:00 AM", V_OK },
    { "সভা ১৪:০৫", "meeting at 2:05 p.m.", V_OK },
    { "সময় ৯:৩০:০০", "time 9:30", V_OK },
    /* Order may differ; the multiset may not. */
    { "সকাল ৯:৩০ থেকে বিকেল ৪:৪৫", "from 16:45 to 9:30 AM",
      V_OK },
    { "লাল বই", "red book", V_OK },
    /* A ratio and a dot time are not clock times here. */
    { "অনুপাত ৩:২", "ratio 3:2", V_OK },
    { "সময় ৯.৩০", "time 9.30", V_OK },
    /* Changed, flipped, dropped, duplicated times flag. */
    { "সকাল ৯:৩০", "10:30 AM", V_REVIEW_TIME },
    { "বিকেল ৪:৪৫", "4:45 AM", V_REVIEW_TIME },
    { "সকাল ৯:৩০", "the morning meeting", V_REVIEW_TIME },
    { "সকাল ৯:৩০ ও সকাল ৯:৩০", "9:30 AM", V_REVIEW_TIME },
    { "সময় ৯:৩০:৪৫", "time 9:30", V_REVIEW_TIME },
    /* Known-limit witness: a two-digit score looks like a time. */
    { "লাল বই", "score 3:20", V_REVIEW_TIME },
    /* Impossible times are malformed on either side. */
    { "সময় ২৫:০০", "time 25:00", V_REVIEW_MALFORMED },
    { "সময় ৯:৬০", "time 9:60", V_REVIEW_MALFORMED },
    { "দুপুর ১৩:০০", "1:00 PM", V_REVIEW_MALFORMED },
    { "সকাল ৯:৩০", "13:00 PM", V_REVIEW_MALFORMED },
    { "সকাল ৯:৩০ PM", "9:30 AM", V_REVIEW_MALFORMED },
    { "সময় ৯:৩০:৬০", "time 9:30:60", V_REVIEW_MALFORMED },
    { "\xE0\xA7 সকাল ৯:৩০", "9:30 AM", V_HARD_INVALID_UTF8 },
    { "সকাল ৯:৩০", "9:30 \xFF AM", V_HARD_INVALID_UTF8 },
    { "", "9:30 AM", V_HARD_EMPTY },
    { "সকাল ৯:৩০", "   ", V_HARD_EMPTY },
    { NULL, "9:30 AM", V_HARD_EMPTY },
};

static int failures;

static void expect_times(const char *text, size_t want)
{
    struct side sd = scan_side(text);
    if (sd.invalid || sd.ntimes != want) {
        printf("FAIL times: got %zu (invalid=%d) want %zu\n",
               sd.ntimes, sd.invalid, want);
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
    /* Exact time-count witnesses, not just parity. */
    expect_times("9:30 and 16:45", 2);
    expect_times("কোনো সময় নেই", 0);
    expect_times("ratio 3:2", 0);
    expect_times("সকাল ৯:৩০টা", 1);
    /* Bounded scan refuses rather than truncating silently. */
    static char big[MAX_CPS + 2];
    memset(big, 'a', sizeof big - 1);
    if (classify_pair(big, "9:30 AM") != V_HARD_TOO_LONG) {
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
        printf("clock-time-parity-gate-data15: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("clock-time-parity-gate-data15: %zu fixtures ok "
           "(ok=%zu review=%zu malformed=%zu invalid=%zu "
           "empty=%zu too_long=%zu)\n",
           n, counts[V_OK], counts[V_REVIEW_TIME],
           counts[V_REVIEW_MALFORMED], counts[V_HARD_INVALID_UTF8],
           counts[V_HARD_EMPTY], counts[V_HARD_TOO_LONG]);
    return 0;
}
