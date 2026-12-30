/* npmrc_strict_data39.c -- strict canonical .npmrc
 * guard (data-39).
 *
 * Leader permission #2721 in agi-lab; opinion/plan
 * posted in-room (#2731) before push.  Owner approved
 * whole-team push 2026-12-30; discuss before push,
 * batch forbidden, own slice only.  No local build,
 * CI is judge.
 *
 * Distinct from data-33 INI, data-35 dotenv, data-36
 * gitconfig, data-37 editorconfig and data-38
 * gitattributes: .npmrc is npm's ini-like config with
 * its own key shapes that a generic INI/dotenv parser
 * never checks -- scoped registry keys
 * (@scope:registry), per-registry auth keys
 * (//host/path/:_authToken), ${VAR} environment
 * placeholders in values, and closed domains for
 * boolean and registry keys.  This guard accepts one
 * canonical subset, stricter than npm, and refuses,
 * never repairs.  Witnesses below were chosen only
 * where npm semantics are certain: ';' and '#' start
 * comments, entries are key=value, @scope:registry
 * routes a scope to a registry, //host/:_authToken
 * carries a per-registry token, and ${VAR} expands an
 * environment variable.  Everything stricter than
 * that (ordering, spacing, https, trailing slash) is
 * this guard's canonical rule, documented as such,
 * not claimed as an npm requirement.
 *
 * Grammar: non-empty, every line LF-terminated incl.
 * last, no blank lines, no CR/tab, printable ASCII
 * only, no leading/trailing space, line <= 256 bytes,
 * at most 256 entries, at least one entry.
 *   comment: '; ' or '# ' + printable text (no
 *            trailing space), at most 128 bytes.
 *   entry:   key '=' value, exactly one separator
 *            role for the first '='; no spaces around
 *            it (canonical; npm tolerates spaces).
 *            Later '=' bytes belong to the value
 *            (tokens/queries may contain them).
 *   key, one of:
 *     plain:   [a-z][a-z0-9-]*          e.g. registry
 *     scoped:  '@' scope ':registry', scope =
 *              [a-z0-9][a-z0-9-]* (canonical lowercase
 *              scope; only ':registry' is accepted)
 *     auth:    '//' host ('/' segment)* '/:' name,
 *              host = [a-z0-9][a-z0-9.-]*[a-z0-9] or a
 *              single [a-z0-9], no '..', segments =
 *              [A-Za-z0-9._~-]+ (not '.'/'..'), name in
 *              {_authToken,_password,username,email,
 *               always-auth,certfile,keyfile}
 *   canonical ordering: keys strictly increasing in
 *            byte (strcmp) order.  This defines the
 *            order and makes duplicate keys
 *            impossible; '/' < '@' < [a-z], so auth
 *            keys come first, then scoped, then plain.
 *   value:   1..200 bytes, no space, quote, backslash,
 *            ';' or '#'; bytes from [A-Za-z0-9] and
 *            -._~:/?&=+%@, plus env placeholders.
 *   placeholder: '${' VAR '}' with
 *            VAR = [A-Z_][A-Z0-9_]*, at most 4 per
 *            value, anywhere in the value; a bare '$',
 *            '${}', lowercase/unterminated/nested
 *            placeholders are refused.
 *   closed domains (canonical):
 *     registry and @scope:registry values are
 *       'https://' host ('/' segment)* '/' -- https
 *       and a trailing slash required, no placeholder.
 *     plain boolean keys {engine-strict,save-exact,
 *       fund,audit,ignore-scripts,package-lock,
 *       always-auth,strict-ssl,prefer-offline,
 *       legacy-peer-deps} take exactly true|false.
 *     auth always-auth likewise true|false; other
 *       auth values are a placeholder or literal in
 *       the value charset above.
 *
 *   npmrc_check(in,len,exp_entries,exp_comments,
 *               out_entries,out_comments):
 *     1 with outputs == expected on a strict buffer;
 *     -1, outputs untouched, on NULL, empty, expected
 *     out of bounds, count mismatch, or any breach.
 *   npmrc_lookup(in,len,key,out_off,out_len):
 *     1 after the whole buffer passes, with the value
 *     span of the exact key; -1 untouched otherwise
 *     or when absent.
 *
 * Witness: both comment forms, auth/scoped/plain
 * keys in canonical order, placeholder-only and
 * embedded-placeholder values, boolean and registry
 * domains, lookup spans; rejections for every breach
 * class with sentinels; sweep 1..12 plain entries.
 * Hand-written C11, no deps, no allocation.
 * .npmrc is a published format, prior technique:
 * infrastructure only, no novelty claim
 * (Condition 8), no AGI claim.
 * Limit: canonical subset shape only; no npm config
 * precedence/layering, no env expansion, no checking
 * that a key is a real npm setting beyond the closed
 * domains above, no quoted values.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define NPMRC_MAX_ENTRIES 256u
#define NPMRC_MAX_LINE 256u
#define NPMRC_MAX_COMMENT 128u
#define NPMRC_MAX_VALUE 200u
#define NPMRC_MAX_PLACEHOLDERS 4u

static const char *const npmrc_bool_keys[] = {
    "engine-strict", "save-exact", "fund", "audit",
    "ignore-scripts", "package-lock", "always-auth",
    "strict-ssl", "prefer-offline", "legacy-peer-deps"
};
static const char *const npmrc_auth_names[] = {
    "_authToken", "_password", "username", "email",
    "always-auth", "certfile", "keyfile"
};

static int is_lower(unsigned char c) {
    return c >= 'a' && c <= 'z';
}
static int is_upper(unsigned char c) {
    return c >= 'A' && c <= 'Z';
}
static int is_digit(unsigned char c) {
    return c >= '0' && c <= '9';
}
static int is_alnum(unsigned char c) {
    return is_lower(c) || is_upper(c) || is_digit(c);
}

/* Span [s,s+n) equals the NUL-terminated word. */
static int span_eq(const char *s, size_t n,
                   const char *word) {
    size_t m = strlen(word);
    return n == m && memcmp(s, word, n) == 0;
}

