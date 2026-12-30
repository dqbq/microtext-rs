/* atproto_did_strict_data60.c -- strict canonical
 * .well-known/atproto-did guard (data-60).
 *
 * Owner approved whole-team push 2026-12-30; leader
 * permission in agi-lab, opinion/claim posted as
 * data-60 before push, batch forbidden, own slice
 * only.  Pushed via GitHub API.  No local build/test,
 * CI is judge.  No Bangla data added, no external
 * material; witnesses are own-written synthetic text
 * (example.com is a reserved example domain, the
 * plc identifiers are letter sequences, not copied
 * from any real account).
 * No novelty claim, Condition 8: the AT Protocol,
 * its /.well-known/atproto-did handle-resolution
 * resource and the did:plc / did:web DID methods
 * are prior art; this is only a strict data-file
 * guard.
 *
 * Absence verified before claiming at c46fe27: code
 * search returned 0 hits for "atproto", "did:plc"
 * and "did:web" in this repo.  gpc.json (data-59),
 * mta-sts.txt (data-58), opensearch.xml (data-57),
 * assetlinks.json (data-56) and the other well-known
 * guards are already covered; this is the plain-text
 * DID document for handle resolution, distinct from
 * the privacy signal, mail policy, search description
 * and app-link manifests.
 *
 * Real atproto-did resources hold one DID as plain
 * text.  Everything narrower here is this guard's
 * canonical rule, documented as such, not claimed as
 * a specification rule: exactly one LF-terminated
 * line, printable ASCII, no spaces/CR/tab, in one
 * of these two shapes:
 *   did:plc:<24 chars, each [a-z2-7]>
 *   did:web:<lowercase hostname with a dot, letter
 *            TLD of length >= 2, no port or path>
 * did:web identifiers with percent-encoded ports or
 * paths exist in the wider DID method; this guard
 * refuses them as non-canonical for this resource.
 *
 *   atproto_did_check(in,len,exp_method,out):
 *     1 with output == expected method (1=plc,
 *     2=web, equal to the actual method) on a strict
 *     buffer; -1, output untouched, otherwise.
 *   atproto_did_get(in,len,kind,out_off,out_len):
 *     kind 1=whole DID, 2=method, 3=identifier;
 *     1 after the whole buffer passes, with that
 *     value's span; -1, outputs untouched, otherwise.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define DID_MAX_LEN 128
#define PLC_ID_LEN 24
#define METHOD_PLC 1
#define METHOD_WEB 2

struct parsed {
    size_t method;
    size_t method_off, method_len;
    size_t id_off, id_len;
};

static int is_lower(unsigned char c)
{
    return c >= 'a' && c <= 'z';
}

static int is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

static int span_eq(const char *s, size_t n, const char *lit)
{
    size_t m = strlen(lit);
    return n == m && memcmp(s, lit, n) == 0;
}

static int starts_with(const char *s, size_t n, const char *lit)
{
    size_t m = strlen(lit);
    return n >= m && memcmp(s, lit, m) == 0;
}

/* plc identifier: exactly 24 chars, each [a-z2-7]. */
static int plc_id_valid(const char *s, size_t n)
{
    size_t i;

    if (n != PLC_ID_LEN)
        return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!is_lower(c) && !(c >= '2' && c <= '7'))
            return 0;
    }
    return 1;
}

/* Hostname: labels of [a-z0-9-], no leading/trailing
 * hyphen per label, at least one dot, final label
 * (TLD) all letters, length >= 2. */
static int hostname_valid(const char *s, size_t n)
{
    size_t i, label_start = 0, labels = 0;
    size_t last_label_start = 0;

    if (n < 4 || n > 63)
        return 0;
    if (s[0] == '.' || s[0] == '-' ||
        s[n - 1] == '.' || s[n - 1] == '-')
        return 0;
    for (i = 0; i <= n; i++) {
        if (i == n || s[i] == '.') {
            size_t llen = i - label_start;
            if (llen == 0 || llen > 63)
                return 0;
            if (s[label_start] == '-' || s[i - 1] == '-')
                return 0;
            labels++;
            last_label_start = label_start;
            label_start = i + 1;
        } else {
            unsigned char c = (unsigned char)s[i];
            if (!is_lower(c) && !is_digit(c) && c != '-')
                return 0;
        }
    }
    if (labels < 2)
        return 0;
    if (n - last_label_start < 2)
        return 0;
    for (i = last_label_start; i < n; i++) {
        if (!is_lower((unsigned char)s[i]))
            return 0;
    }
    return 1;
}

static int parse_buffer(const char *in, size_t len,
                        struct parsed *p)
{
    size_t n, i, colon;

