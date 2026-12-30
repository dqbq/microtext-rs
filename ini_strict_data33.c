/* ini_strict_data33.c -- strict canonical INI guard (data-33).
 *
 * Leader permission brainGAS 16:43 in agi-lab; opinion/claim
 * posted in-room before push.  Owner explicitly approved
 * clone work/push 2026-12-30.  No local build/test, CI judge.
 *
 * Distinct from data-30 TSV, data-31 CSV, data-32 JSON-lines
 * and c-eng-05 UTF-8: no gate checked INI manifests/config,
 * where tolerant parsers disagree on spacing, comments,
 * quoting and duplicate sections/keys silently overwriting
 * earlier values.  This guard accepts one canonical shape
 * and refuses, never repairs.
 *
 * Grammar: non-empty buffer, every line LF-terminated
 * (including last), no blank lines, no CR, no space/tab
 * anywhere, no comments.  First line is a section; every
 * section holds at least one entry before the next section
 * or EOF.
 *   section: '[' name ']'   name: [a-z][a-z0-9_-]{0,31},
 *            unique across the buffer.
 *   entry:   key '=' value  key: same name grammar, unique
 *            within its section (reuse in another section is
 *            a different entry).  value: non-empty, bytes
 *            printable ASCII except space, ';', '#', '"',
 *            '\'', '[', ']' and DEL, or bytes >= 0x80 opaque
 *            (UTF-8 validity is another gate's job).  Further
 *            '=' bytes belong to the value.
 * At most 64 sections and 1024 entries.
 *
 *   ini_check(in,len,expected_sections,expected_entries,
 *             out_sections,out_entries):
 *     1 with outputs == expected on a strict buffer.
 *     -1, outputs untouched, on NULL, empty input, expected
 *     counts out of bounds, count mismatch, or any breach.
 *   ini_lookup(in,len,expected_sections,expected_entries,
 *              section,key,out_off,out_len):
 *     1 with the value byte span after whole buffer passes.
 *     -1, outputs untouched, on any refusal, NULL, malformed
 *     section/key argument, or absent section/key.
 *
 * Witness: valid multi-section buffers incl. Bangla value
 * bytes and key reuse across sections; rejection list for
 * every breach class with sentinels; lookup spans exact;
 * sweep 1..8 sections x 2 entries at own/wrong counts.
 * Hand-written C11, no dependencies, no allocation.  INI is
 * a published format, prior technique: infrastructure only,
 * no novelty claim (Condition 8), no AGI claim.  Limit:
 * shape only, not semantic correctness of values.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define INI_MAX_SECTIONS 64u
#define INI_MAX_ENTRIES 1024u
#define INI_MAX_NAME 32u

typedef struct { size_t off; size_t len; } ini_span;
typedef struct {
    size_t section; ini_span key; ini_span value;
} ini_entry;

static int ini_name_ok(const char *s, size_t len)
{
    size_t i;
    if (len < 1u || len > INI_MAX_NAME) return 0;
    if (s[0] < 'a' || s[0] > 'z') return 0;
    for (i = 1; i < len; i++) {
        char c = s[i];
        if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
              c == '_' || c == '-'))
            return 0;
    }
    return 1;
}

static int ini_parse(const char *in, size_t len,
                     size_t *out_sections, size_t *out_entries,
                     ini_span *sections, ini_entry *entries)
{
    size_t pos = 0, nsec = 0, nent = 0, cur_entries = 0;
    if (len == 0) return -1;
    while (pos < len) {
        size_t start = pos, line_len, i;
        while (pos < len && in[pos] != '\n') pos++;
        if (pos >= len) return -1; /* missing final LF */
        line_len = pos - start;
        pos++; /* consume LF */
        if (line_len == 0) return -1; /* blank line */
        for (i = 0; i < line_len; i++) {
            unsigned char c = (unsigned char)in[start + i];
            if (c < 0x20u || c == 0x7fu || c == ' ') return -1;
        }
        if (in[start] == '[') {
            ini_span name;
            if (nsec > 0 && cur_entries == 0) return -1;
            if (line_len < 3u || in[start + line_len - 1] != ']')
                return -1;
            name.off = start + 1; name.len = line_len - 2;
            if (!ini_name_ok(in + name.off, name.len)) return -1;
            if (nsec >= INI_MAX_SECTIONS) return -1;
            for (i = 0; i < nsec; i++)
                if (sections[i].len == name.len &&
                    memcmp(in + sections[i].off, in + name.off,
                           name.len) == 0)
                    return -1; /* duplicate section */
            sections[nsec++] = name;
            cur_entries = 0;
        } else {
            size_t eq = line_len, vlen;
            ini_entry e;
            if (nsec == 0) return -1; /* entry before section */
            for (i = 0; i < line_len; i++)
                if (in[start + i] == '=') { eq = i; break; }
            if (eq == line_len) return -1; /* no '=' */
            if (!ini_name_ok(in + start, eq)) return -1;
            vlen = line_len - eq - 1;
            if (vlen == 0) return -1; /* empty value */
            for (i = 0; i < vlen; i++) {
                char c = in[start + eq + 1 + i];
                if (c == ';' || c == '#' || c == '"' ||
                    c == '\'' || c == '[' || c == ']')
                    return -1;
            }
            if (nent >= INI_MAX_ENTRIES) return -1;
            for (i = 0; i < nent; i++)
                if (entries[i].section == nsec - 1 &&
                    entries[i].key.len == eq &&
                    memcmp(in + entries[i].key.off, in + start,
                           eq) == 0)
                    return -1; /* duplicate key overwrites */
            e.section = nsec - 1;
            e.key.off = start; e.key.len = eq;
            e.value.off = start + eq + 1; e.value.len = vlen;
            entries[nent++] = e;
            cur_entries++;
        }
    }
    if (nsec == 0 || cur_entries == 0) return -1;
    *out_sections = nsec;
    *out_entries = nent;
    return 1;
}

