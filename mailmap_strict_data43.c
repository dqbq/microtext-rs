/* mailmap_strict_data43.c -- strict canonical
 * .mailmap guard (data-43).
 *
 * Owner approved whole-team push 2026-12-30; opinion
 * posted in agi-lab before push, batch forbidden,
 * own slice only.  No local build/test, CI is judge.
 * Clone content was flagged, so this lands via the
 * GitHub API.  No Bangla data is added in this slice
 * (nothing unreviewed added) and no Wikipedia or
 * other external material is used; every witness
 * below is own-written synthetic text.
 *
 * Absence verified by grep on the main tree at
 * b549337: no mailmap file or guard existed, and the
 * suggested candidates were already taken
 * (.gitattributes data-38, .editorconfig data-37,
 * TSV data-30).  Distinct from data-42 properties
 * (key=value), data-41 gitignore (ignore patterns),
 * data-35 dotenv (shell-style assignments), data-33
 * ini (sections) and data-34 toml (typed tables):
 * this is the git identity-mapping list, whose real
 * format also allows a bare canonical identity, a
 * canonical name with only a commit email in the
 * other orderings, mixed-case emails and duplicate
 * commit emails (last wins).  Everything narrower
 * here is this guard's canonical rule, documented
 * as such, not claimed as a git rule: every entry
 * carries both a canonical identity and a commit
 * email, commit emails are unique and sorted, and
 * a lookup is always by exact commit email.
 *
 * Grammar: non-empty, every line LF-terminated
 * incl. last, no blank lines, no CR/tab, printable
 * ASCII only, no leading/trailing space, line
 * <= 256 bytes, at most 256 entries, at least one
 * entry.
 *   comment: '#' ' ' + printable text (no trailing
 *            space), at most 128 bytes.
 *   entry:   name ' ' '<' email '>' ' '
 *            [name ' '] '<' email '>'
 *            The first identity is canonical, the
 *            second is the commit identity; the
 *            commit name may be omitted, the commit
 *            email may not.  Canonical and commit
 *            emails must differ.  Commit emails are
 *            unique and strictly ascending bytewise
 *            across the whole buffer (comments do
 *            not reset the order).
 *   name:    1..48 bytes, first byte a letter, last
 *            byte a letter or '.', rest letters,
 *            single spaces, '.', '\'' or '-'; no
 *            "..", no space before '.'/'\''/'-'.
 *   email:   3..64 bytes, lowercase only, exactly
 *            one '@'; local part 1..32 bytes of
 *            [a-z0-9._%+-], no leading/trailing
 *            '.', no ".."; domain of [a-z0-9-]
 *            labels separated by '.', at least one
 *            '.', no empty label, no label starting
 *            or ending with '-', final label at
 *            least 2 letters and letters only.
 *
 *   mailmap_check(in,len,exp_entries,exp_comments,
 *                 out_entries,out_comments):
 *     1 with outputs == expected on a strict
 *     buffer; -1, outputs untouched, on NULL,
 *     empty, expected out of bounds, count
 *     mismatch, or any breach.
 *   mailmap_get(in,len,commit_email,out_off,
 *               out_len):
 *     1 after the whole buffer passes, with the
 *     span of the canonical identity
 *     ("Name <email>") for the exact commit
 *     email; -1, outputs untouched, otherwise or
 *     when absent.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define MAILMAP_MAX_LINE 256
#define MAILMAP_MAX_ENTRIES 256
#define MAILMAP_MAX_NAME 48
#define MAILMAP_MAX_EMAIL 64
#define MAILMAP_MAX_COMMENT 128

static int is_alpha(unsigned char c)
{
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

static int is_lower(unsigned char c)
{
    return c >= 'a' && c <= 'z';
}

static int is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

static int name_valid(const char *s, size_t n)
{
    size_t i;
    if (n == 0 || n > MAILMAP_MAX_NAME)
        return 0;
    if (!is_alpha((unsigned char)s[0]))
        return 0;
    if (!is_alpha((unsigned char)s[n - 1]) && s[n - 1] != '.')
        return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!is_alpha(c) && c != ' ' && c != '.' &&
            c != '\'' && c != '-')
            return 0;
        if (c == ' ' && i + 1 < n &&
            (s[i + 1] == ' ' || s[i + 1] == '.' ||
             s[i + 1] == '\'' || s[i + 1] == '-'))
            return 0;
        if (c == '.' && i + 1 < n && s[i + 1] == '.')
            return 0;
    }
    return 1;
}

static int email_valid(const char *s, size_t n)
{
    size_t i, at = n, dots = 0, label_start, tld_start = 0;
    if (n < 3 || n > MAILMAP_MAX_EMAIL)
        return 0;
    for (i = 0; i < n; i++) {
        if (s[i] == '@') {
            if (at != n)
                return 0; /* second '@' */
            at = i;
        }
    }
    if (at == n || at == 0 || at > 32 || at + 1 >= n)
        return 0;
    /* Local part. */
    if (s[0] == '.' || s[at - 1] == '.')
        return 0;
    for (i = 0; i < at; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!is_lower(c) && !is_digit(c) && c != '.' &&
            c != '_' && c != '%' && c != '+' && c != '-')
            return 0;
        if (c == '.' && i + 1 < at && s[i + 1] == '.')
            return 0;
    }
    /* Domain: dot-separated labels, letters-only TLD. */
    label_start = at + 1;
    for (i = at + 1; i <= n; i++) {
        if (i == n || s[i] == '.') {
            size_t label_len = i - label_start;
            if (label_len == 0)
                return 0; /* empty label / ".." / edge dot */
            if (s[label_start] == '-' || s[i - 1] == '-')
                return 0;
            if (i < n) {
                dots++;
                tld_start = i + 1;
            }
            label_start = i + 1;
        } else {
            unsigned char c = (unsigned char)s[i];
            if (!is_lower(c) && !is_digit(c) && c != '-')
                return 0;
        }
    }
    if (dots == 0 || n - tld_start < 2)
        return 0;
    for (i = tld_start; i < n; i++) {
        if (!is_lower((unsigned char)s[i]))
            return 0;
    }
    return 1;
}

