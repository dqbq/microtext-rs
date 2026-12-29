/* split_range_policy_data04.c -- data-04, agi-lab.
 * Opinion #810 (reply to data-02 #796), leader permission #803.
 *
 * Held-out split disjointness by numeric file-id ranges, plus exact
 * language/split tag vocabulary. A manifest policy assigns each
 * (lang, split) cell one half-open id range [lo, hi):
 *   lang  in {"bn", "en"}        (exact, case-sensitive)
 *   split in {"train", "heldout"} (exact; "held-out" is rejected)
 * All four cells must be present exactly once, every range non-empty
 * (lo < hi), ranges sorted by lo, and no two ranges may overlap --
 * ids are global, so a bn range overlapping an en range is also a
 * collision. Adjacency (one range's hi == next range's lo) is the
 * intended partition and passes. Gaps between ranges are allowed:
 * unassigned ids are simply unused, not silently in either split.
 *
 * Distinct from data-02 manifest row shape (raw markdown), data-11
 * nonvacuity counts (per-cell minima), and duplicate-content
 * detection: this checks the id-range partition and tag spelling
 * only. Returns a failure bitmask (0 = pass).
 *
 * Own code from scratch, libc only, no Python (Condition 8).
 * Range/tag validation is standard prior technique; no novelty/AGI
 * claim. Limits: synthetic fixtures; it does not read the real
 * manifest, prove Bangla/English correctness, prove held-out
 * content is semantically disjoint from train, or prove any file
 * actually carries the id its range claims. No local build; CI is
 * the judge.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

enum {
    POL_OK = 0,
    POL_EMPTY_SET = 1 << 0,   /* no ranges at all */
    POL_BAD_LANG = 1 << 1,    /* lang not exactly "bn"/"en" */
    POL_BAD_SPLIT = 1 << 2,   /* split not exactly train/heldout */
    POL_EMPTY_RANGE = 1 << 3, /* lo >= hi */
    POL_DUP_CELL = 1 << 4,    /* same (lang, split) twice */
    POL_MISSING_CELL = 1 << 5,/* one of bn/en x train/heldout absent */
    POL_UNSORTED = 1 << 6,    /* lo not strictly increasing */
    POL_OVERLAP = 1 << 7      /* two ranges share an id */
};

struct range {
    const char *lang;
    const char *split;
    unsigned lo; /* inclusive */
    unsigned hi; /* exclusive */
};

static int lang_index(const char *s)
{
    if (s == NULL) return -1;
    if (strcmp(s, "bn") == 0) return 0;
    if (strcmp(s, "en") == 0) return 1;
    return -1;
}

static int split_index(const char *s)
{
    if (s == NULL) return -1;
    if (strcmp(s, "train") == 0) return 0;
    if (strcmp(s, "heldout") == 0) return 1;
    return -1;
}

