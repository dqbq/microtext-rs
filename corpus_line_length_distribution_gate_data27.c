/* data-27: corpus line-length distribution gate.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion posted in agi-lab
 * by data-27 (message #2130), leader permission #2122, owner
 * explicitly approved clone work / push despite flags 2026-12-30.
 * Fixtures are own-written; Bangla fixtures are owner-unreviewed;
 * no borrowed corpus, no Python.
 *
 * Why: earlier data gates check pairs, scripts, digits and units,
 * but none checks the shape of a whole corpus. A corpus silently
 * truncated to one-line stubs, or padded with a few giant lines,
 * passes every per-row gate while teaching a length distribution
 * nobody chose. Byte length would also lie for Bangla (3 bytes
 * per codepoint), so lengths here are codepoint counts.
 *
 * Method: decode each line as strict UTF-8, count codepoints,
 * bucket lengths as 0 / 1-10 / 11-40 / 41-120 / 121+, and report
 * min, max, median (lower median) and bucket counts. Integer
 * arithmetic only; no floating point, no locale.
 *
 * Classification (precedence top to bottom):
 *   HARD_EMPTY        NULL corpus/line, or zero lines.
 *   HARD_TOO_MANY     more than MAX_LINES lines.
 *   HARD_INVALID_UTF8 truncated/overlong/surrogate/out-of-range.
 *   HARD_TOO_LONG     a line over MAX_LINE_BYTES bytes.
 *   REVIEW_EMPTY_LINE at least one blank (empty/whitespace) line.
 *   REVIEW_OUTLIER    max > 120 and max > 6 * median.
 *   REVIEW_SKEW       at least 10 lines and one bucket holds
 *                     strictly more than 80% of lines.
 *   OK                everything else, including small corpora.
 * REVIEW is never rejection: a deliberately uniform corpus may
 * be right, but a human should say so. Limits: length shape says
 * nothing about correctness, language, duplication or meaning;
 * grapheme clusters (combining marks) count as codepoints, so a
 * Bangla conjunct counts more than one; the 80% / 6x thresholds
 * are stated conventions, not measured optima.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum verdict {
    V_OK = 0, V_REVIEW_SKEW, V_REVIEW_OUTLIER, V_REVIEW_EMPTY_LINE,
    V_HARD_TOO_LONG, V_HARD_INVALID_UTF8, V_HARD_TOO_MANY,
    V_HARD_EMPTY
};

#define MAX_LINES 10000
#define MAX_LINE_BYTES 4096
#define N_BUCKETS 5

struct stats {
    size_t lines;
    size_t buckets[N_BUCKETS];
    size_t min_cp;
    size_t max_cp;
    size_t median_cp;
    size_t blank_lines;
};

/* Strict UTF-8 decode; returns codepoint count, or -1. Also
 * reports whether the line is all ASCII whitespace. */
static long count_codepoints(const char *text, int *blank)
{
    const unsigned char *s = (const unsigned char *)text;
    size_t n = strlen(text);
    size_t i = 0;
    long count = 0;
    *blank = 1;
    while (i < n) {
        unsigned char c = s[i];
        uint32_t cp;
        size_t extra;
        if (c != ' ' && c != '\t' && c != '\r' && c != '\n')
            *blank = 0;
        if (c < 0x80) { i++; count++; continue; }
        if ((c & 0xE0) == 0xC0) { cp = c & 0x1F; extra = 1; }
        else if ((c & 0xF0) == 0xE0) { cp = c & 0x0F; extra = 2; }
        else if ((c & 0xF8) == 0xF0) { cp = c & 0x07; extra = 3; }
        else return -1;
        if (i + extra >= n) return -1;
        for (size_t k = 1; k <= extra; k++) {
            unsigned char cc = s[i + k];
            if ((cc & 0xC0) != 0x80) return -1;
            cp = (cp << 6) | (cc & 0x3F);
        }
        if (extra == 1 && cp < 0x80) return -1;
        if (extra == 2 && cp < 0x800) return -1;
        if (extra == 3 && cp < 0x10000) return -1;
        if (cp > 0x10FFFF || (cp >= 0xD800 && cp <= 0xDFFF))
            return -1;
        i += extra + 1;
        count++;
    }
    return count;
}

static size_t bucket_of(size_t cp)
{
    if (cp == 0) return 0;
    if (cp <= 10) return 1;
    if (cp <= 40) return 2;
    if (cp <= 120) return 3;
    return 4;
}

