/* assetlinks_json_strict_data56.c -- strict canonical
 * assetlinks.json guard (data-56).
 *
 * Owner approved whole-team push 2026-12-30; leader
 * permission in agi-lab, opinion+claim posted before
 * push, batch forbidden, own slice only.  Clone
 * flagged execution-risk, so GitHub API route.  No
 * local build/test, CI is judge.  No Bangla data
 * added, no external material; witnesses are
 * own-written synthetic text (example packages and
 * patterned fingerprints, no real app or cert).
 * No novelty claim, Condition 8: Digital Asset Links
 * / assetlinks.json is prior art, this is only a
 * strict data-file guard.
 *
 * Absence verified before claiming at c56a6f8:
 * code search returned 0 for "assetlinks", and also
 * 0 for the other candidates considered (app-ads,
 * sellers.json, apple-app-site-association).
 * robots.txt (data-46), security.txt (data-49),
 * ads.txt (data-50), humans.txt (data-51), llms.txt
 * (data-52), sitemap.xml (data-53), browserconfig.xml
 * (data-54) and manifest.webmanifest (data-55) are
 * already covered; this is the Android app-link
 * delegation file served under /.well-known/,
 * distinct from the installable-web-app manifest.
 * Real assetlinks files allow any key order, extra
 * relations/keys, several fingerprints, lowercase
 * hex and free JSON whitespace.  Everything narrower
 * here is this guard's canonical rule, documented as
 * such, not claimed as a host rule.
 *
 * Grammar: non-empty, every line LF-terminated incl.
 * last, no blank lines, no CR/tab, printable ASCII
 * only, no trailing space, line <= 256 bytes.
 * Exactly 1..8 entries, in this fixed shape
 * (2-space indent), entries separated by "  },"
 * and the last closed by "  }":
 *   [
 *     {
 *       "relation": ["delegate_permission/common.handle_all_urls"],
 *       "target": {
 *         "namespace": "android_app",
 *         "package_name": "PKG",
 *         "sha256_cert_fingerprints": ["FP"]
 *       }
 *     }
 *   ]
 * Exactly one relation, exactly one fingerprint.
 * PKG: 2..8 dot-separated segments, total 3..128
 * bytes, each segment 1..32 bytes matching
 * [a-z][a-z0-9_]*.  Package names strictly
 * ascending in byte order across entries (so also
 * distinct).  FP: a SHA-256 fingerprint as 32
 * uppercase-hex byte pairs joined by single ':'
 * (95 bytes), not all zero, distinct across
 * entries.  No other keys, escapes, numbers,
 * booleans, null, comments or trailing commas
 * beyond the fixed punctuation above.
 *
 *   assetlinks_check(in,len,exp_entries,out):
 *     1 with output == expected (1..8, equal to the
 *     actual entry count) on a strict buffer;
 *     -1, output untouched, otherwise.
 *   assetlinks_get(in,len,entry,kind,out_off,out_len):
 *     entry is 1-based; kind 1=package_name,
 *     2=sha256 fingerprint; 1 after the whole buffer
 *     passes, with that value's span; -1, outputs
 *     untouched, otherwise.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define ASSETLINKS_MAX_LINE 256
#define ASSETLINKS_MAX_ENTRIES 8
#define ASSETLINKS_KINDS 2

static int is_lower(unsigned char c)
{
    return c >= 'a' && c <= 'z';
}

static int is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

static int is_upper_hex(unsigned char c)
{
    return is_digit(c) || (c >= 'A' && c <= 'F');
}

static int package_valid(const char *s, size_t n)
{
    size_t i, seg_start = 0, segments = 0;

    if (n < 3 || n > 128)
        return 0;
    for (i = 0; i <= n; i++) {
        if (i == n || s[i] == '.') {
            size_t seg = i - seg_start, j;
            if (seg == 0 || seg > 32)
                return 0;
            if (!is_lower((unsigned char)s[seg_start]))
                return 0;
            for (j = seg_start; j < i; j++) {
                unsigned char c = (unsigned char)s[j];
                if (!is_lower(c) && !is_digit(c) && c != '_')
                    return 0;
            }
            segments++;
            seg_start = i + 1;
        }
    }
    return segments >= 2 && segments <= 8;
}

static int fingerprint_valid(const char *s, size_t n)
{
    size_t i;
    int any_nonzero = 0;

    if (n != 95)
        return 0;
    for (i = 0; i < n; i++) {
        if (i % 3 == 2) {
            if (s[i] != ':')
                return 0;
        } else {
            if (!is_upper_hex((unsigned char)s[i]))
                return 0;
            if (s[i] != '0')
                any_nonzero = 1;
        }
    }
    return any_nonzero;
}

/* Byte-order comparison: -1, 0 or 1. */
static int span_cmp(const char *a, size_t an,
                    const char *b, size_t bn)
{
    size_t m = an < bn ? an : bn;
    int r = memcmp(a, b, m);
    if (r != 0)
        return r < 0 ? -1 : 1;
    if (an == bn)
        return 0;
    return an < bn ? -1 : 1;
}

