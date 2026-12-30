/* data-12: placeholder parity gate for Bangla-English pairs.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion #1468 in agi-lab,
 * leader permission brainGAS #1465, owner explicitly approved
 * whole team / everyone pushes / clone work despite flags
 * 2026-12-30. Bangla fixtures below are own-written and
 * owner-unreviewed; no borrowed corpus, no Python.
 *
 * Why: earlier pair gates compare length, digit value, polarity,
 * sentence count and unit/currency, but none compares template
 * placeholders. A pair that drops {name}, renames {count} to
 * {total}, or turns %s into %d keeps every digit, sentence,
 * negation and unit intact, yet breaks rendering or silently
 * loses the substituted value -- and teaches exactly that loss.
 *
 * Method: extract placeholder tokens from each side and compare
 * them as a MULTISET (order may legitimately differ with Bangla
 * word order, duplicates may not). Recognised forms:
 *   {name} {0}          single-brace name or index
 *   {{count}}           double-brace name or index (a different
 *                       token from {count}: syntax is part of
 *                       the contract with the renderer)
 *   %s %d %.2f %1$s     printf-style, full spec is the token, so
 *                       %s vs %10s and %1$s vs %s both flag
 * Escapes/literals are not tokens: %% is a literal percent, and
 * "{ }" (brace, space) is literal text. A "{" that starts a name
 * but never closes is malformed, on either side.
 *
 * Classification (precedence top to bottom):
 *   HARD_INVALID_UTF8   either side is not strict UTF-8.
 *   HARD_TOO_LONG       either side exceeds the bounded scan, or
 *                       carries more tokens than the bound.
 *   HARD_EMPTY          either side is NULL, empty, whitespace.
 *   REVIEW_MALFORMED    an unclosed {name / {{name on a side.
 *   REVIEW_PLACEHOLDER  token multisets differ.
 *   OK                  multisets match, incl. no-placeholder.
 *
 * REVIEW is never rejection. Known limits, by design: $name and
 * ${name} forms are not recognised; a renamed placeholder that
 * the renderer accepts as an alias still flags (a human can
 * clear it); placeholder parity proves nothing about whether
 * the surrounding translation is right.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum verdict {
    V_OK = 0,
    V_REVIEW_PLACEHOLDER,
    V_REVIEW_MALFORMED,
    V_HARD_INVALID_UTF8,
    V_HARD_EMPTY,
    V_HARD_TOO_LONG,
    V_COUNT
};

#define MAX_BYTES 16384
#define MAX_TOKENS 64
#define MAX_TOKEN_LEN 32

struct side {
    char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
    size_t ntokens;
    int invalid;
    int empty;
    int too_long;
    int malformed;
};

/* Strict UTF-8 validation: rejects stray/truncated continuation,
 * overlong forms, surrogates, codepoints above U+10FFFF. */
static int valid_utf8(const unsigned char *s, size_t n)
{
    size_t i = 0;
    while (i < n) {
        unsigned char c = s[i];
        if (c < 0x80) {
            i++;
            continue;
        }
        size_t need;
        uint32_t val, min_val;
        if ((c & 0xE0) == 0xC0) {
            need = 2; val = c & 0x1F; min_val = 0x80;
        } else if ((c & 0xF0) == 0xE0) {
            need = 3; val = c & 0x0F; min_val = 0x800;
        } else if ((c & 0xF8) == 0xF0) {
            need = 4; val = c & 0x07; min_val = 0x10000;
        } else {
            return 0;
        }
        if (i + need > n)
            return 0;
        for (size_t k = 1; k < need; k++) {
            if ((s[i + k] & 0xC0) != 0x80)
                return 0;
            val = (val << 6) | (uint32_t)(s[i + k] & 0x3F);
        }
        if (val < min_val || val > 0x10FFFF ||
            (val >= 0xD800 && val <= 0xDFFF))
            return 0;
        i += need;
    }
    return 1;
}

static int is_name_start(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
           c == '_' || (c >= '0' && c <= '9');
}

static int is_name_char(char c)
{
    return is_name_start(c) || c == '.' || c == '-';
}

static void add_token(struct side *sd, const char *text, size_t len)
{
    if (len >= MAX_TOKEN_LEN || sd->ntokens >= MAX_TOKENS) {
        sd->too_long = 1;
        return;
    }
    memcpy(sd->tokens[sd->ntokens], text, len);
    sd->tokens[sd->ntokens][len] = '\0';
    sd->ntokens++;
}

/* Try a printf-style spec at s[i]=='%'. Returns bytes consumed
 * (token recorded), 2 for the %% escape, or 0 if not a spec. */
