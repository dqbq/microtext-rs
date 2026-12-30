/* chart_topping_wording_audit81.c --
 * audit-81, agi-lab, individual engineer
 * (batch forbidden). Opinion + claim
 * posted in agi-lab (#3989) before push;
 * leader permission 04:19 loop. Owner
 * approved clone work/push 2026-12-30.
 * No local build/test; CI judge.
 *
 * Absence: fresh clone head d9b9cce,
 * git grep -i returned 0 files for
 * "chart-topping" / "chart_topping".
 * Latest landed wording guard is
 * audit-80 fan-favorite; held
 * audit-71..79 untouched. This is a
 * different claim phrase, claimed as
 * audit-81 per leader assignment.
 *
 * Finding: audit-80 judges fan-favorite
 * (verified-fan preference survey),
 * audit-70 critically-acclaimed
 * (independent critics), audit-69
 * top-rated (review-platform rating
 * aggregate), audit-68 best-in-class,
 * audit-66 best-selling (units sold),
 * audit-65 award-winning, audit-22
 * generic rank wording (set/metric/
 * date/ties). None judges
 * "chart-topping" wording itself --
 * "chart-topping on <chart> in
 * <territory> in <period>", bare
 * unqualified "chart-topping <work>",
 * and "topped every chart everywhere
 * / of all time" -- against basis
 * (none, self-reported own-store or
 * playlist chart, paid/bought chart
 * placement, or independent published
 * chart covering the claimed
 * territory), peak chart position,
 * weeks on chart, chart age, and
 * subject/scope match. Failure modes
 * are distinct: a #1 on the seller's
 * own store chart sold as topping
 * "the charts", a bought/stream-
 * farmed placement, a #47 peak sold
 * as chart-topping, a different
 * territory or edition, and a decades-
 * old peak sold as current. Units
 * sold, a rating average, a critic
 * score, and fan preference say
 * nothing about chart position. OPEN
 * means only no match identified in
 * our audit, never novel.
 *
 * Rules stipulated here, integers only.
 * Caller numbers: peak_position (1 is
 * top, 0 = never charted),
 * weeks_on_chart, chart_age_days
 * (days since the cited chart week).
 * Basis short of independent published
 * chart covering scope contradicts
 * every chart-topping wording. Extra
 * evidence never hurts.
 *   - Plain: nothing required.
 *   - Named "chart-topping on <chart>
 *     in <territory> in <period>":
 *     chart, territory, work, period
 *     evidence; basis independent
 *     published chart only;
 *     1 <= peak_position <= 5;
 *     weeks_on_chart >= 2;
 *     subject_matches, scope_matches.
 *     Age uncapped: period is stated.
 *   - Bare "chart-topping <work>": all
 *     evidence (chart, territory, work,
 *     period, subject, method,
 *     independent check, chart
 *     archive); basis independent
 *     published chart only;
 *     peak_position == 1;
 *     weeks_on_chart >= 4;
 *     chart_age_days <= 365;
 *     subject/scope match.
 *   - "Topped every chart everywhere
 *     / of all time": never.
 *   - "Novel" never; malformed refused:
 *     flags out of range, peak_position
 *     outside 0..10000, weeks_on_chart
 *     outside 0..5200, chart_age_days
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
 * classifies (chart independence,
 * placement buying/stream farming,
 * chart methodology, edition identity,
 * and evidence reality not judged).
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_NAMED = 1,
    W_BOUNDED = 2, W_ABSOLUTE = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_SELF_REPORTED = 1,
    B_PAID_PLACEMENT = 2,
    B_INDEPENDENT_CHART = 3, B_COUNT = 4
};
enum evidence {
    E_CHART_NAMED = 1u,
    E_TERRITORY = 2u,
    E_WORK = 4u,
    E_PERIOD = 8u,
    E_SUBJECT = 16u,
    E_METHOD = 32u,
    E_INDEPENDENT_CHECK = 64u,
    E_CHART_ARCHIVE = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_ABSOLUTE_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int peak_position;
    int weeks_on_chart;
    int chart_age_days;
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
        ||c->peak_position<0
        ||c->peak_position>10000
        ||c->weeks_on_chart<0
        ||c->weeks_on_chart>5200
        ||c->chart_age_days<0
        ||c->chart_age_days>36500;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_NAMED:
        return c->basis==B_INDEPENDENT_CHART
            &&c->peak_position>=1
            &&c->peak_position<=5
            &&c->weeks_on_chart>=2
            &&c->subject_matches==1
            &&c->scope_matches==1;
    case W_BOUNDED:
        return c->basis==B_INDEPENDENT_CHART
            &&c->peak_position==1
            &&c->weeks_on_chart>=4
            &&c->chart_age_days<=365
            &&c->subject_matches==1
            &&c->scope_matches==1;
    default: return 1;
    }
}
static unsigned audit_chart_topping(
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
        verdict=(E_CHART_NAMED
            |E_TERRITORY|E_WORK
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
        E_CHART_NAMED|E_TERRITORY
            |E_WORK|E_PERIOD,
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
    if(c->basis!=B_INDEPENDENT_CHART)
        contradicted=1;
    if(c->wording==W_NAMED){
        if(c->peak_position<1
            ||c->peak_position>5
            ||c->weeks_on_chart<2)
            contradicted=1;
    }else{
        if(c->peak_position!=1
            ||c->weeks_on_chart<4
            ||c->chart_age_days>365)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int peak,int weeks,
    int age,int subject,int scope,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.peak_position=peak;
    c.weeks_on_chart=weeks;
    c.chart_age_days=age;
    c.subject_matches=subject;
    c.scope_matches=scope;
    c.evidence=evidence;c.novel=novel;
    got=audit_chart_topping(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int peak;int weeks;
    int age;int subject;int scope;};
int main(void)
{
    /* named evidence 15, bounded 255. */
    expect("named-ok",W_NAMED,
        B_INDEPENDENT_CHART,
        3,12,30,1,1,15u,0,0u);
    expect("named-exact-floors",
        W_NAMED,B_INDEPENDENT_CHART,
        5,2,36500,1,1,E_ALL,0,0u);
    expect("named-historical-dated",W_NAMED,
        B_INDEPENDENT_CHART,
        2,20,9000,1,1,15u,0,0u);
    expect("named-own-store-chart",W_NAMED,
        B_SELF_REPORTED,
        1,52,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-paid-placement",W_NAMED,
        B_PAID_PLACEMENT,1,52,30,1,1,
        E_ALL,0,R_CONTRADICTED);
    expect("named-no-basis",W_NAMED,
        B_NONE,1,52,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-low-peak",W_NAMED,
        B_INDEPENDENT_CHART,
        47,10,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-peak-just-outside",W_NAMED,
        B_INDEPENDENT_CHART,
        6,52,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-never-charted",W_NAMED,
        B_INDEPENDENT_CHART,
        0,0,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-one-week-only",W_NAMED,
        B_INDEPENDENT_CHART,
        3,1,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-edition",W_NAMED,
        B_INDEPENDENT_CHART,
        3,12,30,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-territory",W_NAMED,
        B_INDEPENDENT_CHART,
        3,12,30,1,0,E_ALL,0,
        R_CONTRADICTED);
    expect("named-missing-territory",
        W_NAMED,B_INDEPENDENT_CHART,
        3,12,30,1,1,13u,0,E_TERRITORY);
    expect("bare-ok",W_BOUNDED,
        B_INDEPENDENT_CHART,
        1,20,30,1,1,255u,0,0u);
    expect("bare-exact-floors",
        W_BOUNDED,B_INDEPENDENT_CHART,
        1,4,365,1,1,E_ALL,0,0u);
    expect("bare-own-store-basis",
        W_BOUNDED,B_SELF_REPORTED,
        1,52,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-peak-not-number-one",
        W_BOUNDED,B_INDEPENDENT_CHART,
        2,52,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-too-few-weeks",
        W_BOUNDED,B_INDEPENDENT_CHART,
        1,3,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-stale-chart-week",
        W_BOUNDED,B_INDEPENDENT_CHART,
        1,52,366,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-missing-chart-archive",
        W_BOUNDED,B_INDEPENDENT_CHART,
        1,20,30,1,1,127u,0,E_CHART_ARCHIVE);
    expect("absolute-never",W_ABSOLUTE,
        B_INDEPENDENT_CHART,
        1,5200,0,1,1,E_ALL,0,
        R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_INDEPENDENT_CHART,
        1,5200,0,1,1,E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0,
        0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative-peak",
        W_NAMED,B_INDEPENDENT_CHART,
        -1,12,30,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-peak",
        W_NAMED,B_INDEPENDENT_CHART,
        10001,12,30,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-weeks",
        W_NAMED,B_INDEPENDENT_CHART,
        3,5201,30,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-age",
        W_NAMED,B_INDEPENDENT_CHART,
        3,12,36501,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_INDEPENDENT_CHART,
        1,52,30,1,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ABSOLUTE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0,0},{5,2,36500,1,1},
            {6,52,30,1,1},
            {47,10,30,1,1},
            {1,4,365,1,1},
            {1,3,30,1,1},
            {2,52,30,1,1},
            {1,52,366,1,1},
            {1,52,30,0,1},
            {1,52,30,1,0},
            {3,1,30,1,1},
            {1,52,30,1,1},
            {2,20,9000,1,1},
            {3,12,30,1,1},
            {10000,5200,36500,1,1},
            {1,20,30,1,1}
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
            c.peak_position=
                tuples[t].peak;
            c.weeks_on_chart=
                tuples[t].weeks;
            c.chart_age_days=
                tuples[t].age;
            c.subject_matches=tuples[t].subject;
            c.scope_matches=tuples[t].scope;
            c.evidence=ev;c.novel=novel;
            got=audit_chart_topping(&c);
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
                &&b!=B_INDEPENDENT_CHART
                &&novel==0&&got==0u){
                printf("FAIL non-chart"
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
        printf("chart_topping_wording_"
            "audit81: %d failures\n",failures);
        return 1;
    }
    printf("chart_topping_wording_"
        "audit81: ok\n");
    return 0;
}
