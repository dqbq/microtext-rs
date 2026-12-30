/* award_winning_wording_audit65.c --
 * audit-65, agi-lab, individual engineer
 * (batch forbidden). Opinion + claim
 * posted in agi-lab before push; leader
 * permission in agi-lab. Owner approved
 * clone work/push 2026-12-30. No local
 * build/test; CI judge.
 *
 * Absence: at 9c142c8 clone grep found
 * 0 files for "award-winning", "award
 * winning", "award-winner", "award
 * winner" and "awards" in the whole
 * tree (grep is authority). The latest
 * wording guard is audit-64 world-class.
 * Cutting-edge / industry-leading /
 * game-changing also had 0 hits but were
 * rejected: cutting-edge is too close
 * to audit-40 state-of-the-art, and
 * industry-leading is too close to
 * audit-64 tier placement.
 *
 * Finding: audit-64 judges world-class
 * (claimed top-tier placement peers may
 * share), audit-63 unmatched (no peer
 * matching-or-better), audit-22 rank.
 * None judges award-winning wording
 * itself -- "award-winning <subject>
 * for <category> from <body> in
 * <year>", bare unqualified
 * "award-winning <product>", and
 * "most award-winning ever / in every
 * category / for everything" -- against
 * an actual win: whether the basis is
 * nothing, a self-issued or paid badge,
 * a nomination / shortlist / finalist
 * place that never won, or an award
 * actually won under independent
 * judging; how many awards were won;
 * how many entrants the award had (a
 * sole entrant winning is not a
 * contest); how long ago it was won;
 * and whether the winner is the claimed
 * subject/version and the claimed
 * category, not a predecessor, another
 * product, or another category. A
 * finalist badge, a paid badge, or an
 * award won by a different product
 * years ago is sold as "award-winning"
 * while the award, body, category and
 * year are not stated. Distinct from
 * audit-64: that is tier membership
 * with no discrete event, this asserts
 * a concrete external award event that
 * either happened to this subject or
 * did not. This gate refuses to guess:
 * caller classifies into one precise
 * wording below or leaves it plain.
 * OPEN means only no match identified
 * in our audit, never novel.
 *
 * Decides only whether one award-
 * winning-family claim is publishable
 * as worded, under definitions
 * stipulated here. Integers only.
 * Caller numbers: awards_won (awards
 * actually won by the claimed subject),
 * entrants (entries actually judged for
 * the award relied on), award_age_days
 * (days since that award was won).
 * Basis: none, self-issued/paid badge,
 * nomination/shortlist/finalist only,
 * won under independent judging. Facts:
 * subject_matches (winner is the
 * claimed subject/version),
 * category_matches (award category is
 * the claimed category). A basis short
 * of an actual independent win
 * contradicts every award-winning
 * wording, however much evidence is
 * reported. Extra evidence never hurts.
 *   - Plain: nothing required.
 *   - "Award-winning <subject> for
 *     <category> from <body> in <year>":
 *     award named, body named, year,
 *     category; basis won under
 *     independent judging only (a
 *     nomination is not a win, a paid
 *     badge is not judged); awards_won
 *     >= 1; entrants >= 2 (not a sole
 *     entrant); subject_matches and
 *     category_matches. Age is uncapped
 *     here because the year is stated,
 *     so a dated historical win stays
 *     honest as worded.
 *   - Bare "award-winning <product>":
 *     award, body, year, category,
 *     subject/version, judging method,
 *     independent check and public-
 *     record log; basis won under
 *     independent judging only;
 *     awards_won >= 1; entrants >= 10;
 *     award_age_days <= 1825 (an
 *     undated present-tense claim
 *     licenses no win older than five
 *     years; date it instead);
 *     subject_matches and
 *     category_matches.
 *   - "Most award-winning ever / in
 *     every category / for everything":
 *     never publishable. No finite award
 *     record exhausts every category,
 *     every rival or all history; name
 *     the award, body, category and
 *     year instead.
 *   - "Novel" never; malformed refused:
 *     flags out of range, awards_won
 *     outside 0..100000, entrants
 *     outside 0..1000000, award_age_days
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
 * (whether an award body is genuinely
 * independent, whether a category is
 * the one readers care about, and
 * whether evidence items are real are
 * not judged). A publishable row is
 * about stated basis, win count,
 * entrants, freshness and scope,
 * nothing wider; "ever / every
 * category / everything" never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_NAMED = 1,
    W_BOUNDED = 2, W_ABSOLUTE = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_PAID_BADGE = 1,
    B_NOMINATED = 2,
    B_WON_INDEPENDENT = 3, B_COUNT = 4
};
enum evidence {
    E_AWARD_NAMED = 1u,
    E_BODY_NAMED = 2u,
    E_YEAR = 4u,
    E_CATEGORY = 8u,
    E_SUBJECT_VERSION = 16u,
    E_JUDGING_METHOD = 32u,
    E_INDEPENDENT_CHECK = 64u,
    E_PUBLIC_RECORD_LOG = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_ABSOLUTE_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int awards_won;
    int entrants;
    int award_age_days;
    int subject_matches;
    int category_matches;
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
        ||!flag_ok(c->category_matches)
        ||c->awards_won<0
        ||c->awards_won>100000
        ||c->entrants<0
        ||c->entrants>1000000
        ||c->award_age_days<0
        ||c->award_age_days>36500;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_NAMED:
        return c->basis==B_WON_INDEPENDENT
            &&c->awards_won>=1
            &&c->entrants>=2
            &&c->subject_matches==1
            &&c->category_matches==1;
    case W_BOUNDED:
        return c->basis==B_WON_INDEPENDENT
            &&c->awards_won>=1
            &&c->entrants>=10
            &&c->award_age_days<=1825
            &&c->subject_matches==1
            &&c->category_matches==1;
    default: return 1;
    }
}
static unsigned audit_award_winning(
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
        verdict=(E_AWARD_NAMED
            |E_BODY_NAMED|E_YEAR
            |E_CATEGORY)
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
        E_AWARD_NAMED|E_BODY_NAMED
            |E_YEAR
            |E_CATEGORY,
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
        ||c->category_matches!=1)
        contradicted=1;
    if(c->basis!=B_WON_INDEPENDENT
        ||c->awards_won<1)
        contradicted=1;
    if(c->wording==W_NAMED){
        if(c->entrants<2)
            contradicted=1;
    }else{
        if(c->entrants<10
            ||c->award_age_days>1825)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int won,int entrants,
    int age,int subject,int category,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.awards_won=won;
    c.entrants=entrants;
    c.award_age_days=age;
    c.subject_matches=subject;
    c.category_matches=category;
    c.evidence=evidence;c.novel=novel;
    got=audit_award_winning(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int won;int entrants;
    int age;int subject;int category;};
int main(void)
{
    /* named evidence 15, bounded 255. */
    expect("named-ok",W_NAMED,
        B_WON_INDEPENDENT,
        1,50,30,1,1,15u,0,0u);
    expect("named-exact-floors",
        W_NAMED,B_WON_INDEPENDENT,1,2,36500,1,1,
        E_ALL,0,0u);
    expect("named-historical-dated",W_NAMED,
        B_WON_INDEPENDENT,2,20,9000,1,1,
        15u,0,0u);
    expect("named-nominated-only",W_NAMED,
        B_NOMINATED,1,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-paid-badge",W_NAMED,
        B_PAID_BADGE,1,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-no-basis",W_NAMED,
        B_NONE,1,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-zero-won",W_NAMED,
        B_WON_INDEPENDENT,0,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-sole-entrant",W_NAMED,
        B_WON_INDEPENDENT,1,1,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-product",W_NAMED,
        B_WON_INDEPENDENT,1,50,30,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-category",W_NAMED,
        B_WON_INDEPENDENT,1,50,30,1,0,E_ALL,0,
        R_CONTRADICTED);
    expect("named-missing-category",
        W_NAMED,B_WON_INDEPENDENT,1,50,30,1,1,
        7u,0,E_CATEGORY);
    expect("bare-ok",W_BOUNDED,
        B_WON_INDEPENDENT,3,500,30,1,1,255u,0,0u);
    expect("bare-exact-floors",
        W_BOUNDED,B_WON_INDEPENDENT,1,10,1825,1,1,
        E_ALL,0,0u);
    expect("bare-nominated-basis",
        W_BOUNDED,B_NOMINATED,1,500,30,1,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bare-field-too-small",
        W_BOUNDED,B_WON_INDEPENDENT,1,9,30,1,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bare-stale-win",
        W_BOUNDED,B_WON_INDEPENDENT,1,500,1826,1,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bare-missing-record-log",
        W_BOUNDED,B_WON_INDEPENDENT,1,500,30,1,1,
        127u,0,E_PUBLIC_RECORD_LOG);
    expect("absolute-never",W_ABSOLUTE,
        B_WON_INDEPENDENT,1000,100000,0,1,1,
        E_ALL,0,R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_WON_INDEPENDENT,1000,100000,0,1,1,
        E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0,
        0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative-won",
        W_NAMED,B_WON_INDEPENDENT,-1,50,30,1,1,
        E_ALL,0,R_MALFORMED);
    expect("malformed-entrants",
        W_NAMED,B_WON_INDEPENDENT,1,1000001,30,1,1,
        E_ALL,0,R_MALFORMED);
    expect("malformed-age",
        W_NAMED,B_WON_INDEPENDENT,1,50,36501,1,1,
        E_ALL,0,R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_WON_INDEPENDENT,1000,100000,0,1,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ABSOLUTE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0,0},{1,2,36500,1,1},
            {1,1,30,1,1},{0,50,30,1,1},
            {1,10,1825,1,1},
            {1,9,30,1,1},
            {1,500,1826,1,1},
            {3,500,30,1,1},
            {3,500,30,0,1},
            {3,500,30,1,0},
            {1,50,9000,1,1},
            {1,50,30,0,0},
            {2,20,9000,1,1},
            {1,2,1825,1,1},
            {1000,100000,0,1,1},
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
            c.awards_won=tuples[t].won;
            c.entrants=tuples[t].entrants;
            c.award_age_days=tuples[t].age;
            c.subject_matches=tuples[t].subject;
            c.category_matches=
                tuples[t].category;
            c.evidence=ev;c.novel=novel;
            got=audit_award_winning(&c);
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
                &&b!=B_WON_INDEPENDENT
                &&novel==0&&got==0u){
                printf("FAIL non-win basis ok\n");
                failures++;
            }
            if((w==W_NAMED||w==W_BOUNDED)
                &&(tuples[t].subject!=1
                    ||tuples[t].category!=1)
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
        printf("award_winning_wording_"
            "audit65: %d failures\n",failures);
        return 1;
    }
    printf("award_winning_wording_audit65:"
        " ok\n");
    return 0;
}