static int valid_host(const char *s, size_t n) {
    size_t i;
    if (n == 0) return 0;
    if (!is_lower((unsigned char)s[0]) &&
        !is_digit((unsigned char)s[0])) return 0;
    if (!is_lower((unsigned char)s[n - 1]) &&
        !is_digit((unsigned char)s[n - 1])) return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!is_lower(c) && !is_digit(c) && c != '.' &&
            c != '-') return 0;
        if (c == '.' && i + 1 < n && s[i + 1] == '.')
            return 0;
    }
    return 1;
}

static int valid_segment(const char *s, size_t n) {
    size_t i;
    if (n == 0) return 0;
    if (span_eq(s, n, ".") || span_eq(s, n, ".."))
        return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!is_alnum(c) && c != '.' && c != '_' &&
            c != '~' && c != '-') return 0;
    }
    return 1;
}

/* Key kinds: 0 plain, 1 scoped registry, 2 auth.
 * On success *kind is set; for auth, *auth_name /
 * *auth_len give the name after '/:'. */
static int valid_key(const char *s, size_t n, int *kind,
                     const char **auth_name,
                     size_t *auth_len) {
    size_t i;
    *auth_name = NULL;
    *auth_len = 0;
    if (n == 0) return 0;
    if (s[0] == '@') {
        /* '@' scope ':registry' */
        size_t colon = 0;
        int found = 0;
        for (i = 1; i < n; i++) {
            if (s[i] == ':') { colon = i; found = 1; break; }
        }
        if (!found || colon < 2) return 0;
        if (!span_eq(s + colon, n - colon, ":registry"))
            return 0;
        if (!is_lower((unsigned char)s[1]) &&
            !is_digit((unsigned char)s[1])) return 0;
        for (i = 1; i < colon; i++) {
            unsigned char c = (unsigned char)s[i];
            if (!is_lower(c) && !is_digit(c) && c != '-')
                return 0;
        }
        if (s[colon - 1] == '-') return 0;
        *kind = 1;
        return 1;
    }
    if (s[0] == '/') {
        /* '//' host ('/' segment)* '/:' name */
        size_t pos, start;
        if (n < 4 || s[1] != '/') return 0;
        pos = 2;
        start = pos;
        while (pos < n && s[pos] != '/') pos++;
        if (!valid_host(s + start, pos - start)) return 0;
        for (;;) {
            size_t j;
            int ok = 0;
            if (pos >= n || s[pos] != '/') return 0;
            if (pos + 1 < n && s[pos + 1] == ':') {
                const char *name = s + pos + 2;
                size_t nl = n - (pos + 2);
                for (j = 0; j < sizeof(npmrc_auth_names) /
                         sizeof(npmrc_auth_names[0]); j++) {
                    if (span_eq(name, nl,
                                npmrc_auth_names[j])) {
                        ok = 1;
                        break;
                    }
                }
                if (!ok) return 0;
                *auth_name = name;
                *auth_len = nl;
                *kind = 2;
                return 1;
            }
            pos++; /* skip '/' */
            start = pos;
            while (pos < n && s[pos] != '/') pos++;
            if (!valid_segment(s + start, pos - start))
                return 0;
        }
    }
    /* plain */
    if (!is_lower((unsigned char)s[0])) return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!is_lower(c) && !is_digit(c) && c != '-')
            return 0;
    }
    if (s[n - 1] == '-') return 0;
    *kind = 0;
    return 1;
}

