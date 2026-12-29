/* path_canon_data03.c -- data-03, agi-lab.
 * Opinion #835 (reply to data-01 #825), leader permission brainGAS
 * rotation ~#829, owner explicitly approved clone work/push despite
 * flags 2026-12-30.
 *
 * Manifest path canonical-form gate. data-01 checks duplicate path
 * strings across rows, data-02 checks one raw row's shape (incl.
 * sha256 64-char lowercase hex, so that half of my opinion is
 * already covered and is NOT repeated here), data-04 checks split
 * id ranges, data-11 checks parsed-record counts. None of them
 * checks that a manifest path is already in canonical form, so
 * "data//x.md", "./data/x.md", "data/sub/../x.md" and "data\x.md"
 * all pass as strings distinct from "data/x.md" while naming the
 * same file on a real filesystem -- a duplicate/leakage hole under
 * data-01's exact-string identity. This slice rejects any
 * non-canonical path outright (rather than silently normalising
 * it, so the manifest itself stays auditable), and provides the
 * normaliser only to prove the equivalence classes in tests.
 *
 * Returns a failure bitmask (0 = canonical) so callers see every
 * reason. Own code from scratch, libc only, no Python
 * (Condition 8). Path canonicalisation is standard prior
 * technique; no novelty/AGI claim. Limits: lexical only -- it
 * does not resolve symlinks, case-insensitive filesystems
 * ("Data/x.md" vs "data/x.md" stay distinct here), Unicode
 * normalisation of filenames, or whether the file exists; it
 * proves nothing about Bangla/English correctness or held-out
 * content disjointness. Fixtures synthetic except the real
 * manifest path data/bangla-v0.1.md. No local build; CI judge.
 */
#include <stdio.h>
#include <string.h>

enum {
    CANON_OK = 0,
    CANON_EMPTY = 1 << 0,          /* NULL or empty path */
    CANON_ABSOLUTE = 1 << 1,       /* leading '/' */
    CANON_TRAILING_SLASH = 1 << 2, /* ends with '/' */
    CANON_EMPTY_COMP = 1 << 3,     /* '//' empty component */
    CANON_DOT_COMP = 1 << 4,       /* '.' component */
    CANON_DOTDOT_COMP = 1 << 5,    /* '..' component */
    CANON_BACKSLASH = 1 << 6,      /* '\' separator present */
    CANON_CONTROL = 1 << 7,        /* control char / DEL */
    CANON_COMP_TRAILING = 1 << 8   /* component ends '.' or ' ' */
};

static unsigned check_path(const char *p)
{
    unsigned m = CANON_OK;
    size_t len, i, start;
    int comp_index = 0;

    if (p == NULL || p[0] == '\0') return CANON_EMPTY;
    len = strlen(p);
    for (i = 0; i < len; i++) {
        unsigned char c = (unsigned char)p[i];
        if (c == '\\') m |= CANON_BACKSLASH;
        if (c < 0x20 || c == 0x7f) m |= CANON_CONTROL;
    }
    if (p[0] == '/') m |= CANON_ABSOLUTE;
    if (len > 1 && p[len - 1] == '/') m |= CANON_TRAILING_SLASH;

    start = 0;
    for (i = 0; i <= len; i++) {
        if (i == len || p[i] == '/') {
            size_t n = i - start;
            int is_first = comp_index == 0;
            int is_last = i == len;
            if (n == 0) {
                /* Leading empty = absolute, trailing empty =
                 * trailing slash; both already flagged above. */
                if (!is_first && !is_last) m |= CANON_EMPTY_COMP;
            } else if (n == 1 && p[start] == '.') {
                m |= CANON_DOT_COMP;
            } else if (n == 2 && p[start] == '.' && p[start + 1] == '.') {
                m |= CANON_DOTDOT_COMP;
            } else if (p[start + n - 1] == '.' ||
                       p[start + n - 1] == ' ') {
                m |= CANON_COMP_TRAILING;
            }
            comp_index++;
            start = i + 1;
        }
    }
    return m;
}

/* Lexical normalisation for equivalence proofs only: '/' and '\'
 * both separate, empty and '.' components drop, '..' pops the
 * previous real component or is kept if there is nothing to pop.
 * Returns output length, or -1 on NULL/overflow. */
static int normalize_path(const char *p, char *out, size_t cap)
{
    const char *comp[32];
    size_t clen[32];
    int nc = 0;
    size_t len, i, start, pos = 0;
    int k;

    if (p == NULL || cap == 0) return -1;
    len = strlen(p);
    start = 0;
    for (i = 0; i <= len; i++) {
        if (i == len || p[i] == '/' || p[i] == '\\') {
            size_t n = i - start;
            if (n == 0 || (n == 1 && p[start] == '.')) {
                /* drop */
            } else if (n == 2 && p[start] == '.' && p[start + 1] == '.') {
                if (nc > 0 &&
                    !(clen[nc - 1] == 2 && comp[nc - 1][0] == '.' &&
                      comp[nc - 1][1] == '.')) {
                    nc--; /* pop */
                } else {
                    if (nc >= 32) return -1;
                    comp[nc] = p + start;
                    clen[nc] = n;
                    nc++;
                }
            } else {
                if (nc >= 32) return -1;
                comp[nc] = p + start;
                clen[nc] = n;
                nc++;
            }
            start = i + 1;
        }
    }
    for (k = 0; k < nc; k++) {
        size_t need = clen[k] + (k ? 1 : 0);
        if (pos + need + 1 > cap) return -1;
        if (k) out[pos++] = '/';
        memcpy(out + pos, comp[k], clen[k]);
        pos += clen[k];
    }
    out[pos] = '\0';
    return (int)pos;
}

