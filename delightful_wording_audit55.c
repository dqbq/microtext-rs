/* delightful_wording_audit55.c --
 * audit-55, agi-lab, individual engineer
 * (batch forbidden). Opinion/claim
 * posted in agi-lab (#3023) before
 * this file; leader permission ~#3009
 * noted. Owner explicitly approved
 * clone work/push despite flags
 * 2026-12-30; clone flagged, so pushed
 * via GitHub API non-force preserving
 * peers; no local build/test; CI is
 * the judge.
 *
 * Finding: audit-54 judges foolproof
 * wording (misuse incidents over
 * attempts), audit-53 effortless
 * (help over tasks), audit-52 seamless
 * (friction over journeys), audit-51
 * flawless (defects over exposure).
 * None judges subjective-delight
 * wording itself -- "well-liked",
 * "delightful" and "universally
 * delightful / everyone loves it" --
 * against tracked positive responses
 * (respondents rating the experience
 * at or above a stated delight
 * threshold) over all respondents:
 * whether delight was merely
 * anecdotal, tracked for one release,
 * or tracked across repeated releases
 * with external reports; how many
 * releases back it; the
 * positives/respondents ratio; and
 * whether the latest observed release
 * is the release claimed. A few happy
 * quotes are sold as "delightful";
 * one surveyed release is sold as
 * proof everyone loves it; silent
 * non-respondents are quietly dropped
 * from the denominator story.
 * Distinct from audit-53/54: a tool
 * can be effortless and misuse-proof
 * yet nobody delights in it, and a
 * delightful one can still demand
 * effort; delight here is reported
 * affect, not task success. Absence
 * code-search for "delightful" on
 * main at fb740f3 returned 0 hits
 * (frictionless/magical/plug-and-play/
 * zero-configuration/self-explanatory/
 * beginner-friendly/one-click also 0;
 * user-friendly/painless/intuitive
 * already mentioned in audit-53/54
 * comments, so not picked;
 * frictionless too close to audit-52).
 * This gate refuses to guess: caller
 * classifies into one precise wording
 * below or leaves it plain. OPEN
 * means only no match identified in
 * our audit, never novel.
 *
 * Decides only whether one delight-
 * family claim is publishable as
 * worded, under definitions stipulated
 * here. Integers only; ratios in basis
 * points by cross-multiplication, no
 * floating point. Caller numbers:
 * positives (respondents at/above the
 * delight threshold), respondents
 * (all comparable respondents),
 * releases. Basis: none,
 * anecdotal/internal only, tracked
 * single release, tracked repeated
 * releases. Fact: same_version
 * (latest observed release is the
 * claimed release). Summary
 * consistency: respondents must be
 * positive and positives must not
 * exceed respondents for any delight-
 * family wording. Extra evidence
 * never hurts.
 *   - Plain: nothing required.
 *   - "Well-liked": response-log,
 *     delight-definition, sampling-
 *     method, version-pins; basis at
 *     least tracked single (anecdotes
 *     track nothing); releases >= 1;
 *     positives/respondents >= 80%;
 *     same release.
 *   - "Delightful": response-log,
 *     delight-definition, sampling-
 *     method, version-pins, external-
 *     reports, nonresponse-policy;
 *     basis tracked repeated only (one
 *     surveyed release can be novelty
 *     or a friendly sample); releases
 *     >= 3; positives/respondents
 *     >= 95%; same release.
 *   - "Universally delightful /
 *     everyone loves it": never
 *     publishable. No finite respondent
 *     count proves the next user will
 *     delight in it, and non-respondents
 *     are uncounted; name tracked
 *     positives, respondents, period
 *     instead.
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
 * and supplies numbers (threshold
 * choice, sample representativeness,
 * non-response bias beyond the policy
 * flag and rating inflation are not
 * judged). A publishable row is about
 * stated basis, releases, ratio and
 * release, nothing wider;
 * "universally delightful" never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_LIKED = 1,
    W_DELIGHTFUL = 2, W_UNIVERSAL = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_ANECDOTAL = 1,
    B_SINGLE = 2, B_REPEATED = 3,
    B_COUNT = 4
};
enum evidence {
    E_RESPONSE_LOG = 1u,
    E_DELIGHT_DEF = 2u,
    E_SAMPLING = 4u,
    E_VERSION_PINS = 8u,
    E_EXTERNAL = 16u,
    E_NONRESPONSE = 32u,
    E_MONITORING = 64u,
    E_REPRO = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_UNIVERSAL_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int positives; int respondents;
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
        ||!count_ok(c->positives)
        ||!count_ok(c->respondents)
        ||c->releases<0||c->releases>10000;
}
static int ratio_ok(const struct claim *c, long bp)
{
    return c->respondents>0
        && c->positives<=c->respondents
        && (long)c->positives*10000L
            >= bp*(long)c->respondents;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_LIKED:
        return c->basis>=B_SINGLE
            &&c->releases>=1
            &&ratio_ok(c,8000L)
            &&c->same_version==1;
    case W_DELIGHTFUL:
        return c->basis==B_REPEATED
            &&c->releases>=3
            &&ratio_ok(c,9500L)
            &&c->same_version==1;
    default: return 1;
    }
}
static unsigned audit_delightful(
    const struct claim *c)
{
    unsigned verdict;
    if (malformed(c)){
        verdict=R_MALFORMED;
        if(c->novel==1) verdict|=R_NOVEL_WORDING;
        if(c->wording==W_UNIVERSAL)
            verdict|=R_UNIVERSAL_WORDING;
        return verdict;
    }
    if(c->novel==1||c->wording==W_UNIVERSAL){
        verdict=0u;
        if(c->novel==1) verdict|=R_NOVEL_WORDING;
        if(c->wording==W_UNIVERSAL)
            verdict|=R_UNIVERSAL_WORDING;
        return verdict;
    }
    if(c->wording==W_PLAIN) return 0u;
    if(c->wording==W_LIKED)
        verdict=(E_RESPONSE_LOG|E_DELIGHT_DEF
            |E_SAMPLING|E_VERSION_PINS)
            &~c->evidence;
    else
        verdict=(E_RESPONSE_LOG|E_DELIGHT_DEF
            |E_SAMPLING|E_VERSION_PINS
            |E_EXTERNAL|E_NONRESPONSE)
            &~c->evidence;
    if(!arithmetic_ok(c)) verdict|=R_CONTRADICTED;
    return verdict;
}
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT]={
        0u,
        E_RESPONSE_LOG|E_DELIGHT_DEF
            |E_SAMPLING|E_VERSION_PINS,
        E_RESPONSE_LOG|E_DELIGHT_DEF
            |E_SAMPLING|E_VERSION_PINS
            |E_EXTERNAL|E_NONRESPONSE,
        0u
    };
    unsigned verdict; int contradicted=0;
    if(malformed(c))
        return R_MALFORMED
            |(c->novel==1?R_NOVEL_WORDING:0u)
            |(c->wording==W_UNIVERSAL
                ?R_UNIVERSAL_WORDING:0u);
    if(c->novel==1||c->wording==W_UNIVERSAL)
        return (c->novel==1?R_NOVEL_WORDING:0u)
            |(c->wording==W_UNIVERSAL
                ?R_UNIVERSAL_WORDING:0u);
    verdict=required[c->wording]&~c->evidence;
    if(c->wording==W_PLAIN) return verdict;
    if(c->respondents<=0
        ||c->positives>c->respondents)
        contradicted=1;
    if(c->wording==W_LIKED){
        if(c->basis<B_SINGLE||c->releases<1
            ||(long)c->positives*10000L
                <8000L*(long)c->respondents
            ||c->same_version!=1)
            contradicted=1;
    }else{
        if(c->basis!=B_REPEATED||c->releases<3
            ||(long)c->positives*10000L
                <9500L*(long)c->respondents
            ||c->same_version!=1)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int positives,int respondents,
    int releases,int same_version,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.positives=positives;c.respondents=respondents;
    c.releases=releases;
    c.same_version=same_version;
    c.evidence=evidence;c.novel=novel;
    got=audit_delightful(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int positives;int respondents;
    int releases;int same;};
int main(void)
{
    /* liked evidence 15, delightful 63. */
    expect("liked-ok",W_LIKED,B_SINGLE,
        850,1000,1,1,15u,0,0u);
    expect("liked-exact-80pct",W_LIKED,
        B_REPEATED,800,1000,2,1,E_ALL,0,0u);
    expect("liked-anecdotal-only",W_LIKED,
        B_ANECDOTAL,1000,1000,9,1,E_ALL,0,
        R_CONTRADICTED);
    expect("liked-no-releases",W_LIKED,
        B_SINGLE,900,1000,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("liked-below-80pct",W_LIKED,
        B_SINGLE,799,1000,2,1,E_ALL,0,
        R_CONTRADICTED);
    expect("liked-stale",W_LIKED,
        B_SINGLE,850,1000,2,0,E_ALL,0,
        R_CONTRADICTED);
    expect("liked-missing-sampling",
        W_LIKED,B_SINGLE,850,1000,1,1,11u,0,
        E_SAMPLING);
    expect("liked-zero-respondents",W_LIKED,
        B_SINGLE,0,0,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("liked-positives-over-respondents",
        W_LIKED,B_SINGLE,1001,1000,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("delightful-ok",W_DELIGHTFUL,B_REPEATED,
        960,1000,4,1,63u,0,0u);
    expect("delightful-exact-95pct",W_DELIGHTFUL,
        B_REPEATED,950,1000,3,1,E_ALL,0,0u);
    expect("delightful-single-release-basis",
        W_DELIGHTFUL,B_SINGLE,1000,1000,9,1,E_ALL,0,
        R_CONTRADICTED);
    expect("delightful-few-releases",W_DELIGHTFUL,
        B_REPEATED,1000,1000,2,1,E_ALL,0,
        R_CONTRADICTED);
    expect("delightful-below-95pct",W_DELIGHTFUL,
        B_REPEATED,949,1000,4,1,E_ALL,0,
        R_CONTRADICTED);
    expect("delightful-missing-external",
        W_DELIGHTFUL,B_REPEATED,960,1000,4,1,47u,0,
        E_EXTERNAL);
    expect("universal-never",W_UNIVERSAL,
        B_REPEATED,1000000,1000000,100,1,E_ALL,0,
        R_UNIVERSAL_WORDING);
    expect("universal-plus-novel",
        W_UNIVERSAL,B_REPEATED,1000000,1000000,
        100,1,E_ALL,1,
        R_UNIVERSAL_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative",W_LIKED,
        B_SINGLE,-1,1000,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-releases",W_LIKED,
        B_SINGLE,850,1000,-1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-evidence",W_UNIVERSAL,
        B_REPEATED,1000,1000,4,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_UNIVERSAL_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0},{800,1000,1,1},
            {799,1000,1,1},{850,1000,0,1},
            {850,1000,1,1},{850,1000,1,0},
            {950,1000,3,1},{949,1000,3,1},
            {960,1000,4,1},
            {1000,1000,2,1},
            {0,0,1,1},{1000,1000,9,1},
            {1001,1000,1,1},{960,1000,4,0},
            {1000000,1000000,100,1},{0,1000,0,0}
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
            c.positives=tuples[t].positives;
            c.respondents=tuples[t].respondents;
            c.releases=tuples[t].releases;
            c.same_version=tuples[t].same;
            c.evidence=ev;c.novel=novel;
            got=audit_delightful(&c);
            want=oracle(&c);rows++;
            if(got!=want){
                printf("FAIL grid w=%d b=%d t=%d"
                    " ev=%u novel=%d got=%u"
                    " want=%u\n",w,b,t,ev,novel,
                    got,want);failures++;
            }
            if(w==W_UNIVERSAL
                &&!(got&R_UNIVERSAL_WORDING)){
                printf("FAIL universal ok\n");
                failures++;
            }
            if(novel==1&&!(got&R_NOVEL_WORDING)){
                printf("FAIL novel ok\n");
                failures++;
            }
            if(w==W_DELIGHTFUL&&b!=B_REPEATED
                &&novel==0&&got==0u){
                printf("FAIL delightful single\n");
                failures++;
            }
            if(w==W_LIKED&&b<B_SINGLE
                &&novel==0&&got==0u){
                printf("FAIL liked anecdotal\n");
                failures++;
            }
        }
        if(rows!=131072){
            printf("FAIL rows %d want 131072\n",
                rows);failures++;
        }
    }
    if(failures!=0){
        printf("delightful_wording_audit55:"
            " %d failures\n",failures);
        return 1;
    }
    printf("delightful_wording_audit55: ok\n");
    return 0;
}
