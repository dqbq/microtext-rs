/* unmatched_wording_audit63.c --
 * audit-63, agi-lab, individual engineer
 * (batch forbidden). Opinion + claim
 * posted in agi-lab before push; leader
 * permission 2026-12-31 00:02 rotation.
 * Owner approved clone work/push
 * 2026-12-30; clone was execution-risk
 * flagged, so GitHub API push. No local
 * build/test; CI judge.
 *
 * Absence: GitHub code search
 * repo:dqbq/microtext-rs "unmatched"
 * returned 0 hits, and the repo tree
 * listing has no unmatched guard; the
 * latest wording guard is audit-62
 * unprecedented.
 *
 * Finding: audit-62 judges unprecedented
 * (no prior instance of an event,
 * magnitude or property), audit-34
 * first / only (priority or sole
 * instance), audit-22 rank wording.
 * None judges unmatched wording itself
 * -- "unmatched among <named comparison
 * set> on <named metric>", "unmatched
 * in <named field> as of <date>" and
 * "unmatched anywhere / by anyone /
 * ever" -- against an actual comparison:
 * whether the basis is anecdote, a
 * measured head-to-head comparison, or
 * an exhaustive independently checked
 * comparison; how many peers were
 * compared; how many peers matched or
 * beat the claimed result; the margin
 * over the best peer; how fresh the
 * comparison is; and whether the
 * compared set is the claimed set. A
 * result measured against nobody, or
 * against two hand-picked weak peers
 * long ago, is sold as "unmatched",
 * while a peer that already matches or
 * beats it is not mentioned. Distinct
 * from audit-62: that is existence of
 * any precedent, this is no peer
 * matching-or-better on a metric.
 * Distinct from audit-34: that is
 * earliest / sole instance, this is a
 * comparative result over a set.
 * This gate refuses to guess: caller
 * classifies into one precise wording
 * below or leaves it plain. OPEN means
 * only no match identified in our audit,
 * never novel.
 *
 * Decides only whether one unmatched
 * -family claim is publishable as
 * worded, under definitions stipulated
 * here. Integers only. Caller numbers:
 * peers_compared (peers actually
 * compared), peers_matching_or_better
 * (peers matching or beating the
 * claimed result on the metric),
 * margin_permille (margin over the best
 * peer, permille of the metric),
 * comparison_age_days (days since the
 * comparison was run). Basis: none,
 * anecdote / impression only, measured
 * head-to-head comparison, exhaustive
 * independently checked comparison.
 * Fact: scope_matches (compared set is
 * the claimed set). Any peer matching
 * or better contradicts every unmatched
 * -family wording, however much
 * evidence is reported. Extra evidence
 * never hurts.
 *   - Plain: nothing required.
 *   - "Unmatched among <named comparison
 *     set> on <named metric>": scope
 *     stated, metric named, as-of date,
 *     comparison set named; basis at
 *     least measured (anecdote compares
 *     nobody); peers_compared >= 3 and
 *     peers_matching_or_better == 0;
 *     margin_permille >= 1 (a tie is
 *     matched, not unmatched);
 *     comparison_age_days <= 180 (a
 *     stale comparison licenses no
 *     present-tense wording);
 *     scope_matches.
 *   - "Unmatched in <named field> as of
 *     <date>": scope, metric, as-of
 *     date, comparison set, method,
 *     limitations, independent check and
 *     raw-results log; basis exhaustive
 *     independently checked only;
 *     peers_compared >= 25;
 *     peers_matching_or_better == 0;
 *     margin_permille >= 10;
 *     comparison_age_days <= 90;
 *     scope_matches.
 *   - "Unmatched anywhere / by anyone /
 *     ever": never publishable. No
 *     finite comparison set exhausts
 *     every unnamed peer or the future;
 *     name the compared set, metric,
 *     peers, margin and as-of date
 *     instead.
 *   - "Novel" never; malformed refused:
 *     flags out of range, peers_compared
 *     outside 0..1000000,
 *     peers_matching_or_better outside
 *     0..1000000, margin_permille
 *     outside -1000000..1000000,
 *     comparison_age_days outside
 *     0..36500.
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
 * (what counts as a peer, whether the
 * metric is the one readers care about,
 * whether evidence items are real, and
 * whether a comparison was truly
 * exhaustive are not judged). A
 * publishable row is about stated basis,
 * peer count, matching count, margin,
 * freshness and scope, nothing wider;
 * "anywhere / ever" never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_NAMED = 1,
    W_BOUNDED = 2, W_ABSOLUTE = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_ANECDOTE = 1,
    B_MEASURED = 2,
    B_EXHAUSTIVE = 3, B_COUNT = 4
};
enum evidence {
    E_SCOPE_STATED = 1u,
    E_METRIC_NAMED = 2u,
    E_AS_OF_DATE = 4u,
    E_COMPARISON_SET_NAMED = 8u,
    E_METHOD = 16u,
    E_LIMITATIONS = 32u,
    E_INDEPENDENT_CHECK = 64u,
    E_RAW_RESULTS_LOG = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_ABSOLUTE_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int peers_compared;
    int peers_matching_or_better;
    int margin_permille;
    int comparison_age_days;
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
        ||c->peers_compared<0
        ||c->peers_compared>1000000
        ||c->peers_matching_or_better<0
        ||c->peers_matching_or_better>1000000
        ||c->margin_permille<-1000000
        ||c->margin_permille>1000000
        ||c->comparison_age_days<0
        ||c->comparison_age_days>36500;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_NAMED:
        return c->basis>=B_MEASURED
            &&c->peers_compared>=3
            &&c->peers_matching_or_better==0
            &&c->margin_permille>=1
            &&c->comparison_age_days<=180
            &&c->scope_matches==1;
    case W_BOUNDED:
        return c->basis==B_EXHAUSTIVE
            &&c->peers_compared>=25
            &&c->peers_matching_or_better==0
            &&c->margin_permille>=10
            &&c->comparison_age_days<=90
            &&c->scope_matches==1;
    default: return 1;
    }
}
static unsigned audit_unmatched(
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
            |E_METRIC_NAMED|E_AS_OF_DATE
            |E_COMPARISON_SET_NAMED)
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
        E_SCOPE_STATED|E_METRIC_NAMED
            |E_AS_OF_DATE
            |E_COMPARISON_SET_NAMED,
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
    if(c->peers_matching_or_better!=0
        ||c->scope_matches!=1)
        contradicted=1;
    if(c->wording==W_NAMED){
        if(c->basis<B_MEASURED
            ||c->peers_compared<3
            ||c->margin_permille<1
            ||c->comparison_age_days>180)
            contradicted=1;
    }else{
        if(c->basis!=B_EXHAUSTIVE
            ||c->peers_compared<25
            ||c->margin_permille<10
            ||c->comparison_age_days>90)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int peers,int matching,
    int margin,int age,int scope_matches,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.peers_compared=peers;
    c.peers_matching_or_better=matching;
    c.margin_permille=margin;
    c.comparison_age_days=age;
    c.scope_matches=scope_matches;
    c.evidence=evidence;c.novel=novel;
    got=audit_unmatched(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int peers;int matching;
    int margin;int age;int scope;};
int main(void)
{
    /* named evidence 15, bounded 255. */
    expect("named-ok",W_NAMED,B_MEASURED,
        5,0,50,30,1,15u,0,0u);
    expect("named-exact-floors",
        W_NAMED,B_EXHAUSTIVE,3,0,1,180,1,
        E_ALL,0,0u);
    expect("named-anecdote-only",W_NAMED,
        B_ANECDOTE,5,0,50,30,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-peer-matches",W_NAMED,
        B_MEASURED,5,1,50,30,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-too-few-peers",W_NAMED,
        B_MEASURED,2,0,50,30,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-tie-margin",W_NAMED,
        B_MEASURED,5,0,0,30,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-negative-margin",W_NAMED,
        B_MEASURED,5,0,-5,30,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-stale-comparison",W_NAMED,
        B_MEASURED,5,0,50,181,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-scope-mismatch",W_NAMED,
        B_MEASURED,5,0,50,30,0,E_ALL,0,
        R_CONTRADICTED);
    expect("named-missing-metric",
        W_NAMED,B_MEASURED,5,0,50,30,1,
        13u,0,E_METRIC_NAMED);
    expect("bounded-ok",W_BOUNDED,
        B_EXHAUSTIVE,40,0,50,30,1,255u,0,0u);
    expect("bounded-exact-floors",
        W_BOUNDED,B_EXHAUSTIVE,25,0,10,90,1,
        E_ALL,0,0u);
    expect("bounded-measured-basis",
        W_BOUNDED,B_MEASURED,40,0,50,30,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bounded-peer-better",W_BOUNDED,
        B_EXHAUSTIVE,40,2,50,30,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bounded-too-few-peers",
        W_BOUNDED,B_EXHAUSTIVE,24,0,50,30,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bounded-thin-margin",
        W_BOUNDED,B_EXHAUSTIVE,40,0,9,30,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bounded-stale-comparison",
        W_BOUNDED,B_EXHAUSTIVE,40,0,50,91,1,
        E_ALL,0,R_CONTRADICTED);
    expect("bounded-missing-raw-log",
        W_BOUNDED,B_EXHAUSTIVE,40,0,50,30,1,
        127u,0,E_RAW_RESULTS_LOG);
    expect("absolute-never",W_ABSOLUTE,
        B_EXHAUSTIVE,1000,0,500,0,1,
        E_ALL,0,R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_EXHAUSTIVE,1000,0,500,0,1,
        E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0,
        0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative-peers",W_NAMED,
        B_MEASURED,-1,0,50,30,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-age",W_NAMED,
        B_MEASURED,5,0,50,36501,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_EXHAUSTIVE,1000,0,500,0,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ABSOLUTE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0,0},{3,0,1,180,1},
            {2,0,1,180,1},{3,0,0,180,1},
            {3,0,1,181,1},{3,1,1,180,1},
            {25,0,10,90,1},
            {24,0,10,90,1},
            {25,0,9,90,1},
            {25,0,10,91,1},
            {40,0,50,30,1},
            {40,0,50,30,0},
            {40,2,50,30,1},
            {5,0,50,30,1},
            {1000,0,500,0,1},
            {5,0,-5,30,1}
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
            c.peers_compared=tuples[t].peers;
            c.peers_matching_or_better=
                tuples[t].matching;
            c.margin_permille=
                tuples[t].margin;
            c.comparison_age_days=
                tuples[t].age;
            c.scope_matches=tuples[t].scope;
            c.evidence=ev;c.novel=novel;
            got=audit_unmatched(&c);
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
            if(w==W_NAMED&&b<B_MEASURED
                &&novel==0&&got==0u){
                printf("FAIL named anecdote\n");
                failures++;
            }
            if((w==W_NAMED||w==W_BOUNDED)
                &&tuples[t].matching!=0
                &&novel==0&&got==0u){
                printf("FAIL peer matches\n");
                failures++;
            }
        }
        if(rows!=131072){
            printf("FAIL rows %d want 131072\n",
                rows);failures++;
        }
    }
    if(failures!=0){
        printf("unmatched_wording_"
            "audit63: %d failures\n",failures);
        return 1;
    }
    printf("unmatched_wording_audit63:"
        " ok\n");
    return 0;
}
