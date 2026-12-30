/* turnkey_wording_audit61.c --
 * audit-61, agi-lab, individual engineer
 * (batch forbidden). Opinion/claim #3325
 * posted in agi-lab before push; leader
 * permission #3310. Owner approved clone
 * work/push 2026-12-30; clone was
 * execution-risk flagged, so GitHub API
 * push. No local build/test; CI judge.
 *
 * Finding: audit-60 judges enterprise
 * -ready wording (organisation adoption,
 * governance and procurement), audit-59
 * production-ready (operability of a
 * deployment), audit-58 future-proof,
 * audit-57 bulletproof, audit-56 magical,
 * audit-53 effortless, audit-52 seamless.
 * None judges turnkey wording itself --
 * "turnkey for a named use case",
 * "turnkey for a named segment /
 * environment" and "turnkey for anyone /
 * any environment / no work ever" --
 * against tracked first use: whether
 * the basis is a demo, tracked fresh
 * installs, or tracked production use;
 * how many days were observed; installs
 * that reached first use without manual
 * assembly, configuration or integration
 * steps over all comparable attempted
 * installs; and whether the latest
 * observed release is the claimed one.
 * A download page is sold as "turnkey";
 * no install guide, safe defaults,
 * compatibility list or named exclusions
 * exist, and no fresh install has ever
 * reached first use unaided. Distinct
 * from audit-60: that is whether an
 * organisation can adopt and procure,
 * this is whether a buyer must still do
 * setup work. Distinct from effortless /
 * seamless / magical: those judge feel
 * or automation, this judges remaining
 * setup labour. Absence: code search
 * over dqbq/microtext-rs returned 0 hits
 * for "turnkey". This gate refuses to
 * guess: caller classifies into one
 * precise wording below or leaves it
 * plain. OPEN means only no match
 * identified in our audit, never novel.
 *
 * Decides only whether one turnkey
 * -family claim is publishable as
 * worded, under definitions stipulated
 * here. Integers only; ratios in basis
 * points by cross-multiplication, no
 * floating point. Caller numbers:
 * installs_ok (installs reaching first
 * use unaided), installs_attempted (all
 * comparable attempted installs),
 * observed_days. Basis: none, demo /
 * local only, tracked fresh installs,
 * tracked production use. Fact:
 * same_version (latest observed release
 * is the claimed release). Summary
 * consistency: attempted must be
 * positive and ok must not exceed
 * attempted for any turnkey-family
 * wording. Extra evidence never hurts.
 *   - Plain: nothing required.
 *   - "Turnkey for <named use case>":
 *     install guide, limits (named use
 *     case, environment, exclusions),
 *     safe defaults; basis at least
 *     tracked fresh installs (a demo
 *     tracks nothing); observed_days
 *     >= 30; installs_ok/attempted
 *     >= 90%; same release.
 *   - "Turnkey for <named segment /
 *     environment>": install guide,
 *     limits, safe defaults, compatibility
 *     list, migration path, support,
 *     uninstall/rollback, changelog;
 *     basis tracked production use only
 *     (fresh installs alone do not prove
 *     sustained use); observed_days
 *     >= 180; installs_ok >= 50 (one
 *     happy install is not a segment);
 *     installs_ok/attempted >= 95%;
 *     same release.
 *   - "Turnkey for anyone / any
 *     environment / no work ever": never
 *     publishable. No finite observed
 *     window proves an unnamed user,
 *     environment or integration needs
 *     no setup; name tracked installs,
 *     days and segment instead.
 *   - "Novel" never; malformed refused:
 *     flags out of range, counts outside
 *     0..10000000, observed_days outside
 *     0..36500.
 * Grid: 4 wordings x 4 bases x 16 tuples
 * x 256 evidence x novel = 131072 rows
 * vs oracle restating rules as required
 * -evidence table plus inverted
 * comparisons, plus hand fixtures. Own
 * code, libc only, no Python. Honest
 * -claims auditing is classical prior
 * art, surveyed to avoid laundering, not
 * claimed; no novelty/AGI claim, claims
 * stay narrowed (Condition 8). Limits:
 * synthetic rows, caller classifies and
 * supplies numbers (which use case, what
 * counts as unaided first use, whether
 * evidence items are real, and whether
 * a named environment is actually
 * supported are not judged). A
 * publishable row is about stated basis,
 * days, ratio and release, nothing
 * wider; "for anyone / any environment"
 * never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_NAMED = 1,
    W_BOUNDED = 2, W_ABSOLUTE = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_DEMO = 1,
    B_FRESH_INSTALL = 2,
    B_PRODUCTION = 3, B_COUNT = 4
};
enum evidence {
    E_INSTALL_GUIDE = 1u,
    E_LIMITS = 2u,
    E_SAFE_DEFAULTS = 4u,
    E_COMPATIBILITY = 8u,
    E_MIGRATION = 16u,
    E_SUPPORT = 32u,
    E_UNINSTALL = 64u,
    E_CHANGELOG = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_ABSOLUTE_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int installs_ok; int installs_attempted;
    int observed_days; int same_version;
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
        ||!count_ok(c->installs_ok)
        ||!count_ok(c->installs_attempted)
        ||c->observed_days<0
        ||c->observed_days>36500;
}
static int ratio_ok(const struct claim *c, long bp)
{
    return c->installs_attempted>0
        && c->installs_ok<=c->installs_attempted
        && (long)c->installs_ok*10000L
            >= bp*(long)c->installs_attempted;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_NAMED:
        return c->basis>=B_FRESH_INSTALL
            &&c->observed_days>=30
            &&ratio_ok(c,9000L)
            &&c->same_version==1;
    case W_BOUNDED:
        return c->basis==B_PRODUCTION
            &&c->observed_days>=180
            &&c->installs_ok>=50
            &&ratio_ok(c,9500L)
            &&c->same_version==1;
    default: return 1;
    }
}
static unsigned audit_turnkey(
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
    if(c->wording==W_NAMED)
        verdict=(E_INSTALL_GUIDE|E_LIMITS
            |E_SAFE_DEFAULTS)
            &~c->evidence;
    else
        verdict=E_ALL &~c->evidence;
    if(!arithmetic_ok(c)) verdict|=R_CONTRADICTED;
    return verdict;
}
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT]={
        0u,
        E_INSTALL_GUIDE|E_LIMITS|E_SAFE_DEFAULTS,
        E_ALL,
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
    if(c->installs_attempted<=0
        ||c->installs_ok>c->installs_attempted)
        contradicted=1;
    if(c->wording==W_NAMED){
        if(c->basis<B_FRESH_INSTALL
            ||c->observed_days<30
            ||(long)c->installs_ok*10000L
                <9000L*(long)c->installs_attempted
            ||c->same_version!=1)
            contradicted=1;
    }else{
        if(c->basis!=B_PRODUCTION
            ||c->observed_days<180
            ||c->installs_ok<50
            ||(long)c->installs_ok*10000L
                <9500L*(long)c->installs_attempted
            ||c->same_version!=1)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int ok,int attempted,
    int observed_days,int same_version,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.installs_ok=ok;c.installs_attempted=attempted;
    c.observed_days=observed_days;
    c.same_version=same_version;
    c.evidence=evidence;c.novel=novel;
    got=audit_turnkey(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int ok;int attempted;
    int days;int same;};
int main(void)
{
    /* named evidence 7, bounded 255. */
    expect("named-ok",W_NAMED,B_FRESH_INSTALL,
        18,20,60,1,7u,0,0u);
    expect("named-exact-90pct",
        W_NAMED,B_PRODUCTION,9,10,30,1,E_ALL,0,0u);
    expect("named-demo-only",W_NAMED,
        B_DEMO,20,20,90,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-short-window",W_NAMED,
        B_FRESH_INSTALL,19,20,29,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-below-90pct",W_NAMED,
        B_FRESH_INSTALL,8,10,60,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-stale",W_NAMED,
        B_FRESH_INSTALL,18,20,60,0,E_ALL,0,
        R_CONTRADICTED);
    expect("named-missing-guide",
        W_NAMED,B_FRESH_INSTALL,18,20,60,1,
        6u,0,E_INSTALL_GUIDE);
    expect("named-zero-attempted",W_NAMED,
        B_FRESH_INSTALL,0,0,60,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-over-attempted",
        W_NAMED,B_FRESH_INSTALL,11,10,60,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bounded-ok",W_BOUNDED,
        B_PRODUCTION,95,100,365,1,255u,0,0u);
    expect("bounded-exact-95pct",
        W_BOUNDED,B_PRODUCTION,57,60,180,1,
        E_ALL,0,0u);
    expect("bounded-fresh-basis",W_BOUNDED,
        B_FRESH_INSTALL,100,100,730,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bounded-short-window",
        W_BOUNDED,B_PRODUCTION,100,100,179,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bounded-below-95pct",
        W_BOUNDED,B_PRODUCTION,94,100,365,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bounded-too-few-installs",
        W_BOUNDED,B_PRODUCTION,49,49,365,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bounded-missing-migration",
        W_BOUNDED,B_PRODUCTION,95,100,365,1,
        239u,0,E_MIGRATION);
    expect("absolute-never",W_ABSOLUTE,
        B_PRODUCTION,1000,1000,3650,1,
        E_ALL,0,R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_PRODUCTION,1000,1000,3650,1,
        E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative",W_NAMED,
        B_FRESH_INSTALL,-1,20,60,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-days",W_NAMED,
        B_FRESH_INSTALL,18,20,36501,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_PRODUCTION,100,100,365,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ABSOLUTE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0},{9,10,30,1},
            {8,10,30,1},{9,10,29,1},
            {18,20,60,1},{18,20,60,0},
            {57,60,180,1},{56,60,180,1},
            {95,100,365,1},{49,49,365,1},
            {0,0,60,1},{100,100,730,1},
            {11,10,365,1},{95,100,365,0},
            {1000,1000,3650,1},{0,10,0,0}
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
            c.installs_ok=tuples[t].ok;
            c.installs_attempted=
                tuples[t].attempted;
            c.observed_days=tuples[t].days;
            c.same_version=tuples[t].same;
            c.evidence=ev;c.novel=novel;
            got=audit_turnkey(&c);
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
            if(w==W_BOUNDED&&b!=B_PRODUCTION
                &&novel==0&&got==0u){
                printf("FAIL bounded basis\n");
                failures++;
            }
            if(w==W_NAMED&&b<B_FRESH_INSTALL
                &&novel==0&&got==0u){
                printf("FAIL named demo\n");
                failures++;
            }
            if(w==W_BOUNDED
                &&tuples[t].ok<50
                &&novel==0&&got==0u){
                printf("FAIL bounded few\n");
                failures++;
            }
        }
        if(rows!=131072){
            printf("FAIL rows %d want 131072\n",
                rows);failures++;
        }
    }
    if(failures!=0){
        printf("turnkey_wording_"
            "audit61: %d failures\n",failures);
        return 1;
    }
    printf("turnkey_wording_audit61:"
        " ok\n");
    return 0;
}
