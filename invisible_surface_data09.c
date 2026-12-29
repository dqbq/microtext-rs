/* data-09: invisible / non-ASCII surface-form gate for dataset text.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion #942 in agi-lab
 * (reply data-07 #916), leader permission brainGAS #930, owner
 * explicitly approved clone work/push 2026-12-30.
 *
 * Why: the token gates split rows on the ASCII space byte only
 * (data-05 near-duplicate, data-07 permutation-duplicate, data-10
 * target-leakage), and data-06 canonical byte form checks ASCII
 * controls/BOM/tab/trailing whitespace but explicitly leaves
 * Unicode surface form open. So a held-out row re-typed with a
 * no-break space instead of a space, or with a zero-width space
 * inserted inside a word, is a different byte string and different
 * tokens to every existing gate, while a human reader sees the
 * same text. That is a duplicate/leak evasion channel.
 *
 * This gate decodes UTF-8 codepoints and classifies:
 *   HARD (mask bit + hard count): non-ASCII spaces and line/para
 *     separators (U+00A0, U+1680, U+2000..U+200A, U+2028, U+2029,
 *     U+202F, U+205F, U+3000), zero-width marks (U+200B, U+FEFF,
 *     U+2060, U+180E), and format/bidi controls (U+00AD, U+034F,
 *     U+061C, U+202A..U+202E, U+2066..U+2069).
 *   REVIEW (separate bit + review count, never hard): U+200C ZWNJ
 *     and U+200D ZWJ. These are legitimate in Bangla conjunct
 *     shaping (lang_script_check_data08.c already treats them as
 *     neutral), so blanket rejection would corrupt correct data;
 *     they are counted apart for owner review instead.
 * Ambiguous bytes are refused, not guessed: truncated sequences,
 * stray continuations, overlong encodings (e.g. an overlong
 * no-break space), surrogates and codepoints above U+10FFFF set
 * SURF_BAD_UTF8 and stop the scan, preserving counts so far.
 * (Strict UTF-8 validity in general remains utf8_strict_ceng05.c;
 * the refusal here only prevents misclassifying evasion bytes.)
 *
 * Scope lock / limits: this proves nothing about Bangla or English
 * correctness, morphology, paraphrase, or NFC-vs-NFD normalisation
 * (a decomposed accent passes here; that gate is still open).
 * Tab passes here because data-06 owns it. Fixtures are own-written;
 * Bangla fixtures are owner-unreviewed. Not yet wired over the real
 * data files.
 */
#include <stddef.h>
#include <stdio.h>

enum {
    SURF_EMPTY          = 1u << 0,
    SURF_BAD_ARG        = 1u << 1,
    SURF_BAD_UTF8       = 1u << 2,
    SURF_NONASCII_SPACE = 1u << 3,
    SURF_ZERO_WIDTH     = 1u << 4,
    SURF_FORMAT         = 1u << 5,
    SURF_JOINER_REVIEW  = 1u << 6
};

typedef struct {
    unsigned mask;
    size_t hard;       /* non-ASCII space + zero-width + format */
    size_t review;     /* ZWNJ/ZWJ, counted apart, never hard */
    size_t codepoints; /* successfully decoded before any refusal */
} SurfaceReport;

static unsigned classify(unsigned long cp) {
    if (cp == 0x00A0ul || cp == 0x1680ul ||
        (cp >= 0x2000ul && cp <= 0x200Aul) ||
        cp == 0x2028ul || cp == 0x2029ul || cp == 0x202Ful ||
        cp == 0x205Ful || cp == 0x3000ul)
        return SURF_NONASCII_SPACE;
    if (cp == 0x200Bul || cp == 0xFEFFul || cp == 0x2060ul ||
        cp == 0x180Eul)
        return SURF_ZERO_WIDTH;
    if (cp == 0x00ADul || cp == 0x034Ful || cp == 0x061Cul ||
        (cp >= 0x202Aul && cp <= 0x202Eul) ||
        (cp >= 0x2066ul && cp <= 0x2069ul))
        return SURF_FORMAT;
    if (cp == 0x200Cul || cp == 0x200Dul)
        return SURF_JOINER_REVIEW;
    return 0;
}

