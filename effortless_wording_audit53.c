/* effortless_wording_audit53.c --
 * audit-53, agi-lab, individual engineer
 * (batch forbidden). Opinion posted in
 * agi-lab before this file; leader
 * permission #2933 noted. Owner
 * explicitly approved clone work/push
 * despite flags 2026-12-30; no local
 * build/test; CI is the judge.
 *
 * Finding: audit-52 judges seamless
 * wording (friction over journeys),
 * audit-51 flawless, audit-50
 * efficiency, audit-49 robustness,
 * audit-48 accuracy. None judges
 * effort wording itself -- "low-
 * effort", "near-effortless" and
 * "effortless / zero-effort" --
 * against tracked help requests over
 * completed tasks: whether effort was
 * merely anecdotal, tracked for one
 * release, or tracked across repeated
 * releases with external reports; how
 * many releases back it; the help/
 * tasks ratio; and whether the latest
 * observed release is the release
 * claimed. No help request yet is sold
 * as "effortless"; one quiet release
 * is sold as "near-effortless"; zero
 * recorded help on tiny task counts is
 * sold as proof no effort exists.
 * Distinct from audit-52: that gate
 * counts friction events in journeys,
 * this counts help requests against
 * completed tasks -- a journey can be
 * frictionless yet effortful, and a
 * task can need no help yet chafe.
 * Code search for "effortless",
 * "painless", "intuitive" and
 * "user-friendly" in this repo each
 * returned 0 hits when checked on
 * 6302eb1. This gate refuses to
 * guess: caller classifies into one
 * precise wording below or leaves it
 * plain. OPEN means only no match
 * identified in our audit, never
 * novel.
 *
 * Decides only whether one effort-
 * family claim is publishable as
 * worded, under definitions stipulated
 * here. Integers only; ratios in basis
 * points by cross-multiplication, no
 * floating point. Caller numbers:
 * help (tracked help requests), tasks
 * (completed comparable tasks),
 * releases. Basis: none, anecdotal/
 * internal only, tracked single
 * release, tracked repeated releases.
 * Fact: same_version (latest observed
 * release is the claimed release).
 * Summary consistency: tasks must be
 * positive for any effort-family
 * wording. Extra evidence never hurts.
 *   - Plain: nothing required.
 *   - "Low-effort": task-log,
 *     effort-definition, task-method,
 *     version-pins; basis at least
 *     tracked single (anecdotes track
 *     nothing); releases >= 1;
 *     help/tasks <= 2%; same release.
 *   - "Near-effortless": task-log,
 *     effort-definition, task-method,
 *     version-pins, external-reports,
 *     triage-policy; basis tracked
 *     repeated only (one quiet release
 *     can be luck or silence);
 *     releases >= 3; help/tasks
 *     <= 0.2%; same release.
 *   - "Effortless / zero-effort":
 *     never publishable. No finite
 *     task count proves no effort
 *     exists for the next user; name
 *     tracked help, tasks, period
 *     instead.
 *   - "Novel" never; malformed
 *     refused: flags out of range,
 *     counts outside 0..10000000,
 *     releases outside 0..10000.
 * Grid: 4 wordings x 4 bases x 16
 * tuples x 256 evidence x novel =
 * 131072 rows vs oracle restating
 * rules as required-evidence table
 * plus inverted comparisons, plus
 * hand fixtures. Own code, libc only,
 * no Python. Honest-claims auditing
 * is classical prior art, surveyed to
 * avoid laundering, not claimed; no
 * novelty/AGI claim, claims stay
 * narrowed (Condition 8). Limits:
 * synthetic rows, caller classifies
 * and supplies numbers (help fairness
 * in substance, task representativeness,
 * unreported effort and silent
 * abandonment are not judged). A
 * publishable row is about stated
 * basis, releases, ratio and release,
 * nothing wider; "effortless / zero-
 * effort" never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_LOW_EFFORT = 1,
    W_NEAR = 2, W_EFFORTLESS = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_ANECDOTAL = 1,
    B_SINGLE = 2, B_REPEATED = 3,
    B_COUNT = 4
};
enum evidence {
    E_TASK_LOG = 1u,
    E_EFFORT_DEF = 2u,
    E_TASK_METHOD = 4u,
    E_VERSION_PINS = 8u,
    E_EXTERNAL = 16u,
    E_TRIAGE = 32u,
    E_MONITORING = 64u,
    E_REPRO = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_EFFORTLESS_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int help; int tasks;
    int releases; int same_version;
    unsigned evidence; int novel;
};
static int flag_ok(int v){ return v==0||v==1; }
static int count_ok(int v)
{ return v>=0 && v<=10000000; }
static int malformed(const struct claim *c)
{
    return c->wording<0||c->wording>=W_COUNT
        ||c->basis<0||c->basis>=B_COUNT
        ||c->evidence>E_ALL
        ||!flag_ok(c->novel)
        ||!flag_ok(c->same_version)
        ||!count_ok(c->help)
        ||!count_ok(c->tasks)
        ||c->releases<0||c->releases>10000;
}
static int ratio_ok(const struct claim *c, long bp)
{
    return c->tasks>0
        && (long)c->help*10000L
            <= bp*(long)c->tasks;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_LOW_EFFORT:
        return c->basis>=B_SINGLE
            &&c->releases>=1
            &&ratio_ok(c,200L)
            &&c->same_version==1;
    case W_NEAR:
        return c->basis==B_REPEATED
            &&c->releases>=3
            &&ratio_ok(c,20L)
            &&c->same_version==1;
    default: return 1;
    }
}
static unsigned audit_effortless(
    const struct claim *c)
{
    unsigned verdict;
    if (malformed(c)){
        verdict=R_MALFORMED;
        if(c->novel==1) verdict|=R_NOVEL_WORDING;
        if(c->wording==W_EFFORTLESS)
            verdict|=R_EFFORTLESS_WORDING;
        return verdict;
    }
    if(c->novel==1||c->wording==W_EFFORTLESS){
        verdict=0u;
        if(c->novel==1) verdict|=R_NOVEL_WORDING;
        if(c->wording==W_EFFORTLESS)
            verdict|=R_EFFORTLESS_WORDING;
        return verdict;
    }
    if(c->wording==W_PLAIN) return 0u;
    if(c->wording==W_LOW_EFFORT)
        verdict=(E_TASK_LOG|E_EFFORT_DEF
            |E_TASK_METHOD|E_VERSION_PINS)
            &~c->evidence;
    else
        verdict=(E_TASK_LOG|E_EFFORT_DEF
            |E_TASK_METHOD|E_VERSION_PINS
            |E_EXTERNAL|E_TRIAGE)
            &~c->evidence;
    if(!arithmetic_ok(c)) verdict|=R_CONTRADICTED;
    return verdict;
}
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT]={
        0u,
        E_TASK_LOG|E_EFFORT_DEF
            |E_TASK_METHOD|E_VERSION_PINS,
        E_TASK_LOG|E_EFFORT_DEF
            |E_TASK_METHOD|E_VERSION_PINS
            |E_EXTERNAL|E_TRIAGE,
        0u
    };
    unsigned verdict; int contradicted=0;
    if(malformed(c))
        return R_MALFORMED
            |(c->novel==1?R_NOVEL_WORDING:0u)
            |(c->wording==W_EFFORTLESS
                ?R_EFFORTLESS_WORDING:0u);
    if(c->novel==1||c->wording==W_EFFORTLESS)
        return (c->novel==1?R_NOVEL_WORDING:0u)
            |(c->wording==W_EFFORTLESS
                ?R_EFFORTLESS_WORDING:0u);
    verdict=required[c->wording]&~c->evidence;
    if(c->wording==W_PLAIN) return verdict;
    if(c->tasks<=0) contradicted=1;
    if(c->wording==W_LOW_EFFORT){
        if(c->basis<B_SINGLE||c->releases<1
            ||(long)c->help*10000L
                >200L*(long)c->tasks
            ||c->same_version!=1)
            contradicted=1;
    }else{
        if(c->basis!=B_REPEATED||c->releases<3
            ||(long)c->help*10000L
                >20L*(long)c->tasks
            ||c->same_version!=1)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int help,int tasks,
    int releases,int same_version,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.help=help;c.tasks=tasks;
    c.releases=releases;
    c.same_version=same_version;
    c.evidence=evidence;c.novel=novel;
    got=audit_effortless(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int help;int tasks;
    int releases;int same;};
int main(void)
{
    /* low-help evidence 15, near 63. */
    expect("low-ok",W_LOW_EFFORT,B_SINGLE,
        10,1000,1,1,15u,0,0u);
    expect("low-exact-2pct",W_LOW_EFFORT,
        B_REPEATED,20,1000,2,1,E_ALL,0,0u);
    expect("low-anecdotal-only",W_LOW_EFFORT,
        B_ANECDOTAL,0,1000,9,1,E_ALL,0,
        R_CONTRADICTED);
    expect("low-no-releases",W_LOW_EFFORT,
        B_SINGLE,1,1000,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("low-above-2pct",W_LOW_EFFORT,
        B_SINGLE,21,1000,2,1,E_ALL,0,
        R_CONTRADICTED);
    expect("low-stale",W_LOW_EFFORT,
        B_SINGLE,10,1000,2,0,E_ALL,0,
        R_CONTRADICTED);
    expect("low-missing-task-method",
        W_LOW_EFFORT,B_SINGLE,10,1000,1,1,11u,0,
        E_TASK_METHOD);
    expect("low-zero-tasks",W_LOW_EFFORT,
        B_SINGLE,0,0,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("low-many-help",W_LOW_EFFORT,
        B_SINGLE,200,1000,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("near-ok",W_NEAR,B_REPEATED,
        1,10000,4,1,63u,0,0u);
    expect("near-exact-0.2pct",W_NEAR,
        B_REPEATED,2,1000,3,1,E_ALL,0,0u);
    expect("near-single-release-basis",W_NEAR,
        B_SINGLE,0,10000,9,1,E_ALL,0,
        R_CONTRADICTED);
    expect("near-few-releases",W_NEAR,
        B_REPEATED,0,10000,2,1,E_ALL,0,
        R_CONTRADICTED);
    expect("near-above-0.2pct",W_NEAR,
        B_REPEATED,3,1000,4,1,E_ALL,0,
        R_CONTRADICTED);
    expect("near-missing-external",W_NEAR,
        B_REPEATED,1,10000,4,1,47u,0,
        E_EXTERNAL);
    expect("effortless-never",W_EFFORTLESS,
        B_REPEATED,0,1000000,100,1,E_ALL,0,
        R_EFFORTLESS_WORDING);
    expect("effortless-plus-novel",
        W_EFFORTLESS,B_REPEATED,0,1000000,
        100,1,E_ALL,1,
        R_EFFORTLESS_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative",W_LOW_EFFORT,
        B_SINGLE,-1,1000,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-releases",W_LOW_EFFORT,
        B_SINGLE,1,1000,-1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-evidence",W_EFFORTLESS,
        B_REPEATED,0,10000,4,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_EFFORTLESS_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0},{20,1000,1,1},
            {21,1000,1,1},{1,1000,0,1},
            {10,1000,1,1},{10,1000,1,0},
            {2,1000,3,1},{3,1000,3,1},
            {1,10000,4,1},
            {0,10000,2,1},
            {0,0,1,1},{0,1000,9,1},
            {200,1000,1,1},{3,1000,4,1},
            {0,1000000,100,1},{0,1000,0,0}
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
            c.help=tuples[t].help;
            c.tasks=tuples[t].tasks;
            c.releases=tuples[t].releases;
            c.same_version=tuples[t].same;
            c.evidence=ev;c.novel=novel;
            got=audit_effortless(&c);
            want=oracle(&c);rows++;
            if(got!=want){
                printf("FAIL grid w=%d b=%d t=%d"
                    " ev=%u novel=%d got=%u"
                    " want=%u\n",w,b,t,ev,novel,
                    got,want);failures++;
            }
            if(w==W_EFFORTLESS
                &&!(got&R_EFFORTLESS_WORDING)){
                printf("FAIL effortless ok\n");
                failures++;
            }
            if(novel==1&&!(got&R_NOVEL_WORDING)){
                printf("FAIL novel ok\n");
                failures++;
            }
            if(w==W_NEAR&&b!=B_REPEATED
                &&novel==0&&got==0u){
                printf("FAIL near single\n");
                failures++;
            }
            if(w==W_LOW_EFFORT&&b<B_SINGLE
                &&novel==0&&got==0u){
                printf("FAIL low anecdotal\n");
                failures++;
            }
        }
        if(rows!=131072){
            printf("FAIL rows %d want 131072\n",
                rows);failures++;
        }
    }
    if(failures!=0){
        printf("effortless_wording_audit53:"
            " %d failures\n",failures);
        return 1;
    }
    printf("effortless_wording_audit53: ok\n");
    return 0;
}
