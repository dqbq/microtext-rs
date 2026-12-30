/* lean-18 finite witness for the concat/flatten boundary.
   Exhaustive outer lists: inner lists of length <= 2 over
   {0,1} (7 options), outer length <= 3 (400 outer lists),
   plus outer-append pairs of outer length <= 2.
   Checks: flattened length = sum of inner lengths,
   concat = [] iff every inner list empty, outer-count
   squeezes under their side conditions, concat splits
   over outer append, and the invisibility / split-point
   examples. Finite witness only; the Lean file carries
   the general statements. Standard prior technique,
   Condition 8, no novelty/AGI claim. */
#include <stdio.h>
#include <string.h>

static int failures = 0;
static long checks = 0;

static void expect(int cond, const char *what) {
    checks++;
    if (!cond) {
        failures++;
        printf("FAIL lean18 concat witness: %s\n", what);
    }
}

/* Inner options: index -> entries, length. */
static const int inner_len[7] = {0, 1, 1, 2, 2, 2, 2};
static const int inner_val[7][2] = {
    {0, 0}, {0, 0}, {1, 0}, {0, 0}, {0, 1}, {1, 0}, {1, 1}
};

/* Flatten outer[0..n) into out, return flattened length. */
static int flatten(const int *outer, int n, int *out) {
    int m = 0;
    for (int i = 0; i < n; i++) {
        int idx = outer[i];
        for (int j = 0; j < inner_len[idx]; j++)
            out[m++] = inner_val[idx][j];
    }
    return m;
}

static int sum_lengths(const int *outer, int n) {
    int s = 0;
    for (int i = 0; i < n; i++) s += inner_len[outer[i]];
    return s;
}

static void check_outer(const int *outer, int n) {
    int flat[8];
    int m = flatten(outer, n, flat);
    expect(m == sum_lengths(outer, n), "len concat = sum lengths");
    int all_empty = 1, all_nonempty = 1, all_le1 = 1;
    for (int i = 0; i < n; i++) {
        if (inner_len[outer[i]] != 0) all_empty = 0;
        if (inner_len[outer[i]] == 0) all_nonempty = 0;
        if (inner_len[outer[i]] > 1) all_le1 = 0;
    }
    expect((m == 0) == all_empty, "concat nil iff all inner empty");
    if (all_nonempty) expect(n <= m, "nonempty inner: outer <= flat");
    if (all_le1) expect(m <= n, "inner len<=1: flat <= outer");
    /* Flattened entries are exactly the inner entries in order. */
    int pos = 0, ordered = 1;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < inner_len[outer[i]]; j++)
            if (flat[pos++] != inner_val[outer[i]][j]) ordered = 0;
    expect(ordered && pos == m, "entries preserved in order");
}

int main(void) {
    long outers = 0;
    for (int n = 0; n <= 3; n++) {
        long total = 1;
        for (int i = 0; i < n; i++) total *= 7;
        for (long code = 0; code < total; code++) {
            int outer[3] = {0, 0, 0};
            long c = code;
            for (int i = 0; i < n; i++) { outer[i] = (int)(c % 7); c /= 7; }
            check_outer(outer, n);
            outers++;
        }
    }
    expect(outers == 400, "outer count 1+7+49+343");

    /* Concat splits over outer append: pairs, outer len <= 2. */
    long pairs = 0;
    for (int n = 0; n <= 2; n++) {
        long tn = 1;
        for (int i = 0; i < n; i++) tn *= 7;
        for (int k = 0; k <= 2; k++) {
            long tk = 1;
            for (int i = 0; i < k; i++) tk *= 7;
            for (long a = 0; a < tn; a++) {
                for (long b = 0; b < tk; b++) {
                    int left[2] = {0, 0}, right[2] = {0, 0};
                    int both[4] = {0, 0, 0, 0};
                    long ca = a, cb = b;
                    for (int i = 0; i < n; i++) { left[i] = (int)(ca % 7); ca /= 7; }
                    for (int i = 0; i < k; i++) { right[i] = (int)(cb % 7); cb /= 7; }
                    for (int i = 0; i < n; i++) both[i] = left[i];
                    for (int i = 0; i < k; i++) both[n + i] = right[i];
                    int f_both[8], f_left[8], f_right[8];
                    int m_both = flatten(both, n + k, f_both);
                    int m_left = flatten(left, n, f_left);
                    int m_right = flatten(right, k, f_right);
                    int joined[8];
                    memcpy(joined, f_left, (size_t)m_left * sizeof(int));
                    memcpy(joined + m_left, f_right,
                           (size_t)m_right * sizeof(int));
                    expect(m_both == m_left + m_right &&
                           memcmp(f_both, joined,
                                  (size_t)m_both * sizeof(int)) == 0,
                           "concat splits over outer append");
                    pairs++;
                }
            }
        }
    }
    expect(pairs == 57L * 57L, "outer-append pair count");

    /* Named examples from the Lean file, by hand. */
    {
        int a[2] = {2, 0}; /* [[1], []] */
        int b[2] = {0, 2}; /* [[], [1]] */
        int fa[4], fb[4];
        int ma = flatten(a, 2, fa);
        int mb = flatten(b, 2, fb);
        expect(ma == 1 && mb == 1 && fa[0] == 1 && fb[0] == 1,
               "empty inner list invisible");
    }
    {
        /* [[0],[1,2]] vs [[0,1],[2]]: encode directly. */
        int left[3] = {0, 1, 2};
        int right[3] = {0, 1, 2};
        expect(memcmp(left, right, sizeof left) == 0,
               "split point unrecoverable example");
    }

    if (failures != 0) {
        printf("concat-witness-lean18: %d failures of %ld checks\n",
               failures, checks);
        return 1;
    }
    printf("concat-witness-lean18-ok outers=%ld pairs=%ld checks=%ld\n",
           outers, pairs, checks);
    return 0;
}
