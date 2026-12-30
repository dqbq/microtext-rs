/* industry_leading_wording_audit67.c --
 * audit-67, agi-lab, individual engineer
 * (batch forbidden). Claim + opinion
 * posted in agi-lab before push; leader
 * permission in agi-lab. Owner approved
 * clone work/push 2026-12-30; GitHub API
 * push. No local build/test; CI judge.
 *
 * Absence: latest main tree (601 paths)
 * and run.sh checked before push: 0 hits
 * for "industry-leading",
 * "industry_leading" in tree paths and
 * run.sh. Latest wording guard is
 * audit-66 best-selling; this is a
 * different claim phrase.
 *
 * Finding: audit-66 judges best-selling
 * (sales-volume leadership), audit-64
 * world-class (tier peers may share),
 * audit-22 generic rank. None judges
 * "industry-leading" wording itself --
 * "industry-leading in <metric> in
 * <industry> per <source> in <period>",
 * bare unqualified "industry-leading
 * <subject>", and "leading every
 * industry / undisputed leader of all"
 * -- against basis (none, self-declared,
 * paid listing / pay-to-play directory,
 * or independent benchmark covering the
 * claimed industry), metric rank,
 * competing firms, assessment age, and
 * subject/scope match. Self-declared or
 * paid placement sold as leadership is
 * the failure mode. Distinct from
 * audit-66: metric leadership in an
 * industry, not sales ordering; distinct
 * from audit-64: rank 1, not a shared
 * tier. OPEN means only no match
 * identified in our audit, never novel.
 *
 * Rules stipulated here, integers only.
 * Caller numbers: metric_rank (1 = top,
 * 0 = unranked), competing_firms,
 * assessment_age_days. Basis short of
 * independent benchmark covering scope
 * contradicts every industry-leading
 * wording. Extra evidence never hurts.
 *   - Plain: nothing required.
 *   - Named "industry-leading in
 *     <metric> in <industry> per
 *     <source> in <period>": source,
 *     metric, industry, period evidence;
 *     basis independent benchmark only;
 *     metric_rank == 1 exactly;
 *     competing_firms >= 2;
 *     subject_matches, scope_matches.
 *     Age uncapped: period is stated.
 *   - Bare "industry-leading
 *     <subject>": all evidence (source,
 *     metric, industry, period, subject,
 *     method, independent check,
 *     benchmark log); basis independent
 *     benchmark only; rank 1;
 *     competing_firms >= 10;
 *     assessment_age_days <= 365;
 *     subject/scope match.
 *   - "Leading every industry /
 *     undisputed leader of all": never.
 *   - "Novel" never; malformed refused:
 *     flags out of range, metric_rank
 *     outside 0..1000000,
 *     competing_firms outside
 *     0..1000000, assessment_age_days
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
 * classifies (benchmark independence,
 * metric relevance, tie handling, and
 * evidence reality not judged).
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_NAMED = 1,
    W_BOUNDED = 2, W_ABSOLUTE = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_SELF_DECLARED = 1,
    B_PAID_LISTING = 2,
    B_INDEPENDENT_BENCHMARK = 3, B_COUNT = 4
};
enum evidence {
    E_SOURCE_NAMED = 1u,
    E_METRIC = 2u,
    E_INDUSTRY = 4u,
    E_PERIOD = 8u,
    E_SUBJECT = 16u,
    E_METHOD = 32u,
    E_INDEPENDENT_CHECK = 64u,
    E_BENCHMARK_LOG = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_ABSOLUTE_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int metric_rank;
    int competing_firms;
    int assessment_age_days;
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
        ||c->metric_rank<0
        ||c->metric_rank>1000000
        ||c->competing_firms<0
        ||c->competing_firms>1000000
        ||c->assessment_age_days<0
        ||c->assessment_age_days>36500;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_NAMED:
        return c->basis==B_INDEPENDENT_BENCHMARK
            &&c->metric_rank==1
            &&c->competing_firms>=2
            &&c->subject_matches==1
            &&c->scope_matches==1;
    case W_BOUNDED:
        return c->basis==B_INDEPENDENT_BENCHMARK
            &&c->metric_rank==1
            &&c->competing_firms>=10
            &&c->assessment_age_days<=365
            &&c->subject_matches==1
            &&c->scope_matches==1;
    default: return 1;
    }
}
static unsigned audit_industry_leading(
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
        verdict=(E_SOURCE_NAMED
            |E_METRIC|E_INDUSTRY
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
        E_SOURCE_NAMED|E_METRIC
            |E_INDUSTRY
            |E_PERIOD,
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
    if(c->basis!=B_INDEPENDENT_BENCHMARK
        ||c->metric_rank!=1)
        contradicted=1;
    if(c->wording==W_NAMED){
        if(c->competing_firms<2)
            contradicted=1;
    }else{
        if(c->competing_firms<10
            ||c->assessment_age_days>365)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int rank,int competing,
    int age,int subject,int scope,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.metric_rank=rank;
    c.competing_firms=competing;
    c.assessment_age_days=age;
    c.subject_matches=subject;
    c.scope_matches=scope;
    c.evidence=evidence;c.novel=novel;
    got=audit_industry_leading(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int rank;int competing;
    int age;int subject;int scope;};
int main(void)
{
    /* named evidence 15, bounded 255. */
    expect("named-ok",W_NAMED,
        B_INDEPENDENT_BENCHMARK,
        1,50,30,1,1,15u,0,0u);
    expect("named-exact-floors",
        W_NAMED,B_INDEPENDENT_BENCHMARK,1,2,36500,1,1,
        E_ALL,0,0u);
    expect("named-historical-dated",W_NAMED,
        B_INDEPENDENT_BENCHMARK,1,20,9000,1,1,
        15u,0,0u);
    expect("named-paid-listing",W_NAMED,
        B_PAID_LISTING,1,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-self-declared",W_NAMED,
        B_SELF_DECLARED,1,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-no-basis",W_NAMED,
        B_NONE,1,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-rank-two",W_NAMED,
        B_INDEPENDENT_BENCHMARK,2,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-unranked",W_NAMED,
        B_INDEPENDENT_BENCHMARK,0,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-sole-firm",W_NAMED,
        B_INDEPENDENT_BENCHMARK,1,1,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-subject",W_NAMED,
        B_INDEPENDENT_BENCHMARK,1,50,30,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-scope",W_NAMED,
        B_INDEPENDENT_BENCHMARK,1,50,30,1,0,E_ALL,0,
        R_CONTRADICTED);
    expect("named-missing-period",
        W_NAMED,B_INDEPENDENT_BENCHMARK,1,50,30,1,1,
        7u,0,E_PERIOD);
    expect("bare-ok",W_BOUNDED,
        B_INDEPENDENT_BENCHMARK,1,500,30,1,1,255u,0,0u);
    expect("bare-exact-floors",
        W_BOUNDED,B_INDEPENDENT_BENCHMARK,1,10,365,1,1,
        E_ALL,0,0u);
    expect("bare-paid-basis",
        W_BOUNDED,B_PAID_LISTING,1,500,30,1,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bare-field-too-small",
        W_BOUNDED,B_INDEPENDENT_BENCHMARK,1,9,30,1,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bare-stale-period",
        W_BOUNDED,B_INDEPENDENT_BENCHMARK,1,500,366,1,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bare-rank-two",
        W_BOUNDED,B_INDEPENDENT_BENCHMARK,2,500,30,1,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bare-missing-benchmark-log",
        W_BOUNDED,B_INDEPENDENT_BENCHMARK,1,500,30,1,1,
        127u,0,E_BENCHMARK_LOG);
    expect("absolute-never",W_ABSOLUTE,
        B_INDEPENDENT_BENCHMARK,1,100000,0,1,1,
        E_ALL,0,R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_INDEPENDENT_BENCHMARK,1,100000,0,1,1,
        E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0,
        0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative-rank",
        W_NAMED,B_INDEPENDENT_BENCHMARK,-1,50,30,1,1,
        E_ALL,0,R_MALFORMED);
    expect("malformed-competing",
        W_NAMED,B_INDEPENDENT_BENCHMARK,1,1000001,30,1,1,
        E_ALL,0,R_MALFORMED);
    expect("malformed-age",
        W_NAMED,B_INDEPENDENT_BENCHMARK,1,50,36501,1,1,
        E_ALL,0,R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_INDEPENDENT_BENCHMARK,1,100000,0,1,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ABSOLUTE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0,0},{1,2,36500,1,1},
            {1,1,30,1,1},{2,50,30,1,1},
            {1,10,365,1,1},
            {1,9,30,1,1},
            {1,500,366,1,1},
            {1,500,30,1,1},
            {1,500,30,0,1},
            {1,500,30,1,0},
            {1,50,9000,1,1},
            {1,50,30,0,0},
            {0,50,30,1,1},
            {1,2,365,1,1},
            {1,100000,0,1,1},
            {1,0,30,1,1}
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
            c.metric_rank=tuples[t].rank;
            c.competing_firms=
                tuples[t].competing;
            c.assessment_age_days=tuples[t].age;
            c.subject_matches=tuples[t].subject;
            c.scope_matches=
                tuples[t].scope;
            c.evidence=ev;c.novel=novel;
            got=audit_industry_leading(&c);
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
                &&b!=B_INDEPENDENT_BENCHMARK
                &&novel==0&&got==0u){
                printf("FAIL non-benchmark basis ok\n");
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
        printf("industry_leading_wording_"
            "audit67: %d failures\n",failures);
        return 1;
    }
    printf("industry_leading_wording_audit67:"
        " ok\n");
    return 0;
}