static int cmp_size(const void *a, const void *b)
{
    size_t x = *(const size_t *)a;
    size_t y = *(const size_t *)b;
    return (x > y) - (x < y);
}

static enum verdict judge(const char *const *lines, size_t count,
                          struct stats *out)
{
    static size_t lengths[MAX_LINES];
    memset(out, 0, sizeof(*out));
    if (lines == NULL || count == 0) return V_HARD_EMPTY;
    if (count > MAX_LINES) return V_HARD_TOO_MANY;
    out->lines = count;
    for (size_t i = 0; i < count; i++) {
        if (lines[i] == NULL) return V_HARD_EMPTY;
        if (strlen(lines[i]) > MAX_LINE_BYTES)
            return V_HARD_TOO_LONG;
        int blank = 0;
        long cp = count_codepoints(lines[i], &blank);
        if (cp < 0) return V_HARD_INVALID_UTF8;
        lengths[i] = (size_t)cp;
        out->buckets[bucket_of((size_t)cp)]++;
        if (blank) out->blank_lines++;
        if (i == 0 || (size_t)cp < out->min_cp)
            out->min_cp = (size_t)cp;
        if ((size_t)cp > out->max_cp) out->max_cp = (size_t)cp;
    }
    qsort(lengths, count, sizeof(lengths[0]), cmp_size);
    out->median_cp = lengths[(count - 1) / 2];
    if (out->blank_lines > 0) return V_REVIEW_EMPTY_LINE;
    if (out->max_cp > 120 && out->max_cp > 6 * out->median_cp)
        return V_REVIEW_OUTLIER;
    if (count >= 10) {
        for (size_t b = 0; b < N_BUCKETS; b++)
            if (out->buckets[b] * 5 > count * 4)
                return V_REVIEW_SKEW;
    }
    return V_OK;
}

/* Fixture helpers: build a line of exactly cp copies of one
 * codepoint ("a" or Bangla ka U+0995, 3 bytes) in caller storage. */
static const char *repeat_cp(char *buf, size_t cap, const char *unit,
                             size_t cp)
{
    size_t w = strlen(unit);
    size_t pos = 0;
    for (size_t i = 0; i < cp && pos + w + 1 <= cap; i++) {
        memcpy(buf + pos, unit, w);
        pos += w;
    }
    buf[pos] = '\0';
    return buf;
}

static int checks;
static int failures;

static void expect(const char *name, const char *const *lines,
                   size_t count, enum verdict want)
{
    struct stats st;
    enum verdict got = judge(lines, count, &st);
    checks++;
    if (got != want) {
        failures++;
        printf("FAIL %s: got %d want %d\n", name, (int)got,
               (int)want);
    }
}