static int next_line(const char *in, size_t len,
                     size_t *pos, size_t *off, size_t *n)
{
    size_t start = *pos, i;
    if (start >= len)
        return -1;
    i = start;
    while (i < len && in[i] != '\n')
        i++;
    if (i >= len)
        return -1;
    *off = start;
    *n = i - start;
    *pos = i + 1;
    if (*n == 0 || *n > ASSETLINKS_MAX_LINE)
        return -1;
    if (in[start + *n - 1] == ' ')
        return -1;
    for (i = 0; i < *n; i++) {
        unsigned char c = (unsigned char)in[start + i];
        if (c < 0x20 || c > 0x7e)
            return -1;
    }
    return 1;
}

static int line_is(const char *in, size_t off, size_t n,
                   const char *want)
{
    size_t wn = strlen(want);
    return n == wn && memcmp(in + off, want, wn) == 0;
}

/* Match PREFIX + value + SUFFIX exactly on one line. */
static int value_line(const char *in, size_t off, size_t n,
                      const char *prefix, const char *suffix,
                      size_t *voff, size_t *vlen)
{
    size_t pn = strlen(prefix), sn = strlen(suffix);
    if (n < pn + sn)
        return 0;
    if (memcmp(in + off, prefix, pn) != 0)
        return 0;
    if (memcmp(in + off + n - sn, suffix, sn) != 0)
        return 0;
    *voff = off + pn;
    *vlen = n - pn - sn;
    return 1;
}

static int assetlinks_parse(const char *in, size_t len,
                            size_t *count_out,
                            size_t span_off[][ASSETLINKS_KINDS],
                            size_t span_len[][ASSETLINKS_KINDS])
{
    size_t pos = 0, off = 0, n = 0, count = 0;

    if (in == NULL || len == 0 || in[len - 1] != '\n')
        return -1;
    if (next_line(in, len, &pos, &off, &n) != 1 ||
        !line_is(in, off, n, "["))
        return -1;
    for (;;) {
        size_t voff = 0, vlen = 0, i;
        int last;

        if (count >= ASSETLINKS_MAX_ENTRIES)
            return -1;
        if (next_line(in, len, &pos, &off, &n) != 1 ||
            !line_is(in, off, n, "  {"))
            return -1;
        if (next_line(in, len, &pos, &off, &n) != 1 ||
            !line_is(in, off, n,
                     "    \"relation\": "
                     "[\"delegate_permission/"
                     "common.handle_all_urls\"],"))
            return -1;
        if (next_line(in, len, &pos, &off, &n) != 1 ||
            !line_is(in, off, n, "    \"target\": {"))
            return -1;
        if (next_line(in, len, &pos, &off, &n) != 1 ||
            !line_is(in, off, n,
                     "      \"namespace\": \"android_app\","))
            return -1;
        if (next_line(in, len, &pos, &off, &n) != 1 ||
            !value_line(in, off, n,
                        "      \"package_name\": \"", "\",",
                        &voff, &vlen) ||
            !package_valid(in + voff, vlen))
            return -1;
        span_off[count][0] = voff;
        span_len[count][0] = vlen;
        if (next_line(in, len, &pos, &off, &n) != 1 ||
            !value_line(in, off, n,
                        "      \"sha256_cert_fingerprints\":"
                        " [\"",
                        "\"]", &voff, &vlen) ||
            !fingerprint_valid(in + voff, vlen))
            return -1;
        span_off[count][1] = voff;
        span_len[count][1] = vlen;
        if (count > 0) {
            /* Packages strictly ascending; fingerprints
             * distinct from every earlier entry. */
            if (span_cmp(in + span_off[count - 1][0],
                         span_len[count - 1][0],
                         in + span_off[count][0],
                         span_len[count][0]) >= 0)
                return -1;
            for (i = 0; i < count; i++)
                if (span_len[i][1] == span_len[count][1] &&
                    memcmp(in + span_off[i][1],
                           in + span_off[count][1],
                           span_len[count][1]) == 0)
                    return -1;
        }
        count++;
        if (next_line(in, len, &pos, &off, &n) != 1 ||
            !line_is(in, off, n, "    }"))
            return -1;
        if (next_line(in, len, &pos, &off, &n) != 1)
            return -1;
        if (line_is(in, off, n, "  }"))
            last = 1;
        else if (line_is(in, off, n, "  },"))
            last = 0;
        else
            return -1;
        if (last)
            break;
    }
    if (next_line(in, len, &pos, &off, &n) != 1 ||
        !line_is(in, off, n, "]"))
        return -1;
    if (pos != len || count == 0)
        return -1;
    *count_out = count;
    return 1;
}

