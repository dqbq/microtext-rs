/* zip_witness_lean17.c -- lean-17, agi-lab.
 * Opinion #1476, leader permission #1465, owner approved
 * whole team / everyone pushes and clone/push despite
 * flags 2026-12-30. Peers audit-18 #1483 and data-12
 * #1486 confirmed no overlap.
 *
 * Finite witness for lean/Lean17ZipBoundary.lean:
 * exhaustive over all pairs of arrays of length <= 4
 * over {0,1,2} -- zipping pairs entries position by
 * position, the zipped length is exactly the shorter
 * input length, left length is preserved iff the right
 * array is at least as long (and symmetrically), and
 * zipping an array with itself preserves length.
 * Named witnesses: [0,1] and [0,2] both zip with [10]
 * to [(0,10)] (truncation collapse), equal-length
 * [0,1]/[10,20] keep every position, and empty left
 * side gives empty zip for both [1] and [2].
 *
 * Limits: finite checks only. This program proves no
 * infinite claim; the truncation law, preservation
 * iffs, collapse and empty-input facts for all lists
 * are the Lean theorems. Pairing / zip is a standard
 * prior technique under Condition 8; no novelty/AGI
 * claim. Own code from scratch, libc only, no Python.
 * No local build; CI is the judge.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    unsigned fst;
    unsigned snd;
} pair_t;

/* Own zip over xs[0..nx) and ys[0..ny): pair entries
 * position by position, stop when either side runs
 * out. Writes at most min(nx, ny) pairs into out and
 * returns that count -- the C mirror of lean17Zip. */
static unsigned zip_pairs(const unsigned *xs, unsigned nx,
                          const unsigned *ys, unsigned ny,
                          pair_t *out)
{
    unsigned i = 0u;
    while (i < nx && i < ny) {
        out[i].fst = xs[i];
        out[i].snd = ys[i];
        i++;
    }
    return i;
}

static unsigned min_u(unsigned a, unsigned b)
{
    return a < b ? a : b;
}

static void fail(const char *what)
{
    fprintf(stderr, "zip-witness-lean17 FAIL: %s\n", what);
    exit(1);
}

/* Decode code in base 3 into xs[0..len). */
static void decode(unsigned code, unsigned *xs, unsigned len)
{
    unsigned i;
    for (i = 0u; i < len; i++) {
        xs[i] = code % 3u;
        code /= 3u;
    }
}

static unsigned pow3(unsigned len)
{
    unsigned i, total = 1u;
    for (i = 0u; i < len; i++)
        total *= 3u;
    return total;
}

int main(void)
{
    unsigned xs[4], ys[4];
    pair_t out[4];
    unsigned nx, ny, cx, cy, i, n;
    unsigned checked = 0u;

    /* Exhaustive: every pair of arrays, length <= 4
     * over {0,1,2} on each side. */
    for (nx = 0u; nx <= 4u; nx++) {
        for (ny = 0u; ny <= 4u; ny++) {
            for (cx = 0u; cx < pow3(nx); cx++) {
                decode(cx, xs, nx);
                for (cy = 0u; cy < pow3(ny); cy++) {
                    decode(cy, ys, ny);
                    n = zip_pairs(xs, nx, ys, ny, out);
                    /* Truncation law. */
                    if (n != min_u(nx, ny))
                        fail("zipped length is not min");
                    /* Entries paired in order. */
                    for (i = 0u; i < n; i++) {
                        if (out[i].fst != xs[i] ||
                            out[i].snd != ys[i])
                            fail("pair entry mismatch");
                    }
                    /* Preservation iffs, both sides. */
                    if ((n == nx) != (nx <= ny))
                        fail("left preservation iff");
                    if ((n == ny) != (ny <= nx))
                        fail("right preservation iff");
                    /* Self-zip preserves length. */
                    if (zip_pairs(xs, nx, xs, nx, out) != nx)
                        fail("self-zip length");
                    checked++;
                }
            }
        }
    }

    /* Named witnesses. */
    {
        static const unsigned a01[] = {0u, 1u};
        static const unsigned a02[] = {0u, 2u};
        static const unsigned a10[] = {10u};
        static const unsigned a1020[] = {10u, 20u};
        static const unsigned a1[] = {1u};
        static const unsigned a2[] = {2u};
        pair_t p[2], q[2];

        /* Truncation collapse: the dropped tail entry
         * (1 vs 2) is unrecoverable. */
        if (zip_pairs(a01, 2u, a10, 1u, p) != 1u ||
            zip_pairs(a02, 2u, a10, 1u, q) != 1u ||
            p[0].fst != 0u || p[0].snd != 10u ||
            q[0].fst != p[0].fst || q[0].snd != p[0].snd)
            fail("truncation collapse witnesses");
        /* Equal length keeps every position. */
        if (zip_pairs(a01, 2u, a1020, 2u, p) != 2u ||
            p[0].fst != 0u || p[0].snd != 10u ||
            p[1].fst != 1u || p[1].snd != 20u)
            fail("equal-length keeps all");
        /* Empty side certifies nothing about the
         * other side. */
        if (zip_pairs(a1, 0u, a1, 1u, p) != 0u ||
            zip_pairs(a1, 0u, a2, 1u, q) != 0u ||
            zip_pairs(a1, 1u, a1, 0u, p) != 0u ||
            zip_pairs(a2, 1u, a1, 0u, q) != 0u)
            fail("empty side witnesses");
    }

    printf("zip-witness-lean17-ok pairs=%u\n", checked);
    return 0;
}
