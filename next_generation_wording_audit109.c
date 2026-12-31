/* next_generation_wording_audit109.c --
 * audit-109, agi-lab, individual
 * engineer (batch forbidden, nobody
 * posts for another). Opinion/claim
 * posted in agi-lab before work;
 * leader brainGAS permission 09:31
 * loop 2026-12-31; no new owner
 * message (last #2398). audit-108 was
 * stopped by execution-risk flag and
 * is untouched. Owner approved clone
 * work/push 2026-12-30. No local
 * build/test; CI judge.
 *
 * Absence: fresh clone head 3c583dc,
 * git grep returned 0 hits for
 * "next-generation" / "next_generation"
 * and for "audit109" / "audit-109".
 * Latest landed wording guard is
 * audit-88 groundbreaking; earlier
 * audit-83 record-breaking, audit-81
 * chart-topping, audit-80 fan-favorite.
 *
 * Finding: none of those judges
 * "next-generation" wording itself --
 * named "next-generation <thing>
 * succeeding <predecessor> for
 * <scope>", bare unqualified
 * "next-generation <thing>", and
 * "final generation / next-generation
 * forever" -- against basis (none,
 * self-declared version bump,
 * internal roadmap label, or
 * independent external comparison
 * against the immediate predecessor),
 * how long that predecessor had
 * stood, the measured capability
 * delta over it, time since release,
 * and subject/scope match. Failure
 * modes are distinct: a rename or
 * version bump with no measured
 * delta, a predecessor invented the
 * same week so no generation turned
 * over, a delta measured against a
 * straw-man ancestor instead of the
 * immediate predecessor, internal
 * roadmap language sold as external
 * fact, and a release already
 * superseded still sold as the next
 * generation now. Groundbreaking
 * (displaced practice plus adoption)
 * and record-breaking (prior record
 * surpassed) say nothing about a
 * generational step over a named
 * immediate predecessor. OPEN means
 * only no match identified in our
 * audit, never novel. C-003 stays
 * suspended; nothing here revives it.
 *
 * Rules stipulated here, integers
 * only. Caller numbers:
 * predecessor_age_months (whole
 * months the immediate predecessor
 * had stood at succession; 0 = no
 * settled predecessor),
 * delta_permille (measured capability
 * change versus that predecessor on
 * the named metric, permille; may be
 * negative), months_since_release.
 * Basis short of independent external
 * comparison against the immediate
 * predecessor contradicts every
 * next-generation wording. Extra
 * evidence never hurts.
 *   - Plain: nothing required.
 *   - Named succeeding wording:
 *     predecessor, metric, delta, date
 *     evidence; basis independent
 *     external only;
 *     predecessor_age_months >= 12;
 *     delta_permille >= 100;
 *     subject_matches, scope_matches.
 *     Dated historical succession is
 *     not capped by months_since_release.
 *   - Bare "next-generation <thing>":
 *     all evidence (predecessor,
 *     metric, delta, date, subject,
 *     method, independent check,
 *     migration record); basis
 *     independent external only;
 *     predecessor_age_months >= 24;
 *     delta_permille >= 250;
 *     months_since_release <= 24, so a
 *     stale, superseded release cannot
 *     keep the present-tense label;
 *     subject/scope match.
 *   - "Final generation / next-
 *     generation forever / beyond all
 *     generations": never.
 *   - "Novel" never; malformed
 *     refused: flags out of range,
 *     predecessor_age_months outside
 *     0..1200, delta_permille outside
 *     -1000..100000,
 *     months_since_release outside
 *     0..1200.
 * Grid: 4 wordings x 4 bases x 16
 * tuples x 256 evidence x novel =
 * 131072 rows vs oracle restating
 * rules as required-evidence table
 * plus inverted comparisons, plus
 * hand fixtures positive/negative per
 * wording. Atomic refusal: any
 * refusal bit makes verdict nonzero,
 * never a partial pass. Own code,
 * libc only, no Python. Honest-claims
 * auditing is classical prior art,
 * not claimed; no novelty / AGI claim
 * (Condition 8). Limits: synthetic
 * rows; caller classifies (comparison
 * independence, predecessor identity,
 * metric choice, delta measurement,
 * and evidence reality not judged).
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_NAMED = 1,
    W_BARE = 2, W_ABSOLUTE = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_VERSION_BUMP = 1,
    B_INTERNAL_ROADMAP = 2,
    B_INDEPENDENT_EXTERNAL = 3,
    B_COUNT = 4
};
enum evidence {
    E_PREDECESSOR = 1u,
    E_METRIC = 2u,
    E_DELTA = 4u,
    E_DATE = 8u,
    E_SUBJECT = 16u,
    E_METHOD = 32u,
    E_INDEPENDENT_CHECK = 64u,
    E_MIGRATION_RECORD = 128u,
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
    int predecessor_age_months;
    int delta_permille;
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
        ||c->predecessor_age_months<0
        ||c->predecessor_age_months>1200
        ||c->delta_permille<-1000
        ||c->delta_permille>100000
        ||c->months_since_release<0
        ||c->months_since_release>1200;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_NAMED:
        return c->basis==B_INDEPENDENT_EXTERNAL
            &&c->predecessor_age_months>=12
            &&c->delta_permille>=100
            &&c->subject_matches==1
            &&c->scope_matches==1;
    case W_BARE:
        return c->basis==B_INDEPENDENT_EXTERNAL
            &&c->predecessor_age_months>=24
            &&c->delta_permille>=250
            &&c->months_since_release<=24
            &&c->subject_matches==1
            &&c->scope_matches==1;
    default: return 1;
    }
}
static unsigned audit_next_generation(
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
        verdict=(E_PREDECESSOR
            |E_METRIC|E_DELTA|E_DATE)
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
        E_PREDECESSOR|E_METRIC
            |E_DELTA|E_DATE,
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
        if(c->predecessor_age_months<12
            ||c->delta_permille<100)
            contradicted=1;
    }else{
        if(c->predecessor_age_months<24
            ||c->delta_permille<250
            ||c->months_since_release>24)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int age,int delta,
    int months,int subject,int scope,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.predecessor_age_months=age;
    c.delta_permille=delta;
    c.months_since_release=months;
    c.subject_matches=subject;
    c.scope_matches=scope;
    c.evidence=evidence;c.novel=novel;
    got=audit_next_generation(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int age;int delta;
    int months;int subject;int scope;};
int main(void)
{
    /* named evidence 15, bare 255. */
    expect("named-ok",W_NAMED,
        B_INDEPENDENT_EXTERNAL,
        36,400,6,1,1,15u,0,0u);
    expect("named-exact-floors",
        W_NAMED,B_INDEPENDENT_EXTERNAL,
        12,100,0,1,1,E_ALL,0,0u);
    expect("named-dated-history",W_NAMED,
        B_INDEPENDENT_EXTERNAL,
        48,900,600,1,1,15u,0,0u);
    expect("named-version-bump-only",W_NAMED,
        B_VERSION_BUMP,
        36,400,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-internal-roadmap",W_NAMED,
        B_INTERNAL_ROADMAP,
        36,400,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-no-basis",W_NAMED,
        B_NONE,36,400,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-no-settled-predecessor",
        W_NAMED,B_INDEPENDENT_EXTERNAL,
        0,400,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-rename-no-delta",W_NAMED,
        B_INDEPENDENT_EXTERNAL,
        36,0,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-regression",W_NAMED,
        B_INDEPENDENT_EXTERNAL,
        36,-50,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-subject",W_NAMED,
        B_INDEPENDENT_EXTERNAL,
        36,400,6,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-strawman-scope",W_NAMED,
        B_INDEPENDENT_EXTERNAL,
        36,400,6,1,0,E_ALL,0,
        R_CONTRADICTED);
    expect("named-missing-predecessor",
        W_NAMED,B_INDEPENDENT_EXTERNAL,
        36,400,6,1,1,14u,0,
        E_PREDECESSOR);
    expect("bare-ok",W_BARE,
        B_INDEPENDENT_EXTERNAL,
        60,800,3,1,1,255u,0,0u);
    expect("bare-exact-floors",
        W_BARE,B_INDEPENDENT_EXTERNAL,
        24,250,0,1,1,E_ALL,0,0u);
    expect("bare-exact-ceiling",
        W_BARE,B_INDEPENDENT_EXTERNAL,
        24,250,24,1,1,E_ALL,0,0u);
    expect("bare-internal-basis",
        W_BARE,B_INTERNAL_ROADMAP,
        60,800,3,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-predecessor-too-young",W_BARE,
        B_INDEPENDENT_EXTERNAL,
        23,800,3,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-delta-just-under",
        W_BARE,B_INDEPENDENT_EXTERNAL,
        60,249,3,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-stale-superseded",W_BARE,
        B_INDEPENDENT_EXTERNAL,
        60,800,25,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-missing-migration-record",
        W_BARE,B_INDEPENDENT_EXTERNAL,
        60,800,3,1,1,127u,0,
        E_MIGRATION_RECORD);
    expect("absolute-never",W_ABSOLUTE,
        B_INDEPENDENT_EXTERNAL,
        1200,100000,0,1,1,E_ALL,0,
        R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_INDEPENDENT_EXTERNAL,
        1200,100000,0,1,1,E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0,
        0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative-age",
        W_NAMED,B_INDEPENDENT_EXTERNAL,
        -1,400,6,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-age",
        W_NAMED,B_INDEPENDENT_EXTERNAL,
        1201,400,6,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-delta-low",
        W_NAMED,B_INDEPENDENT_EXTERNAL,
        36,-1001,6,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-delta-high",
        W_NAMED,B_INDEPENDENT_EXTERNAL,
        36,100001,6,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-months",
        W_NAMED,B_INDEPENDENT_EXTERNAL,
        36,400,1201,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_INDEPENDENT_EXTERNAL,
        36,400,6,1,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ABSOLUTE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0,0},{12,100,0,1,1},
            {0,400,6,1,1},
            {36,0,6,1,1},
            {24,250,0,1,1},
            {23,250,0,1,1},
            {24,249,0,1,1},
            {24,250,24,1,1},
            {24,250,25,1,1},
            {36,-50,6,1,1},
            {36,400,6,0,1},
            {36,400,6,1,0},
            {36,400,6,1,1},
            {48,900,600,1,1},
            {1200,100000,1200,1,1},
            {60,800,3,1,1}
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
            c.predecessor_age_months=
                tuples[t].age;
            c.delta_permille=tuples[t].delta;
            c.months_since_release=
                tuples[t].months;
            c.subject_matches=tuples[t].subject;
            c.scope_matches=tuples[t].scope;
            c.evidence=ev;c.novel=novel;
            got=audit_next_generation(&c);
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
        printf("next_generation_wording_"
            "audit109: %d failures\n",failures);
        return 1;
    }
    printf("next_generation_wording_"
        "audit109: ok\n");
    return 0;
}
