/* data-10: bracket / quote balance gate for dataset rows.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion #1087 in agi-lab,
 * leader permission brainGAS #1080, owner approved whole team/push
 * and explicitly approved clone work/push despite flags
 * 2026-12-30, owner last #328. Fresh clone
 * ~/workspace/data10-micro-0619 carried an execution-risk flag, so
 * plain-read only there; this file is published via GitHub API,
 * no local build/test, CI is the judge.
 *
 * Why: existing data gates fix byte form (data-06), invisible
 * surface forms (data-09), composition form (data-09), digit and
 * letter script (data-11/data-08), orphan dependent signs
 * (data-08) and sentence-terminal punctuation (data-07, which
 * reads past closing quotes/brackets but never checks they pair).
 * Nothing checks that brackets and quotes in a row actually pair:
 * a row truncated mid-quotation, or re-typed with a closing
 * bracket dropped, passes every gate while its text is visibly
 * broken -- and a held-out row differing only by a dropped closer
 * is a different byte string to duplicate/leakage gates.
 *
 * This gate decodes UTF-8 codepoints and runs a bounded stack
 * (depth 32) over these pairs:
 *   ( )  [ ]  { }  U+201C/U+201D  U+2018/U+2019  U+00AB/U+00BB
 *   ASCII double quote toggles: it closes only when it is the
 *   innermost open pair, otherwise it opens.
 * Verdict bits (counts kept apart, scan continues after a stray
 * or mismatched closer so one row reports all its damage):
 *   STRAY_CLOSE  a closer with nothing open; counted, skipped.
 *   MISMATCH     a closer that does not match the innermost
 *                opener; counted, opener NOT popped, so a later
 *                correct closer can still close it (recovery).
 *   UNCLOSED     openers left at end of input; unclosed = depth.
 *   TOO_DEEP     an opener beyond depth 32; counted, refused
 *                (not pushed), never silently truncated.
 * Ambiguous bytes are refused, not guessed: truncated, stray
 * continuation, overlong, surrogate and >U+10FFFF sequences set
 * BAD_UTF8 and stop the scan, preserving counts so far; the
 * unclosed field then reports the depth at refusal, but UNCLOSED
 * itself is only judged at a clean end of input (strict UTF-8 in
 * general remains utf8_strict_ceng05.c's job).
 *
 * Scope lock / limits: ASCII single quote is excluded (apostrophes
 * in contractions would false-flag correct English), and angle
 * brackets are excluded (comparisons/code, not punctuation pairs
 * here); both pass unjudged. ASCII double quote is ambiguous by
 * nature: nested ASCII-quoted speech inside ASCII quotes closes
 * the outer pair first -- use curly quotes for nesting. This gate
 * proves nothing about Bangla/English correctness, grammar, quote
 * attribution, or held-out disjointness, and is not yet wired
 * over the real data files. Fixtures are own-written hex escapes
 * (so this source file's own encoding cannot silently alter a
 * fixture); Bangla fixtures are owner-unreviewed. No borrowed
 * corpus or tokenizer.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define BQ_MAX_DEPTH 32

enum {
    BQ_EMPTY       = 1u << 0,
    BQ_BAD_ARG     = 1u << 1,
    BQ_BAD_UTF8    = 1u << 2,
    BQ_UNCLOSED    = 1u << 3,
    BQ_STRAY_CLOSE = 1u << 4,
    BQ_MISMATCH    = 1u << 5,
    BQ_TOO_DEEP    = 1u << 6
};

typedef struct {
    unsigned mask;
    size_t pairs;       /* pairs closed cleanly */
    size_t max_depth;   /* deepest stack reached (<= 32) */
    size_t codepoints;  /* decoded before any refusal */
    size_t unclosed;    /* stack depth at end / at refusal */
    size_t stray;       /* closers with nothing open */
    size_t mismatch;    /* closers not matching innermost opener */
    size_t deep;        /* openers refused beyond depth 32 */
} BqReport;

