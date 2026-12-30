/* data-06: consecutive duplicate-line gate for dataset text.
 *
 * Own-written from scratch (Condition 8, libc only, standard prior
 * technique; no novelty or AGI claim). Opinion #1266 in agi-lab,
 * leader permission brainGAS #1264, owner explicitly approved whole
 * team / everyone pushes / clone work despite flags 2026-12-30.
 *
 * Why: cross-row duplicate gates exist (data-01 manifest exact
 * duplicates, data-05 near-duplicate row pairs), and byte form is
 * owned by canonical_byte_form_data06.c (trailing whitespace, tabs,
 * control bytes, BOM, final newline). None of them looks inside one
 * document: a copy-paste stutter that repeats the same line twice
 * in a row inflates token counts, teaches the repeat as if it were
 * signal, and can hide a repeated held-out line inside a single row
 * that every cross-row gate sees only once.
 *
 * This gate scans one document line by line and flags consecutive
 * identical non-blank lines, reporting the duplicate-pair count,
 * the longest run of one repeated line, and the 1-based line number
 * of the first duplicate. Blank lines break a run and are never
 * themselves flagged: paragraph spacing is legitimate, and leading /
 * double-final blank lines are canonical form's job.
 *
 * Scope lock / limits: comparison is byte-exact with no trimming or
 * normalisation, so "a " vs "a" passes here (trailing whitespace is
 * canonical form's job) and NFC-vs-NFD Bangla still evades. A flag
 * is for review, not proof of bad data: intentional refrains and
 * repeated dialogue will flag. It proves nothing about Bangla or
 * English correctness, and is not yet wired over the real corpus.
 * Bangla fixtures below are owner-unreviewed.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

enum {
    DUP_OK      = 0u,
    DUP_FOUND   = 1u << 0,
    DUP_EMPTY   = 1u << 1,
    DUP_BAD_ARG = 1u << 2
};

struct dup_report {
    unsigned mask;
    size_t lines;          /* total lines scanned */
    size_t dup_pairs;      /* adjacent identical non-blank pairs */
    size_t longest_run;    /* longest run of one non-blank line */
    size_t first_dup_line; /* 1-based line no. of first duplicate, 0 if none */
};

/* Scan s[0..len). Fills *out (zeroed first) and returns out->mask.
 * A final line without a newline is still compared. Empty input is
 * refused (DUP_EMPTY); NULL with nonzero len, or a NULL report, is
 * DUP_BAD_ARG. Ambiguous input is refused, not guessed. */
static unsigned consecutive_dup_scan(const unsigned char *s, size_t len,
                                     struct dup_report *out)
{
    if (out == NULL) return DUP_BAD_ARG;
    memset(out, 0, sizeof *out);
    if (s == NULL) {
        out->mask = (len == 0) ? DUP_EMPTY : DUP_BAD_ARG;
        return out->mask;
    }
    if (len == 0) {
        out->mask = DUP_EMPTY;
        return out->mask;
    }

    const unsigned char *prev = NULL;
    size_t prev_len = 0;
    size_t run = 0;
    size_t pos = 0;

    while (pos < len) {
        size_t start = pos;
        while (pos < len && s[pos] != '\n') pos++;
        size_t line_len = pos - start;
        if (pos < len) pos++; /* consume the newline */
        out->lines++;

        if (line_len == 0) {
            /* Blank line: breaks any run, never flagged itself. */
            prev = NULL;
            prev_len = 0;
            run = 0;
            continue;
        }
        if (prev != NULL && line_len == prev_len &&
            memcmp(s + start, prev, line_len) == 0) {
            out->dup_pairs++;
            run++;
            if (out->first_dup_line == 0)
                out->first_dup_line = out->lines;
        } else {
            run = 1;
        }
        if (run > out->longest_run) out->longest_run = run;
        prev = s + start;
        prev_len = line_len;
    }

    if (out->dup_pairs > 0) out->mask |= DUP_FOUND;
    return out->mask;
}

static int failures = 0;

static void expect(const char *name, const char *text, unsigned mask,
                   size_t dup_pairs, size_t longest_run,
                   size_t first_dup_line)
{
    struct dup_report r;
    unsigned got = consecutive_dup_scan(
        (const unsigned char *)text, text ? strlen(text) : 0, &r);
    if (got != mask || r.dup_pairs != dup_pairs ||
        r.longest_run != longest_run ||
        r.first_dup_line != first_dup_line) {
        printf("FAIL %s: mask=%u pairs=%zu longest=%zu first=%zu "
               "(want mask=%u pairs=%zu longest=%zu first=%zu)\n",
               name, got, r.dup_pairs, r.longest_run, r.first_dup_line,
               mask, dup_pairs, longest_run, first_dup_line);
        failures++;
    }
}

int main(void)
{
    expect("clean", "alpha\nbeta\ngamma\n", DUP_OK, 0, 1, 0);
    expect("one-pair", "alpha\nalpha\nbeta\n", DUP_FOUND, 1, 2, 2);
    expect("triple-run", "x\nx\nx\n", DUP_FOUND, 2, 3, 2);
    expect("non-consecutive-repeat-passes", "a\nb\na\n", DUP_OK, 0, 1, 0);
    expect("blank-separated-repeat-passes", "a\n\na\n", DUP_OK, 0, 1, 0);
    expect("blank-run-not-flagged", "a\n\n\nb\n", DUP_OK, 0, 1, 0);
    expect("no-final-newline-dup", "a\na", DUP_FOUND, 1, 2, 2);
    expect("single-line-no-newline", "only", DUP_OK, 0, 1, 0);
    /* Byte-exact: trailing-space variant is canonical form's job. */
    expect("trailing-space-variant-passes", "a \na\n", DUP_OK, 0, 1, 0);
    expect("two-runs", "a\na\nb\nb\nb\nc\n", DUP_FOUND, 3, 3, 2);
    /* Bangla fixture, owner-unreviewed. */
    expect("bangla-dup",
           "\xE0\xA6\x86\xE0\xA6\xAE\xE0\xA6\xBF\n"
           "\xE0\xA6\x86\xE0\xA6\xAE\xE0\xA6\xBF\n",
           DUP_FOUND, 1, 2, 2);
    expect("empty", "", DUP_EMPTY, 0, 0, 0);
    expect("null-empty", NULL, DUP_EMPTY, 0, 0, 0);

    struct dup_report r;
    if (consecutive_dup_scan(NULL, 3, &r) != DUP_BAD_ARG) {
        printf("FAIL null-nonzero-len: want DUP_BAD_ARG\n");
        failures++;
    }
    if (consecutive_dup_scan((const unsigned char *)"a\n", 2, NULL) !=
        DUP_BAD_ARG) {
        printf("FAIL null-report: want DUP_BAD_ARG\n");
        failures++;
    }

    if (failures != 0) {
        printf("consecutive_dup_line_data06: %d failure(s)\n", failures);
        return 1;
    }
    printf("consecutive_dup_line_data06-ok\n");
    return 0;
}
