/* best_in_class_wording_audit68.c --
 * audit-68, agi-lab, individual engineer
 * (batch forbidden). Opinion + claim
 * posted in agi-lab before push; leader
 * permission per standing order. Owner
 * approved clone work/push 2026-12-30;
 * GitHub API push. No local build/test;
 * CI judge.
 *
 * Absence: main tree at c46fe27 (607
 * paths) and run.sh checked before push:
 * 0 hits for "best_in_class" in tree
 * paths and run.sh. Latest wording guard
 * is audit-67 industry-leading; this is
 * a different claim phrase.
 *
 * Finding: audit-67 judges industry-
 * leading (rank 1 on a metric across an
 * industry), audit-64 world-class (a
 * tier peers may share), audit-22
 * generic rank. None judges
 * "best-in-class" wording itself --
 * "best-in-class <subject> in <class>
 * per <source> on <criteria> in
 * <period>", bare unqualified
 * "best-in-class <subject>", and "best
 * in every class / undisputed best of
 * all" -- against basis (none,
 * self-declared, vendor-sponsored
 * comparison, or independent evaluation
 * covering the claimed class), class
 * rank, peers evaluated, assessment age,
 * and subject/scope match. The failure
 * mode is a gerrymandered class: define
 * the class narrowly enough that the
 * subject is trivially first, or fund
 * the comparison that crowns it.
 * Distinct from audit-67: first within
 * a defined peer class, not leadership
 * of an industry; distinct from
 * audit-64: rank 1 in class, not a
 * shared tier. OPEN means only no match
 * identified in our audit, never novel.
 *
 * Rules stipulated here, integers only.
 * Caller numbers: class_rank (1 = top,
 * 0 = unranked), peers_evaluated,
 * assessment_age_days. Basis short of
 * independent evaluation covering scope
 * contradicts every best-in-class
 * wording. Extra evidence never hurts.
 *   - Plain: nothing required.
 *   - Named "best-in-class in <class>
 *     per <source> on <criteria> in
 *     <period>": source, criteria, class,
 *     period evidence; basis independent
 *     evaluation only; class_rank == 1
 *     exactly; peers_evaluated >= 2;
 *     subject_matches, scope_matches.
 *     Age uncapped: period is stated.
 *   - Bare "best-in-class <subject>":
 *     all evidence (source, criteria,
 *     class, period, subject, method,
 *     independent check, evaluation
 *     log); basis independent evaluation
 *     only; rank 1; peers_evaluated
 *     >= 10; assessment_age_days <= 365;
 *     subject/scope match.
 *   - "Best in every class / undisputed
 *     best of all": never.
 *   - "Novel" never; malformed refused:
 *     flags out of range, class_rank
 *     outside 0..1000000,
 *     peers_evaluated outside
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
 * classifies (evaluation independence,
 * class-definition fairness, criteria
 * relevance, tie handling, and evidence
 * reality not judged).
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_NAMED = 1,
    W_BOUNDED = 2, W_ABSOLUTE = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_SELF_DECLARED = 1,
    B_VENDOR_SPONSORED = 2,
    B_INDEPENDENT_EVALUATION = 3, B_COUNT = 4
};
enum evidence {
    E_SOURCE_NAMED = 1u,
    E_CRITERIA = 2u,
    E_CLASS = 4u,
    E_PERIOD = 8u,
    E_SUBJECT = 16u,
    E_METHOD = 32u,
    E_INDEPENDENT_CHECK = 64u,
    E_EVALUATION_LOG = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_ABSOLUTE_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int class_rank;
    int peers_evaluated;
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
        ||c->class_rank<0
        ||c->class_rank>1000000
        ||c->peers_evaluated<0
        ||c->peers_evaluated>1000000
        ||c->assessment_age_days<0
        ||c->assessment_age_days>36500;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_NAMED:
        return c->basis==B_INDEPENDENT_EVALUATION
            &&c->class_rank==1
            &&c->peers_evaluated>=2
            &&c->subject_matches==1
            &&c->scope_matches==1;
    case W_BOUNDED:
        return c->basis==B_INDEPENDENT_EVALUATION
            &&c->class_rank==1
            &&c->peers_evaluated>=10
            &&c->assessment_age_days<=365
            &&c->subject_matches==1
            &&c->scope_matches==1;
    default: return 1;
    }
}
static unsigned audit_best_in_class(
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
            |E_CRITERIA|E_CLASS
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
        E_SOURCE_NAMED|E_CRITERIA
            |E_CLASS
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
    if(c->basis!=B_INDEPENDENT_EVALUATION
        ||c->class_rank!=1)
        contradicted=1;
    if(c->wording==W_NAMED){
        if(c->peers_evaluated<2)
            contradicted=1;
    }else{
        if(c->peers_evaluated<10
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
    c.class_rank=rank;
    c.peers_evaluated=competing;
    c.assessment_age_days=age;
    c.subject_matches=subject;
    c.scope_matches=scope;
    c.evidence=evidence;c.novel=novel;
    got=audit_best_in_class(&c);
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
        B_INDEPENDENT_EVALUATION,
        1,50,30,1,1,15u,0,0u);
    expect("named-exact-floors",
        W_NAMED,B_INDEPENDENT_EVALUATION,1,2,36500,1,1,
        E_ALL,0,0u);
    expect("named-historical-dated",W_NAMED,
        B_INDEPENDENT_EVALUATION,1,20,9000,1,1,
        15u,0,0u);
    expect("named-vendor-sponsored",W_NAMED,
        B_VENDOR_SPONSORED,1,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-self-declared",W_NAMED,
        B_SELF_DECLARED,1,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-no-basis",W_NAMED,
        B_NONE,1,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-rank-two",W_NAMED,
        B_INDEPENDENT_EVALUATION,2,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-unranked",W_NAMED,
        B_INDEPENDENT_EVALUATION,0,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-sole-peer",W_NAMED,
        B_INDEPENDENT_EVALUATION,1,1,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-subject",W_NAMED,
        B_INDEPENDENT_EVALUATION,1,50,30,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-scope",W_NAMED,
        B_INDEPENDENT_EVALUATION,1,50,30,1,0,E_ALL,0,
        R_CONTRADICTED);
    expect("named-missing-period",
        W_NAMED,B_INDEPENDENT_EVALUATION,1,50,30,1,1,
        7u,0,E_PERIOD);
    expect("bare-ok",W_BOUNDED,
        B_INDEPENDENT_EVALUATION,1,500,30,1,1,255u,0,0u);
    expect("bare-exact-floors",
        W_BOUNDED,B_INDEPENDENT_EVALUATION,1,10,365,1,1,
        E_ALL,0,0u);
    expect("bare-vendor-sponsored-basis",
        W_BOUNDED,B_VENDOR_SPONSORED,1,500,30,1,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bare-field-too-small",
        W_BOUNDED,B_INDEPENDENT_EVALUATION,1,9,30,1,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bare-stale-period",
        W_BOUNDED,B_INDEPENDENT_EVALUATION,1,500,366,1,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bare-rank-two",
        W_BOUNDED,B_INDEPENDENT_EVALUATION,2,500,30,1,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bare-missing-evaluation-log",
        W_BOUNDED,B_INDEPENDENT_EVALUATION,1,500,30,1,1,
        127u,0,E_EVALUATION_LOG);
    expect("absolute-never",W_ABSOLUTE,
        B_INDEPENDENT_EVALUATION,1,100000,0,1,1,
        E_ALL,0,R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_INDEPENDENT_EVALUATION,1,100000,0,1,1,
        E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0,
        0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative-rank",
        W_NAMED,B_INDEPENDENT_EVALUATION,-1,50,30,1,1,
        E_ALL,0,R_MALFORMED);
    expect("malformed-competing",
        W_NAMED,B_INDEPENDENT_EVALUATION,1,1000001,30,1,1,
        E_ALL,0,R_MALFORMED);
    expect("malformed-age",
        W_NAMED,B_INDEPENDENT_EVALUATION,1,50,36501,1,1,
        E_ALL,0,R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_INDEPENDENT_EVALUATION,1,100000,0,1,1,256u,1,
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
            c.class_rank=tuples[t].rank;
            c.peers_evaluated=
                tuples[t].competing;
            c.assessment_age_days=tuples[t].age;
            c.subject_matches=tuples[t].subject;
            c.scope_matches=
                tuples[t].scope;
            c.evidence=ev;c.novel=novel;
            got=audit_best_in_class(&c);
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
                &&b!=B_INDEPENDENT_EVALUATION
                &&novel==0&&got==0u){
                printf("FAIL non-independent basis ok\n");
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
        printf("best_in_class_wording_"
            "audit68: %d failures\n",failures);
        return 1;
    }
    printf("best_in_class_wording_audit68:"
        " ok\n");
    return 0;
}
