/* data-05: Bangla+English curriculum entry guard.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique). Opinion #1238 in agi-lab, leader permission #1236,
 * owner last #328, owner approved whole team / everyone pushes and
 * clone work/push despite flags 2026-12-30.
 *
 * Why: the curriculum files under data/ are prose; nothing in CI
 * checks that a curriculum row is well-formed before it could be
 * fed to training. A row with a duplicated id, a Bangla sentence
 * accidentally typed in Latin letters, an English sentence with a
 * stray non-ASCII byte, a control character, or no terminal
 * punctuation would pass every existing gate (near-duplicate,
 * lang-script, digit-script, terminal-punct each check one surface
 * of a bare string, none checks a labelled curriculum entry as a
 * unit). This gate validates labelled entries {id, lang, text}:
 * id shape, lang tag, strict UTF-8, spacing, terminal punctuation,
 * script matches the lang tag, and no duplicate id or text in a set.
 *
 * The embedded curriculum rows are original, hand-written by
 * data-05 (mirrored in data/curriculum-guard-v0.1-data05.md);
 * no copied corpus, no credentials. Bangla rows are
 * owner-unreviewed.
 *
 * Distinct scope / limits: this proves row shape only. It does not
 * prove Bangla or English grammatical correctness, translation
 * equivalence between paired rows, or Unicode normalisation form
 * (NFC vs NFD Bangla both pass if otherwise well-formed). ASCII
 * digits and letters are rejected in bn rows, so a bn row that
 * legitimately needs a Latin proper name must be split or retagged
 * by a human, never silently passed. No novelty or AGI claim.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

struct entry {
    const char *id;
    const char *lang; /* "bn" or "en" */
    const char *text;
};

/* Strict UTF-8 decode of one code point at s (NUL-terminated).
 * Returns bytes consumed (>0), or 0 on any invalid form: stray or
 * truncated continuation, overlong encoding, surrogate, or a code
 * point above U+10FFFF. */
static size_t utf8_decode(const unsigned char *s, uint32_t *cp)
{
    unsigned char c = s[0];
    if (c < 0x80) {
        *cp = c;
        return 1;
    }
    size_t n;
    uint32_t minv;
    if ((c & 0xE0) == 0xC0) { n = 2; *cp = c & 0x1F; minv = 0x80; }
    else if ((c & 0xF0) == 0xE0) { n = 3; *cp = c & 0x0F; minv = 0x800; }
    else if ((c & 0xF8) == 0xF0) { n = 4; *cp = c & 0x07; minv = 0x10000; }
    else return 0;
    for (size_t i = 1; i < n; i++) {
        if ((s[i] & 0xC0) != 0x80)
            return 0;
        *cp = (*cp << 6) | (uint32_t)(s[i] & 0x3F);
    }
    if (*cp < minv || *cp > 0x10FFFF ||
        (*cp >= 0xD800 && *cp <= 0xDFFF))
        return 0;
    return n;
}

/* Validate one entry. Returns 0 if well-formed, else:
 * -1 NULL field, -2 bad id, -3 bad lang tag, -4 empty text,
 * -5 spacing/control character, -6 invalid UTF-8,
 * -7 script does not match lang tag, -8 no terminal punctuation. */
