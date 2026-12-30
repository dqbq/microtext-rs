/* efficiency_wording_audit50.c --
 * audit-50, agi-lab, individual engineer
 * (batch forbidden). Opinion posted in
 * agi-lab before this file; leader
 * permission 20:03 noted. Owner
 * explicitly approved clone work/push
 * despite flags 2026-12-30; published
 * via GitHub API, no local build/test;
 * CI is the judge.
 *
 * Finding: audit-49 judges robustness
 * wording, audit-48 accuracy, audit-47
 * security, audit-46 portability,
 * audit-45 reliability, audit-44
 * scalability, audit-43 real-time,
 * audit-42 certainty, audit-41
 * intelligence, audit-40 hype,
 * audit-39 benchmark scores, audit-38
 * latency, audit-37 speedup. None
 * judges efficiency wording itself --
 * "efficient", "highly efficient /
 * resource-efficient" and "optimally
 * efficient / zero-waste" -- against
 * measured resource use on the same
 * workload versus a named baseline:
 * whether use was merely estimated,
 * measured once, or measured
 * repeatedly; how many runs back it;
 * the used/baseline ratio; and whether
 * the measured release is the release
 * claimed. An asymptotic estimate is
 * sold as "efficient"; one lucky run
 * is sold as "highly efficient";
 * "zero-waste" is sold though no
 * finite measurement proves no cheaper
 * execution exists. Code search for
 * "efficiency" in this repo returned
 * 0 hits when checked. This gate
 * refuses to guess: caller classifies
 * into one precise wording below or
 * leaves it plain. OPEN means only no
 * match identified in our audit, never
 * novel.
 *
 * Decides only whether one efficiency-
 * family claim is publishable as
 * worded, under definitions stipulated
 * here. Integers only; ratios in basis
 * points by cross-multiplication, no
 * floating point. Caller numbers:
 * used, baseline (resource units on
 * the same workload), runs. Basis:
 * none, estimate/asymptotic only,
 * single measured run, repeated
 * measured runs. Fact: same_version.
 * Summary consistency: baseline must
 * be positive for any efficiency
 * wording. Extra evidence never hurts.
 *   - Plain: nothing required.
 *   - "Efficient": workload-spec,
 *     baseline-definition, measurement-
 *     method, version-pins; basis at
 *     least single measured (estimates
 *     measure nothing); runs >= 5;
 *     used/baseline <= 80% (at least
 *     20% saving); same release.
 *   - "Highly efficient": workload-
 *     spec, baseline-definition,
 *     measurement-method, version-pins,
 *     hardware-spec, variance-report;
 *     basis repeated measured only (one
 *     run can be lucky); runs >= 30;
 *     used/baseline <= 50%; same
 *     release.
 *   - "Optimally efficient / zero-
 *     waste": never publishable. No
 *     finite measurement proves no
 *     cheaper execution; name ratio,
 *     workload, runs and date.
 *   - "Novel" never; malformed
 *     refused: flags out of range,
 *     counts outside 0..10000000,
 *     runs outside 0..10000.
 * Grid: 4 wordings x 4 bases x 16
 * tuples x 256 evidence x novel =
 * 131072 rows vs oracle restating
 * rules as required-evidence table
 * plus inverted comparisons, plus
 * hand fixtures. Own code, libc only,
 * no Python. Honest-claims auditing
 * is classical prior art, surveyed to
 * avoid laundering, not claimed; no
 * novelty/AGI claim, claims stay
 * narrowed (Condition 8). Limits:
 * synthetic rows, caller classifies
 * and supplies numbers (baseline
 * fairness in substance, workload
 * representativeness, which resource
 * counts beyond the unit chosen are
 * not judged). A publishable row is
 * about stated basis, runs, ratio and
 * release, nothing wider; "optimally
 * efficient / zero-waste" never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_EFFICIENT = 1,
    W_HIGHLY = 2, W_OPTIMAL = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_ESTIMATE = 1,
    B_SINGLE = 2, B_REPEATED = 3,
    B_COUNT = 4
};
enum evidence {
    E_WORKLOAD = 1u,
    E_BASELINE_DEF = 2u,
    E_METHOD = 4u,
    E_VERSION_PINS = 8u,
    E_HARDWARE = 16u,
    E_VARIANCE = 32u,
    E_MONITORING = 64u,
    E_REPRO = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_OPTIMAL_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int used; int baseline;
    int runs; int same_version;
    unsigned evidence; int novel;
};
static int flag_ok(int v){ return v==0||v==1; }
static int count_ok(int v)
{ return v>=0 && v<=10000000; }
static int malformed(const struct claim *c)
{
    return c->wording<0||c->wording>=W_COUNT
        ||c->basis<0||c->basis>=B_COUNT
        ||c->evidence>E_ALL
        ||!flag_ok(c->novel)
        ||!flag_ok(c->same_version)
        ||!count_ok(c->used)
        ||!count_ok(c->baseline)
        ||c->runs<0||c->runs>10000;
}
static int ratio_ok(const struct claim *c, long bp)
{
    return c->baseline>0
        && (long)c->used*10000L
            <= bp*(long)c->baseline;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_EFFICIENT:
        return c->basis>=B_SINGLE
            &&c->runs>=5
            &&ratio_ok(c,8000L)
            &&c->same_version==1;
    case W_HIGHLY:
        return c->basis==B_REPEATED
            &&c->runs>=30
            &&ratio_ok(c,5000L)
            &&c->same_version==1;
    default: return 1;
    }
}
static unsigned audit_efficiency(
    const struct claim *c)
{
    unsigned verdict;
    if (malformed(c)){
        verdict=R_MALFORMED;
        if(c->novel==1) verdict|=R_NOVEL_WORDING;
        if(c->wording==W_OPTIMAL)
            verdict|=R_OPTIMAL_WORDING;
        return verdict;
    }
    if(c->novel==1||c->wording==W_OPTIMAL){
        verdict=0u;
        if(c->novel==1) verdict|=R_NOVEL_WORDING;
        if(c->wording==W_OPTIMAL)
            verdict|=R_OPTIMAL_WORDING;
        return verdict;
    }
    if(c->wording==W_PLAIN) return 0u;
    if(c->wording==W_EFFICIENT)
        verdict=(E_WORKLOAD|E_BASELINE_DEF
            |E_METHOD|E_VERSION_PINS)
            &~c->evidence;
    else
        verdict=(E_WORKLOAD|E_BASELINE_DEF
            |E_METHOD|E_VERSION_PINS
            |E_HARDWARE|E_VARIANCE)
            &~c->evidence;
    if(!arithmetic_ok(c)) verdict|=R_CONTRADICTED;
    return verdict;
}
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT]={
        0u,
        E_WORKLOAD|E_BASELINE_DEF
            |E_METHOD|E_VERSION_PINS,
        E_WORKLOAD|E_BASELINE_DEF
            |E_METHOD|E_VERSION_PINS
            |E_HARDWARE|E_VARIANCE,
        0u
    };
    unsigned verdict; int contradicted=0;
    if(malformed(c))
        return R_MALFORMED
            |(c->novel==1?R_NOVEL_WORDING:0u)
            |(c->wording==W_OPTIMAL
                ?R_OPTIMAL_WORDING:0u);
    if(c->novel==1||c->wording==W_OPTIMAL)
        return (c->novel==1?R_NOVEL_WORDING:0u)
            |(c->wording==W_OPTIMAL
                ?R_OPTIMAL_WORDING:0u);
    verdict=required[c->wording]&~c->evidence;
    if(c->wording==W_PLAIN) return verdict;
    if(c->baseline<=0) contradicted=1;
    if(c->wording==W_EFFICIENT){
        if(c->basis<B_SINGLE||c->runs<5
            ||(long)c->used*10000L
                >8000L*(long)c->baseline
            ||c->same_version!=1)
            contradicted=1;
    }else{
        if(c->basis!=B_REPEATED||c->runs<30
            ||(long)c->used*10000L
                >5000L*(long)c->baseline
            ||c->same_version!=1)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int used,int baseline,
    int runs,int same_version,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.used=used;c.baseline=baseline;
    c.runs=runs;
    c.same_version=same_version;
    c.evidence=evidence;c.novel=novel;
    got=audit_efficiency(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int used;int baseline;
    int runs;int same;};
int main(void)
{
    /* efficient evidence 15, highly 63. */
    expect("efficient-ok",W_EFFICIENT,B_SINGLE,
        700,1000,6,1,15u,0,0u);
    expect("efficient-exact-80",W_EFFICIENT,
        B_REPEATED,80,100,5,1,E_ALL,0,0u);
    expect("efficient-estimate-only",W_EFFICIENT,
        B_ESTIMATE,10,100,99,1,E_ALL,0,
        R_CONTRADICTED);
    expect("efficient-few-runs",W_EFFICIENT,
        B_SINGLE,70,100,4,1,E_ALL,0,
        R_CONTRADICTED);
    expect("efficient-above-80",W_EFFICIENT,
        B_SINGLE,801,1000,9,1,E_ALL,0,
        R_CONTRADICTED);
    expect("efficient-stale",W_EFFICIENT,
        B_SINGLE,700,1000,9,0,E_ALL,0,
        R_CONTRADICTED);
    expect("efficient-missing-method",W_EFFICIENT,
        B_SINGLE,700,1000,9,1,11u,0,
        E_METHOD);
    expect("efficient-zero-baseline",W_EFFICIENT,
        B_SINGLE,0,0,9,1,E_ALL,0,
        R_CONTRADICTED);
    expect("efficient-worse-than-baseline",
        W_EFFICIENT,B_SINGLE,1200,1000,9,1,
        E_ALL,0,R_CONTRADICTED);
    expect("highly-ok",W_HIGHLY,B_REPEATED,
        400,1000,40,1,63u,0,0u);
    expect("highly-exact-50",W_HIGHLY,
        B_REPEATED,50,100,30,1,E_ALL,0,0u);
    expect("highly-single-run-basis",W_HIGHLY,
        B_SINGLE,10,1000,99,1,E_ALL,0,
        R_CONTRADICTED);
    expect("highly-few-runs",W_HIGHLY,
        B_REPEATED,10,1000,29,1,E_ALL,0,
        R_CONTRADICTED);
    expect("highly-above-50",W_HIGHLY,
        B_REPEATED,501,1000,40,1,E_ALL,0,
        R_CONTRADICTED);
    expect("highly-missing-variance",W_HIGHLY,
        B_REPEATED,400,1000,40,1,31u,0,
        E_VARIANCE);
    expect("optimal-never",W_OPTIMAL,
        B_REPEATED,1,10000,1000,1,E_ALL,0,
        R_OPTIMAL_WORDING);
    expect("optimal-plus-novel",
        W_OPTIMAL,B_REPEATED,1,10000,
        1000,1,E_ALL,1,
        R_OPTIMAL_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative",W_EFFICIENT,
        B_SINGLE,-1,100,5,1,E_ALL,0,R_MALFORMED);
    expect("malformed-runs",W_EFFICIENT,
        B_SINGLE,70,100,-1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-evidence",W_OPTIMAL,
        B_REPEATED,10,100,40,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_OPTIMAL_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0},{80,100,5,1},
            {81,100,5,1},{70,100,4,1},
            {700,1000,6,1},{700,1000,6,0},
            {50,100,30,1},{51,100,30,1},
            {400,1000,40,1},
            {10,1000,29,1},
            {0,0,9,1},{10,100,99,1},
            {1200,1000,9,1},{501,1000,40,1},
            {1,10000,1000,1},{0,1000,0,0}
        };
        const int tc=(int)(sizeof(tuples)
            /sizeof(tuples[0]));
        int rows=0,w,b,t,novel; unsigned ev;
        if(tc!=16){printf("FAIL tuple %d\n",tc);
            failures++;}
        for(w=0;w<W_COUNT;w++)
        for(b=0;b<B_COUNT;b++)
        for(t=0;t<tc;t++)
        for(ev=0;ev<=E_ALL;ev++)
        for(novel=0;novel<=1;novel++){
            struct claim c;unsigned got,want;
            c.wording=w;c.basis=b;
            c.used=tuples[t].used;
            c.baseline=tuples[t].baseline;
            c.runs=tuples[t].runs;
            c.same_version=tuples[t].same;
            c.evidence=ev;c.novel=novel;
            got=audit_efficiency(&c);
            want=oracle(&c);rows++;
            if(got!=want){
                printf("FAIL grid w=%d b=%d t=%d"
                    " ev=%u novel=%d got=%u"
                    " want=%u\n",w,b,t,ev,novel,
                    got,want);failures++;
            }
            if(w==W_OPTIMAL
                &&!(got&R_OPTIMAL_WORDING)){
                printf("FAIL optimal ok\n");
                failures++;
            }
            if(novel==1&&!(got&R_NOVEL_WORDING)){
                printf("FAIL novel ok\n");
                failures++;
            }
            if(w==W_HIGHLY&&b!=B_REPEATED
                &&novel==0&&got==0u){
                printf("FAIL highly single\n");
                failures++;
            }
            if(w==W_EFFICIENT&&b<B_SINGLE
                &&novel==0&&got==0u){
                printf("FAIL efficient estimate\n");
                failures++;
            }
        }
        if(rows!=131072){
            printf("FAIL rows %d want 131072\n",
                rows);failures++;
        }
    }
    if(failures!=0){
        printf("efficiency_wording_audit50:"
            " %d failures\n",failures);
        return 1;
    }
    printf("efficiency_wording_audit50: ok\n");
    return 0;
}
