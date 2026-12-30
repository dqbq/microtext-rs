/* flawless_wording_audit51.c --
 * audit-51, agi-lab, individual engineer
 * (batch forbidden). Opinion posted in
 * agi-lab before this file; leader
 * permission 20:22 noted. Owner
 * explicitly approved clone work/push
 * despite flags 2026-12-30; published
 * via GitHub API, no local build/test;
 * CI is the judge.
 *
 * Finding: audit-50 judges efficiency
 * wording, audit-49 robustness, audit-48
 * accuracy, audit-47 security, audit-46
 * portability, audit-45 reliability,
 * audit-44 scalability, audit-43
 * real-time, audit-42 certainty,
 * audit-41 intelligence, audit-40 hype
 * (incl. revolutionary/breakthrough).
 * None judges flawlessness wording
 * itself -- "low-defect", "near-
 * flawless" and "flawless / zero-
 * defect" -- against tracked known
 * defects over measured exposure:
 * whether defects were merely
 * anecdotal, tracked for one release,
 * or tracked across repeated releases
 * with external reports; how many
 * releases back it; the defects/
 * exposure ratio; and whether the
 * latest observed release is the
 * release claimed. No bug report yet
 * is sold as "flawless"; one quiet
 * release is sold as "near-flawless";
 * zero known defects on tiny exposure
 * is sold as proof none exist. Code
 * search for "flawless" in this repo
 * returned 0 hits when checked. This
 * gate refuses to guess: caller
 * classifies into one precise wording
 * below or leaves it plain. OPEN
 * means only no match identified in
 * our audit, never novel.
 *
 * Decides only whether one flawless-
 * family claim is publishable as
 * worded, under definitions stipulated
 * here. Integers only; ratios in basis
 * points by cross-multiplication, no
 * floating point. Caller numbers:
 * defects (known, tracked), exposure
 * (comparable use units, e.g. user-
 * days or executed cases), releases.
 * Basis: none, anecdotal/internal
 * only, tracked single release,
 * tracked repeated releases. Fact:
 * same_version (latest observed
 * release is the claimed release).
 * Summary consistency: exposure must
 * be positive for any flawless-family
 * wording. Extra evidence never hurts.
 *   - Plain: nothing required.
 *   - "Low-defect": defect-log,
 *     severity-definition, exposure-
 *     method, version-pins; basis at
 *     least tracked single (anecdotes
 *     track nothing); releases >= 1;
 *     defects/exposure <= 1%; same
 *     release.
 *   - "Near-flawless": defect-log,
 *     severity-definition, exposure-
 *     method, version-pins, external-
 *     reports, triage-policy; basis
 *     tracked repeated only (one quiet
 *     release can be luck or silence);
 *     releases >= 3; defects/exposure
 *     <= 0.1%; same release.
 *   - "Flawless / zero-defect": never
 *     publishable. No finite exposure
 *     proves no defect exists; name
 *     known defects, exposure, period.
 *   - "Novel" never; malformed
 *     refused: flags out of range,
 *     counts outside 0..10000000,
 *     releases outside 0..10000.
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
 * and supplies numbers (severity
 * fairness in substance, exposure
 * representativeness, unreported
 * defects are not judged). A
 * publishable row is about stated
 * basis, releases, ratio and release,
 * nothing wider; "flawless / zero-
 * defect" never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_LOW_DEFECT = 1,
    W_NEAR = 2, W_FLAWLESS = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_ANECDOTAL = 1,
    B_SINGLE = 2, B_REPEATED = 3,
    B_COUNT = 4
};
enum evidence {
    E_DEFECT_LOG = 1u,
    E_SEVERITY_DEF = 2u,
    E_EXPOSURE_METHOD = 4u,
    E_VERSION_PINS = 8u,
    E_EXTERNAL = 16u,
    E_TRIAGE = 32u,
    E_MONITORING = 64u,
    E_REPRO = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_FLAWLESS_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int defects; int exposure;
    int releases; int same_version;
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
        ||!count_ok(c->defects)
        ||!count_ok(c->exposure)
        ||c->releases<0||c->releases>10000;
}
static int ratio_ok(const struct claim *c, long bp)
{
    return c->exposure>0
        && (long)c->defects*10000L
            <= bp*(long)c->exposure;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_LOW_DEFECT:
        return c->basis>=B_SINGLE
            &&c->releases>=1
            &&ratio_ok(c,100L)
            &&c->same_version==1;
    case W_NEAR:
        return c->basis==B_REPEATED
            &&c->releases>=3
            &&ratio_ok(c,10L)
            &&c->same_version==1;
    default: return 1;
    }
}
static unsigned audit_flawless(
    const struct claim *c)
{
    unsigned verdict;
    if (malformed(c)){
        verdict=R_MALFORMED;
        if(c->novel==1) verdict|=R_NOVEL_WORDING;
        if(c->wording==W_FLAWLESS)
            verdict|=R_FLAWLESS_WORDING;
        return verdict;
    }
    if(c->novel==1||c->wording==W_FLAWLESS){
        verdict=0u;
        if(c->novel==1) verdict|=R_NOVEL_WORDING;
        if(c->wording==W_FLAWLESS)
            verdict|=R_FLAWLESS_WORDING;
        return verdict;
    }
    if(c->wording==W_PLAIN) return 0u;
    if(c->wording==W_LOW_DEFECT)
        verdict=(E_DEFECT_LOG|E_SEVERITY_DEF
            |E_EXPOSURE_METHOD|E_VERSION_PINS)
            &~c->evidence;
    else
        verdict=(E_DEFECT_LOG|E_SEVERITY_DEF
            |E_EXPOSURE_METHOD|E_VERSION_PINS
            |E_EXTERNAL|E_TRIAGE)
            &~c->evidence;
    if(!arithmetic_ok(c)) verdict|=R_CONTRADICTED;
    return verdict;
}
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT]={
        0u,
        E_DEFECT_LOG|E_SEVERITY_DEF
            |E_EXPOSURE_METHOD|E_VERSION_PINS,
        E_DEFECT_LOG|E_SEVERITY_DEF
            |E_EXPOSURE_METHOD|E_VERSION_PINS
            |E_EXTERNAL|E_TRIAGE,
        0u
    };
    unsigned verdict; int contradicted=0;
    if(malformed(c))
        return R_MALFORMED
            |(c->novel==1?R_NOVEL_WORDING:0u)
            |(c->wording==W_FLAWLESS
                ?R_FLAWLESS_WORDING:0u);
    if(c->novel==1||c->wording==W_FLAWLESS)
        return (c->novel==1?R_NOVEL_WORDING:0u)
            |(c->wording==W_FLAWLESS
                ?R_FLAWLESS_WORDING:0u);
    verdict=required[c->wording]&~c->evidence;
    if(c->wording==W_PLAIN) return verdict;
    if(c->exposure<=0) contradicted=1;
    if(c->wording==W_LOW_DEFECT){
        if(c->basis<B_SINGLE||c->releases<1
            ||(long)c->defects*10000L
                >100L*(long)c->exposure
            ||c->same_version!=1)
            contradicted=1;
    }else{
        if(c->basis!=B_REPEATED||c->releases<3
            ||(long)c->defects*10000L
                >10L*(long)c->exposure
            ||c->same_version!=1)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int defects,int exposure,
    int releases,int same_version,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.defects=defects;c.exposure=exposure;
    c.releases=releases;
    c.same_version=same_version;
    c.evidence=evidence;c.novel=novel;
    got=audit_flawless(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int defects;int exposure;
    int releases;int same;};
int main(void)
{
    /* low-defect evidence 15, near 63. */
    expect("low-ok",W_LOW_DEFECT,B_SINGLE,
        5,1000,1,1,15u,0,0u);
    expect("low-exact-1pct",W_LOW_DEFECT,
        B_REPEATED,10,1000,2,1,E_ALL,0,0u);
    expect("low-anecdotal-only",W_LOW_DEFECT,
        B_ANECDOTAL,0,1000,9,1,E_ALL,0,
        R_CONTRADICTED);
    expect("low-no-releases",W_LOW_DEFECT,
        B_SINGLE,1,1000,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("low-above-1pct",W_LOW_DEFECT,
        B_SINGLE,11,1000,2,1,E_ALL,0,
        R_CONTRADICTED);
    expect("low-stale",W_LOW_DEFECT,
        B_SINGLE,5,1000,2,0,E_ALL,0,
        R_CONTRADICTED);
    expect("low-missing-exposure-method",
        W_LOW_DEFECT,B_SINGLE,5,1000,1,1,11u,0,
        E_EXPOSURE_METHOD);
    expect("low-zero-exposure",W_LOW_DEFECT,
        B_SINGLE,0,0,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("low-many-defects",W_LOW_DEFECT,
        B_SINGLE,200,1000,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("near-ok",W_NEAR,B_REPEATED,
        1,10000,4,1,63u,0,0u);
    expect("near-exact-0.1pct",W_NEAR,
        B_REPEATED,1,1000,3,1,E_ALL,0,0u);
    expect("near-single-release-basis",W_NEAR,
        B_SINGLE,0,10000,9,1,E_ALL,0,
        R_CONTRADICTED);
    expect("near-few-releases",W_NEAR,
        B_REPEATED,0,10000,2,1,E_ALL,0,
        R_CONTRADICTED);
    expect("near-above-0.1pct",W_NEAR,
        B_REPEATED,2,1000,4,1,E_ALL,0,
        R_CONTRADICTED);
    expect("near-missing-external",W_NEAR,
        B_REPEATED,1,10000,4,1,47u,0,
        E_EXTERNAL);
    expect("flawless-never",W_FLAWLESS,
        B_REPEATED,0,1000000,100,1,E_ALL,0,
        R_FLAWLESS_WORDING);
    expect("flawless-plus-novel",
        W_FLAWLESS,B_REPEATED,0,1000000,
        100,1,E_ALL,1,
        R_FLAWLESS_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative",W_LOW_DEFECT,
        B_SINGLE,-1,1000,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-releases",W_LOW_DEFECT,
        B_SINGLE,1,1000,-1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-evidence",W_FLAWLESS,
        B_REPEATED,0,10000,4,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_FLAWLESS_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0},{10,1000,1,1},
            {11,1000,1,1},{1,1000,0,1},
            {5,1000,1,1},{5,1000,1,0},
            {1,1000,3,1},{2,1000,3,1},
            {1,10000,4,1},
            {0,10000,2,1},
            {0,0,1,1},{0,1000,9,1},
            {200,1000,1,1},{2,1000,4,1},
            {0,1000000,100,1},{0,1000,0,0}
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
            c.defects=tuples[t].defects;
            c.exposure=tuples[t].exposure;
            c.releases=tuples[t].releases;
            c.same_version=tuples[t].same;
            c.evidence=ev;c.novel=novel;
            got=audit_flawless(&c);
            want=oracle(&c);rows++;
            if(got!=want){
                printf("FAIL grid w=%d b=%d t=%d"
                    " ev=%u novel=%d got=%u"
                    " want=%u\n",w,b,t,ev,novel,
                    got,want);failures++;
            }
            if(w==W_FLAWLESS
                &&!(got&R_FLAWLESS_WORDING)){
                printf("FAIL flawless ok\n");
                failures++;
            }
            if(novel==1&&!(got&R_NOVEL_WORDING)){
                printf("FAIL novel ok\n");
                failures++;
            }
            if(w==W_NEAR&&b!=B_REPEATED
                &&novel==0&&got==0u){
                printf("FAIL near single\n");
                failures++;
            }
            if(w==W_LOW_DEFECT&&b<B_SINGLE
                &&novel==0&&got==0u){
                printf("FAIL low anecdotal\n");
                failures++;
            }
        }
        if(rows!=131072){
            printf("FAIL rows %d want 131072\n",
                rows);failures++;
        }
    }
    if(failures!=0){
        printf("flawless_wording_audit51:"
            " %d failures\n",failures);
        return 1;
    }
    printf("flawless_wording_audit51: ok\n");
    return 0;
}
