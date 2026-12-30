/* gitconfig_strict_data36.c -- strict canonical gitconfig guard (data-36).
 *
 * Leader permission in agi-lab; claim posted in-room before
 * push.  Owner explicitly approved clone work/push despite
 * flags 2026-12-30.  No local build, CI judge.
 *
 * Distinct from data-33 INI, data-34 TOML and data-35 dotenv:
 * absence of gitconfig/ssh-config verified by grep.  Git's own
 * config syntax differs from INI where tolerant parsers
 * disagree: [section "subsection"] headers, tab-indented
 * entries, bare boolean keys with no '=', case-insensitive
 * section/key names, ';' and '#' comments, quoted value
 * fragments, escapes and line continuation.  This guard
 * accepts one canonical subset and refuses, never repairs.
 *
 * Grammar: non-empty, every line LF-terminated incl. last,
 * no blank lines, no CR, no comments, no continuation.
 *   section: '[' name ']' LF
 *          | '[' name ' "' subsection '"]' LF
 *          name: [a-z][a-z0-9-]{0,31}, not ending '-', no "--"
 *                (canonical lowercase; deprecated dotted
 *                [a.b] form refused)
 *          subsection: 1..64 bytes, printable ASCII except
 *                '"' and '\\', or >=0x80 opaque; no leading
 *                or trailing space (case is significant)
 *          sections unique by (name, subsection); every
 *          section holds at least one entry; at most 256.
 *   entry:   TAB key LF                  (bare boolean, type 0)
 *          | TAB key ' =' LF             (empty value, type 1)
 *          | TAB key ' = ' unquoted LF   (type 2)
 *          | TAB key ' = "' bytes '"' LF (type 3)
 *          key: [a-z][a-z0-9-]{0,63}, not ending '-', no "--",
 *               unique within its section (same key in a
 *               different section is a different variable)
 *          unquoted: token (' ' token)*, token 1+ of
 *               [A-Za-z0-9_./:@%+,~-] (no '#', ';', '"',
 *               '\\', '=', '$' or braces, so no comment,
 *               quoting or expansion ambiguity; exactly
 *               one space between tokens)
 *          quoted bytes: printable ASCII except '"' and
 *               '\\', or >=0x80 opaque; may be empty, may
 *               contain spaces/'#'/';' literally; no escapes
 *   Entries only inside a section.  At most 1024 entries.
 *
 *   gitconfig_check(in,len,exp_sections,exp_entries,
 *                   out_sections,out_entries):
 *     1 with outputs == expected on a strict buffer.
 *     -1, outputs untouched, on NULL, empty, expected out of
 *     bounds, count mismatch, or any breach.
 *   gitconfig_lookup(in,len,section,subsection,key,
 *                    out_off,out_len,out_type):
 *     subsection NULL means a plain [section]; "" is refused.
 *     1 with the value-content span (inside any quotes; empty
 *     span for bare/empty) and type 0..3 after the whole
 *     buffer passes; -1 untouched otherwise/absent.
 *
 * Witness: plain + subsection headers, all four entry forms,
 * Bangla subsection/value bytes, same key across sections,
 * lookup spans/types; rejections for every breach class with
 * sentinels; sweep 1..16 sections.
 * Hand-written C11, no deps, no allocation.  gitconfig is a
 * published format, prior technique: infrastructure only, no
 * novelty claim (Condition 8), no AGI claim.
 * Limit: canonical subset shape only; no includeIf/matchers,
 * no multi-valued keys, UTF-8 validity is another gate.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define GITCONFIG_MAX_SECTIONS 256u
#define GITCONFIG_MAX_ENTRIES 1024u
#define GITCONFIG_MAX_SECTION 32u
#define GITCONFIG_MAX_SUBSECTION 64u
#define GITCONFIG_MAX_KEY 64u

typedef struct { size_t off; size_t len; } gitconfig_span;

static int is_name_start(unsigned char c) { return c >= 'a' && c <= 'z'; }
static int is_name_char(unsigned char c) {
    return is_name_start(c) || (c >= '0' && c <= '9') || c == '-';
}
static int is_token_char(unsigned char c) {
    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
        (c >= '0' && c <= '9'))
        return 1;
    return c == '_' || c == '.' || c == '/' || c == ':' ||
           c == '@' || c == '%' || c == '+' || c == ',' ||
           c == '~' || c == '-';
}
static int is_quoted_byte(unsigned char c) {
    if (c >= 0x80u) return 1;
    if (c < 0x20u || c == 0x7fu) return 0;
    return c != '"' && c != '\\';
}
/* name/key span already scanned as [a-z][a-z0-9-]*: refuse a
 * trailing '-' and any "--". */