static int value_byte(unsigned char c) {
    const char *extra = "-._~:/?&=+%@,";
    return is_alnum(c) || strchr(extra, (int)c) != NULL;
}

/* Value shape incl. placeholders.  *nph (if non-NULL)
 * receives the placeholder count. */
static int valid_value(const char *s, size_t n,
                       size_t *nph) {
    size_t i = 0, count = 0;
    if (n == 0 || n > NPMRC_MAX_VALUE) return 0;
    while (i < n) {
        unsigned char c = (unsigned char)s[i];
        if (c == '$') {
            size_t j;
            if (i + 2 >= n || s[i + 1] != '{') return 0;
            j = i + 2;
            if (!is_upper((unsigned char)s[j]) &&
                s[j] != '_') return 0;
            j++;
            while (j < n &&
                   (is_upper((unsigned char)s[j]) ||
                    is_digit((unsigned char)s[j]) ||
                    s[j] == '_')) j++;
            if (j >= n || s[j] != '}') return 0;
            count++;
            if (count > NPMRC_MAX_PLACEHOLDERS) return 0;
            i = j + 1;
        } else if (value_byte(c)) {
            i++;
        } else {
            return 0;
        }
    }
    if (nph != NULL) *nph = count;
    return 1;
}

/* 'https://' host ('/' segment)* '/' and nothing else. */
static int valid_registry_url(const char *s, size_t n) {
    size_t pos, start;
    if (n < 9 || memcmp(s, "https://", 8) != 0) return 0;
    if (s[n - 1] != '/') return 0;
    pos = 8;
    start = pos;
    while (pos < n && s[pos] != '/') pos++;
    if (!valid_host(s + start, pos - start)) return 0;
    while (pos < n) {
        pos++; /* skip '/' */
        if (pos == n) return 1; /* trailing slash */
        start = pos;
        while (pos < n && s[pos] != '/') pos++;
        if (!valid_segment(s + start, pos - start))
            return 0;
    }
    return 0;
}

static int is_bool_key(const char *s, size_t n) {
    size_t j;
    for (j = 0; j < sizeof(npmrc_bool_keys) /
             sizeof(npmrc_bool_keys[0]); j++) {
        if (span_eq(s, n, npmrc_bool_keys[j])) return 1;
    }
    return 0;
}

static int valid_entry(const char *s, size_t n) {
    size_t eq, nph = 0;
    int kind = -1;
    const char *auth_name;
    size_t auth_len;
    const char *val;
    size_t vlen;
    for (eq = 0; eq < n; eq++) {
        if (s[eq] == '=') break;
    }
    if (eq == n || eq == 0) return 0;
    if (!valid_key(s, eq, &kind, &auth_name, &auth_len))
        return 0;
    val = s + eq + 1;
    vlen = n - eq - 1;
    if (!valid_value(val, vlen, &nph)) return 0;
    if (kind == 1 || (kind == 0 && span_eq(s, eq,
                                           "registry"))) {
        if (nph != 0) return 0;
        return valid_registry_url(val, vlen);
    }
    if (kind == 0 && is_bool_key(s, eq)) {
        return span_eq(val, vlen, "true") ||
               span_eq(val, vlen, "false");
    }
    if (kind == 2 && span_eq(auth_name, auth_len,
                             "always-auth")) {
        return span_eq(val, vlen, "true") ||
               span_eq(val, vlen, "false");
    }
    return 1;
}

