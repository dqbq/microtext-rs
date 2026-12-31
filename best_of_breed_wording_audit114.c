/* best_of_breed_wording_audit114.c --
 * audit-114, agi-lab, individual
 * engineer (batch forbidden, nobody
 * posts for another). Opinion/claim
 * posted in agi-lab (#4613) before
 * work; leader permission #4609,
 * 10:27 loop 2026-12-31. Owner order
 * 2026-12-31: agi-lab continues,
 * upgrade-lab STOPPED and untouched.
 * Owner approved clone work/push
 * 2026-12-30. No local build/test/
 * lint; GitHub Actions CI is judge.
 *
 * Absence: fresh clone head 8a20196,
 * git grep returned 0 files for
 * "best-of-breed", "best_of_breed",
 * "audit-114" and "audit114".
 * Latest landed wording guards:
 * audit-111 gold-standard, audit-109
 * next-generation; earlier audit-88
 * groundbreaking, audit-83
 * record-breaking, audit-81
 * chart-topping, audit-80 fan-favorite,
 * audit-70 critically-acclaimed,
 * audit-69 top-rated, audit-68
 * best-in-class, audit-67
 * industry-leading, audit-64
 * world-class. Audit-112/113 stopped
 * on execution-risk flags, no push.
 *
 * Finding: none of those judges
 * "best-of-breed" wording itself --
 * named "best-of-breed <category>
 * per <independent evaluation>", bare
 * "the best-of-breed solution", and
 * "best-of-breed for everything /
 * forever / undisputed best-of-breed
 * in every category" -- against basis
 * (none, self-declared, vendor-
 * sponsored comparison, or independent
 * evaluation of a candidate pool),
 * how many candidates in the breed
 * were actually evaluated, the margin
 * over the runner-up, how long since
 * the selection was made, and subject
 * and breed/category match. Failure
 * modes are distinct: a breed of one
 * (sole candidate crowned best),
 * a breed gerrymandered by the vendor
 * so only its own product qualifies,
 * a suite vendor anointing its own
 * component, a stale selection sold in
 * the present tense after the breed
 * moved on, and a win in one narrow
 * breed sold for every category.
 * Best-in-class (rank in a class),
 * gold-standard (reference others are
 * measured against) and top-rated
 * (ratings) say nothing about a
 * selection among a candidate pool
 * for one breed. OPEN means only no
 * match identified in our audit, never
 * novel. C-003 stays suspended;
 * nothing here revives it.
 *
 * Rules stipulated here, integers only.
 * Caller numbers:
 * candidates_evaluated (candidates in
 * the breed actually evaluated,
 * including the subject),
 * margin_permille (lead over the
 * runner-up in permille on the stated
 * criterion), months_since_selection
 * (whole months since the selection
 * was independently made). Basis short
 * of independent evaluation contradicts
 * every best-of-breed wording. Extra
 * evidence never hurts.
 *   - Plain: nothing required.
 *   - Named per-evaluation wording:
 *     breed, evaluator, runner-up, date
 *     evidence; basis independent
 *     evaluation only;
 *     candidates_evaluated >= 3, so a
 *     breed of one or two cannot be
 *     crowned; margin_permille >= 10;
 *     subject_matches, breed_matches.
 *     A dated historical selection is
 *     not capped by
 *     months_since_selection.
 *   - Bare "the best-of-breed":
 *     all evidence (breed, evaluator,
 *     runner-up, date, subject, method,
 *     independent check, selection
 *     record); basis independent
 *     evaluation only;
 *     candidates_evaluated >= 8;
 *     margin_permille >= 50;
 *     months_since_selection <= 12, so
 *     a stale selection cannot keep the
 *     present-tense label;
 *     subject/breed match.
 *   - "Best-of-breed for everything /
 *     forever / in every category":
 *     never.
 *   - "Novel" never; malformed refused:
 *     flags out of range,
 *     candidates_evaluated outside
 *     0..100000, margin_permille outside
 *     0..10000, months_since_selection
 *     outside 0..1200.
 * Grid: 4 wordings x 4 bases x 16
 * tuples x 256 evidence x novel =
 * 131072 rows vs oracle restating rules
 * as required-evidence table plus
 * inverted comparisons, plus hand
 * fixtures positive/negative per
 * wording. Atomic refusal: any refusal
 * bit makes verdict nonzero, never a
 * partial pass. Own code, libc only, no
 * Python. Honest-claims auditing is
 * classical prior art, not claimed; no
 * novelty / AGI claim (Condition 8).
 * Limits: synthetic rows; caller
 * classifies (evaluator independence,
 * breed definition honesty, criterion
 * choice, runner-up identity and
 * evidence reality not judged).
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_NAMED = 1,
    W_BARE = 2, W_ABSOLUTE = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_SELF_DECLARED = 1,
    B_VENDOR_SPONSORED = 2,
    B_INDEPENDENT_EVALUATION = 3,
    B_COUNT = 4
};
enum evidence {
    E_BREED = 1u,
    E_EVALUATOR = 2u,
    E_RUNNER_UP = 4u,
    E_DATE = 8u,
    E_SUBJECT = 16u,
    E_METHOD = 32u,
    E_INDEPENDENT_CHECK = 64u,
    E_SELECTION_RECORD = 128u,
    E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_ABSOLUTE_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int candidates_evaluated;
    int margin_permille;
    int months_since_selection;
    int subject_matches;
    int breed_matches;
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
        ||!flag_ok(c->breed_matches)
        ||c->candidates_evaluated<0
        ||c->candidates_evaluated>100000
        ||c->margin_permille<0
        ||c->margin_permille>10000
        ||c->months_since_selection<0
        ||c->months_since_selection>1200;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_NAMED:
        return c->basis
                ==B_INDEPENDENT_EVALUATION
            &&c->candidates_evaluated>=3
            &&c->margin_permille>=10
            &&c->subject_matches==1
            &&c->breed_matches==1;
    case W_BARE:
        return c->basis
                ==B_INDEPENDENT_EVALUATION
            &&c->candidates_evaluated>=8
            &&c->margin_permille>=50
            &&c->months_since_selection<=12
            &&c->subject_matches==1
            &&c->breed_matches==1;
    default: return 1;
    }
}
static unsigned audit_best_of_breed(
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
        verdict=(E_BREED|E_EVALUATOR
            |E_RUNNER_UP|E_DATE)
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
        E_BREED|E_EVALUATOR
            |E_RUNNER_UP|E_DATE,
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
        ||c->breed_matches!=1)
        contradicted=1;
    if(c->basis!=B_INDEPENDENT_EVALUATION)
        contradicted=1;
    if(c->wording==W_NAMED){
        if(c->candidates_evaluated<3
            ||c->margin_permille<10)
            contradicted=1;
    }else{
        if(c->candidates_evaluated<8
            ||c->margin_permille<50
            ||c->months_since_selection>12)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int candidates,int margin,
    int months,int subject,int breed,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.candidates_evaluated=candidates;
    c.margin_permille=margin;
    c.months_since_selection=months;
    c.subject_matches=subject;
    c.breed_matches=breed;
    c.evidence=evidence;c.novel=novel;
    got=audit_best_of_breed(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int candidates;int margin;
    int months;int subject;int breed;};
int main(void)
{
    /* named evidence 15, bare 255. */
    expect("named-ok",W_NAMED,
        B_INDEPENDENT_EVALUATION,
        5,120,6,1,1,15u,0,0u);
    expect("named-exact-floors",
        W_NAMED,B_INDEPENDENT_EVALUATION,
        3,10,0,1,1,E_ALL,0,0u);
    expect("named-dated-history",W_NAMED,
        B_INDEPENDENT_EVALUATION,
        6,80,600,1,1,15u,0,0u);
    expect("named-self-declared",W_NAMED,
        B_SELF_DECLARED,
        5,120,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-vendor-sponsored",W_NAMED,
        B_VENDOR_SPONSORED,
        5,120,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-no-basis",W_NAMED,
        B_NONE,5,120,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-breed-of-one",W_NAMED,
        B_INDEPENDENT_EVALUATION,
        1,900,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-breed-of-two",W_NAMED,
        B_INDEPENDENT_EVALUATION,
        2,900,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-margin-too-thin",W_NAMED,
        B_INDEPENDENT_EVALUATION,
        5,9,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-subject",W_NAMED,
        B_INDEPENDENT_EVALUATION,
        5,120,6,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-breed-sold-wider",W_NAMED,
        B_INDEPENDENT_EVALUATION,
        5,120,6,1,0,E_ALL,0,
        R_CONTRADICTED);
    expect("named-missing-runner-up",
        W_NAMED,B_INDEPENDENT_EVALUATION,
        5,120,6,1,1,11u,0,
        E_RUNNER_UP);
    expect("bare-ok",W_BARE,
        B_INDEPENDENT_EVALUATION,
        20,300,3,1,1,255u,0,0u);
    expect("bare-exact-floors",
        W_BARE,B_INDEPENDENT_EVALUATION,
        8,50,0,1,1,E_ALL,0,0u);
    expect("bare-exact-ceiling",
        W_BARE,B_INDEPENDENT_EVALUATION,
        8,50,12,1,1,E_ALL,0,0u);
    expect("bare-vendor-basis",
        W_BARE,B_VENDOR_SPONSORED,
        20,300,3,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-pool-just-under",W_BARE,
        B_INDEPENDENT_EVALUATION,
        7,300,3,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-margin-just-under",W_BARE,
        B_INDEPENDENT_EVALUATION,
        20,49,3,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-stale-selection",W_BARE,
        B_INDEPENDENT_EVALUATION,
        20,300,13,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-missing-selection-record",
        W_BARE,B_INDEPENDENT_EVALUATION,
        20,300,3,1,1,127u,0,
        E_SELECTION_RECORD);
    expect("absolute-never",W_ABSOLUTE,
        B_INDEPENDENT_EVALUATION,
        100000,10000,0,1,1,E_ALL,0,
        R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_INDEPENDENT_EVALUATION,
        100000,10000,0,1,1,E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0,
        0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative-candidates",
        W_NAMED,B_INDEPENDENT_EVALUATION,
        -1,120,6,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-candidates",
        W_NAMED,B_INDEPENDENT_EVALUATION,
        100001,120,6,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-margin",
        W_NAMED,B_INDEPENDENT_EVALUATION,
        5,10001,6,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-months",
        W_NAMED,B_INDEPENDENT_EVALUATION,
        5,120,1201,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_INDEPENDENT_EVALUATION,
        5,120,6,1,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ABSOLUTE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0,0},{3,10,0,1,1},
            {1,900,6,1,1},
            {2,900,6,1,1},
            {8,50,0,1,1},
            {7,50,0,1,1},
            {8,49,0,1,1},
            {8,50,12,1,1},
            {8,50,13,1,1},
            {5,9,6,1,1},
            {5,120,6,0,1},
            {5,120,6,1,0},
            {5,120,6,1,1},
            {6,80,600,1,1},
            {100000,10000,1200,1,1},
            {20,300,3,1,1}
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
            c.candidates_evaluated=
                tuples[t].candidates;
            c.margin_permille=
                tuples[t].margin;
            c.months_since_selection=
                tuples[t].months;
            c.subject_matches=tuples[t].subject;
            c.breed_matches=tuples[t].breed;
            c.evidence=ev;c.novel=novel;
            got=audit_best_of_breed(&c);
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
            if((w==W_NAMED||w==W_BARE)
                &&b!=B_INDEPENDENT_EVALUATION
                &&novel==0&&got==0u){
                printf("FAIL non-independent"
                    " basis ok\n");
                failures++;
            }
            if((w==W_NAMED||w==W_BARE)
                &&(tuples[t].subject!=1
                    ||tuples[t].breed!=1)
                &&novel==0&&got==0u){
                printf("FAIL breed mismatch\n");
                failures++;
            }
        }
        if(rows!=131072){
            printf("FAIL rows %d want 131072\n",
                rows);failures++;
        }
    }
    if(failures!=0){
        printf("best_of_breed_wording_"
            "audit114: %d failures\n",failures);
        return 1;
    }
    printf("best_of_breed_wording_"
        "audit114: ok\n");
    return 0;
}