static int name_shape_ok(const char *in, size_t off, size_t len) {
    size_t i;
    if (len == 0 || in[off + len - 1] == '-') return 0;
    for (i = 1; i < len; i++)
        if (in[off + i] == '-' && in[off + i - 1] == '-') return 0;
    return 1;
}

/* Validate whole buffer.  On success fill the arrays and
 * counts; return 1.  On any breach return 0. */
static int gitconfig_parse(const char *in, size_t len,
                           gitconfig_span *sec_names,
                           gitconfig_span *sec_subs,
                           unsigned char *sec_has_sub,
                           size_t *entry_section,
                           gitconfig_span *keys,
                           gitconfig_span *vals,
                           unsigned char *types,
                           size_t *out_sections,
                           size_t *out_entries) {
    size_t pos = 0, nsec = 0, nent = 0, cur_entries = 0;
    if (in == NULL || len == 0) return 0;
    while (pos < len) {
        if (in[pos] == '[') {
            size_t nstart, nlen, sstart = 0, slen = 0, i;
            int has_sub = 0;
            if (nsec > 0 && cur_entries == 0) return 0;
            pos++; /* '[' */
            if (pos >= len || !is_name_start((unsigned char)in[pos]))
                return 0;
            nstart = pos;
            while (pos < len && is_name_char((unsigned char)in[pos]))
                pos++;
            nlen = pos - nstart;
            if (nlen > GITCONFIG_MAX_SECTION) return 0;
            if (!name_shape_ok(in, nstart, nlen)) return 0;
            if (pos < len && in[pos] == ' ') {
                has_sub = 1;
                pos++;
                if (pos >= len || in[pos] != '"') return 0;
                pos++;
                sstart = pos;
                while (pos < len && in[pos] != '"') {
                    if (!is_quoted_byte((unsigned char)in[pos]))
                        return 0;
                    pos++;
                }
                if (pos >= len) return 0;
                slen = pos - sstart;
                if (slen == 0 || slen > GITCONFIG_MAX_SUBSECTION)
                    return 0;
                if (in[sstart] == ' ' || in[sstart + slen - 1] == ' ')
                    return 0;
                pos++; /* closing quote */
            }
            if (pos >= len || in[pos] != ']') return 0;
            pos++;
            if (pos >= len || in[pos] != '\n') return 0;
            pos++;
            for (i = 0; i < nsec; i++) {
                if (sec_names[i].len == nlen &&
                    memcmp(in + sec_names[i].off, in + nstart, nlen) == 0 &&
                    (int)sec_has_sub[i] == has_sub &&
                    (!has_sub ||
                     (sec_subs[i].len == slen &&
                      memcmp(in + sec_subs[i].off, in + sstart, slen) == 0)))
                    return 0; /* duplicate section */
            }
            if (nsec >= GITCONFIG_MAX_SECTIONS) return 0;
            sec_names[nsec].off = nstart; sec_names[nsec].len = nlen;
            sec_subs[nsec].off = sstart; sec_subs[nsec].len = slen;
            sec_has_sub[nsec] = (unsigned char)has_sub;
            nsec++;
            cur_entries = 0;
        } else if (in[pos] == '\t') {
            size_t kstart, klen, vstart, vend, i;
            unsigned char type;
            if (nsec == 0) return 0; /* entry before any section */
            pos++; /* TAB */
            if (pos >= len || !is_name_start((unsigned char)in[pos]))
                return 0;
            kstart = pos;
            while (pos < len && is_name_char((unsigned char)in[pos]))
                pos++;
            klen = pos - kstart;
            if (klen > GITCONFIG_MAX_KEY) return 0;
            if (!name_shape_ok(in, kstart, klen)) return 0;
            for (i = 0; i < nent; i++) {
                if (entry_section[i] == nsec - 1 &&
                    keys[i].len == klen &&
                    memcmp(in + keys[i].off, in + kstart, klen) == 0)
                    return 0; /* duplicate key in section */
            }
            if (pos < len && in[pos] == '\n') {
                type = 0; vstart = pos; vend = pos; pos++;
            } else {
                if (pos + 1 >= len || in[pos] != ' ' || in[pos + 1] != '=')
                    return 0;
                pos += 2; /* " =" */
                if (pos < len && in[pos] == '\n') {
                    type = 1; vstart = pos; vend = pos; pos++;
                } else {
                    if (pos >= len || in[pos] != ' ') return 0;
                    pos++; /* single space before value */
                    if (pos < len && in[pos] == '"') {
                        type = 3;
                        pos++;
                        vstart = pos;
                        while (pos < len && in[pos] != '"') {
                            if (!is_quoted_byte((unsigned char)in[pos]))
                                return 0;
                            pos++;
                        }
                        if (pos >= len) return 0;
                        vend = pos;
                        pos++; /* closing quote */
                    } else {
                        type = 2;
                        vstart = pos;
                        for (;;) {
                            if (pos >= len ||
                                !is_token_char((unsigned char)in[pos]))
                                return 0; /* empty token */
                            while (pos < len &&
                                   is_token_char((unsigned char)in[pos]))
                                pos++;
                            if (pos < len && in[pos] == ' ') {
                                pos++; /* one space, token must follow */
                                continue;
                            }
                            break;
                        }
                        vend = pos;
                    }
                    if (pos >= len || in[pos] != '\n') return 0;
                    pos++;
                }
            }
            if (nent >= GITCONFIG_MAX_ENTRIES) return 0;
            entry_section[nent] = nsec - 1;
            keys[nent].off = kstart; keys[nent].len = klen;
            vals[nent].off = vstart; vals[nent].len = vend - vstart;
            types[nent] = type;
            nent++;
            cur_entries++;
        } else {
            return 0;
        }
    }
    if (nsec == 0 || cur_entries == 0) return 0;
    *out_sections = nsec;
    *out_entries = nent;
    return 1;
}

