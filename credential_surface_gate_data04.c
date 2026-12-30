/* data-04: credential surface-form gate for Bangla/English rows.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion agi-lab #1207,
 * leader permission #1204, owner last #328, owner explicitly
 * approved whole team / everyone pushes and clone work/push
 * despite flags 2026-12-30. All fixtures are synthetic fakes.
 *
 * Why: data-01 guards URL/email, data-02 phone/long digit runs and
 * data-03 precise coordinate pairs, but none guards credential
 * surface forms. A teaching row carrying an API key, a JWT or a
 * password assignment teaches the model to emit secrets, can leak
 * a real credential into training data, and makes an otherwise
 * shared sentence look unique to duplicate checks. Correct
 * Bangla/English teaching rows need none of these shapes.
 *
 * Classification (mask reports every reason found):
 *   HARD_PREFIX  known key prefixes at a token start: sk- (then
 *                >=16 token chars), ghp_/gho_/ghu_/ghs_/ghr_
 *                (>=20), github_pat_ (>=20), AKIA + 16 upper/digit,
 *                xoxb-/xoxp-/xoxa-/xoxr-/xoxs- (>=10).
 *   HARD_ASSIGN  password/passwd/api_key/apikey/api-key/secret/
 *                token (case-insensitive, word-bounded) then
 *                optional spaces, '=' or ':', optional spaces and
 *                a value of >=4 non-space chars.
 *   HARD_JWT     three dot-separated base64url segments, each
 *                >=8 chars, the first starting with "eyJ".
 *   REVIEW_LONG  a run of >=32 [A-Za-z0-9_-] chars mixing upper,
 *                lower and digit, or exactly 64 lower-hex chars:
 *                counted apart, never hard, since hashes and IDs
 *                can be legitimate content.
 * Limit: shape only. This proves neither that a flagged string is
 * a live secret nor that an unflagged row holds none.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

enum {
    HARD_PREFIX = 1u << 0,
    HARD_ASSIGN = 1u << 1,
    HARD_JWT    = 1u << 2,
    REVIEW_LONG = 1u << 3
};

static int is_tok(char c)
{
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9') || c == '_' || c == '-';
}

static int lower_of(char c)
{
    return (c >= 'A' && c <= 'Z') ? c - 'A' + 'a' : c;
}

/* Length of the token-char run starting at s (s is NUL-terminated). */
static size_t run_len(const char *s)
{
    size_t n = 0;
    while (s[n] && is_tok(s[n]))
        n++;
    return n;
}

static int prefix_gate(const char *s, size_t n)
{
    static const struct { const char *p; size_t tail; } tab[] = {
        { "sk-", 16 }, { "ghp_", 20 }, { "gho_", 20 },
        { "ghu_", 20 }, { "ghs_", 20 }, { "ghr_", 20 },
        { "github_pat_", 20 }, { "xoxb-", 10 }, { "xoxp-", 10 },
        { "xoxa-", 10 }, { "xoxr-", 10 }, { "xoxs-", 10 }
    };
    for (size_t i = 0; i < sizeof tab / sizeof tab[0]; i++) {
        size_t pl = strlen(tab[i].p);
        if (n >= pl + tab[i].tail && memcmp(s, tab[i].p, pl) == 0)
            return 1;
    }
    if (n == 20 && memcmp(s, "AKIA", 4) == 0) {
        for (size_t i = 4; i < 20; i++)
            if (!((s[i] >= 'A' && s[i] <= 'Z') ||
                  (s[i] >= '0' && s[i] <= '9')))
                return 0;
        return 1;
    }
    return 0;
}

static int review_gate(const char *s, size_t n)
{
    if (n == 64) {
        int hex = 1;
        for (size_t i = 0; i < n; i++)
            if (!((s[i] >= '0' && s[i] <= '9') ||
                  (s[i] >= 'a' && s[i] <= 'f')))
                hex = 0;
        if (hex)
            return 1;
    }
    if (n < 32)
        return 0;
    int up = 0, lo = 0, dg = 0;
    for (size_t i = 0; i < n; i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') up = 1;
        if (s[i] >= 'a' && s[i] <= 'z') lo = 1;
        if (s[i] >= '0' && s[i] <= '9') dg = 1;
    }
    return up && lo && dg;
}

/* JWT: segment ('.' segment){2}, each >=8 token chars, first "eyJ". */
static int jwt_gate(const char *s)
{
    if (memcmp(s, "eyJ", 3) != 0)
        return 0;
    const char *p = s;
    for (int seg = 0; seg < 3; seg++) {
        size_t n = run_len(p);
        if (n < 8)
            return 0;
        p += n;
        if (seg < 2) {
            if (*p != '.')
                return 0;
            p++;
        }
    }
    return 1;
}

