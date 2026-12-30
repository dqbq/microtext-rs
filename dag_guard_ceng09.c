/*
 * dag_guard_ceng09.c -- dependency-graph guard (c-eng-09, individual).
 *
 * Distinct from quorum/fencing/waiver/verdict/retry/token-bucket/
 * seq-window guards: this module owns task-dependency structure only.
 *
 * Contract:
 *  - Nodes are caller-asserted ids 0..n-1, n in 1..16.
 *  - dag_add_dep(d, node, prereq) records "node depends on prereq".
 *    Self-dependencies, duplicates, cycle-creating edges, edges into
 *    an already-completed node, and out-of-range ids are rejected
 *    with distinct codes and leave the graph byte-for-byte untouched.
 *  - A node is ready iff it is not done and every prerequisite is done.
 *  - dag_complete rejects an already-done node and a node whose
 *    prerequisites are not all done, again without mutation.
 *
 * Condition 8: DAG cycle checking / topological readiness is standard
 * prior technique, used here only as engineering infrastructure to
 * delimit behaviour. No novelty, model, or AGI claim.
 * Limits: ids and completion are caller-asserted; this proves the
 * graph state machine only, not that any real work happened, and it
 * has no persistence. Synthetic fixtures only.
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define DAG_MAX_NODES 16

typedef enum {
    DAG_OK = 0,
    DAG_ERR_NULL,
    DAG_ERR_RANGE,
    DAG_ERR_SELF,
    DAG_ERR_DUP,
    DAG_ERR_CYCLE,
    DAG_ERR_DONE,
    DAG_ERR_NOT_READY
} DagErr;

typedef struct {
    int n;
    uint32_t deps[DAG_MAX_NODES]; /* deps[i]: bitmask of prerequisites */
    uint32_t done;                /* bitmask of completed nodes */
} Dag;

static int dag_valid(const Dag *d)
{
    return d != NULL && d->n >= 1 && d->n <= DAG_MAX_NODES;
}

static DagErr dag_init(Dag *d, int n)
{
    if (d == NULL) return DAG_ERR_NULL;
    if (n < 1 || n > DAG_MAX_NODES) return DAG_ERR_RANGE;
    memset(d, 0, sizeof(*d));
    d->n = n;
    return DAG_OK;
}

/* Transitive prerequisites of `start` (excluding start itself unless a
 * cycle already existed, which dag_add_dep never permits). */
static uint32_t dag_transitive_deps(const Dag *d, int start)
{
    uint32_t seen = 0;
    uint32_t frontier = d->deps[start];
    while (frontier != 0) {
        uint32_t next = 0;
        for (int i = 0; i < d->n; i++) {
            if ((frontier & (1u << i)) != 0 && (seen & (1u << i)) == 0) {
                seen |= (1u << i);
                next |= d->deps[i];
            }
        }
        frontier = next & ~seen;
    }
    return seen;
}

static DagErr dag_add_dep(Dag *d, int node, int prereq)
{
    if (!dag_valid(d)) return DAG_ERR_NULL;
    if (node < 0 || node >= d->n || prereq < 0 || prereq >= d->n)
        return DAG_ERR_RANGE;
    if (node == prereq) return DAG_ERR_SELF;
    if ((d->done & (1u << node)) != 0) return DAG_ERR_DONE;
    if ((d->deps[node] & (1u << prereq)) != 0) return DAG_ERR_DUP;
    /* New edge node->prereq closes a cycle iff prereq already depends
     * (transitively) on node. */
    if ((dag_transitive_deps(d, prereq) & (1u << node)) != 0)
        return DAG_ERR_CYCLE;
    d->deps[node] |= (1u << prereq);
    return DAG_OK;
}

static int dag_is_ready(const Dag *d, int node)
{
    if (!dag_valid(d) || node < 0 || node >= d->n) return 0;
    if ((d->done & (1u << node)) != 0) return 0;
    return (d->deps[node] & ~d->done) == 0;
}

static uint32_t dag_ready_mask(const Dag *d)
{
    uint32_t mask = 0;
    if (!dag_valid(d)) return 0;
    for (int i = 0; i < d->n; i++)
        if (dag_is_ready(d, i)) mask |= (1u << i);
    return mask;
}

