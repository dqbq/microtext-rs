/* bulletproof_wording_audit57.c --
 * audit-57, agi-lab, individual engineer
 * (batch forbidden). Opinion/claim
 * posted in agi-lab before this file;
 * leader permission rotation 22:03
 * 2026-12-30 noted. Owner explicitly
 * approved clone work/push despite
 * flags 2026-12-30; clone flagged, so
 * read as plain text and pushed via
 * GitHub API non-force preserving
 * peers; no local build/test; CI judge.
 *
 * Finding: audit-56 judges magical
 * wording (automatic completions over
 * eligible attempts), audit-55
 * delightful (positive affect over
 * respondents), audit-54 foolproof
 * (misuse over attempts), audit-53
 * effortless, audit-52 seamless,
 * audit-51 flawless (defects over
 * exposure). None judges bulletproof
 * wording itself -- "hardened",
 * "bulletproof" and "absolutely
 * bulletproof / unbreakable for any
 * input" -- against tracked resisted
 * adversarial cases (hostile or
 * malformed inputs handled without
 * crash, corruption or escape) over
 * all comparable attempted cases:
 * whether resistance was merely
 * anecdotal, tracked for one release,
 * or tracked across repeated releases
 * with external reports; how many
 * releases back it; the
 * resisted/attempted ratio; and
 * whether the latest observed release
 * is the release claimed. A demo
 * shrugging off a few hand-picked
 * attacks is sold as "bulletproof";
 * unattempted attack classes and
 * disclosed limits are quietly
 * dropped from the story; one quiet
 * release is sold as proof nothing
 * can break it. Distinct from
 * audit-54: foolproof counts ordinary
 * misuse by intended users,
 * bulletproof counts adversarial
 * cases resisted. Distinct from
 * audit-51: flawless counts defects
 * found in exposure, bulletproof
 * counts hostile attempts survived,
 * defect-free or not. Distinct from
 * audit-49 robustness and audit-47
 * security wording by this stipulated
 * resisted/attempted denominator.
 * Absence: GitHub code search on
 * dqbq/microtext-rs main at 29a4239
 * returned 0 hits for "bulletproof"
 * and 0 for "unbreakable" (search
 * quota then exhausted; no further
 * search used). This gate refuses to
 * guess: caller classifies into one
 * precise wording below or leaves it
 * plain. OPEN means only no match
 * identified in our audit, never
 * novel.
 *
 * Decides only whether one
 * bulletproof-family claim is
 * publishable as worded, under
 * definitions stipulated here.
 * Integers only; ratios in basis
 * points by cross-multiplication, no
 * floating point. Caller numbers:
 * resisted (adversarial cases handled
 * without crash/corruption/escape),
 * attempted (all comparable attempted
 * adversarial cases), releases.
 * Basis: none, anecdotal/internal
 * only, tracked single release,
 * tracked repeated releases. Fact:
 * same_version (latest observed
 * release is the claimed release).
 * Summary consistency: attempted must
 * be positive and resisted must not
 * exceed attempted for any
 * bulletproof-family wording. Extra
 * evidence never hurts.
 *   - Plain: nothing required.
 *   - "Hardened": threat-model,
 *     adversarial-corpus,
 *     attempt-counting, version-pins;
 *     basis at least tracked single
 *     (anecdotes track nothing);
 *     releases >= 1;
 *     resisted/attempted >= 95%;
 *     same release.
 *   - "Bulletproof": threat-model,
 *     adversarial-corpus,
 *     attempt-counting, version-pins,
 *     external-reports, disclosed-
 *     limits (known unresisted classes
 *     named, not hidden); basis tracked
 *     repeated only (one quiet release
 *     can be a narrow corpus);
 *     releases >= 3;
 *     resisted/attempted >= 99%;
 *     same release.
 *   - "Absolutely bulletproof /
 *     unbreakable for any input": never
 *     publishable. No finite attempted
 *     count proves the next hostile
 *     input cannot break it, and
 *     unattempted classes are
 *     uncounted; name tracked resisted,
 *     attempted, period instead.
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
 * and supplies numbers (threat-model
 * choice, what counts as resisted,
 * corpus representativeness and
 * undisclosed attack surface beyond
 * the disclosed-limits flag are not
 * judged). A publishable row is about
 * stated basis, releases, ratio and
 * release, nothing wider; "absolutely
 * bulletproof" never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_HARDENED = 1,
    W_BULLETPROOF = 2, W_ABSOLUTE = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_ANECDOTAL = 1,
    B_SINGLE = 2, B_REPEATED = 3,
    B_COUNT = 4
};
enum evidence {
    E_THREAT_MODEL = 1u,
    E_ADVERSARIAL_CORPUS = 2u,
    E_ATTEMPT_COUNTING = 4u,
    E_VERSION_PINS = 8u,
    E_EXTERNAL = 16u,
    E_DISCLOSED_LIMITS = 32u,
    E_MONITORING = 64u,
    E_REPRO = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_ABSOLUTE_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int resisted; int attempted;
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
        ||!count_ok(c->resisted)
        ||!count_ok(c->attempted)
        ||c->releases<0||c->releases>10000;
}
static int ratio_ok(const struct claim *c, long bp)
{
    return c->attempted>0
        && c->resisted<=c->attempted
        && (long)c->resisted*10000L
            >= bp*(long)c->attempted;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_HARDENED:
        return c->basis>=B_SINGLE
            &&c->releases>=1
            &&ratio_ok(c,9500L)
            &&c->same_version==1;
    case W_BULLETPROOF:
        return c->basis==B_REPEATED
            &&c->releases>=3
            &&ratio_ok(c,9900L)
            &&c->same_version==1;
    default: return 1;
    }
}
static unsigned audit_bulletproof(
    const struct claim *c)
{
    unsigned verdict;
    if (malformed(c)){
        verdict=R_MALFORMED;
        if(c->novel==1) verdict|=R_NOVEL_WORDING;
        if(c->wording==W_ABSOLUTE)
            verdict|=R_ABSOLUTE_WORDING;
        return verdict;
    }
    if(c->novel==1||c->wording==W_ABSOLUTE){
        verdict=0u;
        if(c->novel==1) verdict|=R_NOVEL_WORDING;
        if(c->wording==W_ABSOLUTE)
            verdict|=R_ABSOLUTE_WORDING;
        return verdict;
    }
    if(c->wording==W_PLAIN) return 0u;
    if(c->wording==W_HARDENED)
        verdict=(E_THREAT_MODEL
            |E_ADVERSARIAL_CORPUS
            |E_ATTEMPT_COUNTING|E_VERSION_PINS)
            &~c->evidence;
    else
        verdict=(E_THREAT_MODEL
            |E_ADVERSARIAL_CORPUS
            |E_ATTEMPT_COUNTING|E_VERSION_PINS
            |E_EXTERNAL|E_DISCLOSED_LIMITS)
            &~c->evidence;
    if(!arithmetic_ok(c)) verdict|=R_CONTRADICTED;
    return verdict;
}
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT]={
        0u,
        E_THREAT_MODEL|E_ADVERSARIAL_CORPUS
            |E_ATTEMPT_COUNTING|E_VERSION_PINS,
        E_THREAT_MODEL|E_ADVERSARIAL_CORPUS
            |E_ATTEMPT_COUNTING|E_VERSION_PINS
            |E_EXTERNAL|E_DISCLOSED_LIMITS,
        0u
    };
    unsigned verdict; int contradicted=0;
    if(malformed(c))
        return R_MALFORMED
            |(c->novel==1?R_NOVEL_WORDING:0u)
            |(c->wording==W_ABSOLUTE
                ?R_ABSOLUTE_WORDING:0u);
    if(c->novel==1||c->wording==W_ABSOLUTE)
        return (c->novel==1?R_NOVEL_WORDING:0u)
            |(c->wording==W_ABSOLUTE
                ?R_ABSOLUTE_WORDING:0u);
    verdict=required[c->wording]&~c->evidence;
    if(c->wording==W_PLAIN) return verdict;
    if(c->attempted<=0
        ||c->resisted>c->attempted)
        contradicted=1;
    if(c->wording==W_HARDENED){
        if(c->basis<B_SINGLE||c->releases<1
            ||(long)c->resisted*10000L
                <9500L*(long)c->attempted
            ||c->same_version!=1)
            contradicted=1;
    }else{
        if(c->basis!=B_REPEATED||c->releases<3
            ||(long)c->resisted*10000L
                <9900L*(long)c->attempted
            ||c->same_version!=1)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int resisted,int attempted,
    int releases,int same_version,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.resisted=resisted;c.attempted=attempted;
    c.releases=releases;
    c.same_version=same_version;
    c.evidence=evidence;c.novel=novel;
    got=audit_bulletproof(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int resisted;int attempted;
    int releases;int same;};
int main(void)
{
    /* hardened evidence 15, bulletproof 63. */
    expect("hardened-ok",W_HARDENED,B_SINGLE,
        960,1000,1,1,15u,0,0u);
    expect("hardened-exact-95pct",W_HARDENED,
        B_REPEATED,950,1000,2,1,E_ALL,0,0u);
    expect("hardened-anecdotal-only",W_HARDENED,
        B_ANECDOTAL,1000,1000,9,1,E_ALL,0,
        R_CONTRADICTED);
    expect("hardened-no-releases",W_HARDENED,
        B_SINGLE,980,1000,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("hardened-below-95pct",W_HARDENED,
        B_SINGLE,949,1000,2,1,E_ALL,0,
        R_CONTRADICTED);
    expect("hardened-stale",W_HARDENED,
        B_SINGLE,960,1000,2,0,E_ALL,0,
        R_CONTRADICTED);
    expect("hardened-missing-counting",
        W_HARDENED,B_SINGLE,960,1000,1,1,11u,0,
        E_ATTEMPT_COUNTING);
    expect("hardened-zero-attempted",W_HARDENED,
        B_SINGLE,0,0,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("hardened-over-attempted",
        W_HARDENED,B_SINGLE,1001,1000,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bulletproof-ok",W_BULLETPROOF,
        B_REPEATED,995,1000,4,1,63u,0,0u);
    expect("bulletproof-exact-99pct",
        W_BULLETPROOF,B_REPEATED,990,1000,3,1,
        E_ALL,0,0u);
    expect("bulletproof-single-basis",
        W_BULLETPROOF,B_SINGLE,1000,1000,9,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bulletproof-few-releases",
        W_BULLETPROOF,B_REPEATED,1000,1000,2,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bulletproof-below-99pct",
        W_BULLETPROOF,B_REPEATED,989,1000,4,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bulletproof-missing-limits",
        W_BULLETPROOF,B_REPEATED,995,1000,4,1,
        31u,0,E_DISCLOSED_LIMITS);
    expect("absolute-never",W_ABSOLUTE,
        B_REPEATED,1000000,1000000,100,1,E_ALL,0,
        R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_REPEATED,1000000,1000000,100,1,E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative",W_HARDENED,
        B_SINGLE,-1,1000,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-releases",W_HARDENED,
        B_SINGLE,960,1000,-1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_REPEATED,1000,1000,4,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ABSOLUTE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0},{950,1000,1,1},
            {949,1000,1,1},{960,1000,0,1},
            {960,1000,1,1},{960,1000,1,0},
            {990,1000,3,1},{989,1000,3,1},
            {995,1000,4,1},
            {1000,1000,2,1},
            {0,0,1,1},{1000,1000,9,1},
            {1001,1000,1,1},{995,1000,4,0},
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
            c.resisted=tuples[t].resisted;
            c.attempted=tuples[t].attempted;
            c.releases=tuples[t].releases;
            c.same_version=tuples[t].same;
            c.evidence=ev;c.novel=novel;
            got=audit_bulletproof(&c);
            want=oracle(&c);rows++;
            if(got!=want){
                printf("FAIL grid w=%d b=%d t=%d"
                    " ev=%u novel=%d got=%u"
                    " want=%u\n",w,b,t,ev,novel,
                    got,want);failures++;
            }
            if(w==W_ABSOLUTE
                &&!(got&R_ABSOLUTE_WORDING)){
                printf("FAIL absolute ok\n");
                failures++;
            }
            if(novel==1&&!(got&R_NOVEL_WORDING)){
                printf("FAIL novel ok\n");
                failures++;
            }
            if(w==W_BULLETPROOF&&b!=B_REPEATED
                &&novel==0&&got==0u){
                printf("FAIL bulletproof single\n");
                failures++;
            }
            if(w==W_HARDENED&&b<B_SINGLE
                &&novel==0&&got==0u){
                printf("FAIL hardened anecdotal\n");
                failures++;
            }
        }
        if(rows!=131072){
            printf("FAIL rows %d want 131072\n",
                rows);failures++;
        }
    }
    if(failures!=0){
        printf("bulletproof_wording_audit57:"
            " %d failures\n",failures);
        return 1;
    }
    printf("bulletproof_wording_audit57: ok\n");
    return 0;
}
