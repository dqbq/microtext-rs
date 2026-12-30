/* critically_acclaimed_wording_audit70.c --
 * audit-70, agi-lab, individual engineer
 * (batch forbidden). Opinion + claim
 * posted in agi-lab before push; leader
 * permission per standing order. Owner
 * approved clone work/push 2026-12-30.
 * No local build/test; CI judge.
 *
 * Absence: candidate "award-winning"
 * is PRESENT (audit-65) at head
 * 991a734, so this guard pivots per
 * instructions to an absent superlative.
 * At 991a734 tree grep returned 0 files
 * for "critically-acclaimed" /
 * "critically_acclaimed"; run.sh
 * likewise 0. (GitHub code search
 * returned empty even for the present
 * "award-winning", so the tree is the
 * authority.) Latest wording guard is
 * audit-69 top-rated; this is a
 * different claim phrase.
 *
 * Finding: audit-69 judges top-rated
 * (consumer review-platform aggregate),
 * audit-68 best-in-class (independent
 * evaluation rank 1 in a peer class),
 * audit-67 industry-leading, audit-66
 * best-selling, audit-65 award-winning
 * (award jury). None judges
 * "critically-acclaimed" wording itself
 * -- "critically acclaimed <work> by
 * <critics> per <source> in <period>",
 * bare unqualified "critically
 * acclaimed <work>", and "most
 * critically acclaimed ever / acclaimed
 * by every critic everywhere" --
 * against basis (none, self-selected
 * pull-quotes, paid/sponsored reviews,
 * or independent critics aggregate
 * covering the claimed work), critic
 * count, positive-review share,
 * aggregate score, latest-review age,
 * and subject/scope match. The failure
 * modes are distinct: three glowing
 * pull-quotes cherry-picked from a
 * mostly negative reception, paid
 * placements quoted as criticism, and
 * decades-old reviews for a different
 * cut/edition sold as current acclaim.
 * A consumer average, a sales rank, an
 * evaluation rank, and an award say
 * nothing about critical reception.
 * OPEN means only no match identified
 * in our audit, never novel.
 *
 * Rules stipulated here, integers only.
 * Caller numbers: critic_count,
 * positive_percent (share of counted
 * reviews that are positive, 0..100),
 * score_tenths (aggregate score x10 on
 * a 10-point scale, 100 = 10.0),
 * latest_review_age_days. Basis short
 * of independent critics aggregate
 * covering scope contradicts every
 * critically-acclaimed wording. Extra
 * evidence never hurts.
 *   - Plain: nothing required.
 *   - Named "critically acclaimed by
 *     <critics> per <source> in
 *     <period>": source, critics, work,
 *     period evidence; basis independent
 *     critics aggregate only;
 *     critic_count >= 5;
 *     positive_percent >= 80;
 *     score_tenths >= 75;
 *     subject_matches, scope_matches.
 *     Age uncapped: period is stated.
 *   - Bare "critically acclaimed
 *     <work>": all evidence (source,
 *     critics, work, period, subject,
 *     method, independent check, review
 *     log); basis independent critics
 *     aggregate only; critic_count >= 20;
 *     positive_percent >= 90;
 *     score_tenths >= 85;
 *     latest_review_age_days <= 1095;
 *     subject/scope match.
 *   - "Most critically acclaimed ever /
 *     acclaimed by every critic
 *     everywhere": never.
 *   - "Novel" never; malformed refused:
 *     flags out of range, critic_count
 *     outside 0..1000000,
 *     positive_percent outside 0..100,
 *     score_tenths outside 0..100,
 *     latest_review_age_days outside
 *     0..36500.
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
 * classifies (critic independence,
 * positive/negative classification,
 * score normalisation across scales,
 * pull-quote fidelity, and evidence
 * reality not judged).
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_NAMED = 1,
    W_BOUNDED = 2, W_ABSOLUTE = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_SELF_SELECTED = 1,
    B_PAID_SPONSORED = 2,
    B_INDEPENDENT_CRITICS = 3, B_COUNT = 4
};
enum evidence {
    E_SOURCE_NAMED = 1u,
    E_CRITICS = 2u,
    E_WORK = 4u,
    E_PERIOD = 8u,
    E_SUBJECT = 16u,
    E_METHOD = 32u,
    E_INDEPENDENT_CHECK = 64u,
    E_REVIEW_LOG = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_ABSOLUTE_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int critic_count;
    int positive_percent;
    int score_tenths;
    int latest_review_age_days;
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
        ||c->critic_count<0
        ||c->critic_count>1000000
        ||c->positive_percent<0
        ||c->positive_percent>100
        ||c->score_tenths<0
        ||c->score_tenths>100
        ||c->latest_review_age_days<0
        ||c->latest_review_age_days>36500;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_NAMED:
        return c->basis==B_INDEPENDENT_CRITICS
            &&c->critic_count>=5
            &&c->positive_percent>=80
            &&c->score_tenths>=75
            &&c->subject_matches==1
            &&c->scope_matches==1;
    case W_BOUNDED:
        return c->basis==B_INDEPENDENT_CRITICS
            &&c->critic_count>=20
            &&c->positive_percent>=90
            &&c->score_tenths>=85
            &&c->latest_review_age_days<=1095
            &&c->subject_matches==1
            &&c->scope_matches==1;
    default: return 1;
    }
}
static unsigned audit_critically_acclaimed(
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
            |E_CRITICS|E_WORK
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
        E_SOURCE_NAMED|E_CRITICS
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
    if(c->basis!=B_INDEPENDENT_CRITICS)
        contradicted=1;
    if(c->wording==W_NAMED){
        if(c->critic_count<5
            ||c->positive_percent<80
            ||c->score_tenths<75)
            contradicted=1;
    }else{
        if(c->critic_count<20
            ||c->positive_percent<90
            ||c->score_tenths<85
            ||c->latest_review_age_days>1095)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int critics,int positive,
    int score,int age,int subject,int scope,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.critic_count=critics;
    c.positive_percent=positive;
    c.score_tenths=score;
    c.latest_review_age_days=age;
    c.subject_matches=subject;
    c.scope_matches=scope;
    c.evidence=evidence;c.novel=novel;
    got=audit_critically_acclaimed(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int critics;int positive;
    int score;int age;int subject;int scope;};
int main(void)
{
    /* named evidence 15, bounded 255. */
    expect("named-ok",W_NAMED,
        B_INDEPENDENT_CRITICS,
        42,93,88,30,1,1,15u,0,0u);
    expect("named-exact-floors",
        W_NAMED,B_INDEPENDENT_CRITICS,
        5,80,75,36500,1,1,E_ALL,0,0u);
    expect("named-historical-dated",W_NAMED,
        B_INDEPENDENT_CRITICS,
        30,90,85,9000,1,1,15u,0,0u);
    expect("named-paid-sponsored",W_NAMED,
        B_PAID_SPONSORED,
        42,100,100,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-self-selected-quotes",W_NAMED,
        B_SELF_SELECTED,42,100,100,30,1,1,
        E_ALL,0,R_CONTRADICTED);
    expect("named-no-basis",W_NAMED,
        B_NONE,42,100,100,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-too-few-critics",W_NAMED,
        B_INDEPENDENT_CRITICS,
        4,100,100,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-three-pull-quotes",W_NAMED,
        B_INDEPENDENT_CRITICS,
        3,100,100,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-mostly-negative",W_NAMED,
        B_INDEPENDENT_CRITICS,
        42,79,88,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-low-score",W_NAMED,
        B_INDEPENDENT_CRITICS,
        42,93,74,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-work",W_NAMED,
        B_INDEPENDENT_CRITICS,
        42,93,88,30,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-edition",W_NAMED,
        B_INDEPENDENT_CRITICS,
        42,93,88,30,1,0,E_ALL,0,
        R_CONTRADICTED);
    expect("named-missing-critics",
        W_NAMED,B_INDEPENDENT_CRITICS,
        42,93,88,30,1,1,13u,0,E_CRITICS);
    expect("bare-ok",W_BOUNDED,
        B_INDEPENDENT_CRITICS,
        120,95,90,30,1,1,255u,0,0u);
    expect("bare-exact-floors",
        W_BOUNDED,B_INDEPENDENT_CRITICS,
        20,90,85,1095,1,1,E_ALL,0,0u);
    expect("bare-paid-basis",
        W_BOUNDED,B_PAID_SPONSORED,
        120,100,100,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-too-few-critics",
        W_BOUNDED,B_INDEPENDENT_CRITICS,
        19,95,90,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-positive-too-low",
        W_BOUNDED,B_INDEPENDENT_CRITICS,
        120,89,90,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-score-too-low",
        W_BOUNDED,B_INDEPENDENT_CRITICS,
        120,95,84,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-stale-reviews",
        W_BOUNDED,B_INDEPENDENT_CRITICS,
        120,95,90,1096,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-missing-review-log",
        W_BOUNDED,B_INDEPENDENT_CRITICS,
        120,95,90,30,1,1,127u,0,E_REVIEW_LOG);
    expect("absolute-never",W_ABSOLUTE,
        B_INDEPENDENT_CRITICS,
        10000,100,100,0,1,1,E_ALL,0,
        R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_INDEPENDENT_CRITICS,
        10000,100,100,0,1,1,E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0,0,
        0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative-critics",
        W_NAMED,B_INDEPENDENT_CRITICS,
        -1,93,88,30,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-critic-count",
        W_NAMED,B_INDEPENDENT_CRITICS,
        1000001,93,88,30,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-positive-percent",
        W_NAMED,B_INDEPENDENT_CRITICS,
        42,101,88,30,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-score",
        W_NAMED,B_INDEPENDENT_CRITICS,
        42,93,101,30,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-age",
        W_NAMED,B_INDEPENDENT_CRITICS,
        42,93,88,36501,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_INDEPENDENT_CRITICS,
        10000,100,100,0,1,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ABSOLUTE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0,0,0},{5,80,75,36500,1,1},
            {3,100,100,30,1,1},
            {4,100,100,30,1,1},
            {20,90,85,1095,1,1},
            {19,95,90,30,1,1},
            {120,89,90,30,1,1},
            {120,95,84,30,1,1},
            {120,95,90,1096,1,1},
            {42,93,88,30,0,1},
            {42,93,88,30,1,0},
            {30,90,85,9000,1,1},
            {42,79,88,30,1,1},
            {42,93,74,30,1,1},
            {10000,100,100,0,1,1},
            {42,93,88,30,1,1}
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
            c.critic_count=tuples[t].critics;
            c.positive_percent=
                tuples[t].positive;
            c.score_tenths=tuples[t].score;
            c.latest_review_age_days=
                tuples[t].age;
            c.subject_matches=tuples[t].subject;
            c.scope_matches=tuples[t].scope;
            c.evidence=ev;c.novel=novel;
            got=audit_critically_acclaimed(&c);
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
                &&b!=B_INDEPENDENT_CRITICS
                &&novel==0&&got==0u){
                printf("FAIL non-independent"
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
        printf("critically_acclaimed_wording_"
            "audit70: %d failures\n",failures);
        return 1;
    }
    printf("critically_acclaimed_wording_"
        "audit70: ok\n");
    return 0;
}
