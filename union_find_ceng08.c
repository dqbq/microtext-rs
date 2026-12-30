/* union_find_ceng08.c -- bounded disjoint-set union (c-eng-08).
 *
 * Leader permission #1325, opinion #1329 in agi-lab, owner #328.
 *
 * Why: grouping items by successive "these belong together" links
 * needs exact answers for same-group and group-count queries, with
 * refusals -- not silent corruption -- for out-of-range indices.
 * A redundant union (already same group) is reported as false and
 * changes nothing, so callers can tell a real merge from a repeat.
 *
 * Invariants: 1 <= n <= UF_MAX, 1 <= components <= n, every
 * parent[i] < n for i < n, sz[root] is the group size at a root.
 * Union is by size; find compresses the path iteratively and is
 * step-bounded, so even a hand-corrupted parent cycle is refused
 * instead of looping forever.
 *
 * Hand-written C11, no dependencies.  Disjoint-set union is a
 * standard, prior technique: no novelty claim (Condition 8), no
 * AGI claim, and owner impersonation is not solved by this.
 * CI is the judge; no local build was run.
 */
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#define UF_MAX 64u

typedef struct {
    size_t parent[UF_MAX];
    size_t sz[UF_MAX];
    size_t n;
    size_t components;
} UnionFind;

static bool uf_valid(const UnionFind *u)
{
    if (u == NULL || u->n < 1u || u->n > UF_MAX
        || u->components < 1u || u->components > u->n) {
        return false;
    }
    for (size_t i = 0u; i < u->n; i++) {
        if (u->parent[i] >= u->n || u->sz[i] < 1u) {
            return false;
        }
    }
    return true;
}

static bool uf_init(UnionFind *u, size_t n)
{
    if (u == NULL || n < 1u || n > UF_MAX) {
        return false;
    }
    u->n = n;
    u->components = n;
    for (size_t i = 0u; i < UF_MAX; i++) {
        u->parent[i] = i;
        u->sz[i] = 1u;
    }
    return true;
}

/* Root of idx, compressing the path.  False (out untouched) on any
 * invalid input or a corrupted cycle (path longer than n). */
static bool uf_find(UnionFind *u, size_t idx, size_t *out)
{
    if (!uf_valid(u) || out == NULL || idx >= u->n) {
        return false;
    }
    size_t root = idx;
    size_t steps = 0u;
    while (u->parent[root] != root) {
        root = u->parent[root];
        steps++;
        if (steps > u->n) {
            return false;
        }
    }
    size_t cur = idx;
    while (u->parent[cur] != root) {
        size_t next = u->parent[cur];
        u->parent[cur] = root;
        cur = next;
    }
    *out = root;
    return true;
}

/* True only for a real merge; false for invalid input or when the
 * two are already in one group (state then unchanged in count). */
static bool uf_union(UnionFind *u, size_t a, size_t b)
{
    size_t ra = 0u;
    size_t rb = 0u;
    if (!uf_find(u, a, &ra) || !uf_find(u, b, &rb) || ra == rb) {
        return false;
    }
    if (u->sz[ra] < u->sz[rb]) {
        size_t tmp = ra;
        ra = rb;
        rb = tmp;
    }
    u->parent[rb] = ra;
    u->sz[ra] += u->sz[rb];
    u->components--;
    return true;
}

static bool uf_same(UnionFind *u, size_t a, size_t b, bool *out)
{
    size_t ra = 0u;
    size_t rb = 0u;
    if (out == NULL || !uf_find(u, a, &ra) || !uf_find(u, b, &rb)) {
        return false;
    }
    *out = (ra == rb);
    return true;
}

static bool uf_group_size(UnionFind *u, size_t idx, size_t *out)
{
    size_t root = 0u;
    if (out == NULL || !uf_find(u, idx, &root)) {
        return false;
    }
    *out = u->sz[root];
    return true;
}

static bool uf_reset(UnionFind *u)
{
    if (!uf_valid(u)) {
        return false;
    }
    return uf_init(u, u->n);
}

static int failures = 0;

static void expect(bool cond, const char *what)
{
    if (!cond) {
        failures++;
        printf("FAIL: %s\n", what);
    }
}

