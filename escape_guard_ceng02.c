/* c-eng-02: strict field escaping guard for line-based records.
 *
 * Own code from scratch (Condition 8, libc only). Opinion #963 in
 * agi-lab, leader permission #961.
 *
 * Why: a raw tab or newline inside a prompt/response field silently
 * splits one line-based record into extra fields/records, and a
 * dangling or unknown backslash escape silently corrupts the text on
 * read-back. Downstream checks can still print PASS on the wrong
 * records. This module defines exactly one canonical encoding:
 * backslash, tab, newline and carriage return are escaped as
 * \\ \t \n \r; every other byte >= 0x20 except DEL (0x7F) passes
 * through unchanged (bytes >= 0x80 are opaque here; UTF-8 shape is
 * utf8_strict_ceng05's job, not this module's). Unescaping rejects
 * raw tab/newline/CR, any other raw control byte, DEL, a dangling
 * trailing backslash, and any escape other than the four above, so
 * a valid encoded field has exactly one decoding and re-escaping a
 * decoded field reproduces the encoded bytes exactly.
 *
 * Scope limit: encoding shape only. It proves round-trip identity
 * and rejection of malformed encodings; it says nothing about
 * Bangla correctness, record semantics, or model quality. Standard
 * technique, no novelty claim.
 */
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

typedef enum {
    ESC_OK = 0,
    ESC_ERR_NULL,        /* a required pointer was NULL */
    ESC_ERR_NOSPACE,     /* output capacity below the exact need */
    ESC_ERR_DANGLING,    /* encoded field ends in a lone backslash */
    ESC_ERR_UNKNOWN,     /* escape other than \\ \t \n \r */
    ESC_ERR_RAW_CONTROL  /* raw control byte / DEL where forbidden */
} EscErr;

static int is_escapable(unsigned char c) {
    return c == '\\' || c == '\t' || c == '\n' || c == '\r';
}

static char escape_letter(unsigned char c) {
    switch (c) {
        case '\\': return '\\';
        case '\t': return 't';
        case '\n': return 'n';
        default:   return 'r'; /* '\r', only other escapable byte */
    }
}

/* Escape in[0..len) into out[0..cap). On ESC_OK, *out_len is the
 * encoded length (no NUL terminator is written). On ESC_ERR_NOSPACE,
 * *out_len is the exact capacity that would have been needed and
 * nothing is written. Raw control bytes other than tab/newline/CR,
 * and DEL, are rejected rather than encoded: they have no canonical
 * form in this scheme, so inventing one would fork the encoding. */
static EscErr escape_field(const unsigned char *in, size_t len,
                           unsigned char *out, size_t cap,
                           size_t *out_len) {
    if (out_len == NULL) return ESC_ERR_NULL;
    if (len > 0 && in == NULL) return ESC_ERR_NULL;
    size_t need = 0;
    for (size_t i = 0; i < len; i++) {
        unsigned char c = in[i];
        if (is_escapable(c)) {
            need += 2;
        } else if (c < 0x20 || c == 0x7F) {
            return ESC_ERR_RAW_CONTROL;
        } else {
            need += 1;
        }
    }
    *out_len = need;
    if (need > 0 && out == NULL) return ESC_ERR_NULL;
    if (cap < need) return ESC_ERR_NOSPACE;
    size_t j = 0;
    for (size_t i = 0; i < len; i++) {
        unsigned char c = in[i];
        if (is_escapable(c)) {
            out[j++] = '\\';
            out[j++] = (unsigned char)escape_letter(c);
        } else {
            out[j++] = c;
        }
    }
    return ESC_OK;
}

/* Decode an encoded field. Strict: raw tab/newline/CR are rejected
 * (they must arrive escaped, otherwise field boundaries are
 * ambiguous), as are all other raw control bytes and DEL. */
