/* gold_standard_wording_audit111.c --
 * audit-111, agi-lab, individual
 * engineer (batch forbidden, nobody
 * posts for another). Opinion/claim
 * posted in agi-lab before work;
 * leader permission 09:47 loop
 * 2026-12-31. Owner approved clone
 * work/push 2026-12-30. No local
 * build/test/lint; CI judge.
 *
 * Absence: fresh clone head b38656a,
 * git grep returned 0 files for
 * "gold standard", "gold-standard",
 * "gold_standard", "audit-111" and
 * "audit111". Latest landed wording
 * guard is audit-109 next-generation;
 * earlier audit-88 groundbreaking,
 * audit-83 record-breaking, audit-81
 * chart-topping, audit-80 fan-favorite,
 * audit-69 top-rated, audit-68
 * best-in-class, audit-67
 * industry-leading, audit-64
 * world-class.
 *
 * Finding: none of those judges
 * "gold standard" wording itself --
 * named "gold standard for <scope>
 * per <reference body>", bare "the
 * gold standard", and "gold standard
 * forever / for all purposes /
 * undisputed universal gold standard"
 * -- against basis (none, self-declared,
 * internal benchmark, or independent
 * external adoption as the reference
 * others are measured against), how
 * many independent adopters actually
 * use it as that reference, how long
 * it has stood as reference, how long
 * since that status was last reviewed,
 * and subject/scope match. Failure
 * modes are distinct: calling your own
 * product the reference nobody else
 * measures against, one friendly adopter
 * sold as universal reference status,
 * a reference long displaced and never
 * re-reviewed still sold in the present
 * tense, and reference status in one
 * narrow scope sold for every scope.
 * Industry-leading (ahead of peers),
 * best-in-class / world-class (quality
 * tier) and top-rated (ratings) say
 * nothing about being the reference
 * others are judged against. OPEN means
 * only no match identified in our audit,
 * never novel. C-003 stays suspended;
 * nothing here revives it.
 *
 * Rules stipulated here, integers only.
 * Caller numbers:
 * independent_adopter_count (independent
 * parties using it as their reference),
 * months_as_reference (whole months it
 * has stood as reference),
 * months_since_review (whole months
 * since reference status was last
 * independently re-reviewed). Basis
 * short of independent external adoption
 * contradicts every gold-standard
 * wording. Extra evidence never hurts.
 *   - Plain: nothing required.
 *   - Named per-body wording:
 *     reference-body, scope, adopter-list,
 *     date evidence; basis independent
 *     external only;
 *     independent_adopter_count >= 3;
 *     months_as_reference >= 12;
 *     subject_matches, scope_matches.
 *     Dated historical reference status
 *     is not capped by months_since_review.
 *   - Bare "the gold standard":
 *     all evidence (reference-body, scope,
 *     adopter-list, date, subject, method,
 *     independent check, review record);
 *     basis independent external only;
 *     independent_adopter_count >= 10;
 *     months_as_reference >= 36;
 *     months_since_review <= 12, so a
 *     displaced, unreviewed reference
 *     cannot keep the present-tense label;
 *     subject/scope match.
 *   - "Gold standard forever / for all
 *     purposes / undisputed universal":
 *     never.
 *   - "Novel" never; malformed refused:
 *     flags out of range,
 *     independent_adopter_count outside
 *     0..100000, months_as_reference
 *     outside 0..1200, months_since_review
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
 * classifies (adopter independence,
 * reference-body identity, scope choice,
 * review reality and evidence reality
 * not judged).
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_NAMED = 1,
    W_BARE = 2, W_ABSOLUTE = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_SELF_DECLARED = 1,
    B_INTERNAL_BENCHMARK = 2,
    B_INDEPENDENT_EXTERNAL = 3,
    B_COUNT = 4
};
enum evidence {
    E_REFERENCE_BODY = 1u,
    E_SCOPE = 2u,
    E_ADOPTER_LIST = 4u,
    E_DATE = 8u,
    E_SUBJECT = 16u,
    E_METHOD = 32u,
    E_INDEPENDENT_CHECK = 64u,
    E_REVIEW_RECORD = 128u,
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
    int independent_adopter_count;
    int months_as_reference;
    int months_since_review;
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
        ||c->independent_adopter_count<0
        ||c->independent_adopter_count>100000
        ||c->months_as_reference<0
        ||c->months_as_reference>1200
        ||c->months_since_review<0
        ||c->months_since_review>1200;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_NAMED:
        return c->basis==B_INDEPENDENT_EXTERNAL
            &&c->independent_adopter_count>=3
            &&c->months_as_reference>=12
            &&c->subject_matches==1
            &&c->scope_matches==1;
    case W_BARE:
        return c->basis==B_INDEPENDENT_EXTERNAL
            &&c->independent_adopter_count>=10
            &&c->months_as_reference>=36
            &&c->months_since_review<=12
            &&c->subject_matches==1
            &&c->scope_matches==1;
    default: return 1;
    }
}
static unsigned audit_gold_standard(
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
        verdict=(E_REFERENCE_BODY
            |E_SCOPE|E_ADOPTER_LIST|E_DATE)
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
        E_REFERENCE_BODY|E_SCOPE
            |E_ADOPTER_LIST|E_DATE,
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
    if(c->basis!=B_INDEPENDENT_EXTERNAL)
        contradicted=1;
    if(c->wording==W_NAMED){
        if(c->independent_adopter_count<3
            ||c->months_as_reference<12)
            contradicted=1;
    }else{
        if(c->independent_adopter_count<10
            ||c->months_as_reference<36
            ||c->months_since_review>12)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int adopters,int months_ref,
    int months_review,int subject,int scope,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.independent_adopter_count=adopters;
    c.months_as_reference=months_ref;
    c.months_since_review=months_review;
    c.subject_matches=subject;
    c.scope_matches=scope;
    c.evidence=evidence;c.novel=novel;
    got=audit_gold_standard(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int adopters;int months_ref;
    int months_review;int subject;int scope;};
int main(void)
{
    /* named evidence 15, bare 255. */
    expect("named-ok",W_NAMED,
        B_INDEPENDENT_EXTERNAL,
        5,24,6,1,1,15u,0,0u);
    expect("named-exact-floors",
        W_NAMED,B_INDEPENDENT_EXTERNAL,
        3,12,0,1,1,E_ALL,0,0u);
    expect("named-dated-history",W_NAMED,
        B_INDEPENDENT_EXTERNAL,
        8,60,600,1,1,15u,0,0u);
    expect("named-self-declared",W_NAMED,
        B_SELF_DECLARED,
        5,24,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-internal-benchmark",W_NAMED,
        B_INTERNAL_BENCHMARK,
        5,24,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-no-basis",W_NAMED,
        B_NONE,5,24,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-no-adopters",W_NAMED,
        B_INDEPENDENT_EXTERNAL,
        0,24,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-one-friendly-adopter",W_NAMED,
        B_INDEPENDENT_EXTERNAL,
        1,24,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-reference-too-new",W_NAMED,
        B_INDEPENDENT_EXTERNAL,
        5,11,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-subject",W_NAMED,
        B_INDEPENDENT_EXTERNAL,
        5,24,6,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-scope-sold-wider",W_NAMED,
        B_INDEPENDENT_EXTERNAL,
        5,24,6,1,0,E_ALL,0,
        R_CONTRADICTED);
    expect("named-missing-reference-body",
        W_NAMED,B_INDEPENDENT_EXTERNAL,
        5,24,6,1,1,14u,0,
        E_REFERENCE_BODY);
    expect("bare-ok",W_BARE,
        B_INDEPENDENT_EXTERNAL,
        40,72,3,1,1,255u,0,0u);
    expect("bare-exact-floors",
        W_BARE,B_INDEPENDENT_EXTERNAL,
        10,36,0,1,1,E_ALL,0,0u);
    expect("bare-exact-ceiling",
        W_BARE,B_INDEPENDENT_EXTERNAL,
        10,36,12,1,1,E_ALL,0,0u);
    expect("bare-internal-basis",
        W_BARE,B_INTERNAL_BENCHMARK,
        40,72,3,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-adopters-just-under",W_BARE,
        B_INDEPENDENT_EXTERNAL,
        9,72,3,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-reference-just-under",W_BARE,
        B_INDEPENDENT_EXTERNAL,
        40,35,3,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-stale-unreviewed",W_BARE,
        B_INDEPENDENT_EXTERNAL,
        40,72,13,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-missing-review-record",
        W_BARE,B_INDEPENDENT_EXTERNAL,
        40,72,3,1,1,127u,0,
        E_REVIEW_RECORD);
    expect("absolute-never",W_ABSOLUTE,
        B_INDEPENDENT_EXTERNAL,
        100000,1200,0,1,1,E_ALL,0,
        R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_INDEPENDENT_EXTERNAL,
        100000,1200,0,1,1,E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0,
        0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative-adopters",
        W_NAMED,B_INDEPENDENT_EXTERNAL,
        -1,24,6,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-adopters",
        W_NAMED,B_INDEPENDENT_EXTERNAL,
        100001,24,6,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-months-ref",
        W_NAMED,B_INDEPENDENT_EXTERNAL,
        5,1201,6,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-months-review",
        W_NAMED,B_INDEPENDENT_EXTERNAL,
        5,24,1201,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_INDEPENDENT_EXTERNAL,
        5,24,6,1,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ABSOLUTE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0,0},{3,12,0,1,1},
            {0,24,6,1,1},
            {1,24,6,1,1},
            {10,36,0,1,1},
            {9,36,0,1,1},
            {10,35,0,1,1},
            {10,36,12,1,1},
            {10,36,13,1,1},
            {5,11,6,1,1},
            {5,24,6,0,1},
            {5,24,6,1,0},
            {5,24,6,1,1},
            {8,60,600,1,1},
            {100000,1200,1200,1,1},
            {40,72,3,1,1}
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
            c.independent_adopter_count=
                tuples[t].adopters;
            c.months_as_reference=
                tuples[t].months_ref;
            c.months_since_review=
                tuples[t].months_review;
            c.subject_matches=tuples[t].subject;
            c.scope_matches=tuples[t].scope;
            c.evidence=ev;c.novel=novel;
            got=audit_gold_standard(&c);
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
                &&b!=B_INDEPENDENT_EXTERNAL
                &&novel==0&&got==0u){
                printf("FAIL non-external"
                    " basis ok\n");
                failures++;
            }
            if((w==W_NAMED||w==W_BARE)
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
        printf("gold_standard_wording_"
            "audit111: %d failures\n",failures);
        return 1;
    }
    printf("gold_standard_wording_"
        "audit111: ok\n");
    return 0;
}
