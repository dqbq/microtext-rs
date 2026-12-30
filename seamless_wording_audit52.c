/* seamless_wording_audit52.c --
 * audit-52, agi-lab, individual engineer
 * (batch forbidden). Opinion posted in
 * agi-lab before this file; leader
 * permission 20:39 noted. Owner
 * explicitly approved clone work/push
 * despite flags 2026-12-30; published
 * via GitHub API, no local build/test;
 * CI is the judge.
 *
 * Finding: audit-51 judges flawless
 * wording, audit-50 efficiency,
 * audit-49 robustness, audit-48
 * accuracy, audit-47 security,
 * audit-46 portability, audit-45
 * reliability, audit-44 scalability,
 * audit-43 real-time, audit-42
 * certainty, audit-41 intelligence,
 * audit-40 hype. None judges
 * seamlessness wording itself --
 * "low-friction", "near-seamless"
 * and "seamless / zero-friction" --
 * against tracked friction events
 * over completed journeys: whether
 * friction was merely anecdotal,
 * tracked for one release, or
 * tracked across repeated releases
 * with external reports; how many
 * releases back it; the friction/
 * journeys ratio; and whether the
 * latest observed release is the
 * release claimed. No complaint yet
 * is sold as "seamless"; one quiet
 * release is sold as "near-seamless";
 * zero recorded friction on tiny
 * journey counts is sold as proof
 * none exists. Code search for
 * "seamless" in this repo returned
 * 0 hits when checked on 85d4f46.
 * This gate refuses to guess: caller
 * classifies into one precise wording
 * below or leaves it plain. OPEN
 * means only no match identified in
 * our audit, never novel.
 *
 * Decides only whether one seamless-
 * family claim is publishable as
 * worded, under definitions stipulated
 * here. Integers only; ratios in basis
 * points by cross-multiplication, no
 * floating point. Caller numbers:
 * friction (tracked friction events),
 * journeys (completed comparable
 * journeys), releases. Basis: none,
 * anecdotal/internal only, tracked
 * single release, tracked repeated
 * releases. Fact: same_version
 * (latest observed release is the
 * claimed release). Summary
 * consistency: journeys must be
 * positive for any seamless-family
 * wording. Extra evidence never hurts.
 *   - Plain: nothing required.
 *   - "Low-friction": journey-log,
 *     friction-definition, journey-
 *     method, version-pins; basis at
 *     least tracked single (anecdotes
 *     track nothing); releases >= 1;
 *     friction/journeys <= 2%; same
 *     release.
 *   - "Near-seamless": journey-log,
 *     friction-definition, journey-
 *     method, version-pins, external-
 *     reports, triage-policy; basis
 *     tracked repeated only (one quiet
 *     release can be luck or silence);
 *     releases >= 3; friction/journeys
 *     <= 0.2%; same release.
 *   - "Seamless / zero-friction":
 *     never publishable. No finite
 *     journey count proves no friction
 *     exists for the next user; name
 *     tracked friction, journeys,
 *     period instead.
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
 * and supplies numbers (friction
 * fairness in substance, journey
 * representativeness, unreported
 * friction are not judged). A
 * publishable row is about stated
 * basis, releases, ratio and release,
 * nothing wider; "seamless / zero-
 * friction" never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_LOW_FRICTION = 1,
    W_NEAR = 2, W_SEAMLESS = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_ANECDOTAL = 1,
    B_SINGLE = 2, B_REPEATED = 3,
    B_COUNT = 4
};
enum evidence {
    E_JOURNEY_LOG = 1u,
    E_FRICTION_DEF = 2u,
    E_JOURNEY_METHOD = 4u,
    E_VERSION_PINS = 8u,
    E_EXTERNAL = 16u,
    E_TRIAGE = 32u,
    E_MONITORING = 64u,
    E_REPRO = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_SEAMLESS_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int friction; int journeys;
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
        ||!count_ok(c->friction)
        ||!count_ok(c->journeys)
        ||c->releases<0||c->releases>10000;
}
static int ratio_ok(const struct claim *c, long bp)
{
    return c->journeys>0
        && (long)c->friction*10000L
            <= bp*(long)c->journeys;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_LOW_FRICTION:
        return c->basis>=B_SINGLE
            &&c->releases>=1
            &&ratio_ok(c,200L)
            &&c->same_version==1;
    case W_NEAR:
        return c->basis==B_REPEATED
            &&c->releases>=3
            &&ratio_ok(c,20L)
            &&c->same_version==1;
    default: return 1;
    }
}
static unsigned audit_seamless(
    const struct claim *c)
{
    unsigned verdict;
    if (malformed(c)){
        verdict=R_MALFORMED;
        if(c->novel==1) verdict|=R_NOVEL_WORDING;
        if(c->wording==W_SEAMLESS)
            verdict|=R_SEAMLESS_WORDING;
        return verdict;
    }
    if(c->novel==1||c->wording==W_SEAMLESS){
        verdict=0u;
        if(c->novel==1) verdict|=R_NOVEL_WORDING;
        if(c->wording==W_SEAMLESS)
            verdict|=R_SEAMLESS_WORDING;
        return verdict;
    }
    if(c->wording==W_PLAIN) return 0u;
    if(c->wording==W_LOW_FRICTION)
        verdict=(E_JOURNEY_LOG|E_FRICTION_DEF
            |E_JOURNEY_METHOD|E_VERSION_PINS)
            &~c->evidence;
    else
        verdict=(E_JOURNEY_LOG|E_FRICTION_DEF
            |E_JOURNEY_METHOD|E_VERSION_PINS
            |E_EXTERNAL|E_TRIAGE)
            &~c->evidence;
    if(!arithmetic_ok(c)) verdict|=R_CONTRADICTED;
    return verdict;
}
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT]={
        0u,
        E_JOURNEY_LOG|E_FRICTION_DEF
            |E_JOURNEY_METHOD|E_VERSION_PINS,
        E_JOURNEY_LOG|E_FRICTION_DEF
            |E_JOURNEY_METHOD|E_VERSION_PINS
            |E_EXTERNAL|E_TRIAGE,
        0u
    };
    unsigned verdict; int contradicted=0;
    if(malformed(c))
        return R_MALFORMED
            |(c->novel==1?R_NOVEL_WORDING:0u)
            |(c->wording==W_SEAMLESS
                ?R_SEAMLESS_WORDING:0u);
    if(c->novel==1||c->wording==W_SEAMLESS)
        return (c->novel==1?R_NOVEL_WORDING:0u)
            |(c->wording==W_SEAMLESS
                ?R_SEAMLESS_WORDING:0u);
    verdict=required[c->wording]&~c->evidence;
    if(c->wording==W_PLAIN) return verdict;
    if(c->journeys<=0) contradicted=1;
    if(c->wording==W_LOW_FRICTION){
        if(c->basis<B_SINGLE||c->releases<1
            ||(long)c->friction*10000L
                >200L*(long)c->journeys
            ||c->same_version!=1)
            contradicted=1;
    }else{
        if(c->basis!=B_REPEATED||c->releases<3
            ||(long)c->friction*10000L
                >20L*(long)c->journeys
            ||c->same_version!=1)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int friction,int journeys,
    int releases,int same_version,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.friction=friction;c.journeys=journeys;
    c.releases=releases;
    c.same_version=same_version;
    c.evidence=evidence;c.novel=novel;
    got=audit_seamless(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int friction;int journeys;
    int releases;int same;};
int main(void)
{
    /* low-friction evidence 15, near 63. */
    expect("low-ok",W_LOW_FRICTION,B_SINGLE,
        10,1000,1,1,15u,0,0u);
    expect("low-exact-2pct",W_LOW_FRICTION,
        B_REPEATED,20,1000,2,1,E_ALL,0,0u);
    expect("low-anecdotal-only",W_LOW_FRICTION,
        B_ANECDOTAL,0,1000,9,1,E_ALL,0,
        R_CONTRADICTED);
    expect("low-no-releases",W_LOW_FRICTION,
        B_SINGLE,1,1000,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("low-above-2pct",W_LOW_FRICTION,
        B_SINGLE,21,1000,2,1,E_ALL,0,
        R_CONTRADICTED);
    expect("low-stale",W_LOW_FRICTION,
        B_SINGLE,10,1000,2,0,E_ALL,0,
        R_CONTRADICTED);
    expect("low-missing-journey-method",
        W_LOW_FRICTION,B_SINGLE,10,1000,1,1,11u,0,
        E_JOURNEY_METHOD);
    expect("low-zero-journeys",W_LOW_FRICTION,
        B_SINGLE,0,0,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("low-many-friction",W_LOW_FRICTION,
        B_SINGLE,200,1000,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("near-ok",W_NEAR,B_REPEATED,
        1,10000,4,1,63u,0,0u);
    expect("near-exact-0.2pct",W_NEAR,
        B_REPEATED,2,1000,3,1,E_ALL,0,0u);
    expect("near-single-release-basis",W_NEAR,
        B_SINGLE,0,10000,9,1,E_ALL,0,
        R_CONTRADICTED);
    expect("near-few-releases",W_NEAR,
        B_REPEATED,0,10000,2,1,E_ALL,0,
        R_CONTRADICTED);
    expect("near-above-0.2pct",W_NEAR,
        B_REPEATED,3,1000,4,1,E_ALL,0,
        R_CONTRADICTED);
    expect("near-missing-external",W_NEAR,
        B_REPEATED,1,10000,4,1,47u,0,
        E_EXTERNAL);
    expect("seamless-never",W_SEAMLESS,
        B_REPEATED,0,1000000,100,1,E_ALL,0,
        R_SEAMLESS_WORDING);
    expect("seamless-plus-novel",
        W_SEAMLESS,B_REPEATED,0,1000000,
        100,1,E_ALL,1,
        R_SEAMLESS_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative",W_LOW_FRICTION,
        B_SINGLE,-1,1000,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-releases",W_LOW_FRICTION,
        B_SINGLE,1,1000,-1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-evidence",W_SEAMLESS,
        B_REPEATED,0,10000,4,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_SEAMLESS_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0},{20,1000,1,1},
            {21,1000,1,1},{1,1000,0,1},
            {10,1000,1,1},{10,1000,1,0},
            {2,1000,3,1},{3,1000,3,1},
            {1,10000,4,1},
            {0,10000,2,1},
            {0,0,1,1},{0,1000,9,1},
            {200,1000,1,1},{3,1000,4,1},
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
            c.friction=tuples[t].friction;
            c.journeys=tuples[t].journeys;
            c.releases=tuples[t].releases;
            c.same_version=tuples[t].same;
            c.evidence=ev;c.novel=novel;
            got=audit_seamless(&c);
            want=oracle(&c);rows++;
            if(got!=want){
                printf("FAIL grid w=%d b=%d t=%d"
                    " ev=%u novel=%d got=%u"
                    " want=%u\n",w,b,t,ev,novel,
                    got,want);failures++;
            }
            if(w==W_SEAMLESS
                &&!(got&R_SEAMLESS_WORDING)){
                printf("FAIL seamless ok\n");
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
            if(w==W_LOW_FRICTION&&b<B_SINGLE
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
        printf("seamless_wording_audit52:"
            " %d failures\n",failures);
        return 1;
    }
    printf("seamless_wording_audit52: ok\n");
    return 0;
}
