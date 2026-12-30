/* data-09: decomposed-vs-composed surface gate for dataset text.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion #1059 in agi-lab
 * (reply data-08 #1035), leader permission brainGAS #1049, owner
 * explicitly approved clone work/push 2026-12-30, owner last #328.
 * Fresh clone ~/workspace/data09-micro-0611 carried an
 * execution-risk flag, so plain-read only there; this file is
 * published via GitHub API, no local build, CI is the judge.
 *
 * Why: canonical_byte_form_data06.c and invisible_surface_data09.c
 * both name Unicode normalisation form as an open limit -- the
 * same Bangla word written composed (U+09DF) or decomposed
 * (U+09AF U+09BC) is two different byte strings, so it evades
 * duplicate/leakage gates that compare bytes or ASCII-space
 * tokens, while a reader sees one word. This gate closes that
 * one hole for a small own-written pair table:
 *   Bangla: ya+ nukta, dda+nukta, ddha+nukta (the nukta letters),
 *           e-kar + aa-kar (o-kar), e-kar + au-length mark
 *           (au-kar) -- each decomposed adjacent pair is flagged
 *           DECOMPOSED, each precomposed codepoint counted apart
 *           as the canonical form this dataset should store.
 *   Latin:  a/e + grave/acute, o/u + diaeresis, n + tilde,
 *           c + cedilla, same treatment, so English rows with
 *           loanwords follow one byte form too.
 *   STRAY_MARK: a combining mark (U+0300..U+036F, U+09BC) with
 *           no base before it (start of text, or after space /
 *           ASCII punctuation) -- distinct from data-08's orphan
 *           gate, which owns Bangla dependent vowel/virama signs;
 *           here only the marks in this gate's table are judged.
 * Ambiguous bytes are refused, not guessed: truncated, stray
 * continuation, overlong, surrogate and >U+10FFFF sequences set
 * BAD_UTF8 and stop the scan, preserving counts so far (strict
 * UTF-8 in general remains utf8_strict_ceng05.c's job).
 *
 * Scope lock / limits: the pair table is deliberately small --
 * it is NOT full NFC/NFD normalisation, and a decomposed pair
 * outside the table (e.g. b + combining acute, which has no
 * precomposed form) passes unflagged. It proves nothing about
 * Bangla/English correctness, grammar, or held-out disjointness,
 * and is not yet wired over the real data files. Fixtures are
 * own-written hex escapes (so this source file's own encoding
 * cannot silently normalise a fixture); Bangla fixtures are
 * owner-unreviewed. No borrowed corpus or tokenizer.
 */
#include <stddef.h>
#include <stdio.h>

enum {
    COMP_EMPTY       = 1u << 0,
    COMP_BAD_ARG     = 1u << 1,
    COMP_BAD_UTF8    = 1u << 2,
    COMP_DECOMPOSED  = 1u << 3,
    COMP_STRAY_MARK  = 1u << 4
};

typedef struct {
    unsigned mask;
    size_t decomposed; /* adjacent pairs with a composed form */
    size_t composed;   /* precomposed codepoints (canonical) */
    size_t stray;      /* table marks with no base before them */
    size_t codepoints; /* decoded before any refusal */
} CompReport;

/* One row per (base, mark) pair that has a precomposed form. */
static const struct { unsigned long base, mark, composed; } PAIRS[] = {
    { 0x09AFul, 0x09BCul, 0x09DFul }, /* ya   + nukta -> yya  */
    { 0x09A1ul, 0x09BCul, 0x09DCul }, /* dda  + nukta -> rra  */
    { 0x09A2ul, 0x09BCul, 0x09DDul }, /* ddha + nukta -> rha  */
    { 0x09C7ul, 0x09BEul, 0x09CBul }, /* e-kar + aa-kar -> o-kar  */
    { 0x09C7ul, 0x09D7ul, 0x09CCul }, /* e-kar + au mark -> au-kar */
    { 'a', 0x0300ul, 0x00E0ul },
    { 'a', 0x0301ul, 0x00E1ul },
    { 'e', 0x0301ul, 0x00E9ul },
    { 'E', 0x0301ul, 0x00C9ul },
    { 'o', 0x0308ul, 0x00F6ul },
    { 'u', 0x0308ul, 0x00FCul },
    { 'n', 0x0303ul, 0x00F1ul },
    { 'c', 0x0327ul, 0x00E7ul }
};

static int is_table_mark(unsigned long cp) {
    if (cp >= 0x0300ul && cp <= 0x036Ful) return 1;
    return cp == 0x09BCul;
}

static int is_composed_form(unsigned long cp) {
    size_t n = sizeof(PAIRS) / sizeof(PAIRS[0]);
    for (size_t i = 0; i < n; i++)
        if (PAIRS[i].composed == cp) return 1;
    return 0;
}

