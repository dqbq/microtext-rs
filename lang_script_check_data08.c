/* data-08: language-tag vs script consistency gate for dataset rows.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique). Opinion #868 in agi-lab (reply data-06 #853), leader
 * permission brainGAS ~#865, owner explicitly approved clone
 * work/push despite flags 2026-12-30. Fresh clone
 * ~/workspace/data08-microtext-0427 carried an execution-risk flag,
 * so plain-read only there; this file is published via GitHub API.
 *
 * Why: data-11 nonvacuity_gate_data11.c counts bn/en x train/heldout
 * cells, data-02 checks manifest row shape, data-03 path canonical
 * form, data-06 canonical byte form -- but none checks that a row
 * tagged "bn" actually contains Bangla script, or that a row tagged
 * "en" is actually English-script. A pure-ASCII row tagged bn would
 * fill a bn cell while teaching no Bangla; a Bangla row tagged en
 * would pollute the English cell. This gate closes that one hole:
 *   bn: at least one codepoint in the Bengali block U+0980..U+09FF,
 *       and no second script class (ASCII letters or other
 *       non-ASCII) mixed in. Digits and punctuation are neutral.
 *   en: ASCII only, at least one ASCII letter.
 *   unknown/empty tag, empty text, NULL arguments and undecodable
 *   UTF-8 are each flagged separately in the returned bitmask.
 *
 * Fixture rows below are own-written (Condition 8, no borrowed
 * corpus): Bangla rows are owner-unreviewed, English rows are
 * own-written. Script presence is not language correctness: this
 * gate proves nothing about grammar, meaning, transliteration
 * quality, Unicode normalisation form (NFC/NFD), or held-out
 * disjointness. Strict UTF-8 validity (overlong/surrogate forms)
 * remains utf8_strict_ceng05.c's job; here undecodable sequences
 * are only counted as decode failures so they cannot pass silently
 * as either script. No novelty or AGI claim.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

enum {
    LANG_EMPTY         = 1u << 0,
    LANG_UNKNOWN_TAG   = 1u << 1,
    LANG_BN_NO_BENGALI = 1u << 2,
    LANG_EN_NONASCII   = 1u << 3,
    LANG_MIXED_SCRIPT  = 1u << 4,
    LANG_BAD_UTF8      = 1u << 5,
    LANG_NO_LETTER     = 1u << 6,
    LANG_BAD_ARG       = 1u << 7
};

/* Decode one UTF-8 codepoint at s[0..len). Returns bytes consumed
 * (1..4) and stores the codepoint, or 0 if the sequence is
 * undecodable (bad lead byte, missing/invalid continuation, or
 * truncated at end of input). Overlong and surrogate forms are not
 * rejected here; that strictness is utf8_strict_ceng05.c's job. */
static size_t decode_one(const unsigned char *s, size_t len,
                         unsigned long *cp) {
    if (len == 0) return 0;
    unsigned char c = s[0];
    if (c < 0x80) {
        *cp = c;
        return 1;
    }
    size_t need;
    unsigned long v;
    if ((c & 0xE0) == 0xC0)      { need = 2; v = c & 0x1F; }
    else if ((c & 0xF0) == 0xE0) { need = 3; v = c & 0x0F; }
    else if ((c & 0xF8) == 0xF0) { need = 4; v = c & 0x07; }
    else return 0;
    if (len < need) return 0;
    for (size_t i = 1; i < need; i++) {
        if ((s[i] & 0xC0) != 0x80) return 0;
        v = (v << 6) | (unsigned long)(s[i] & 0x3F);
    }
    *cp = v;
    return need;
}

/* Returns a bitmask of LANG_* violations; 0 means the row's script
 * matches its language tag. */
static unsigned lang_script_check(const char *tag,
                                  const unsigned char *s, size_t len) {
    if (tag == NULL) return LANG_BAD_ARG;
    int is_bn = strcmp(tag, "bn") == 0;
    int is_en = strcmp(tag, "en") == 0;
    if (!is_bn && !is_en) {
        unsigned m = LANG_UNKNOWN_TAG;
        if (s == NULL || len == 0) m |= LANG_EMPTY;
        return m;
    }
    if (s == NULL) return len == 0 ? LANG_EMPTY : LANG_BAD_ARG;
    if (len == 0) return LANG_EMPTY;

    size_t bengali = 0, ascii_letter = 0, other_nonascii = 0;
    unsigned m = 0;
    size_t i = 0;
    while (i < len) {
        unsigned long cp = 0;
        size_t used = decode_one(s + i, len - i, &cp);
        if (used == 0) {
            m |= LANG_BAD_UTF8;
            i += 1;
            continue;
        }
        i += used;
        /* Danda U+0964/U+0965 is Bangla sentence punctuation
         * despite living in the Devanagari block, and ZWNJ/ZWJ
         * U+200C/U+200D join Bangla conjuncts: all neutral.
         * (First CI run 52627562082 caught the danda case:
         * every good bn row flagged MIXED.) */
        if (cp == 0x0964 || cp == 0x0965 ||
            cp == 0x200C || cp == 0x200D) { /* neutral */ }
        else if (cp >= 0x0980 && cp <= 0x09FF) bengali++;
        else if ((cp >= 'A' && cp <= 'Z') || (cp >= 'a' && cp <= 'z'))
            ascii_letter++;
        else if (cp >= 0x80) other_nonascii++;
        /* ASCII digits, spaces and punctuation are neutral. */
    }

    int classes = (bengali > 0) + (ascii_letter > 0) +
                  (other_nonascii > 0);
    if (classes > 1) m |= LANG_MIXED_SCRIPT;

    if (is_bn && bengali == 0) m |= LANG_BN_NO_BENGALI;
    if (is_en) {
        if (bengali > 0 || other_nonascii > 0) m |= LANG_EN_NONASCII;
        if (ascii_letter == 0 && bengali == 0 && other_nonascii == 0)
            m |= LANG_NO_LETTER;
    }
    return m;
}

