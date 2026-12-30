/* accuracy_wording_audit48.c --
 * audit-48, agi-lab (retry, API-only).
 * Retry note posted in agi-lab before
 * this file. Owner explicitly approved
 * clone work/push despite flags
 * 2026-12-30; published via GitHub API
 * contents route, no clone, no local
 * build/test; CI is the judge.
 *
 * Finding: audit-47 judges security
 * wording, audit-46 portability,
 * audit-45 reliability, audit-44
 * scalability, audit-43 real-time,
 * audit-42 certainty, audit-41
 * intelligence, audit-40 hype,
 * audit-39 benchmark scores, audit-38
 * latency. None judges accuracy
 * wording itself -- "accurate",
 * "highly accurate / precision-grade"
 * and "error-free / infallible" --
 * against the measured correct/total
 * rate, the sample size behind it,
 * whether the evaluation was anecdotal,
 * internal, or independent held-out,
 * and whether the evaluated release is
 * the release claimed. A demo anecdote
 * is sold as "accurate"; 99/100 on a
 * cherry-picked internal set is sold
 * as "highly accurate"; "error-free"
 * is sold though no finite sample
 * proves the next input. No accuracy
 * file exists at main when checked.
 * This gate refuses to guess: caller
 * classifies into one precise wording
 * below or leaves it plain. OPEN means
 * only no match identified in our
 * audit, never novel.
 *
 * Decides only whether one accuracy-
 * family claim is publishable as
 * worded, under definitions stipulated
 * here. Integers only; rates in basis
 * points by cross-multiplication, no
 * floating point. Caller numbers:
 * correct, total (evaluated items).
 * Basis: none, anecdotal/demo only,
 * internal evaluation, independent
 * held-out evaluation. Fact:
 * same_version. Summary consistency:
 * correct cannot exceed total.
 * Extra evidence never hurts.
 *   - Plain: nothing required.
 *   - "Accurate": method, dataset,
 *     limitations, version-pins;
 *     basis at least internal; total
 *     >= 100; correct/total >= 90%;
 *     same release.
 *   - "Highly accurate": method,
 *     dataset, limitations, version-
 *     pins, error-analysis, confidence-
 *     interval; basis independent
 *     held-out only (internal sets can
 *     be tuned to); total >= 1000;
 *     rate >= 99%; same release.
 *   - "Error-free / infallible":
 *     never publishable. No finite
 *     sample proves the next input;
 *     name rate, sample and date.
 *   - "Novel" never; malformed
 *     refused: flags out of range,
 *     counts outside 0..10000000.
 * Grid: 4 wordings x 4 bases x 16
 * tuples x 256 evidence x novel =
 * 131072 rows vs oracle restating
 * rules as required-evidence table
 * plus inverted comparisons, plus
 * hand fixtures. Own code, libc only,
 * no Python. Honest-claims auditing
 * is classical prior art, surveyed to
 * avoid laundering, not claimed; no
 * novelty/AGI claim. Limits: synthetic
 * rows, caller classifies and supplies
 * numbers (dataset representativeness,
 * label quality, leakage beyond the
 * basis class are not judged). A
 * publishable row is about stated
 * basis, sample, release and rate,
 * nothing wider; "error-free" never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_ACCURATE = 1,
    W_HIGHLY = 2, W_ERRORFREE = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_ANECDOTAL = 1,
    B_INTERNAL = 2, B_HELDOUT = 3,
    B_COUNT = 4
};
enum evidence {
    E_METHOD = 1u, E_DATASET = 2u,
    E_LIMITATIONS = 4u,
    E_VERSION_PINS = 8u,
    E_ERROR_ANALYSIS = 16u,
    E_BASELINE = 32u,
    E_CONF_INTERVAL = 64u,
    E_REPRO = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_ERRORFREE_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int correct; int total;
    int same_version;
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
        ||!count_ok(c->correct)
        ||!count_ok(c->total);
}
static int rate_ok(const struct claim *c, long bp)
{
    return (long)c->correct*10000L
        >= bp*(long)c->total;
}
static int arithmetic_ok(const struct claim *c)
{
    if (c->correct>c->total) return 0;
    switch(c->wording){
    case W_ACCURATE:
        return c->basis>=B_INTERNAL
            &&c->total>=100
            &&rate_ok(c,9000L)
            &&c->same_version==1;
    case W_HIGHLY:
        return c->basis==B_HELDOUT
            &&c->total>=1000
            &&rate_ok(c,9900L)
            &&c->same_version==1;
    default: return 1;
    }
}
static unsigned audit_accuracy(const struct claim *c)
{
    unsigned verdict;
    if (malformed(c)){
        verdict=R_MALFORMED;
        if(c->novel==1) verdict|=R_NOVEL_WORDING;
        if(c->wording==W_ERRORFREE)
            verdict|=R_ERRORFREE_WORDING;
        return verdict;
    }
    if(c->novel==1||c->wording==W_ERRORFREE){
        verdict=0u;
        if(c->novel==1) verdict|=R_NOVEL_WORDING;
        if(c->wording==W_ERRORFREE)
            verdict|=R_ERRORFREE_WORDING;
        return verdict;
    }
    if(c->wording==W_PLAIN) return 0u;
    if(c->wording==W_ACCURATE)
        verdict=(E_METHOD|E_DATASET
            |E_LIMITATIONS|E_VERSION_PINS)
            &~c->evidence;
    else
        verdict=(E_METHOD|E_DATASET
            |E_LIMITATIONS|E_VERSION_PINS
            |E_ERROR_ANALYSIS|E_CONF_INTERVAL)
            &~c->evidence;
    if(!arithmetic_ok(c)) verdict|=R_CONTRADICTED;
    return verdict;
}
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT]={
        0u,
        E_METHOD|E_DATASET|E_LIMITATIONS
            |E_VERSION_PINS,
        E_METHOD|E_DATASET|E_LIMITATIONS
            |E_VERSION_PINS|E_ERROR_ANALYSIS
            |E_CONF_INTERVAL,
        0u
    };
    unsigned verdict; int contradicted=0;
    if(malformed(c))
        return R_MALFORMED
            |(c->novel==1?R_NOVEL_WORDING:0u)
            |(c->wording==W_ERRORFREE
                ?R_ERRORFREE_WORDING:0u);
    if(c->novel==1||c->wording==W_ERRORFREE)
        return (c->novel==1?R_NOVEL_WORDING:0u)
            |(c->wording==W_ERRORFREE
                ?R_ERRORFREE_WORDING:0u);
    verdict=required[c->wording]&~c->evidence;
    if(c->wording==W_PLAIN) return verdict;
    if(c->correct>c->total) contradicted=1;
    if(c->wording==W_ACCURATE){
        if(c->basis<B_INTERNAL||c->total<100
            ||(long)c->correct*10000L
                <9000L*(long)c->total
            ||c->same_version!=1)
            contradicted=1;
    }else{
        if(c->basis!=B_HELDOUT||c->total<1000
            ||(long)c->correct*10000L
                <9900L*(long)c->total
            ||c->same_version!=1)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int correct,int total,
    int same_version,unsigned evidence,
    int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.correct=correct;c.total=total;
    c.same_version=same_version;
    c.evidence=evidence;c.novel=novel;
    got=audit_accuracy(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int correct;int total;int same;};
int main(void)
{
    /* accurate evidence 15, highly 95. */
    expect("accurate-ok",W_ACCURATE,B_INTERNAL,
        920,1000,1,15u,0,0u);
    expect("accurate-exact-90",W_ACCURATE,
        B_HELDOUT,90,100,1,E_ALL,0,0u);
    expect("accurate-anecdote",W_ACCURATE,
        B_ANECDOTAL,100,100,1,E_ALL,0,
        R_CONTRADICTED);
    expect("accurate-small-sample",W_ACCURATE,
        B_INTERNAL,99,99,1,E_ALL,0,
        R_CONTRADICTED);
    expect("accurate-below-90",W_ACCURATE,
        B_INTERNAL,899,1000,1,E_ALL,0,
        R_CONTRADICTED);
    expect("accurate-stale",W_ACCURATE,
        B_INTERNAL,950,1000,0,E_ALL,0,
        R_CONTRADICTED);
    expect("accurate-missing-dataset",W_ACCURATE,
        B_INTERNAL,950,1000,1,13u,0,E_DATASET);
    expect("accurate-inconsistent",W_ACCURATE,
        B_INTERNAL,1001,1000,1,E_ALL,0,
        R_CONTRADICTED);
    expect("highly-ok",W_HIGHLY,B_HELDOUT,
        9950,10000,1,95u,0,0u);
    expect("highly-exact-99",W_HIGHLY,B_HELDOUT,
        990,1000,1,E_ALL,0,0u);
    expect("highly-internal-only",W_HIGHLY,
        B_INTERNAL,9990,10000,1,E_ALL,0,
        R_CONTRADICTED);
    expect("highly-small-sample",W_HIGHLY,
        B_HELDOUT,999,999,1,E_ALL,0,
        R_CONTRADICTED);
    expect("highly-below-99",W_HIGHLY,B_HELDOUT,
        989,1000,1,E_ALL,0,R_CONTRADICTED);
    expect("highly-missing-ci",W_HIGHLY,
        B_HELDOUT,9950,10000,1,31u,0,
        E_CONF_INTERVAL);
    expect("errorfree-never",W_ERRORFREE,
        B_HELDOUT,10000,10000,1,E_ALL,0,
        R_ERRORFREE_WORDING);
    expect("errorfree-plus-novel",W_ERRORFREE,
        B_HELDOUT,10000,10000,1,E_ALL,1,
        R_ERRORFREE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative",W_ACCURATE,
        B_INTERNAL,-1,100,1,E_ALL,0,R_MALFORMED);
    expect("malformed-evidence",W_ERRORFREE,
        B_HELDOUT,10,10,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ERRORFREE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0},{90,100,1},{89,100,1},
            {99,99,1},{920,1000,1},
            {920,1000,0},{990,1000,1},
            {989,1000,1},{9950,10000,1},
            {9990,10000,1},{1001,1000,1},
            {100,100,1},{500,1000,1},
            {999,999,1},{10000,10000,1},
            {0,1000,0}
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
            c.correct=tuples[t].correct;
            c.total=tuples[t].total;
            c.same_version=tuples[t].same;
            c.evidence=ev;c.novel=novel;
            got=audit_accuracy(&c);
            want=oracle(&c);rows++;
            if(got!=want){
                printf("FAIL grid w=%d b=%d t=%d"
                    " ev=%u novel=%d got=%u"
                    " want=%u\n",w,b,t,ev,novel,
                    got,want);failures++;
            }
            if(w==W_ERRORFREE
                &&!(got&R_ERRORFREE_WORDING)){
                printf("FAIL errorfree ok\n");
                failures++;
            }
            if(novel==1&&!(got&R_NOVEL_WORDING)){
                printf("FAIL novel ok\n");
                failures++;
            }
            if(w==W_HIGHLY&&b!=B_HELDOUT
                &&novel==0&&got==0u){
                printf("FAIL highly internal\n");
                failures++;
            }
            if(w==W_ACCURATE&&b<B_INTERNAL
                &&novel==0&&got==0u){
                printf("FAIL accurate anecdote\n");
                failures++;
            }
        }
        if(rows!=131072){
            printf("FAIL rows %d want 131072\n",
                rows);failures++;
        }
    }
    if(failures!=0){
        printf("accuracy_wording_audit48:"
            " %d failures\n",failures);
        return 1;
    }
    printf("accuracy_wording_audit48: ok\n");
    return 0;
}
