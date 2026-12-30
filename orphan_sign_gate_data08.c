/* data-08: orphan dependent-sign gate for Bangla/English rows.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion #1022 in agi-lab,
 * leader permission brainGAS #1019, owner explicitly approved clone
 * work/push 2026-12-30. Bangla fixtures are owner-unreviewed.
 *
 * Why: data-07 guards sentence terminals, data-11 digit script,
 * data-08 (earlier) letter script, data-09 invisible surface forms.
 * None guards whether a Bangla dependent sign has a base. A vowel
 * sign, virama, nukta or nasal sign at row start, after a space,
 * punctuation, a digit or an independent vowel is not correct
 * Bangla data in any register -- unlike an ASCII period or ASCII
 * digits in a Bangla row (REVIEW in data-07/data-11), an orphan
 * sign is never legitimate, so it is HARD. Left in, tokenisation
 * learns the broken conjunct piece as a standalone token.
 *
 * Flags (a row may carry several; fixtures isolate one each):
 *   ORPHAN_SIGN     dependent sign with no consonant base before it
 *                   (start / space / punct / danda / digit /
 *                   independent vowel / Latin letter).
 *   BAD_SEQUENCE    sign after an incompatible sign: second vowel
 *                   sign, vowel/nasal/nukta sign after virama,
 *                   virama after vowel/nasal sign or virama,
 *                   nukta after a vowel sign, doubled nasal sign,
 *                   independent vowel or digit after virama.
 *   TRAILING_VIRAMA virama at end of row or before space/danda/
 *                   punctuation: a conjunct that never lands.
 *   BAD_UTF8        truncated/overlong/surrogate/out-of-range
 *                   sequences are refused, never guessed.
 *
 * Valid chains stay OK: consonant+nukta, consonant/nukta+vowel
 * sign, vowel sign+nasal sign, consonant+virama+consonant
 * (repeated), and ZWJ/ZWNJ are transparent to the base check
 * (their own surface-form policy is data-09's gate, not this one).
 * This gate is language-tag agnostic and says nothing about
 * whether the words themselves are correct Bangla or English;
 * that stays with owner review.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum flag {
    F_OK = 0,
    F_ORPHAN_SIGN = 1u << 0,
    F_BAD_SEQUENCE = 1u << 1,
    F_TRAILING_VIRAMA = 1u << 2,
    F_BAD_UTF8 = 1u << 3
};

enum cat {
    C_START,
    C_SPACE,
    C_PUNCT,       /* ASCII punctuation and the danda U+0964 */
    C_DIGIT,       /* ASCII and Bangla digits */
    C_INDEP_VOWEL, /* U+0985..U+0994, U+09E0..U+09E1 */
    C_CONSONANT,
    C_VOWEL_SIGN,
    C_VIRAMA,
    C_NUKTA,
    C_NASAL, /* U+0981..U+0983 chandrabindu/anusvara/visarga */
    C_OTHER
};

static int is_consonant(uint32_t cp)
{
    return (cp >= 0x0995u && cp <= 0x09A8u) ||
           (cp >= 0x09AAu && cp <= 0x09B0u) || cp == 0x09B2u ||
           (cp >= 0x09B6u && cp <= 0x09B9u) ||
           (cp >= 0x09DCu && cp <= 0x09DDu) || cp == 0x09DFu ||
           cp == 0x09F0u || cp == 0x09F1u;
}

static int is_vowel_sign(uint32_t cp)
{
    return (cp >= 0x09BEu && cp <= 0x09C4u) || cp == 0x09C7u ||
           cp == 0x09C8u || cp == 0x09CBu || cp == 0x09CCu ||
           cp == 0x09E2u || cp == 0x09E3u;
}

