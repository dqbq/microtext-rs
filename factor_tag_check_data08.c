/* factor_tag_check_data08.c -- data-08, agi-lab.
 * Mechanical factor-tag checker for data-05's debt-pairs file
 * (data/bangla-english-debt-pairs-v0.1-data05.md), whose own scoring
 * notes say no checker had verified the factor split mechanically.
 * Verifies, in CI only (no local build): section tags, per-factor row
 * counts, sequential numbering 1..34, held-out = only section carrying
 * [D-far+R-novel], no train section carrying R-novel, and no held-out
 * row first-line verbatim in train. Concepts (distance, repetition,
 * held-out splits) are prior art; no novelty claim (Condition 8).
 * It does NOT verify Bangla correctness (owner-unreviewed) or that a
 * row truly instantiates its factor -- only the tag/count structure. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

enum { NONE, DNEAR, DFAR, RREP, HELD, NEG };
static const char *PATH =
    "data/bangla-english-debt-pairs-v0.1-data05.md";
static char train_first[64][512];
static int ntrain_first;
static char held_first[64][512];
static int nheld_first;

static void expect(const char *what, long got, long want) {
    if (got != want) {
        fprintf(stderr, "factor-tag FAIL: %s got=%ld want=%ld\n",
                what, got, want);
        exit(1);
    }
}

static int section_of(const char *line) {
    if (strncmp(line, "## ", 3) != 0) return -1;
    if (strstr(line, "Negative control")) return NEG;
    if (strstr(line, "[D-far+R-novel]")) return HELD;
    if (strstr(line, "[D-near]")) return DNEAR;
    if (strstr(line, "[D-far]")) return DFAR;
    if (strstr(line, "[R-repeat]")) return RREP;
    return NONE;
}

/* Numbered row: optional spaces, digits, ". " ; returns number or 0. */
static long row_number(const char *line) {
    while (*line == ' ') line++;
    if (!isdigit((unsigned char)*line)) return 0;
    char *end;
    long n = strtol(line, &end, 10);
    if (end[0] != '.' || end[1] != ' ') return 0;
    return n;
}

int main(void) {
    FILE *f = fopen(PATH, "r");
    if (!f) { perror(PATH); return 1; }
    char line[1024];
    int section = NONE;
    long counts[6] = {0};
    long expect_next = 1, total = 0;
    long train_rnovel_sections = 0;
    while (fgets(line, sizeof line, f)) {
        int s = section_of(line);
        if (s >= 0) {
            section = s;
            if ((s == DNEAR || s == DFAR || s == RREP) &&
                strstr(line, "R-novel"))
                train_rnovel_sections++;
            continue;
        }
        long n = row_number(line);
        if (!n || section == NONE) continue;
        expect("sequential row number", n, expect_next);
        expect_next++;
        total++;
        counts[section]++;
        if (section == HELD && nheld_first < 64) {
            snprintf(held_first[nheld_first++], 512, "%s", line);
        } else if (section != HELD && section != NEG &&
                   ntrain_first < 64) {
            snprintf(train_first[ntrain_first++], 512, "%s", line);
        }
    }
    fclose(f);
    expect("total rows", total, 34);
    expect("D-near rows", counts[DNEAR], 10);
    expect("D-far train rows", counts[DFAR], 7);
    expect("R-repeat rows", counts[RREP], 7);
    expect("held-out D-far+R-novel rows", counts[HELD], 6);
    expect("negative-control rows", counts[NEG], 4);
    expect("train sections tagged R-novel", train_rnovel_sections, 0);
    long overlap = 0;
    for (int i = 0; i < nheld_first; i++)
        for (int j = 0; j < ntrain_first; j++)
            if (strcmp(held_first[i], train_first[j]) == 0) overlap++;
    expect("held-out first-line verbatim in train", overlap, 0);
    printf("factor-tag-ok total=%ld d_near=%ld d_far=%ld r_repeat=%ld "
           "held=%ld neg=%ld overlap=%ld\n",
           total, counts[DNEAR], counts[DFAR], counts[RREP],
           counts[HELD], counts[NEG], overlap);
    return 0;
}