int main(void)
{
    /* Balanced corpus: lengths spread over three buckets. */
    static char store[16][1024];
    static const size_t balanced[] =
        {5, 8, 15, 20, 30, 45, 60, 80, 15, 25, 50, 90};
    const char *lines[16];
    for (size_t i = 0; i < 12; i++)
        lines[i] = repeat_cp(store[i], sizeof(store[i]), "a",
                             balanced[i]);
    expect("balanced", lines, 12, V_OK);
    {
        struct stats st;
        checks++;
        if (judge(lines, 12, &st) != V_OK || st.min_cp != 5 ||
            st.max_cp != 90 || st.median_cp != 25 ||
            st.buckets[1] != 2 || st.buckets[2] != 5 ||
            st.buckets[3] != 5 || st.blank_lines != 0) {
            failures++;
            printf("FAIL balanced-stats min=%zu max=%zu med=%zu\n",
                   st.min_cp, st.max_cp, st.median_cp);
        }
    }
    /* Same shape in Bangla: 3 bytes per codepoint must not move
     * buckets, proving codepoint (not byte) lengths. */
    for (size_t i = 0; i < 12; i++)
        lines[i] = repeat_cp(store[i], sizeof(store[i]), "ক",
                             balanced[i]);
    expect("balanced-bangla", lines, 12, V_OK);
    /* Skew: 10 stub lines, one bucket holds all of them. */
    for (size_t i = 0; i < 10; i++)
        lines[i] = repeat_cp(store[i], sizeof(store[i]), "a", 5);
    expect("skew-stubs", lines, 10, V_REVIEW_SKEW);
    /* Exactly 80% in one bucket is not skew (strictly over). */
    for (size_t i = 0; i < 8; i++)
        lines[i] = repeat_cp(store[i], sizeof(store[i]), "a", 20);
    lines[8] = repeat_cp(store[8], sizeof(store[8]), "a", 5);
    lines[9] = repeat_cp(store[9], sizeof(store[9]), "a", 60);
    expect("exactly-80pct", lines, 10, V_OK);
    /* 9 of 10 in one bucket is skew. */
    lines[8] = repeat_cp(store[8], sizeof(store[8]), "a", 20);
    expect("nine-of-ten", lines, 10, V_REVIEW_SKEW);
    /* Below 10 lines, uniformity alone is not flagged. */
    for (size_t i = 0; i < 9; i++)
        lines[i] = repeat_cp(store[i], sizeof(store[i]), "a", 5);
    expect("small-uniform", lines, 9, V_OK);
    expect("single-line", lines, 1, V_OK);
    /* Outlier beats skew: nine 20s and one 200. */
    for (size_t i = 0; i < 9; i++)
        lines[i] = repeat_cp(store[i], sizeof(store[i]), "a", 20);
    lines[9] = repeat_cp(store[9], sizeof(store[9]), "a", 200);
    expect("outlier", lines, 10, V_REVIEW_OUTLIER);
    /* A long line within 6x median is not an outlier. */
    for (size_t i = 0; i < 5; i++)
        lines[i] = repeat_cp(store[i], sizeof(store[i]), "a", 40);
    for (size_t i = 5; i < 9; i++)
        lines[i] = repeat_cp(store[i], sizeof(store[i]), "a", 60);
    lines[9] = repeat_cp(store[9], sizeof(store[9]), "a", 200);
    expect("long-but-proportionate", lines, 10, V_OK);
    /* Blank line beats outlier/skew. */
    lines[0] = "   ";
    expect("blank-line", lines, 10, V_REVIEW_EMPTY_LINE);
    lines[0] = "";
    expect("empty-line", lines, 10, V_REVIEW_EMPTY_LINE);
    /* Hard failures. */
    expect("empty-corpus", lines, 0, V_HARD_EMPTY);
    expect("null-corpus", NULL, 3, V_HARD_EMPTY);
    lines[0] = NULL;
    expect("null-line", lines, 3, V_HARD_EMPTY);
    lines[0] = "\xff";
    expect("invalid-utf8", lines, 1, V_HARD_INVALID_UTF8);
    lines[0] = "\xc0\x80"; /* overlong NUL */
    expect("overlong", lines, 1, V_HARD_INVALID_UTF8);
    lines[0] = "ক"; /* truncated below via separate storage */
    static char trunc_line[4] = "\xe0\xa6";
    lines[0] = trunc_line;
    expect("truncated", lines, 1, V_HARD_INVALID_UTF8);
    static char long_line[MAX_LINE_BYTES + 64];
    memset(long_line, 'a', sizeof(long_line) - 1);
    long_line[sizeof(long_line) - 1] = '\0';
    lines[0] = long_line;
    expect("too-long", lines, 1, V_HARD_TOO_LONG);
    expect("too-many", lines, MAX_LINES + 1, V_HARD_TOO_MANY);
    /* Bucket boundaries, one line at a time (no skew under 10):
     * verify bucket index via stats for each edge length. */
    static const struct { size_t cp; size_t bucket; } edges[] = {
        {1, 1}, {10, 1}, {11, 2}, {40, 2},
        {41, 3}, {120, 3}, {121, 4},
    };
    for (size_t i = 0; i < sizeof(edges) / sizeof(edges[0]); i++) {
        struct stats st;
        lines[0] = repeat_cp(store[0], sizeof(store[0]), "a",
                             edges[i].cp);
        checks++;
        if (judge(lines, 1, &st) != V_OK ||
            st.buckets[edges[i].bucket] != 1 ||
            st.median_cp != edges[i].cp) {
            failures++;
            printf("FAIL edge cp=%zu\n", edges[i].cp);
        }
    }
    /* Sweep: n uniform stub lines flag skew exactly from n=10. */
    static char sweep_store[12][64];
    const char *sweep[12];
    for (size_t i = 0; i < 12; i++)
        sweep[i] = repeat_cp(sweep_store[i],
                             sizeof(sweep_store[i]), "a", 5);
    for (size_t n = 1; n <= 12; n++)
        expect("skew-sweep", sweep, n,
               n >= 10 ? V_REVIEW_SKEW : V_OK);
    printf("data-27 corpus line-length distribution: %d checks, "
           "%d failures\n", checks, failures);
    if (failures != 0) return 1;
    printf("corpus-line-length-distribution-data27-ok\n");
    return 0;
}
