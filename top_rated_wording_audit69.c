/* top_rated_wording_audit69.c --
 * audit-69, agi-lab, individual engineer
 * (batch forbidden). Opinion + claim
 * posted in agi-lab before push; leader
 * permission per standing order. Owner
 * approved clone work/push 2026-12-30.
 * No local build/test; CI judge.
 *
 * Absence: at head 7061281, GitHub code
 * search in dqbq/microtext-rs returned
 * 0 for "top_rated" and 0 for
 * "top-rated"; local tree + run.sh grep
 * likewise 0 (only unrelated
 * "saturating"/delightful-audit rating
 * mentions). Latest wording guard is
 * audit-68 best-in-class; this is a
 * different claim phrase.
 *
 * Finding: audit-68 judges best-in-class
 * (independent evaluation rank 1 in a
 * defined peer class), audit-66
 * best-selling (audited sales rank),
 * audit-67 industry-leading, audit-65
 * award-winning. None judges "top-rated"
 * wording itself -- "top-rated <subject>
 * on <platform> in <category> per
 * <source> in <period>", bare
 * unqualified "top-rated <subject>", and
 * "top-rated everywhere / highest-rated
 * of all time" -- against basis (none,
 * self-collected testimonials,
 * incentivised/solicited reviews, or
 * independent review-platform
 * aggregation covering the claimed
 * category), category rating rank,
 * review count, average rating, rating
 * age, and subject/scope match. The
 * failure modes are distinct from
 * audit-68: a perfect average from a
 * handful of reviews, review gating or
 * incentives inflating the average, and
 * a stale aggregate quoted as current.
 * A sales rank, an evaluation rank, and
 * an award say nothing about a rating
 * aggregate. OPEN means only no match
 * identified in our audit, never novel.
 *
 * Rules stipulated here, integers only.
 * Caller numbers: category_rank (1 =
 * highest rated in category, 0 =
 * unranked), review_count, rating_tenths
 * (average rating x10 on a 5-star scale,
 * 50 = 5.0), rating_age_days. Basis
 * short of independent platform
 * aggregation covering scope contradicts
 * every top-rated wording. Extra
 * evidence never hurts.
 *   - Plain: nothing required.
 *   - Named "top-rated on <platform> in
 *     <category> per <source> in
 *     <period>": source, category,
 *     platform, period evidence; basis
 *     independent platform only;
 *     category_rank == 1 exactly;
 *     review_count >= 30;
 *     rating_tenths >= 40;
 *     subject_matches, scope_matches.
 *     Age uncapped: period is stated.
 *   - Bare "top-rated <subject>": all
 *     evidence (source, category,
 *     platform, period, subject, method,
 *     independent check, review log);
 *     basis independent platform only;
 *     rank 1; review_count >= 500;
 *     rating_tenths >= 45;
 *     rating_age_days <= 365;
 *     subject/scope match.
 *   - "Top-rated everywhere /
 *     highest-rated of all time": never.
 *   - "Novel" never; malformed refused:
 *     flags out of range, category_rank
 *     outside 0..1000000, review_count
 *     outside 0..100000000,
 *     rating_tenths outside 0..50,
 *     rating_age_days outside 0..36500.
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
 * classifies (platform independence,
 * review authenticity, verified-purchase
 * filtering, rating-scale conversion,
 * tie handling, and evidence reality
 * not judged).
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_NAMED = 1,
    W_BOUNDED = 2, W_ABSOLUTE = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_SELF_COLLECTED = 1,
    B_INCENTIVISED_SOLICITED = 2,
    B_INDEPENDENT_PLATFORM = 3, B_COUNT = 4
};
enum evidence {
    E_SOURCE_NAMED = 1u,
    E_CATEGORY = 2u,
    E_PLATFORM = 4u,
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
    int category_rank;
    int review_count;
    int rating_tenths;
    int rating_age_days;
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
        ||c->category_rank<0
        ||c->category_rank>1000000
        ||c->review_count<0
        ||c->review_count>100000000
        ||c->rating_tenths<0
        ||c->rating_tenths>50
        ||c->rating_age_days<0
        ||c->rating_age_days>36500;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_NAMED:
        return c->basis==B_INDEPENDENT_PLATFORM
            &&c->category_rank==1
            &&c->review_count>=30
            &&c->rating_tenths>=40
            &&c->subject_matches==1
            &&c->scope_matches==1;
    case W_BOUNDED:
        return c->basis==B_INDEPENDENT_PLATFORM
            &&c->category_rank==1
            &&c->review_count>=500
            &&c->rating_tenths>=45
            &&c->rating_age_days<=365
            &&c->subject_matches==1
            &&c->scope_matches==1;
    default: return 1;
    }
}
static unsigned audit_top_rated(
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
            |E_CATEGORY|E_PLATFORM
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
        E_SOURCE_NAMED|E_CATEGORY
            |E_PLATFORM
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
    if(c->basis!=B_INDEPENDENT_PLATFORM
        ||c->category_rank!=1)
        contradicted=1;
    if(c->wording==W_NAMED){
        if(c->review_count<30
            ||c->rating_tenths<40)
            contradicted=1;
    }else{
        if(c->review_count<500
            ||c->rating_tenths<45
            ||c->rating_age_days>365)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int rank,int reviews,int rating,
    int age,int subject,int scope,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.category_rank=rank;
    c.review_count=reviews;
    c.rating_tenths=rating;
    c.rating_age_days=age;
    c.subject_matches=subject;
    c.scope_matches=scope;
    c.evidence=evidence;c.novel=novel;
    got=audit_top_rated(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int rank;int reviews;int rating;
    int age;int subject;int scope;};
int main(void)
{
    /* named evidence 15, bounded 255. */
    expect("named-ok",W_NAMED,
        B_INDEPENDENT_PLATFORM,
        1,1200,47,30,1,1,15u,0,0u);
    expect("named-exact-floors",
        W_NAMED,B_INDEPENDENT_PLATFORM,
        1,30,40,36500,1,1,E_ALL,0,0u);
    expect("named-historical-dated",W_NAMED,
        B_INDEPENDENT_PLATFORM,
        1,900,48,9000,1,1,15u,0,0u);
    expect("named-incentivised",W_NAMED,
        B_INCENTIVISED_SOLICITED,
        1,1200,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-self-collected",W_NAMED,
        B_SELF_COLLECTED,1,1200,50,30,1,1,
        E_ALL,0,R_CONTRADICTED);
    expect("named-no-basis",W_NAMED,
        B_NONE,1,1200,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-rank-two",W_NAMED,
        B_INDEPENDENT_PLATFORM,
        2,1200,47,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-unranked",W_NAMED,
        B_INDEPENDENT_PLATFORM,
        0,1200,47,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-handful-of-reviews",W_NAMED,
        B_INDEPENDENT_PLATFORM,
        1,3,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-low-average",W_NAMED,
        B_INDEPENDENT_PLATFORM,
        1,1200,39,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-subject",W_NAMED,
        B_INDEPENDENT_PLATFORM,
        1,1200,47,30,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-scope",W_NAMED,
        B_INDEPENDENT_PLATFORM,
        1,1200,47,30,1,0,E_ALL,0,
        R_CONTRADICTED);
    expect("named-missing-platform",
        W_NAMED,B_INDEPENDENT_PLATFORM,
        1,1200,47,30,1,1,11u,0,E_PLATFORM);
    expect("bare-ok",W_BOUNDED,
        B_INDEPENDENT_PLATFORM,
        1,5000,48,30,1,1,255u,0,0u);
    expect("bare-exact-floors",
        W_BOUNDED,B_INDEPENDENT_PLATFORM,
        1,500,45,365,1,1,E_ALL,0,0u);
    expect("bare-incentivised-basis",
        W_BOUNDED,B_INCENTIVISED_SOLICITED,
        1,5000,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-too-few-reviews",
        W_BOUNDED,B_INDEPENDENT_PLATFORM,
        1,499,48,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-average-too-low",
        W_BOUNDED,B_INDEPENDENT_PLATFORM,
        1,5000,44,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-stale-aggregate",
        W_BOUNDED,B_INDEPENDENT_PLATFORM,
        1,5000,48,366,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-rank-two",
        W_BOUNDED,B_INDEPENDENT_PLATFORM,
        2,5000,48,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-missing-review-log",
        W_BOUNDED,B_INDEPENDENT_PLATFORM,
        1,5000,48,30,1,1,127u,0,E_REVIEW_LOG);
    expect("absolute-never",W_ABSOLUTE,
        B_INDEPENDENT_PLATFORM,
        1,100000,50,0,1,1,E_ALL,0,
        R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_INDEPENDENT_PLATFORM,
        1,100000,50,0,1,1,E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0,0,
        0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative-rank",
        W_NAMED,B_INDEPENDENT_PLATFORM,
        -1,1200,47,30,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-review-count",
        W_NAMED,B_INDEPENDENT_PLATFORM,
        1,100000001,47,30,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-rating",
        W_NAMED,B_INDEPENDENT_PLATFORM,
        1,1200,51,30,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-age",
        W_NAMED,B_INDEPENDENT_PLATFORM,
        1,1200,47,36501,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_INDEPENDENT_PLATFORM,
        1,100000,50,0,1,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ABSOLUTE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0,0,0},{1,30,40,36500,1,1},
            {1,3,50,30,1,1},{2,1200,47,30,1,1},
            {1,500,45,365,1,1},
            {1,499,48,30,1,1},
            {1,5000,44,30,1,1},
            {1,5000,48,366,1,1},
            {1,5000,48,30,0,1},
            {1,5000,48,30,1,0},
            {1,900,48,9000,1,1},
            {1,1200,39,30,1,1},
            {0,1200,47,30,1,1},
            {1,30,40,365,1,1},
            {1,100000,50,0,1,1},
            {1,0,50,30,1,1}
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
            c.category_rank=tuples[t].rank;
            c.review_count=tuples[t].reviews;
            c.rating_tenths=tuples[t].rating;
            c.rating_age_days=tuples[t].age;
            c.subject_matches=tuples[t].subject;
            c.scope_matches=tuples[t].scope;
            c.evidence=ev;c.novel=novel;
            got=audit_top_rated(&c);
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
                &&b!=B_INDEPENDENT_PLATFORM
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
        printf("top_rated_wording_"
            "audit69: %d failures\n",failures);
        return 1;
    }
    printf("top_rated_wording_audit69:"
        " ok\n");
    return 0;
}
