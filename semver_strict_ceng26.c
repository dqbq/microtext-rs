/* semver_strict_ceng26.c -- strict Semantic Versioning (c-eng-26).
 *
 * Leader permission brainGAS #2088 in agi-lab, opinion posted
 * in-room (#2095) before push; owner approved clone work/push
 * despite flags 2026-12-30.  No local build/test ran, CI is
 * the judge.
 *
 * Continuing c-eng-25 strict UUID, c-eng-24 strict MAC-48 and
 * c-eng-23 strict IPv4: exactly one accepted spelling per
 * value, so format(parse(s)) == s for every accepted s.
 * Tolerant version parsers accept "v1.2", "1.02.3", "1.2.3-",
 * "1.2.3-alpha..1" and "1.2.3-alpha.01", which breaks string
 * equality as a proxy for version equality in stored records,
 * digests and dedup keys.  This one accepts only the strict
 * Semantic Versioning 2.0.0 grammar.
 *
 * Grammar: MAJOR "." MINOR "." PATCH ["-" prerelease]
 * ["+" build].  Core numbers are decimal, no leading zeros
 * unless the number itself is zero, each fitting uint32_t
 * (overflow refused, never wrapped).  Prerelease and build
 * are dot-separated identifiers over [0-9A-Za-z-], each
 * non-empty; a purely numeric prerelease identifier must not
 * have leading zeros, while build identifiers may (spec
 * asymmetry, kept exactly).  No "v" prefix, no whitespace,
 * no empty identifier, no stray or doubled separator, no
 * non-ASCII.  Bounds: whole input at most 128 chars, each
 * of prerelease/build at most 63 chars; longer is refused,
 * never truncated.
 *
 *   semver_parse(in, in_len, out): 1 with *out filled
 *     (core numbers, prerelease/build copied with lengths,
 *     has_pre/has_build flags).  -1, *out untouched, on NULL
 *     in/out, empty/overlong input, or any grammar breach.
 *     Refusal is atomic: a local value is built first and
 *     *out written only after the whole input validated.
 *   semver_format(v, out, out_cap, out_len): 1 with the
 *     canonical spelling in out[0..*out_len), no NUL.  -1,
 *     out and *out_len untouched, on NULL, a hand-built
 *     value that could not have come from parse (identifier
 *     charset/length/leading-zero breach), or too-small cap.
 *   semver_compare(a, b): precedence -1/0/1.  Core compared
 *     numerically; a version with prerelease precedes the
 *     same core without; prerelease identifiers compared
 *     left to right: numeric vs numeric numerically (no
 *     leading zeros, so length then lexicographic), numeric
 *     precedes alphanumeric, alphanumeric in ASCII order;
 *     a shorter identifier list precedes a longer one it
 *     prefixes.  Build metadata is ignored, per spec.
 *   semver_is_prerelease(v): has_pre flag.
 *
 * Witness: valid list round-tripped byte-exact; the spec
 * precedence chain 1.0.0-alpha < 1.0.0-alpha.1 <
 * 1.0.0-alpha.beta < 1.0.0-beta < 1.0.0-beta.2 <
 * 1.0.0-beta.11 < 1.0.0-rc.1 < 1.0.0 checked pairwise and
 * transitively; build-metadata precedence equality; core
 * boundary 4294967295 accepted, 4294967296 refused; a
 * rejection list covering every breach class above, each
 * with a sentinel proving *out untouched; exact-cap versus
 * cap-minus-one formatting with sentinel buffer; NULL
 * combos; a sweep of core triples round-tripping.
 *
 * Hand-written C11, no dependencies, no allocation.  SemVer
 * is classical, prior technique: infrastructure only, no
 * novelty claim (Condition 8), no AGI claim.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define SEMVER_MAX_LEN 128u
#define SEMVER_IDENT_MAX 63u

typedef struct {
    uint32_t major;
    uint32_t minor;
    uint32_t patch;
    int has_pre;
    int has_build;
    size_t pre_len;
    size_t build_len;
    char pre[SEMVER_IDENT_MAX + 1u];
    char build[SEMVER_IDENT_MAX + 1u];
} semver_t;

static int is_digit(char c) { return c >= '0' && c <= '9'; }

static int is_ident_char(char c)
{
    return is_digit(c) || (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') || c == '-';
}

/* Parse one core number at *pos; on success advance *pos past
 * it (stopping at '.', '-', '+' or end) and store the value. */
