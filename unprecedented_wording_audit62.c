/* unprecedented_wording_audit62.c --
 * audit-62, agi-lab, individual engineer
 * (batch forbidden). Opinion/claim posted
 * in agi-lab before push; leader
 * permission ~23:41. Owner approved clone
 * work/push 2026-12-30; clone was
 * execution-risk flagged, so GitHub API
 * push. No local build/test; CI judge.
 *
 * Correction on record: audit-62 first
 * claimed "revolutionary" on a code-search
 * 0 that proved false; repo grep showed
 * audit-40 already judges revolutionary /
 * breakthrough, so that claim was
 * withdrawn in agi-lab and this term
 * claimed instead. Absence for this term:
 * repo grep over a fresh clone at main
 * 02404f7 found 0 files containing
 * "unprecedented".
 *
 * Finding: audit-61 judges turnkey,
 * audit-60 enterprise-ready, audit-59
 * production-ready. Audit-40 judges
 * revolutionary / breakthrough (material
 * delta over a baseline plus replication)
 * and audit-34 judges first / only
 * (an instance exists; priority or
 * sole-instance over a scope). None
 * judges unprecedented wording itself --
 * "unprecedented in <named scope / record
 * set>", "unprecedented in <named field
 * over a named period>" and
 * "unprecedented ever / in all history"
 * -- against a prior-instance search:
 * whether the basis is anecdote, a
 * systematic search of a named record
 * set, or an exhaustive independently
 * checked search; how many prior
 * instances were found; how many records
 * and years were actually covered; how
 * fresh the search is; and whether the
 * searched scope is the claimed scope.
 * A result nobody on the team remembers
 * seeing is sold as "unprecedented"; no
 * record set was searched, the closest
 * prior work is not discussed, and one
 * prior instance in the same scope
 * already exists. Distinct from
 * audit-40: that is size of improvement,
 * this is existence of any precedent.
 * Distinct from audit-34: that is
 * earliest / sole instance, this is no
 * prior instance of the claimed event,
 * magnitude or property, with stipulated
 * record, year and freshness floors.
 * This gate refuses to guess: caller
 * classifies into one precise wording
 * below or leaves it plain. OPEN means
 * only no match identified in our audit,
 * never novel.
 *
 * Decides only whether one unprecedented
 * -family claim is publishable as
 * worded, under definitions stipulated
 * here. Integers only. Caller numbers:
 * prior_instances (prior instances found
 * in the claimed scope), records_searched
 * (records actually examined),
 * years_covered (years of the record the
 * search covers), search_age_days (days
 * since the search was run). Basis:
 * none, anecdote / memory only,
 * systematic search of a named record
 * set, exhaustive independently checked
 * search. Fact: scope_matches (searched
 * scope is the claimed scope). Any prior
 * instance contradicts every
 * unprecedented-family wording, however
 * much evidence is reported. Extra
 * evidence never hurts.
 *   - Plain: nothing required.
 *   - "Unprecedented in <named scope /
 *     record set>": scope stated, search
 *     method, as-of date, record set
 *     named; basis at least systematic
 *     (anecdote searches nothing);
 *     prior_instances == 0;
 *     records_searched >= 100 and
 *     years_covered >= 1 (stipulated
 *     floors, not a claim they suffice
 *     for every scope); search_age_days
 *     <= 180 (a stale search licenses no
 *     present-tense wording);
 *     scope_matches.
 *   - "Unprecedented in <named field
 *     over a named period>": scope,
 *     method, as-of date, record set,
 *     limitations, closest-prior-work
 *     review, independent check and
 *     reproducible search log; basis
 *     exhaustive independently checked
 *     only; prior_instances == 0;
 *     records_searched >= 10000;
 *     years_covered >= 10;
 *     search_age_days <= 90;
 *     scope_matches.
 *   - "Unprecedented ever / in all
 *     history / for anyone": never
 *     publishable. No finite record set
 *     exhausts all history or every
 *     unnamed scope; name the searched
 *     scope, records, years and as-of
 *     date instead.
 *   - "Novel" never; malformed refused:
 *     flags out of range, prior_instances
 *     outside 0..1000000, records_searched
 *     outside 0..100000000, years_covered
 *     outside 0..10000, search_age_days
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
 * (what counts as a prior instance,
 * whether the record set represents the
 * scope, whether evidence items are
 * real, and whether a search was truly
 * exhaustive are not judged). A
 * publishable row is about stated basis,
 * prior count, records, years, freshness
 * and scope, nothing wider; "ever / in
 * all history" never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_NAMED = 1,
    W_BOUNDED = 2, W_ABSOLUTE = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_ANECDOTE = 1,
    B_SYSTEMATIC = 2,
    B_EXHAUSTIVE = 3, B_COUNT = 4
};
enum evidence {
    E_SCOPE_STATED = 1u,
    E_SEARCH_METHOD = 2u,
    E_AS_OF_DATE = 4u,
    E_RECORD_SET_NAMED = 8u,
    E_LIMITATIONS = 16u,
    E_CLOSEST_PRIOR_REVIEW = 32u,
    E_INDEPENDENT_CHECK = 64u,
    E_SEARCH_LOG = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_ABSOLUTE_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int prior_instances;
    int records_searched;
    int years_covered;
    int search_age_days;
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
        ||!flag_ok(c->scope_matches)
        ||c->prior_instances<0
        ||c->prior_instances>1000000
        ||c->records_searched<0
        ||c->records_searched>100000000
        ||c->years_covered<0
        ||c->years_covered>10000
        ||c->search_age_days<0
        ||c->search_age_days>36500;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_NAMED:
        return c->basis>=B_SYSTEMATIC
            &&c->prior_instances==0
            &&c->records_searched>=100
            &&c->years_covered>=1
            &&c->search_age_days<=180
            &&c->scope_matches==1;
    case W_BOUNDED:
        return c->basis==B_EXHAUSTIVE
            &&c->prior_instances==0
            &&c->records_searched>=10000
            &&c->years_covered>=10
            &&c->search_age_days<=90
            &&c->scope_matches==1;
    default: return 1;
    }
}
static unsigned audit_unprecedented(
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
        verdict=(E_SCOPE_STATED
            |E_SEARCH_METHOD|E_AS_OF_DATE
            |E_RECORD_SET_NAMED)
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
        E_SCOPE_STATED|E_SEARCH_METHOD
            |E_AS_OF_DATE|E_RECORD_SET_NAMED,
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
    if(c->prior_instances!=0
        ||c->scope_matches!=1)
        contradicted=1;
    if(c->wording==W_NAMED){
        if(c->basis<B_SYSTEMATIC
            ||c->records_searched<100
            ||c->years_covered<1
            ||c->search_age_days>180)
            contradicted=1;
    }else{
        if(c->basis!=B_EXHAUSTIVE
            ||c->records_searched<10000
            ||c->years_covered<10
            ||c->search_age_days>90)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int prior,int records,
    int years,int age,int scope_matches,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.prior_instances=prior;
    c.records_searched=records;
    c.years_covered=years;
    c.search_age_days=age;
    c.scope_matches=scope_matches;
    c.evidence=evidence;c.novel=novel;
    got=audit_unprecedented(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int prior;int records;
    int years;int age;int scope;};
int main(void)
{
    /* named evidence 15, bounded 255. */
    expect("named-ok",W_NAMED,B_SYSTEMATIC,
        0,500,5,30,1,15u,0,0u);
    expect("named-exact-floors",
        W_NAMED,B_EXHAUSTIVE,0,100,1,180,1,
        E_ALL,0,0u);
    expect("named-anecdote-only",W_NAMED,
        B_ANECDOTE,0,500,5,30,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-prior-exists",W_NAMED,
        B_SYSTEMATIC,1,500,5,30,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-too-few-records",W_NAMED,
        B_SYSTEMATIC,0,99,5,30,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-no-years",W_NAMED,
        B_SYSTEMATIC,0,500,0,30,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-stale-search",W_NAMED,
        B_SYSTEMATIC,0,500,5,181,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-scope-mismatch",W_NAMED,
        B_SYSTEMATIC,0,500,5,30,0,E_ALL,0,
        R_CONTRADICTED);
    expect("named-missing-method",
        W_NAMED,B_SYSTEMATIC,0,500,5,30,1,
        13u,0,E_SEARCH_METHOD);
    expect("bounded-ok",W_BOUNDED,
        B_EXHAUSTIVE,0,50000,25,30,1,255u,0,0u);
    expect("bounded-exact-floors",
        W_BOUNDED,B_EXHAUSTIVE,0,10000,10,90,1,
        E_ALL,0,0u);
    expect("bounded-systematic-basis",
        W_BOUNDED,B_SYSTEMATIC,0,50000,25,30,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bounded-prior-exists",W_BOUNDED,
        B_EXHAUSTIVE,2,50000,25,30,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bounded-too-few-records",
        W_BOUNDED,B_EXHAUSTIVE,0,9999,25,30,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bounded-too-few-years",
        W_BOUNDED,B_EXHAUSTIVE,0,50000,9,30,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bounded-stale-search",
        W_BOUNDED,B_EXHAUSTIVE,0,50000,25,91,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bounded-missing-search-log",
        W_BOUNDED,B_EXHAUSTIVE,0,50000,25,30,1,
        127u,0,E_SEARCH_LOG);
    expect("absolute-never",W_ABSOLUTE,
        B_EXHAUSTIVE,0,100000,100,0,1,
        E_ALL,0,R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_EXHAUSTIVE,0,100000,100,0,1,
        E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0,
        0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative-prior",W_NAMED,
        B_SYSTEMATIC,-1,500,5,30,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-age",W_NAMED,
        B_SYSTEMATIC,0,500,5,36501,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_EXHAUSTIVE,0,50000,25,30,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ABSOLUTE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0,0},{0,100,1,180,1},
            {0,99,1,180,1},{0,100,0,180,1},
            {0,100,1,181,1},{1,100,1,180,1},
            {0,10000,10,90,1},
            {0,9999,10,90,1},
            {0,10000,9,90,1},
            {0,10000,10,91,1},
            {0,50000,25,30,1},
            {0,50000,25,30,0},
            {2,50000,25,30,1},
            {0,100,5,10,1},
            {0,100000,100,0,1},
            {0,10,0,0,0}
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
            c.prior_instances=tuples[t].prior;
            c.records_searched=
                tuples[t].records;
            c.years_covered=tuples[t].years;
            c.search_age_days=tuples[t].age;
            c.scope_matches=tuples[t].scope;
            c.evidence=ev;c.novel=novel;
            got=audit_unprecedented(&c);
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
            if(w==W_BOUNDED&&b!=B_EXHAUSTIVE
                &&novel==0&&got==0u){
                printf("FAIL bounded basis\n");
                failures++;
            }
            if(w==W_NAMED&&b<B_SYSTEMATIC
                &&novel==0&&got==0u){
                printf("FAIL named anecdote\n");
                failures++;
            }
            if((w==W_NAMED||w==W_BOUNDED)
                &&tuples[t].prior!=0
                &&novel==0&&got==0u){
                printf("FAIL prior exists\n");
                failures++;
            }
        }
        if(rows!=131072){
            printf("FAIL rows %d want 131072\n",
                rows);failures++;
        }
    }
    if(failures!=0){
        printf("unprecedented_wording_"
            "audit62: %d failures\n",failures);
        return 1;
    }
    printf("unprecedented_wording_audit62:"
        " ok\n");
    return 0;
}