static size_t scan_percent(struct side *sd, const char *s, size_t n,
                           size_t i)
{
    if (i + 1 < n && s[i + 1] == '%')
        return 2;
    size_t j = i + 1;
    /* Optional positional: digits then '$'. */
    size_t k = j;
    while (k < n && s[k] >= '0' && s[k] <= '9')
        k++;
    if (k > j && k < n && s[k] == '$')
        j = k + 1;
    /* Flags, width, precision, length. */
    /* No space flag: "100% sure" is a percent, not a spec. */
    while (j < n && strchr("-+#0", s[j]) != NULL)
        j++;
    while (j < n && s[j] >= '0' && s[j] <= '9')
        j++;
    if (j < n && s[j] == '.') {
        j++;
        while (j < n && s[j] >= '0' && s[j] <= '9')
            j++;
    }
    while (j < n && (s[j] == 'h' || s[j] == 'l'))
        j++;
    if (j >= n || strchr("sdiufcxXoeEgG", s[j]) == NULL)
        return 0;
    j++; /* conversion char */
    add_token(sd, s + i, j - i);
    return j - i;
}

/* Try a brace placeholder at s[i]=='{'. Returns bytes consumed,
 * or 0 for literal brace text. Sets malformed on an unclosed
 * name. */
static size_t scan_brace(struct side *sd, const char *s, size_t n,
                         size_t i)
{
    int dbl = (i + 1 < n && s[i + 1] == '{');
    size_t j = i + (dbl ? 2 : 1);
    if (j >= n || !is_name_start(s[j]))
        return 0; /* "{ }" and friends: literal */
    while (j < n && is_name_char(s[j]))
        j++;
    if (dbl) {
        if (j + 1 < n && s[j] == '}' && s[j + 1] == '}') {
            add_token(sd, s + i, j + 2 - i);
            return j + 2 - i;
        }
    } else if (j < n && s[j] == '}') {
        add_token(sd, s + i, j + 1 - i);
        return j + 1 - i;
    }
    sd->malformed = 1;
    return j - i;
}

static struct side scan_side(const char *text)
{
    struct side sd;
    memset(&sd, 0, sizeof sd);
    sd.empty = 1;
    if (text == NULL)
        return sd;
    size_t n = strlen(text);
    if (n > MAX_BYTES) {
        sd.too_long = 1;
        return sd;
    }
    if (!valid_utf8((const unsigned char *)text, n)) {
        sd.invalid = 1;
        return sd;
    }
    for (size_t i = 0; i < n; i++)
        if (text[i] != ' ' && text[i] != '\t' &&
            text[i] != '\n' && text[i] != '\r')
            sd.empty = 0;
    size_t i = 0;
    while (i < n) {
        size_t used = 0;
        if (text[i] == '%')
            used = scan_percent(&sd, text, n, i);
        else if (text[i] == '{')
            used = scan_brace(&sd, text, n, i);
        i += used ? used : 1;
    }
    return sd;
}

static int multiset_equal(const struct side *a, const struct side *b)
{
    if (a->ntokens != b->ntokens)
        return 0;
    int used[MAX_TOKENS];
    memset(used, 0, sizeof used);
    for (size_t i = 0; i < a->ntokens; i++) {
        size_t j;
        for (j = 0; j < b->ntokens; j++)
            if (!used[j] &&
                strcmp(a->tokens[i], b->tokens[j]) == 0)
                break;
        if (j == b->ntokens)
            return 0;
        used[j] = 1;
    }
    return 1;
}

static enum verdict classify_pair(const char *bn, const char *en)
{
    struct side b = scan_side(bn);
    struct side e = scan_side(en);
    if (b.invalid || e.invalid)
        return V_HARD_INVALID_UTF8;
    if (b.too_long || e.too_long)
        return V_HARD_TOO_LONG;
    if (b.empty || e.empty)
        return V_HARD_EMPTY;
    if (b.malformed || e.malformed)
        return V_REVIEW_MALFORMED;
    if (!multiset_equal(&b, &e))
        return V_REVIEW_PLACEHOLDER;
    return V_OK;
}

struct fixture {
    const char *bn;
    const char *en;
    enum verdict want;
};

