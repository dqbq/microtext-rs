/* data-06: canonical byte-form gate for dataset text.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique). Opinion #838 in agi-lab, leader permission brainGAS.
 *
 * Why: data-01 manifest_dup_data01.c proves path/sha256 string
 * uniqueness across manifest rows, but the same logical text
 * re-encoded (BOM added, CRLF instead of LF, trailing spaces, missing
 * final newline) hashes differently and evades duplicate detection.
 * One logical text should have one byte form before it is hashed.
 * This gate checks that form: no BOM, no NUL, no CR, no tab, no
 * trailing whitespace, no stray control bytes, no leading blank
 * line, exactly one final newline, empty input refused.
 *
 * Distinct scope: utf8_strict_ceng05.c already owns strict UTF-8
 * validity (overlong/surrogate/truncated); this file deliberately
 * does NOT validate UTF-8 (invalid high bytes pass here, fail
 * there), does not check Unicode normalisation form (NFC vs NFD
 * Bangla still evades both gates -- open), and proves nothing about
 * Bangla/English correctness or held-out disjointness. No novelty
 * or AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

enum {
    FORM_EMPTY          = 1u << 0,
    FORM_BOM            = 1u << 1,
    FORM_NUL            = 1u << 2,
    FORM_CR             = 1u << 3,
    FORM_TAB            = 1u << 4,
    FORM_TRAILING_WS    = 1u << 5,
    FORM_NO_FINAL_NL    = 1u << 6,
    FORM_DOUBLE_FINAL_NL = 1u << 7,
    FORM_CONTROL        = 1u << 8,
    FORM_LEADING_BLANK  = 1u << 9,
    FORM_BAD_ARG        = 1u << 10
};

/* Returns a bitmask of FORM_* violations; 0 means canonical form. */
static unsigned canonical_byte_form(const unsigned char *s, size_t len) {
    if (s == NULL) return len == 0 ? FORM_EMPTY : FORM_BAD_ARG;
    if (len == 0) return FORM_EMPTY;

    unsigned m = 0;
    if (len >= 3 && s[0] == 0xEF && s[1] == 0xBB && s[2] == 0xBF)
        m |= FORM_BOM;
    if (s[0] == '\n') m |= FORM_LEADING_BLANK;
    if (s[len - 1] != '\n') m |= FORM_NO_FINAL_NL;
    if (len >= 2 && s[len - 1] == '\n' && s[len - 2] == '\n')
        m |= FORM_DOUBLE_FINAL_NL;

    for (size_t i = 0; i < len; i++) {
        unsigned char c = s[i];
        if (c == '\0') m |= FORM_NUL;
        else if (c == '\r') m |= FORM_CR;
        else if (c == '\t') m |= FORM_TAB;
        else if ((c < 0x20 && c != '\n') || c == 0x7F) m |= FORM_CONTROL;

        /* Trailing whitespace: space/tab directly before a line
         * ending (LF or CR) or at end of input. Internal spaces
         * are fine. */
        if (c == ' ' || c == '\t') {
            if (i + 1 == len || s[i + 1] == '\n' || s[i + 1] == '\r')
                m |= FORM_TRAILING_WS;
        }
    }
    return m;
}

static int checks = 0;
static int failures = 0;

static void expect(const char *name, const unsigned char *s, size_t len,
                   unsigned want) {
    checks++;
    unsigned got = canonical_byte_form(s, len);
    if (got != want) {
        failures++;
        printf("FAIL %s: got mask %u want %u\n", name, got, want);
    }
}

#define EXPECT_LIT(name, lit, want) \
    expect(name, (const unsigned char *)(lit), sizeof(lit) - 1, want)

int main(void) {
    EXPECT_LIT("good-ascii", "hello\n", 0);
    EXPECT_LIT("good-bangla-bytes", "\xE0\xA6\xAC\xE0\xA6\xBE\n", 0);
    EXPECT_LIT("good-internal-spaces", "a b c\n", 0);
    EXPECT_LIT("good-two-lines", "a\nb\n", 0);
    EXPECT_LIT("good-blank-line-middle", "a\n\nb\n", 0);
    /* Not UTF-8 validation: invalid high bytes pass this gate;
     * utf8_strict_ceng05.c is the file that rejects them. */
    EXPECT_LIT("high-bytes-not-utf8-checked", "\xFF\xFE\n", 0);

    EXPECT_LIT("empty", "", FORM_EMPTY);
    expect("null-zero", NULL, 0, FORM_EMPTY);
    expect("null-nonzero", NULL, 3, FORM_BAD_ARG);

    EXPECT_LIT("bom", "\xEF\xBB\xBF" "a\n", FORM_BOM);
    EXPECT_LIT("bom-only", "\xEF\xBB\xBF", FORM_BOM | FORM_NO_FINAL_NL);
    EXPECT_LIT("nul", "a\0b\n", FORM_NUL);
    EXPECT_LIT("crlf", "a\r\n", FORM_CR);
    EXPECT_LIT("cr-midline", "a\rb\n", FORM_CR);
    EXPECT_LIT("crlf-blank", "\r\n", FORM_CR);
    EXPECT_LIT("tab-internal", "a\tb\n", FORM_TAB);
    EXPECT_LIT("tab-before-lf", "a\t\n", FORM_TAB | FORM_TRAILING_WS);
    EXPECT_LIT("trailing-space", "a \n", FORM_TRAILING_WS);
    EXPECT_LIT("trailing-space-first-line", "a \nb\n", FORM_TRAILING_WS);
    EXPECT_LIT("trailing-space-crlf", "a \r\n",
               FORM_CR | FORM_TRAILING_WS);
    EXPECT_LIT("space-at-eof", "a ",
               FORM_TRAILING_WS | FORM_NO_FINAL_NL);
    EXPECT_LIT("no-final-nl", "a", FORM_NO_FINAL_NL);
    EXPECT_LIT("double-final-nl", "a\n\n", FORM_DOUBLE_FINAL_NL);
    EXPECT_LIT("control-soh", "a\x01" "b\n", FORM_CONTROL);
    EXPECT_LIT("control-del", "a\x7F" "b\n", FORM_CONTROL);
    EXPECT_LIT("leading-blank", "\na\n", FORM_LEADING_BLANK);
    EXPECT_LIT("only-nl", "\n", FORM_LEADING_BLANK);
    EXPECT_LIT("bom-plus-crlf", "\xEF\xBB\xBF" "a\r\n",
               FORM_BOM | FORM_CR);

    if (failures != 0) {
        printf("data-06 canonical byte form: %d/%d checks FAILED\n",
               failures, checks);
        return 1;
    }
    printf("data-06 canonical byte form: %d checks passed\n", checks);
    printf("canonical-byte-form-data06-ok\n");
    return 0;
}
