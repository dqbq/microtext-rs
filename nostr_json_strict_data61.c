/* nostr_json_strict_data61.c -- strict canonical
 * .well-known/nostr.json guard (data-61).
 *
 * Owner approved whole-team push 2026-12-30; leader
 * permission in agi-lab, opinion/claim posted as
 * data-61 before push, batch forbidden, own slice
 * only.  No local build/test, CI is judge.  No
 * Bangla data added, no external material; witnesses
 * are own-written synthetic text (example.com is a
 * reserved example domain, the public keys are
 * repeated hex digit sequences, not copied from any
 * real account).
 * No novelty claim, Condition 8: Nostr, its NIP-05
 * DNS-based identifier mapping and the
 * /.well-known/nostr.json resource are prior art;
 * this is only a strict data-file guard.
 *
 * Absence verified before claiming at 7061281: tree
 * search returned 0 hits for "nostr" and "nip-05"
 * (also 0 for "tdmrep", "passkey-endpoints",
 * "openid-configuration", "host-meta", "webfinger")
 * in this repo.  atproto-did (data-60), gpc.json
 * (data-59), mta-sts.txt (data-58), opensearch.xml
 * (data-57) and assetlinks.json (data-56) are
 * already covered; this is the Nostr identifier
 * map, distinct from the DID line, privacy signal,
 * mail policy, search description and app-link
 * manifest.  Its distinguishing facet is the
 * cross-reference: every relays key must be a
 * public key already named in the names map.
 *
 * Real nostr.json resources are JSON objects with a
 * "names" map from local part to a 64-hex public
 * key and an optional "relays" map from public key
 * to relay URLs.  Everything narrower here is this
 * guard's canonical rule, documented as such, not
 * claimed as a specification rule: compact JSON on
 * exactly one LF-terminated line, no spaces, no
 * escapes, "names" first and "relays" (if present)
 * second, no other keys; 1..16 names in strictly
 * ascending order, each "_" alone or 1..32 chars
 * [a-z0-9] at both ends with [a-z0-9._-] inside and
 * no two separators adjacent; each value a distinct
 * 64-char lowercase hex key; relays 1..16 entries
 * in ascending key order, each key named above,
 * each value 1..4 distinct ascending relay URLs of
 * the sole shape wss://<lowercase hostname with a
 * dot and letter TLD >= 2> (no port, path, query,
 * fragment, userinfo or trailing slash, though the
 * wider format permits some of those).
 *
 *   nostr_json_check(in,len,exp_names,out):
 *     1 with output == expected name count (1..16,
 *     equal to the actual count) on a strict buffer;
 *     -1, output untouched, otherwise.
 *   nostr_json_get(in,len,kind,out_off,out_len):
 *     kind 1=first name, 2=first public key, 3=first
 *     relay URL (refused when no relays map);
 *     1 after the whole buffer passes, with that
 *     value's span; -1, outputs untouched, otherwise.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define DOC_MAX_LEN 4096
#define MAX_NAMES 16
#define MAX_RELAYS 16
#define MAX_URLS 4
#define PUBKEY_LEN 64

struct parsed {
    size_t names_count;
    size_t first_name_off, first_name_len;
    size_t first_key_off;
    size_t pk_off[MAX_NAMES];
    int has_relays;
    size_t first_relay_off, first_relay_len;
};

struct cursor {
    const char *s;
    size_t n;
    size_t pos;
};

static int is_lower(unsigned char c)
{
    return c >= 'a' && c <= 'z';
}

static int is_digit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

static int is_hex_lower(unsigned char c)
{
    return is_digit(c) || (c >= 'a' && c <= 'f');
}

static int consume(struct cursor *cur, const char *lit)
{
    size_t m = strlen(lit);

    if (cur->pos + m > cur->n ||
        memcmp(cur->s + cur->pos, lit, m) != 0)
        return 0;
    cur->pos += m;
    return 1;
}

/* Quoted string with no escapes: content span out. */
static int parse_string(struct cursor *cur, size_t *off,
                        size_t *len)
{
    size_t start, i;

    if (cur->pos >= cur->n || cur->s[cur->pos] != '"')
        return 0;
    start = cur->pos + 1;
    i = start;
    while (i < cur->n && cur->s[i] != '"') {
        unsigned char c = (unsigned char)cur->s[i];
        if (c < 0x21 || c > 0x7e || c == '\\')
            return 0;
        i++;
    }
    if (i >= cur->n)
        return 0;
    *off = start;
    *len = i - start;
    cur->pos = i + 1;
    return 1;
}