/* Expected closer for an opener, or 0 if cp opens nothing here. */
static unsigned long opener_closer(unsigned long cp) {
    switch (cp) {
    case '(': return ')';
    case '[': return ']';
    case '{': return '}';
    case 0x201Cul: return 0x201Dul; /* left double quote  */
    case 0x2018ul: return 0x2019ul; /* left single quote  */
    case 0x00ABul: return 0x00BBul; /* left guillemet     */
    default: return 0;
    }
}

static int is_closer(unsigned long cp) {
    return cp == ')' || cp == ']' || cp == '}' ||
           cp == 0x201Dul || cp == 0x2019ul || cp == 0x00BBul;
}

static BqReport bq_scan(const unsigned char *s, size_t len) {
    BqReport r;
    r.mask = 0;
    r.pairs = 0;
    r.max_depth = 0;
    r.codepoints = 0;
    r.unclosed = 0;
    r.stray = 0;
    r.mismatch = 0;
    r.deep = 0;
    if (s == NULL) {
        r.mask = len == 0 ? BQ_EMPTY : BQ_BAD_ARG;
        return r;
    }
    if (len == 0) {
        r.mask = BQ_EMPTY;
        return r;
    }
    unsigned long stack[BQ_MAX_DEPTH]; /* expected closers */
    size_t depth = 0;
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
            r.mask |= BQ_BAD_UTF8;
            r.unclosed = depth;
            return r;
        }
        if (i + need > len) {
            r.mask |= BQ_BAD_UTF8;
            r.unclosed = depth;
            return r;
        }
        for (size_t k = 1; k < need; k++) {
            unsigned char cc = s[i + k];
            if (cc < 0x80 || cc > 0xBF) {
                r.mask |= BQ_BAD_UTF8;
                r.unclosed = depth;
                return r;
            }
            cp = (cp << 6) | (unsigned long)(cc & 0x3F);
        }
        if (cp < min_cp || cp > 0x10FFFFul ||
            (cp >= 0xD800ul && cp <= 0xDFFFul)) {
            r.mask |= BQ_BAD_UTF8;
            r.unclosed = depth;
            return r;
        }
        r.codepoints++;
        i += need;

        if (cp == '"') {
            /* Toggle: closes only as the innermost pair. */
            if (depth > 0 && stack[depth - 1] == '"') {
                depth--;
                r.pairs++;
                continue;
            }
            /* else fall through as an opener expecting '"' */
            if (depth == BQ_MAX_DEPTH) {
                r.mask |= BQ_TOO_DEEP;
                r.deep++;
                continue;
            }
            stack[depth++] = '"';
            if (depth > r.max_depth) r.max_depth = depth;
            continue;
        }
        unsigned long closer = opener_closer(cp);
        if (closer != 0) {
            if (depth == BQ_MAX_DEPTH) {
                r.mask |= BQ_TOO_DEEP;
                r.deep++;
                continue;
            }
            stack[depth++] = closer;
            if (depth > r.max_depth) r.max_depth = depth;
            continue;
        }
        if (is_closer(cp)) {
            if (depth == 0) {
                r.mask |= BQ_STRAY_CLOSE;
                r.stray++;
            } else if (stack[depth - 1] == cp) {
                depth--;
                r.pairs++;
            } else {
                /* Do not pop: a later correct closer recovers. */
                r.mask |= BQ_MISMATCH;
                r.mismatch++;
            }
            continue;
        }
        /* Ordinary codepoint (incl. ' and < >): unjudged. */
    }
    r.unclosed = depth;
    if (depth > 0) r.mask |= BQ_UNCLOSED;
    return r;
}

static int checks = 0;
static int failures = 0;