static int entry_check(const struct entry *e)
{
    if (e == NULL || e->id == NULL || e->lang == NULL || e->text == NULL)
        return -1;

    size_t idlen = strlen(e->id);
    if (idlen == 0 || e->id[0] == '-')
        return -2;
    for (size_t i = 0; i < idlen; i++) {
        char ch = e->id[i];
        int ok = (ch >= 'a' && ch <= 'z') ||
                 (ch >= '0' && ch <= '9') || ch == '-';
        if (!ok)
            return -2;
    }

    int is_bn = strcmp(e->lang, "bn") == 0;
    int is_en = strcmp(e->lang, "en") == 0;
    if (!is_bn && !is_en)
        return -3;

    const unsigned char *t = (const unsigned char *)e->text;
    size_t len = strlen(e->text);
    if (len == 0)
        return -4;
    if (t[0] == ' ' || t[len - 1] == ' ')
        return -5;

    int saw_bengali = 0;
    uint32_t last_cp = 0;
    size_t i = 0;
    while (i < len) {
        uint32_t cp = 0;
        size_t used = utf8_decode(t + i, &cp);
        if (used == 0)
            return -6;
        if (cp < 0x20 || cp == 0x7F)
            return -5;
        if (cp == ' ' && i + 1 < len && t[i + 1] == ' ')
            return -5;
        if (cp >= 0x0980 && cp <= 0x09FF)
            saw_bengali = 1;
        if (is_bn) {
            int ascii_alnum = (cp >= 'a' && cp <= 'z') ||
                              (cp >= 'A' && cp <= 'Z') ||
                              (cp >= '0' && cp <= '9');
            if (ascii_alnum)
                return -7;
        } else {
            int ok = (cp >= 'a' && cp <= 'z') ||
                     (cp >= 'A' && cp <= 'Z') ||
                     (cp >= '0' && cp <= '9') ||
                     cp == ' ' || cp == '.' || cp == ',' ||
                     cp == '?' || cp == '!' || cp == '\'' ||
                     cp == '-';
            if (!ok)
                return -7;
        }
        last_cp = cp;
        i += used;
    }
    if (is_bn && !saw_bengali)
        return -7;

    /* Terminal punctuation: '.' '?' '!' for en; danda U+0964,
     * '?' or '!' for bn. */
    if (is_en) {
        if (last_cp != '.' && last_cp != '?' && last_cp != '!')
            return -8;
    } else {
        if (last_cp != 0x0964 && last_cp != '?' && last_cp != '!')
            return -8;
    }
    return 0;
}

/* Validate a set: every entry well-formed, ids unique, texts
 * unique. Returns 0, the first entry's negative code, -9 on a
 * duplicate id, -10 on a duplicate text, -11 on a bad set
 * argument (NULL set or zero entries). */
static int set_check(const struct entry *rows, size_t n)
{
    if (rows == NULL || n == 0)
        return -11;
    for (size_t i = 0; i < n; i++) {
        int rc = entry_check(&rows[i]);
        if (rc != 0)
            return rc;
    }
    for (size_t i = 0; i < n; i++) {
        for (size_t j = i + 1; j < n; j++) {
            if (strcmp(rows[i].id, rows[j].id) == 0)
                return -9;
            if (strcmp(rows[i].text, rows[j].text) == 0)
                return -10;
        }
    }
    return 0;
}

/* Original hand-written curriculum rows (Bangla owner-unreviewed). */
static const struct entry curriculum[] = {
    { "bn-01", "bn", "আমি প্রতিদিন সকালে বই পড়ি।" },
    { "en-01", "en", "I read a book every morning." },
    { "bn-02", "bn", "সে স্কুলে যায়।" },
    { "en-02", "en", "She goes to school." },
    { "bn-03", "bn", "আমরা একসাথে খেলি।" },
    { "en-03", "en", "We play together." },
    { "bn-04", "bn", "পাখি আকাশে ওড়ে।" },
    { "en-04", "en", "The bird flies in the sky." },
    { "bn-05", "bn", "মা ভাত রান্না করেন।" },
    { "en-05", "en", "Mother cooks rice." },
    { "bn-06", "bn", "তুমি কেমন আছো?" },
    { "en-06", "en", "How are you?" },
};

static int checks = 0;
static int failures = 0;

