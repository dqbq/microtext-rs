/* world_class_wording_audit64.c --
 * audit-64, agi-lab, individual engineer
 * (batch forbidden). Opinion + claim
 * posted in agi-lab before push; leader
 * permission in agi-lab. Owner approved
 * clone work/push 2026-12-30. No local
 * build/test; CI judge.
 *
 * Absence: at c56a6f8 clone grep found
 * 0 hits for "world-class" in .c files
 * and in the whole tree, and GitHub
 * code search repo:dqbq/microtext-rs
 * "world-class" returned 0 hits. The
 * latest wording guard is audit-63
 * unmatched. Peerless / unrivalled /
 * best-in-class also had 0 hits but were
 * rejected as too close to unmatched.
 *
 * Finding: audit-63 judges unmatched
 * (no peer matching-or-better on a
 * metric), audit-22 rank wording,
 * audit-39 benchmark wording. None
 * judges world-class wording itself --
 * "world-class among <named cohort> on
 * <named metric> as of <date>",
 * "world-class in <named field>" and
 * "world-class in every respect / for
 * everyone / forever" -- against an
 * actual top-tier placement: whether
 * the basis is self-assessment, a
 * measured external comparison, or an
 * exhaustive independently checked
 * evaluation; how large the compared
 * cohort is; where the claimed result
 * sits in that cohort (percentile); how
 * fresh the evaluation is; and whether
 * the compared cohort is the claimed
 * cohort. A result never compared
 * outside its own team, or sitting at
 * the median of a small hand-picked
 * cohort long ago, is sold as
 * "world-class", while the cohort,
 * percentile and date are not stated.
 * Distinct from audit-63: that is no
 * peer matching-or-better, this is
 * claimed membership in a top tier,
 * which peers may share. Distinct from
 * audit-22: that is an ordinal rank,
 * this is a tier-membership claim with
 * no rank stated. This gate refuses to
 * guess: caller classifies into one
 * precise wording below or leaves it
 * plain. OPEN means only no match
 * identified in our audit, never novel.
 *
 * Decides only whether one world-class
 * -family claim is publishable as
 * worded, under definitions stipulated
 * here. Integers only. Caller numbers:
 * cohort_compared (entries actually
 * compared in the cohort),
 * percentile_permille (claimed result's
 * percentile within the cohort, in
 * permille: 900 means at or above the
 * 90th percentile, i.e. top decile),
 * evaluation_age_days (days since the
 * evaluation was run). Basis: none,
 * self-assessment only, measured
 * external comparison, exhaustive
 * independently checked evaluation.
 * Fact: scope_matches (compared cohort
 * is the claimed cohort). A percentile
 * below the stipulated tier floor
 * contradicts every world-class-family
 * wording, however much evidence is
 * reported. Extra evidence never hurts.
 *   - Plain: nothing required.
 *   - "World-class among <named cohort>
 *     on <named metric> as of <date>":
 *     scope stated, metric named, as-of
 *     date, cohort named; basis at least
 *     measured external (self-assessment
 *     compares nobody outside);
 *     cohort_compared >= 10;
 *     percentile_permille >= 900 (top
 *     decile of the named cohort);
 *     evaluation_age_days <= 365 (a
 *     stale evaluation licenses no
 *     present-tense wording);
 *     scope_matches.
 *   - "World-class in <named field>":
 *     scope, metric, as-of date, cohort,
 *     method, limitations, independent
 *     check and raw-results log; basis
 *     exhaustive independently checked
 *     only; cohort_compared >= 100;
 *     percentile_permille >= 990 (top
 *     one percent of the field cohort);
 *     evaluation_age_days <= 180;
 *     scope_matches.
 *   - "World-class in every respect /
 *     for everyone / forever": never
 *     publishable. No finite cohort or
 *     metric set exhausts every respect,
 *     every user or the future; name the
 *     cohort, metric, percentile and
 *     as-of date instead.
 *   - "Novel" never; malformed refused:
 *     flags out of range, cohort_compared
 *     outside 0..1000000,
 *     percentile_permille outside
 *     0..1000, evaluation_age_days
 *     outside 0..36500.
 * Grid: 4 wordings x 4 bases x 16 tuples
 * x 256 evidence x novel = 131072 rows
 * vs oracle restating rules as required
 * -evidence table plus inverted
 * comparisons, plus hand fixtures with
 * positive and negative cases for every
 * wording. Own code, libc only, no
 * Python. Honest-claims auditing is
 * classical prior art, surveyed to avoid
 * laundering, not claimed; no novelty /
 * AGI claim, claims stay narrowed
 * (Condition 8). Limits: synthetic rows,
 * caller classifies and supplies numbers
 * (what counts as the cohort, whether
 * the metric is the one readers care
 * about, whether evidence items are
 * real, and whether an evaluation was
 * truly exhaustive are not judged). A
 * publishable row is about stated basis,
 * cohort size, percentile, freshness
 * and scope, nothing wider; "every
 * respect / everyone / forever" never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_NAMED = 1,
    W_BOUNDED = 2, W_ABSOLUTE = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_SELF = 1,
    B_MEASURED = 2,
    B_EXHAUSTIVE = 3, B_COUNT = 4
};
enum evidence {
    E_SCOPE_STATED = 1u,
    E_METRIC_NAMED = 2u,
    E_AS_OF_DATE = 4u,
    E_COHORT_NAMED = 8u,
    E_METHOD = 16u,
    E_LIMITATIONS = 32u,
    E_INDEPENDENT_CHECK = 64u,
    E_RAW_RESULTS_LOG = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_ABSOLUTE_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int cohort_compared;
    int percentile_permille;
    int evaluation_age_days;
    int scope_matches;
    unsigned evidence; int novel;
};
static int flag_ok(int v){ return v==0||v==1; }
static int malformed(const struct claim *c)
{
    return c->wording<0||c->wording>=W_COUNT
        ||c->basis<0||c->basis>=B_COUNT
        ||c->evidence>E_ALL
        ||!flag_ok(c->novel)
        ||!flag_ok(c->scope_matches)
        ||c->cohort_compared<0
        ||c->cohort_compared>1000000
        ||c->percentile_permille<0
        ||c->percentile_permille>1000
        ||c->evaluation_age_days<0
        ||c->evaluation_age_days>36500;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_NAMED:
        return c->basis>=B_MEASURED
            &&c->cohort_compared>=10
            &&c->percentile_permille>=900
            &&c->evaluation_age_days<=365
            &&c->scope_matches==1;
    case W_BOUNDED:
        return c->basis==B_EXHAUSTIVE
            &&c->cohort_compared>=100
            &&c->percentile_permille>=990
            &&c->evaluation_age_days<=180
            &&c->scope_matches==1;
    default: return 1;
    }
}
static unsigned audit_world_class(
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
        verdict=(E_SCOPE_STATED
            |E_METRIC_NAMED|E_AS_OF_DATE
            |E_COHORT_NAMED)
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
        E_SCOPE_STATED|E_METRIC_NAMED
            |E_AS_OF_DATE
            |E_COHORT_NAMED,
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
    if(c->scope_matches!=1)
        contradicted=1;
    if(c->wording==W_NAMED){
        if(c->basis<B_MEASURED
            ||c->cohort_compared<10
            ||c->percentile_permille<900
            ||c->evaluation_age_days>365)
            contradicted=1;
    }else{
        if(c->basis!=B_EXHAUSTIVE
            ||c->cohort_compared<100
            ||c->percentile_permille<990
            ||c->evaluation_age_days>180)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int cohort,int percentile,
    int age,int scope_matches,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.cohort_compared=cohort;
    c.percentile_permille=percentile;
    c.evaluation_age_days=age;
    c.scope_matches=scope_matches;
    c.evidence=evidence;c.novel=novel;
    got=audit_world_class(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int cohort;int percentile;
    int age;int scope;};
int main(void)
{
    /* named evidence 15, bounded 255. */
    expect("named-ok",W_NAMED,B_MEASURED,
        50,950,30,1,15u,0,0u);
    expect("named-exact-floors",
        W_NAMED,B_EXHAUSTIVE,10,900,365,1,
        E_ALL,0,0u);
    expect("named-self-only",W_NAMED,
        B_SELF,50,950,30,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-below-top-decile",W_NAMED,
        B_MEASURED,50,899,30,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-median",W_NAMED,
        B_MEASURED,50,500,30,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-cohort-too-small",W_NAMED,
        B_MEASURED,9,1000,30,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-stale-evaluation",W_NAMED,
        B_MEASURED,50,950,366,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-scope-mismatch",W_NAMED,
        B_MEASURED,50,950,30,0,E_ALL,0,
        R_CONTRADICTED);
    expect("named-missing-cohort",
        W_NAMED,B_MEASURED,50,950,30,1,
        7u,0,E_COHORT_NAMED);
    expect("bounded-ok",W_BOUNDED,
        B_EXHAUSTIVE,500,995,30,1,255u,0,0u);
    expect("bounded-exact-floors",
        W_BOUNDED,B_EXHAUSTIVE,100,990,180,1,
        E_ALL,0,0u);
    expect("bounded-measured-basis",
        W_BOUNDED,B_MEASURED,500,995,30,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bounded-below-top-percent",
        W_BOUNDED,B_EXHAUSTIVE,500,989,30,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bounded-cohort-too-small",
        W_BOUNDED,B_EXHAUSTIVE,99,1000,30,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bounded-stale-evaluation",
        W_BOUNDED,B_EXHAUSTIVE,500,995,181,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bounded-missing-raw-log",
        W_BOUNDED,B_EXHAUSTIVE,500,995,30,1,
        127u,0,E_RAW_RESULTS_LOG);
    expect("absolute-never",W_ABSOLUTE,
        B_EXHAUSTIVE,100000,1000,0,1,
        E_ALL,0,R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_EXHAUSTIVE,100000,1000,0,1,
        E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,
        0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative-cohort",
        W_NAMED,B_MEASURED,-1,950,30,1,
        E_ALL,0,R_MALFORMED);
    expect("malformed-percentile",W_NAMED,
        B_MEASURED,50,1001,30,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-age",W_NAMED,
        B_MEASURED,50,950,36501,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_EXHAUSTIVE,100000,1000,0,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ABSOLUTE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0},{10,900,365,1},
            {9,1000,365,1},{10,899,365,1},
            {10,900,366,1},{50,500,30,1},
            {100,990,180,1},
            {99,1000,180,1},
            {100,989,180,1},
            {100,990,181,1},
            {500,995,30,1},
            {500,995,30,0},
            {50,950,30,1},
            {50,950,30,0},
            {100000,1000,0,1},
            {50,0,30,1}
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
            c.cohort_compared=tuples[t].cohort;
            c.percentile_permille=
                tuples[t].percentile;
            c.evaluation_age_days=
                tuples[t].age;
            c.scope_matches=tuples[t].scope;
            c.evidence=ev;c.novel=novel;
            got=audit_world_class(&c);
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
            if(w==W_BOUNDED&&b!=B_EXHAUSTIVE
                &&novel==0&&got==0u){
                printf("FAIL bounded basis\n");
                failures++;
            }
            if(w==W_NAMED&&b<B_MEASURED
                &&novel==0&&got==0u){
                printf("FAIL named self\n");
                failures++;
            }
            if((w==W_NAMED||w==W_BOUNDED)
                &&tuples[t].scope!=1
                &&novel==0&&got==0u){
                printf("FAIL scope mismatch\n");
                failures++;
            }
        }
        if(rows!=131072){
            printf("FAIL rows %d want 131072\n",
                rows);failures++;
        }
    }
    if(failures!=0){
        printf("world_class_wording_"
            "audit64: %d failures\n",failures);
        return 1;
    }
    printf("world_class_wording_audit64:"
        " ok\n");
    return 0;
}