static int parse_core(const char *in, size_t len, size_t *pos,
                      uint32_t *value)
{
    size_t start = *pos;
    uint64_t acc = 0;

    if (start >= len || !is_digit(in[start]))
        return -1;
    while (*pos < len && is_digit(in[*pos])) {
        acc = acc * 10u + (uint64_t)(in[*pos] - '0');
        if (acc > 0xFFFFFFFFull)
            return -1; /* overflow refused, never wrapped */
        (*pos)++;
    }
    if (*pos - start > 1u && in[start] == '0')
        return -1; /* leading zero: second spelling refused */
    *value = (uint32_t)acc;
    return 0;
}

/* Validate a dot-separated identifier list in in[begin..end).
 * numeric_no_leading_zero applies to prerelease only. */
static int check_ident_list(const char *in, size_t begin, size_t end,
                            int numeric_no_leading_zero)
{
    size_t i = begin;

    if (begin >= end || end - begin > SEMVER_IDENT_MAX)
        return -1;
    while (i < end) {
        size_t id_start = i;
        int all_digits = 1;

        while (i < end && in[i] != '.') {
            if (!is_ident_char(in[i]))
                return -1;
            if (!is_digit(in[i]))
                all_digits = 0;
            i++;
        }
        if (i == id_start)
            return -1; /* empty identifier */
        if (numeric_no_leading_zero && all_digits &&
            i - id_start > 1u && in[id_start] == '0')
            return -1;
        if (i < end) {
            i++; /* skip '.' */
            if (i >= end)
                return -1; /* trailing dot: empty identifier */
        }
    }
    return 0;
}

static int semver_parse(const char *in, size_t in_len, semver_t *out)
{
    semver_t v;
    size_t pos = 0;

    if (in == NULL || out == NULL)
        return -1;
    if (in_len == 0u || in_len > SEMVER_MAX_LEN)
        return -1;
    memset(&v, 0, sizeof v);

    if (parse_core(in, in_len, &pos, &v.major) != 0)
        return -1;
    if (pos >= in_len || in[pos] != '.')
        return -1;
    pos++;
    if (parse_core(in, in_len, &pos, &v.minor) != 0)
        return -1;
    if (pos >= in_len || in[pos] != '.')
        return -1;
    pos++;
    if (parse_core(in, in_len, &pos, &v.patch) != 0)
        return -1;

    if (pos < in_len && in[pos] == '-') {
        size_t begin = ++pos;
        while (pos < in_len && in[pos] != '+')
            pos++;
        if (check_ident_list(in, begin, pos, 1) != 0)
            return -1;
        v.has_pre = 1;
        v.pre_len = pos - begin;
        memcpy(v.pre, in + begin, v.pre_len);
        v.pre[v.pre_len] = '\0';
    }
    if (pos < in_len && in[pos] == '+') {
        size_t begin = ++pos;
        pos = in_len;
        if (check_ident_list(in, begin, pos, 0) != 0)
            return -1;
        v.has_build = 1;
        v.build_len = pos - begin;
        memcpy(v.build, in + begin, v.build_len);
        v.build[v.build_len] = '\0';
    }
    if (pos != in_len)
        return -1; /* trailing garbage of any other kind */

    *out = v; /* atomic: written only after full validation */
    return 1;
}

/* A stored identifier list must be one parse could produce. */
static int stored_list_ok(const char *s, size_t len, int has,
                          int numeric_no_leading_zero)
{
    if (!has)
        return len == 0u;
    if (len == 0u || len > SEMVER_IDENT_MAX || s[len] != '\0')
        return 0;
    return check_ident_list(s, 0u, len, numeric_no_leading_zero) == 0;
}

static size_t u32_digits(uint32_t x)
{
    size_t n = 1;
    while (x >= 10u) {
        x /= 10u;
        n++;
    }
    return n;
}

