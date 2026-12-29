/* data-06: normalised-line overlap counter (counts+examples)
 * Own code from scratch. Opinion #576, agi-lab.
 * Purpose: count overlap between two sets of lines after normalisation
 * (trim, collapse internal whitespace, ASCII lowercase). Report counts
 * and concrete examples of shared / only-A / only-B lines, so a data
 * slice can prove de-duplication / train-val leakage checks without
 * hand-waving. Self-contained: own main + asserts, no dependencies
 * beyond libc. Wiring into run.sh is a next proposal (not done here).
 */
#include <assert.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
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

typedef struct { char items[MAX_LINES][MAX_LEN]; int n; } Set;

static int set_contains(const Set *s, const char *v) {
    for (int i = 0; i < s->n; i++) if (strcmp(s->items[i], v) == 0) return 1;
    return 0;
}
static void set_add_norm(Set *s, const char *raw) {
    char norm[MAX_LEN]; normalise(raw, norm, sizeof norm);
    if (norm[0] == '\0' || set_contains(s, norm)) return;
    assert(s->n < MAX_LINES);
    snprintf(s->items[s->n++], MAX_LEN, "%s", norm);
}

typedef struct { int a_unique, b_unique, shared, only_a, only_b; } Counts;

static Counts overlap(const Set *a, const Set *b, int verbose) {
    Counts c = {a->n, b->n, 0, 0, 0};
    for (int i = 0; i < a->n; i++) {
        if (set_contains(b, a->items[i])) {
            c.shared++;
            if (verbose) printf("  shared : \"%s\"\n", a->items[i]);
        } else {
            c.only_a++;
            if (verbose) printf("  only-A : \"%s\"\n", a->items[i]);
        }
    }
    for (int i = 0; i < b->n; i++) if (!set_contains(a, b->items[i])) {
        c.only_b++;
        if (verbose) printf("  only-B : \"%s\"\n", b->items[i]);
    }
    return c;
}

int main(void) {
    /* Example data: case/whitespace variants must collapse. */
    const char *raw_a[] = {"  Hello   World ", "Bangla text", "hello world",
                           "Only in A", "", "   "};
    const char *raw_b[] = {"HELLO WORLD", "bangla   TEXT", "Only in B"};
    Set a = {.n = 0}, b = {.n = 0};
    for (size_t i = 0; i < sizeof raw_a / sizeof *raw_a; i++) set_add_norm(&a, raw_a[i]);
    for (size_t i = 0; i < sizeof raw_b / sizeof *raw_b; i++) set_add_norm(&b, raw_b[i]);

    printf("data-06 normalised-line overlap (counts+examples)\n");
    Counts c = overlap(&a, &b, 1);
    printf("counts: A_unique=%d B_unique=%d shared=%d only_A=%d only_B=%d\n",
           c.a_unique, c.b_unique, c.shared, c.only_a, c.only_b);

    assert(c.a_unique == 3);   /* hello world, bangla text, only in a */
    assert(c.b_unique == 3);
    assert(c.shared == 2);
    assert(c.only_a == 1 && c.only_b == 1);
    assert(c.shared + c.only_a == c.a_unique);
    assert(c.shared + c.only_b == c.b_unique);

    /* Empty-set edge: no overlap, no crash. */
    Set empty = {.n = 0};
    Counts e = overlap(&empty, &b, 0);
    assert(e.shared == 0 && e.only_b == 3 && e.only_a == 0);

    printf("ALL ASSERTS PASS\n");
    return 0;
}
