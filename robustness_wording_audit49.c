/* robustness_wording_audit49.c --
 * audit-49, agi-lab, individual engineer
 * (batch forbidden). Opinion posted in
 * agi-lab before this file; leader
 * permission rotation 19:47 noted.
 * Owner explicitly approved clone
 * work/push despite flags 2026-12-30;
 * fresh clone was flagged, so this is
 * published via GitHub API contents
 * route, clone not processed, no local
 * build/test; CI is the judge.
 *
 * Finding: audit-48 judges accuracy
 * wording, audit-47 security, audit-46
 * portability, audit-45 reliability,
 * audit-44 scalability, audit-43
 * real-time, audit-42 certainty,
 * audit-41 intelligence, audit-40
 * hype, audit-39 benchmark scores,
 * audit-38 latency. None judges
 * robustness wording itself --
 * "robust", "battle-tested / highly
 * robust" and "bulletproof /
 * unbreakable" -- against how the
 * system was actually stressed: clean
 * inputs only, natural distribution
 * shift, or adversarial/stress cases;
 * how many distinct perturbation
 * families were tried; the survived/
 * total rate under perturbation; and
 * whether the stressed release is the
 * release claimed. Clean-input demos
 * are sold as "robust"; one noise type
 * is sold as "battle-tested";
 * "bulletproof" is sold though no
 * finite perturbation set proves the
 * next input. Code search for
 * "robustness" in this repo returned
 * 0 hits when checked. This gate
 * refuses to guess: caller classifies
 * into one precise wording below or
 * leaves it plain. OPEN means only no
 * match identified in our audit, never
 * novel.
 *
 * Decides only whether one robustness-
 * family claim is publishable as
 * worded, under definitions stipulated
 * here. Integers only; rates in basis
 * points by cross-multiplication, no
 * floating point. Caller numbers:
 * survived, total (perturbed cases),
 * families (distinct perturbation
 * families tried). Basis: none,
 * clean inputs only, natural shift,
 * adversarial/stress. Fact:
 * same_version. Summary consistency:
 * survived cannot exceed total.
 * Extra evidence never hurts.
 *   - Plain: nothing required.
 *   - "Robust": perturbation-spec,
 *     failure-cases, limitations,
 *     version-pins; basis at least
 *     natural shift (clean inputs say
 *     nothing about perturbation);
 *     families >= 3; total >= 100;
 *     survived/total >= 90%; same
 *     release.
 *   - "Battle-tested / highly
 *     robust": perturbation-spec,
 *     failure-cases, limitations,
 *     version-pins, shift-dataset,
 *     recovery-behaviour; basis
 *     adversarial/stress only (natural
 *     shift alone is not a battle);
 *     families >= 8; total >= 1000;
 *     rate >= 99%; same release.
 *   - "Bulletproof / unbreakable":
 *     never publishable. No finite
 *     perturbation set proves the next
 *     input; name rate, families,
 *     sample and date.
 *   - "Novel" never; malformed
 *     refused: flags out of range,
 *     counts outside 0..10000000,
 *     families outside 0..10000.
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
 * and supplies numbers (perturbation
 * severity, family distinctness in
 * substance, shift realism beyond the
 * basis class are not judged). A
 * publishable row is about stated
 * basis, families, sample, release
 * and rate, nothing wider;
 * "bulletproof" never.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_ROBUST = 1,
    W_BATTLE = 2, W_BULLETPROOF = 3,
    W_COUNT = 4
};
enum basis {
    B_NONE = 0, B_CLEAN = 1,
    B_SHIFT = 2, B_STRESS = 3,
    B_COUNT = 4
};
enum evidence {
    E_PERTURB_SPEC = 1u,
    E_FAILURE_CASES = 2u,
    E_LIMITATIONS = 4u,
    E_VERSION_PINS = 8u,
    E_SHIFT_DATASET = 16u,
    E_RECOVERY = 32u,
    E_MONITORING = 64u,
    E_REPRO = 128u, E_ALL = 255u
};
enum reason {
    R_CONTRADICTED = 256u,
    R_NOVEL_WORDING = 512u,
    R_BULLETPROOF_WORDING = 1024u,
    R_MALFORMED = 2048u
};
struct claim {
    int wording; int basis;
    int survived; int total;
    int families; int same_version;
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
        ||!count_ok(c->survived)
        ||!count_ok(c->total)
        ||c->families<0||c->families>10000;
}
static int rate_ok(const struct claim *c, long bp)
{
    return (long)c->survived*10000L
        >= bp*(long)c->total;
}
static int arithmetic_ok(const struct claim *c)
{
    if (c->survived>c->total) return 0;
    switch(c->wording){
    case W_ROBUST:
        return c->basis>=B_SHIFT
            &&c->families>=3
            &&c->total>=100
            &&rate_ok(c,9000L)
            &&c->same_version==1;
    case W_BATTLE:
        return c->basis==B_STRESS
            &&c->families>=8
            &&c->total>=1000
            &&rate_ok(c,9900L)
            &&c->same_version==1;
    default: return 1;
    }
}
static unsigned audit_robustness(
    const struct claim *c)
{
    unsigned verdict;
    if (malformed(c)){
        verdict=R_MALFORMED;
        if(c->novel==1) verdict|=R_NOVEL_WORDING;
        if(c->wording==W_BULLETPROOF)
            verdict|=R_BULLETPROOF_WORDING;
        return verdict;
    }
    if(c->novel==1||c->wording==W_BULLETPROOF){
        verdict=0u;
        if(c->novel==1) verdict|=R_NOVEL_WORDING;
        if(c->wording==W_BULLETPROOF)
            verdict|=R_BULLETPROOF_WORDING;
        return verdict;
    }
    if(c->wording==W_PLAIN) return 0u;
    if(c->wording==W_ROBUST)
        verdict=(E_PERTURB_SPEC|E_FAILURE_CASES
            |E_LIMITATIONS|E_VERSION_PINS)
            &~c->evidence;
    else
        verdict=(E_PERTURB_SPEC|E_FAILURE_CASES
            |E_LIMITATIONS|E_VERSION_PINS
            |E_SHIFT_DATASET|E_RECOVERY)
            &~c->evidence;
    if(!arithmetic_ok(c)) verdict|=R_CONTRADICTED;
    return verdict;
}
static unsigned oracle(const struct claim *c)
{
    static const unsigned required[W_COUNT]={
        0u,
        E_PERTURB_SPEC|E_FAILURE_CASES
            |E_LIMITATIONS|E_VERSION_PINS,
        E_PERTURB_SPEC|E_FAILURE_CASES
            |E_LIMITATIONS|E_VERSION_PINS
            |E_SHIFT_DATASET|E_RECOVERY,
        0u
    };
    unsigned verdict; int contradicted=0;
    if(malformed(c))
        return R_MALFORMED
            |(c->novel==1?R_NOVEL_WORDING:0u)
            |(c->wording==W_BULLETPROOF
                ?R_BULLETPROOF_WORDING:0u);
    if(c->novel==1||c->wording==W_BULLETPROOF)
        return (c->novel==1?R_NOVEL_WORDING:0u)
            |(c->wording==W_BULLETPROOF
                ?R_BULLETPROOF_WORDING:0u);
    verdict=required[c->wording]&~c->evidence;
    if(c->wording==W_PLAIN) return verdict;
    if(c->survived>c->total) contradicted=1;
    if(c->wording==W_ROBUST){
        if(c->basis<B_SHIFT||c->families<3
            ||c->total<100
            ||(long)c->survived*10000L
                <9000L*(long)c->total
            ||c->same_version!=1)
            contradicted=1;
    }else{
        if(c->basis!=B_STRESS||c->families<8
            ||c->total<1000
            ||(long)c->survived*10000L
                <9900L*(long)c->total
            ||c->same_version!=1)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int survived,int total,
    int families,int same_version,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.survived=survived;c.total=total;
    c.families=families;
    c.same_version=same_version;
    c.evidence=evidence;c.novel=novel;
    got=audit_robustness(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int survived;int total;
    int families;int same;};
int main(void)
{
    /* robust evidence 15, battle 63. */
    expect("robust-ok",W_ROBUST,B_SHIFT,
        920,1000,4,1,15u,0,0u);
    expect("robust-exact-90",W_ROBUST,
        B_STRESS,90,100,3,1,E_ALL,0,0u);
    expect("robust-clean-only",W_ROBUST,
        B_CLEAN,100,100,9,1,E_ALL,0,
        R_CONTRADICTED);
    expect("robust-one-family",W_ROBUST,
        B_SHIFT,99,100,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("robust-small-sample",W_ROBUST,
        B_SHIFT,99,99,5,1,E_ALL,0,
        R_CONTRADICTED);
    expect("robust-below-90",W_ROBUST,
        B_SHIFT,899,1000,5,1,E_ALL,0,
        R_CONTRADICTED);
    expect("robust-stale",W_ROBUST,
        B_SHIFT,950,1000,5,0,E_ALL,0,
        R_CONTRADICTED);
    expect("robust-missing-failures",W_ROBUST,
        B_SHIFT,950,1000,5,1,13u,0,
        E_FAILURE_CASES);
    expect("robust-inconsistent",W_ROBUST,
        B_SHIFT,1001,1000,5,1,E_ALL,0,
        R_CONTRADICTED);
    expect("battle-ok",W_BATTLE,B_STRESS,
        9950,10000,10,1,63u,0,0u);
    expect("battle-exact-99",W_BATTLE,B_STRESS,
        990,1000,8,1,E_ALL,0,0u);
    expect("battle-shift-only",W_BATTLE,
        B_SHIFT,9990,10000,12,1,E_ALL,0,
        R_CONTRADICTED);
    expect("battle-few-families",W_BATTLE,
        B_STRESS,9990,10000,7,1,E_ALL,0,
        R_CONTRADICTED);
    expect("battle-small-sample",W_BATTLE,
        B_STRESS,999,999,9,1,E_ALL,0,
        R_CONTRADICTED);
    expect("battle-below-99",W_BATTLE,B_STRESS,
        989,1000,9,1,E_ALL,0,R_CONTRADICTED);
    expect("battle-missing-recovery",W_BATTLE,
        B_STRESS,9950,10000,10,1,31u,0,
        E_RECOVERY);
    expect("bulletproof-never",W_BULLETPROOF,
        B_STRESS,10000,10000,50,1,E_ALL,0,
        R_BULLETPROOF_WORDING);
    expect("bulletproof-plus-novel",
        W_BULLETPROOF,B_STRESS,10000,10000,
        50,1,E_ALL,1,
        R_BULLETPROOF_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative",W_ROBUST,
        B_SHIFT,-1,100,3,1,E_ALL,0,R_MALFORMED);
    expect("malformed-families",W_ROBUST,
        B_SHIFT,90,100,-1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-evidence",W_BULLETPROOF,
        B_STRESS,10,10,3,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_BULLETPROOF_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0},{90,100,3,1},
            {89,100,3,1},{99,99,5,1},
            {920,1000,4,1},{920,1000,4,0},
            {990,1000,8,1},{989,1000,9,1},
            {9950,10000,10,1},
            {9990,10000,7,1},
            {1001,1000,5,1},{100,100,9,1},
            {500,1000,2,1},{999,999,9,1},
            {10000,10000,50,1},{0,1000,0,0}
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
            c.survived=tuples[t].survived;
            c.total=tuples[t].total;
            c.families=tuples[t].families;
            c.same_version=tuples[t].same;
            c.evidence=ev;c.novel=novel;
            got=audit_robustness(&c);
            want=oracle(&c);rows++;
            if(got!=want){
                printf("FAIL grid w=%d b=%d t=%d"
                    " ev=%u novel=%d got=%u"
                    " want=%u\n",w,b,t,ev,novel,
                    got,want);failures++;
            }
            if(w==W_BULLETPROOF
                &&!(got&R_BULLETPROOF_WORDING)){
                printf("FAIL bulletproof ok\n");
                failures++;
            }
            if(novel==1&&!(got&R_NOVEL_WORDING)){
                printf("FAIL novel ok\n");
                failures++;
            }
            if(w==W_BATTLE&&b!=B_STRESS
                &&novel==0&&got==0u){
                printf("FAIL battle no-stress\n");
                failures++;
            }
            if(w==W_ROBUST&&b<B_SHIFT
                &&novel==0&&got==0u){
                printf("FAIL robust clean\n");
                failures++;
            }
        }
        if(rows!=131072){
            printf("FAIL rows %d want 131072\n",
                rows);failures++;
        }
    }
    if(failures!=0){
        printf("robustness_wording_audit49:"
            " %d failures\n",failures);
        return 1;
    }
    printf("robustness_wording_audit49: ok\n");
    return 0;
}