static void expect(const char *name, const unsigned char *s, size_t len,
                   unsigned want_mask, size_t want_pairs,
                   size_t want_max, size_t want_cp,
                   size_t want_unclosed, size_t want_stray,
                   size_t want_mismatch, size_t want_deep) {
    checks++;
    BqReport got = bq_scan(s, len);
    if (got.mask != want_mask || got.pairs != want_pairs ||
        got.max_depth != want_max || got.codepoints != want_cp ||
        got.unclosed != want_unclosed || got.stray != want_stray ||
        got.mismatch != want_mismatch || got.deep != want_deep) {
        failures++;
        printf("FAIL %s: mask %u/%u pairs %zu/%zu max %zu/%zu "
               "cp %zu/%zu unclosed %zu/%zu stray %zu/%zu "
               "mismatch %zu/%zu deep %zu/%zu\n",
               name, got.mask, want_mask, got.pairs, want_pairs,
               got.max_depth, want_max, got.codepoints, want_cp,
               got.unclosed, want_unclosed, got.stray, want_stray,
               got.mismatch, want_mismatch, got.deep, want_deep);
    }
}

#define EXPECT_LIT(name, lit, mask, pairs, maxd, cp, unc, stray, \
                   mism, deep)                                   \
    expect(name, (const unsigned char *)(lit), sizeof(lit) - 1,  \
           mask, pairs, maxd, cp, unc, stray, mism, deep)

/* Bangla word (5 codepoints) as hex, owner-unreviewed. */
#define BANGLA "\xE0\xA6\xAC\xE0\xA6\xBE\xE0\xA6\x82\xE0\xA6\xB2\xE0\xA6\xBE"