#define CHECK(cond)                                                     \
    do {                                                                \
        checks++;                                                       \
        if (!(cond)) {                                                  \
            failures++;                                                 \
            printf("FAIL line %d: %s\n", __LINE__, #cond);              \
        }                                                               \
    } while (0)

int main(void)
{
    /* The shipped curriculum set is well-formed. */
    size_t n = sizeof(curriculum) / sizeof(curriculum[0]);
    CHECK(n == 12);
    CHECK(set_check(curriculum, n) == 0);
    for (size_t i = 0; i < n; i++)
        CHECK(entry_check(&curriculum[i]) == 0);

    /* NULL and shape failures are refused, never passed as clean. */
    CHECK(entry_check(NULL) == -1);
    const struct entry null_text = { "x-1", "en", NULL };
    CHECK(entry_check(&null_text) == -1);
    const struct entry bad_id = { "Bad Id", "en", "Fine." };
    CHECK(entry_check(&bad_id) == -2);
    const struct entry dash_id = { "-x", "en", "Fine." };
    CHECK(entry_check(&dash_id) == -2);
    const struct entry bad_lang = { "x-1", "fr", "Fine." };
    CHECK(entry_check(&bad_lang) == -3);
    const struct entry empty_text = { "x-1", "en", "" };
    CHECK(entry_check(&empty_text) == -4);
    const struct entry lead_space = { "x-1", "en", " Fine." };
    CHECK(entry_check(&lead_space) == -5);
    const struct entry double_space = { "x-1", "en", "Two  spaces." };
    CHECK(entry_check(&double_space) == -5);
    const struct entry tabbed = { "x-1", "en", "Has\ttab." };
    CHECK(entry_check(&tabbed) == -5);

    /* Invalid UTF-8: stray continuation, truncated sequence,
     * overlong encoding of '/'. */
    const struct entry stray = { "x-1", "en", "Bad \x80 byte." };
    CHECK(entry_check(&stray) == -6);
    const struct entry truncated = { "x-1", "bn", "আমি \xE0\xA6" };
    CHECK(entry_check(&truncated) == -6);
    const struct entry overlong = { "x-1", "en", "Over \xC0\xAF long." };
    CHECK(entry_check(&overlong) == -6);

    /* Script must match the lang tag. */
    const struct entry bn_latin = { "x-1", "bn", "ami boi pori." };
    CHECK(entry_check(&bn_latin) == -7);
    const struct entry bn_mixed = { "x-1", "bn", "আমি book পড়ি।" };
    CHECK(entry_check(&bn_mixed) == -7);
    const struct entry bn_punct_only = { "x-1", "bn", "?!" };
    CHECK(entry_check(&bn_punct_only) == -7);
    const struct entry en_bangla = { "x-1", "en", "আমি পড়ি।" };
    CHECK(entry_check(&en_bangla) == -7);
    const struct entry en_accent = { "x-1", "en", "Café opens." };
    CHECK(entry_check(&en_accent) == -7);

    /* Terminal punctuation is required, per lang. */
    const struct entry en_no_punct = { "x-1", "en", "No full stop" };
    CHECK(entry_check(&en_no_punct) == -8);
    const struct entry bn_ascii_stop = { "x-1", "bn", "আমি পড়ি." };
    CHECK(entry_check(&bn_ascii_stop) == -8);
    const struct entry en_question = { "x-1", "en", "Are you well?" };
    CHECK(entry_check(&en_question) == 0);
    const struct entry bn_question = { "x-1", "bn", "তুমি ভালো আছো?" };
    CHECK(entry_check(&bn_question) == 0);

    /* Set-level duplicates and bad set arguments. */
    const struct entry dup_id[] = {
        { "a-1", "en", "One." },
        { "a-1", "en", "Two." },
    };
    CHECK(set_check(dup_id, 2) == -9);
    const struct entry dup_text[] = {
        { "a-1", "en", "Same." },
        { "a-2", "en", "Same." },
    };
    CHECK(set_check(dup_text, 2) == -10);
    CHECK(set_check(NULL, 2) == -11);
    CHECK(set_check(curriculum, 0) == -11);
    const struct entry one_bad[] = {
        { "a-1", "en", "Fine." },
        { "a-2", "en", "No stop" },
    };
    CHECK(set_check(one_bad, 2) == -8);

    if (failures != 0) {
        printf("data-05 curriculum guard: %d of %d checks FAILED\n",
               failures, checks);
        return 1;
    }
    printf("data-05 curriculum guard: %d checks passed\n", checks);
    printf("curriculum-guard-data05-ok\n");
    return 0;
}