static unsigned check_policy(const struct range *r, size_t n)
{
    unsigned m = 0;
    int seen[2][2] = {{0, 0}, {0, 0}};
    size_t i, j;

    if (r == NULL || n == 0) return POL_EMPTY_SET;

    for (i = 0; i < n; i++) {
        int li = lang_index(r[i].lang);
        int si = split_index(r[i].split);
        if (li < 0) m |= POL_BAD_LANG;
        if (si < 0) m |= POL_BAD_SPLIT;
        if (r[i].lo >= r[i].hi) m |= POL_EMPTY_RANGE;
        if (li >= 0 && si >= 0) {
            if (seen[li][si]) m |= POL_DUP_CELL;
            seen[li][si] = 1;
        }
        if (i > 0 && r[i].lo <= r[i - 1].lo) m |= POL_UNSORTED;
    }
    for (i = 0; i < 2; i++)
        for (j = 0; j < 2; j++)
            if (!seen[i][j]) m |= POL_MISSING_CELL;

    /* Pairwise, order-independent: [lo,hi) overlap iff each lo is
     * below the other's hi. Empty ranges (lo>=hi) contain no ids,
     * so they cannot overlap; they are already flagged above. */
    for (i = 0; i < n; i++)
        for (j = i + 1; j < n; j++)
            if (r[i].lo < r[i].hi && r[j].lo < r[j].hi &&
                r[i].lo < r[j].hi && r[j].lo < r[i].hi)
                m |= POL_OVERLAP;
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

#define N(a) (sizeof(a) / sizeof((a)[0]))

int main(void)
{
    /* Canonical partition: adjacent half-open ranges, all 4 cells. */
    static const struct range good[] = {
        {"bn", "train", 0, 100},
        {"bn", "heldout", 100, 130},
        {"en", "train", 130, 230},
        {"en", "heldout", 230, 260},
    };
    /* Gaps are allowed: ids 50..59 and 200..209 unassigned. */
    static const struct range gapped[] = {
        {"bn", "train", 0, 50},
        {"bn", "heldout", 60, 80},
        {"en", "train", 80, 200},
        {"en", "heldout", 210, 240},
    };
    static const struct range overlap_same_lang[] = {
        {"bn", "train", 0, 100},
        {"bn", "heldout", 99, 130}, /* id 99 in both splits */
        {"en", "train", 130, 230},
        {"en", "heldout", 230, 260},
    };
    static const struct range overlap_cross_lang[] = {
        {"bn", "train", 0, 100},
        {"bn", "heldout", 100, 130},
        {"en", "train", 129, 230}, /* id 129 already bn heldout */
        {"en", "heldout", 230, 260},
    };
    static const struct range contained[] = {
        {"bn", "train", 0, 300},
        {"bn", "heldout", 100, 130}, /* wholly inside bn train */
        {"en", "train", 300, 400},
        {"en", "heldout", 400, 430},
    };
    static const struct range empty_range[] = {
        {"bn", "train", 0, 100},
        {"bn", "heldout", 100, 100}, /* lo == hi: no ids */
        {"en", "train", 101, 200},
        {"en", "heldout", 200, 230},
    };
    static const struct range inverted[] = {
        {"bn", "train", 0, 100},
        {"bn", "heldout", 130, 100}, /* lo > hi */
        {"en", "train", 140, 230},
        {"en", "heldout", 230, 260},
    };
    static const struct range bad_lang_word[] = {
        {"bangla", "train", 0, 100},
        {"bn", "heldout", 100, 130},
        {"en", "train", 130, 230},
        {"en", "heldout", 230, 260},
    };
    static const struct range bad_lang_case[] = {
        {"BN", "train", 0, 100},
        {"bn", "heldout", 100, 130},
        {"en", "train", 130, 230},
        {"en", "heldout", 230, 260},
    };
    static const struct range bad_lang_space[] = {
        {"bn ", "train", 0, 100},
        {"bn", "heldout", 100, 130},
        {"en", "train", 130, 230},
        {"en", "heldout", 230, 260},
    };
    static const struct range bad_split_hyphen[] = {
        {"bn", "train", 0, 100},
        {"bn", "held-out", 100, 130},
        {"en", "train", 130, 230},
        {"en", "heldout", 230, 260},
    };
    static const struct range bad_split_case[] = {
        {"bn", "Train", 0, 100},
        {"bn", "heldout", 100, 130},
        {"en", "train", 130, 230},
        {"en", "heldout", 230, 260},
    };
    static const struct range null_lang[] = {
        {NULL, "train", 0, 100},
        {"bn", "heldout", 100, 130},
        {"en", "train", 130, 230},
        {"en", "heldout", 230, 260},
    };
    static const struct range null_split[] = {
        {"bn", NULL, 0, 100},
        {"bn", "heldout", 100, 130},
        {"en", "train", 130, 230},
        {"en", "heldout", 230, 260},
    };
    static const struct range dup_cell[] = {
        {"bn", "train", 0, 100},
        {"bn", "train", 100, 130}, /* bn heldout replaced by 2nd train */
        {"en", "train", 130, 230},
        {"en", "heldout", 230, 260},
    };
    static const struct range missing_cell[] = {
        {"bn", "train", 0, 100},
        {"bn", "heldout", 100, 130},
        {"en", "train", 130, 230},
        /* en heldout absent */
    };
    static const struct range unsorted[] = {
        {"bn", "heldout", 100, 130},
        {"bn", "train", 0, 100},
        {"en", "train", 130, 230},
        {"en", "heldout", 230, 260},
    };
    static const struct range equal_lo[] = {
        {"bn", "train", 0, 100},
        {"bn", "heldout", 0, 30}, /* same lo: unsorted and overlap */
        {"en", "train", 100, 200},
        {"en", "heldout", 200, 230},
    };
    static const struct range single_id_cells[] = {
        {"bn", "train", 0, 1},
        {"bn", "heldout", 1, 2},
        {"en", "train", 2, 3},
        {"en", "heldout", 3, 4},
    };
    static const struct range high_ids[] = {
        {"bn", "train", 4000000000u, 4000000100u},
        {"bn", "heldout", 4000000100u, 4000000130u},
        {"en", "train", 4000000130u, 4000000230u},
        {"en", "heldout", 4000000230u, 4000000260u},
    };

    expect_eq("adjacent partition passes", check_policy(good, N(good)),
              POL_OK);
    expect_eq("gaps allowed", check_policy(gapped, N(gapped)), POL_OK);
    expect_eq("single-id cells pass",
              check_policy(single_id_cells, N(single_id_cells)), POL_OK);
    expect_eq("high ids pass", check_policy(high_ids, N(high_ids)),
              POL_OK);
    expect_eq("empty set", check_policy(good, 0), POL_EMPTY_SET);
    expect_eq("null set", check_policy(NULL, 4), POL_EMPTY_SET);
    expect_eq("overlap same lang",
              check_policy(overlap_same_lang, N(overlap_same_lang)),
              POL_OVERLAP);
    expect_eq("overlap cross lang",
              check_policy(overlap_cross_lang, N(overlap_cross_lang)),
              POL_OVERLAP);
    expect_eq("contained range overlaps",
              check_policy(contained, N(contained)), POL_OVERLAP);
    expect_eq("empty range exactly EMPTY_RANGE",
              check_policy(empty_range, N(empty_range)),
              POL_EMPTY_RANGE);
    expect_eq("inverted range exactly EMPTY_RANGE",
              check_policy(inverted, N(inverted)), POL_EMPTY_RANGE);
    expect_eq("lang word rejected (+missing bn train)",
              check_policy(bad_lang_word, N(bad_lang_word)),
              POL_BAD_LANG | POL_MISSING_CELL);
    expect_eq("lang case rejected",
              check_policy(bad_lang_case, N(bad_lang_case)),
              POL_BAD_LANG | POL_MISSING_CELL);
    expect_eq("lang trailing space rejected",
              check_policy(bad_lang_space, N(bad_lang_space)),
              POL_BAD_LANG | POL_MISSING_CELL);
    expect_eq("split held-out hyphen rejected",
              check_policy(bad_split_hyphen, N(bad_split_hyphen)),
              POL_BAD_SPLIT | POL_MISSING_CELL);
    expect_eq("split case rejected",
              check_policy(bad_split_case, N(bad_split_case)),
              POL_BAD_SPLIT | POL_MISSING_CELL);
    expect_eq("null lang rejected, no crash",
              check_policy(null_lang, N(null_lang)),
              POL_BAD_LANG | POL_MISSING_CELL);
    expect_eq("null split rejected, no crash",
              check_policy(null_split, N(null_split)),
              POL_BAD_SPLIT | POL_MISSING_CELL);
    expect_eq("duplicate cell also missing",
              check_policy(dup_cell, N(dup_cell)),
              POL_DUP_CELL | POL_MISSING_CELL);
    expect_eq("missing cell exactly MISSING_CELL",
              check_policy(missing_cell, N(missing_cell)),
              POL_MISSING_CELL);
    expect_eq("unsorted exactly UNSORTED (no overlap)",
              check_policy(unsorted, N(unsorted)), POL_UNSORTED);
    expect_eq("equal lo unsorted and overlap",
              check_policy(equal_lo, N(equal_lo)),
              POL_UNSORTED | POL_OVERLAP);

    if (failures) {
        printf("data-04 split range policy: %d/%d checks FAILED\n",
               failures, checks);
        return 1;
    }
    printf("data-04 split range policy: %d checks passed\n", checks);
    printf("split-range-policy-data04-ok\n");
    return 0;
}