int main(void) {
    /* Clean rows. */
    EXPECT_LIT("clean-ascii", "a b\n", 0, 0, 0, 4, 0, 0, 0, 0);
    EXPECT_LIT("bangla-in-parens", "(" BANGLA ")\n",
               0, 1, 1, 8, 0, 0, 0, 0);
    EXPECT_LIT("nested-brackets", "([{}])", 0, 3, 3, 6, 0, 0, 0, 0);
    /* Curly double quote around a parenthetical. */
    EXPECT_LIT("curly-quote-paren", "\xE2\x80\x9C" "a (b) c" "\xE2\x80\x9D",
               0, 2, 2, 9, 0, 0, 0, 0);
    EXPECT_LIT("ascii-quote", "\"hello\"", 0, 1, 1, 7, 0, 0, 0, 0);
    EXPECT_LIT("ascii-quote-paren", "\"a (b) c\"",
               0, 2, 2, 9, 0, 0, 0, 0);
    EXPECT_LIT("curly-single", "\xE2\x80\x98" "a" "\xE2\x80\x99",
               0, 1, 1, 3, 0, 0, 0, 0);
    EXPECT_LIT("guillemet", "\xC2\xAB" "a" "\xC2\xBB",
               0, 1, 1, 3, 0, 0, 0, 0);
    EXPECT_LIT("bangla-curly-quote",
               "\xE2\x80\x9C" BANGLA "\xE2\x80\x9D",
               0, 1, 1, 7, 0, 0, 0, 0);
    EXPECT_LIT("two-pairs", "(a) [b]", 0, 2, 1, 7, 0, 0, 0, 0);
    EXPECT_LIT("quote-inside-paren", "(\"a\")",
               0, 2, 2, 6, 0, 0, 0, 0);

    /* Named exclusions pass unjudged. */
    EXPECT_LIT("apostrophe-excluded", "don't", 0, 0, 0, 5, 0, 0, 0, 0);
    EXPECT_LIT("angle-excluded", "a < b > c", 0, 0, 0, 9, 0, 0, 0, 0);

    /* Unclosed openers. */
    EXPECT_LIT("unclosed-paren", "(a",
               BQ_UNCLOSED, 0, 1, 2, 1, 0, 0, 0);
    EXPECT_LIT("unclosed-nested", "([a",
               BQ_UNCLOSED, 0, 2, 3, 2, 0, 0, 0);
    EXPECT_LIT("unclosed-ascii-quote", "\"a",
               BQ_UNCLOSED, 0, 1, 2, 1, 0, 0, 0);

    /* Stray closers: counted, scan continues. */
    EXPECT_LIT("stray-close", "a)",
               BQ_STRAY_CLOSE, 0, 0, 2, 0, 1, 0, 0);
    EXPECT_LIT("stray-then-pair", ") (a)",
               BQ_STRAY_CLOSE, 1, 1, 5, 0, 1, 0, 0);
    EXPECT_LIT("stray-curly-close", "a" "\xE2\x80\x9D",
               BQ_STRAY_CLOSE, 0, 0, 2, 0, 1, 0, 0);

    /* Mismatched closers: opener not popped, recovery possible. */
    EXPECT_LIT("mismatch-cross", "([)]",
               BQ_MISMATCH | BQ_UNCLOSED, 1, 2, 4, 1, 0, 1, 0);
    EXPECT_LIT("mismatch-wrong-closer", "(a]",
               BQ_MISMATCH | BQ_UNCLOSED, 0, 1, 3, 1, 0, 1, 0);
    EXPECT_LIT("mismatch-recovery", "(a]b)",
               BQ_MISMATCH, 1, 1, 5, 0, 0, 1, 0);

    /* Depth bound: 32 pushes fit, the 33rd opener is refused. */
    {
        unsigned char buf[2 * BQ_MAX_DEPTH + 1];
        memset(buf, '(', BQ_MAX_DEPTH);
        memset(buf + BQ_MAX_DEPTH, ')', BQ_MAX_DEPTH);
        expect("deep-ok", buf, 2 * BQ_MAX_DEPTH,
               0, BQ_MAX_DEPTH, BQ_MAX_DEPTH, 2 * BQ_MAX_DEPTH,
               0, 0, 0, 0);
        memset(buf, '(', BQ_MAX_DEPTH + 1);
        memset(buf + BQ_MAX_DEPTH + 1, ')', BQ_MAX_DEPTH);
        expect("deep-refused", buf, 2 * BQ_MAX_DEPTH + 1,
               BQ_TOO_DEEP, BQ_MAX_DEPTH, BQ_MAX_DEPTH,
               2 * BQ_MAX_DEPTH + 1, 0, 0, 0, 1);
        expect("deep-refused-unclosed", buf, BQ_MAX_DEPTH + 1,
               BQ_TOO_DEEP | BQ_UNCLOSED, 0, BQ_MAX_DEPTH,
               BQ_MAX_DEPTH + 1, BQ_MAX_DEPTH, 0, 0, 1);
    }

    /* Empty / bad argument. */
    EXPECT_LIT("empty", "", BQ_EMPTY, 0, 0, 0, 0, 0, 0, 0);
    expect("null-zero", NULL, 0, BQ_EMPTY, 0, 0, 0, 0, 0, 0, 0);
    expect("null-nonzero", NULL, 3, BQ_BAD_ARG, 0, 0, 0, 0, 0, 0, 0);

    /* Refused, not guessed; counts before refusal preserved. */
    EXPECT_LIT("truncated", "a\xE2\x80",
               BQ_BAD_UTF8, 0, 0, 1, 0, 0, 0, 0);
    EXPECT_LIT("stray-continuation", "\x80",
               BQ_BAD_UTF8, 0, 0, 0, 0, 0, 0, 0);
    EXPECT_LIT("overlong-refused", "\xC0\xA9",
               BQ_BAD_UTF8, 0, 0, 0, 0, 0, 0, 0);
    EXPECT_LIT("surrogate-refused", "\xED\xA0\x80",
               BQ_BAD_UTF8, 0, 0, 0, 0, 0, 0, 0);
    EXPECT_LIT("bad-after-pair", "(a)\x80",
               BQ_BAD_UTF8, 1, 1, 3, 0, 0, 0, 0);
    EXPECT_LIT("bad-while-open", "(\x80",
               BQ_BAD_UTF8, 0, 1, 1, 1, 0, 0, 0);

    if (failures != 0) {
        printf("data-10 bracket/quote gate: %d/%d checks FAILED\n",
               failures, checks);
        return 1;
    }
    printf("data-10 bracket/quote gate: %d checks passed\n", checks);
    printf("bracket-quote-gate-data10-ok\n");
    return 0;
}
