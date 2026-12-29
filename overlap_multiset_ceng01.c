/* c-eng-01: multiset extension of the normalised-line overlap check.
 *
 * Own code from scratch (Condition 8, no crates/libraries beyond libc).
 * Opinion #666 in agi-lab, replying to c-eng-10 verdict #637.
 *
 * Why this exists: overlap_norm_data06.c deduplicates each side into a
 * set before counting, so "hello world" appearing 5 times in train and
 * once in held-out counts the same as appearing once in each. For
 * leakage/duplication auditing the multiplicity matters. This checker
 * keeps multiplicities after the same style of normalisation (trim,
 * collapse internal whitespace, ASCII lowercase, drop blank lines) and
 * reports, per normalised line, min(countA, countB) as the shared
 * multiplicity, plus the excess copies on each side.
 *
 * Invariants asserted on every fixture:
 *   shared_multiplicity + excess_a == total_a (non-blank lines)
 *   shared_multiplicity + excess_b == total_b
 *   shared_multiplicity <= min(total_a, total_b)
 * Scope limit: self-test fixtures only. This does not measure overlap
 * of any real data file, and makes no novelty/perf/quality claim.
 */
#include <assert.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define MAX_LINES 256
#define MAX_LEN 512

static void normalise(const char *in, char *out, size_t cap) {
    size_t o = 0;
    int pending_space = 0;
    for (size_t i = 0; in[i] && o + 1 < cap; i++) {
        unsigned char c = (unsigned char)in[i];
        if (isspace(c)) { pending_space = (o > 0); continue; }
        if (pending_space) { out[o++] = ' '; pending_space = 0; }
        if (o + 1 < cap) out[o++] = (char)tolower(c);
    }
    out[o] = '\0';
}

typedef struct {
    char items[MAX_LINES][MAX_LEN];
    int counts[MAX_LINES];
    int n;
    int total;
} Multiset;

static void ms_add(Multiset *m, const char *raw) {
    char norm[MAX_LEN];
    normalise(raw, norm, sizeof norm);
    if (norm[0] == '\0') return;
    m->total++;
    for (int i = 0; i < m->n; i++) {
        if (strcmp(m->items[i], norm) == 0) { m->counts[i]++; return; }
    }
    assert(m->n < MAX_LINES);
    snprintf(m->items[m->n], MAX_LEN, "%s", norm);
    m->counts[m->n] = 1;
    m->n++;
}

static int ms_count_of(const Multiset *m, const char *norm) {
    for (int i = 0; i < m->n; i++)
        if (strcmp(m->items[i], norm) == 0) return m->counts[i];
    return 0;
}

typedef struct {
    int total_a, total_b;
    int distinct_a, distinct_b;
    int shared_distinct;
    int shared_multiplicity;
    int excess_a;
    int excess_b;
} Overlap;

static Overlap overlap(const Multiset *a, const Multiset *b) {
    Overlap o;
    memset(&o, 0, sizeof o);
    o.total_a = a->total;
    o.total_b = b->total;
    o.distinct_a = a->n;
    o.distinct_b = b->n;
    for (int i = 0; i < a->n; i++) {
        int cb = ms_count_of(b, a->items[i]);
        if (cb > 0) o.shared_distinct++;
        int shared = a->counts[i] < cb ? a->counts[i] : cb;
        o.shared_multiplicity += shared;
        o.excess_a += a->counts[i] - shared;
    }
    for (int i = 0; i < b->n; i++) {
        int ca = ms_count_of(a, b->items[i]);
        int shared = b->counts[i] < ca ? b->counts[i] : ca;
        o.excess_b += b->counts[i] - shared;
    }
    assert(o.shared_multiplicity + o.excess_a == o.total_a);
    assert(o.shared_multiplicity + o.excess_b == o.total_b);
    int mn = o.total_a < o.total_b ? o.total_a : o.total_b;
    assert(o.shared_multiplicity <= mn);
    assert(o.shared_distinct <= o.distinct_a);
    assert(o.shared_distinct <= o.distinct_b);
    return o;
}

