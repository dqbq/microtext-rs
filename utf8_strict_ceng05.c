/* c-eng-05: strict UTF-8 validation + codepoint counting.
 *
 * Own code from scratch (Condition 8, libc only). Opinion #704 in
 * agi-lab, leader permission #695.
 *
 * Why: Bangla+English data rows are byte strings in C; a truncated or
 * overlong sequence silently corrupts token/character counts if code
 * counts bytes or accepts any continuation pattern. This checker
 * decodes strictly: it rejects overlong forms, UTF-16 surrogates
 * (U+D800..U+DFFF), codepoints above U+10FFFF, stray continuation
 * bytes, and truncated sequences, and reports the byte offset of the
 * first invalid sequence.
 *
 * Scope limit: self-test fixtures only; validates encoding shape, not
 * Bangla correctness, normalisation, or grapheme clustering (a Bangla
 * conjunct/vowel sign is several codepoints). No novelty claim.
 */
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* Decode one codepoint at s[0..len). Returns bytes consumed (1..4) and
 * sets *cp, or 0 if the sequence is invalid/truncated. */
static size_t utf8_decode(const unsigned char *s, size_t len, uint32_t *cp) {
    if (len == 0) return 0;
    unsigned char c = s[0];
    if (c < 0x80) { *cp = c; return 1; }
    size_t need;
    uint32_t value, min_value;
    if ((c & 0xE0) == 0xC0)      { need = 2; value = c & 0x1F; min_value = 0x80; }
    else if ((c & 0xF0) == 0xE0) { need = 3; value = c & 0x0F; min_value = 0x800; }
    else if ((c & 0xF8) == 0xF0) { need = 4; value = c & 0x07; min_value = 0x10000; }
    else return 0; /* stray continuation or 0xF8..0xFF lead */
    if (len < need) return 0; /* truncated */
    for (size_t i = 1; i < need; i++) {
        if ((s[i] & 0xC0) != 0x80) return 0;
        value = (value << 6) | (uint32_t)(s[i] & 0x3F);
    }
    if (value < min_value) return 0;                 /* overlong */
    if (value > 0x10FFFF) return 0;                  /* out of range */
    if (value >= 0xD800 && value <= 0xDFFF) return 0; /* surrogate */
    *cp = value;
    return need;
}

typedef struct {
    size_t codepoints;   /* valid codepoints before any error */
    long first_bad;      /* byte offset of first invalid seq, -1 if none */
} Scan;

static Scan utf8_scan(const unsigned char *s, size_t len) {
    Scan r = {0, -1};
    size_t i = 0;
    while (i < len) {
        uint32_t cp = 0;
        size_t used = utf8_decode(s + i, len - i, &cp);
        if (used == 0) { r.first_bad = (long)i; return r; }
        r.codepoints++;
        i += used;
    }
    return r;
}

static void expect_ok(const char *s, size_t want_cp) {
    Scan r = utf8_scan((const unsigned char *)s, strlen(s));
    assert(r.first_bad == -1);
    assert(r.codepoints == want_cp);
}

static void expect_bad(const unsigned char *s, size_t len,
                       size_t want_cp, long want_bad) {
    Scan r = utf8_scan(s, len);
    assert(r.codepoints == want_cp);
    assert(r.first_bad == want_bad);
}

int main(void) {
    /* ASCII + empty. */
    expect_ok("", 0);
    expect_ok("hello", 5);

    /* Bangla word as explicit bytes (5 codepoints, 15 bytes):
     * U+09AC U+09BE U+0982 U+09B2 U+09BE. Codepoints != bytes and
     * != graphemes; that distinction is the point of this checker. */
    const char bangla[] = "\xE0\xA6\xAC\xE0\xA6\xBE\xE0\xA6\x82"
                          "\xE0\xA6\xB2\xE0\xA6\xBE";
    assert(strlen(bangla) == 15);
    expect_ok(bangla, 5);

    /* Mixed widths: 'a' + U+00E9 (2 bytes) + U+09AC (3) + U+1F600 (4). */
    const char mixed[] = "a\xC3\xA9\xE0\xA6\xAC\xF0\x9F\x98\x80";
    assert(strlen(mixed) == 10);
    expect_ok(mixed, 4);

    /* Boundary codepoints: U+0080, U+07FF, U+0800, U+FFFF,
     * U+10000, U+10FFFF are all valid. */
    expect_ok("\xC2\x80", 1);
    expect_ok("\xDF\xBF", 1);
    expect_ok("\xE0\xA0\x80", 1);
    expect_ok("\xEF\xBF\xBF", 1);
    expect_ok("\xF0\x90\x80\x80", 1);
    expect_ok("\xF4\x8F\xBF\xBF", 1);

    /* Invalid forms, with exact first-bad offset. */
    const unsigned char overlong[] = {0xC0, 0xAF};            /* '/' overlong */
    expect_bad(overlong, sizeof overlong, 0, 0);
    const unsigned char overlong3[] = {0xE0, 0x80, 0xAF};
    expect_bad(overlong3, sizeof overlong3, 0, 0);
    const unsigned char surrogate[] = {0xED, 0xA0, 0x80};     /* U+D800 */
    expect_bad(surrogate, sizeof surrogate, 0, 0);
    const unsigned char too_big[] = {0xF4, 0x90, 0x80, 0x80}; /* U+110000 */
    expect_bad(too_big, sizeof too_big, 0, 0);
    const unsigned char stray[] = {'o', 'k', 0x80};
    expect_bad(stray, sizeof stray, 2, 2);
    const unsigned char truncated[] = {'a', 0xE0, 0xA6};      /* cut Bangla */
    expect_bad(truncated, sizeof truncated, 1, 1);
    const unsigned char bad_cont[] = {0xE0, 0x28, 0xAC};
    expect_bad(bad_cont, sizeof bad_cont, 0, 0);
    const unsigned char lead_ff[] = {0xFF, 0x41};
    expect_bad(lead_ff, sizeof lead_ff, 0, 0);

    printf("utf8_strict_ceng05: bangla_bytes=15 bangla_codepoints=5 "
           "mixed_bytes=10 mixed_codepoints=4\n");
    printf("utf8_strict_ceng05: ALL ASSERTS PASS\n");
    return 0;
}