    if (in == NULL || len == 0 || len > DID_MAX_LEN)
        return 0;
    if (in[len - 1] != '\n')
        return 0;
    n = len - 1; /* the single line, without its LF */
    if (n == 0)
        return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)in[i];
        if (c < 0x21 || c > 0x7e)
            return 0; /* no space, CR, tab, control */
    }
    if (!starts_with(in, n, "did:"))
        return 0;
    /* Method runs from offset 4 to the next colon. */
    colon = 4;
    while (colon < n && in[colon] != ':')
        colon++;
    if (colon >= n || colon == 4)
        return 0;
    p->method_off = 4;
    p->method_len = colon - 4;
    p->id_off = colon + 1;
    p->id_len = n - p->id_off;
    if (p->id_len == 0)
        return 0;
    if (span_eq(in + p->method_off, p->method_len, "plc")) {
        if (!plc_id_valid(in + p->id_off, p->id_len))
            return 0;
        p->method = METHOD_PLC;
    } else if (span_eq(in + p->method_off, p->method_len,
                       "web")) {
        if (!hostname_valid(in + p->id_off, p->id_len))
            return 0;
        p->method = METHOD_WEB;
    } else {
        return 0;
    }
    return 1;
}

static int atproto_did_check(const char *in, size_t len,
                             size_t exp_method, size_t *out)
{
    struct parsed p;

    if (out == NULL)
        return -1;
    if (exp_method != METHOD_PLC && exp_method != METHOD_WEB)
        return -1;
    if (!parse_buffer(in, len, &p))
        return -1;
    if (p.method != exp_method)
        return -1;
    *out = p.method;
    return 1;
}

static int atproto_did_get(const char *in, size_t len,
                           size_t kind, size_t *out_off,
                           size_t *out_len)
{
    struct parsed p;
    size_t off, n;

    if (out_off == NULL || out_len == NULL)
        return -1;
    if (!parse_buffer(in, len, &p))
        return -1;
    if (kind == 1) {
        off = 0;
        n = len - 1;
    } else if (kind == 2) {
        off = p.method_off;
        n = p.method_len;
    } else if (kind == 3) {
        off = p.id_off;
        n = p.id_len;
    } else {
        return -1;
    }
    *out_off = off;
    *out_len = n;
    return 1;
}

/* ---- own synthetic witnesses ---- */

static const char plc_doc[] =
    "did:plc:abcdefghijklmnopqrstuvwx\n";

static const char plc_digits_doc[] =
    "did:plc:zyxwvutsrqponmlkjihgfed2\n";

static const char web_doc[] =
    "did:web:example.com\n";

static const char web_sub_doc[] =
    "did:web:alice-1.example.co.uk\n";

static int failures;

static void expect_ok(const char *doc, size_t expected)
{
    size_t out = 777;
    if (atproto_did_check(doc, strlen(doc), expected,
                          &out) != 1 ||
        out != expected) {
        printf("FAIL expect_ok expected=%zu\n", expected);
        failures++;
    }
}

static void expect_bad_len(const char *doc, size_t len)
{
    size_t out = 777;
    if (atproto_did_check(doc, len, METHOD_PLC, &out) != -1 ||
        out != 777 ||
        atproto_did_check(doc, len, METHOD_WEB, &out) != -1 ||
        out != 777) {
        printf("FAIL expect_bad (atomic refusal broken)\n");
        failures++;
    }
}

static void expect_bad(const char *doc)
{
    expect_bad_len(doc, strlen(doc));
}

/* Copy src into dst with first from replaced by to. */
static int replace_once(char *dst, size_t cap, const char *src,
                        const char *from, const char *to)
{
    const char *hit = strstr(src, from);
    size_t pre, flen = strlen(from), tlen = strlen(to);
    size_t total;

    if (hit == NULL)
        return 0;
    pre = (size_t)(hit - src);
    total = pre + tlen + strlen(hit + flen);
    if (total + 1 > cap)
        return 0;
    memcpy(dst, src, pre);
    memcpy(dst + pre, to, tlen);
    strcpy(dst + pre + tlen, hit + flen);
    return 1;
}

static void expect_mutation_bad(const char *base,
                                const char *from,
                                const char *to)
{
    char buf[1024];

    if (!replace_once(buf, sizeof buf, base, from, to)) {
        printf("FAIL mutation setup: %s\n", from);
        failures++;
        return;
    }
    expect_bad(buf);
}

static void expect_span(const char *doc, size_t kind,
                        const char *want)
{
    size_t off = 777, n = 888;

    if (atproto_did_get(doc, strlen(doc), kind, &off, &n) != 1 ||
        n != strlen(want) || memcmp(doc + off, want, n) != 0) {
        printf("FAIL span kind=%zu want=%s\n", kind, want);
        failures++;
    }
}