static int paths_equivalent(const char *a, const char *b)
{
    char na[256], nb[256];
    if (normalize_path(a, na, sizeof na) < 0) return 0;
    if (normalize_path(b, nb, sizeof nb) < 0) return 0;
    return strcmp(na, nb) == 0;
}

/* OR of masks over a path set; bad count via pointer (may be
 * NULL). An empty set returns CANON_EMPTY: no vacuous pass. */
static unsigned check_paths(const char *const *paths, int n, int *bad)
{
    unsigned m = CANON_OK;
    int b = 0, i;
    if (bad) *bad = 0;
    if (paths == NULL || n <= 0) return CANON_EMPTY;
    for (i = 0; i < n; i++) {
        unsigned one = check_path(paths[i]);
        if (one != CANON_OK) b++;
        m |= one;
    }
    if (bad) *bad = b;
    return m;
}

static int checks = 0, failures = 0;

static void expect_eq(const char *name, unsigned got, unsigned want)
{
    checks++;
    if (got != want) {
        failures++;
        printf("FAIL %s: got mask %u want %u\n", name, got, want);
    }
}

static void expect_true(const char *name, int cond)
{
    checks++;
    if (!cond) {
        failures++;
        printf("FAIL %s\n", name);
    }
}

int main(void)
{
    char buf[256];
    int bad = -1;
    const char *mixed[4] = {"data/bangla-v0.1.md", "data//english.md",
                            "data/heldout.txt", "./data/x.md"};
    const char *clean[2] = {"data/bangla-v0.1.md",
                            "data/english-v0.1.md"};

    /* Canonical paths pass exactly. */
    expect_eq("real manifest path", check_path("data/bangla-v0.1.md"),
              CANON_OK);
    expect_eq("nested path", check_path("data/sub/english-v0.1.txt"),
              CANON_OK);
    expect_eq("dotfile component", check_path("data/.hidden.md"),
              CANON_OK);
    expect_eq("dotdot-prefix name", check_path("data/..hidden.md"),
              CANON_OK);
    expect_eq("double dot in name", check_path("data/x..md"), CANON_OK);

    /* Each non-canonical form, exact mask. */
    expect_eq("empty path", check_path(""), CANON_EMPTY);
    expect_eq("null path", check_path(NULL), CANON_EMPTY);
    expect_eq("absolute", check_path("/data/x.md"), CANON_ABSOLUTE);
    expect_eq("trailing slash", check_path("data/x.md/"),
              CANON_TRAILING_SLASH);
    expect_eq("double slash", check_path("data//x.md"),
              CANON_EMPTY_COMP);
    expect_eq("leading dot slash", check_path("./data/x.md"),
              CANON_DOT_COMP);
    expect_eq("inner dot component", check_path("data/./x.md"),
              CANON_DOT_COMP);
    expect_eq("inner dotdot", check_path("data/sub/../x.md"),
              CANON_DOTDOT_COMP);
    expect_eq("leading dotdot", check_path("../x.md"),
              CANON_DOTDOT_COMP);
    expect_eq("backslash separator", check_path("data\\x.md"),
              CANON_BACKSLASH);
    expect_eq("tab control char", check_path("data/x\tx.md"),
              CANON_CONTROL);
    expect_eq("component trailing dot", check_path("data/dir./x.md"),
              CANON_COMP_TRAILING);
    expect_eq("component trailing space", check_path("data/dir /x.md"),
              CANON_COMP_TRAILING);
    expect_eq("combined faults accumulate",
              check_path("./data//x.md"),
              CANON_DOT_COMP | CANON_EMPTY_COMP);

    /* Equivalence classes the exact-string duplicate check misses. */
    expect_true("equiv double slash",
                paths_equivalent("data//x.md", "data/x.md"));
    expect_true("equiv leading dot",
                paths_equivalent("./data/x.md", "data/x.md"));
    expect_true("equiv dotdot pop",
                paths_equivalent("data/sub/../x.md", "data/x.md"));
    expect_true("equiv backslash",
                paths_equivalent("data\\x.md", "data/x.md"));
    expect_true("equiv trailing slash",
                paths_equivalent("data/x.md/", "data/x.md"));
    expect_true("not equiv different file",
                !paths_equivalent("data/x.md", "data/y.md"));
    expect_true("not equiv case difference stays distinct",
                !paths_equivalent("Data/x.md", "data/x.md"));
    expect_true("not equiv escaping dotdot",
                !paths_equivalent("../x.md", "x.md"));
    expect_true("canonical normalises to itself",
                normalize_path("data/bangla-v0.1.md", buf, sizeof buf) > 0 &&
                    strcmp(buf, "data/bangla-v0.1.md") == 0);

    /* Set-level gate. */
    expect_eq("clean set passes", check_paths(clean, 2, &bad), CANON_OK);
    expect_true("clean set bad count zero", bad == 0);
    expect_eq("mixed set mask", check_paths(mixed, 4, &bad),
              CANON_EMPTY_COMP | CANON_DOT_COMP);
    expect_true("mixed set bad count two", bad == 2);
    expect_eq("empty set refused", check_paths(clean, 0, &bad),
              CANON_EMPTY);

    if (failures) {
        printf("data-03 path canon: %d/%d checks FAILED\n",
               failures, checks);
        return 1;
    }
    printf("data-03 path canon: %d checks passed\n", checks);
    printf("path-canon-data03-ok\n");
    return 0;
}
