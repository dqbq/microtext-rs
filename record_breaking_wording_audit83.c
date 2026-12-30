/* record_breaking_wording_audit83.c --
 * audit-83, agi-lab, individual engineer
 * (batch forbidden). Claim + opinion
 * posted in agi-lab before push; leader
 * permission posted. Owner approved
 * clone work/push 2026-12-30. Held
 * audit-82 untouched. No local
 * build/test; CI judge.
 *
 * Absence: fresh clone head 0f0403c,
 * git grep -i returned 0 files for
 * "record-breaking" /
 * "record_breaking". Latest landed
 * wording guard is audit-81
 * chart-topping; held audit-82
 * untouched. This is a different claim
 * phrase, claimed as audit-83.
 *
 * Finding: audit-81 judges
 * chart-topping (chart position),
 * audit-80 fan-favorite (verified-fan
 * preference survey), audit-70
 * critically-acclaimed (independent
 * critics), audit-69 top-rated
 * (review-platform rating aggregate),
 * audit-68 best-in-class, audit-66
 * best-selling (units sold), audit-65
 * award-winning, audit-22 generic
 * rank wording (set/metric/date/ties).
 * None judges "record-breaking"
 * wording itself -- "record-breaking
 * <metric> in <scope> in <period>",
 * bare unqualified "record-breaking
 * <thing>", and "broke every record
 * ever / biggest record in history"
 * -- against basis (none, self-
 * reported internal tally, a self-
 * defined or narrowed category built
 * to be broken, or an independent
 * verified record registry / audited
 * measurement covering the claimed
 * scope), improvement over the prior
 * record, how long that prior record
 * had stood, record age, and
 * subject/scope match. Failure modes
 * are distinct: a first-ever entry
 * with no prior record sold as
 * breaking one, a category invented
 * last week so its record is days
 * old, a tie or a margin inside
 * rounding noise sold as breaking, a
 * self-reported tally nobody audited,
 * a different metric or scope than
 * the record cited, and a decades-old
 * record sold as current. Chart
 * position, units sold, a rating
 * average, a critic score, and fan
 * preference say nothing about a
 * prior record being surpassed. OPEN
 * means only no match identified in
 * our audit, never novel.
 *
 * Rules stipulated here, integers only.
 * Caller numbers:
 * improvement_permille (improvement
 * over the prior record in permille
 * of that record, direction already
 * resolved so higher is better for
 * the claimed metric; 0 = tie or no
 * improvement), prior_standing_years
 * (whole years the prior record had
 * stood; 0 = no prior record or it
 * stood under a year), record_age_days
 * (days since the record was set).
 * Basis short of independent verified
 * registry covering scope contradicts
 * every record-breaking wording.
 * Extra evidence never hurts.
 *   - Plain: nothing required.
 *   - Named "record-breaking <metric>
 *     in <scope> in <period>": metric,
 *     scope, previous-record, period
 *     evidence; basis independent
 *     verified registry only;
 *     improvement_permille >= 1;
 *     prior_standing_years >= 1;
 *     subject_matches, scope_matches.
 *     Age uncapped: period is stated.
 *   - Bare "record-breaking <thing>":
 *     all evidence (metric, scope,
 *     previous record, period,
 *     subject, method, independent
 *     check, record archive); basis
 *     independent verified registry
 *     only; improvement_permille >= 10;
 *     prior_standing_years >= 5;
 *     record_age_days <= 365;
 *     subject/scope match.
 *   - "Broke every record ever /
 *     biggest record in history":
 *     never.
 *   - "Novel" never; malformed refused:
 *     flags out of range,
 *     improvement_permille outside
 *     0..100000, prior_standing_years
 *     outside 0..1000, record_age_days
 *     outside 0..36500.
 * Grid: 4 wordings x 4 bases x 16
 * tuples x 256 evidence x novel =
 * 131072 rows vs oracle restating rules
 * as required-evidence table plus
 * inverted comparisons, plus hand
 * fixtures positive/negative per
 * wording. Atomic refusal: any refusal
 * bit makes verdict nonzero, never a
 * partial pass. Own code, libc only,
 * no Python. Honest-claims auditing is
 * classical prior art, not claimed; no
 * novelty / AGI claim (Condition 8).
 * Limits: synthetic rows; caller
 * classifies (registry independence,
 * category narrowing, measurement
 * direction and rounding, prior-record
 * identity, and evidence reality not
 * judged).
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_NAMED = 1,
    W_BOUNDED = 2, W_ABSOLUTE = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_SELF_REPORTED = 1,
    B_SELF_DEFINED_CATEGORY = 2,
    B_INDEPENDENT_REGISTRY = 3,
    B_COUNT = 4
};
enum evidence {
    E_METRIC = 1u,
    E_SCOPE = 2u,
    E_PREVIOUS_RECORD = 4u,
    E_PERIOD = 8u,
    E_SUBJECT = 16u,
    E_METHOD = 32u,
    E_INDEPENDENT_CHECK = 64u,
    E_RECORD_ARCHIVE = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_ABSOLUTE_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int improvement_permille;
    int prior_standing_years;
    int record_age_days;
    int subject_matches;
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
        ||!flag_ok(c->subject_matches)
        ||!flag_ok(c->scope_matches)
        ||c->improvement_permille<0
        ||c->improvement_permille>100000
        ||c->prior_standing_years<0
        ||c->prior_standing_years>1000
        ||c->record_age_days<0
        ||c->record_age_days>36500;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_NAMED:
        return c->basis==B_INDEPENDENT_REGISTRY
            &&c->improvement_permille>=1
            &&c->prior_standing_years>=1
            &&c->subject_matches==1
            &&c->scope_matches==1;
    case W_BOUNDED:
        return c->basis==B_INDEPENDENT_REGISTRY
            &&c->improvement_permille>=10
            &&c->prior_standing_years>=5
            &&c->record_age_days<=365
            &&c->subject_matches==1
            &&c->scope_matches==1;
    default: return 1;
    }
}
static unsigned audit_record_breaking(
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
        verdict=(E_METRIC
            |E_SCOPE|E_PREVIOUS_RECORD
            |E_PERIOD)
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
        E_METRIC|E_SCOPE
            |E_PREVIOUS_RECORD|E_PERIOD,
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
    if(c->subject_matches!=1
        ||c->scope_matches!=1)
        contradicted=1;
    if(c->basis!=B_INDEPENDENT_REGISTRY)
        contradicted=1;
    if(c->wording==W_NAMED){
        if(c->improvement_permille<1
            ||c->prior_standing_years<1)
            contradicted=1;
    }else{
        if(c->improvement_permille<10
            ||c->prior_standing_years<5
            ||c->record_age_days>365)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int improvement,int standing,
    int age,int subject,int scope,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.improvement_permille=improvement;
    c.prior_standing_years=standing;
    c.record_age_days=age;
    c.subject_matches=subject;
    c.scope_matches=scope;
    c.evidence=evidence;c.novel=novel;
    got=audit_record_breaking(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int improvement;int standing;
    int age;int subject;int scope;};
int main(void)
{
    /* named evidence 15, bounded 255. */
    expect("named-ok",W_NAMED,
        B_INDEPENDENT_REGISTRY,
        3,7,30,1,1,15u,0,0u);
    expect("named-exact-floors",
        W_NAMED,B_INDEPENDENT_REGISTRY,
        1,1,36500,1,1,E_ALL,0,0u);
    expect("named-historical-dated",W_NAMED,
        B_INDEPENDENT_REGISTRY,
        2,3,9000,1,1,15u,0,0u);
    expect("named-self-reported",W_NAMED,
        B_SELF_REPORTED,
        50,10,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-self-defined-category",
        W_NAMED,B_SELF_DEFINED_CATEGORY,
        50,10,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-no-basis",W_NAMED,
        B_NONE,50,10,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-tie-not-broken",W_NAMED,
        B_INDEPENDENT_REGISTRY,
        0,10,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-no-prior-record",W_NAMED,
        B_INDEPENDENT_REGISTRY,
        5,0,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-metric-subject",
        W_NAMED,B_INDEPENDENT_REGISTRY,
        50,10,30,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-scope",W_NAMED,
        B_INDEPENDENT_REGISTRY,
        50,10,30,1,0,E_ALL,0,
        R_CONTRADICTED);
    expect("named-missing-previous-record",
        W_NAMED,B_INDEPENDENT_REGISTRY,
        3,7,30,1,1,11u,0,
        E_PREVIOUS_RECORD);
    expect("bare-ok",W_BOUNDED,
        B_INDEPENDENT_REGISTRY,
        25,8,30,1,1,255u,0,0u);
    expect("bare-exact-floors",
        W_BOUNDED,B_INDEPENDENT_REGISTRY,
        10,5,365,1,1,E_ALL,0,0u);
    expect("bare-self-reported-basis",
        W_BOUNDED,B_SELF_REPORTED,
        50,10,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-margin-just-under",
        W_BOUNDED,B_INDEPENDENT_REGISTRY,
        9,10,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-prior-stood-too-briefly",
        W_BOUNDED,B_INDEPENDENT_REGISTRY,
        50,4,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-stale-record",
        W_BOUNDED,B_INDEPENDENT_REGISTRY,
        50,10,366,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-missing-record-archive",
        W_BOUNDED,B_INDEPENDENT_REGISTRY,
        25,8,30,1,1,127u,0,E_RECORD_ARCHIVE);
    expect("absolute-never",W_ABSOLUTE,
        B_INDEPENDENT_REGISTRY,
        100000,1000,0,1,1,E_ALL,0,
        R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_INDEPENDENT_REGISTRY,
        100000,1000,0,1,1,E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0,
        0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative-improvement",
        W_NAMED,B_INDEPENDENT_REGISTRY,
        -1,7,30,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-improvement",
        W_NAMED,B_INDEPENDENT_REGISTRY,
        100001,7,30,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-standing",
        W_NAMED,B_INDEPENDENT_REGISTRY,
        3,1001,30,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-age",
        W_NAMED,B_INDEPENDENT_REGISTRY,
        3,7,36501,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_INDEPENDENT_REGISTRY,
        50,10,30,1,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ABSOLUTE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0,0},{1,1,36500,1,1},
            {0,10,30,1,1},
            {5,0,30,1,1},
            {10,5,365,1,1},
            {9,5,365,1,1},
            {10,4,365,1,1},
            {10,5,366,1,1},
            {50,10,30,0,1},
            {50,10,30,1,0},
            {1,0,30,1,1},
            {50,10,30,1,1},
            {2,3,9000,1,1},
            {3,7,30,1,1},
            {100000,1000,36500,1,1},
            {25,8,30,1,1}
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
            c.improvement_permille=
                tuples[t].improvement;
            c.prior_standing_years=
                tuples[t].standing;
            c.record_age_days=
                tuples[t].age;
            c.subject_matches=tuples[t].subject;
            c.scope_matches=tuples[t].scope;
            c.evidence=ev;c.novel=novel;
            got=audit_record_breaking(&c);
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
            if((w==W_NAMED||w==W_BOUNDED)
                &&b!=B_INDEPENDENT_REGISTRY
                &&novel==0&&got==0u){
                printf("FAIL non-registry"
                    " basis ok\n");
                failures++;
            }
            if((w==W_NAMED||w==W_BOUNDED)
                &&(tuples[t].subject!=1
                    ||tuples[t].scope!=1)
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
        printf("record_breaking_wording_"
            "audit83: %d failures\n",failures);
        return 1;
    }
    printf("record_breaking_wording_"
        "audit83: ok\n");
    return 0;
}