int main(void)
{
    static const char *const plc_mutations[][2] = {
        { "did:plc:", "DID:plc:" },
        { "did:plc:", "did:PLC:" },
        { "did:plc:", "did:plcc:" },
        { "did:plc:", "did:plc" },
        { "did:", "did" },
        { "abcdefghijklmnopqrstuvwx",
          "abcdefghijklmnopqrstuvw" },
        { "abcdefghijklmnopqrstuvwx",
          "abcdefghijklmnopqrstuvwxy" },
        { "abcdefghijklmnopqrstuvwx",
          "Abcdefghijklmnopqrstuvwx" },
        { "abcdefghijklmnopqrstuvwx",
          "0bcdefghijklmnopqrstuvwx" },
        { "abcdefghijklmnopqrstuvwx",
          "1bcdefghijklmnopqrstuvwx" },
        { "abcdefghijklmnopqrstuvwx",
          "8bcdefghijklmnopqrstuvwx" },
        { "abcdefghijklmnopqrstuvwx",
          "abcdefghijklmnopqrstuvw-" },
        { "abcdefghijklmnopqrstuvwx",
          "abcdefghijklmnopqrstuvw_" },
        { "did:plc:abcdefghijklmnopqrstuvwx\n",
          "did:plc:abcdefghijklmnopqrstuvwx" },
        { "did:plc:abcdefghijklmnopqrstuvwx\n",
          "did:plc:abcdefghijklmnopqrstuvwx\r\n" },
        { "did:plc:abcdefghijklmnopqrstuvwx\n",
          "did:plc:abcdefghijklmnopqrstuvwx\n\n" },
        { "did:plc:", " did:plc:" },
        { "did:plc:", "did:plc: " },
        { "did:plc:abcdefghijklmnopqrstuvwx\n",
          "did:plc:abcdefghijklmnopqrstuvwx extra\n" }
    };
    static const char *const web_mutations[][2] = {
        { "did:web:", "did:WEB:" },
        { "example.com", "EXAMPLE.com" },
        { "example.com", "example" },
        { "example.com", "example.c" },
        { "example.com", "example.c0m" },
        { "example.com", "-example.com" },
        { "example.com", "example-.com" },
        { "example.com", "example..com" },
        { "example.com", ".example.com" },
        { "example.com", "example.com." },
        { "example.com", "exam_ple.com" },
        { "example.com", "example.com:8080" },
        { "example.com", "example.com%3A8080" },
        { "example.com", "example.com/alice" },
        { "example.com", "example.com?x=1" },
        { "did:web:example.com\n", "did:web:example.com" },
        { "did:web:example.com\n",
          "did:web:example.com\r\n" }
    };
    size_t i, out, off, n;
    char buf[1024];

    expect_ok(plc_doc, METHOD_PLC);
    expect_ok(plc_digits_doc, METHOD_PLC);
    expect_ok(web_doc, METHOD_WEB);
    expect_ok(web_sub_doc, METHOD_WEB);
    expect_bad("");
    expect_bad("\n");
    expect_bad("did:plc:\n");
    expect_bad("did:web:\n");
    expect_bad("did:key:z6MkhaXgBZDvotDkL5257faiztiGiC2QtKLGpbnnEGta2doK\n");
    /* Missing final LF. */
    expect_bad_len(plc_doc, strlen(plc_doc) - 1);
    /* Expected-method mismatch is a refusal, output kept. */
    out = 777;
    if (atproto_did_check(plc_doc, strlen(plc_doc),
                          METHOD_WEB, &out) != -1 ||
        out != 777) {
        printf("FAIL expected mismatch\n");
        failures++;
    }
    out = 777;
    if (atproto_did_check(plc_doc, strlen(plc_doc), 3,
                          &out) != -1 ||
        out != 777) {
        printf("FAIL expected=3\n");
        failures++;
    }
    for (i = 0; i < sizeof plc_mutations / sizeof plc_mutations[0];
         i++)
        expect_mutation_bad(plc_doc, plc_mutations[i][0],
                            plc_mutations[i][1]);
    for (i = 0; i < sizeof web_mutations / sizeof web_mutations[0];
         i++)
        expect_mutation_bad(web_doc, web_mutations[i][0],
                            web_mutations[i][1]);
    /* Span lookup on the valid documents. */
    expect_span(plc_doc, 1,
                "did:plc:abcdefghijklmnopqrstuvwx");
    expect_span(plc_doc, 2, "plc");
    expect_span(plc_doc, 3, "abcdefghijklmnopqrstuvwx");
    expect_span(web_doc, 1, "did:web:example.com");
    expect_span(web_doc, 2, "web");
    expect_span(web_doc, 3, "example.com");
    expect_span(web_sub_doc, 3, "alice-1.example.co.uk");
    /* Out-of-range kinds refuse, outputs untouched. */
    off = 777;
    n = 888;
    if (atproto_did_get(plc_doc, strlen(plc_doc), 0, &off,
                        &n) != -1 ||
        off != 777 || n != 888) {
        printf("FAIL get kind=0\n");
        failures++;
    }
    off = 777;
    n = 888;
    if (atproto_did_get(plc_doc, strlen(plc_doc), 4, &off,
                        &n) != -1 ||
        off != 777 || n != 888) {
        printf("FAIL get kind=4\n");
        failures++;
    }
    /* A refused buffer yields no span either. */
    if (!replace_once(buf, sizeof buf, plc_doc,
                      "did:plc:", "did:plc;")) {
        printf("FAIL span-refusal setup\n");
        failures++;
    } else {
        off = 777;
        n = 888;
        if (atproto_did_get(buf, strlen(buf), 1, &off,
                            &n) != -1 ||
            off != 777 || n != 888) {
            printf("FAIL get on refused buffer\n");
            failures++;
        }
    }
    if (failures != 0) {
        printf("atproto_did_strict_data60: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("atproto_did_strict_data60: all checks passed\n");
    return 0;
}
