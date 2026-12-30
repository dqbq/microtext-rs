/* best_selling_wording_audit66.c --
 * audit-66, agi-lab, individual engineer
 * (batch forbidden). Claim + opinion
 * posted in agi-lab before push; leader
 * permission in agi-lab. Owner approved
 * clone work/push 2026-12-30; clone
 * flagged, so GitHub API push. No local
 * build/test; CI judge.
 *
 * Absence: at 94cac17 clone grep found
 * 0 files for "best-selling",
 * "bestselling", "best seller",
 * "best-seller", "bestseller", "best
 * selling", "top-selling", "top
 * seller", "sales rank" and "units
 * sold" in the whole tree (grep is
 * authority; code-search API was rate
 * limited and is not claimed). Latest
 * main tree checked again before push:
 * no audit66 / best-selling file. The
 * latest wording guard is audit-65
 * award-winning. Eco-friendly /
 * sustainable / endorsed / compliant /
 * innovative / premium also had 0 hits;
 * best-selling was chosen as a concrete
 * sales fact, not a vague virtue word.
 *
 * Finding: audit-65 judges award-
 * winning (a discrete award event),
 * audit-64 world-class (tier placement
 * peers may share), audit-63 unmatched,
 * audit-22 rank (generic ranking).
 * None judges best-selling wording
 * itself -- "best-selling <subject> in
 * <category> in <market> in <period>
 * per <source>", bare unqualified
 * "best-selling <product>" /
 * "bestseller", and "best-selling ever
 * / of all time / everywhere / in
 * every category" -- against actual
 * sales: whether the basis is nothing,
 * the seller's own internal estimate
 * (or shipments counted as sales), a
 * single-store / single-channel subset
 * chart, or independently audited /
 * independently reported sales covering
 * the claimed scope; whether the
 * subject actually ranks first by sales
 * in that scope, not second or merely
 * "a" seller; how many competing
 * products the category/market had (a
 * sole product is not a contest); how
 * long ago the sales period ended; and
 * whether the top seller is the claimed
 * subject/version and the claimed
 * category/market/channel scope, not a
 * predecessor, another product, a
 * narrower category, or one retailer
 * sold as the whole market. A #1 spot
 * in one shop last decade, or the
 * seller's own estimate, is sold as
 * "best-selling" while source,
 * category, market and period are not
 * stated. Distinct from audit-22: that
 * is generic rank placement; this
 * asserts sales volume leadership in a
 * named category, market and period on
 * an audited sales basis, with method
 * (units vs revenue, returns) part of
 * the evidence. Distinct from audit-65:
 * no award event, a measured sales
 * ordering that decays as periods pass.
 * This gate refuses to guess: caller
 * classifies into one precise wording
 * below or leaves it plain. OPEN means
 * only no match identified in our
 * audit, never novel.
 *
 * Decides only whether one best-
 * selling-family claim is publishable
 * as worded, under definitions
 * stipulated here. Integers only.
 * Caller numbers: sales_rank (sales
 * rank of the claimed subject in the
 * claimed scope, 1 = top, 0 =
 * unranked), competing_products
 * (products actually selling in that
 * category/market in the period),
 * period_age_days (days since the
 * sales period relied on ended). Basis:
 * none, internal estimate / shipments,
 * single-store subset chart, audited
 * sales covering the claimed scope.
 * Facts: subject_matches (top seller is
 * the claimed subject/version),
 * scope_matches (category, market and
 * channel measured are the claimed
 * ones). A basis short of audited
 * sales covering the scope contradicts
 * every best-selling wording, however
 * much evidence is reported. Extra
 * evidence never hurts.
 *   - Plain: nothing required.
 *   - "Best-selling <subject> in
 *     <category> in <market> in <period>
 *     per <source>": source named,
 *     category, market, period; basis
 *     audited sales only (an internal
 *     estimate is not sales, a subset
 *     chart is not the market);
 *     sales_rank == 1 exactly;
 *     competing_products >= 2 (not a
 *     sole product); subject_matches
 *     and scope_matches. Age is uncapped
 *     here because the period is stated,
 *     so a dated historical lead stays
 *     honest as worded.
 *   - Bare "best-selling <product>" /
 *     "bestseller": source, category,
 *     market, period, subject/version,
 *     method (units vs revenue, returns
 *     handling), independent check and
 *     sales-record log; basis audited
 *     sales only; sales_rank == 1;
 *     competing_products >= 10;
 *     period_age_days <= 365 (an undated
 *     present-tense claim licenses no
 *     sales period that ended over a
 *     year ago; date it instead);
 *     subject_matches and scope_matches.
 *   - "Best-selling ever / of all time
 *     / everywhere / in every category":
 *     never publishable. No finite sales
 *     record exhausts every category,
 *     every market or all history; name
 *     the category, market, period and
 *     source instead.
 *   - "Novel" never; malformed refused:
 *     flags out of range, sales_rank
 *     outside 0..1000000,
 *     competing_products outside
 *     0..1000000, period_age_days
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
 * (whether a sales auditor is genuinely
 * independent, whether a category is
 * the one readers care about, tie
 * handling at rank 1, and whether
 * evidence items are real are not
 * judged). A publishable row is about
 * stated basis, sales rank, competing
 * products, freshness and scope,
 * nothing wider; "ever / of all time /
 * everywhere" never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_NAMED = 1,
    W_BOUNDED = 2, W_ABSOLUTE = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_INTERNAL_ESTIMATE = 1,
    B_SUBSET_CHART = 2,
    B_AUDITED_SALES = 3, B_COUNT = 4
};
enum evidence {
    E_SOURCE_NAMED = 1u,
    E_CATEGORY = 2u,
    E_MARKET = 4u,
    E_PERIOD = 8u,
    E_SUBJECT_VERSION = 16u,
    E_METHOD = 32u,
    E_INDEPENDENT_CHECK = 64u,
    E_SALES_LOG = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_ABSOLUTE_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int sales_rank;
    int competing_products;
    int period_age_days;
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
        ||c->sales_rank<0
        ||c->sales_rank>1000000
        ||c->competing_products<0
        ||c->competing_products>1000000
        ||c->period_age_days<0
        ||c->period_age_days>36500;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_NAMED:
        return c->basis==B_AUDITED_SALES
            &&c->sales_rank==1
            &&c->competing_products>=2
            &&c->subject_matches==1
            &&c->scope_matches==1;
    case W_BOUNDED:
        return c->basis==B_AUDITED_SALES
            &&c->sales_rank==1
            &&c->competing_products>=10
            &&c->period_age_days<=365
            &&c->subject_matches==1
            &&c->scope_matches==1;
    default: return 1;
    }
}
static unsigned audit_best_selling(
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
            |E_CATEGORY|E_MARKET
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
            |E_MARKET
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
    if(c->basis!=B_AUDITED_SALES
        ||c->sales_rank!=1)
        contradicted=1;
    if(c->wording==W_NAMED){
        if(c->competing_products<2)
            contradicted=1;
    }else{
        if(c->competing_products<10
            ||c->period_age_days>365)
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
    c.sales_rank=rank;
    c.competing_products=competing;
    c.period_age_days=age;
    c.subject_matches=subject;
    c.scope_matches=scope;
    c.evidence=evidence;c.novel=novel;
    got=audit_best_selling(&c);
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
        B_AUDITED_SALES,
        1,50,30,1,1,15u,0,0u);
    expect("named-exact-floors",
        W_NAMED,B_AUDITED_SALES,1,2,36500,1,1,
        E_ALL,0,0u);
    expect("named-historical-dated",W_NAMED,
        B_AUDITED_SALES,1,20,9000,1,1,
        15u,0,0u);
    expect("named-subset-chart",W_NAMED,
        B_SUBSET_CHART,1,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-internal-estimate",W_NAMED,
        B_INTERNAL_ESTIMATE,1,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-no-basis",W_NAMED,
        B_NONE,1,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-rank-two",W_NAMED,
        B_AUDITED_SALES,2,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-unranked",W_NAMED,
        B_AUDITED_SALES,0,50,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-sole-product",W_NAMED,
        B_AUDITED_SALES,1,1,30,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-product",W_NAMED,
        B_AUDITED_SALES,1,50,30,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-scope",W_NAMED,
        B_AUDITED_SALES,1,50,30,1,0,E_ALL,0,
        R_CONTRADICTED);
    expect("named-missing-period",
        W_NAMED,B_AUDITED_SALES,1,50,30,1,1,
        7u,0,E_PERIOD);
    expect("bare-ok",W_BOUNDED,
        B_AUDITED_SALES,1,500,30,1,1,255u,0,0u);
    expect("bare-exact-floors",
        W_BOUNDED,B_AUDITED_SALES,1,10,365,1,1,
        E_ALL,0,0u);
    expect("bare-subset-basis",
        W_BOUNDED,B_SUBSET_CHART,1,500,30,1,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bare-field-too-small",
        W_BOUNDED,B_AUDITED_SALES,1,9,30,1,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bare-stale-period",
        W_BOUNDED,B_AUDITED_SALES,1,500,366,1,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bare-rank-two",
        W_BOUNDED,B_AUDITED_SALES,2,500,30,1,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bare-missing-sales-log",
        W_BOUNDED,B_AUDITED_SALES,1,500,30,1,1,
        127u,0,E_SALES_LOG);
    expect("absolute-never",W_ABSOLUTE,
        B_AUDITED_SALES,1,100000,0,1,1,
        E_ALL,0,R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_AUDITED_SALES,1,100000,0,1,1,
        E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0,
        0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative-rank",
        W_NAMED,B_AUDITED_SALES,-1,50,30,1,1,
        E_ALL,0,R_MALFORMED);
    expect("malformed-competing",
        W_NAMED,B_AUDITED_SALES,1,1000001,30,1,1,
        E_ALL,0,R_MALFORMED);
    expect("malformed-age",
        W_NAMED,B_AUDITED_SALES,1,50,36501,1,1,
        E_ALL,0,R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_AUDITED_SALES,1,100000,0,1,1,256u,1,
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
            c.sales_rank=tuples[t].rank;
            c.competing_products=
                tuples[t].competing;
            c.period_age_days=tuples[t].age;
            c.subject_matches=tuples[t].subject;
            c.scope_matches=
                tuples[t].scope;
            c.evidence=ev;c.novel=novel;
            got=audit_best_selling(&c);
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
                &&b!=B_AUDITED_SALES
                &&novel==0&&got==0u){
                printf("FAIL non-audited basis ok\n");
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
        printf("best_selling_wording_"
            "audit66: %d failures\n",failures);
        return 1;
    }
    printf("best_selling_wording_audit66:"
        " ok\n");
    return 0;
}