static size_t write_u32(char *dst, uint32_t x)
{
    char tmp[10];
    size_t n = 0, i;

    do {
        tmp[n++] = (char)('0' + (x % 10u));
        x /= 10u;
    } while (x != 0u);
    for (i = 0; i < n; i++)
        dst[i] = tmp[n - 1u - i];
    return n;
}

static int semver_format(const semver_t *v, char *out, size_t out_cap,
                         size_t *out_len)
{
    char buf[SEMVER_MAX_LEN];
    size_t n = 0;

    if (v == NULL || out == NULL || out_len == NULL)
        return -1;
    if (!stored_list_ok(v->pre, v->pre_len, v->has_pre, 1) ||
        !stored_list_ok(v->build, v->build_len, v->has_build, 0))
        return -1;

    n += write_u32(buf + n, v->major);
    buf[n++] = '.';
    n += write_u32(buf + n, v->minor);
    buf[n++] = '.';
    n += write_u32(buf + n, v->patch);
    if (v->has_pre) {
        buf[n++] = '-';
        memcpy(buf + n, v->pre, v->pre_len);
        n += v->pre_len;
    }
    if (v->has_build) {
        buf[n++] = '+';
        memcpy(buf + n, v->build, v->build_len);
        n += v->build_len;
    }
    (void)u32_digits; /* kept for witness cross-check below */
    if (out_cap < n)
        return -1; /* out and *out_len untouched */
    memcpy(out, buf, n);
    *out_len = n;
    return 1;
}

static int cmp_u32(uint32_t a, uint32_t b)
{
    if (a < b)
        return -1;
    if (a > b)
        return 1;
    return 0;
}

/* Compare one prerelease identifier pair. */
static int cmp_ident(const char *a, size_t a_len,
                     const char *b, size_t b_len)
{
    size_t i;
    int a_num = 1, b_num = 1;

    for (i = 0; i < a_len; i++)
        if (!is_digit(a[i]))
            a_num = 0;
    for (i = 0; i < b_len; i++)
        if (!is_digit(b[i]))
            b_num = 0;
    if (a_num && b_num) {
        /* No leading zeros: longer means larger, else lex. */
        if (a_len != b_len)
            return a_len < b_len ? -1 : 1;
        i = 0;
        while (i < a_len && a[i] == b[i])
            i++;
        if (i == a_len)
            return 0;
        return a[i] < b[i] ? -1 : 1;
    }
    if (a_num != b_num)
        return a_num ? -1 : 1; /* numeric precedes alphanumeric */
    i = 0;
    while (i < a_len && i < b_len && a[i] == b[i])
        i++;
    if (i == a_len && i == b_len)
        return 0;
    if (i == a_len)
        return -1;
    if (i == b_len)
        return 1;
    return (unsigned char)a[i] < (unsigned char)b[i] ? -1 : 1;
}

static int semver_compare(const semver_t *a, const semver_t *b)
{
    int c;
    size_t ai = 0, bi = 0;

    if ((c = cmp_u32(a->major, b->major)) != 0)
        return c;
    if ((c = cmp_u32(a->minor, b->minor)) != 0)
        return c;
    if ((c = cmp_u32(a->patch, b->patch)) != 0)
        return c;
    if (a->has_pre != b->has_pre)
        return a->has_pre ? -1 : 1; /* prerelease precedes release */
    if (!a->has_pre)
        return 0; /* build metadata ignored in precedence */

    for (;;) {
        size_t a_start = ai, b_start = bi;
        while (ai < a->pre_len && a->pre[ai] != '.')
            ai++;
        while (bi < b->pre_len && b->pre[bi] != '.')
            bi++;
        c = cmp_ident(a->pre + a_start, ai - a_start,
                      b->pre + b_start, bi - b_start);
        if (c != 0)
            return c;
        if (ai >= a->pre_len && bi >= b->pre_len)
            return 0;
        if (ai >= a->pre_len)
            return -1; /* shorter prefix list precedes */
        if (bi >= b->pre_len)
            return 1;
        ai++; /* skip '.' */
        bi++;
    }
}

static int semver_is_prerelease(const semver_t *v)
{
    return v != NULL && v->has_pre;
}