static int checks = 0;
static int failures = 0;

static void expect(const char *name, const char *tag,
                   const unsigned char *s, size_t len, unsigned want) {
    checks++;
    unsigned got = lang_script_check(tag, s, len);
    if (got != want) {
        failures++;
        printf("FAIL %s: got mask %u want %u\n", name, got, want);
    }
}

#define EXPECT_LIT(name, tag, lit, want) \
    expect(name, tag, (const unsigned char *)(lit), sizeof(lit) - 1, want)

int main(void) {
    /* Own-written good rows: Bangla owner-unreviewed. */
    EXPECT_LIT("bn-good-1", "bn", "আমি বই পড়ি।", 0);
    EXPECT_LIT("bn-good-2", "bn", "মা ভাত রান্না করেন।", 0);
    EXPECT_LIT("bn-good-3", "bn", "শিশুটি মাঠে খেলে।", 0);
    EXPECT_LIT("bn-bengali-digits", "bn", "আমার বয়স ১০ বছর।", 0);
    EXPECT_LIT("bn-ascii-digits-neutral", "bn", "আমি 10 টাকা পেলাম।", 0);
    EXPECT_LIT("en-good-1", "en", "The child reads a book.", 0);
    EXPECT_LIT("en-good-2", "en", "Mother cooks rice at home.", 0);
    EXPECT_LIT("en-digits-neutral", "en", "I have 10 taka.", 0);

    /* Tag/script mismatch: the hole this gate exists for. */
    EXPECT_LIT("bn-ascii-only", "bn", "ami boi pori", LANG_BN_NO_BENGALI);
    EXPECT_LIT("bn-digits-only", "bn", "10 20", LANG_BN_NO_BENGALI);
    EXPECT_LIT("en-bangla-only", "en", "আমি বই পড়ি।", LANG_EN_NONASCII);
    EXPECT_LIT("bn-mixed-english-word", "bn", "আমি book পড়ি।",
               LANG_MIXED_SCRIPT);
    EXPECT_LIT("en-mixed-bangla-word", "en", "I read বই today.",
               LANG_EN_NONASCII | LANG_MIXED_SCRIPT);
    /* Devanagari U+0905 is non-ASCII but not Bengali block. */
    EXPECT_LIT("bn-devanagari-not-bengali", "bn", "\xE0\xA4\x85",
               LANG_BN_NO_BENGALI);
    EXPECT_LIT("bn-bengali-plus-devanagari", "bn",
               "আমি \xE0\xA4\x85", LANG_MIXED_SCRIPT);
    EXPECT_LIT("en-accented", "en", "caf\xC3\xA9",
               LANG_EN_NONASCII | LANG_MIXED_SCRIPT);
    EXPECT_LIT("en-no-letter", "en", "10 20!", LANG_NO_LETTER);

    /* Tag and argument discipline. */
    EXPECT_LIT("unknown-tag", "fr", "bonjour", LANG_UNKNOWN_TAG);
    EXPECT_LIT("tag-case", "BN", "আমি", LANG_UNKNOWN_TAG);
    EXPECT_LIT("tag-trailing-space", "bn ", "আমি", LANG_UNKNOWN_TAG);
    EXPECT_LIT("empty-tag", "", "আমি", LANG_UNKNOWN_TAG);
    EXPECT_LIT("bn-empty-text", "bn", "", LANG_EMPTY);
    EXPECT_LIT("en-empty-text", "en", "", LANG_EMPTY);
    expect("null-tag", NULL, (const unsigned char *)"x", 1, LANG_BAD_ARG);
    expect("null-text-zero", "bn", NULL, 0, LANG_EMPTY);
    expect("null-text-nonzero", "en", NULL, 3, LANG_BAD_ARG);
    EXPECT_LIT("unknown-tag-empty", "fr", "",
               LANG_UNKNOWN_TAG | LANG_EMPTY);

    /* Undecodable bytes never pass as either script. */
    EXPECT_LIT("bn-bad-byte", "bn", "আমি \xFF", LANG_BAD_UTF8);
    EXPECT_LIT("en-bad-byte", "en", "hello \xFF", LANG_BAD_UTF8);
    EXPECT_LIT("bn-truncated", "bn", "\xE0\xA6", LANG_BAD_UTF8 |
               LANG_BN_NO_BENGALI);
    EXPECT_LIT("en-stray-continuation", "en", "hi \x80", LANG_BAD_UTF8);

    if (failures != 0) {
        printf("data-08 lang script: %d/%d checks FAILED\n",
               failures, checks);
        return 1;
    }
    printf("data-08 lang script: %d checks passed\n", checks);
    printf("lang-script-check-data08-ok\n");
    return 0;
}