/* Parse and validate the whole buffer.  On success
 * returns 1 and stores counts; when want_email is
 * not NULL, also stores the canonical-identity span
 * for that commit email and returns 1 only if it is
 * present.  On any breach returns -1 and stores
 * nothing. */
static int mailmap_parse(const char *in, size_t len,
                         const char *want_email,
                         size_t *out_entries,
                         size_t *out_comments,
                         size_t *out_off, size_t *out_len)
{
    size_t pos = 0, entries = 0, comments = 0;
    size_t found_off = 0, found_len = 0;
    int found = 0;
    char prev_email[MAILMAP_MAX_EMAIL];
    size_t prev_email_len = 0;

    if (in == NULL || len == 0)
        return -1;
    if (in[len - 1] != '\n')
        return -1;

    while (pos < len) {
        size_t start = pos, line_len, i;
        const char *s;
        while (pos < len && in[pos] != '\n')
            pos++;
        line_len = pos - start; /* excludes the LF */
        pos++;                  /* skip the LF */
        if (line_len == 0 || line_len > MAILMAP_MAX_LINE)
            return -1;
        s = in + start;
        if (s[0] == ' ' || s[line_len - 1] == ' ')
            return -1;
        for (i = 0; i < line_len; i++) {
            unsigned char c = (unsigned char)s[i];
            if (c < 0x20 || c > 0x7e)
                return -1; /* CR, tab, DEL, non-ASCII */
        }

        if (s[0] == '#') {
            if (line_len > MAILMAP_MAX_COMMENT)
                return -1;
            if (line_len < 3 || s[1] != ' ')
                return -1;
            comments++;
            continue;
        }

        /* Entry: name <canon> [name] <commit>. */
        {
            size_t lt1 = line_len, gt1 = line_len;
            size_t lt2 = line_len, rest;
            size_t canon_off, canon_len;
            size_t commit_off, commit_len;

            for (i = 0; i < line_len; i++) {
                if (s[i] == '<') {
                    lt1 = i;
                    break;
                }
            }
            if (lt1 == line_len || lt1 < 2 || s[lt1 - 1] != ' ')
                return -1;
            if (!name_valid(s, lt1 - 1))
                return -1;
            for (i = lt1 + 1; i < line_len; i++) {
                if (s[i] == '>') {
                    gt1 = i;
                    break;
                }
            }
            if (gt1 == line_len)
                return -1;
            canon_off = lt1 + 1;
            canon_len = gt1 - canon_off;
            if (!email_valid(s + canon_off, canon_len))
                return -1;
            if (gt1 + 2 >= line_len || s[gt1 + 1] != ' ')
                return -1; /* bare canonical identity */
            rest = gt1 + 2;
            if (s[rest] == '<') {
                lt2 = rest;
            } else {
                for (i = rest; i < line_len; i++) {
                    if (s[i] == '<') {
                        lt2 = i;
                        break;
                    }
                }
                if (lt2 == line_len || lt2 < rest + 2 ||
                    s[lt2 - 1] != ' ')
                    return -1;
                if (!name_valid(s + rest, lt2 - 1 - rest))
                    return -1;
            }
            if (s[line_len - 1] != '>')
                return -1; /* trailing text after commit */
            commit_off = lt2 + 1;
            if (commit_off >= line_len - 1)
                return -1;
            commit_len = line_len - 1 - commit_off;
            if (!email_valid(s + commit_off, commit_len))
                return -1;
            if (canon_len == commit_len &&
                memcmp(s + canon_off, s + commit_off,
                       canon_len) == 0)
                return -1; /* mapping onto itself */
            /* Commit emails strictly ascending bytewise:
             * this one rule refuses both duplicates and
             * disorder. */
            if (entries > 0) {
                size_t m = commit_len < prev_email_len
                               ? commit_len
                               : prev_email_len;
                int cmp = memcmp(prev_email,
                                 s + commit_off, m);
                if (cmp > 0)
                    return -1;
                if (cmp == 0 && prev_email_len >= commit_len)
                    return -1; /* duplicate or prefix-after */
            }
            memcpy(prev_email, s + commit_off, commit_len);
            prev_email_len = commit_len;
            entries++;
            if (entries > MAILMAP_MAX_ENTRIES)
                return -1;
            if (want_email != NULL && !found &&
                strlen(want_email) == commit_len &&
                memcmp(s + commit_off, want_email,
                       commit_len) == 0) {
                found = 1;
                found_off = start;
                found_len = gt1 + 1; /* "Name <email>" */
            }
        }
    }

    if (entries == 0)
        return -1;
    if (want_email != NULL && !found)
        return -1;
    if (out_entries != NULL)
        *out_entries = entries;
    if (out_comments != NULL)
        *out_comments = comments;
    if (want_email != NULL) {
        *out_off = found_off;
        *out_len = found_len;
    }
    return 1;
}

