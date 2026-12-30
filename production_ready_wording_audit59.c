/* production_ready_wording_audit59.c --
 * audit-59, agi-lab, individual engineer
 * (batch forbidden). Opinion/claim posted
 * in agi-lab before this file; leader
 * permission noted. Owner approved clone
 * work/push 2026-12-30. No local
 * build/test; GitHub CI is the judge.
 *
 * Finding: audit-58 judges future-proof
 * wording, audit-57 bulletproof, audit-56
 * magical, audit-55 delightful, audit-54
 * foolproof, audit-53 effortless, audit-52
 * seamless, audit-51 flawless, audit-50
 * efficiency, audit-49 robustness,
 * audit-48 accuracy, audit-47 security,
 * audit-46 portability, audit-45
 * reliability (uptime), audit-40 hype
 * (incl. revolutionary/breakthrough, so
 * that boundary is NOT repeated here),
 * audit-30 maturity stage. None judges
 * production-ready wording itself --
 * "pilot-ready", "production-ready for a
 * named workload" and "production-ready
 * for anything / zero-ops / never needs
 * operations" -- against tracked
 * operation: whether the basis is a demo,
 * tracked staging, or tracked production;
 * how many days were observed; successful
 * deploys over all attempted deploys;
 * and whether the latest observed release
 * is the release claimed. A demo that ran
 * once is sold as "production-ready"; the
 * named workload, limits and exclusions
 * are dropped; no rollback, backup-restore
 * test, monitoring or oncall exists.
 * Distinct from audit-30: maturity is the
 * stage of a result, this is operational
 * readiness of a deployment. Distinct
 * from audit-45: uptime is availability
 * over a window, this is deploy success
 * plus operational evidence over observed
 * days. Distinct from audit-47 security
 * and audit-44 scalability: those judge
 * their own wording; a security review
 * and a load test appear here only as
 * required evidence items, not as the
 * claim. Absence: grep over *.c on
 * dqbq/microtext-rs main at b35b2ed
 * returned 0 hits for "production-ready".
 * This gate refuses to guess: caller
 * classifies into one precise wording
 * below or leaves it plain. OPEN means
 * only no match identified in our audit,
 * never novel.
 *
 * Decides only whether one production
 * -ready-family claim is publishable as
 * worded, under definitions stipulated
 * here. Integers only; ratios in basis
 * points by cross-multiplication, no
 * floating point. Caller numbers:
 * deploys_ok (deploys completed without
 * rollback or manual rescue),
 * deploys_attempted (all comparable
 * attempted deploys), observed_days.
 * Basis: none, demo/local only, tracked
 * staging, tracked production. Fact:
 * same_version (latest observed release
 * is the claimed release). Summary
 * consistency: attempted must be positive
 * and ok must not exceed attempted for
 * any production-ready-family wording.
 * Extra evidence never hurts.
 *   - Plain: nothing required.
 *   - "Pilot-ready / ready for a named
 *     pilot": runbook, monitoring,
 *     limits (named workload bounds and
 *     exclusions); basis at least tracked
 *     staging (a demo tracks nothing);
 *     observed_days >= 7;
 *     deploys_ok/attempted >= 90%;
 *     same release.
 *   - "Production-ready for <named
 *     workload>": runbook, rollback,
 *     monitoring/alerting,
 *     backup-restore-tested, security
 *     -review, load-test, oncall/support,
 *     limits; basis tracked production
 *     only (staging success is not
 *     production operation);
 *     observed_days >= 90;
 *     deploys_ok/attempted >= 99%;
 *     same release.
 *   - "Production-ready for anything /
 *     zero-ops / never needs operations":
 *     never publishable. No finite
 *     observed window proves an unnamed
 *     workload, scale or failure class
 *     needs no operations; name tracked
 *     deploys, days and workload instead.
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
 * supplies numbers (which workload,
 * what counts as a successful deploy,
 * traffic representativeness, incident
 * severity and whether evidence items
 * are real are not judged). A
 * publishable row is about stated basis,
 * days, ratio and release, nothing
 * wider; "for anything / zero-ops"
 * never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_PILOT = 1,
    W_PRODUCTION = 2, W_ABSOLUTE = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_DEMO = 1,
    B_STAGING = 2, B_PRODUCTION = 3,
    B_COUNT = 4
};
enum evidence {
    E_RUNBOOK = 1u,
    E_ROLLBACK = 2u,
    E_MONITORING = 4u,
    E_BACKUP_RESTORE = 8u,
    E_SECURITY_REVIEW = 16u,
    E_LOAD_TEST = 32u,
    E_ONCALL = 64u,
    E_LIMITS = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_ABSOLUTE_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int deploys_ok; int deploys_attempted;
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
        ||!count_ok(c->deploys_ok)
        ||!count_ok(c->deploys_attempted)
        ||c->observed_days<0
        ||c->observed_days>36500;
}
static int ratio_ok(const struct claim *c, long bp)
{
    return c->deploys_attempted>0
        && c->deploys_ok<=c->deploys_attempted
        && (long)c->deploys_ok*10000L
            >= bp*(long)c->deploys_attempted;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_PILOT:
        return c->basis>=B_STAGING
            &&c->observed_days>=7
            &&ratio_ok(c,9000L)
            &&c->same_version==1;
    case W_PRODUCTION:
        return c->basis==B_PRODUCTION
            &&c->observed_days>=90
            &&ratio_ok(c,9900L)
            &&c->same_version==1;
    default: return 1;
    }
}
static unsigned audit_production_ready(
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
    if(c->wording==W_PILOT)
        verdict=(E_RUNBOOK|E_MONITORING
            |E_LIMITS) &~c->evidence;
    else
        verdict=E_ALL &~c->evidence;
    if(!arithmetic_ok(c)) verdict|=R_CONTRADICTED;
    return verdict;
}
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT]={
        0u,
        E_RUNBOOK|E_MONITORING|E_LIMITS,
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
    if(c->deploys_attempted<=0
        ||c->deploys_ok>c->deploys_attempted)
        contradicted=1;
    if(c->wording==W_PILOT){
        if(c->basis<B_STAGING
            ||c->observed_days<7
            ||(long)c->deploys_ok*10000L
                <9000L*(long)c->deploys_attempted
            ||c->same_version!=1)
            contradicted=1;
    }else{
        if(c->basis!=B_PRODUCTION
            ||c->observed_days<90
            ||(long)c->deploys_ok*10000L
                <9900L*(long)c->deploys_attempted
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
    c.deploys_ok=ok;c.deploys_attempted=attempted;
    c.observed_days=observed_days;
    c.same_version=same_version;
    c.evidence=evidence;c.novel=novel;
    got=audit_production_ready(&c);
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
    /* pilot evidence 133, production 255. */
    expect("pilot-ok",W_PILOT,B_STAGING,
        95,100,7,1,133u,0,0u);
    expect("pilot-exact-90pct",W_PILOT,
        B_PRODUCTION,90,100,30,1,E_ALL,0,0u);
    expect("pilot-demo-only",W_PILOT,
        B_DEMO,100,100,60,1,E_ALL,0,
        R_CONTRADICTED);
    expect("pilot-short-window",W_PILOT,
        B_STAGING,98,100,6,1,E_ALL,0,
        R_CONTRADICTED);
    expect("pilot-below-90pct",W_PILOT,
        B_STAGING,89,100,30,1,E_ALL,0,
        R_CONTRADICTED);
    expect("pilot-stale",W_PILOT,
        B_STAGING,95,100,30,0,E_ALL,0,
        R_CONTRADICTED);
    expect("pilot-missing-limits",
        W_PILOT,B_STAGING,95,100,7,1,5u,0,
        E_LIMITS);
    expect("pilot-zero-attempted",W_PILOT,
        B_STAGING,0,0,30,1,E_ALL,0,
        R_CONTRADICTED);
    expect("pilot-over-attempted",
        W_PILOT,B_STAGING,101,100,30,1,
        E_ALL,0,R_CONTRADICTED);
    expect("production-ok",W_PRODUCTION,
        B_PRODUCTION,995,1000,180,1,255u,0,0u);
    expect("production-exact-99pct",
        W_PRODUCTION,B_PRODUCTION,990,1000,90,1,
        E_ALL,0,0u);
    expect("production-staging-basis",
        W_PRODUCTION,B_STAGING,1000,1000,365,1,
        E_ALL,0,R_CONTRADICTED);
    expect("production-short-window",
        W_PRODUCTION,B_PRODUCTION,1000,1000,89,1,
        E_ALL,0,R_CONTRADICTED);
    expect("production-below-99pct",
        W_PRODUCTION,B_PRODUCTION,989,1000,180,1,
        E_ALL,0,R_CONTRADICTED);
    expect("production-missing-rollback",
        W_PRODUCTION,B_PRODUCTION,995,1000,180,1,
        253u,0,E_ROLLBACK);
    expect("absolute-never",W_ABSOLUTE,
        B_PRODUCTION,1000000,1000000,3650,1,
        E_ALL,0,R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_PRODUCTION,1000000,1000000,3650,1,
        E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative",W_PILOT,
        B_STAGING,-1,100,30,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-days",W_PILOT,
        B_STAGING,95,100,36501,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_PRODUCTION,1000,1000,180,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ABSOLUTE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0},{90,100,7,1},
            {89,100,7,1},{95,100,6,1},
            {95,100,7,1},{95,100,30,0},
            {990,1000,90,1},{989,1000,90,1},
            {995,1000,180,1},
            {1000,1000,89,1},
            {0,0,30,1},{1000,1000,365,1},
            {101,100,30,1},{995,1000,180,0},
            {1000000,1000000,3650,1},{0,100,0,0}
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
            c.deploys_ok=tuples[t].ok;
            c.deploys_attempted=
                tuples[t].attempted;
            c.observed_days=tuples[t].days;
            c.same_version=tuples[t].same;
            c.evidence=ev;c.novel=novel;
            got=audit_production_ready(&c);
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
            if(w==W_PRODUCTION&&b!=B_PRODUCTION
                &&novel==0&&got==0u){
                printf("FAIL production staging\n");
                failures++;
            }
            if(w==W_PILOT&&b<B_STAGING
                &&novel==0&&got==0u){
                printf("FAIL pilot demo\n");
                failures++;
            }
        }
        if(rows!=131072){
            printf("FAIL rows %d want 131072\n",
                rows);failures++;
        }
    }
    if(failures!=0){
        printf("production_ready_wording_"
            "audit59: %d failures\n",failures);
        return 1;
    }
    printf("production_ready_wording_audit59:"
        " ok\n");
    return 0;
}