typedef struct {
    gitconfig_span sec_names[GITCONFIG_MAX_SECTIONS];
    gitconfig_span sec_subs[GITCONFIG_MAX_SECTIONS];
    unsigned char sec_has_sub[GITCONFIG_MAX_SECTIONS];
    size_t entry_section[GITCONFIG_MAX_ENTRIES];
    gitconfig_span keys[GITCONFIG_MAX_ENTRIES];
    gitconfig_span vals[GITCONFIG_MAX_ENTRIES];
    unsigned char types[GITCONFIG_MAX_ENTRIES];
    size_t nsec, nent;
} gitconfig_doc;

static int gitconfig_check(const char *in, size_t len,
                           size_t exp_sections, size_t exp_entries,
                           size_t *out_sections, size_t *out_entries) {
    gitconfig_doc d;
    if (out_sections == NULL || out_entries == NULL) return -1;
    if (exp_sections == 0 || exp_sections > GITCONFIG_MAX_SECTIONS ||
        exp_entries == 0 || exp_entries > GITCONFIG_MAX_ENTRIES)
        return -1;
    if (!gitconfig_parse(in, len, d.sec_names, d.sec_subs, d.sec_has_sub,
                         d.entry_section, d.keys, d.vals, d.types,
                         &d.nsec, &d.nent))
        return -1;
    if (d.nsec != exp_sections || d.nent != exp_entries) return -1;
    *out_sections = d.nsec;
    *out_entries = d.nent;
    return 1;
}