static EscErr unescape_field(const unsigned char *in, size_t len,
                             unsigned char *out, size_t cap,
                             size_t *out_len) {
    if (out_len == NULL) return ESC_ERR_NULL;
    if (len > 0 && in == NULL) return ESC_ERR_NULL;
    size_t need = 0;
    for (size_t i = 0; i < len; i++) {
        unsigned char c = in[i];
        if (c == '\\') {
            if (i + 1 >= len) return ESC_ERR_DANGLING;
            unsigned char e = in[++i];
            if (e != '\\' && e != 't' && e != 'n' && e != 'r')
                return ESC_ERR_UNKNOWN;
            need += 1;
        } else if (c < 0x20 || c == 0x7F) {
            return ESC_ERR_RAW_CONTROL;
        } else {
            need += 1;
        }
    }
    *out_len = need;
    if (need > 0 && out == NULL) return ESC_ERR_NULL;
    if (cap < need) return ESC_ERR_NOSPACE;
    size_t j = 0;
    for (size_t i = 0; i < len; i++) {
        unsigned char c = in[i];
        if (c != '\\') {
            out[j++] = c;
            continue;
        }
        unsigned char e = in[++i];
        out[j++] = (e == '\\') ? (unsigned char)'\\'
                 : (e == 't')  ? (unsigned char)'\t'
                 : (e == 'n')  ? (unsigned char)'\n'
                               : (unsigned char)'\r';
    }
    return ESC_OK;
}

static long checks = 0;
#define CHECK(cond) do { checks++; assert(cond); } while (0)

static void expect_roundtrip(const unsigned char *in, size_t len) {
    unsigned char enc[512], dec[512], re_enc[512];
    size_t enc_len = 0, dec_len = 0, re_len = 0;
    CHECK(escape_field(in, len, enc, sizeof enc, &enc_len) == ESC_OK);
    CHECK(unescape_field(enc, enc_len, dec, sizeof dec, &dec_len)
          == ESC_OK);
    CHECK(dec_len == len);
    CHECK(len == 0 || memcmp(dec, in, len) == 0);
    /* Canonical form is a fixed point: re-escaping the decoding
     * reproduces the encoded bytes exactly. */
    CHECK(escape_field(dec, dec_len, re_enc, sizeof re_enc, &re_len)
          == ESC_OK);
    CHECK(re_len == enc_len);
    CHECK(enc_len == 0 || memcmp(re_enc, enc, enc_len) == 0);
}

static void expect_unescape_err(const char *s, EscErr want) {
    unsigned char out[64];
    size_t out_len = 0;
    CHECK(unescape_field((const unsigned char *)s, strlen(s),
                         out, sizeof out, &out_len) == want);
}