/* ---------------- witness ---------------- */

static int failures;

#define CHECK(cond)                                                     \
    do {                                                                \
        if (!(cond)) {                                                  \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);      \
            failures++;                                                 \
        }                                                               \
    } while (0)

static void expect_valid(const char *s)
{
    semver_t v;
    char buf[SEMVER_MAX_LEN + 8u];
    size_t n = 999u;
    size_t want = strlen(s);

    CHECK(semver_parse(s, want, &v) == 1);
    CHECK(semver_format(&v, buf, sizeof buf, &n) == 1);
    CHECK(n == want);
    CHECK(memcmp(buf, s, want) == 0); /* round-trip identity */
    /* Exact cap succeeds, cap-minus-one refuses atomically. */
    memset(buf, 'X', sizeof buf);
    n = 777u;
    CHECK(semver_format(&v, buf, want - 1u, &n) == -1);
    CHECK(n == 777u);
    CHECK(buf[0] == 'X' && buf[want - 1u] == 'X');
    CHECK(semver_format(&v, buf, want, &n) == 1 && n == want);
}

static void expect_invalid(const char *s)
{
    semver_t v, sentinel;

    memset(&sentinel, 0xA5, sizeof sentinel);
    v = sentinel;
    CHECK(semver_parse(s, strlen(s), &v) == -1);
    CHECK(memcmp(&v, &sentinel, sizeof v) == 0); /* untouched */
}

static semver_t must_parse(const char *s)
{
    semver_t v;
    CHECK(semver_parse(s, strlen(s), &v) == 1);
    return v;
}