static enum cat category(uint32_t cp)
{
    if (cp == ' ' || cp == '\t' || cp == '\n' || cp == '\r')
        return C_SPACE;
    if (cp < 0x80u) {
        if (cp >= '0' && cp <= '9')
            return C_DIGIT;
        if ((cp >= 'A' && cp <= 'Z') || (cp >= 'a' && cp <= 'z'))
            return C_OTHER;
        return C_PUNCT;
    }
    if (cp == 0x0964u)
        return C_PUNCT;
    if (cp >= 0x09E6u && cp <= 0x09EFu)
        return C_DIGIT;
    if ((cp >= 0x0985u && cp <= 0x0994u) ||
        (cp >= 0x09E0u && cp <= 0x09E1u))
        return C_INDEP_VOWEL;
    if (is_consonant(cp))
        return C_CONSONANT;
    if (is_vowel_sign(cp))
        return C_VOWEL_SIGN;
    if (cp == 0x09CDu)
        return C_VIRAMA;
    if (cp == 0x09BCu)
        return C_NUKTA;
    if (cp >= 0x0981u && cp <= 0x0983u)
        return C_NASAL;
    return C_OTHER;
}

static int is_dependent(enum cat c)
{
    return c == C_VOWEL_SIGN || c == C_VIRAMA || c == C_NUKTA ||
           c == C_NASAL;
}

/* Decode one UTF-8 codepoint. Returns bytes consumed, or 0 if the
 * sequence is invalid (stray continuation, truncated, overlong,
 * surrogate, or above U+10FFFF). */
static size_t decode(const unsigned char *s, size_t len, uint32_t *cp)
{
    uint32_t v;
    size_t need, i;
    if (len == 0)
        return 0;
    if (s[0] < 0x80u) {
        *cp = s[0];
        return 1;
    }
    if ((s[0] & 0xE0u) == 0xC0u) {
        need = 2;
        v = s[0] & 0x1Fu;
    } else if ((s[0] & 0xF0u) == 0xE0u) {
        need = 3;
        v = s[0] & 0x0Fu;
    } else if ((s[0] & 0xF8u) == 0xF0u) {
        need = 4;
        v = s[0] & 0x07u;
    } else {
        return 0;
    }
    if (len < need)
        return 0;
    for (i = 1; i < need; i++) {
        if ((s[i] & 0xC0u) != 0x80u)
            return 0;
        v = (v << 6) | (s[i] & 0x3Fu);
    }
    if ((need == 2 && v < 0x80u) || (need == 3 && v < 0x800u) ||
        (need == 4 && v < 0x10000u) || v > 0x10FFFFu ||
        (v >= 0xD800u && v <= 0xDFFFu))
        return 0;
    *cp = v;
    return need;
}

static unsigned classify(const char *row)
{
    const unsigned char *s = (const unsigned char *)row;
    size_t len = strlen(row), pos = 0;
    enum cat prev = C_START;
    unsigned flags = F_OK;

    while (pos < len) {
        uint32_t cp;
        size_t used = decode(s + pos, len - pos, &cp);
        enum cat cur;
        if (used == 0)
            return flags | F_BAD_UTF8;
        pos += used;
        if (cp == 0x200Cu || cp == 0x200Du)
            continue; /* ZWNJ/ZWJ transparent to the base check */
        cur = category(cp);

        if (prev == C_VIRAMA &&
            (cur == C_SPACE || cur == C_PUNCT))
            flags |= F_TRAILING_VIRAMA;

        if (is_dependent(cur)) {
            if (prev == C_START || prev == C_SPACE ||
                prev == C_PUNCT || prev == C_DIGIT ||
                prev == C_INDEP_VOWEL || prev == C_OTHER) {
                flags |= F_ORPHAN_SIGN;
            } else if (cur == C_VOWEL_SIGN) {
                if (prev != C_CONSONANT && prev != C_NUKTA)
                    flags |= F_BAD_SEQUENCE;
            } else if (cur == C_VIRAMA) {
                if (prev != C_CONSONANT && prev != C_NUKTA)
                    flags |= F_BAD_SEQUENCE;
            } else if (cur == C_NUKTA) {
                if (prev != C_CONSONANT)
                    flags |= F_BAD_SEQUENCE;
            } else { /* C_NASAL */
                if (prev != C_CONSONANT && prev != C_NUKTA &&
                    prev != C_VOWEL_SIGN)
                    flags |= F_BAD_SEQUENCE;
            }
        } else if (prev == C_VIRAMA && cur != C_CONSONANT &&
                   cur != C_SPACE && cur != C_PUNCT) {
            /* Virama must land on a consonant: independent vowel,
             * digit or other letter after it breaks the conjunct. */
            flags |= F_BAD_SEQUENCE;
        }
        prev = cur;
    }
    if (prev == C_VIRAMA)
        flags |= F_TRAILING_VIRAMA;
    return flags;
}