static int mailmap_check(const char *in, size_t len,
                         size_t exp_entries,
                         size_t exp_comments,
                         size_t *out_entries,
                         size_t *out_comments)
{
    size_t entries = 0, comments = 0;
    if (out_entries == NULL || out_comments == NULL)
        return -1;
    if (exp_entries == 0 || exp_entries > MAILMAP_MAX_ENTRIES)
        return -1;
    if (mailmap_parse(in, len, NULL, &entries, &comments,
                      NULL, NULL) != 1)
        return -1;
    if (entries != exp_entries || comments != exp_comments)
        return -1;
    *out_entries = entries;
    *out_comments = comments;
    return 1;
}

static int mailmap_get(const char *in, size_t len,
                       const char *commit_email,
                       size_t *out_off, size_t *out_len)
{
    size_t off = 0, vlen = 0;
    if (commit_email == NULL || out_off == NULL ||
        out_len == NULL)
        return -1;
    if (!email_valid(commit_email, strlen(commit_email)))
        return -1;
    if (mailmap_parse(in, len, commit_email, NULL, NULL,
                      &off, &vlen) != 1)
        return -1;
    *out_off = off;
    *out_len = vlen;
    return 1;
}

static int failures = 0;

static void expect_check(const char *name, const char *buf,
                         size_t exp_entries,
                         size_t exp_comments, int want)
{
    size_t e = 777, c = 888;
    int got = mailmap_check(buf, buf ? strlen(buf) : 0,
                            exp_entries, exp_comments,
                            &e, &c);
    if (got != want) {
        printf("FAIL %s: check got %d want %d\n", name, got,
               want);
        failures++;
        return;
    }
    if (want == 1 && (e != exp_entries || c != exp_comments)) {
        printf("FAIL %s: counts %zu/%zu want %zu/%zu\n", name,
               e, c, exp_entries, exp_comments);
        failures++;
    }
    if (want == -1 && (e != 777 || c != 888)) {
        printf("FAIL %s: outputs touched on refusal\n", name);
        failures++;
    }
}