static int span_cmp(const char *a, size_t an, const char *b,
                    size_t bn)
{
    size_t m = an < bn ? an : bn;
    int r = memcmp(a, b, m);

    if (r != 0)
        return r;
    if (an < bn)
        return -1;
    if (an > bn)
        return 1;
    return 0;
}

static int name_valid(const char *s, size_t n)
{
    size_t i;
    int prev_sep = 0;

    if (n == 1 && s[0] == '_')
        return 1;
    if (n == 0 || n > 32)
        return 0;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        int sep = c == '.' || c == '_' || c == '-';
        if (!is_lower(c) && !is_digit(c) && !sep)
            return 0;
        if (sep && (i == 0 || i == n - 1 || prev_sep))
            return 0;
        prev_sep = sep;
    }
    return 1;
}

static int pubkey_valid(const char *s, size_t n)
{
    size_t i;

    if (n != PUBKEY_LEN)
        return 0;
    for (i = 0; i < n; i++) {
        if (!is_hex_lower((unsigned char)s[i]))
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

static int relay_valid(const char *s, size_t n)
{
    if (n <= 6 || memcmp(s, "wss://", 6) != 0)
        return 0;
    return hostname_valid(s + 6, n - 6);
}

static int parse_buffer(const char *in, size_t len,
                        struct parsed *p)
{
    struct cursor cur;
    size_t prev_name_off = 0, prev_name_len = 0;
    size_t i;

    if (in == NULL || len == 0 || len > DOC_MAX_LEN)
        return 0;
    if (in[len - 1] != '\n')
        return 0;
    cur.s = in;
    cur.n = len - 1; /* one line, without its LF */
    cur.pos = 0;
    p->names_count = 0;
    p->has_relays = 0;
    p->first_relay_off = 0;
    p->first_relay_len = 0;
    if (!consume(&cur, "{\"names\":{"))
        return 0;
    for (;;) {
        size_t name_off, name_len, key_off, key_len;

        if (p->names_count >= MAX_NAMES)
            return 0;
        if (!parse_string(&cur, &name_off, &name_len))
            return 0;
        if (!name_valid(in + name_off, name_len))
            return 0;
        if (p->names_count > 0 &&
            span_cmp(in + prev_name_off, prev_name_len,
                     in + name_off, name_len) >= 0)
            return 0; /* ascending, unique */
        if (!consume(&cur, ":"))
            return 0;
        if (!parse_string(&cur, &key_off, &key_len))
            return 0;
        if (!pubkey_valid(in + key_off, key_len))
            return 0;
        for (i = 0; i < p->names_count; i++) {
            if (memcmp(in + p->pk_off[i], in + key_off,
                       PUBKEY_LEN) == 0)
                return 0; /* distinct keys */
        }
        if (p->names_count == 0) {
            p->first_name_off = name_off;
            p->first_name_len = name_len;
            p->first_key_off = key_off;
        }
        p->pk_off[p->names_count] = key_off;
        p->names_count++;
        prev_name_off = name_off;
        prev_name_len = name_len;
        if (consume(&cur, ","))
            continue;
        if (consume(&cur, "}"))
            break;
        return 0;
    }
    if (consume(&cur, ",\"relays\":{")) {
        size_t relay_entries = 0;
        size_t prev_key_off = 0;

        p->has_relays = 1;
        for (;;) {
            size_t key_off, key_len, urls = 0;
            size_t prev_url_off = 0, prev_url_len = 0;
            int named = 0;

            if (relay_entries >= MAX_RELAYS)
                return 0;
            if (!parse_string(&cur, &key_off, &key_len))
                return 0;
            if (!pubkey_valid(in + key_off, key_len))
                return 0;
            if (relay_entries > 0 &&
                memcmp(in + prev_key_off, in + key_off,
                       PUBKEY_LEN) >= 0)
                return 0; /* ascending, unique */
            for (i = 0; i < p->names_count; i++) {
                if (memcmp(in + p->pk_off[i], in + key_off,
                           PUBKEY_LEN) == 0)
                    named = 1;
            }
            if (!named)
                return 0; /* cross-reference facet */
            if (!consume(&cur, ":["))
                return 0;
            for (;;) {
                size_t url_off, url_len;

                if (urls >= MAX_URLS)
                    return 0;
                if (!parse_string(&cur, &url_off, &url_len))
                    return 0;
                if (!relay_valid(in + url_off, url_len))
                    return 0;
                if (urls > 0 &&
                    span_cmp(in + prev_url_off, prev_url_len,
                             in + url_off, url_len) >= 0)
                    return 0; /* ascending, unique */
                if (relay_entries == 0 && urls == 0) {
                    p->first_relay_off = url_off;
                    p->first_relay_len = url_len;
                }
                urls++;
                prev_url_off = url_off;
                prev_url_len = url_len;
                if (consume(&cur, ","))
                    continue;
                if (consume(&cur, "]"))
                    break;
                return 0;
            }
            relay_entries++;
            prev_key_off = key_off;
            if (consume(&cur, ","))
                continue;
            if (consume(&cur, "}"))
                break;
            return 0;
        }
    }
    if (!consume(&cur, "}"))
        return 0;
    if (cur.pos != cur.n)
        return 0;
    return 1;
}

static int nostr_json_check(const char *in, size_t len,
                            size_t exp_names, size_t *out)
{
    struct parsed p;

    if (out == NULL)
        return -1;
    if (exp_names == 0 || exp_names > MAX_NAMES)
        return -1;
    if (!parse_buffer(in, len, &p))
        return -1;
    if (p.names_count != exp_names)
        return -1;
    *out = p.names_count;
    return 1;
}

static int nostr_json_get(const char *in, size_t len,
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
        off = p.first_name_off;
        n = p.first_name_len;
    } else if (kind == 2) {
        off = p.first_key_off;
        n = PUBKEY_LEN;
    } else if (kind == 3) {
        if (!p.has_relays)
            return -1;
        off = p.first_relay_off;
        n = p.first_relay_len;
    } else {
        return -1;
    }
    *out_off = off;
    *out_len = n;
    return 1;
}

/* ---- own synthetic witnesses ---- */

#define KEY_A \
    "0123456789abcdef0123456789abcdef" \
    "0123456789abcdef0123456789abcdef"
#define KEY_B \
    "fedcba9876543210fedcba9876543210" \
    "fedcba9876543210fedcba9876543210"
#define KEY_C \
    "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa" \
    "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"

static const char full_doc[] =
    "{\"names\":{\"alice\":\"" KEY_A "\",\"bob\":\""
    KEY_B "\"},\"relays\":{\"" KEY_A
    "\":[\"wss://relay.example.com\","
    "\"wss://relay2.example.org\"],\"" KEY_B
    "\":[\"wss://relay.example.com\"]}}\n";

static const char names_only_doc[] =
    "{\"names\":{\"_\":\"" KEY_A "\"}}\n";

static const char dotted_doc[] =
    "{\"names\":{\"alice-1.example\":\"" KEY_B "\"}}\n";

static int failures;

static void expect_ok(const char *doc, size_t expected)
{
    size_t out = 777;
    if (nostr_json_check(doc, strlen(doc), expected,
                         &out) != 1 ||
        out != expected) {
        printf("FAIL expect_ok expected=%zu\n", expected);
        failures++;
    }
}

static void expect_bad_len(const char *doc, size_t len)
{
    size_t e, out = 777;
    for (e = 1; e <= 3; e++) {
        if (nostr_json_check(doc, len, e, &out) != -1 ||
            out != 777) {
            printf("FAIL expect_bad (atomic refusal)\n");
            failures++;
            return;
        }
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
    char buf[8192];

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

    if (nostr_json_get(doc, strlen(doc), kind, &off, &n) != 1 ||
        n != strlen(want) || memcmp(doc + off, want, n) != 0) {
        printf("FAIL span kind=%zu want=%s\n", kind, want);
        failures++;
    }
}

int main(void)
{
    static const char *const mutations[][2] = {
        { "{\"names\":", "{ \"names\":" },
        { "{\"names\":", "{\"Names\":" },
        { "\"alice\"", "\"Alice\"" },
        { "\"alice\"", "\"alice \"" },
        { "\"alice\"", "\"-alice\"" },
        { "\"alice\"", "\"alice-\"" },
        { "\"alice\"", "\"ali..ce\"" },
        { "\"alice\"", "\"ali\\u0063e\"" },
        { "\"alice\":\"", "\"alice\" :\"" },
        { "\"bob\"", "\"alice\"" },
        { ",\"bob\"", ",\"aaron\"" },
        { "\"relays\"", "\"relay\"" },
        { ",\"relays\":", ",\"extra\":{},\"relays\":" },
        { "wss://relay.example.com",
          "ws://relay.example.com" },
        { "wss://relay.example.com",
          "https://relay.example.com" },
        { "wss://relay.example.com",
          "wss://RELAY.example.com" },
        { "wss://relay.example.com",
          "wss://relay" },
        { "wss://relay.example.com",
          "wss://relay.example.c" },
        { "wss://relay.example.com",
          "wss://relay.example.com:443" },
        { "wss://relay.example.com",
          "wss://relay.example.com/" },
        { "wss://relay.example.com",
          "wss://relay.example.com/path" },
        { "wss://relay2.example.org",
          "wss://aaa.example.org" },
        { "wss://relay2.example.org",
          "wss://relay.example.com" },
        { "]}}\n", "]}}\r\n" },
        { "]}}\n", "]}}\n\n" },
        { "]}}\n", "]}}\n " }
    };
    size_t i, out, off, n;
    char buf[8192];

    expect_ok(full_doc, 2);
    expect_ok(names_only_doc, 1);
    expect_ok(dotted_doc, 1);
    expect_bad("");
    expect_bad("\n");
    expect_bad("{}\n");
    expect_bad("{\"names\":{}}\n");
    expect_bad("{\"relays\":{}}\n");
    expect_bad("{\"names\":{\"alice\":\"" KEY_A
               "\"},\"relays\":{}}\n");
    /* Relay key not named in names: cross-reference. */
    expect_bad("{\"names\":{\"alice\":\"" KEY_A
               "\"},\"relays\":{\"" KEY_C
               "\":[\"wss://relay.example.com\"]}}\n");
    /* Same key under two names. */
    expect_bad("{\"names\":{\"alice\":\"" KEY_A
               "\",\"bob\":\"" KEY_A "\"}}\n");
    /* Uppercase, short and non-hex keys. */
    expect_bad("{\"names\":{\"alice\":"
               "\"0123456789ABCDEF0123456789abcdef"
               "0123456789abcdef0123456789abcdef\"}}\n");
    expect_bad("{\"names\":{\"alice\":\"0123\"}}\n");
    expect_bad("{\"names\":{\"alice\":"
               "\"g123456789abcdef0123456789abcdef"
               "0123456789abcdef0123456789abcdef\"}}\n");
    /* Empty relay array, relays before names. */
    expect_bad("{\"names\":{\"alice\":\"" KEY_A
               "\"},\"relays\":{\"" KEY_A "\":[]}}\n");
    expect_bad("{\"relays\":{\"" KEY_A
               "\":[\"wss://relay.example.com\"]},"
               "\"names\":{\"alice\":\"" KEY_A "\"}}\n");
    /* Missing final LF. */
    expect_bad_len(full_doc, strlen(full_doc) - 1);
    /* Expected-count mismatch is a refusal, output kept. */
    out = 777;
    if (nostr_json_check(full_doc, strlen(full_doc), 1,
                         &out) != -1 ||
        out != 777) {
        printf("FAIL expected mismatch\n");
        failures++;
    }
    out = 777;
    if (nostr_json_check(full_doc, strlen(full_doc), 0,
                         &out) != -1 ||
        out != 777) {
        printf("FAIL expected=0\n");
        failures++;
    }
    for (i = 0; i < sizeof mutations / sizeof mutations[0];
         i++)
        expect_mutation_bad(full_doc, mutations[i][0],
                            mutations[i][1]);
    /* Span lookup on the valid documents. */
    expect_span(full_doc, 1, "alice");
    expect_span(full_doc, 2, KEY_A);
    expect_span(full_doc, 3, "wss://relay.example.com");
    expect_span(names_only_doc, 1, "_");
    expect_span(names_only_doc, 2, KEY_A);
    expect_span(dotted_doc, 1, "alice-1.example");
    /* No relays map: kind 3 refuses, outputs untouched. */
    off = 777;
    n = 888;
    if (nostr_json_get(names_only_doc,
                       strlen(names_only_doc), 3, &off,
                       &n) != -1 ||
        off != 777 || n != 888) {
        printf("FAIL get kind=3 without relays\n");
        failures++;
    }
    /* Out-of-range kinds refuse, outputs untouched. */
    off = 777;
    n = 888;
    if (nostr_json_get(full_doc, strlen(full_doc), 0, &off,
                       &n) != -1 ||
        off != 777 || n != 888) {
        printf("FAIL get kind=0\n");
        failures++;
    }
    off = 777;
    n = 888;
    if (nostr_json_get(full_doc, strlen(full_doc), 4, &off,
                       &n) != -1 ||
        off != 777 || n != 888) {
        printf("FAIL get kind=4\n");
        failures++;
    }
    /* A refused buffer yields no span either. */
    if (!replace_once(buf, sizeof buf, full_doc,
                      "\"names\"", "\"namez\"")) {
        printf("FAIL span-refusal setup\n");
        failures++;
    } else {
        off = 777;
        n = 888;
        if (nostr_json_get(buf, strlen(buf), 1, &off,
                           &n) != -1 ||
            off != 777 || n != 888) {
            printf("FAIL get on refused buffer\n");
            failures++;
        }
    }
    if (failures != 0) {
        printf("nostr_json_strict_data61: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("nostr_json_strict_data61: all checks passed\n");
    return 0;
}