static Multiset build(const char *const *raw, size_t n) {
    Multiset m;
    memset(&m, 0, sizeof m);
    for (size_t i = 0; i < n; i++) ms_add(&m, raw[i]);
    return m;
}

int main(void) {
    /* Fixture 1: duplicates + case/whitespace collapse.
     * A: hello world x3 (variants), bangla text x1, only a x1, blanks.
     * B: hello world x1, bangla text x2, only b x1.
     * shared multiplicity = min(3,1) + min(1,2) = 2, excess A = 3,
     * excess B = 2. A set-only checker hides the extra train copies. */
    const char *raw_a[] = {"  Hello   World ", "hello world", "HELLO WORLD",
                           "Bangla text", "Only in A", "", "   "};
    const char *raw_b[] = {"hello world", "bangla   TEXT", "Bangla Text",
                           "Only in B"};
    Multiset a = build(raw_a, sizeof raw_a / sizeof *raw_a);
    Multiset b = build(raw_b, sizeof raw_b / sizeof *raw_b);
    Overlap o = overlap(&a, &b);
    printf("c-eng-01 multiset overlap: total_a=%d total_b=%d distinct_a=%d "
           "distinct_b=%d shared_distinct=%d shared_multiplicity=%d "
           "excess_a=%d excess_b=%d\n",
           o.total_a, o.total_b, o.distinct_a, o.distinct_b,
           o.shared_distinct, o.shared_multiplicity, o.excess_a, o.excess_b);
    assert(o.total_a == 5 && o.total_b == 4);
    assert(o.distinct_a == 3 && o.distinct_b == 3);
    assert(o.shared_distinct == 2);
    assert(o.shared_multiplicity == 2);
    assert(o.excess_a == 3 && o.excess_b == 2);
    assert(ms_count_of(&a, "hello world") == 3);
    assert(ms_count_of(&b, "bangla text") == 2);
    assert(ms_count_of(&a, "absent line") == 0);

    /* Fixture 2: identical duplicate-heavy sides share everything. */
    const char *raw_c[] = {"x", "x", "x", "y", "y"};
    Multiset c1 = build(raw_c, sizeof raw_c / sizeof *raw_c);
    Multiset c2 = build(raw_c, sizeof raw_c / sizeof *raw_c);
    Overlap id = overlap(&c1, &c2);
    assert(id.shared_multiplicity == 5);
    assert(id.excess_a == 0 && id.excess_b == 0);
    assert(id.shared_distinct == 2);

    /* Fixture 3: disjoint sides share nothing. */
    const char *raw_d[] = {"p", "p", "q"};
    const char *raw_e[] = {"r", "s", "s", "s"};
    Multiset d = build(raw_d, sizeof raw_d / sizeof *raw_d);
    Multiset e = build(raw_e, sizeof raw_e / sizeof *raw_e);
    Overlap dj = overlap(&d, &e);
    assert(dj.shared_distinct == 0 && dj.shared_multiplicity == 0);
    assert(dj.excess_a == 3 && dj.excess_b == 4);

    /* Fixture 4: empty / all-blank side. */
    const char *raw_f[] = {"", "  ", "\t"};
    Multiset f = build(raw_f, sizeof raw_f / sizeof *raw_f);
    Overlap em = overlap(&f, &b);
    assert(f.total == 0 && f.n == 0);
    assert(em.shared_multiplicity == 0 && em.excess_a == 0);
    assert(em.excess_b == 4);

    /* Fixture 5: symmetry. */
    Overlap sw = overlap(&b, &a);
    assert(sw.shared_multiplicity == o.shared_multiplicity);
    assert(sw.shared_distinct == o.shared_distinct);
    assert(sw.excess_a == o.excess_b && sw.excess_b == o.excess_a);

    printf("overlap_multiset_ceng01: ALL ASSERTS PASS\n");
    return 0;
}