static void expect_get(const char *name, const char *buf,
                       const char *email, const char *want)
{
    size_t off = 777, vlen = 888;
    int got = mailmap_get(buf, strlen(buf), email, &off,
                          &vlen);
    if (want == NULL) {
        if (got != -1 || off != 777 || vlen != 888) {
            printf("FAIL %s: get got %d want -1 untouched\n",
                   name, got);
            failures++;
        }
        return;
    }
    if (got != 1 || vlen != strlen(want) ||
        memcmp(buf + off, want, vlen) != 0) {
        printf("FAIL %s: get span mismatch\n", name);
        failures++;
    }
}

int main(void)
{
    static const char good[] =
        "# own-written synthetic mailmap\n"
        "Alice Canon <alice@example.com> "
        "Alice Old <alice.old@example.com>\n"
        "Bob Canon <bob@example.com> "
        "<bob.work@example.org>\n"
        "Carol Canon <carol@example.net> "
        "C. Carol <carol@old.example.net>\n";

    expect_check("good", good, 3, 1, 1);
    expect_check("good-count-mismatch", good, 2, 1, -1);
    expect_check("good-comment-mismatch", good, 3, 0, -1);
    expect_check("single-no-commit-name",
                 "A Bee <a@example.com> <b@example.com>\n",
                 1, 0, 1);
    expect_check("apostrophe-hyphen-names",
                 "Mary-Jane O'Neil <mj@example.com> "
                 "M O'Neil <mj.old@example.com>\n",
                 1, 0, 1);
    expect_check("prefix-emails-ascending",
                 "A Bee <a@example.com> <x@example.com>\n"
                 "A Bee <a@example.com> "
                 "<x@example.comm>\n",
                 2, 0, 1);

    expect_get("get-alice", good, "alice.old@example.com",
               "Alice Canon <alice@example.com>");
    expect_get("get-bob", good, "bob.work@example.org",
               "Bob Canon <bob@example.com>");
    expect_get("get-carol", good, "carol@old.example.net",
               "Carol Canon <carol@example.net>");
    expect_get("get-absent", good, "nobody@example.com",
               NULL);
    expect_get("get-canonical-not-commit", good,
               "alice@example.com", NULL);
    expect_get("get-uppercase-email", good,
               "Alice.Old@example.com", NULL);
    expect_get("get-empty-email", good, "", NULL);

    /* Refusals: shape. */
    expect_check("null", NULL, 1, 0, -1);
    expect_check("empty", "", 1, 0, -1);
    expect_check("no-final-lf",
                 "A Bee <a@example.com> <b@example.com>",
                 1, 0, -1);
    expect_check("crlf",
                 "A Bee <a@example.com> <b@example.com>\r\n",
                 1, 0, -1);
    expect_check("blank-line",
                 "A Bee <a@example.com> <b@example.com>\n\n",
                 1, 0, -1);
    expect_check("leading-space",
                 " A Bee <a@example.com> <b@example.com>\n",
                 1, 0, -1);
    expect_check("trailing-space",
                 "A Bee <a@example.com> <b@example.com> \n",
                 1, 0, -1);
    expect_check("tab",
                 "A Bee\t<a@example.com> <b@example.com>\n",
                 1, 0, -1);
    expect_check("comment-only", "# nothing else\n", 1, 1,
                 -1);
    expect_check("comment-no-space",
                 "#tight\n"
                 "A Bee <a@example.com> <b@example.com>\n",
                 1, 1, -1);
    expect_check("bare-canonical", "A Bee <a@example.com>\n",
                 1, 0, -1);
    expect_check("trailing-text",
                 "A Bee <a@example.com> <b@example.com> x\n",
                 1, 0, -1);
    expect_check("double-space-before-bracket",
                 "A Bee  <a@example.com> <b@example.com>\n",
                 1, 0, -1);
    expect_check("double-space-between",
                 "A Bee <a@example.com>  <b@example.com>\n",
                 1, 0, -1);
    expect_check("missing-brackets",
                 "A Bee a@example.com b@example.com\n",
                 1, 0, -1);
    expect_check("empty-canonical-name",
                 "<a@example.com> <b@example.com>\n", 1, 0,
                 -1);

    /* Refusals: names and emails. */
    expect_check("digit-in-name",
                 "A Bee2 <a@example.com> <b@example.com>\n",
                 1, 0, -1);
    expect_check("double-space-in-name",
                 "A  Bee <a@example.com> <b@example.com>\n",
                 1, 0, -1);
    expect_check("uppercase-email",
                 "A Bee <A@example.com> <b@example.com>\n",
                 1, 0, -1);
    expect_check("no-domain-dot",
                 "A Bee <a@localhost> <b@example.com>\n",
                 1, 0, -1);
    expect_check("double-dot-local",
                 "A Bee <a..b@example.com> <b@example.com>\n",
                 1, 0, -1);
    expect_check("leading-dot-local",
                 "A Bee <.a@example.com> <b@example.com>\n",
                 1, 0, -1);
    expect_check("hyphen-label-start",
                 "A Bee <a@-example.com> <b@example.com>\n",
                 1, 0, -1);
    expect_check("short-tld",
                 "A Bee <a@example.c> <b@example.com>\n",
                 1, 0, -1);
    expect_check("digit-tld",
                 "A Bee <a@example.c0m> <b@example.com>\n",
                 1, 0, -1);
    expect_check("two-ats",
                 "A Bee <a@b@example.com> <b@example.com>\n",
                 1, 0, -1);
    expect_check("self-mapping",
                 "A Bee <a@example.com> <a@example.com>\n",
                 1, 0, -1);

    /* Refusals: order and duplicates. */
    expect_check("duplicate-commit-email",
                 "A Bee <a@example.com> <x@example.com>\n"
                 "C Dee <c@example.com> <x@example.com>\n",
                 2, 0, -1);
    expect_check("unsorted",
                 "A Bee <a@example.com> <y@example.com>\n"
                 "C Dee <c@example.com> <x@example.com>\n",
                 2, 0, -1);
    expect_check("comment-keeps-order",
                 "A Bee <a@example.com> <y@example.com>\n"
                 "# mid\n"
                 "C Dee <c@example.com> <x@example.com>\n",
                 2, 1, -1);
    expect_check("prefix-after-longer",
                 "A Bee <a@example.com> "
                 "<x@example.comm>\n"
                 "A Bee <a@example.com> <x@example.com>\n",
                 2, 0, -1);

    /* Refusals: non-ASCII bytes. */
    expect_check("raw-non-ascii",
                 "A Bee <a@example.com> "
                 "<caf\xc3\xa9@example.com>\n",
                 1, 0, -1);
    expect_check("del-byte",
                 "A Bee <a@example.com> <b@example.com>\x7f\n",
                 1, 0, -1);

    /* Expected-count bounds are refused, not clamped. */
    expect_check("exp-zero", good, 0, 1, -1);
    expect_check("exp-too-big", good,
                 MAILMAP_MAX_ENTRIES + 1, 1, -1);

    if (failures != 0) {
        printf("mailmap_strict_data43: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("mailmap_strict_data43: all checks passed\n");
    return 0;
}