static int gitconfig_lookup(const char *in, size_t len,
                            const char *section, const char *subsection,
                            const char *key,
                            size_t *out_off, size_t *out_len,
                            unsigned *out_type) {
    gitconfig_doc d;
    size_t slen, sublen = 0, klen, i;
    if (section == NULL || key == NULL || out_off == NULL ||
        out_len == NULL || out_type == NULL)
        return -1;
    slen = strlen(section);
    klen = strlen(key);
    if (subsection != NULL) {
        sublen = strlen(subsection);
        if (sublen == 0 || sublen > GITCONFIG_MAX_SUBSECTION) return -1;
    }
    if (slen == 0 || slen > GITCONFIG_MAX_SECTION ||
        klen == 0 || klen > GITCONFIG_MAX_KEY)
        return -1;
    if (!gitconfig_parse(in, len, d.sec_names, d.sec_subs, d.sec_has_sub,
                         d.entry_section, d.keys, d.vals, d.types,
                         &d.nsec, &d.nent))
        return -1;
    for (i = 0; i < d.nent; i++) {
        size_t s = d.entry_section[i];
        if (d.sec_names[s].len != slen ||
            memcmp(in + d.sec_names[s].off, section, slen) != 0)
            continue;
        if (subsection == NULL) {
            if (d.sec_has_sub[s]) continue;
        } else {
            if (!d.sec_has_sub[s] || d.sec_subs[s].len != sublen ||
                memcmp(in + d.sec_subs[s].off, subsection, sublen) != 0)
                continue;
        }
        if (d.keys[i].len == klen &&
            memcmp(in + d.keys[i].off, key, klen) == 0) {
            *out_off = d.vals[i].off;
            *out_len = d.vals[i].len;
            *out_type = d.types[i];
            return 1;
        }
    }
    return -1;
}

/* ---------------- tests ---------------- */
static int failures = 0;
static int checks = 0;

static void expect_ok(const char *s, size_t exp_sec, size_t exp_ent) {
    size_t os = 777u, oe = 888u;
    checks++;
    if (gitconfig_check(s, strlen(s), exp_sec, exp_ent, &os, &oe) != 1 ||
        os != exp_sec || oe != exp_ent) {
        printf("FAIL ok: [%s] exp %zu/%zu\n", s, exp_sec, exp_ent);
        failures++;
    }
}
static void expect_bad(const char *s, size_t exp_sec, size_t exp_ent) {
    size_t os = 777u, oe = 888u;
    checks++;
    if (gitconfig_check(s, strlen(s), exp_sec, exp_ent, &os, &oe) != -1 ||
        os != 777u || oe != 888u) {
        printf("FAIL bad accepted/touched: [%s]\n", s);
        failures++;
    }
}
static void expect_lookup(const char *s, const char *sec,
                          const char *sub, const char *key,
                          const char *want, unsigned want_t) {
    size_t off = 999u, vlen = 999u;
    unsigned t = 999u;
    checks++;
    if (gitconfig_lookup(s, strlen(s), sec, sub, key, &off, &vlen, &t) != 1 ||
        vlen != strlen(want) || memcmp(s + off, want, vlen) != 0 ||
        t != want_t) {
        printf("FAIL lookup %s/%s in [%s]\n", sec, key, s);
        failures++;
    }
}
static void expect_no_lookup(const char *s, const char *sec,
                             const char *sub, const char *key) {
    size_t off = 999u, vlen = 999u;
    unsigned t = 999u;
    checks++;
    if (gitconfig_lookup(s, strlen(s), sec, sub, key, &off, &vlen, &t) != -1 ||
        off != 999u || vlen != 999u || t != 999u) {
        printf("FAIL no-lookup %s/%s in [%s]\n", sec, key, s);
        failures++;
    }
}

