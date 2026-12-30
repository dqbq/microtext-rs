/* futureproof_wording_audit58.c --
 * audit-58, agi-lab, individual engineer
 * (batch forbidden). Opinion/plan posted
 * in agi-lab before this file; leader
 * permission #3133 noted. Owner approved
 * clone work/push 2026-12-30. No local
 * build/test; GitHub CI is the judge.
 *
 * Finding: audit-57 judges bulletproof
 * wording (adversarial cases resisted),
 * audit-56 magical, audit-55 delightful,
 * audit-54 foolproof, audit-53 effortless,
 * audit-52 seamless, audit-51 flawless,
 * audit-50 efficiency, audit-49 robustness,
 * audit-48 accuracy, audit-47 security,
 * audit-46 portability. None judges
 * future-proof wording itself --
 * "upgrade-ready", "future-proof for a
 * named horizon and named change classes"
 * and "future-proof forever / never needs
 * changes / works with all future
 * versions" -- against tracked transitions
 * survived (upgrades, migrations, format
 * or dependency changes absorbed without
 * breaking callers or losing data) over
 * all comparable attempted transitions:
 * whether survival was merely a roadmap
 * intention, tracked for one transition,
 * or tracked across repeated transitions;
 * how long the named horizon is; the
 * survived/attempted ratio; and whether
 * the latest observed release is the
 * release claimed. A roadmap promise is
 * sold as "future-proof"; the horizon,
 * covered change classes and exclusions
 * are quietly dropped; one smooth upgrade
 * is sold as proof no future change can
 * break it. Distinct from audit-46:
 * portability is across platforms now,
 * future-proof is across changes later.
 * Distinct from audit-49 robustness and
 * audit-45 reliability by this stipulated
 * survived-transition denominator and
 * named-horizon requirement. Absence:
 * GitHub code search on dqbq/microtext-rs
 * main at dc7e0e8 returned 0 hits for
 * "future-proof" and 0 for "futureproof"
 * (search quota then exhausted; no
 * further search used). This gate refuses
 * to guess: caller classifies into one
 * precise wording below or leaves it
 * plain. OPEN means only no match
 * identified in our audit, never novel.
 *
 * Decides only whether one future-proof
 * -family claim is publishable as worded,
 * under definitions stipulated here.
 * Integers only; ratios in basis points
 * by cross-multiplication, no floating
 * point. Caller numbers: survived
 * (transitions absorbed without breaking
 * callers or losing data), attempted
 * (all comparable attempted transitions),
 * horizon_months (named horizon length).
 * Basis: none, roadmap/intention only,
 * tracked single transition, tracked
 * repeated transitions. Fact:
 * same_version (latest observed release
 * is the claimed release). Summary
 * consistency: attempted must be positive
 * and survived must not exceed attempted
 * for any future-proof-family wording.
 * Extra evidence never hurts.
 *   - Plain: nothing required.
 *   - "Upgrade-ready / migration-tested":
 *     change-classes, migration-evidence,
 *     version-pins; basis at least tracked
 *     single (a roadmap tracks nothing);
 *     horizon_months >= 6;
 *     survived/attempted >= 95%;
 *     same release.
 *   - "Future-proof for <named horizon
 *     and named change classes>":
 *     horizon-named, change-classes,
 *     migration-evidence, version-pins,
 *     exclusions (change classes NOT
 *     covered, named not hidden),
 *     deprecation-policy; basis tracked
 *     repeated only (one smooth upgrade
 *     can be a lucky change);
 *     horizon_months >= 24;
 *     survived/attempted >= 99%;
 *     same release.
 *   - "Future-proof forever / never needs
 *     changes / works with all future
 *     versions": never publishable. No
 *     finite survived count proves the
 *     next change cannot break it, and
 *     unattempted change classes are
 *     uncounted; name tracked survived,
 *     attempted, horizon instead.
 *   - "Novel" never; malformed refused:
 *     flags out of range, counts outside
 *     0..10000000, horizon_months outside
 *     0..1200.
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
 * supplies numbers (which change classes
 * matter, what counts as survived,
 * transition representativeness and
 * unlisted future changes beyond the
 * exclusions flag are not judged). A
 * publishable row is about stated basis,
 * horizon, ratio and release, nothing
 * wider; "future-proof forever" never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_UPGRADE_READY = 1,
    W_FUTUREPROOF = 2, W_ABSOLUTE = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_ROADMAP = 1,
    B_SINGLE = 2, B_REPEATED = 3,
    B_COUNT = 4
};
enum evidence {
    E_HORIZON_NAMED = 1u,
    E_CHANGE_CLASSES = 2u,
    E_MIGRATION_EVIDENCE = 4u,
    E_VERSION_PINS = 8u,
    E_EXCLUSIONS = 16u,
    E_DEPRECATION_POLICY = 32u,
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
    int survived; int attempted;
    int horizon_months; int same_version;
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
        ||!count_ok(c->survived)
        ||!count_ok(c->attempted)
        ||c->horizon_months<0
        ||c->horizon_months>1200;
}
static int ratio_ok(const struct claim *c, long bp)
{
    return c->attempted>0
        && c->survived<=c->attempted
        && (long)c->survived*10000L
            >= bp*(long)c->attempted;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_UPGRADE_READY:
        return c->basis>=B_SINGLE
            &&c->horizon_months>=6
            &&ratio_ok(c,9500L)
            &&c->same_version==1;
    case W_FUTUREPROOF:
        return c->basis==B_REPEATED
            &&c->horizon_months>=24
            &&ratio_ok(c,9900L)
            &&c->same_version==1;
    default: return 1;
    }
}
static unsigned audit_futureproof(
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
    if(c->wording==W_UPGRADE_READY)
        verdict=(E_CHANGE_CLASSES
            |E_MIGRATION_EVIDENCE|E_VERSION_PINS)
            &~c->evidence;
    else
        verdict=(E_HORIZON_NAMED
            |E_CHANGE_CLASSES
            |E_MIGRATION_EVIDENCE|E_VERSION_PINS
            |E_EXCLUSIONS|E_DEPRECATION_POLICY)
            &~c->evidence;
    if(!arithmetic_ok(c)) verdict|=R_CONTRADICTED;
    return verdict;
}
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT]={
        0u,
        E_CHANGE_CLASSES|E_MIGRATION_EVIDENCE
            |E_VERSION_PINS,
        E_HORIZON_NAMED|E_CHANGE_CLASSES
            |E_MIGRATION_EVIDENCE|E_VERSION_PINS
            |E_EXCLUSIONS|E_DEPRECATION_POLICY,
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
        ||c->survived>c->attempted)
        contradicted=1;
    if(c->wording==W_UPGRADE_READY){
        if(c->basis<B_SINGLE
            ||c->horizon_months<6
            ||(long)c->survived*10000L
                <9500L*(long)c->attempted
            ||c->same_version!=1)
            contradicted=1;
    }else{
        if(c->basis!=B_REPEATED
            ||c->horizon_months<24
            ||(long)c->survived*10000L
                <9900L*(long)c->attempted
            ||c->same_version!=1)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int survived,int attempted,
    int horizon_months,int same_version,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.survived=survived;c.attempted=attempted;
    c.horizon_months=horizon_months;
    c.same_version=same_version;
    c.evidence=evidence;c.novel=novel;
    got=audit_futureproof(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int survived;int attempted;
    int horizon;int same;};
int main(void)
{
    /* upgrade-ready evidence 14, bounded 63. */
    expect("upgrade-ok",W_UPGRADE_READY,B_SINGLE,
        960,1000,6,1,14u,0,0u);
    expect("upgrade-exact-95pct",W_UPGRADE_READY,
        B_REPEATED,950,1000,12,1,E_ALL,0,0u);
    expect("upgrade-roadmap-only",W_UPGRADE_READY,
        B_ROADMAP,1000,1000,60,1,E_ALL,0,
        R_CONTRADICTED);
    expect("upgrade-short-horizon",W_UPGRADE_READY,
        B_SINGLE,980,1000,5,1,E_ALL,0,
        R_CONTRADICTED);
    expect("upgrade-below-95pct",W_UPGRADE_READY,
        B_SINGLE,949,1000,12,1,E_ALL,0,
        R_CONTRADICTED);
    expect("upgrade-stale",W_UPGRADE_READY,
        B_SINGLE,960,1000,12,0,E_ALL,0,
        R_CONTRADICTED);
    expect("upgrade-missing-migration",
        W_UPGRADE_READY,B_SINGLE,960,1000,6,1,10u,0,
        E_MIGRATION_EVIDENCE);
    expect("upgrade-zero-attempted",W_UPGRADE_READY,
        B_SINGLE,0,0,12,1,E_ALL,0,
        R_CONTRADICTED);
    expect("upgrade-over-attempted",
        W_UPGRADE_READY,B_SINGLE,1001,1000,12,1,
        E_ALL,0,R_CONTRADICTED);
    expect("futureproof-ok",W_FUTUREPROOF,
        B_REPEATED,995,1000,36,1,63u,0,0u);
    expect("futureproof-exact-99pct",
        W_FUTUREPROOF,B_REPEATED,990,1000,24,1,
        E_ALL,0,0u);
    expect("futureproof-single-basis",
        W_FUTUREPROOF,B_SINGLE,1000,1000,60,1,
        E_ALL,0,R_CONTRADICTED);
    expect("futureproof-short-horizon",
        W_FUTUREPROOF,B_REPEATED,1000,1000,23,1,
        E_ALL,0,R_CONTRADICTED);
    expect("futureproof-below-99pct",
        W_FUTUREPROOF,B_REPEATED,989,1000,36,1,
        E_ALL,0,R_CONTRADICTED);
    expect("futureproof-missing-exclusions",
        W_FUTUREPROOF,B_REPEATED,995,1000,36,1,
        47u,0,E_EXCLUSIONS);
    expect("absolute-never",W_ABSOLUTE,
        B_REPEATED,1000000,1000000,600,1,E_ALL,0,
        R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_REPEATED,1000000,1000000,600,1,E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative",W_UPGRADE_READY,
        B_SINGLE,-1,1000,12,1,E_ALL,0,R_MALFORMED);
    expect("malformed-horizon",W_UPGRADE_READY,
        B_SINGLE,960,1000,1201,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_REPEATED,1000,1000,36,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ABSOLUTE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0},{950,1000,6,1},
            {949,1000,6,1},{960,1000,5,1},
            {960,1000,6,1},{960,1000,12,0},
            {990,1000,24,1},{989,1000,24,1},
            {995,1000,36,1},
            {1000,1000,23,1},
            {0,0,12,1},{1000,1000,60,1},
            {1001,1000,12,1},{995,1000,36,0},
            {1000000,1000000,600,1},{0,1000,0,0}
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
            c.survived=tuples[t].survived;
            c.attempted=tuples[t].attempted;
            c.horizon_months=tuples[t].horizon;
            c.same_version=tuples[t].same;
            c.evidence=ev;c.novel=novel;
            got=audit_futureproof(&c);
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
            if(w==W_FUTUREPROOF&&b!=B_REPEATED
                &&novel==0&&got==0u){
                printf("FAIL futureproof single\n");
                failures++;
            }
            if(w==W_UPGRADE_READY&&b<B_SINGLE
                &&novel==0&&got==0u){
                printf("FAIL upgrade roadmap\n");
                failures++;
            }
        }
        if(rows!=131072){
            printf("FAIL rows %d want 131072\n",
                rows);failures++;
        }
    }
    if(failures!=0){
        printf("futureproof_wording_audit58:"
            " %d failures\n",failures);
        return 1;
    }
    printf("futureproof_wording_audit58: ok\n");
    return 0;
}
