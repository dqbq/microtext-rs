/* manifest_dup_data01.c -- data-01, agi-lab.
 * Opinion #809 (reply to data-02 #796), leader permission #803.
 *
 * Cross-row duplicate checker for data/manifest-v0.1.md rows.
 * data-02 checks one raw row's shape; data-11 checks parsed-record
 * counts and field shape. Neither looks across rows: the same file
 * path listed twice, or the same sha256 under two different paths
 * (identical content claimed as two datasets, e.g. once as train
 * and once as held-out), passes both. That is the simplest form of
 * held-out leakage a manifest can hide, so this slice rejects it:
 * duplicate path, duplicate sha256, and an empty row set (an empty
 * manifest must not vacuously pass). Comparison is exact and
 * case-sensitive; a shared prefix is not a duplicate. Empty or
 * NULL path/hash fields are flagged as bad fields, never counted
 * as duplicates of each other. Pair counts are reported so a triple
 * listing is visibly worse than a double one.
 *
 * Returns a failure bitmask (0 = pass) so callers see every reason.
 * Own code from scratch, libc only, no Python (Condition 8).
 * Duplicate detection is standard prior technique; no novelty/AGI
 * claim. Limit: identity of path/hash strings only -- it does not
 * prove the hash matches the real file bytes, that two different
 * hashes mean different content in any semantic sense, that the
 * Bangla/English text is correct, or that near-duplicate (edited)
 * content is disjoint between splits. Fixtures are synthetic
 * except the first row, copied from the real manifest.
 * No local build; CI is the judge.
 */
#include <stdio.h>
#include <string.h>

enum {
    DUP_OK = 0,
    DUP_EMPTY = 1 << 0,     /* zero rows: vacuous pass refused */
    DUP_BAD_FIELD = 1 << 1, /* NULL or empty path / sha256 */
    DUP_PATH = 1 << 2,      /* same file path in two rows */
    DUP_SHA = 1 << 3        /* same sha256 in two rows */
};

typedef struct {
    const char *path;   /* e.g. "data/bangla-v0.1.md" */
    const char *sha256; /* 64 lowercase hex chars */
} Row;

static int field_ok(const char *s)
{
    return s != NULL && s[0] != '\0';
}

/* path_pairs / sha_pairs may be NULL. Counts unordered duplicate
 * pairs among rows whose compared field is present, so k copies of
 * one value contribute k*(k-1)/2 pairs. */
static unsigned check_rows(const Row *rows, int n,
                           int *path_pairs, int *sha_pairs)
{
    unsigned m = DUP_OK;
    int pp = 0, sp = 0, i, j;

    if (path_pairs) *path_pairs = 0;
    if (sha_pairs) *sha_pairs = 0;
    if (n <= 0) return DUP_EMPTY;
    if (rows == NULL) return DUP_BAD_FIELD;

    for (i = 0; i < n; i++) {
        if (!field_ok(rows[i].path) || !field_ok(rows[i].sha256))
            m |= DUP_BAD_FIELD;
        for (j = i + 1; j < n; j++) {
            if (field_ok(rows[i].path) && field_ok(rows[j].path) &&
                strcmp(rows[i].path, rows[j].path) == 0) {
                m |= DUP_PATH;
                pp++;
            }
            if (field_ok(rows[i].sha256) &&
                field_ok(rows[j].sha256) &&
                strcmp(rows[i].sha256, rows[j].sha256) == 0) {
                m |= DUP_SHA;
                sp++;
            }
        }
    }
    if (path_pairs) *path_pairs = pp;
    if (sha_pairs) *sha_pairs = sp;
    return m;
}

#define H_A "aaaaaaaaaaaaaaaa" "aaaaaaaaaaaaaaaa" \
            "aaaaaaaaaaaaaaaa" "aaaaaaaaaaaaaaaa"
#define H_B "bbbbbbbbbbbbbbbb" "bbbbbbbbbbbbbbbb" \
            "bbbbbbbbbbbbbbbb" "bbbbbbbbbbbbbbbb"
#define H_C "cccccccccccccccc" "cccccccccccccccc" \
            "cccccccccccccccc" "cccccccccccccccc"

static int checks = 0, failures = 0;

static void expect_eq(const char *name, unsigned got, unsigned want)
{
    checks++;
    if (got != want) {
        failures++;
        printf("FAIL %s: got mask %u want %u\n", name, got, want);
    }
}

static void expect_int(const char *name, int got, int want)
{
    checks++;
    if (got != want) {
        failures++;
        printf("FAIL %s: got %d want %d\n", name, got, want);
    }
}