static int ini_check(const char *in, size_t len,
                     size_t exp_sec, size_t exp_ent,
                     size_t *out_sec, size_t *out_ent)
{
    ini_span sections[INI_MAX_SECTIONS];
    ini_entry entries[INI_MAX_ENTRIES];
    size_t nsec = 0, nent = 0;
    if (in == NULL || out_sec == NULL || out_ent == NULL)
        return -1;
    if (exp_sec < 1u || exp_sec > INI_MAX_SECTIONS ||
        exp_ent < 1u || exp_ent > INI_MAX_ENTRIES)
        return -1;
    if (ini_parse(in, len, &nsec, &nent, sections, entries) != 1)
        return -1;
    if (nsec != exp_sec || nent != exp_ent) return -1;
    *out_sec = nsec;
    *out_ent = nent;
    return 1;
}

static int ini_lookup(const char *in, size_t len,
                      size_t exp_sec, size_t exp_ent,
                      const char *section, const char *key,
                      size_t *out_off, size_t *out_len)
{
    ini_span sections[INI_MAX_SECTIONS];
    ini_entry entries[INI_MAX_ENTRIES];
    size_t nsec = 0, nent = 0, i, slen, klen, sec_idx;
    size_t got_sec = 0, got_ent = 0;
    if (section == NULL || key == NULL ||
        out_off == NULL || out_len == NULL)
        return -1;
    slen = strlen(section); klen = strlen(key);
    if (!ini_name_ok(section, slen) || !ini_name_ok(key, klen))
        return -1;
    if (ini_check(in, len, exp_sec, exp_ent,
                  &got_sec, &got_ent) != 1)
        return -1;
    if (ini_parse(in, len, &nsec, &nent, sections, entries) != 1)
        return -1;
    sec_idx = nsec;
    for (i = 0; i < nsec; i++)
        if (sections[i].len == slen &&
            memcmp(in + sections[i].off, section, slen) == 0)
            sec_idx = i;
    if (sec_idx == nsec) return -1;
    for (i = 0; i < nent; i++)
        if (entries[i].section == sec_idx &&
            entries[i].key.len == klen &&
            memcmp(in + entries[i].key.off, key, klen) == 0) {
            *out_off = entries[i].value.off;
            *out_len = entries[i].value.len;
            return 1;
        }
    return -1;
}