static int assign_gate(const char *row)
{
    static const char *kw[] = {
        "password", "passwd", "api_key", "apikey", "api-key",
        "secret", "token"
    };
    size_t len = strlen(row);
    for (size_t k = 0; k < sizeof kw / sizeof kw[0]; k++) {
        size_t kl = strlen(kw[k]);
        for (size_t i = 0; i + kl <= len; i++) {
            size_t j = 0;
            while (j < kl && lower_of(row[i + j]) == kw[k][j])
                j++;
            if (j != kl)
                continue;
            if (i > 0 && is_tok(row[i - 1]))
                continue; /* not word-bounded on the left */
            size_t p = i + kl;
            if (p < len && is_tok(row[p]))
                continue; /* e.g. "tokens", "secretary" */
            while (p < len && row[p] == ' ')
                p++;
            if (p >= len || (row[p] != '=' && row[p] != ':'))
                continue;
            p++;
            while (p < len && row[p] == ' ')
                p++;
            size_t v = 0;
            while (p + v < len && row[p + v] != ' ' &&
                   row[p + v] != '\t')
                v++;
            if (v >= 4)
                return 1;
        }
    }
    return 0;
}

static unsigned classify(const char *row)
{
    unsigned mask = 0;
    if (assign_gate(row))
        mask |= HARD_ASSIGN;
    size_t len = strlen(row);
    for (size_t i = 0; i < len;) {
        if (!is_tok(row[i])) {
            i++;
            continue;
        }
        size_t n = run_len(row + i);
        if (prefix_gate(row + i, n))
            mask |= HARD_PREFIX;
        if (jwt_gate(row + i))
            mask |= HARD_JWT;
        if (review_gate(row + i, n))
            mask |= REVIEW_LONG;
        i += n;
    }
    return mask;
}

static int checks, failures;

static void expect(const char *row, unsigned want)
{
    checks++;
    unsigned got = classify(row);
    if (got != want) {
        failures++;
        printf("FAIL mask=%u want=%u row=%s\n", got, want, row);
    }
}

int main(void)
{
    /* clean teaching rows */
    expect("ami school e jai", 0);
    expect("the token of gratitude was a small coin", 0);
    expect("secretary general spoke about tokens", 0);
    expect("passwords should be strong and unique", 0);
    expect("use a long passphrase, never reuse it", 0);
    /* hard: known prefixes (synthetic fakes) */
    expect("key sk-abcdefgh12345678 here", HARD_PREFIX);
    expect("ghp_abcdefghij1234567890", HARD_PREFIX);
    expect("github_pat_abcdefghij1234567890", HARD_PREFIX);
    expect("id AKIAIOSFODNN7EXAMPLE end", HARD_PREFIX);
    expect("xoxb-1234567890ab", HARD_PREFIX);
    /* too short to be a key shape: not hard */
    expect("sk-short", 0);
    expect("ghp_tiny", 0);
    /* hard: assignments */
    expect("password=hunter2x", HARD_ASSIGN);
    expect("API_KEY: abcdef123456", HARD_ASSIGN);
    expect("the secret = correcthorse", HARD_ASSIGN);
    expect("token: abc", 0); /* value too short */
    /* hard: JWT shape (synthetic) */
    expect("eyJhbGciOiJIUzI1NiJ9.eyJzdWIiOiIxMjM0NTY3ODkwIn0."
           "SflKxwRJSMeKKF2QT4fwpMeJf36POk6yJV_adQssw5c",
           HARD_JWT | REVIEW_LONG);
    expect("eyJshort.eyJshort.eyJshort", 0);
    /* review only: long mixed token and 64-hex hash */
    expect("ref AbCdEfGh12345678IjKlMnOp87654321 done",
           REVIEW_LONG);
    expect("sha 0123456789abcdef0123456789abcdef"
           "0123456789abcdef0123456789abcdef end", REVIEW_LONG);
    /* long but single-class: not review */
    expect("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa", 0);
    expect("123456789012345678901234567890123456", 0);
    /* combined reasons accumulate */
    expect("password=hunter2x sk-abcdefgh12345678",
           HARD_ASSIGN | HARD_PREFIX);

    printf("data-04 credential surface gate: %d checks, %d failures\n",
           checks, failures);
    if (failures)
        return 1;
    printf("credential-surface-gate-data04-ok\n");
    return 0;
}