static SurfaceReport surface_scan(const unsigned char *s, size_t len) {
    SurfaceReport r;
    r.mask = 0;
    r.hard = 0;
    r.review = 0;
    r.codepoints = 0;
    if (s == NULL) {
        r.mask = len == 0 ? SURF_EMPTY : SURF_BAD_ARG;
        return r;
    }
    if (len == 0) {
        r.mask = SURF_EMPTY;
        return r;
    }
    size_t i = 0;
    while (i < len) {
        unsigned char c = s[i];
        size_t need;
        unsigned long cp;
        unsigned long min_cp;
        if (c < 0x80) {
            need = 1; cp = c; min_cp = 0;
        } else if (c >= 0xC0 && c <= 0xDF) {
            need = 2; cp = c & 0x1F; min_cp = 0x80ul;
        } else if (c >= 0xE0 && c <= 0xEF) {
            need = 3; cp = c & 0x0F; min_cp = 0x800ul;
        } else if (c >= 0xF0 && c <= 0xF4) {
            need = 4; cp = c & 0x07; min_cp = 0x10000ul;
        } else {
            r.mask |= SURF_BAD_UTF8;
            return r;
        }
        if (i + need > len) {
            r.mask |= SURF_BAD_UTF8;
            return r;
        }
        for (size_t k = 1; k < need; k++) {
            unsigned char cc = s[i + k];
            if (cc < 0x80 || cc > 0xBF) {
                r.mask |= SURF_BAD_UTF8;
                return r;
            }
            cp = (cp << 6) | (unsigned long)(cc & 0x3F);
        }
        if (cp < min_cp || cp > 0x10FFFFul ||
            (cp >= 0xD800ul && cp <= 0xDFFFul)) {
            r.mask |= SURF_BAD_UTF8;
            return r;
        }
        r.codepoints++;
        unsigned bit = classify(cp);
        if (bit == SURF_JOINER_REVIEW) {
            r.mask |= bit;
            r.review++;
        } else if (bit != 0) {
            r.mask |= bit;
            r.hard++;
        }
        i += need;
    }
    return r;
}

static int checks = 0;
static int failures = 0;

static void expect(const char *name, const unsigned char *s, size_t len,
                   unsigned want_mask, size_t want_hard,
                   size_t want_review, size_t want_cp) {
    checks++;
    SurfaceReport got = surface_scan(s, len);
    if (got.mask != want_mask || got.hard != want_hard ||
        got.review != want_review || got.codepoints != want_cp) {
        failures++;
        printf("FAIL %s: mask %u/%u hard %zu/%zu review %zu/%zu "
               "cp %zu/%zu\n",
               name, got.mask, want_mask, got.hard, want_hard,
               got.review, want_review, got.codepoints, want_cp);
    }
}

#define EXPECT_LIT(name, lit, mask, hard, review, cp)                  \
    expect(name, (const unsigned char *)(lit), sizeof(lit) - 1,        \
           mask, hard, review, cp)