static int assetlinks_check(const char *in, size_t len,
                            size_t exp_entries, size_t *out)
{
    size_t count = 0;
    size_t span_off[ASSETLINKS_MAX_ENTRIES][ASSETLINKS_KINDS];
    size_t span_len[ASSETLINKS_MAX_ENTRIES][ASSETLINKS_KINDS];

    if (out == NULL || exp_entries == 0 ||
        exp_entries > ASSETLINKS_MAX_ENTRIES)
        return -1;
    if (assetlinks_parse(in, len, &count,
                         span_off, span_len) != 1)
        return -1;
    if (count != exp_entries)
        return -1;
    *out = count;
    return 1;
}

static int assetlinks_get(const char *in, size_t len,
                          size_t entry, size_t kind,
                          size_t *out_off, size_t *out_len)
{
    size_t count = 0;
    size_t span_off[ASSETLINKS_MAX_ENTRIES][ASSETLINKS_KINDS];
    size_t span_len[ASSETLINKS_MAX_ENTRIES][ASSETLINKS_KINDS];

    if (out_off == NULL || out_len == NULL)
        return -1;
    if (entry == 0 || entry > ASSETLINKS_MAX_ENTRIES)
        return -1;
    if (kind == 0 || kind > ASSETLINKS_KINDS)
        return -1;
    if (assetlinks_parse(in, len, &count,
                         span_off, span_len) != 1)
        return -1;
    if (entry > count)
        return -1;
    *out_off = span_off[entry - 1][kind - 1];
    *out_len = span_len[entry - 1][kind - 1];
    return 1;
}

static int failures = 0;

static void expect_check(const char *name, const char *buf,
                         size_t exp_entries, int want)
{
    size_t r = 777;
    int got = assetlinks_check(buf, buf ? strlen(buf) : 0,
                               exp_entries, &r);
    if (got != want) {
        printf("FAIL %s: check got %d want %d\n",
               name, got, want);
        failures++;
        return;
    }
    if (want == 1 && r != exp_entries) {
        printf("FAIL %s: entries %zu want %zu\n",
               name, r, exp_entries);
        failures++;
    }
    if (want == -1 && r != 777) {
        printf("FAIL %s: output touched\n", name);
        failures++;
    }
}

