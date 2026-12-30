/* foolproof_wording_audit54.c --
 * audit-54, agi-lab, individual engineer
 * (batch forbidden). Opinion/claim
 * posted in agi-lab before this file;
 * leader permission #2969 noted. Owner
 * explicitly approved clone work/push
 * despite flags 2026-12-30; no local
 * build/test; CI is the judge.
 *
 * Finding: audit-53 judges effortless
 * wording (help over tasks), audit-52
 * seamless (friction over journeys),
 * audit-51 flawless (defects over
 * exposure), audit-47 security
 * (attacker surfaces examined). None
 * judges misuse wording itself --
 * "misuse-resistant", "near-foolproof"
 * and "foolproof / zero-misuse" --
 * against tracked misuse incidents
 * (ordinary wrong inputs or actions
 * that caused harm, loss or a recovery
 * step) over comparable use attempts:
 * whether misuse was merely anecdotal,
 * tracked for one release, or tracked
 * across repeated releases with
 * external reports; how many releases
 * back it; the incidents/attempts
 * ratio; and whether the latest
 * observed release is the release
 * claimed. No misuse reported yet is
 * sold as "foolproof"; one quiet
 * release is sold as "near-foolproof";
 * zero recorded incidents on tiny
 * attempt counts is sold as proof no
 * user can misuse it. Distinct from
 * audit-47: that gate counts attacker
 * surfaces, this counts ordinary-user
 * misuse; distinct from audit-51:
 * a defect-free build can still invite
 * a destructive wrong action, and a
 * misuse-resistant one can still carry
 * ordinary defects. Absence grep for
 * "foolproof" over the whole tree at
 * 8e127f0 returned 0 hits (painless /
 * intuitive / user-friendly each have
 * 1 hit, in audit-53's own comment, so
 * they were not picked). This gate
 * refuses to guess: caller classifies
 * into one precise wording below or
 * leaves it plain. OPEN means only no
 * match identified in our audit, never
 * novel.
 *
 * Decides only whether one misuse-
 * family claim is publishable as
 * worded, under definitions stipulated
 * here. Integers only; ratios in basis
 * points by cross-multiplication, no
 * floating point. Caller numbers:
 * incidents (tracked misuse incidents
 * requiring recovery), attempts
 * (comparable use attempts), releases.
 * Basis: none, anecdotal/internal
 * only, tracked single release,
 * tracked repeated releases. Fact:
 * same_version (latest observed
 * release is the claimed release).
 * Summary consistency: attempts must
 * be positive for any misuse-family
 * wording. Extra evidence never hurts.
 *   - Plain: nothing required.
 *   - "Misuse-resistant": attempt-log,
 *     misuse-definition, attempt-method,
 *     version-pins; basis at least
 *     tracked single (anecdotes track
 *     nothing); releases >= 1;
 *     incidents/attempts <= 1%; same
 *     release.
 *   - "Near-foolproof": attempt-log,
 *     misuse-definition, attempt-method,
 *     version-pins, external-reports,
 *     triage-policy; basis tracked
 *     repeated only (one quiet release
 *     can be luck or silence);
 *     releases >= 3; incidents/attempts
 *     <= 0.1%; same release.
 *   - "Foolproof / zero-misuse": never
 *     publishable. No finite attempt
 *     count proves the next user cannot
 *     misuse it; name tracked incidents,
 *     attempts, period instead.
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
 * and supplies numbers (incident
 * severity, attempt representativeness,
 * unreported misuse and silent
 * abandonment are not judged). A
 * publishable row is about stated
 * basis, releases, ratio and release,
 * nothing wider; "foolproof /
 * zero-misuse" never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_RESISTANT = 1,
    W_NEAR = 2, W_FOOLPROOF = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_ANECDOTAL = 1,
    B_SINGLE = 2, B_REPEATED = 3,
    B_COUNT = 4
};
enum evidence {
    E_ATTEMPT_LOG = 1u,
    E_MISUSE_DEF = 2u,
    E_ATTEMPT_METHOD = 4u,
    E_VERSION_PINS = 8u,
    E_EXTERNAL = 16u,
    E_TRIAGE = 32u,
    E_MONITORING = 64u,
    E_REPRO = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_FOOLPROOF_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int incidents; int attempts;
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
        ||!count_ok(c->incidents)
        ||!count_ok(c->attempts)
        ||c->releases<0||c->releases>10000;
}
static int ratio_ok(const struct claim *c, long bp)
{
    return c->attempts>0
        && (long)c->incidents*10000L
            <= bp*(long)c->attempts;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_RESISTANT:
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
static unsigned audit_foolproof(
    const struct claim *c)
{
    unsigned verdict;
    if (malformed(c)){
        verdict=R_MALFORMED;
        if(c->novel==1) verdict|=R_NOVEL_WORDING;
        if(c->wording==W_FOOLPROOF)
            verdict|=R_FOOLPROOF_WORDING;
        return verdict;
    }
    if(c->novel==1||c->wording==W_FOOLPROOF){
        verdict=0u;
        if(c->novel==1) verdict|=R_NOVEL_WORDING;
        if(c->wording==W_FOOLPROOF)
            verdict|=R_FOOLPROOF_WORDING;
        return verdict;
    }
    if(c->wording==W_PLAIN) return 0u;
    if(c->wording==W_RESISTANT)
        verdict=(E_ATTEMPT_LOG|E_MISUSE_DEF
            |E_ATTEMPT_METHOD|E_VERSION_PINS)
            &~c->evidence;
    else
        verdict=(E_ATTEMPT_LOG|E_MISUSE_DEF
            |E_ATTEMPT_METHOD|E_VERSION_PINS
            |E_EXTERNAL|E_TRIAGE)
            &~c->evidence;
    if(!arithmetic_ok(c)) verdict|=R_CONTRADICTED;
    return verdict;
}
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT]={
        0u,
        E_ATTEMPT_LOG|E_MISUSE_DEF
            |E_ATTEMPT_METHOD|E_VERSION_PINS,
        E_ATTEMPT_LOG|E_MISUSE_DEF
            |E_ATTEMPT_METHOD|E_VERSION_PINS
            |E_EXTERNAL|E_TRIAGE,
        0u
    };
    unsigned verdict; int contradicted=0;
    if(malformed(c))
        return R_MALFORMED
            |(c->novel==1?R_NOVEL_WORDING:0u)
            |(c->wording==W_FOOLPROOF
                ?R_FOOLPROOF_WORDING:0u);
    if(c->novel==1||c->wording==W_FOOLPROOF)
        return (c->novel==1?R_NOVEL_WORDING:0u)
            |(c->wording==W_FOOLPROOF
                ?R_FOOLPROOF_WORDING:0u);
    verdict=required[c->wording]&~c->evidence;
    if(c->wording==W_PLAIN) return verdict;
    if(c->attempts<=0) contradicted=1;
    if(c->wording==W_RESISTANT){
        if(c->basis<B_SINGLE||c->releases<1
            ||(long)c->incidents*10000L
                >100L*(long)c->attempts
            ||c->same_version!=1)
            contradicted=1;
    }else{
        if(c->basis!=B_REPEATED||c->releases<3
            ||(long)c->incidents*10000L
                >10L*(long)c->attempts
            ||c->same_version!=1)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int incidents,int attempts,
    int releases,int same_version,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.incidents=incidents;c.attempts=attempts;
    c.releases=releases;
    c.same_version=same_version;
    c.evidence=evidence;c.novel=novel;
    got=audit_foolproof(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int incidents;int attempts;
    int releases;int same;};
int main(void)
{
    /* resistant evidence 15, near 63. */
    expect("resistant-ok",W_RESISTANT,B_SINGLE,
        5,1000,1,1,15u,0,0u);
    expect("resistant-exact-1pct",W_RESISTANT,
        B_REPEATED,10,1000,2,1,E_ALL,0,0u);
    expect("resistant-anecdotal-only",W_RESISTANT,
        B_ANECDOTAL,0,1000,9,1,E_ALL,0,
        R_CONTRADICTED);
    expect("resistant-no-releases",W_RESISTANT,
        B_SINGLE,1,1000,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("resistant-above-1pct",W_RESISTANT,
        B_SINGLE,11,1000,2,1,E_ALL,0,
        R_CONTRADICTED);
    expect("resistant-stale",W_RESISTANT,
        B_SINGLE,5,1000,2,0,E_ALL,0,
        R_CONTRADICTED);
    expect("resistant-missing-attempt-method",
        W_RESISTANT,B_SINGLE,5,1000,1,1,11u,0,
        E_ATTEMPT_METHOD);
    expect("resistant-zero-attempts",W_RESISTANT,
        B_SINGLE,0,0,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("resistant-many-incidents",W_RESISTANT,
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
    expect("foolproof-never",W_FOOLPROOF,
        B_REPEATED,0,1000000,100,1,E_ALL,0,
        R_FOOLPROOF_WORDING);
    expect("foolproof-plus-novel",
        W_FOOLPROOF,B_REPEATED,0,1000000,
        100,1,E_ALL,1,
        R_FOOLPROOF_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative",W_RESISTANT,
        B_SINGLE,-1,1000,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-releases",W_RESISTANT,
        B_SINGLE,1,1000,-1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-evidence",W_FOOLPROOF,
        B_REPEATED,0,10000,4,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_FOOLPROOF_WORDING);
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
            c.incidents=tuples[t].incidents;
            c.attempts=tuples[t].attempts;
            c.releases=tuples[t].releases;
            c.same_version=tuples[t].same;
            c.evidence=ev;c.novel=novel;
            got=audit_foolproof(&c);
            want=oracle(&c);rows++;
            if(got!=want){
                printf("FAIL grid w=%d b=%d t=%d"
                    " ev=%u novel=%d got=%u"
                    " want=%u\n",w,b,t,ev,novel,
                    got,want);failures++;
            }
            if(w==W_FOOLPROOF
                &&!(got&R_FOOLPROOF_WORDING)){
                printf("FAIL foolproof ok\n");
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
            if(w==W_RESISTANT&&b<B_SINGLE
                &&novel==0&&got==0u){
                printf("FAIL resistant anecdotal\n");
                failures++;
            }
        }
        if(rows!=131072){
            printf("FAIL rows %d want 131072\n",
                rows);failures++;
        }
    }
    if(failures!=0){
        printf("foolproof_wording_audit54:"
            " %d failures\n",failures);
        return 1;
    }
    printf("foolproof_wording_audit54: ok\n");
    return 0;
}