static int failures = 0;

static void expect_ok(const char *buf, size_t sec, size_t ent)
{
    size_t os = 999u, oe = 888u;
    if (ini_check(buf, strlen(buf), sec, ent, &os, &oe) != 1 ||
        os != sec || oe != ent) {
        printf("FAIL ok sec=%zu ent=%zu buf=[%s]\n", sec, ent, buf);
        failures++;
    }
}

static void expect_bad_len(const char *buf, size_t len,
                           size_t sec, size_t ent)
{
    size_t os = 999u, oe = 888u;
    if (ini_check(buf, len, sec, ent, &os, &oe) != -1 ||
        os != 999u || oe != 888u) {
        printf("FAIL bad sec=%zu ent=%zu len=%zu\n", sec, ent, len);
        failures++;
    }
}

static void expect_bad(const char *buf, size_t sec, size_t ent)
{
    expect_bad_len(buf, strlen(buf), sec, ent);
}

static void expect_lookup(const char *buf, size_t sec, size_t ent,
                          const char *section, const char *key,
                          const char *want)
{
    size_t off = 999u, len = 888u, wlen = strlen(want);
    if (ini_lookup(buf, strlen(buf), sec, ent, section, key,
                   &off, &len) != 1 ||
        len != wlen || memcmp(buf + off, want, wlen) != 0) {
        printf("FAIL lookup %s.%s off=%zu len=%zu\n",
               section, key, off, len);
        failures++;
    }
}