static int is_decomposed_pair(unsigned long base, unsigned long mark) {
    size_t n = sizeof(PAIRS) / sizeof(PAIRS[0]);
    for (size_t i = 0; i < n; i++)
        if (PAIRS[i].base == base && PAIRS[i].mark == mark) return 1;
    return 0;
}

/* A base exists if the previous codepoint is present and is not
 * space or ASCII punctuation/control. Digits count as a base
 * here (digit+mark oddity is out of scope, noted in header). */
static int has_base(unsigned long prev, int have_prev) {
    if (!have_prev) return 0;
    if (prev <= 0x20ul) return 0;
    if (prev < 0x30ul) return 0;                 /* !"#$%&'()*+,-./ */
    if (prev >= 0x3Aul && prev <= 0x40ul) return 0; /* :;<=>?@ */
    if (prev >= 0x5Bul && prev <= 0x60ul) return 0; /* [\]^_` */
    if (prev >= 0x7Bul && prev <= 0x7Eul) return 0; /* {|}~ */
    return 1;
}

static CompReport comp_scan(const unsigned char *s, size_t len) {
    CompReport r;
    r.mask = 0;
    r.decomposed = 0;
    r.composed = 0;
    r.stray = 0;
    r.codepoints = 0;
    if (s == NULL) {
        r.mask = len == 0 ? COMP_EMPTY : COMP_BAD_ARG;
        return r;
    }
    if (len == 0) {
        r.mask = COMP_EMPTY;
        return r;
    }
    size_t i = 0;
    unsigned long prev = 0;
    int have_prev = 0;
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
            r.mask |= COMP_BAD_UTF8;
            return r;
        }
        if (i + need > len) {
            r.mask |= COMP_BAD_UTF8;
            return r;
        }
        for (size_t k = 1; k < need; k++) {
            unsigned char cc = s[i + k];
            if (cc < 0x80 || cc > 0xBF) {
                r.mask |= COMP_BAD_UTF8;
                return r;
            }
            cp = (cp << 6) | (unsigned long)(cc & 0x3F);
        }
        if (cp < min_cp || cp > 0x10FFFFul ||
            (cp >= 0xD800ul && cp <= 0xDFFFul)) {
            r.mask |= COMP_BAD_UTF8;
            return r;
        }
        r.codepoints++;
        if (is_composed_form(cp)) r.composed++;
        if (is_table_mark(cp) && !has_base(prev, have_prev)) {
            r.mask |= COMP_STRAY_MARK;
            r.stray++;
        } else if (have_prev && is_decomposed_pair(prev, cp)) {
            r.mask |= COMP_DECOMPOSED;
            r.decomposed++;
        }
        prev = cp;
        have_prev = 1;
        i += need;
    }
    return r;
}

static int checks = 0;
static int failures = 0;

static void expect(const char *name, const unsigned char *s, size_t len,
                   unsigned want_mask, size_t want_dec,
                   size_t want_comp, size_t want_stray, size_t want_cp) {
    checks++;
    CompReport got = comp_scan(s, len);
    if (got.mask != want_mask || got.decomposed != want_dec ||
        got.composed != want_comp || got.stray != want_stray ||
        got.codepoints != want_cp) {
        failures++;
        printf("FAIL %s: mask %u/%u dec %zu/%zu comp %zu/%zu "
               "stray %zu/%zu cp %zu/%zu\n",
               name, got.mask, want_mask, got.decomposed, want_dec,
               got.composed, want_comp, got.stray, want_stray,
               got.codepoints, want_cp);
    }
}

#define EXPECT_LIT(name, lit, mask, dec, comp, stray, cp)              \
    expect(name, (const unsigned char *)(lit), sizeof(lit) - 1,        \
           mask, dec, comp, stray, cp)

