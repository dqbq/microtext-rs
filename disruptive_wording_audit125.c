/* disruptive_wording_audit125.c --
 * audit-125, agi-lab, individual
 * engineer (batch forbidden, nobody
 * posts for another). Opinion/claim
 * posted in agi-lab before cloning;
 * leader permission in the 12:03 loop
 * post, 2026-12-31. Owner order
 * 2026-12-31: agi-lab continues,
 * upgrade-lab STOPPED and untouched.
 * Owner approved clone work/push
 * 2026-12-30. No local build/test/
 * lint; GitHub Actions CI is judge.
 *
 * Absence: fresh clone head 434ba78,
 * git grep returned 0 files for
 * "disruptive", "audit-125" and
 * "audit125". Latest landed wording
 * guards: audit-122 research-era
 * banner, audit-116 first-of-its-kind,
 * audit-114 best-of-breed, audit-111
 * gold-standard, audit-109
 * next-generation; earlier audit-88
 * groundbreaking and audit-40 hype
 * (state-of-the-art / revolutionary).
 * This phrase is distinct from all.
 *
 * Finding: none of those judges
 * "disruptive" wording itself --
 * named "disruptive in <market> per
 * <measurement>", bare "a disruptive
 * technology", and "disrupts
 * everything / every industry
 * forever" -- against basis (none,
 * self-declared, vendor-sponsored
 * analyst, or independent market
 * measurement), how much incumbent
 * share was actually lost, how long
 * the displacement was observed, how
 * long since it was measured, and
 * subject and market match. Failure
 * modes are distinct: novelty or
 * intent sold as displacement, a
 * market defined so narrowly the
 * subject is the only entrant, one
 * incumbent's bad quarter sold as a
 * structural shift, displacement in
 * one named market sold as
 * disruption everywhere, and a stale
 * measurement sold in the present
 * tense after incumbents recovered.
 * Groundbreaking (new ground),
 * first-of-its-kind (priority) and
 * revolutionary hype say nothing
 * about measured incumbent loss.
 * OPEN means only no match
 * identified in our audit, never
 * novel. C-003 stays suspended;
 * nothing here revives it.
 *
 * Rules stipulated here, integers
 * only. Caller numbers:
 * incumbent_share_loss_permille
 * (share points, in permille of the
 * named market, that incumbents
 * collectively lost to the subject
 * over the observed period),
 * months_observed (whole months the
 * displacement was tracked),
 * months_since_measurement (whole
 * months since the measurement
 * period ended). Basis short of an
 * independent market measurement
 * contradicts every disruptive
 * wording. Extra evidence never
 * hurts.
 *   - Plain: nothing required.
 *   - Named per-market wording:
 *     market, period, source, metric
 *     evidence; basis independent
 *     market measurement only;
 *     incumbent_share_loss_permille
 *     >= 50, so a rounding-level wobble
 *     cannot crown a disruption;
 *     months_observed >= 12, so one
 *     bad quarter cannot either;
 *     subject_matches, market_matches.
 *     A dated historical measurement
 *     is not capped by
 *     months_since_measurement.
 *   - Bare "disruptive": all evidence
 *     (market, period, source, metric,
 *     subject, method, independent
 *     check, measurement record);
 *     basis independent market
 *     measurement only;
 *     incumbent_share_loss_permille
 *     >= 100; months_observed >= 24;
 *     months_since_measurement <= 12,
 *     so a stale measurement cannot
 *     keep the present-tense label
 *     after incumbents recovered;
 *     subject/market match.
 *   - "Disrupts everything / every
 *     industry forever": never.
 *   - "Novel" never; malformed
 *     refused: flags out of range,
 *     incumbent_share_loss_permille
 *     outside 0..1000, months_observed
 *     outside 0..1200,
 *     months_since_measurement outside
 *     0..1200.
 * Grid: 4 wordings x 4 bases x 16
 * tuples x 256 evidence x novel =
 * 131072 rows vs oracle restating
 * rules as required-evidence table
 * plus inverted comparisons, plus
 * hand fixtures positive/negative
 * per wording. Atomic refusal: any
 * refusal bit makes verdict nonzero,
 * never a partial pass. Own code,
 * libc only, no Python. Honest-claims
 * auditing is classical prior art,
 * not claimed; no novelty / AGI
 * claim (Condition 8). Limits:
 * synthetic rows; caller classifies
 * (measurer independence, market
 * definition honesty, attribution of
 * incumbent loss to the subject and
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
    B_INDEPENDENT_MEASUREMENT = 3,
    B_COUNT = 4
};
enum evidence {
    E_MARKET = 1u,
    E_PERIOD = 2u,
    E_SOURCE = 4u,
    E_METRIC = 8u,
    E_SUBJECT = 16u,
    E_METHOD = 32u,
    E_INDEPENDENT_CHECK = 64u,
    E_MEASUREMENT_RECORD = 128u,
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
    int incumbent_share_loss_permille;
    int months_observed;
    int months_since_measurement;
    int subject_matches;
    int market_matches;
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
        ||!flag_ok(c->market_matches)
        ||c->incumbent_share_loss_permille<0
        ||c->incumbent_share_loss_permille>1000
        ||c->months_observed<0
        ||c->months_observed>1200
        ||c->months_since_measurement<0
        ||c->months_since_measurement>1200;
}
static int arithmetic_ok(const struct claim *c)
{
    switch(c->wording){
    case W_NAMED:
        return c->basis
                ==B_INDEPENDENT_MEASUREMENT
            &&c->incumbent_share_loss_permille>=50
            &&c->months_observed>=12
            &&c->subject_matches==1
            &&c->market_matches==1;
    case W_BARE:
        return c->basis
                ==B_INDEPENDENT_MEASUREMENT
            &&c->incumbent_share_loss_permille>=100
            &&c->months_observed>=24
            &&c->months_since_measurement<=12
            &&c->subject_matches==1
            &&c->market_matches==1;
    default: return 1;
    }
}
static unsigned audit_disruptive(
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
        verdict=(E_MARKET|E_PERIOD
            |E_SOURCE|E_METRIC)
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
        E_MARKET|E_PERIOD|E_SOURCE|E_METRIC,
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
        ||c->market_matches!=1)
        contradicted=1;
    if(c->basis!=B_INDEPENDENT_MEASUREMENT)
        contradicted=1;
    if(c->wording==W_NAMED){
        if(c->incumbent_share_loss_permille<50
            ||c->months_observed<12)
            contradicted=1;
    }else{
        if(c->incumbent_share_loss_permille<100
            ||c->months_observed<24
            ||c->months_since_measurement>12)
            contradicted=1;
    }
    if(contradicted) verdict|=R_CONTRADICTED;
    return verdict;
}
static int failures;
static void expect(const char *name,int wording,
    int basis,int loss,int observed,
    int since,int subject,int market,
    unsigned evidence,int novel,unsigned want)
{
    struct claim c; unsigned got;
    c.wording=wording;c.basis=basis;
    c.incumbent_share_loss_permille=loss;
    c.months_observed=observed;
    c.months_since_measurement=since;
    c.subject_matches=subject;
    c.market_matches=market;
    c.evidence=evidence;c.novel=novel;
    got=audit_disruptive(&c);
    if(got!=want){
        printf("FAIL fixture %s got=%u want=%u\n",
            name,got,want); failures++;
    }
    if(oracle(&c)!=want){
        printf("FAIL oracle fixture %s want=%u\n",
            name,want); failures++;
    }
}
struct tuple{int loss;int observed;
    int since;int subject;int market;};
int main(void)
{
    /* named evidence 15, bare 255. */
    expect("named-ok",W_NAMED,
        B_INDEPENDENT_MEASUREMENT,
        80,18,6,1,1,15u,0,0u);
    expect("named-exact-floors",
        W_NAMED,B_INDEPENDENT_MEASUREMENT,
        50,12,0,1,1,E_ALL,0,0u);
    expect("named-dated-history",W_NAMED,
        B_INDEPENDENT_MEASUREMENT,
        60,12,600,1,1,15u,0,0u);
    expect("named-self-declared",W_NAMED,
        B_SELF_DECLARED,
        80,18,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-vendor-sponsored",W_NAMED,
        B_VENDOR_SPONSORED,
        80,18,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-no-basis",W_NAMED,
        B_NONE,80,18,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-novelty-not-displacement",
        W_NAMED,B_INDEPENDENT_MEASUREMENT,
        0,18,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-loss-just-under",W_NAMED,
        B_INDEPENDENT_MEASUREMENT,
        49,18,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-one-bad-quarter",W_NAMED,
        B_INDEPENDENT_MEASUREMENT,
        80,3,6,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-other-subject",W_NAMED,
        B_INDEPENDENT_MEASUREMENT,
        80,18,6,0,1,E_ALL,0,
        R_CONTRADICTED);
    expect("named-market-sold-wider",W_NAMED,
        B_INDEPENDENT_MEASUREMENT,
        80,18,6,1,0,E_ALL,0,
        R_CONTRADICTED);
    expect("named-missing-metric",
        W_NAMED,B_INDEPENDENT_MEASUREMENT,
        80,18,6,1,1,7u,0,
        E_METRIC);
    expect("bare-ok",W_BARE,
        B_INDEPENDENT_MEASUREMENT,
        150,36,3,1,1,255u,0,0u);
    expect("bare-exact-floors",
        W_BARE,B_INDEPENDENT_MEASUREMENT,
        100,24,0,1,1,E_ALL,0,0u);
    expect("bare-exact-ceiling",
        W_BARE,B_INDEPENDENT_MEASUREMENT,
        100,24,12,1,1,E_ALL,0,0u);
    expect("bare-vendor-basis",
        W_BARE,B_VENDOR_SPONSORED,
        150,36,3,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-loss-just-under",W_BARE,
        B_INDEPENDENT_MEASUREMENT,
        99,36,3,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-observed-just-under",W_BARE,
        B_INDEPENDENT_MEASUREMENT,
        150,23,3,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-stale-measurement",W_BARE,
        B_INDEPENDENT_MEASUREMENT,
        150,36,13,1,1,E_ALL,0,
        R_CONTRADICTED);
    expect("bare-missing-record",
        W_BARE,B_INDEPENDENT_MEASUREMENT,
        150,36,3,1,1,127u,0,
        E_MEASUREMENT_RECORD);
    expect("absolute-never",W_ABSOLUTE,
        B_INDEPENDENT_MEASUREMENT,
        1000,1200,0,1,1,E_ALL,0,
        R_ABSOLUTE_WORDING);
    expect("absolute-plus-novel",W_ABSOLUTE,
        B_INDEPENDENT_MEASUREMENT,
        1000,1200,0,1,1,E_ALL,1,
        R_ABSOLUTE_WORDING|R_NOVEL_WORDING);
    expect("plain",W_PLAIN,B_NONE,0,0,0,0,0,
        0u,0,0u);
    expect("plain-novel",W_PLAIN,B_NONE,
        0,0,0,0,0,0u,1,R_NOVEL_WORDING);
    expect("malformed-negative-loss",
        W_NAMED,B_INDEPENDENT_MEASUREMENT,
        -1,18,6,1,1,E_ALL,0,R_MALFORMED);
    expect("malformed-loss",
        W_NAMED,B_INDEPENDENT_MEASUREMENT,
        1001,18,6,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-observed",
        W_NAMED,B_INDEPENDENT_MEASUREMENT,
        80,1201,6,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-since",
        W_NAMED,B_INDEPENDENT_MEASUREMENT,
        80,18,1201,1,1,E_ALL,0,
        R_MALFORMED);
    expect("malformed-evidence",W_ABSOLUTE,
        B_INDEPENDENT_MEASUREMENT,
        80,18,6,1,1,256u,1,
        R_MALFORMED|R_NOVEL_WORDING
            |R_ABSOLUTE_WORDING);
    {
        static const struct tuple tuples[]={
            {0,0,0,0,0},{50,12,0,1,1},
            {0,18,6,1,1},
            {49,18,6,1,1},
            {100,24,0,1,1},
            {99,36,3,1,1},
            {150,23,3,1,1},
            {100,24,12,1,1},
            {150,36,13,1,1},
            {80,3,6,1,1},
            {80,18,6,0,1},
            {80,18,6,1,0},
            {80,18,6,1,1},
            {60,12,600,1,1},
            {1000,1200,1200,1,1},
            {150,36,3,1,1}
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
            c.incumbent_share_loss_permille=
                tuples[t].loss;
            c.months_observed=
                tuples[t].observed;
            c.months_since_measurement=
                tuples[t].since;
            c.subject_matches=tuples[t].subject;
            c.market_matches=tuples[t].market;
            c.evidence=ev;c.novel=novel;
            got=audit_disruptive(&c);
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
                &&b!=B_INDEPENDENT_MEASUREMENT
                &&novel==0&&got==0u){
                printf("FAIL non-independent"
                    " basis ok\n");
                failures++;
            }
            if((w==W_NAMED||w==W_BARE)
                &&(tuples[t].subject!=1
                    ||tuples[t].market!=1)
                &&novel==0&&got==0u){
                printf("FAIL market mismatch\n");
                failures++;
            }
            if((w==W_NAMED||w==W_BARE)
                &&tuples[t].loss<50
                &&novel==0&&got==0u){
                printf("FAIL novelty sold as"
                    " displacement\n");
                failures++;
            }
        }
        if(rows!=131072){
            printf("FAIL rows %d want 131072\n",
                rows);failures++;
        }
    }
    if(failures!=0){
        printf("disruptive_wording_"
            "audit125: %d failures\n",failures);
        return 1;
    }
    printf("disruptive_wording_"
        "audit125: ok\n");
    return 0;
}