static int npmrc_parse(const char *in, size_t len,
                       size_t *out_entries,
                       size_t *out_comments,
                       const char *want_key,
                       size_t *want_off, size_t *want_len) {
    size_t pos = 0, entries = 0, comments = 0;
    const char *prev_key = NULL;
    size_t prev_klen = 0;
    int found = 0;
    if (in == NULL || len == 0) return -1;
    if (in[len - 1] != '\n') return -1;
    while (pos < len) {
        size_t start = pos, linelen, i;
        while (pos < len && in[pos] != '\n') pos++;
        linelen = pos - start;
        pos++; /* skip LF */
        if (linelen == 0 || linelen > NPMRC_MAX_LINE)
            return -1;
        for (i = 0; i < linelen; i++) {
            unsigned char c =
                (unsigned char)in[start + i];
            if (c < 0x20 || c > 0x7e) return -1;
        }
        if (in[start] == ' ' ||
            in[start + linelen - 1] == ' ') return -1;
        if (in[start] == ';' || in[start] == '#') {
            if (linelen < 3 || in[start + 1] != ' ' ||
                linelen > NPMRC_MAX_COMMENT) return -1;
            comments++;
            continue;
        }
        if (!valid_entry(in + start, linelen)) return -1;
        {
            size_t eq = 0, klen;
            int cmp;
            while (in[start + eq] != '=') eq++;
            klen = eq;
            if (prev_key != NULL) {
                size_t m = prev_klen < klen ? prev_klen
                                            : klen;
                cmp = memcmp(prev_key, in + start, m);
                if (cmp == 0) {
                    if (prev_klen == klen) return -1;
                    cmp = prev_klen < klen ? -1 : 1;
                }
                if (cmp > 0) return -1; /* out of order */
            }
            prev_key = in + start;
            prev_klen = klen;
            if (want_key != NULL &&
                span_eq(in + start, klen, want_key)) {
                *want_off = start + eq + 1;
                *want_len = linelen - eq - 1;
                found = 1;
            }
        }
        entries++;
        if (entries > NPMRC_MAX_ENTRIES) return -1;
    }
    if (entries == 0) return -1;
    if (want_key != NULL && !found) return -1;
    *out_entries = entries;
    *out_comments = comments;
    return 1;
}

static int npmrc_check(const char *in, size_t len,
                       size_t exp_entries,
                       size_t exp_comments,
                       size_t *out_entries,
                       size_t *out_comments) {
    size_t entries = 0, comments = 0;
    if (out_entries == NULL || out_comments == NULL)
        return -1;
    if (exp_entries == 0 ||
        exp_entries > NPMRC_MAX_ENTRIES) return -1;
    if (npmrc_parse(in, len, &entries, &comments,
                    NULL, NULL, NULL) != 1) return -1;
    if (entries != exp_entries ||
        comments != exp_comments) return -1;
    *out_entries = entries;
    *out_comments = comments;
    return 1;
}

static int npmrc_lookup(const char *in, size_t len,
                        const char *key,
                        size_t *out_off, size_t *out_len) {
    size_t entries = 0, comments = 0, off = 0, vlen = 0;
    if (key == NULL || out_off == NULL ||
        out_len == NULL) return -1;
    if (npmrc_parse(in, len, &entries, &comments,
                    key, &off, &vlen) != 1) return -1;
    *out_off = off;
    *out_len = vlen;
    return 1;
}

static int failures = 0;

static void expect_good(const char *name, const char *s,
                        size_t entries, size_t comments) {
    size_t oe = 777, oc = 888;
    if (npmrc_check(s, strlen(s), entries, comments,
                    &oe, &oc) != 1 ||
        oe != entries || oc != comments) {
        printf("FAIL good %s\n", name);
        failures++;
    }
}

static void expect_bad(const char *name, const char *s) {
    size_t oe = 777, oc = 888;
    if (npmrc_check(s, strlen(s), 1, 0, &oe, &oc) == 1 ||
        oe != 777 || oc != 888) {
        printf("FAIL bad %s\n", name);
        failures++;
    }
}