int main(void) {
    /* Clean / canonical composed forms pass, counted apart. */
    EXPECT_LIT("clean-ascii", "a b\n", 0, 0, 0, 0, 4);
    EXPECT_LIT("composed-yya", "\xE0\xA7\x9F", 0, 0, 1, 0, 1);
    EXPECT_LIT("composed-rra", "\xE0\xA7\x9C", 0, 0, 1, 0, 1);
    EXPECT_LIT("composed-rha", "\xE0\xA7\x9D", 0, 0, 1, 0, 1);
    /* ka + o-kar, ka + au-kar (composed vowel signs). */
    EXPECT_LIT("composed-o-kar", "\xE0\xA6\x95\xE0\xA7\x8B",
               0, 0, 1, 0, 2);
    EXPECT_LIT("composed-au-kar", "\xE0\xA6\x95\xE0\xA7\x8C",
               0, 0, 1, 0, 2);
    EXPECT_LIT("composed-e-acute", "caf\xC3\xA9", 0, 0, 1, 0, 4);
    EXPECT_LIT("composed-n-tilde", "\xC3\xB1", 0, 0, 1, 0, 1);

    /* Decomposed pairs: same visible word, other byte form. */
    EXPECT_LIT("decomposed-yya", "\xE0\xA6\xAF\xE0\xA6\xBC",
               COMP_DECOMPOSED, 1, 0, 0, 2);
    EXPECT_LIT("decomposed-rra", "\xE0\xA6\xA1\xE0\xA6\xBC",
               COMP_DECOMPOSED, 1, 0, 0, 2);
    EXPECT_LIT("decomposed-rha", "\xE0\xA6\xA2\xE0\xA6\xBC",
               COMP_DECOMPOSED, 1, 0, 0, 2);
    /* ka + e-kar + aa-kar, ka + e-kar + au-length mark. */
    EXPECT_LIT("decomposed-o-kar",
               "\xE0\xA6\x95\xE0\xA7\x87\xE0\xA6\xBE",
               COMP_DECOMPOSED, 1, 0, 0, 3);
    EXPECT_LIT("decomposed-au-kar",
               "\xE0\xA6\x95\xE0\xA7\x87\xE0\xA7\x97",
               COMP_DECOMPOSED, 1, 0, 0, 3);
    EXPECT_LIT("decomposed-e-acute", "cafe\xCC\x81",
               COMP_DECOMPOSED, 1, 0, 0, 5);
    EXPECT_LIT("decomposed-a-grave", "a\xCC\x80",
               COMP_DECOMPOSED, 1, 0, 0, 2);
    EXPECT_LIT("decomposed-o-diaeresis", "o\xCC\x88",
               COMP_DECOMPOSED, 1, 0, 0, 2);
    EXPECT_LIT("decomposed-c-cedilla", "c\xCC\xA7",
               COMP_DECOMPOSED, 1, 0, 0, 2);
    EXPECT_LIT("two-decomposed-counted",
               "\xE0\xA6\xAF\xE0\xA6\xBC \xE0\xA6\xA1\xE0\xA6\xBC",
               COMP_DECOMPOSED, 2, 0, 0, 5);
    EXPECT_LIT("composed-plus-decomposed",
               "\xE0\xA7\x9F\xE0\xA6\xAF\xE0\xA6\xBC",
               COMP_DECOMPOSED, 1, 1, 0, 3);

    /* Stray table marks with no base. */
    EXPECT_LIT("stray-acute-start", "\xCC\x81",
               COMP_STRAY_MARK, 0, 0, 1, 1);
    EXPECT_LIT("stray-acute-after-space", "a \xCC\x81",
               COMP_STRAY_MARK, 0, 0, 1, 3);
    EXPECT_LIT("stray-nukta-start", "\xE0\xA6\xBC",
               COMP_STRAY_MARK, 0, 0, 1, 1);
    EXPECT_LIT("stray-after-punct", ".\xCC\x81",
               COMP_STRAY_MARK, 0, 0, 1, 2);

    /* Outside the small table: passes, named limit in header. */
    EXPECT_LIT("b-acute-no-precomposed-open-limit", "b\xCC\x81",
               0, 0, 0, 0, 2);
    EXPECT_LIT("digit-mark-out-of-scope", "1\xCC\x81",
               0, 0, 0, 0, 2);

    /* Refused, not guessed; counts before refusal preserved. */
    EXPECT_LIT("empty", "", COMP_EMPTY, 0, 0, 0, 0);
    expect("null-zero", NULL, 0, COMP_EMPTY, 0, 0, 0, 0);
    expect("null-nonzero", NULL, 3, COMP_BAD_ARG, 0, 0, 0, 0);
    EXPECT_LIT("truncated", "a\xE0\xA6", COMP_BAD_UTF8, 0, 0, 0, 1);
    EXPECT_LIT("stray-continuation", "\x80", COMP_BAD_UTF8, 0, 0, 0, 0);
    EXPECT_LIT("overlong-refused", "\xC0\xA9", COMP_BAD_UTF8, 0, 0, 0, 0);
    EXPECT_LIT("surrogate-refused", "\xED\xA0\x80",
               COMP_BAD_UTF8, 0, 0, 0, 0);
    EXPECT_LIT("decomposed-before-bad-kept",
               "\xE0\xA6\xAF\xE0\xA6\xBC\x80",
               COMP_DECOMPOSED | COMP_BAD_UTF8, 1, 0, 0, 2);

    if (failures != 0) {
        printf("data-09 composition gate: %d/%d checks FAILED\n",
               failures, checks);
        return 1;
    }
    printf("data-09 composition gate: %d checks passed\n", checks);
    printf("composition-gate-data09-ok\n");
    return 0;
}