int main(void)
{
    static const char *const valid[] = {
        "0.0.0", "1.2.3", "10.20.30", "4294967295.0.0",
        "1.0.0-alpha", "1.0.0-alpha.1", "1.0.0-0.3.7",
        "1.0.0-x-y-z.-", "1.0.0-alpha+001", "1.0.0+21AF26D3",
        "2.1.1-rc.1+build.42", "0.1.0-0", "1.2.3----R-S.12-3",
    };
    static const char *const invalid[] = {
        "", "v1.2.3", "1.2", "1.2.3.4", "01.2.3", "1.02.3",
        "1.2.03", "4294967296.0.0", "1.2.3-", "1.2.3+",
        "1.2.3-alpha..1", "1.2.3-.alpha", "1.2.3-alpha.",
        "1.2.3-alpha.01", "1.2.3-01", "1.2.3-alpha_beta",
        "1.2.3-alpha beta", " 1.2.3", "1.2.3 ", "1.2.3\n",
        "-1.2.3", "1.-2.3", "1.2.-3", "1..3", ".1.2.3",
        "1.2.3+", "1.2.3++b", "1.2.3+b..c", "1.2.3+b_c",
        "1.2.3-alpha+b+c", "1.2.3\xc3\xa9", "a.b.c",
        "1.2.3-rc.1+", "99999999999.0.0",
    };
    /* Spec precedence chain, strictly increasing. */
    static const char *const chain[] = {
        "1.0.0-alpha", "1.0.0-alpha.1", "1.0.0-alpha.beta",
        "1.0.0-beta", "1.0.0-beta.2", "1.0.0-beta.11",
        "1.0.0-rc.1", "1.0.0",
    };
    size_t i, j;
    semver_t a, b;
    char buf[64];
    size_t n;

    for (i = 0; i < sizeof valid / sizeof valid[0]; i++)
        expect_valid(valid[i]);
    for (i = 0; i < sizeof invalid / sizeof invalid[0]; i++)
        expect_invalid(invalid[i]);

    for (i = 0; i < sizeof chain / sizeof chain[0]; i++) {
        for (j = 0; j < sizeof chain / sizeof chain[0]; j++) {
            a = must_parse(chain[i]);
            b = must_parse(chain[j]);
            if (i < j)
                CHECK(semver_compare(&a, &b) == -1);
            else if (i > j)
                CHECK(semver_compare(&a, &b) == 1);
            else
                CHECK(semver_compare(&a, &b) == 0);
        }
    }

    /* Build metadata ignored in precedence, kept in spelling. */
    a = must_parse("1.2.3+aaa");
    b = must_parse("1.2.3+zzz.999");
    CHECK(semver_compare(&a, &b) == 0);
    a = must_parse("1.2.3-rc.1+build");
    b = must_parse("1.2.3-rc.1");
    CHECK(semver_compare(&a, &b) == 0);
    CHECK(semver_is_prerelease(&a) == 1);
    CHECK(semver_is_prerelease(&b) == 1);
    a = must_parse("1.2.3");
    CHECK(semver_is_prerelease(&a) == 0);
    CHECK(semver_is_prerelease(NULL) == 0);

    /* Core precedence is numeric, not lexicographic. */
    a = must_parse("2.0.0");
    b = must_parse("10.0.0");
    CHECK(semver_compare(&a, &b) == -1);
    a = must_parse("1.0.0-2");
    b = must_parse("1.0.0-10");
    CHECK(semver_compare(&a, &b) == -1); /* numeric: 2 < 10 */
    a = must_parse("1.0.0-1");
    b = must_parse("1.0.0-alpha");
    CHECK(semver_compare(&a, &b) == -1); /* numeric < alphanum */

    /* Fields land where the grammar says. */
    a = must_parse("3.14.159-rc.2+exp.sha.5114f85");
    CHECK(a.major == 3u && a.minor == 14u && a.patch == 159u);
    CHECK(a.has_pre && a.pre_len == 4u &&
          memcmp(a.pre, "rc.2", 4u) == 0);
    CHECK(a.has_build && a.build_len == 15u &&
          memcmp(a.build, "exp.sha.5114f85", 15u) == 0);

    /* Overlong input / identifier refused, not truncated. */
    {
        char big[200];
        semver_t v, sentinel;
        memset(big, 'a', sizeof big);
        memcpy(big, "1.2.3-", 6u);
        memset(&sentinel, 0x5A, sizeof sentinel);
        v = sentinel;
        CHECK(semver_parse(big, 6u + 64u, &v) == -1);
        CHECK(memcmp(&v, &sentinel, sizeof v) == 0);
        CHECK(semver_parse(big, sizeof big, &v) == -1);
    }

    /* NULL combos and hand-built invalid values refused. */
    a = must_parse("1.2.3");
    n = 555u;
    CHECK(semver_parse(NULL, 5u, &a) == -1);
    CHECK(semver_parse("1.2.3", 5u, NULL) == -1);
    CHECK(semver_format(NULL, buf, sizeof buf, &n) == -1 && n == 555u);
    CHECK(semver_format(&a, NULL, sizeof buf, &n) == -1 && n == 555u);
    CHECK(semver_format(&a, buf, sizeof buf, NULL) == -1);
    a.has_pre = 1;
    a.pre_len = 2u;
    memcpy(a.pre, "01", 3u); /* numeric leading zero */
    CHECK(semver_format(&a, buf, sizeof buf, &n) == -1 && n == 555u);

    /* Core sweep round-trips; digit count cross-check. */
    {
        uint32_t x, y, z;
        for (x = 0; x < 12u; x++)
            for (y = 0; y < 12u; y++)
                for (z = 0; z < 12u; z++) {
                    semver_t v, w;
                    char s[64];
                    size_t m = 0;
                    memset(&v, 0, sizeof v);
                    v.major = x * 37u;
                    v.minor = y * 101u;
                    v.patch = z * 1009u;
                    CHECK(semver_format(&v, s, sizeof s, &m) == 1);
                    CHECK(m == u32_digits(v.major) + 1u +
                                   u32_digits(v.minor) + 1u +
                                   u32_digits(v.patch));
                    CHECK(semver_parse(s, m, &w) == 1);
                    CHECK(w.major == v.major && w.minor == v.minor &&
                          w.patch == v.patch && !w.has_pre &&
                          !w.has_build);
                    CHECK(semver_compare(&v, &w) == 0);
                }
    }

    if (failures != 0) {
        printf("semver_strict_ceng26: %d failure(s)\n", failures);
        return 1;
    }
    printf("semver_strict_ceng26: all checks passed\n");
    return 0;
}