int main(void) {
    /* Clean text: ASCII spaces, Bangla, tab (data-06 owns tab),
     * a 4-byte codepoint, and a decomposed accent (NFC/NFD is a
     * named open limit, not flagged here). */
    EXPECT_LIT("clean-ascii", "a b\n", 0, 0, 0, 4);
    EXPECT_LIT("clean-bangla",
               "\xE0\xA6\xAC\xE0\xA6\xBE\xE0\xA6\x82\xE0\xA6\xB2"
               "\xE0\xA6\xBE" " ok\n", 0, 0, 0, 9);
    EXPECT_LIT("tab-is-data06-scope", "a\tb\n", 0, 0, 0, 4);
    EXPECT_LIT("clean-4byte", "a\xF0\x9F\x98\x80" "b", 0, 0, 0, 3);
    EXPECT_LIT("decomposed-accent-open-limit", "e\xCC\x81", 0, 0, 0, 2);

    /* Hard: non-ASCII spaces evade ASCII-space token splitting. */
    EXPECT_LIT("nbsp", "a\xC2\xA0" "b\n",
               SURF_NONASCII_SPACE, 1, 0, 4);
    EXPECT_LIT("em-space", "a\xE2\x80\x83" "b",
               SURF_NONASCII_SPACE, 1, 0, 3);
    EXPECT_LIT("ideographic-space", "a\xE3\x80\x80" "b",
               SURF_NONASCII_SPACE, 1, 0, 3);
    EXPECT_LIT("line-separator", "a\xE2\x80\xA8" "b",
               SURF_NONASCII_SPACE, 1, 0, 3);
    EXPECT_LIT("two-nbsp-counted", "a\xC2\xA0\xC2\xA0" "b",
               SURF_NONASCII_SPACE, 2, 0, 4);
    EXPECT_LIT("nbsp-at-end", "ab\xC2\xA0",
               SURF_NONASCII_SPACE, 1, 0, 3);

    /* Hard: zero-width and format/bidi marks. */
    EXPECT_LIT("zwsp-inside-word", "a\xE2\x80\x8B" "b",
               SURF_ZERO_WIDTH, 1, 0, 3);
    EXPECT_LIT("feff-mid-text", "a\xEF\xBB\xBF" "b",
               SURF_ZERO_WIDTH, 1, 0, 3);
    EXPECT_LIT("word-joiner", "a\xE2\x81\xA0" "b",
               SURF_ZERO_WIDTH, 1, 0, 3);
    EXPECT_LIT("mongolian-vowel-sep", "a\xE1\xA0\x8E" "b",
               SURF_ZERO_WIDTH, 1, 0, 3);
    EXPECT_LIT("soft-hyphen", "a\xC2\xAD" "b",
               SURF_FORMAT, 1, 0, 3);
    EXPECT_LIT("bidi-override", "a\xE2\x80\xAE" "b",
               SURF_FORMAT, 1, 0, 3);
    EXPECT_LIT("bidi-isolate", "a\xE2\x81\xA6" "b",
               SURF_FORMAT, 1, 0, 3);

    /* Review only: ZWJ/ZWNJ are legitimate in Bangla shaping. */
    EXPECT_LIT("zwj-bangla-conjunct",
               "\xE0\xA6\xB0\xE0\xA7\x8D\xE2\x80\x8D\xE0\xA6\xAF",
               SURF_JOINER_REVIEW, 0, 1, 4);
    EXPECT_LIT("zwnj-review", "a\xE2\x80\x8C" "b",
               SURF_JOINER_REVIEW, 0, 1, 3);
    EXPECT_LIT("nbsp-plus-zwj-apart", "a\xC2\xA0\xE2\x80\x8D" "b",
               SURF_NONASCII_SPACE | SURF_JOINER_REVIEW, 1, 1, 4);

    /* Refused, not guessed. */
    EXPECT_LIT("empty", "", SURF_EMPTY, 0, 0, 0);
    expect("null-zero", NULL, 0, SURF_EMPTY, 0, 0, 0);
    expect("null-nonzero", NULL, 3, SURF_BAD_ARG, 0, 0, 0);
    EXPECT_LIT("truncated", "a\xE2\x80", SURF_BAD_UTF8, 0, 0, 1);
    EXPECT_LIT("stray-continuation", "\x80", SURF_BAD_UTF8, 0, 0, 0);
    EXPECT_LIT("overlong-nbsp-refused", "a\xC0\xA0" "b",
               SURF_BAD_UTF8, 0, 0, 1);
    EXPECT_LIT("surrogate-refused", "\xED\xA0\x80",
               SURF_BAD_UTF8, 0, 0, 0);
    EXPECT_LIT("hard-before-bad-kept", "a\xC2\xA0\x80",
               SURF_NONASCII_SPACE | SURF_BAD_UTF8, 1, 0, 2);

    if (failures != 0) {
        printf("data-09 invisible surface: %d/%d checks FAILED\n",
               failures, checks);
        return 1;
    }
    printf("data-09 invisible surface: %d checks passed\n", checks);
    printf("invisible-surface-data09-ok\n");
    return 0;
}