static DagErr dag_complete(Dag *d, int node)
{
    if (!dag_valid(d)) return DAG_ERR_NULL;
    if (node < 0 || node >= d->n) return DAG_ERR_RANGE;
    if ((d->done & (1u << node)) != 0) return DAG_ERR_DONE;
    if ((d->deps[node] & ~d->done) != 0) return DAG_ERR_NOT_READY;
    d->done |= (1u << node);
    return DAG_OK;
}

static int dag_remaining(const Dag *d)
{
    int left = 0;
    if (!dag_valid(d)) return -1;
    for (int i = 0; i < d->n; i++)
        if ((d->done & (1u << i)) == 0) left++;
    return left;
}

/* ---------------- checks ---------------- */

static int checks = 0;
static int failures = 0;

#define CHECK(cond)                                                     \
    do {                                                                \
        checks++;                                                       \
        if (!(cond)) {                                                  \
            failures++;                                                 \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);       \
        }                                                               \
    } while (0)

static void test_init_and_rejections(void)
{
    Dag d;
    Dag before;

    CHECK(dag_init(NULL, 4) == DAG_ERR_NULL);
    memset(&d, 0xA5, sizeof(d));
    before = d;
    CHECK(dag_init(&d, 0) == DAG_ERR_RANGE);
    CHECK(memcmp(&d, &before, sizeof(d)) == 0);
    CHECK(dag_init(&d, DAG_MAX_NODES + 1) == DAG_ERR_RANGE);
    CHECK(memcmp(&d, &before, sizeof(d)) == 0);
    CHECK(dag_init(&d, 1) == DAG_OK);
    CHECK(dag_init(&d, DAG_MAX_NODES) == DAG_OK);
    CHECK(dag_remaining(&d) == DAG_MAX_NODES);

    CHECK(dag_init(&d, 4) == DAG_OK);
    before = d;
    CHECK(dag_add_dep(&d, 0, 0) == DAG_ERR_SELF);
    CHECK(dag_add_dep(&d, -1, 0) == DAG_ERR_RANGE);
    CHECK(dag_add_dep(&d, 0, 4) == DAG_ERR_RANGE);
    CHECK(dag_add_dep(NULL, 0, 1) == DAG_ERR_NULL);
    CHECK(memcmp(&d, &before, sizeof(d)) == 0);

    /* Chain 3 -> 2 -> 1 -> 0 (x -> y means x depends on y). */
    CHECK(dag_add_dep(&d, 1, 0) == DAG_OK);
    CHECK(dag_add_dep(&d, 2, 1) == DAG_OK);
    CHECK(dag_add_dep(&d, 3, 2) == DAG_OK);
    before = d;
    CHECK(dag_add_dep(&d, 1, 0) == DAG_ERR_DUP);
    CHECK(dag_add_dep(&d, 0, 1) == DAG_ERR_CYCLE); /* direct back-edge */
    CHECK(dag_add_dep(&d, 0, 3) == DAG_ERR_CYCLE); /* indirect cycle */
    CHECK(dag_add_dep(&d, 1, 3) == DAG_ERR_CYCLE);
    CHECK(memcmp(&d, &before, sizeof(d)) == 0);

    CHECK(dag_ready_mask(&d) == (1u << 0));
    before = d;
    CHECK(dag_complete(&d, 3) == DAG_ERR_NOT_READY);
    CHECK(dag_complete(&d, 1) == DAG_ERR_NOT_READY);
    CHECK(dag_complete(&d, 4) == DAG_ERR_RANGE);
    CHECK(dag_complete(NULL, 0) == DAG_ERR_NULL);
    CHECK(memcmp(&d, &before, sizeof(d)) == 0);

    CHECK(dag_complete(&d, 0) == DAG_OK);
    CHECK(dag_ready_mask(&d) == (1u << 1));
    before = d;
    CHECK(dag_complete(&d, 0) == DAG_ERR_DONE);
    CHECK(dag_add_dep(&d, 0, 2) == DAG_ERR_DONE); /* done node is frozen */
    CHECK(memcmp(&d, &before, sizeof(d)) == 0);

    CHECK(dag_complete(&d, 1) == DAG_OK);
    CHECK(dag_complete(&d, 2) == DAG_OK);
    CHECK(dag_is_ready(&d, 3) == 1);
    CHECK(dag_complete(&d, 3) == DAG_OK);
    CHECK(dag_remaining(&d) == 0);
    CHECK(dag_ready_mask(&d) == 0);
}