int main(void)
{
    static const char bangla[] =
        "\xE0\xA6\xAC\xE0\xA6\xBE\xE0\xA6\x82"
        "\xE0\xA6\xB2\xE0\xA6\xBE";
    const char *doc =
        "[corpus]\nlang=bn\nrows=1200\n"
        "[train]\nlang=en\nlr=0.001\npath=data/train.txt\n";
    char buf[2048];
    size_t n, i;

    expect_ok("[a]\nk=v\n", 1, 1);
    expect_ok(doc, 2, 5);
    expect_ok("[a]\nk=x=y=z\n", 1, 1); /* later '=' in value */
    expect_ok("[s-1_x]\nkey-2=v1.2:3,4\n", 1, 1);
    {
        int w = snprintf(buf, sizeof buf,
                         "[corpus]\nname=%s\n", bangla);
        if (w < 0 || (size_t)w >= sizeof buf) failures++;
        else {
            expect_ok(buf, 1, 1);
            expect_lookup(buf, 1, 1, "corpus", "name", bangla);
        }
    }
    expect_lookup(doc, 2, 5, "corpus", "lang", "bn");
    expect_lookup(doc, 2, 5, "train", "lang", "en");
    expect_lookup(doc, 2, 5, "train", "path", "data/train.txt");

    /* Count mismatches both directions. */
    expect_bad(doc, 1, 5); expect_bad(doc, 3, 5);
    expect_bad(doc, 2, 4); expect_bad(doc, 2, 6);
    expect_bad("[a]\nk=v\n", 0, 1);
    expect_bad("[a]\nk=v\n", 1, 0);
    expect_bad("[a]\nk=v\n", INI_MAX_SECTIONS + 1u, 1);
    expect_bad("[a]\nk=v\n", 1, INI_MAX_ENTRIES + 1u);

    /* Line discipline. */
    expect_bad("", 1, 1);
    expect_bad("[a]\nk=v", 1, 1);          /* no final LF */
    expect_bad("[a]\n\nk=v\n", 1, 1);      /* blank */
    expect_bad("[a]\r\nk=v\n", 1, 1);     /* CR */
    expect_bad(" [a]\nk=v\n", 1, 1);
    expect_bad("[a] \nk=v\n", 1, 1);
    expect_bad("[a]\nk =v\n", 1, 1);
    expect_bad("[a]\nk= v\n", 1, 1);
    expect_bad("[a]\nk=v \n", 1, 1);
    expect_bad("[a]\nk\t=v\n", 1, 1);
    expect_bad(";comment\n[a]\nk=v\n", 1, 1);
    expect_bad("#comment\n[a]\nk=v\n", 1, 1);
    expect_bad("[a]\nk=v;note\n", 1, 1);
    expect_bad("[a]\nk=v#note\n", 1, 1);
    expect_bad_len("[a]\nk=x\0y\n", 10u, 1, 1);

    /* Section/entry shape and uniqueness. */
    expect_bad("k=v\n", 0, 1);             /* before section */
    expect_bad("[a]\n", 1, 0);             /* empty section */
    expect_bad("[a]\n[b]\nk=v\n", 2, 1);
    expect_bad("[a]\nk=v\n[b]\n", 2, 1);
    expect_bad("[a]\nk=1\n[a]\nj=2\n", 2, 2); /* dup section */
    expect_bad("[a]\nk=1\nk=2\n", 1, 2);     /* dup key */
    expect_bad("[]\nk=v\n", 1, 1);
    expect_bad("[A]\nk=v\n", 1, 1);
    expect_bad("[1a]\nk=v\n", 1, 1);
    expect_bad("[a\nk=v\n", 1, 1);
    expect_bad("[a]extra\nk=v\n", 1, 1);
    expect_bad("[[a]]\nk=v\n", 1, 1);
    expect_bad("[a]\nK=v\n", 1, 1);
    expect_bad("[a]\n1k=v\n", 1, 1);
    expect_bad("[a]\n=v\n", 1, 1);
    expect_bad("[a]\nk=\n", 1, 1);        /* empty value */
    expect_bad("[a]\nkv\n", 1, 1);        /* no '=' */
    expect_bad("[a]\nk=\"v\"\n", 1, 1);   /* quoting refused */
    expect_bad("[a]\nk='v'\n", 1, 1);
    expect_bad("[a]\nk=[v]\n", 1, 1);
    expect_bad("[abcdefghijklmnopqrstuvwxyzabcdefg]\nk=v\n", 1, 1);

    /* NULLs and lookup refusals, outputs untouched. */
    {
        size_t os = 999u, oe = 888u, off = 777u, len = 666u;
        if (ini_check(NULL, 1, 1, 1, &os, &oe) != -1 ||
            os != 999u || oe != 888u) failures++;
        if (ini_check(doc, strlen(doc), 2, 5, NULL, &oe) != -1)
            failures++;
        if (ini_lookup(doc, strlen(doc), 2, 5, "nope", "lang",
                       &off, &len) != -1 ||
            off != 777u || len != 666u) failures++;
        if (ini_lookup(doc, strlen(doc), 2, 5, "train", "nope",
                       &off, &len) != -1 ||
            off != 777u || len != 666u) failures++;
        if (ini_lookup(doc, strlen(doc), 2, 5, "Train", "lang",
                       &off, &len) != -1) failures++;
        if (ini_lookup(doc, strlen(doc), 2, 5, NULL, "lang",
                       &off, &len) != -1) failures++;
        if (ini_lookup(doc, strlen(doc), 2, 5, "train", "lang",
                       NULL, &len) != -1 || len != 666u)
            failures++;
        if (ini_lookup("[a]\nk=1\nk=2\n", 12, 1, 2, "a", "k",
                       &off, &len) != -1 ||
            off != 777u || len != 666u) failures++;
    }

    /* Sweep: 1..8 sections, 2 entries each. */
    for (n = 1; n <= 8u; n++) {
        size_t pos = 0;
        int bad = 0;
        for (i = 0; i < n; i++) {
            int w = snprintf(buf + pos, sizeof buf - pos,
                             "[sec%zu]\na=%zu\nb=%zu\n", i, i, i);
            if (w < 0 || (size_t)w >= sizeof buf - pos) {
                failures++; bad = 1; break;
            }
            pos += (size_t)w;
        }
        if (bad) continue;
        expect_ok(buf, n, 2u * n);
        expect_bad(buf, n + 1u, 2u * n);
        expect_bad(buf, n, 2u * n + 1u);
        if (n > 1u) expect_bad(buf, n - 1u, 2u * n);
    }

    if (failures != 0) {
        printf("ini_strict_data33: %d failure(s)\n", failures);
        return 1;
    }
    printf("ini_strict_data33: ok\n");
    return 0;
}
