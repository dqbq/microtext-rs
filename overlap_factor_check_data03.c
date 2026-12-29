/* overlap_factor_check_data03.c -- data-03, agi-lab.
 * Mechanical checker for the v0.3 held-out files proposed by
 * data-02 (#542) and data-01 (#545): exact mother-prompt overlap
 * between train and held-out must be 0, duplicate mother prompts
 * must be 0, and factor-tag / section counts must match exactly.
 * Own-written code (Condition 8). This checks file structure only;
 * it does not prove Bangla correctness (owner-unreviewed) and makes
 * no novelty claim: held-out evaluation is prior art.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROMPTS 128
#define MAX_LINE 2048

static char prompts[MAX_PROMPTS][MAX_LINE];
static int kinds[MAX_PROMPTS]; /* 0 = train, 1 = held-out */
static int nprompts = 0;

static void fail(const char *what, long got, long want) {
    fprintf(stderr, "overlap-factor FAIL: %s got=%ld want=%ld\n",
            what, got, want);
    exit(1);
}

static void expect(const char *what, long got, long want) {
    if (got != want) fail(what, got, want);
}

static void add_prompt(const char *text, int kind) {
    if (nprompts >= MAX_PROMPTS) fail("prompt capacity", nprompts, MAX_PROMPTS);
    snprintf(prompts[nprompts], MAX_LINE, "%s", text);
    kinds[nprompts] = kind;
    nprompts++;
}

/* Exact-string pair counts over the prompts added since `start`. */
static long count_pairs(int start, int kind_a, int kind_b) {
    long n = 0;
    int i, j;
    for (i = start; i < nprompts; i++) {
        if (kinds[i] != kind_a) continue;
        for (j = i + 1; j < nprompts; j++) {
            if (kinds[j] != kind_b) continue;
            if (strcmp(prompts[i], prompts[j]) == 0) n++;
        }
    }
    return n;
}

static long count_overlap(int start) {
    /* train (kind 0) vs held-out (kind 1), all ordered pairs. */
    long n = 0;
    int i, j;
    for (i = start; i < nprompts; i++) {
        if (kinds[i] != 0) continue;
        for (j = start; j < nprompts; j++) {
            if (kinds[j] != 1) continue;
            if (strcmp(prompts[i], prompts[j]) == 0) n++;
        }
    }
    return n;
}

static void strip_newline(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) s[--n] = '\0';
}

/* data-02 file: rows "P01 [P] <mother> <child marker> ..." etc. */
static void check_bangla(const char *path, long *overlap, long *dup) {
    FILE *f = fopen(path, "r");
    char line[MAX_LINE];
    long p = 0, q = 0, r = 0, held = 0, reject = 0;
    int start = nprompts;
    if (!f) { perror(path); exit(1); }
    while (fgets(line, sizeof line, f)) {
        char id;
        const char *tag, *mother, *child;
        char buf[MAX_LINE];
        size_t len;
        if (!(line[0] >= 'A' && line[0] <= 'Z' &&
              line[1] >= '0' && line[1] <= '9' &&
              line[2] >= '0' && line[2] <= '9' && line[3] == ' '))
            continue;
        id = line[0];
        if (id == 'N') {
            if (!strstr(line, "REJECT")) fail("bangla reject marker", 0, 1);
            reject++;
            continue;
        }
        if (id != 'P' && id != 'Q' && id != 'R' && id != 'H') continue;
        tag = (id == 'P') ? " [P] " : (id == 'Q') ? " [Q] "
              : (id == 'R') ? " [R] " : " [P+Q+R] ";
        if (!strstr(line, tag)) fail("bangla factor tag", 0, 1);
        mother = strstr(line, "] ");
        child = strstr(line, " শিশু:");
        if (!mother || !child || child <= mother + 2)
            fail("bangla mother prompt span", 0, 1);
        mother += 2;
        len = (size_t)(child - mother);
        if (len >= sizeof buf) fail("bangla mother length", (long)len, MAX_LINE);
        memcpy(buf, mother, len);
        buf[len] = '\0';
        if (id == 'P') p++;
        else if (id == 'Q') q++;
        else if (id == 'R') r++;
        else held++;
        add_prompt(buf, id == 'H' ? 1 : 0);
    }
    fclose(f);
    expect("bangla [P] rows", p, 12);
    expect("bangla [Q] rows", q, 12);
    expect("bangla [R] rows", r, 12);
    expect("bangla [P+Q+R] held-out rows", held, 16);
    expect("bangla reject rows", reject, 6);
    *overlap = count_overlap(start);
    *dup = count_pairs(start, 0, 0) + count_pairs(start, 1, 1) + *overlap;
    expect("bangla train/held-out mother overlap", *overlap, 0);
    expect("bangla duplicate mother prompts", *dup, 0);
    printf("bangla-v0.3 train=%ld P=%ld Q=%ld R=%ld held=%ld reject=%ld "
           "overlap=%ld dup=%ld\n",
           p + q + r, p, q, r, held, reject, *overlap, *dup);
}

/* data-01 file: "mother: ..." lines under Train / Held-out headings. */
static void check_mixed(const char *path, long *overlap, long *dup) {
    FILE *f = fopen(path, "r");
    char line[MAX_LINE];
    long train = 0, control = 0, cross = 0, reject = 0;
    int section = -1; /* 0 train, 1 held control, 2 cross, 3 negative */
    int start = nprompts;
    if (!f) { perror(path); exit(1); }
    while (fgets(line, sizeof line, f)) {
        strip_newline(line);
        if (strncmp(line, "## ", 3) == 0) {
            if (strstr(line, "Train")) section = 0;
            else if (strstr(line, "Held-out control")) section = 1;
            else if (strstr(line, "cross-lingual")) section = 2;
            else if (strstr(line, "Negative")) section = 3;
            else section = -1;
            continue;
        }
        if (strncmp(line, "mother: ", 8) == 0) {
            if (section == 0) { train++; add_prompt(line + 8, 0); }
            else if (section == 1) { control++; add_prompt(line + 8, 1); }
            else if (section == 2) { cross++; add_prompt(line + 8, 1); }
            else fail("mixed mother outside section", section, 0);
        } else if (strncmp(line, "reject: ", 8) == 0) {
            if (section != 3) fail("mixed reject outside section", section, 3);
            reject++;
        }
    }
    fclose(f);
    expect("mixed train mother rows", train, 16);
    expect("mixed held-out control rows", control, 6);
    expect("mixed cross-lingual rows", cross, 6);
    expect("mixed reject rows", reject, 6);
    *overlap = count_overlap(start);
    *dup = count_pairs(start, 0, 0) + count_pairs(start, 1, 1) + *overlap;
    expect("mixed train/held-out mother overlap", *overlap, 0);
    expect("mixed duplicate mother prompts", *dup, 0);
    printf("mixed-v0.3 train=%ld held_control=%ld cross=%ld reject=%ld "
           "overlap=%ld dup=%ld\n",
           train, control, cross, reject, *overlap, *dup);
}

int main(void) {
    long bo, bd, mo, md;
    check_bangla("data/bangla-curriculum-v0.3-data02.md", &bo, &bd);
    check_mixed("data/mixed-heldout-v0.3-data01.md", &mo, &md);
    printf("overlap-factor-ok bangla_overlap=%ld bangla_dup=%ld "
           "mixed_overlap=%ld mixed_dup=%ld\n", bo, bd, mo, md);
    return 0;
}