static void test_diamond(void)
{
    Dag d;
    CHECK(dag_init(&d, 4) == DAG_OK);
    /* 3 depends on 1 and 2; both depend on 0. */
    CHECK(dag_add_dep(&d, 1, 0) == DAG_OK);
    CHECK(dag_add_dep(&d, 2, 0) == DAG_OK);
    CHECK(dag_add_dep(&d, 3, 1) == DAG_OK);
    CHECK(dag_add_dep(&d, 3, 2) == DAG_OK);
    CHECK(dag_ready_mask(&d) == (1u << 0));
    CHECK(dag_complete(&d, 0) == DAG_OK);
    CHECK(dag_ready_mask(&d) == ((1u << 1) | (1u << 2)));
    CHECK(dag_complete(&d, 3) == DAG_ERR_NOT_READY);
    CHECK(dag_complete(&d, 2) == DAG_OK);
    CHECK(dag_ready_mask(&d) == (1u << 1));
    CHECK(dag_complete(&d, 3) == DAG_ERR_NOT_READY);
    CHECK(dag_complete(&d, 1) == DAG_OK);
    CHECK(dag_ready_mask(&d) == (1u << 3));
    CHECK(dag_complete(&d, 3) == DAG_OK);
    CHECK(dag_remaining(&d) == 0);
}

/* Independent model: transitive closure by repeated squaring-style
 * relaxation over the accepted edge set, written separately from the
 * frontier walk in dag_transitive_deps. */
static uint32_t model_closure(const uint32_t deps[], int n, int start)
{
    uint32_t reach[DAG_MAX_NODES];
    for (int i = 0; i < n; i++) reach[i] = deps[i];
    for (int iter = 0; iter < n; iter++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if ((reach[i] & (1u << j)) != 0) reach[i] |= deps[j];
    return reach[start];
}

static void test_exhaustive_n4(void)
{
    /* All 2^12 subsets of the 12 non-self directed edges on 4 nodes,
     * inserted in a fixed order. Every insertion verdict is compared
     * against the independent closure model; the final graph must
     * match the model, its ready mask must match, and repeatedly
     * completing a ready node must always make progress (acyclicity
     * witnessed constructively, not merely asserted). */
    int edges[12][2];
    int e = 0;
    for (int node = 0; node < 4; node++)
        for (int prereq = 0; prereq < 4; prereq++)
            if (node != prereq) {
                edges[e][0] = node;
                edges[e][1] = prereq;
                e++;
            }
    CHECK(e == 12);

    for (int subset = 0; subset < (1 << 12); subset++) {
        Dag d;
        uint32_t model_deps[4] = {0, 0, 0, 0};
        CHECK(dag_init(&d, 4) == DAG_OK);
        for (int i = 0; i < 12; i++) {
            if ((subset & (1 << i)) == 0) continue;
            int node = edges[i][0];
            int prereq = edges[i][1];
            int would_cycle =
                (model_closure(model_deps, 4, prereq) & (1u << node)) != 0;
            Dag before = d;
            DagErr err = dag_add_dep(&d, node, prereq);
            if (would_cycle) {
                CHECK(err == DAG_ERR_CYCLE);
                CHECK(memcmp(&d, &before, sizeof(d)) == 0);
            } else {
                CHECK(err == DAG_OK);
                model_deps[node] |= (1u << prereq);
            }
        }
        for (int i = 0; i < 4; i++) CHECK(d.deps[i] == model_deps[i]);

        uint32_t want_ready = 0;
        for (int i = 0; i < 4; i++)
            if (model_deps[i] == 0) want_ready |= (1u << i);
        CHECK(dag_ready_mask(&d) == want_ready);

        while (dag_remaining(&d) > 0) {
            uint32_t ready = dag_ready_mask(&d);
            CHECK(ready != 0); /* an acyclic graph always has a source */
            if (ready == 0) break;
            int pick = 0;
            while ((ready & (1u << pick)) == 0) pick++;
            CHECK(dag_complete(&d, pick) == DAG_OK);
        }
        CHECK(dag_remaining(&d) == 0);
    }
}

int main(void)
{
    test_init_and_rejections();
    test_diamond();
    test_exhaustive_n4();
    if (failures != 0) {
        printf("dag-guard-ceng09: %d/%d checks FAILED\n", failures, checks);
        return 1;
    }
    printf("dag-guard-ceng09: %d/%d checks passed\n", checks, checks);
    printf("dag-guard-ceng09-ok\n");
    return 0;
}