struct fixture {
    const char *row;
    unsigned want;
};

static const struct fixture fixtures[] = {
    /* OK: valid bases, chains and conjuncts. */
    { "আমি বই পড়ি।", F_OK },
    { "ক্ষমা", F_OK },
    { "কাঁচ", F_OK },
    { "বাংলা", F_OK },
    { "দুঃখ", F_OK },
    { "স্ত্রী", F_OK },
    { "ড়া", F_OK },
    { "I read a book.", F_OK },
    /* ORPHAN_SIGN: dependent sign with no consonant base. */
    { "ামি", F_ORPHAN_SIGN },
    { "আমি ি", F_ORPHAN_SIGN },
    { "বই।া", F_ORPHAN_SIGN },
    { "1া", F_ORPHAN_SIGN },
    { "আা", F_ORPHAN_SIGN },
    { "্ক", F_ORPHAN_SIGN },
    { "ক ়", F_ORPHAN_SIGN },
    /* BAD_SEQUENCE: sign after an incompatible sign. */
    { "কাা", F_BAD_SEQUENCE },
    { "ক্া", F_BAD_SEQUENCE },
    { "কা়", F_BAD_SEQUENCE },
    { "কাঁঁ", F_BAD_SEQUENCE },
    { "কা্ক", F_BAD_SEQUENCE },
    { "ক্অ", F_BAD_SEQUENCE },
    /* TRAILING_VIRAMA: conjunct never lands. */
    { "ক্", F_TRAILING_VIRAMA },
    { "ক্।", F_TRAILING_VIRAMA },
    { "ক্ ক", F_TRAILING_VIRAMA },
    /* BAD_UTF8: refused, never guessed. */
    { "\xE0\xA7", F_BAD_UTF8 },
    { "ক\xFF", F_BAD_UTF8 },
};

int main(void)
{
    size_t i, n = sizeof fixtures / sizeof fixtures[0];
    size_t ok = 0, orphan = 0, bad_seq = 0, trailing = 0, bad_utf8 = 0;
    int failures = 0;

    for (i = 0; i < n; i++) {
        unsigned got = classify(fixtures[i].row);
        if (got != fixtures[i].want) {
            printf("FAIL fixture %zu: got %u want %u\n", i, got,
                   fixtures[i].want);
            failures++;
        }
        if (fixtures[i].want == F_OK)
            ok++;
        if (fixtures[i].want & F_ORPHAN_SIGN)
            orphan++;
        if (fixtures[i].want & F_BAD_SEQUENCE)
            bad_seq++;
        if (fixtures[i].want & F_TRAILING_VIRAMA)
            trailing++;
        if (fixtures[i].want & F_BAD_UTF8)
            bad_utf8++;
    }

    /* Locked counts: a fixture edit must update these on purpose. */
    if (n != 26 || ok != 8 || orphan != 7 || bad_seq != 6 ||
        trailing != 3 || bad_utf8 != 2) {
        printf("FAIL locked counts total=%zu ok=%zu orphan=%zu "
               "bad_seq=%zu trailing=%zu bad_utf8=%zu\n",
               n, ok, orphan, bad_seq, trailing, bad_utf8);
        failures++;
    }

    /* Must-reject / must-accept controls beyond the fixture table. */
    if (classify("") != F_OK)
        failures++;
    if (classify("ক") != F_OK)
        failures++;
    if (classify("ং") != F_ORPHAN_SIGN)
        failures++;
    if (classify("কং্") != (F_BAD_SEQUENCE | F_TRAILING_VIRAMA))
        failures++;

    if (failures != 0) {
        printf("orphan-sign-gate-data08: %d failure(s)\n", failures);
        return 1;
    }
    printf("orphan-sign-gate-data08: total=%zu ok=%zu orphan=%zu "
           "bad_seq=%zu trailing=%zu bad_utf8=%zu\n",
           n, ok, orphan, bad_seq, trailing, bad_utf8);
    return 0;
}
