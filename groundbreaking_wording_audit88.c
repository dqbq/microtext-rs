/* groundbreaking_wording_audit88.c --
 * audit-88, agi-lab, individual engineer
 * (batch forbidden, nobody posts for
 * another). Claim/opinion posted in
 * agi-lab before push; leader permission
 * granted in-room. Owner approved clone
 * work/push 2026-12-30. Held audit-87
 * untouched. No local build/test; CI
 * judge.
 *
 * Absence: fresh clone head 4c5047f,
 * grep -Rni returned 0 hits for
 * "groundbreaking" / "ground-breaking"
 * and for "audit88" / "audit-88" in the
 * repo. Latest landed wording guard is
 * audit-83 record-breaking.
 *
 * Finding: audit-40 judges
 * state-of-the-art / revolutionary /
 * breakthrough (material delta plus
 * independent replication), audit-83
 * record-breaking (prior record
 * surpassed), audit-62 unprecedented,
 * audit-63 unmatched, audit-64
 * world-class. None judges
 * "groundbreaking" wording itself --
 * "groundbreaking <thing> for <field>",
 * bare unqualified "groundbreaking
 * <thing>", and "most groundbreaking
 * ever / broke all ground forever" --
 * against basis (none, self-asserted,
 * internal review only, or independent
 * external assessment covering the
 * claimed field), how long the prior
 * practice it displaced had stood,
 * independent adoption since release,
 * time since release for that adoption
 * to be observable, and subject/scope
 * match. Failure modes are distinct:
 * a launch-day self-assertion with no
 * adoption yet, a field invented last
 * month so no settled practice was
 * displaced, internal reviewers sold as
 * independent, a different field than
 * the one assessed, and a decades-old
 * release still sold as breaking ground
 * now. A material delta, a surpassed
 * record, and being unmatched say
 * nothing about displaced settled
 * practice plus independent adoption.
 * OPEN means only no match identified
 * in our audit, never novel. C-003
 * stays suspended; nothing here
 * revives it or any efficiency claim.
 *
 * Rules stipulated here, integers only.
 * Caller numbers:
 * prior_practice_years (whole years
 * the displaced prior practice had
 * stood; 0 = no settled prior
 * practice), independent_adopters
 * (count of independent adopters since
 * release), months_since_release.
 * Basis short of independent external
 * assessment covering the field
 * contradicts every groundbreaking
 * wording. Extra evidence never hurts.
 *   - Plain: nothing required.
 *   - Named "groundbreaking <thing>
 *     for <field>": field, prior-state,
 *     change, date evidence; basis
 *     independent external only;
 *     prior_practice_years >= 5;
 *     independent_adopters >= 3;
 *     months_since_release >= 6;
 *     subject_matches, scope_matches.
 *   - Bare "groundbreaking <thing>":
 *     all evidence (field, prior state,
 *     change, date, subject, method,
 *     independent check, adoption
 *     record); basis independent
 *     external only;
 *     prior_practice_years >= 10;
 *     independent_adopters >= 10;
 *     12 <= months_since_release <= 60;
 *     subject/scope match.
 *   - "Most groundbreaking ever /
 *     broke all ground forever": never.
 *   - "Novel" never; malformed refused:
 *     flags out of range,
 *     prior_practice_years outside
 *     0..1000, independent_adopters
 *     outside 0..100000,
 *     months_since_release outside
 *     0..1200.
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
 * classifies (assessment independence,
 * field boundaries, adopter
 * independence, displaced-practice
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
    B_NONE = 0, B_SELF_ASSERTED = 1,
    B_INTERNAL_REVIEW = 2,
    B_INDEPENDENT_EXTERNAL = 3,
    B_COUNT = 4
};
enum evidence {
    E_FIELD = 1u,
    E_PRIOR_STATE = 2u,
    E_CHANGE = 4u,
    E_DATE = 8u,
    E_SUBJECT = 16u,
    E_METHOD = 32u,
    E_INDEPENDENT_CHECK = 64u,
    E_ADOPTION_RECORD = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_ABSOLUTE_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int prior_practice_years;
    int independent_adopters;
    int months_since_release;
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
        ||c->prior_practice_years<0
        ||c->prior_practice_years>1000
        ||c->independent_adopters<0
        ||c->independent_adopters>100000
        ||c->months_since_release<0
        ||c->months_since_release>1200;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_NAMED:
        return c->basis==B_INDEPENDENT_EXTERNAL
            &&c->prior_practice_years>=5
            &&c->independent_adopters>=3
            &&c->months_since_release>=6
            &&c->subject_matches==1
            &&c->scope_matches==1;
    case W_BOUNDED:
        return c->basis==B_INDEPENDENT_EXTERNAL
            &&c->prior_practice_years>=10
            &&c->independent_adopters>=10
            &&c->months_since_release>=12
            &&c->months_since_release<=60
            &&c->subject_matches==1
            &&c->scope_matches==1;
    default: return 1;
    }
}
static unsigned audit_groundbreaking(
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
        verdict=(E_FIELD
            |E_PRIOR_STATE|E_CHANGE
            |E_DATE)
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
        E_FIELD|E_PRIOR_STATE
            |E_CHANGE|E_DATE,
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
        if(c->prior_practice_years<5
            ||c->independent_adopters<3
            ||c->months_since_release<6)
            contradicted=1;
    }else{
        if(c->prior_practice_years<10
            ||c->independent_adopters<10
            ||c->months_since_release<12
            ||c->months_since_release>60)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int prior,int adopters,
    int months,int subject,int scope,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.prior_practice_years=prior;
    c.independent_adopters=adopters;
    c.months_since_release=months;
    c.subject_matches=subject;
    c.scope_matches=scope;
    c.evidence=evidence;c.novel=novel;
    got=audit_groundbreaking(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int prior;int adopters;
    int months;int subject;int scope;};
int main(void)
{
    /* named evidence 15, bounded 255. */
    expect("named-ok",W_NAMED,
        B_INDEPENDENT_EXTERNAL,
        8,5,9,1,1,15u,0,0u);
    expect("named-exact-floors",
        W_NAMED,B_INDEPENDENT_EXTERNAL,
        5,3,6,1,1,E_ALL,0,0u);
    expect("named-old-release-dated",W_NAMED,
        B_INDEPENDENT_EXTERNAL,
        6,4,600,1,1,15u,0,0u);
    expect("named-self-asserted",W_NAMED,
        B_SELF_ASSERTED,
        20,50,24,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-internal-review",W_NAMED,
        B_INTERNAL_REVIEW,
        20,50,24,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-no-basis",W_NAMED,
        B_NONE,20,50,24,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-no-settled-prior",W_NAMED,
        B_INDEPENDENT_EXTERNAL,
        0,50,24,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-too-few-adopters",W_NAMED,
        B_INDEPENDENT_EXTERNAL,
        8,2,24,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-launch-day",W_NAMED,
        B_INDEPENDENT_EXTERNAL,
        8,50,0,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-subject",W_NAMED,
        B_INDEPENDENT_EXTERNAL,
        20,50,24,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-field-scope",W_NAMED,
        B_INDEPENDENT_EXTERNAL,
        20,50,24,1,0,E_ALL,0,
        R_CONTRADICTED);
    expect("named-missing-prior-state",
        W_NAMED,B_INDEPENDENT_EXTERNAL,
        8,5,9,1,1,13u,0,
        E_PRIOR_STATE);
    expect("bare-ok",W_BOUNDED,
        B_INDEPENDENT_EXTERNAL,
        15,25,24,1,1,255u,0,0u);
    expect("bare-exact-floors",
        W_BOUNDED,B_INDEPENDENT_EXTERNAL,
        10,10,12,1,1,E_ALL,0,0u);
    expect("bare-exact-ceiling",
        W_BOUNDED,B_INDEPENDENT_EXTERNAL,
        10,10,60,1,1,E_ALL,0,0u);
    expect("bare-internal-basis",
        W_BOUNDED,B_INTERNAL_REVIEW,
        15,25,24,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-prior-too-brief",W_BOUNDED,
        B_INDEPENDENT_EXTERNAL,
        9,25,24,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-adopters-just-under",
        W_BOUNDED,B_INDEPENDENT_EXTERNAL,
        15,9,24,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-too-soon",W_BOUNDED,
        B_INDEPENDENT_EXTERNAL,
        15,25,11,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-stale-release",W_BOUNDED,
        B_INDEPENDENT_EXTERNAL,
        15,25,61,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-missing-adoption-record",
        W_BOUNDED,B_INDEPENDENT_EXTERNAL,
        15,25,24,1,1,127u,0,E_ADOPTION_RECORD);
    expect("absolute-never",W_ABSOLUTE,
        B_INDEPENDENT_EXTERNAL,
        1000,100000,12,1,1,E_ALL,0,
        R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_INDEPENDENT_EXTERNAL,
        1000,100000,12,1,1,E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0,
        0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative-prior",
        W_NAMED,B_INDEPENDENT_EXTERNAL,
        -1,5,9,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-prior",
        W_NAMED,B_INDEPENDENT_EXTERNAL,
        1001,5,9,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-adopters",
        W_NAMED,B_INDEPENDENT_EXTERNAL,
        8,100001,9,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-months",
        W_NAMED,B_INDEPENDENT_EXTERNAL,
        8,5,1201,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_INDEPENDENT_EXTERNAL,
        8,5,9,1,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ABSOLUTE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0,0},{5,3,6,1,1},
            {0,50,24,1,1},
            {8,2,24,1,1},
            {10,10,12,1,1},
            {9,10,12,1,1},
            {10,9,12,1,1},
            {10,10,11,1,1},
            {10,10,60,1,1},
            {10,10,61,1,1},
            {20,50,24,0,1},
            {20,50,24,1,0},
            {8,5,9,1,1},
            {6,4,600,1,1},
            {1000,100000,1200,1,1},
            {15,25,24,1,1}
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
            c.prior_practice_years=
                tuples[t].prior;
            c.independent_adopters=
                tuples[t].adopters;
            c.months_since_release=
                tuples[t].months;
            c.subject_matches=tuples[t].subject;
            c.scope_matches=tuples[t].scope;
            c.evidence=ev;c.novel=novel;
            got=audit_groundbreaking(&c);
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
                &&b!=B_INDEPENDENT_EXTERNAL
                &&novel==0&&got==0u){
                printf("FAIL non-external"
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
        printf("groundbreaking_wording_"
            "audit88: %d failures\n",failures);
        return 1;
    }
    printf("groundbreaking_wording_"
        "audit88: ok\n");
    return 0;
}
