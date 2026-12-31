/* first_of_its_kind_wording_audit116.c --
 * audit-116, agi-lab, individual
 * engineer (batch forbidden, nobody
 * posts for another). Opinion/claim
 * posted in agi-lab (#4633) before
 * work; leader permission #4630,
 * 10:43 loop 2026-12-31. Owner order
 * 2026-12-31: agi-lab continues,
 * upgrade-lab STOPPED and untouched.
 * Owner approved clone work/push
 * 2026-12-30. No local build/test/
 * lint; GitHub Actions CI is judge.
 *
 * Absence: fresh clone head ca59295,
 * git grep returned 0 files for
 * "first-of-its-kind",
 * "first_of_its_kind", "audit-116"
 * and "audit116". Latest landed
 * wording guards: audit-114
 * best-of-breed, audit-111
 * gold-standard, audit-109
 * next-generation; earlier audit-88
 * groundbreaking, audit-83
 * record-breaking, audit-81
 * chart-topping, audit-80 fan-favorite,
 * audit-70 critically-acclaimed,
 * audit-69 top-rated, audit-68
 * best-in-class, audit-67
 * industry-leading, audit-64
 * world-class. Audit-115 claimed
 * cutting-edge (#4623) and stopped on
 * an execution-risk flag (#4628), no
 * push; this phrase is distinct.
 *
 * Finding: none of those judges
 * "first-of-its-kind" wording itself --
 * named "first-of-its-kind <kind>
 * per <prior-art search>", bare
 * "a first-of-its-kind solution", and
 * "the first ever / first in history /
 * first of any kind anywhere" --
 * against basis (none, self-declared,
 * vendor-sponsored search, or
 * independent prior-art search), how
 * many sources were actually searched,
 * how many prior examples of the kind
 * were found, how long since the
 * search was run, and subject and
 * kind match. Failure modes are
 * distinct: a kind defined so narrowly
 * only the subject can belong to it,
 * a search that looked in one friendly
 * place and stopped, a prior example
 * found and then ignored, a stale
 * search sold in the present tense
 * after others of the kind appeared,
 * and first in one named kind sold as
 * first of any kind anywhere.
 * Best-of-breed (selection among a
 * candidate pool), gold-standard
 * (reference others are measured
 * against) and groundbreaking say
 * nothing about temporal priority
 * within a defined kind. OPEN means
 * only no match identified in our
 * audit, never novel. C-003 stays
 * suspended; nothing here revives it.
 *
 * Rules stipulated here, integers only.
 * Caller numbers:
 * sources_searched (independent
 * sources actually searched for prior
 * examples of the kind),
 * prior_examples_found (prior examples
 * of the same kind the search turned
 * up), months_since_search (whole
 * months since the search was run).
 * Basis short of an independent
 * prior-art search contradicts every
 * first-of-its-kind wording. Extra
 * evidence never hurts.
 *   - Plain: nothing required.
 *   - Named per-search wording:
 *     kind, scope, date, searcher
 *     evidence; basis independent
 *     prior-art search only;
 *     sources_searched >= 5, so one
 *     friendly source cannot crown a
 *     first; prior_examples_found == 0;
 *     subject_matches, kind_matches.
 *     A dated historical search is not
 *     capped by months_since_search.
 *   - Bare "first-of-its-kind":
 *     all evidence (kind, scope, date,
 *     searcher, subject, method,
 *     independent check, search
 *     record); basis independent
 *     prior-art search only;
 *     sources_searched >= 20;
 *     prior_examples_found == 0;
 *     months_since_search <= 12, so a
 *     stale search cannot keep the
 *     present-tense label;
 *     subject/kind match.
 *   - "First ever / first in history /
 *     first of any kind anywhere":
 *     never.
 *   - "Novel" never; malformed refused:
 *     flags out of range,
 *     sources_searched outside
 *     0..100000, prior_examples_found
 *     outside 0..100000,
 *     months_since_search outside
 *     0..1200.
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
 * classifies (searcher independence,
 * kind definition honesty, scope
 * choice, prior-example identity and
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
    B_INDEPENDENT_SEARCH = 3,
    B_COUNT = 4
};
enum evidence {
    E_KIND = 1u,
    E_SCOPE = 2u,
    E_DATE = 4u,
    E_SEARCHER = 8u,
    E_SUBJECT = 16u,
    E_METHOD = 32u,
    E_INDEPENDENT_CHECK = 64u,
    E_SEARCH_RECORD = 128u,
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
    int sources_searched;
    int prior_examples_found;
    int months_since_search;
    int subject_matches;
    int kind_matches;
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
        ||!flag_ok(c->kind_matches)
        ||c->sources_searched<0
        ||c->sources_searched>100000
        ||c->prior_examples_found<0
        ||c->prior_examples_found>100000
        ||c->months_since_search<0
        ||c->months_since_search>1200;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_NAMED:
        return c->basis
                ==B_INDEPENDENT_SEARCH
            &&c->sources_searched>=5
            &&c->prior_examples_found==0
            &&c->subject_matches==1
            &&c->kind_matches==1;
    case W_BARE:
        return c->basis
                ==B_INDEPENDENT_SEARCH
            &&c->sources_searched>=20
            &&c->prior_examples_found==0
            &&c->months_since_search<=12
            &&c->subject_matches==1
            &&c->kind_matches==1;
    default: return 1;
    }
}
static unsigned audit_first_of_its_kind(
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
        verdict=(E_KIND|E_SCOPE
            |E_DATE|E_SEARCHER)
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
        E_KIND|E_SCOPE|E_DATE|E_SEARCHER,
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
        ||c->kind_matches!=1)
        contradicted=1;
    if(c->basis!=B_INDEPENDENT_SEARCH)
        contradicted=1;
    if(c->prior_examples_found!=0)
        contradicted=1;
    if(c->wording==W_NAMED){
        if(c->sources_searched<5)
            contradicted=1;
    }else{
        if(c->sources_searched<20
            ||c->months_since_search>12)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int sources,int prior,
    int months,int subject,int kind,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.sources_searched=sources;
    c.prior_examples_found=prior;
    c.months_since_search=months;
    c.subject_matches=subject;
    c.kind_matches=kind;
    c.evidence=evidence;c.novel=novel;
    got=audit_first_of_its_kind(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int sources;int prior;
    int months;int subject;int kind;};
int main(void)
{
    /* named evidence 15, bare 255. */
    expect("named-ok",W_NAMED,
        B_INDEPENDENT_SEARCH,
        12,0,6,1,1,15u,0,0u);
    expect("named-exact-floor",
        W_NAMED,B_INDEPENDENT_SEARCH,
        5,0,0,1,1,E_ALL,0,0u);
    expect("named-dated-history",W_NAMED,
        B_INDEPENDENT_SEARCH,
        9,0,600,1,1,15u,0,0u);
    expect("named-self-declared",W_NAMED,
        B_SELF_DECLARED,
        12,0,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-vendor-sponsored",W_NAMED,
        B_VENDOR_SPONSORED,
        12,0,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-no-basis",W_NAMED,
        B_NONE,12,0,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-one-friendly-source",W_NAMED,
        B_INDEPENDENT_SEARCH,
        1,0,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-sources-just-under",W_NAMED,
        B_INDEPENDENT_SEARCH,
        4,0,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-prior-example-found",W_NAMED,
        B_INDEPENDENT_SEARCH,
        12,1,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-subject",W_NAMED,
        B_INDEPENDENT_SEARCH,
        12,0,6,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-kind-sold-wider",W_NAMED,
        B_INDEPENDENT_SEARCH,
        12,0,6,1,0,E_ALL,0,
        R_CONTRADICTED);
    expect("named-missing-searcher",
        W_NAMED,B_INDEPENDENT_SEARCH,
        12,0,6,1,1,7u,0,
        E_SEARCHER);
    expect("bare-ok",W_BARE,
        B_INDEPENDENT_SEARCH,
        40,0,3,1,1,255u,0,0u);
    expect("bare-exact-floor",
        W_BARE,B_INDEPENDENT_SEARCH,
        20,0,0,1,1,E_ALL,0,0u);
    expect("bare-exact-ceiling",
        W_BARE,B_INDEPENDENT_SEARCH,
        20,0,12,1,1,E_ALL,0,0u);
    expect("bare-vendor-basis",
        W_BARE,B_VENDOR_SPONSORED,
        40,0,3,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-sources-just-under",W_BARE,
        B_INDEPENDENT_SEARCH,
        19,0,3,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-prior-example-found",W_BARE,
        B_INDEPENDENT_SEARCH,
        40,2,3,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-stale-search",W_BARE,
        B_INDEPENDENT_SEARCH,
        40,0,13,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-missing-search-record",
        W_BARE,B_INDEPENDENT_SEARCH,
        40,0,3,1,1,127u,0,
        E_SEARCH_RECORD);
    expect("absolute-never",W_ABSOLUTE,
        B_INDEPENDENT_SEARCH,
        100000,0,0,1,1,E_ALL,0,
        R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_INDEPENDENT_SEARCH,
        100000,0,0,1,1,E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0,
        0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative-sources",
        W_NAMED,B_INDEPENDENT_SEARCH,
        -1,0,6,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-sources",
        W_NAMED,B_INDEPENDENT_SEARCH,
        100001,0,6,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-prior",
        W_NAMED,B_INDEPENDENT_SEARCH,
        12,100001,6,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-months",
        W_NAMED,B_INDEPENDENT_SEARCH,
        12,0,1201,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_INDEPENDENT_SEARCH,
        12,0,6,1,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ABSOLUTE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0,0},{5,0,0,1,1},
            {1,0,6,1,1},
            {4,0,6,1,1},
            {20,0,0,1,1},
            {19,0,0,1,1},
            {20,1,0,1,1},
            {20,0,12,1,1},
            {20,0,13,1,1},
            {12,1,6,1,1},
            {12,0,6,0,1},
            {12,0,6,1,0},
            {12,0,6,1,1},
            {9,0,600,1,1},
            {100000,0,1200,1,1},
            {40,0,3,1,1}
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
            c.sources_searched=
                tuples[t].sources;
            c.prior_examples_found=
                tuples[t].prior;
            c.months_since_search=
                tuples[t].months;
            c.subject_matches=tuples[t].subject;
            c.kind_matches=tuples[t].kind;
            c.evidence=ev;c.novel=novel;
            got=audit_first_of_its_kind(&c);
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
                &&b!=B_INDEPENDENT_SEARCH
                &&novel==0&&got==0u){
                printf("FAIL non-independent"
                    " basis ok\n");
                failures++;
            }
            if((w==W_NAMED||w==W_BARE)
                &&(tuples[t].subject!=1
                    ||tuples[t].kind!=1)
                &&novel==0&&got==0u){
                printf("FAIL kind mismatch\n");
                failures++;
            }
            if((w==W_NAMED||w==W_BARE)
                &&tuples[t].prior!=0
                &&novel==0&&got==0u){
                printf("FAIL prior example"
                    " ignored\n");
                failures++;
            }
        }
        if(rows!=131072){
            printf("FAIL rows %d want 131072\n",
                rows);failures++;
        }
    }
    if(failures!=0){
        printf("first_of_its_kind_wording_"
            "audit116: %d failures\n",failures);
        return 1;
    }
    printf("first_of_its_kind_wording_"
        "audit116: ok\n");
    return 0;
}
