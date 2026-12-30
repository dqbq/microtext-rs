/* fan_favorite_wording_audit80.c --
 * audit-80, agi-lab, individual engineer
 * (batch forbidden). Opinion + claim
 * posted in agi-lab (#3971) before push;
 * leader permission #3962. Owner approved
 * clone work/push 2026-12-30. No local
 * build/test; CI judge.
 *
 * Absence: fresh clone head 1350b9d,
 * tree grep returned 0 files for
 * "fan-favorite" / "fan_favorite" (also
 * customer-favorite / beloved 0).
 * Latest landed wording guard is
 * audit-70 critically-acclaimed; held
 * audit-71..79 untouched. This is a
 * different claim phrase, claimed as
 * audit-80 per leader assignment.
 *
 * Finding: audit-69 judges top-rated
 * (consumer review-platform rating
 * aggregate), audit-70 critically-
 * acclaimed (independent critics),
 * audit-68 best-in-class, audit-67
 * industry-leading, audit-66
 * best-selling, audit-65 award-winning.
 * None judges "fan-favorite" wording
 * itself -- "fan favorite among <fan
 * group> per <source> in <period>",
 * bare unqualified "fan-favorite
 * <work>", and "favorite of every fan
 * everywhere / of all time" -- against
 * basis (none, self-selected open poll,
 * incentivised/brigaded votes, or
 * independent verified-fan preference
 * survey covering the claimed group),
 * respondent count, first-choice vote
 * share, margin over the runner-up,
 * survey age, and subject/scope match.
 * Failure modes are distinct: an open
 * link poll brigaded by one fandom
 * corner, incentivised voting, a tiny
 * self-selected sample sold as "the
 * fans", and a plurality winner with a
 * 1-point lead sold as a consensus
 * favorite. A rating average, a critic
 * score, a sales rank, and an award
 * say nothing about fan preference.
 * OPEN means only no match identified
 * in our audit, never novel.
 *
 * Rules stipulated here, integers only.
 * Caller numbers: respondent_count,
 * vote_share_percent (first-choice
 * share, 0..100), margin_points (lead
 * over runner-up in percentage points,
 * 0..100), survey_age_days. Basis
 * short of independent verified-fan
 * preference survey covering scope
 * contradicts every fan-favorite
 * wording. Extra evidence never hurts.
 *   - Plain: nothing required.
 *   - Named "fan favorite among <fan
 *     group> per <source> in <period>":
 *     source, fan group, work, period
 *     evidence; basis independent
 *     verified-fan survey only;
 *     respondent_count >= 100;
 *     vote_share_percent >= 40;
 *     margin_points >= 10;
 *     subject_matches, scope_matches.
 *     Age uncapped: period is stated.
 *   - Bare "fan-favorite <work>": all
 *     evidence (source, fan group, work,
 *     period, subject, method,
 *     independent check, vote log);
 *     basis independent verified-fan
 *     survey only;
 *     respondent_count >= 1000;
 *     vote_share_percent >= 50;
 *     margin_points >= 20;
 *     survey_age_days <= 365;
 *     subject/scope match.
 *   - "Favorite of every fan everywhere
 *     / of all time": never.
 *   - "Novel" never; malformed refused:
 *     flags out of range,
 *     respondent_count outside
 *     0..10000000, vote_share_percent
 *     outside 0..100, margin_points
 *     outside 0..100, survey_age_days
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
 * classifies (fan verification, poll
 * independence, vote deduplication,
 * question wording, and evidence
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
    B_INCENTIVISED = 2,
    B_VERIFIED_FAN_SURVEY = 3, B_COUNT = 4
};
enum evidence {
    E_SOURCE_NAMED = 1u,
    E_FAN_GROUP = 2u,
    E_WORK = 4u,
    E_PERIOD = 8u,
    E_SUBJECT = 16u,
    E_METHOD = 32u,
    E_INDEPENDENT_CHECK = 64u,
    E_VOTE_LOG = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_ABSOLUTE_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int respondent_count;
    int vote_share_percent;
    int margin_points;
    int survey_age_days;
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
        ||c->respondent_count<0
        ||c->respondent_count>10000000
        ||c->vote_share_percent<0
        ||c->vote_share_percent>100
        ||c->margin_points<0
        ||c->margin_points>100
        ||c->survey_age_days<0
        ||c->survey_age_days>36500;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_NAMED:
        return c->basis==B_VERIFIED_FAN_SURVEY
            &&c->respondent_count>=100
            &&c->vote_share_percent>=40
            &&c->margin_points>=10
            &&c->subject_matches==1
            &&c->scope_matches==1;
    case W_BOUNDED:
        return c->basis==B_VERIFIED_FAN_SURVEY
            &&c->respondent_count>=1000
            &&c->vote_share_percent>=50
            &&c->margin_points>=20
            &&c->survey_age_days<=365
            &&c->subject_matches==1
            &&c->scope_matches==1;
    default: return 1;
    }
}
static unsigned audit_fan_favorite(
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
            |E_FAN_GROUP|E_WORK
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
        E_SOURCE_NAMED|E_FAN_GROUP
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
    if(c->basis!=B_VERIFIED_FAN_SURVEY)
        contradicted=1;
    if(c->wording==W_NAMED){
        if(c->respondent_count<100
            ||c->vote_share_percent<40
            ||c->margin_points<10)
            contradicted=1;
    }else{
        if(c->respondent_count<1000
            ||c->vote_share_percent<50
            ||c->margin_points<20
            ||c->survey_age_days>365)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int respondents,int share,
    int margin,int age,int subject,int scope,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.respondent_count=respondents;
    c.vote_share_percent=share;
    c.margin_points=margin;
    c.survey_age_days=age;
    c.subject_matches=subject;
    c.scope_matches=scope;
    c.evidence=evidence;c.novel=novel;
    got=audit_fan_favorite(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int respondents;int share;
    int margin;int age;int subject;int scope;};
int main(void)
{
    /* named evidence 15, bounded 255. */
    expect("named-ok",W_NAMED,
        B_VERIFIED_FAN_SURVEY,
        2400,57,24,30,1,1,15u,0,0u);
    expect("named-exact-floors",
        W_NAMED,B_VERIFIED_FAN_SURVEY,
        100,40,10,36500,1,1,E_ALL,0,0u);
    expect("named-historical-dated",W_NAMED,
        B_VERIFIED_FAN_SURVEY,
        800,48,15,9000,1,1,15u,0,0u);
    expect("named-open-poll",W_NAMED,
        B_SELF_SELECTED,
        50000,90,70,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-incentivised-votes",W_NAMED,
        B_INCENTIVISED,2400,90,70,30,1,1,
        E_ALL,0,R_CONTRADICTED);
    expect("named-no-basis",W_NAMED,
        B_NONE,2400,90,70,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-tiny-sample",W_NAMED,
        B_VERIFIED_FAN_SURVEY,
        99,100,90,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-low-share",W_NAMED,
        B_VERIFIED_FAN_SURVEY,
        2400,39,20,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-thin-margin",W_NAMED,
        B_VERIFIED_FAN_SURVEY,
        2400,41,9,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-work",W_NAMED,
        B_VERIFIED_FAN_SURVEY,
        2400,57,24,30,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-fan-group",W_NAMED,
        B_VERIFIED_FAN_SURVEY,
        2400,57,24,30,1,0,E_ALL,0,
        R_CONTRADICTED);
    expect("named-missing-fan-group",
        W_NAMED,B_VERIFIED_FAN_SURVEY,
        2400,57,24,30,1,1,13u,0,E_FAN_GROUP);
    expect("bare-ok",W_BOUNDED,
        B_VERIFIED_FAN_SURVEY,
        5000,62,35,30,1,1,255u,0,0u);
    expect("bare-exact-floors",
        W_BOUNDED,B_VERIFIED_FAN_SURVEY,
        1000,50,20,365,1,1,E_ALL,0,0u);
    expect("bare-open-poll-basis",
        W_BOUNDED,B_SELF_SELECTED,
        50000,90,70,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-too-few-respondents",
        W_BOUNDED,B_VERIFIED_FAN_SURVEY,
        999,62,35,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-plurality-not-majority",
        W_BOUNDED,B_VERIFIED_FAN_SURVEY,
        5000,49,30,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-margin-too-thin",
        W_BOUNDED,B_VERIFIED_FAN_SURVEY,
        5000,55,19,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-stale-survey",
        W_BOUNDED,B_VERIFIED_FAN_SURVEY,
        5000,62,35,366,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-missing-vote-log",
        W_BOUNDED,B_VERIFIED_FAN_SURVEY,
        5000,62,35,30,1,1,127u,0,E_VOTE_LOG);
    expect("absolute-never",W_ABSOLUTE,
        B_VERIFIED_FAN_SURVEY,
        100000,100,100,0,1,1,E_ALL,0,
        R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_VERIFIED_FAN_SURVEY,
        100000,100,100,0,1,1,E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0,0,
        0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative-respondents",
        W_NAMED,B_VERIFIED_FAN_SURVEY,
        -1,57,24,30,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-respondent-count",
        W_NAMED,B_VERIFIED_FAN_SURVEY,
        10000001,57,24,30,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-share",
        W_NAMED,B_VERIFIED_FAN_SURVEY,
        2400,101,24,30,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-margin",
        W_NAMED,B_VERIFIED_FAN_SURVEY,
        2400,57,101,30,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-age",
        W_NAMED,B_VERIFIED_FAN_SURVEY,
        2400,57,24,36501,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_VERIFIED_FAN_SURVEY,
        100000,100,100,0,1,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ABSOLUTE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0,0,0},{100,40,10,36500,1,1},
            {99,100,90,30,1,1},
            {2400,39,20,30,1,1},
            {1000,50,20,365,1,1},
            {999,62,35,30,1,1},
            {5000,49,30,30,1,1},
            {5000,55,19,30,1,1},
            {5000,62,35,366,1,1},
            {2400,57,24,30,0,1},
            {2400,57,24,30,1,0},
            {800,48,15,9000,1,1},
            {2400,41,9,30,1,1},
            {5000,62,35,30,1,1},
            {100000,100,100,0,1,1},
            {2400,57,24,30,1,1}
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
            c.respondent_count=
                tuples[t].respondents;
            c.vote_share_percent=
                tuples[t].share;
            c.margin_points=tuples[t].margin;
            c.survey_age_days=tuples[t].age;
            c.subject_matches=tuples[t].subject;
            c.scope_matches=tuples[t].scope;
            c.evidence=ev;c.novel=novel;
            got=audit_fan_favorite(&c);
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
                &&b!=B_VERIFIED_FAN_SURVEY
                &&novel==0&&got==0u){
                printf("FAIL non-survey"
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
        printf("fan_favorite_wording_"
            "audit80: %d failures\n",failures);
        return 1;
    }
    printf("fan_favorite_wording_"
        "audit80: ok\n");
    return 0;
}