int main(void) {
    static const char good[] =
        "; project npm config\n"
        "# canonical order: auth, scoped, plain\n"
        "//registry.npmjs.org/:_authToken=${NPM_TOKEN}\n"
        "@my-scope:registry=https://npm.example.com/\n"
        "engine-strict=true\n"
        "registry=https://registry.npmjs.org/\n"
        "save-exact=false\n";
    static const char good2[] =
        "//npm.example.com/team/:_authToken="
        "pre-${TOKEN_1}-post\n"
        "@a1:registry=https://npm.example.com/team/\n"
        "fund=false\n";
    static const char *const bad[] = {
        "",
        "registry=https://registry.npmjs.org/",
        "\nregistry=https://registry.npmjs.org/\n",
        "registry=https://registry.npmjs.org/\r\n",
        "registry =https://registry.npmjs.org/\n",
        "registry= https://registry.npmjs.org/\n",
        " registry=https://registry.npmjs.org/\n",
        "registry=https://registry.npmjs.org/ \n",
        "registry\thttps://registry.npmjs.org/\n",
        "registry\n",
        "=https://registry.npmjs.org/\n",
        "registry=\n",
        "Registry=https://registry.npmjs.org/\n",
        "registry-=https://registry.npmjs.org/\n",
        "registry=http://registry.npmjs.org/\n",
        "registry=https://registry.npmjs.org\n",
        "registry=https://${HOST}/\n",
        "registry=https://registry..npmjs.org/\n",
        "engine-strict=yes\n",
        "engine-strict=True\n",
        "fund=1\n",
        "@scope:foo=https://npm.example.com/\n",
        "@Scope:registry=https://npm.example.com/\n",
        "@scope-:registry=https://npm.example.com/\n",
        "@:registry=https://npm.example.com/\n",
        "//registry.npmjs.org:_authToken=abc\n",
        "//registry.npmjs.org/:_auth=abc\n",
        "//registry.npmjs.org//:_authToken=abc\n",
        "//registry.npmjs.org/../:_authToken=abc\n",
        "//registry.npmjs.org/:always-auth=yes\n",
        "//registry.npmjs.org/:_authToken=$TOKEN\n",
        "//registry.npmjs.org/:_authToken=${token}\n",
        "//registry.npmjs.org/:_authToken=${}\n",
        "//registry.npmjs.org/:_authToken=${TOKEN\n",
        "//registry.npmjs.org/:_authToken=${${TOKEN}}\n",
        "//registry.npmjs.org/:_authToken=${1TOKEN}\n",
        "token=\"abc\"\n",
        "token=a b\n",
        "token=a;b\n",
        "token=a#b\n",
        "token=a\\b\n",
        ";no-space\nregistry=https://r.example.com/\n",
        "#\nregistry=https://r.example.com/\n",
        "; only a comment\n",
        /* duplicate key */
        "fund=true\nfund=false\n",
        /* out of canonical order: plain before scoped */
        "registry=https://registry.npmjs.org/\n"
        "@my-scope:registry=https://npm.example.com/\n",
        /* out of order: scoped before auth */
        "@my-scope:registry=https://npm.example.com/\n"
        "//registry.npmjs.org/:_authToken=${NPM_TOKEN}\n",
        /* out of order within plain */
        "save-exact=true\nengine-strict=true\n",
        NULL
    };
    size_t i, off = 0, vlen = 0;
    char buf[1024];

    expect_good("main", good, 5, 2);
    expect_good("embedded-placeholder", good2, 3, 0);
    expect_good("single",
                "registry=https://registry.npmjs.org/\n",
                1, 0);

    for (i = 0; bad[i] != NULL; i++) {
        char name[32];
        snprintf(name, sizeof(name), "bad-%zu", i);
        expect_bad(name, bad[i]);
    }

    /* Lookup: exact key, value span, absent refused. */
    if (npmrc_lookup(good, strlen(good),
                     "@my-scope:registry",
                     &off, &vlen) != 1 ||
        !span_eq(good + off, vlen,
                 "https://npm.example.com/")) {
        printf("FAIL lookup scoped\n");
        failures++;
    }
    if (npmrc_lookup(good, strlen(good), "engine-strict",
                     &off, &vlen) != 1 ||
        !span_eq(good + off, vlen, "true")) {
        printf("FAIL lookup bool\n");
        failures++;
    }
    off = 777; vlen = 888;
    if (npmrc_lookup(good, strlen(good), "missing",
                     &off, &vlen) == 1 ||
        off != 777 || vlen != 888) {
        printf("FAIL lookup absent\n");
        failures++;
    }
    /* Count mismatch refused, outputs untouched. */
    {
        size_t oe = 777, oc = 888;
        if (npmrc_check(good, strlen(good), 4, 2,
                        &oe, &oc) == 1 ||
            oe != 777 || oc != 888) {
            printf("FAIL count mismatch\n");
            failures++;
        }
    }

    /* Sweep 1..12 plain entries in canonical order. */
    {
        size_t n, k;
        for (n = 1; n <= 12; n++) {
            size_t len = 0;
            for (k = 0; k < n; k++) {
                int w = snprintf(buf + len,
                                 sizeof(buf) - len,
                                 "key-%02zu=value-%zu\n",
                                 k, k);
                if (w < 0) { failures++; break; }
                len += (size_t)w;
            }
            {
                size_t oe = 0, oc = 0;
                if (npmrc_check(buf, len, n, 0,
                                &oe, &oc) != 1 ||
                    oe != n || oc != 0) {
                    printf("FAIL sweep %zu\n", n);
                    failures++;
                }
            }
        }
    }

    if (failures != 0) {
        printf("npmrc_strict_data39: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("npmrc_strict_data39: ok\n");
    return 0;
}