int main(void) {
    static const char *good =
        "[core]\n"
        "\trepositoryformatversion = 0\n"
        "\tbare\n"
        "\tfilemode = true\n"
        "[user]\n"
        "\tname = Dhaka Dev\n"
        "\temail =\n"
        "\tnote = \"hello # not ; comment\"\n"
        "[remote \"origin\"]\n"
        "\turl = git@github.com:dqbq/microtext-rs.git\n"
        "\tfetch = +refs/heads/*:refs/remotes/origin/*\n"
        "[branch \"main\"]\n"
        "\tremote = origin\n";
    size_t n, i;
    char buf[8192];

    /* '*' is not a token char: the fetch line above must be
     * quoted in a strict buffer, so `good` as written is bad;
     * use the quoted variant as the real witness. */
    expect_bad(good, 4u, 10u);
    good =
        "[core]\n"
        "\trepositoryformatversion = 0\n"
        "\tbare\n"
        "\tfilemode = true\n"
        "[user]\n"
        "\tname = Dhaka Dev\n"
        "\temail =\n"
        "\tnote = \"hello # not ; comment\"\n"
        "[remote \"origin\"]\n"
        "\turl = git@github.com:dqbq/microtext-rs.git\n"
        "\tfetch = \"+refs/heads/*:refs/remotes/origin/*\"\n"
        "[branch \"main\"]\n"
        "\tremote = origin\n";
    expect_ok(good, 4u, 10u);
    expect_ok("[a]\n\tk = v\n", 1u, 1u);
    expect_ok("[a]\n\tk\n", 1u, 1u);
    expect_ok("[a \"x y\"]\n\tk = \"\"\n", 1u, 1u);
    /* Same key in different sections is fine. */
    expect_ok("[a]\n\tk = 1\n[b]\n\tk = 2\n", 2u, 2u);
    /* Same section name, different subsections. */
    expect_ok("[r \"one\"]\n\tk = 1\n[r \"two\"]\n\tk = 2\n[r]\n\tk = 3\n",
              3u, 3u);
    /* Bangla bytes in subsection and quoted value are opaque. */
    expect_ok("[user \"\xe0\xa6\xac\xe0\xa6\xbe\xe0\xa6\x82\xe0\xa6\xb2\xe0\xa6\xbe\"]\n"
              "\tname = \"\xe0\xa6\xac\xe0\xa6\xbe\xe0\xa6\x82\xe0\xa6\xb2\xe0\xa6\xbe\"\n",
              1u, 1u);
    expect_bad(good, 3u, 10u);
    expect_bad(good, 4u, 9u);
    expect_bad(good, 0u, 10u);
    expect_bad(good, 4u, 0u);
    expect_bad("", 1u, 1u);
    expect_bad("[a]\n\tk = v", 1u, 1u);            /* missing final LF */
    expect_bad("[a]\n\n\tk = v\n", 1u, 1u);        /* blank line */
    expect_bad("# comment\n[a]\n\tk = v\n", 1u, 1u);
    expect_bad("; comment\n[a]\n\tk = v\n", 1u, 1u);
    expect_bad("[a] # trailing\n\tk = v\n", 1u, 1u);
    expect_bad("[a]\n\tk = v # trailing\n", 1u, 1u);
    expect_bad("[a]\n\tk = v ; trailing\n", 1u, 1u);
    expect_bad("\tk = v\n", 1u, 1u);               /* entry, no section */
    expect_bad("[a]\n", 1u, 1u);                   /* empty section */
    expect_bad("[a]\n[b]\n\tk = v\n", 2u, 1u);     /* empty first */
    expect_bad("[a]\n\tk = 1\n[a]\n\tj = 2\n", 2u, 2u); /* dup section */
    expect_bad("[a \"x\"]\n\tk = 1\n[a \"x\"]\n\tj = 2\n", 2u, 2u);
    expect_bad("[a]\n\tk = 1\n\tk = 2\n", 1u, 2u); /* dup key */
    expect_bad("[A]\n\tk = v\n", 1u, 1u);          /* uppercase section */
    expect_bad("[a]\n\tK = v\n", 1u, 1u);          /* uppercase key */
    expect_bad("[a.b]\n\tk = v\n", 1u, 1u);        /* deprecated dotted */
    expect_bad("[a]\nk = v\n", 1u, 1u);            /* no TAB indent */
    expect_bad("[a]\n    k = v\n", 1u, 1u);        /* space indent */
    expect_bad("[a]\n\t\tk = v\n", 1u, 1u);        /* double TAB */
    expect_bad(" [a]\n\tk = v\n", 1u, 1u);         /* indented header */
    expect_bad("[a]\n\tk=v\n", 1u, 1u);            /* no spaces at = */
    expect_bad("[a]\n\tk= v\n", 1u, 1u);
    expect_bad("[a]\n\tk =v\n", 1u, 1u);
    expect_bad("[a]\n\tk  =  v\n", 1u, 1u);        /* double spaces */
    expect_bad("[a]\n\tk = v \n", 1u, 1u);         /* trailing space */
    expect_bad("[a]\n\tk = v  w\n", 1u, 1u);       /* double space value */
    expect_bad("[a]\n\tk = \n", 1u, 1u);           /* space then empty */
    expect_bad("[a]\n\tk =\tv\n", 1u, 1u);         /* TAB in value */
    expect_bad("[a]\n\tk = v\r\n", 1u, 1u);        /* CR */
    expect_bad("[a]\r\n\tk = v\n", 1u, 1u);
    expect_bad("[a \"\"]\n\tk = v\n", 1u, 1u);      /* empty subsection */
    expect_bad("[a \" x\"]\n\tk = v\n", 1u, 1u);    /* leading space sub */
    expect_bad("[a \"x \"]\n\tk = v\n", 1u, 1u);    /* trailing space */
    expect_bad("[a  \"x\"]\n\tk = v\n", 1u, 1u);   /* double space */
    expect_bad("[a \"x\" ]\n\tk = v\n", 1u, 1u);
    expect_bad("[a \"x]\n\tk = v\n", 1u, 1u);      /* unterminated sub */
    expect_bad("[a \"x\\\"y\"]\n\tk = v\n", 1u, 1u); /* escape in sub */
    expect_bad("[a]\n\tk = \"unterminated\n", 1u, 1u);
    expect_bad("[a]\n\tk = \"ok\"junk\n", 1u, 1u);
    expect_bad("[a]\n\tk = \"say \\\"hi\\\"\"\n", 1u, 1u);
    expect_bad("[a]\n\tk = va\\l\n", 1u, 1u);      /* backslash */
    expect_bad("[a]\n\tk = va\\\n\tl\n", 1u, 1u);  /* continuation */
    expect_bad("[a]\n\tk = $HOME\n", 1u, 1u);      /* expansion */
    expect_bad("[a]\n\tk = a=b\n", 1u, 1u);        /* '=' in value */
    expect_bad("[a]\n\tk = a;b\n", 1u, 1u);
    expect_bad("[a]\n\tk = a#b\n", 1u, 1u);
    expect_bad("[a]\n\tk = a|b\n", 1u, 1u);
    expect_bad("[a]\n\tk = a&b\n", 1u, 1u);
    expect_bad("[a]\n\tk = a(b)\n", 1u, 1u);
    expect_bad("[a]\n\tk = a?b\n", 1u, 1u);
    expect_bad("[a]\n\tk = a`b\n", 1u, 1u);
    expect_bad("[a]\n\tk = a!b\n", 1u, 1u);
    expect_bad("[a]\n\tk = a<b>\n", 1u, 1u);
    expect_bad("[a]\n\tk = a[b]\n", 1u, 1u);
    expect_bad("[a]\n\tk = a^b\n", 1u, 1u);
    expect_bad("[a]\n\tk = a'b\n", 1u, 1u);
    expect_bad("[1a]\n\tk = v\n", 1u, 1u);         /* digit-first */
    expect_bad("[-a]\n\tk = v\n", 1u, 1u);
    expect_bad("[a-]\n\tk = v\n", 1u, 1u);         /* trailing dash */
    expect_bad("[a--b]\n\tk = v\n", 1u, 1u);       /* double dash */
    expect_bad("[a]\n\tk- = v\n", 1u, 1u);
    expect_bad("[a]\n\tk--x = v\n", 1u, 1u);
    expect_bad("[]\n\tk = v\n", 1u, 1u);           /* empty section name */
    expect_bad("[a\n\tk = v\n", 1u, 1u);           /* missing ] */
    expect_bad("[a]]\n\tk = v\n", 1u, 1u);
    expect_bad("[a]\n\tk = v\ntrailing\n", 1u, 1u);

    /* Length boundaries: section 32 ok / 33 refused,
     * key 64 ok / 65 refused, subsection 64 ok / 65 refused. */
    {
        char b2[512];
        b2[0] = '['; memset(b2 + 1, 'a', 32);
        memcpy(b2 + 33, "]\n\tk = v\n", 10);
        expect_ok(b2, 1u, 1u);
        b2[0] = '['; memset(b2 + 1, 'a', 33);
        memcpy(b2 + 34, "]\n\tk = v\n", 10);
        expect_bad(b2, 1u, 1u);
        memcpy(b2, "[a]\n\t", 5); memset(b2 + 5, 'k', 64);
        memcpy(b2 + 69, " = v\n", 6);
        expect_ok(b2, 1u, 1u);
        memcpy(b2, "[a]\n\t", 5); memset(b2 + 5, 'k', 65);
        memcpy(b2 + 70, " = v\n", 6);
        expect_bad(b2, 1u, 1u);
        memcpy(b2, "[a \"", 4); memset(b2 + 4, 'x', 64);
        memcpy(b2 + 68, "\"]\n\tk = v\n", 11);
        expect_ok(b2, 1u, 1u);
        memcpy(b2, "[a \"", 4); memset(b2 + 4, 'x', 65);
        memcpy(b2 + 69, "\"]\n\tk = v\n", 11);
        expect_bad(b2, 1u, 1u);
    }

    expect_lookup(good, "core", NULL, "repositoryformatversion", "0", 2u);
    expect_lookup(good, "core", NULL, "bare", "", 0u);
    expect_lookup(good, "user", NULL, "name", "Dhaka Dev", 2u);
    expect_lookup(good, "user", NULL, "email", "", 1u);
    expect_lookup(good, "user", NULL, "note",
                  "hello # not ; comment", 3u);
    expect_lookup(good, "remote", "origin", "url",
                  "git@github.com:dqbq/microtext-rs.git", 2u);
    expect_lookup(good, "branch", "main", "remote", "origin", 2u);
    expect_no_lookup(good, "remote", NULL, "url");
    expect_no_lookup(good, "remote", "upstream", "url");
    expect_no_lookup(good, "core", NULL, "missing");
    expect_no_lookup(good, "CORE", NULL, "bare");
    expect_no_lookup(good, "core", "", "bare");
    expect_no_lookup(good, "", NULL, "bare");
    expect_no_lookup("[a]\n\tk = 1\n\tk = 2\n", "a", NULL, "k");

    /* NULL / sentinel discipline. */
    {
        size_t os = 7u, oe = 8u, off = 9u, vlen = 9u;
        unsigned t = 9u;
        checks += 5;
        if (gitconfig_check(NULL, 0, 1u, 1u, &os, &oe) != -1 ||
            os != 7u || oe != 8u)
            failures++;
        if (gitconfig_check(good, strlen(good), 4u, 10u, NULL, &oe) != -1)
            failures++;
        if (gitconfig_lookup(NULL, 0, "a", NULL, "k",
                             &off, &vlen, &t) != -1 ||
            off != 9u || vlen != 9u || t != 9u)
            failures++;
        if (gitconfig_lookup(good, strlen(good), NULL, NULL, "k",
                             &off, &vlen, &t) != -1)
            failures++;
        if (gitconfig_lookup(good, strlen(good), "core", NULL, NULL,
                             &off, &vlen, &t) != -1)
            failures++;
    }

    /* Sweep 1..16 sections, mixed entry forms. */
    for (n = 1; n <= 16u; n++) {
        size_t pos = 0;
        int bad = 0;
        for (i = 0; i < n; i++) {
            int w;
            if (i % 3u == 0u)
                w = snprintf(buf + pos, sizeof buf - pos,
                             "[sec%zu]\n\tkey = v%zu\n", i, i);
            else if (i % 3u == 1u)
                w = snprintf(buf + pos, sizeof buf - pos,
                             "[sec%zu \"sub %zu\"]\n\tkey\n", i, i);
            else
                w = snprintf(buf + pos, sizeof buf - pos,
                             "[sec%zu]\n\tkey = \"q %zu\"\n\talt =\n",
                             i, i);
            if (w < 0 || (size_t)w >= sizeof buf - pos) {
                bad = 1; break;
            }
            pos += (size_t)w;
        }
        if (bad) { failures++; continue; }
        {
            size_t exp_ent = 0;
            for (i = 0; i < n; i++) exp_ent += (i % 3u == 2u) ? 2u : 1u;
            expect_ok(buf, n, exp_ent);
            expect_bad(buf, n + 1u, exp_ent);
            expect_bad(buf, n, exp_ent + 1u);
        }
    }

    if (failures != 0) {
        printf("gitconfig_strict_data36: %d failure(s) / %d checks\n",
               failures, checks);
        return 1;
    }
    printf("gitconfig_strict_data36: %d checks, 0 failures\n", checks);
    printf("gitconfig-strict-data36-ok\n");
    return 0;
}