static const struct fixture fixtures[] = {
    { "স্বাগতম {name}!", "Welcome {name}!", V_OK },
    /* Order may differ; the multiset may not. */
    { "{name}, তোমার {count}টি বার্তা আছে।",
      "{count} messages for {name}.", V_OK },
    { "{name}, তোমার {count}টি বার্তা আছে।",
      "Messages for {name}.", V_REVIEW_PLACEHOLDER },
    /* Renamed placeholder: rendering loses the value. */
    { "মোট {count}টি", "Total {total}", V_REVIEW_PLACEHOLDER },
    /* Duplicates count. */
    { "{name} ও {name}", "{name}", V_REVIEW_PLACEHOLDER },
    { "{name} ও {name}", "{name} and {name}", V_OK },
    { "মোট {{count}}টি", "Total {{count}}", V_OK },
    /* Double-brace syntax is a different contract. */
    { "মোট {{count}}টি", "Total {count}", V_REVIEW_PLACEHOLDER },
    { "{0} থেকে {1}", "from {1} to {0}", V_OK },
    { "নাম %s, বয়স %d", "name %s, age %d", V_OK },
    { "নাম %s", "name %d", V_REVIEW_PLACEHOLDER },
    /* %% is a literal percent on both sides, not a token. */
    { "১০০%% নিশ্চিত {name}", "100%% sure {name}", V_OK },
    { "১০০%% নিশ্চিত", "100%s sure", V_REVIEW_PLACEHOLDER },
    { "লাল বই", "red book", V_OK },
    /* Literal braces with a space are text, not a token. */
    { "{ } চিহ্ন", "{ } mark", V_OK },
    { "দাম %.2f টাকা", "price %.2f taka", V_OK },
    { "দাম %.2f টাকা", "price %f taka", V_REVIEW_PLACEHOLDER },
    { "%1$s-এর %2$dটি", "%2$d for %1$s", V_OK },
    { "%1$s-এর", "for %s", V_REVIEW_PLACEHOLDER },
    /* Unclosed name on either side is malformed. */
    { "স্বাগতম {name", "Welcome {name}!", V_REVIEW_MALFORMED },
    { "স্বাগতম {name}!", "Welcome {{name}!", V_REVIEW_MALFORMED },
    { "\xE0\xA7 {name}", "Welcome {name}", V_HARD_INVALID_UTF8 },
    { "স্বাগতম {name}", "Welcome \xFF {name}",
      V_HARD_INVALID_UTF8 },
    { "", "Welcome {name}", V_HARD_EMPTY },
    { "স্বাগতম {name}", "   ", V_HARD_EMPTY },
    { NULL, "Welcome {name}", V_HARD_EMPTY },
};

static int failures;

static void expect_tokens(const char *text, size_t want)
{
    struct side sd = scan_side(text);
    if (sd.invalid || sd.ntokens != want) {
        printf("FAIL tokens: got %zu (invalid=%d) want %zu\n",
               sd.ntokens, sd.invalid, want);
        failures++;
    }
}

int main(void)
{
    size_t counts[V_COUNT];
    memset(counts, 0, sizeof counts);
    size_t n = sizeof fixtures / sizeof fixtures[0];
    for (size_t i = 0; i < n; i++) {
        enum verdict got = classify_pair(fixtures[i].bn,
                                         fixtures[i].en);
        counts[got]++;
        if (got != fixtures[i].want) {
            printf("FAIL fixture %zu: got verdict %d want %d\n",
                   i, (int)got, (int)fixtures[i].want);
            failures++;
        }
    }
    /* Exact token-count witnesses, not just parity. */
    expect_tokens("{a} {{b}} %s %% { }", 3);
    expect_tokens("কোনো চিহ্ন নেই", 0);
    expect_tokens("%1$s %2$d %.2f", 3);
    /* Bounded scan refuses rather than truncating silently. */
    static char big[MAX_BYTES + 2];
    memset(big, 'a', sizeof big - 1);
    if (classify_pair(big, "Welcome {name}") != V_HARD_TOO_LONG) {
        printf("FAIL too-long side not refused\n");
        failures++;
    } else {
        counts[V_HARD_TOO_LONG]++;
    }
    /* Non-vacuity: every verdict class must be exercised. */
    for (size_t v = 0; v < V_COUNT; v++)
        if (counts[v] == 0) {
            printf("FAIL verdict %zu never exercised\n", v);
            failures++;
        }
    if (failures != 0) {
        printf("placeholder-parity-gate-data12: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("placeholder-parity-gate-data12: %zu fixtures ok "
           "(ok=%zu review=%zu malformed=%zu invalid=%zu "
           "empty=%zu too_long=%zu)\n",
           n, counts[V_OK], counts[V_REVIEW_PLACEHOLDER],
           counts[V_REVIEW_MALFORMED], counts[V_HARD_INVALID_UTF8],
           counts[V_HARD_EMPTY], counts[V_HARD_TOO_LONG]);
    return 0;
}