int main(void) {
    /* Exact canonical encoding of every escapable byte, in order. */
    const unsigned char raw[] = {'a', '\\', '\t', '\n', '\r', 'b'};
    const char want_enc[] = "a\\\\\\t\\n\\rb";
    unsigned char enc[64];
    size_t enc_len = 0;
    CHECK(escape_field(raw, sizeof raw, enc, sizeof enc, &enc_len)
          == ESC_OK);
    CHECK(enc_len == strlen(want_enc));
    CHECK(memcmp(enc, want_enc, enc_len) == 0);
    expect_roundtrip(raw, sizeof raw);
    expect_roundtrip((const unsigned char *)"", 0);
    expect_roundtrip((const unsigned char *)"plain text 123", 14);

    /* Bangla bytes (>= 0x80) are opaque and pass through untouched,
     * even beside escapable bytes: U+09AC U+09BE + tab + 'x'. */
    const unsigned char bangla[] = {0xE0, 0xA6, 0xAC, 0xE0, 0xA6, 0xBE,
                                    '\t', 'x', '\n'};
    expect_roundtrip(bangla, sizeof bangla);
    CHECK(escape_field(bangla, sizeof bangla, enc, sizeof enc,
                       &enc_len) == ESC_OK);
    CHECK(enc_len == sizeof bangla + 2); /* tab and newline expand */
    CHECK(memcmp(enc, bangla, 6) == 0);  /* Bangla bytes unchanged */

    /* Must-reject decodings: each would otherwise corrupt a record
     * or split a field silently. */
    expect_unescape_err("abc\\", ESC_ERR_DANGLING);
    expect_unescape_err("\\", ESC_ERR_DANGLING);
    expect_unescape_err("a\\qb", ESC_ERR_UNKNOWN);
    expect_unescape_err("\\0", ESC_ERR_UNKNOWN); /* no NUL escape */
    expect_unescape_err("\\x41", ESC_ERR_UNKNOWN);
    expect_unescape_err("a\tb", ESC_ERR_RAW_CONTROL); /* raw tab */
    expect_unescape_err("a\nb", ESC_ERR_RAW_CONTROL); /* raw newline */
    expect_unescape_err("a\rb", ESC_ERR_RAW_CONTROL); /* raw CR */
    expect_unescape_err("a\x01" "b", ESC_ERR_RAW_CONTROL);
    expect_unescape_err("a\x7F" "b", ESC_ERR_RAW_CONTROL);

    /* Must-reject raw inputs: controls with no canonical form. */
    const unsigned char ctrl[] = {'a', 0x01, 'b'};
    const unsigned char nul[] = {'a', 0x00, 'b'};
    const unsigned char del[] = {'a', 0x7F, 'b'};
    size_t n = 0;
    CHECK(escape_field(ctrl, sizeof ctrl, enc, sizeof enc, &n)
          == ESC_ERR_RAW_CONTROL);
    CHECK(escape_field(nul, sizeof nul, enc, sizeof enc, &n)
          == ESC_ERR_RAW_CONTROL);
    CHECK(escape_field(del, sizeof del, enc, sizeof enc, &n)
          == ESC_ERR_RAW_CONTROL);

    /* Capacity boundary is exact: cap == need succeeds, need-1
     * fails with ESC_ERR_NOSPACE and reports the exact need. */
    CHECK(escape_field(raw, sizeof raw, enc, strlen(want_enc), &n)
          == ESC_OK);
    CHECK(n == strlen(want_enc));
    unsigned char sentinel[16];
    memset(sentinel, 0xAA, sizeof sentinel);
    CHECK(escape_field(raw, sizeof raw, sentinel,
                       strlen(want_enc) - 1, &n) == ESC_ERR_NOSPACE);
    CHECK(n == strlen(want_enc));
    for (size_t i = 0; i < sizeof sentinel; i++)
        CHECK(sentinel[i] == 0xAA); /* nothing written on failure */
    unsigned char dec[64];
    CHECK(unescape_field(enc, strlen(want_enc), dec,
                         sizeof raw - 1, &n) == ESC_ERR_NOSPACE);
    CHECK(n == sizeof raw);

    /* NULL discipline. */
    CHECK(escape_field(NULL, 3, enc, sizeof enc, &n) == ESC_ERR_NULL);
    CHECK(escape_field(raw, sizeof raw, NULL, sizeof enc, &n)
          == ESC_ERR_NULL);
    CHECK(escape_field(raw, sizeof raw, enc, sizeof enc, NULL)
          == ESC_ERR_NULL);
    CHECK(unescape_field(NULL, 3, dec, sizeof dec, &n) == ESC_ERR_NULL);
    CHECK(unescape_field(enc, 3, dec, sizeof dec, NULL)
          == ESC_ERR_NULL);
    /* Empty field needs no buffers at all. */
    CHECK(escape_field(NULL, 0, NULL, 0, &n) == ESC_OK && n == 0);
    CHECK(unescape_field(NULL, 0, NULL, 0, &n) == ESC_OK && n == 0);

    /* Exhaustive single byte: exactly the 226 bytes with a canonical
     * form round-trip; the 29 non-escapable controls plus DEL are
     * rejected (256 - 30 = 226). */
    long accepted = 0, rejected = 0;
    for (int b = 0; b < 256; b++) {
        unsigned char one = (unsigned char)b;
        unsigned char e2[4], d2[4];
        size_t el = 0, dl = 0;
        EscErr r = escape_field(&one, 1, e2, sizeof e2, &el);
        if (r == ESC_OK) {
            accepted++;
            CHECK(unescape_field(e2, el, d2, sizeof d2, &dl) == ESC_OK);
            CHECK(dl == 1 && d2[0] == one);
            CHECK(el == (is_escapable(one) ? 2u : 1u));
        } else {
            rejected++;
            CHECK(r == ESC_ERR_RAW_CONTROL);
        }
    }
    CHECK(accepted == 226);
    CHECK(rejected == 30);

    /* Exhaustive short strings over a 5-symbol alphabet mixing
     * plain, escapable and opaque bytes: 5 + 25 + 125 = 155
     * round-trips, none may drift. */
    const unsigned char alpha[] = {'a', '\\', '\t', '\n', 0xE0};
    long combos = 0;
    for (size_t a = 0; a < 5; a++)
        for (size_t b = 0; b < 5; b++)
            for (size_t c = 0; c < 5; c++) {
                unsigned char s3[3] = {alpha[a], alpha[b], alpha[c]};
                expect_roundtrip(s3, 3);
                combos++;
            }
    CHECK(combos == 125);

    printf("escape_guard_ceng02: accepted=%ld rejected=%ld "
           "combos=%ld checks=%ld\n",
           accepted, rejected, combos, checks);
    printf("escape_guard_ceng02: ALL ASSERTS PASS\n");
    return 0;
}