int main(void)
{
    UnionFind u;
    size_t out = 777u;
    bool same = false;

    /* Init refusals leave a usable structure untouched. */
    expect(uf_init(&u, 5u), "init n=5");
    expect(!uf_init(&u, 0u), "init n=0 refused");
    expect(!uf_init(&u, UF_MAX + 1u), "init over max refused");
    expect(!uf_init(NULL, 5u), "init NULL refused");
    expect(u.n == 5u && u.components == 5u, "failed init untouched");

    /* Singleton groups: same only with itself. */
    expect(uf_same(&u, 2u, 2u, &same) && same, "self same");
    expect(uf_same(&u, 2u, 3u, &same) && !same, "distinct not same");
    expect(uf_group_size(&u, 2u, &out) && out == 1u, "singleton size");

    /* Invalid indices refused, out untouched. */
    out = 777u;
    expect(!uf_find(&u, 5u, &out) && out == 777u, "find n refused");
    expect(!uf_find(&u, (size_t)-1, &out) && out == 777u,
           "find huge refused");
    expect(!uf_find(NULL, 0u, &out) && out == 777u, "find NULL refused");
    expect(!uf_find(&u, 0u, NULL), "find NULL out refused");
    expect(!uf_union(&u, 0u, 5u) && u.components == 5u,
           "union invalid refused, count kept");
    expect(!uf_same(&u, 0u, 99u, &same), "same invalid refused");
    expect(!uf_group_size(&u, 99u, &out) && out == 777u,
           "size invalid refused");

    /* Merges: transitivity, redundant union is a no-op false. */
    expect(uf_union(&u, 0u, 1u) && u.components == 4u, "union 0-1");
    expect(uf_union(&u, 1u, 2u) && u.components == 3u, "union 1-2");
    expect(uf_same(&u, 0u, 2u, &same) && same, "transitive same");
    expect(!uf_union(&u, 0u, 2u) && u.components == 3u,
           "redundant union false, count kept");
    expect(!uf_union(&u, 1u, 1u) && u.components == 3u,
           "self union false");
    expect(uf_group_size(&u, 2u, &out) && out == 3u, "group size 3");
    expect(uf_union(&u, 3u, 4u) && u.components == 2u, "union 3-4");
    expect(uf_union(&u, 4u, 0u) && u.components == 1u, "union all");
    expect(uf_group_size(&u, 4u, &out) && out == 5u, "group size 5");

    /* Reset returns to singletons, keeps n. */
    expect(uf_reset(&u) && u.n == 5u && u.components == 5u, "reset");
    expect(uf_same(&u, 0u, 1u, &same) && !same, "reset separates");
    expect(!uf_reset(NULL), "reset NULL refused");

    /* Corrupted cycle is refused, never an infinite loop. */
    expect(uf_init(&u, 3u), "init n=3 for corruption");
    u.parent[0] = 1u;
    u.parent[1] = 0u;
    out = 777u;
    expect(!uf_find(&u, 0u, &out) && out == 777u, "cycle refused");
    u.parent[0] = 9u;
    expect(!uf_find(&u, 0u, &out) && out == 777u,
           "parent out of range refused");

    /* n=1 edge and max-size chain. */
    expect(uf_init(&u, 1u) && u.components == 1u, "init n=1");
    expect(!uf_union(&u, 0u, 0u), "n=1 self union false");
    expect(uf_init(&u, UF_MAX), "init max");
    bool chained = true;
    for (size_t i = 0u; i + 1u < UF_MAX; i++) {
        chained = chained && uf_union(&u, i, i + 1u);
    }
    expect(chained && u.components == 1u, "max chain one group");
    expect(uf_group_size(&u, UF_MAX - 1u, &out) && out == UF_MAX,
           "max group size");

    /* Exhaustive: every subset of the 6 edges on 4 nodes, checked
     * against brute-force connectivity (Floyd-style closure). */
    static const size_t edges[6][2] = {
        {0u, 1u}, {0u, 2u}, {0u, 3u}, {1u, 2u}, {1u, 3u}, {2u, 3u}
    };
    for (unsigned mask = 0u; mask < 64u; mask++) {
        bool reach[4][4];
        for (size_t i = 0u; i < 4u; i++) {
            for (size_t j = 0u; j < 4u; j++) {
                reach[i][j] = (i == j);
            }
        }
        expect(uf_init(&u, 4u), "exhaustive init");
        for (unsigned e = 0u; e < 6u; e++) {
            if (mask & (1u << e)) {
                size_t a = edges[e][0];
                size_t b = edges[e][1];
                reach[a][b] = true;
                reach[b][a] = true;
                (void)uf_union(&u, a, b);
            }
        }
        for (size_t k = 0u; k < 4u; k++) {
            for (size_t i = 0u; i < 4u; i++) {
                for (size_t j = 0u; j < 4u; j++) {
                    reach[i][j] = reach[i][j]
                        || (reach[i][k] && reach[k][j]);
                }
            }
        }
        size_t brute_components = 0u;
        for (size_t i = 0u; i < 4u; i++) {
            bool seen_before = false;
            for (size_t j = 0u; j < i; j++) {
                seen_before = seen_before || reach[i][j];
            }
            if (!seen_before) {
                brute_components++;
            }
            size_t brute_size = 0u;
            for (size_t j = 0u; j < 4u; j++) {
                if (reach[i][j]) {
                    brute_size++;
                }
                bool s = false;
                expect(uf_same(&u, i, j, &s) && s == reach[i][j],
                       "exhaustive same matches brute force");
            }
            expect(uf_group_size(&u, i, &out) && out == brute_size,
                   "exhaustive group size matches brute force");
        }
        expect(u.components == brute_components,
               "exhaustive component count matches brute force");
    }

    if (failures != 0) {
        printf("union-find-ceng08: %d failure(s)\n", failures);
        return 1;
    }
    printf("union-find-ceng08-ok\n");
    return 0;
}
