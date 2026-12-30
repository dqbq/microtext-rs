/* magical_wording_audit56.c --
 * audit-56, agi-lab, individual engineer
 * (batch forbidden). Opinion/claim
 * posted in agi-lab (#3056) before
 * this file; leader permission
 * rotation 21:45 2026-12-30 noted.
 * Owner explicitly approved clone
 * work/push despite flags 2026-12-30;
 * no local build/test; CI is judge.
 *
 * Finding: audit-55 judges delightful
 * wording (reported positive affect
 * over respondents), audit-54
 * foolproof (misuse over attempts),
 * audit-53 effortless (help over
 * tasks), audit-52 seamless (friction
 * over journeys), audit-51 flawless
 * (defects over exposure). None judges
 * magical wording itself -- "mostly
 * automated", "magical" and "pure
 * magic / works by magic for
 * everyone" -- against tracked
 * automatic completions (eligible
 * attempts finished with no visible
 * manual step) over all eligible
 * attempts: whether automation was
 * merely anecdotal, tracked for one
 * release, or tracked across repeated
 * releases with external reports; how
 * many releases back it; the
 * automatic/eligible ratio; and
 * whether the latest observed release
 * is the release claimed. A staged
 * demo is sold as "magical"; manual
 * fallbacks and ineligible attempts
 * are quietly dropped from the
 * denominator story; one automated
 * release is sold as proof it just
 * works for everyone. Distinct from
 * audit-55: users can delight in a
 * manual tool and hate an automated
 * one; delight is reported affect,
 * magic here is claimed absence of
 * visible steps. Distinct from
 * audit-53: effortless counts help
 * sought, magical counts attempts
 * completed with no manual step at
 * all, helped or not. Absence: fresh
 * clone of main at 70b266d, grep for
 * "magical" returns only audit-55's
 * comment listing it among absent
 * candidates (0 guards); mostly-
 * automated / pure magic / works by
 * magic return no hits. This gate
 * refuses to guess: caller classifies
 * into one precise wording below or
 * leaves it plain. OPEN means only no
 * match identified in our audit, never
 * novel.
 *
 * Decides only whether one magic-
 * family claim is publishable as
 * worded, under definitions stipulated
 * here. Integers only; ratios in basis
 * points by cross-multiplication, no
 * floating point. Caller numbers:
 * automatic (eligible attempts done
 * with no manual step), eligible (all
 * comparable eligible attempts),
 * releases. Basis: none,
 * anecdotal/internal only, tracked
 * single release, tracked repeated
 * releases. Fact: same_version
 * (latest observed release is the
 * claimed release). Summary
 * consistency: eligible must be
 * positive and automatic must not
 * exceed eligible for any magic-
 * family wording. Extra evidence
 * never hurts.
 *   - Plain: nothing required.
 *   - "Mostly automated": automation-
 *     log, eligibility-definition,
 *     attempt-counting, version-pins;
 *     basis at least tracked single
 *     (anecdotes track nothing);
 *     releases >= 1; automatic/eligible
 *     >= 90%; same release.
 *   - "Magical": automation-log,
 *     eligibility-definition, attempt-
 *     counting, version-pins, external-
 *     reports, fallback-policy (manual
 *     fallbacks disclosed, not hidden);
 *     basis tracked repeated only (one
 *     automated release can be a narrow
 *     eligible set); releases >= 3;
 *     automatic/eligible >= 98%; same
 *     release.
 *   - "Pure magic / works by magic
 *     for everyone": never publishable.
 *     No finite attempt count proves
 *     the next eligible attempt needs
 *     no manual step, and excluded
 *     attempts are uncounted; name
 *     tracked automatic, eligible,
 *     period instead.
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
 * and supplies numbers (eligibility
 * choice, what counts as a manual
 * step, attempt representativeness
 * and hidden operator work beyond
 * the fallback-policy flag are not
 * judged). A publishable row is about
 * stated basis, releases, ratio and
 * release, nothing wider; "pure
 * magic" never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_AUTOMATED = 1,
    W_MAGICAL = 2, W_PURE_MAGIC = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_ANECDOTAL = 1,
    B_SINGLE = 2, B_REPEATED = 3,
    B_COUNT = 4
};
enum evidence {
    E_AUTOMATION_LOG = 1u,
    E_ELIGIBILITY_DEF = 2u,
    E_ATTEMPT_COUNTING = 4u,
    E_VERSION_PINS = 8u,
    E_EXTERNAL = 16u,
    E_FALLBACK_POLICY = 32u,
    E_MONITORING = 64u,
    E_REPRO = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_PURE_MAGIC_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int automatic; int eligible;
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
        ||!count_ok(c->automatic)
        ||!count_ok(c->eligible)
        ||c->releases<0||c->releases>10000;
}
static int ratio_ok(const struct claim *c, long bp)
{
    return c->eligible>0
        && c->automatic<=c->eligible
        && (long)c->automatic*10000L
            >= bp*(long)c->eligible;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_AUTOMATED:
        return c->basis>=B_SINGLE
            &&c->releases>=1
            &&ratio_ok(c,9000L)
            &&c->same_version==1;
    case W_MAGICAL:
        return c->basis==B_REPEATED
            &&c->releases>=3
            &&ratio_ok(c,9800L)
            &&c->same_version==1;
    default: return 1;
    }
}
static unsigned audit_magical(
    const struct claim *c)
{
    unsigned verdict;
    if (malformed(c)){
        verdict=R_MALFORMED;
        if(c->novel==1) verdict|=R_NOVEL_WORDING;
        if(c->wording==W_PURE_MAGIC)
            verdict|=R_PURE_MAGIC_WORDING;
        return verdict;
    }
    if(c->novel==1||c->wording==W_PURE_MAGIC){
        verdict=0u;
        if(c->novel==1) verdict|=R_NOVEL_WORDING;
        if(c->wording==W_PURE_MAGIC)
            verdict|=R_PURE_MAGIC_WORDING;
        return verdict;
    }
    if(c->wording==W_PLAIN) return 0u;
    if(c->wording==W_AUTOMATED)
        verdict=(E_AUTOMATION_LOG
            |E_ELIGIBILITY_DEF
            |E_ATTEMPT_COUNTING|E_VERSION_PINS)
            &~c->evidence;
    else
        verdict=(E_AUTOMATION_LOG
            |E_ELIGIBILITY_DEF
            |E_ATTEMPT_COUNTING|E_VERSION_PINS
            |E_EXTERNAL|E_FALLBACK_POLICY)
            &~c->evidence;
    if(!arithmetic_ok(c)) verdict|=R_CONTRADICTED;
    return verdict;
}
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT]={
        0u,
        E_AUTOMATION_LOG|E_ELIGIBILITY_DEF
            |E_ATTEMPT_COUNTING|E_VERSION_PINS,
        E_AUTOMATION_LOG|E_ELIGIBILITY_DEF
            |E_ATTEMPT_COUNTING|E_VERSION_PINS
            |E_EXTERNAL|E_FALLBACK_POLICY,
        0u
    };
    unsigned verdict; int contradicted=0;
    if(malformed(c))
        return R_MALFORMED
            |(c->novel==1?R_NOVEL_WORDING:0u)
            |(c->wording==W_PURE_MAGIC
                ?R_PURE_MAGIC_WORDING:0u);
    if(c->novel==1||c->wording==W_PURE_MAGIC)
        return (c->novel==1?R_NOVEL_WORDING:0u)
            |(c->wording==W_PURE_MAGIC
                ?R_PURE_MAGIC_WORDING:0u);
    verdict=required[c->wording]&~c->evidence;
    if(c->wording==W_PLAIN) return verdict;
    if(c->eligible<=0
        ||c->automatic>c->eligible)
        contradicted=1;
    if(c->wording==W_AUTOMATED){
        if(c->basis<B_SINGLE||c->releases<1
            ||(long)c->automatic*10000L
                <9000L*(long)c->eligible
            ||c->same_version!=1)
            contradicted=1;
    }else{
        if(c->basis!=B_REPEATED||c->releases<3
            ||(long)c->automatic*10000L
                <9800L*(long)c->eligible
            ||c->same_version!=1)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int automatic,int eligible,
    int releases,int same_version,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.automatic=automatic;c.eligible=eligible;
    c.releases=releases;
    c.same_version=same_version;
    c.evidence=evidence;c.novel=novel;
    got=audit_magical(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int automatic;int eligible;
    int releases;int same;};
int main(void)
{
    /* automated evidence 15, magical 63. */
    expect("automated-ok",W_AUTOMATED,B_SINGLE,
        920,1000,1,1,15u,0,0u);
    expect("automated-exact-90pct",W_AUTOMATED,
        B_REPEATED,900,1000,2,1,E_ALL,0,0u);
    expect("automated-anecdotal-only",W_AUTOMATED,
        B_ANECDOTAL,1000,1000,9,1,E_ALL,0,
        R_CONTRADICTED);
    expect("automated-no-releases",W_AUTOMATED,
        B_SINGLE,950,1000,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("automated-below-90pct",W_AUTOMATED,
        B_SINGLE,899,1000,2,1,E_ALL,0,
        R_CONTRADICTED);
    expect("automated-stale",W_AUTOMATED,
        B_SINGLE,920,1000,2,0,E_ALL,0,
        R_CONTRADICTED);
    expect("automated-missing-counting",
        W_AUTOMATED,B_SINGLE,920,1000,1,1,11u,0,
        E_ATTEMPT_COUNTING);
    expect("automated-zero-eligible",W_AUTOMATED,
        B_SINGLE,0,0,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("automated-over-eligible",
        W_AUTOMATED,B_SINGLE,1001,1000,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("magical-ok",W_MAGICAL,B_REPEATED,
        990,1000,4,1,63u,0,0u);
    expect("magical-exact-98pct",W_MAGICAL,
        B_REPEATED,980,1000,3,1,E_ALL,0,0u);
    expect("magical-single-release-basis",
        W_MAGICAL,B_SINGLE,1000,1000,9,1,E_ALL,0,
        R_CONTRADICTED);
    expect("magical-few-releases",W_MAGICAL,
        B_REPEATED,1000,1000,2,1,E_ALL,0,
        R_CONTRADICTED);
    expect("magical-below-98pct",W_MAGICAL,
        B_REPEATED,979,1000,4,1,E_ALL,0,
        R_CONTRADICTED);
    expect("magical-missing-fallback-policy",
        W_MAGICAL,B_REPEATED,990,1000,4,1,31u,0,
        E_FALLBACK_POLICY);
    expect("pure-magic-never",W_PURE_MAGIC,
        B_REPEATED,1000000,1000000,100,1,E_ALL,0,
        R_PURE_MAGIC_WORDING);
    expect("pure-magic-plus-novel",
        W_PURE_MAGIC,B_REPEATED,1000000,1000000,
        100,1,E_ALL,1,
        R_PURE_MAGIC_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative",W_AUTOMATED,
        B_SINGLE,-1,1000,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-releases",W_AUTOMATED,
        B_SINGLE,920,1000,-1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-evidence",W_PURE_MAGIC,
        B_REPEATED,1000,1000,4,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_PURE_MAGIC_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0},{900,1000,1,1},
            {899,1000,1,1},{920,1000,0,1},
            {920,1000,1,1},{920,1000,1,0},
            {980,1000,3,1},{979,1000,3,1},
            {990,1000,4,1},
            {1000,1000,2,1},
            {0,0,1,1},{1000,1000,9,1},
            {1001,1000,1,1},{990,1000,4,0},
            {1000000,1000000,100,1},{0,1000,0,0}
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
            c.automatic=tuples[t].automatic;
            c.eligible=tuples[t].eligible;
            c.releases=tuples[t].releases;
            c.same_version=tuples[t].same;
            c.evidence=ev;c.novel=novel;
            got=audit_magical(&c);
            want=oracle(&c);rows++;
            if(got!=want){
                printf("FAIL grid w=%d b=%d t=%d"
                    " ev=%u novel=%d got=%u"
                    " want=%u\n",w,b,t,ev,novel,
                    got,want);failures++;
            }
            if(w==W_PURE_MAGIC
                &&!(got&R_PURE_MAGIC_WORDING)){
                printf("FAIL pure magic ok\n");
                failures++;
            }
            if(novel==1&&!(got&R_NOVEL_WORDING)){
                printf("FAIL novel ok\n");
                failures++;
            }
            if(w==W_MAGICAL&&b!=B_REPEATED
                &&novel==0&&got==0u){
                printf("FAIL magical single\n");
                failures++;
            }
            if(w==W_AUTOMATED&&b<B_SINGLE
                &&novel==0&&got==0u){
                printf("FAIL automated anecdotal\n");
                failures++;
            }
        }
        if(rows!=131072){
            printf("FAIL rows %d want 131072\n",
                rows);failures++;
        }
    }
    if(failures!=0){
        printf("magical_wording_audit56:"
            " %d failures\n",failures);
        return 1;
    }
    printf("magical_wording_audit56: ok\n");
    return 0;
}
