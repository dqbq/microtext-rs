/* enterprise_ready_wording_audit60.c --
 * audit-60, agi-lab, individual engineer
 * (batch forbidden). Opinion/claim posted
 * in agi-lab before this file; leader
 * permission noted. Owner approved clone
 * work/push 2026-12-30. No local
 * build/test; GitHub CI is the judge.
 *
 * Finding: audit-59 judges production
 * -ready wording (operational readiness
 * of a deployment), audit-58 future
 * -proof, audit-57 bulletproof, audit-47
 * security, audit-46 portability,
 * audit-45 reliability (uptime),
 * audit-40 hype, audit-30 maturity
 * stage. None judges enterprise-ready
 * wording itself -- "ready for a named
 * enterprise pilot", "enterprise-ready
 * for a named segment / deployment
 * model" and "enterprise-ready for any
 * enterprise / any compliance regime /
 * passes every procurement" -- against
 * tracked organisational adoption:
 * whether the basis is a demo, tracked
 * non-enterprise production, or tracked
 * enterprise production; how many days
 * were observed; organisations that
 * completed rollout over all comparable
 * attempted rollouts; and whether the
 * latest observed release is the release
 * claimed. A landing page with an SSO
 * logo is sold as "enterprise-ready";
 * no RBAC/audit-log export, data
 * -residency/DPA, support SLA,
 * accessibility statement or named
 * exclusions exist, and no enterprise
 * has ever completed a rollout.
 * Distinct from audit-59: that is
 * whether a deployment can be operated,
 * this is whether an organisation can
 * adopt, govern and procure it.
 * Distinct from audit-47 security and
 * audit-46 portability: those judge
 * their own wording; a security review
 * appears here only as a required
 * evidence item, not as the claim.
 * Absence: grep over *.c on
 * dqbq/microtext-rs main at 3ed5b18
 * returned 0 hits for
 * "enterprise-ready" and 0 for
 * "enterprise_ready". This gate refuses
 * to guess: caller classifies into one
 * precise wording below or leaves it
 * plain. OPEN means only no match
 * identified in our audit, never novel.
 *
 * Decides only whether one enterprise
 * -ready-family claim is publishable as
 * worded, under definitions stipulated
 * here. Integers only; ratios in basis
 * points by cross-multiplication, no
 * floating point. Caller numbers:
 * orgs_ok (organisations that completed
 * rollout and stayed), orgs_attempted
 * (all comparable attempted rollouts),
 * observed_days. Basis: none,
 * demo/local only, tracked
 * non-enterprise production, tracked
 * enterprise production. Fact:
 * same_version (latest observed release
 * is the claimed release). Summary
 * consistency: attempted must be
 * positive and ok must not exceed
 * attempted for any enterprise-ready
 * -family wording. Extra evidence
 * never hurts.
 *   - Plain: nothing required.
 *   - "Ready for a named enterprise
 *     pilot": SSO, RBAC/audit-log,
 *     support SLA, limits (named segment,
 *     deployment model and exclusions);
 *     basis at least tracked
 *     non-enterprise production (a demo
 *     tracks nothing); observed_days
 *     >= 30; orgs_ok/attempted >= 90%;
 *     same release.
 *   - "Enterprise-ready for <named
 *     segment / deployment model>": SSO,
 *     RBAC/audit-log, data-residency/DPA,
 *     support SLA, security-review,
 *     accessibility, admin controls
 *     (provisioning/retention), limits;
 *     basis tracked enterprise production
 *     only (non-enterprise adoption is
 *     not enterprise adoption);
 *     observed_days >= 180;
 *     orgs_ok >= 10 (one happy logo is
 *     not a segment);
 *     orgs_ok/attempted >= 95%;
 *     same release.
 *   - "Enterprise-ready for any
 *     enterprise / any compliance regime
 *     / passes every procurement": never
 *     publishable. No finite observed
 *     window proves an unnamed
 *     organisation, regulator or
 *     procurement process will accept it;
 *     name tracked rollouts, days and
 *     segment instead.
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
 * supplies numbers (which segment, what
 * counts as a completed rollout, whether
 * evidence items are real, and whether
 * a named compliance regime is actually
 * met are not judged). A publishable
 * row is about stated basis, days,
 * ratio and release, nothing wider;
 * "for any enterprise / any compliance
 * regime" never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_PILOT = 1,
    W_ENTERPRISE = 2, W_ABSOLUTE = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_DEMO = 1,
    B_NON_ENTERPRISE = 2,
    B_ENTERPRISE = 3, B_COUNT = 4
};
enum evidence {
    E_SSO = 1u,
    E_RBAC_AUDIT = 2u,
    E_DATA_RESIDENCY = 4u,
    E_SUPPORT_SLA = 8u,
    E_SECURITY_REVIEW = 16u,
    E_ACCESSIBILITY = 32u,
    E_ADMIN_CONTROLS = 64u,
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
    int orgs_ok; int orgs_attempted;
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
        ||!count_ok(c->orgs_ok)
        ||!count_ok(c->orgs_attempted)
        ||c->observed_days<0
        ||c->observed_days>36500;
}
static int ratio_ok(const struct claim *c, long bp)
{
    return c->orgs_attempted>0
        && c->orgs_ok<=c->orgs_attempted
        && (long)c->orgs_ok*10000L
            >= bp*(long)c->orgs_attempted;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_PILOT:
        return c->basis>=B_NON_ENTERPRISE
            &&c->observed_days>=30
            &&ratio_ok(c,9000L)
            &&c->same_version==1;
    case W_ENTERPRISE:
        return c->basis==B_ENTERPRISE
            &&c->observed_days>=180
            &&c->orgs_ok>=10
            &&ratio_ok(c,9500L)
            &&c->same_version==1;
    default: return 1;
    }
}
static unsigned audit_enterprise_ready(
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
        verdict=(E_SSO|E_RBAC_AUDIT
            |E_SUPPORT_SLA|E_LIMITS)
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
        E_SSO|E_RBAC_AUDIT|E_SUPPORT_SLA|E_LIMITS,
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
    if(c->orgs_attempted<=0
        ||c->orgs_ok>c->orgs_attempted)
        contradicted=1;
    if(c->wording==W_PILOT){
        if(c->basis<B_NON_ENTERPRISE
            ||c->observed_days<30
            ||(long)c->orgs_ok*10000L
                <9000L*(long)c->orgs_attempted
            ||c->same_version!=1)
            contradicted=1;
    }else{
        if(c->basis!=B_ENTERPRISE
            ||c->observed_days<180
            ||c->orgs_ok<10
            ||(long)c->orgs_ok*10000L
                <9500L*(long)c->orgs_attempted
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
    c.orgs_ok=ok;c.orgs_attempted=attempted;
    c.observed_days=observed_days;
    c.same_version=same_version;
    c.evidence=evidence;c.novel=novel;
    got=audit_enterprise_ready(&c);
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
    /* pilot evidence 139, enterprise 255. */
    expect("pilot-ok",W_PILOT,B_NON_ENTERPRISE,
        18,20,60,1,139u,0,0u);
    expect("pilot-exact-90pct",W_PILOT,
        B_ENTERPRISE,9,10,30,1,E_ALL,0,0u);
    expect("pilot-demo-only",W_PILOT,
        B_DEMO,20,20,90,1,E_ALL,0,
        R_CONTRADICTED);
    expect("pilot-short-window",W_PILOT,
        B_NON_ENTERPRISE,19,20,29,1,E_ALL,0,
        R_CONTRADICTED);
    expect("pilot-below-90pct",W_PILOT,
        B_NON_ENTERPRISE,8,10,60,1,E_ALL,0,
        R_CONTRADICTED);
    expect("pilot-stale",W_PILOT,
        B_NON_ENTERPRISE,18,20,60,0,E_ALL,0,
        R_CONTRADICTED);
    expect("pilot-missing-sso",
        W_PILOT,B_NON_ENTERPRISE,18,20,60,1,
        138u,0,E_SSO);
    expect("pilot-zero-attempted",W_PILOT,
        B_NON_ENTERPRISE,0,0,60,1,E_ALL,0,
        R_CONTRADICTED);
    expect("pilot-over-attempted",
        W_PILOT,B_NON_ENTERPRISE,11,10,60,1,
        E_ALL,0,R_CONTRADICTED);
    expect("enterprise-ok",W_ENTERPRISE,
        B_ENTERPRISE,95,100,365,1,255u,0,0u);
    expect("enterprise-exact-95pct",
        W_ENTERPRISE,B_ENTERPRISE,19,20,180,1,
        E_ALL,0,0u);
    expect("enterprise-nonenterprise-basis",
        W_ENTERPRISE,B_NON_ENTERPRISE,
        100,100,730,1,E_ALL,0,R_CONTRADICTED);
    expect("enterprise-short-window",
        W_ENTERPRISE,B_ENTERPRISE,100,100,179,1,
        E_ALL,0,R_CONTRADICTED);
    expect("enterprise-below-95pct",
        W_ENTERPRISE,B_ENTERPRISE,18,20,365,1,
        E_ALL,0,R_CONTRADICTED);
    expect("enterprise-too-few-orgs",
        W_ENTERPRISE,B_ENTERPRISE,9,9,365,1,
        E_ALL,0,R_CONTRADICTED);
    expect("enterprise-missing-residency",
        W_ENTERPRISE,B_ENTERPRISE,95,100,365,1,
        251u,0,E_DATA_RESIDENCY);
    expect("absolute-never",W_ABSOLUTE,
        B_ENTERPRISE,1000,1000,3650,1,
        E_ALL,0,R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_ENTERPRISE,1000,1000,3650,1,
        E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative",W_PILOT,
        B_NON_ENTERPRISE,-1,20,60,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-days",W_PILOT,
        B_NON_ENTERPRISE,18,20,36501,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_ENTERPRISE,100,100,365,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ABSOLUTE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0},{9,10,30,1},
            {8,10,30,1},{9,10,29,1},
            {18,20,60,1},{18,20,60,0},
            {19,20,180,1},{18,20,180,1},
            {95,100,365,1},{9,9,365,1},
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
            c.orgs_ok=tuples[t].ok;
            c.orgs_attempted=
                tuples[t].attempted;
            c.observed_days=tuples[t].days;
            c.same_version=tuples[t].same;
            c.evidence=ev;c.novel=novel;
            got=audit_enterprise_ready(&c);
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
            if(w==W_ENTERPRISE&&b!=B_ENTERPRISE
                &&novel==0&&got==0u){
                printf("FAIL enterprise basis\n");
                failures++;
            }
            if(w==W_PILOT&&b<B_NON_ENTERPRISE
                &&novel==0&&got==0u){
                printf("FAIL pilot demo\n");
                failures++;
            }
            if(w==W_ENTERPRISE
                &&tuples[t].ok<10
                &&novel==0&&got==0u){
                printf("FAIL enterprise few orgs\n");
                failures++;
            }
        }
        if(rows!=131072){
            printf("FAIL rows %d want 131072\n",
                rows);failures++;
        }
    }
    if(failures!=0){
        printf("enterprise_ready_wording_"
            "audit60: %d failures\n",failures);
        return 1;
    }
    printf("enterprise_ready_wording_audit60:"
        " ok\n");
    return 0;
}