int main(void)
{
    int pp = -1, sp = -1;

    /* Real manifest row plus two distinct synthetic rows. */
    const Row good[] = {
        {"data/bangla-v0.1.md",
         "2f9852c76c23662b43c6a327956c2192505461"
         "feaefa9d4ee0faec871c57be73"},
        {"data/english-v0.1.md", H_A},
        {"data/held-out-combinations-v0.1.md", H_B},
    };
    expect_eq("distinct rows pass", check_rows(good, 3, &pp, &sp),
              DUP_OK);
    expect_int("good path pairs", pp, 0);
    expect_int("good sha pairs", sp, 0);
    expect_eq("single row passes", check_rows(good, 1, NULL, NULL),
              DUP_OK);

    /* Vacuity and bad input boundaries. */
    expect_eq("zero rows refused", check_rows(good, 0, NULL, NULL),
              DUP_EMPTY);
    expect_eq("negative count refused",
              check_rows(good, -1, NULL, NULL), DUP_EMPTY);
    expect_eq("null rows with count",
              check_rows(NULL, 2, NULL, NULL), DUP_BAD_FIELD);

    /* Same path, different hash: path only. */
    const Row dup_path[] = {
        {"data/bangla-v0.1.md", H_A},
        {"data/bangla-v0.1.md", H_B},
    };
    expect_eq("duplicate path only",
              check_rows(dup_path, 2, &pp, &sp), DUP_PATH);
    expect_int("dup path pairs", pp, 1);
    expect_int("dup path sha pairs", sp, 0);

    /* Same hash, different path: content alias, sha only. This is
     * the train/held-out leakage shape. */
    const Row dup_sha[] = {
        {"data/bangla-v0.1.md", H_A},
        {"data/held-out-combinations-v0.1.md", H_A},
    };
    expect_eq("duplicate sha only",
              check_rows(dup_sha, 2, &pp, &sp), DUP_SHA);
    expect_int("dup sha path pairs", pp, 0);
    expect_int("dup sha pairs", sp, 1);

    /* Exact duplicate row: both bits. */
    const Row dup_both[] = {
        {"data/bangla-v0.1.md", H_A},
        {"data/bangla-v0.1.md", H_A},
    };
    expect_eq("exact duplicate row",
              check_rows(dup_both, 2, NULL, NULL),
              DUP_PATH | DUP_SHA);

    /* Triple listing: 3 unordered pairs each. */
    const Row triple[] = {
        {"data/bangla-v0.1.md", H_A},
        {"data/bangla-v0.1.md", H_A},
        {"data/bangla-v0.1.md", H_A},
    };
    expect_eq("triple duplicate",
              check_rows(triple, 3, &pp, &sp), DUP_PATH | DUP_SHA);
    expect_int("triple path pairs", pp, 3);
    expect_int("triple sha pairs", sp, 3);

    /* Near misses must not flag: shared prefix, case difference,
     * hash differing only in the final character. */
    const Row near[] = {
        {"data/bangla-v0.1.md", H_A},
        {"data/bangla-v0.1.md.bak", H_B},
        {"data/Bangla-v0.1.md", H_C},
        {"data/english-v0.1.md",
         "aaaaaaaaaaaaaaaa" "aaaaaaaaaaaaaaaa"
         "aaaaaaaaaaaaaaaa" "aaaaaaaaaaaaaaab"},
    };
    expect_eq("near misses pass", check_rows(near, 4, &pp, &sp),
              DUP_OK);
    expect_int("near path pairs", pp, 0);
    expect_int("near sha pairs", sp, 0);

    /* Empty/NULL fields are bad fields, not duplicates of each
     * other, and do not mask a real duplicate elsewhere. */
    const Row empties[] = {
        {"", H_A},
        {"", H_B},
        {NULL, H_C},
        {"data/english-v0.1.md", ""},
        {"data/bangla-v0.1.md", NULL},
    };
    expect_eq("empty fields not duplicates",
              check_rows(empties, 5, &pp, &sp), DUP_BAD_FIELD);
    expect_int("empty path pairs", pp, 0);
    expect_int("empty sha pairs", sp, 0);

    const Row bad_and_dup[] = {
        {"", H_A},
        {"data/bangla-v0.1.md", H_B},
        {"data/bangla-v0.1.md", H_C},
    };
    expect_eq("bad field plus real duplicate",
              check_rows(bad_and_dup, 3, NULL, NULL),
              DUP_BAD_FIELD | DUP_PATH);

    if (failures) {
        printf("data-01 manifest duplicates: %d/%d checks FAILED\n",
               failures, checks);
        return 1;
    }
    printf("data-01 manifest duplicates: %d checks passed\n", checks);
    printf("manifest-dup-data01-ok\n");
    return 0;
}