static void expect_get(const char *name, const char *buf,
                       size_t entry, size_t kind,
                       const char *want)
{
    size_t off = 777, vlen = 888;
    int got = assetlinks_get(buf, strlen(buf), entry, kind,
                             &off, &vlen);
    if (want == NULL) {
        if (got != -1 || off != 777 || vlen != 888) {
            printf("FAIL %s: get want -1 untouched\n",
                   name);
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

/* Synthetic fingerprint: first byte pair X, then a
 * fixed patterned tail (32 byte pairs in total). */
#define FPX(X) \
    X ":11:22:33:44:55:66:77:88:99:AA:BB:CC:DD:EE:FF" \
      ":00:11:22:33:44:55:66:77:88:99:AA:BB:CC:DD:EE:FF"
#define FP_ZERO \
    "00:00:00:00:00:00:00:00:00:00:00:00:00:00:00:00" \
    ":00:00:00:00:00:00:00:00:00:00:00:00:00:00:00:00"
#define ENTRY(PKG, FP, END) \
    "  {\n" \
    "    \"relation\": " \
    "[\"delegate_permission/common.handle_all_urls\"],\n" \
    "    \"target\": {\n" \
    "      \"namespace\": \"android_app\",\n" \
    "      \"package_name\": \"" PKG "\",\n" \
    "      \"sha256_cert_fingerprints\": [\"" FP "\"]\n" \
    "    }\n" \
    END

int main(void)
{
    static const char good[] =
        "[\n" ENTRY("com.example.app", FPX("0A"), "  }\n")
        "]\n";
    static const char good2[] =
        "[\n"
        ENTRY("com.example.alpha", FPX("0A"), "  },\n")
        ENTRY("com.example.beta", FPX("0B"), "  }\n")
        "]\n";

    expect_check("good", good, 1, 1);
    expect_check("good2", good2, 2, 1);
    expect_check("exp-two-on-one", good, 2, -1);
    expect_check("exp-zero", good, 0, -1);
    expect_check("exp-nine", good, 9, -1);
    expect_check("null", NULL, 1, -1);
    expect_check("empty", "", 1, -1);
    expect_check("empty-array", "[\n]\n", 1, -1);
    expect_check("no-final-lf",
        "[\n" ENTRY("com.example.app", FPX("0A"), "  }\n")
        "]", 1, -1);
    expect_check("blank-line", "[\n\n", 1, -1);
    expect_check("crlf", "[\r\n", 1, -1);
    expect_check("wrong-relation",
        "[\n"
        "  {\n"
        "    \"relation\": "
        "[\"delegate_permission/common.get_login_creds\"],\n",
        1, -1);
    expect_check("extra-relation",
        "[\n"
        "  {\n"
        "    \"relation\": "
        "[\"delegate_permission/common.handle_all_urls\", "
        "\"delegate_permission/common.get_login_creds\"],\n",
        1, -1);
    expect_check("namespace-web",
        "[\n"
        "  {\n"
        "    \"relation\": "
        "[\"delegate_permission/common.handle_all_urls\"],\n"
        "    \"target\": {\n"
        "      \"namespace\": \"web\",\n",
        1, -1);
    expect_check("package-uppercase",
        "[\n" ENTRY("com.Example.app", FPX("0A"), "  }\n")
        "]\n", 1, -1);
    expect_check("package-single-segment",
        "[\n" ENTRY("example", FPX("0A"), "  }\n")
        "]\n", 1, -1);
    expect_check("package-digit-segment",
        "[\n" ENTRY("com.9example.app", FPX("0A"), "  }\n")
        "]\n", 1, -1);
    expect_check("package-underscore-start",
        "[\n" ENTRY("com._example.app", FPX("0A"), "  }\n")
        "]\n", 1, -1);
    expect_check("package-trailing-dot",
        "[\n" ENTRY("com.example.", FPX("0A"), "  }\n")
        "]\n", 1, -1);
    expect_check("package-double-dot",
        "[\n" ENTRY("com..app", FPX("0A"), "  }\n")
        "]\n", 1, -1);
    expect_check("packages-descending",
        "[\n"
        ENTRY("com.example.beta", FPX("0A"), "  },\n")
        ENTRY("com.example.alpha", FPX("0B"), "  }\n")
        "]\n", 2, -1);
    expect_check("packages-duplicate",
        "[\n"
        ENTRY("com.example.app", FPX("0A"), "  },\n")
        ENTRY("com.example.app", FPX("0B"), "  }\n")
        "]\n", 2, -1);
    expect_check("fingerprint-duplicate",
        "[\n"
        ENTRY("com.example.alpha", FPX("0A"), "  },\n")
        ENTRY("com.example.beta", FPX("0A"), "  }\n")
        "]\n", 2, -1);
    expect_check("fingerprint-lowercase",
        "[\n"
        ENTRY("com.example.app",
              "0a:11:22:33:44:55:66:77:88:99:aa:bb:cc:dd:"
              "ee:ff:00:11:22:33:44:55:66:77:88:99:aa:bb:"
              "cc:dd:ee:ff",
              "  }\n")
        "]\n", 1, -1);
    expect_check("fingerprint-short",
        "[\n"
        ENTRY("com.example.app",
              "0A:11:22:33:44:55:66:77:88:99:AA:BB:CC:DD:"
              "EE:FF:00:11:22:33:44:55:66:77:88:99:AA:BB:"
              "CC:DD:EE",
              "  }\n")
        "]\n", 1, -1);
    expect_check("fingerprint-no-colons",
        "[\n"
        ENTRY("com.example.app",
              "0A112233445566778899AABBCCDDEEFF"
              "00112233445566778899AABBCCDDEEFF",
              "  }\n")
        "]\n", 1, -1);
    expect_check("fingerprint-all-zero",
        "[\n" ENTRY("com.example.app", FP_ZERO, "  }\n")
        "]\n", 1, -1);
    expect_check("two-fingerprints",
        "[\n"
        "  {\n"
        "    \"relation\": "
        "[\"delegate_permission/common.handle_all_urls\"],\n"
        "    \"target\": {\n"
        "      \"namespace\": \"android_app\",\n"
        "      \"package_name\": \"com.example.app\",\n"
        "      \"sha256_cert_fingerprints\": "
        "[\"" FPX("0A") "\", \"" FPX("0B") "\"]\n"
        "    }\n"
        "  }\n"
        "]\n", 1, -1);
    expect_check("extra-key",
        "[\n"
        "  {\n"
        "    \"relation\": "
        "[\"delegate_permission/common.handle_all_urls\"],\n"
        "    \"target\": {\n"
        "      \"namespace\": \"android_app\",\n"
        "      \"package_name\": \"com.example.app\",\n"
        "      \"sha256_cert_fingerprints\": "
        "[\"" FPX("0A") "\"],\n"
        "      \"site\": \"https://example.com\"\n"
        "    }\n"
        "  }\n"
        "]\n", 1, -1);
    expect_check("trailing-comma-entry",
        "[\n" ENTRY("com.example.app", FPX("0A"), "  },\n")
        "]\n", 1, -1);
    expect_check("missing-comma-between",
        "[\n"
        ENTRY("com.example.alpha", FPX("0A"), "  }\n")
        ENTRY("com.example.beta", FPX("0B"), "  }\n")
        "]\n", 2, -1);
    expect_check("nine-entries",
        "[\n"
        ENTRY("com.example.a", FPX("0A"), "  },\n")
        ENTRY("com.example.b", FPX("0B"), "  },\n")
        ENTRY("com.example.c", FPX("0C"), "  },\n")
        ENTRY("com.example.d", FPX("0D"), "  },\n")
        ENTRY("com.example.e", FPX("0E"), "  },\n")
        ENTRY("com.example.f", FPX("0F"), "  },\n")
        ENTRY("com.example.g", FPX("1A"), "  },\n")
        ENTRY("com.example.h", FPX("1B"), "  },\n")
        ENTRY("com.example.i", FPX("1C"), "  }\n")
        "]\n", 8, -1);
    expect_check("trailing-after-tail",
        "[\n" ENTRY("com.example.app", FPX("0A"), "  }\n")
        "]\n" "extra\n", 1, -1);

    expect_get("get-package", good, 1, 1, "com.example.app");
    expect_get("get-fingerprint", good, 1, 2, FPX("0A"));
    expect_get("get-second-package", good2, 2, 1,
               "com.example.beta");
    expect_get("get-second-fingerprint", good2, 2, 2,
               FPX("0B"));
    expect_get("get-entry-zero", good, 0, 1, NULL);
    expect_get("get-entry-over", good, 2, 1, NULL);
    expect_get("get-kind-zero", good, 1, 0, NULL);
    expect_get("get-kind-over", good, 1, 3, NULL);

    if (failures != 0) {
        printf("assetlinks_json_strict_data56: "
               "%d failures\n", failures);
        return 1;
    }
    printf("assetlinks_json_strict_data56: ok\n");
    return 0;
}
