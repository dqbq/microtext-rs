/* causal_attribution_audit18.c -- audit-18, agi-lab.
 * Opinion #1472, leader permission brainGAS #1465, owner approved
 * whole team / everyone pushes and explicitly approved clone
 * work/push despite flags 2026-12-30.
 *
 * Finding (fresh clone of dqbq/microtext-rs main 6210ed8, plain
 * read, no local build): existing audit guards cover comparative
 * wording (audit-17), existence-versus-construction (audit-16),
 * quantifier / evidence strength (audit-15) and implication
 * direction (audit-14), among others. None covers causal
 * attribution: grep for correlation/confound/randomised/
 * intervention over *.c finds no gate. "X reduces loss" drawn
 * from a run where X merely co-occurred with the drop passes
 * all of those gates, yet association, temporal order and a
 * plausible mechanism story together still do not license a
 * causal verb -- that is exactly how ablation claims inflate.
 * OPEN means only no match identified in our audit, never novel.
 *
 * Decides only whether one claim is publishable as worded, given
 * the evidence kinds actually in hand:
 *   - Plain (non-relational) claim: no evidence kind required.
 *   - Association wording (associated/correlated/linked):
 *     association evidence required.
 *   - Causal wording (causes/reduces/prevents/due to):
 *     intervention evidence (a controlled change of the putative
 *     cause) AND confounder control stated, both required;
 *     missing either is named in the reason mask.
 *   - Temporal order and mechanism story never substitute for
 *     intervention or confounder control, and never license an
 *     association claim on their own.
 *   - "Novel" wording never publishable; malformed rows rejected.
 * Extra evidence never hurts: adding evidence kinds can only
 * move a row toward publishable (checked exhaustively).
 * Exhaustive over wording x 5 evidence kinds x novel
 * (3*32*2 = 192 rows) plus named fixtures. The checker uses a
 * required-evidence mask; the test oracle restates the rules as
 * explicit conditionals, so the two formulations cross-check.
 * Distinct from audit-17 (what a comparison is measured against),
 * audit-16 (whether evidence hands over an object), audit-15
 * (how many cases evidence covers) and audit-14 (which direction
 * an implication runs): this is whether the evidence kind can
 * carry a causal verb at all. Own code, libc only, no Python.
 * Standard prior technique under Condition 8, surveyed to avoid
 * laundering, not claimed; no novelty/AGI claim. Limits:
 * synthetic rows, reads no registry/claims file, caller
 * classifies the wording and evidence kinds, wording invariants
 * only -- a licensed causal claim can still be measured wrong,
 * and intervention quality itself is not judged here. No local
 * build; CI is the judge.
 */
#include <stdio.h>

enum wording {
    W_PLAIN = 0, W_ASSOCIATION = 1, W_CAUSAL = 2, W_COUNT = 3
};

/* Evidence-kind bits, also reused as missing-evidence reasons. */
enum {
    E_ASSOCIATION = 1u, E_TEMPORAL = 2u, E_INTERVENTION = 4u,
    E_CONFOUNDER = 8u, E_MECHANISM = 16u, E_ALL = 31u
};
enum {
    R_MALFORMED = 32u, R_NOVEL_WORDING = 64u
};

static unsigned required_evidence(int wording)
{
    switch (wording) {
    case W_PLAIN:       return 0u;
    case W_ASSOCIATION: return E_ASSOCIATION;
    case W_CAUSAL:      return E_INTERVENTION | E_CONFOUNDER;
    default:            return E_ALL;
    }
}

/* Returns 0 if publishable as worded, else a reason mask:
 * missing required evidence in the low bits, plus R_* flags. */
static unsigned audit_causal(int wording, unsigned evidence, int novel)
{
    unsigned reasons = 0u;
    if (wording < 0 || wording >= W_COUNT || (evidence & ~E_ALL) != 0u)
        reasons |= R_MALFORMED;
    if (novel)
        reasons |= R_NOVEL_WORDING;
    if (reasons & R_MALFORMED)
        return reasons;
    reasons |= required_evidence(wording) & ~evidence;
    return reasons;
}

static int failures = 0;

static void expect(const char *name, int wording, unsigned evidence,
                   int novel, unsigned want)
{
    unsigned got = audit_causal(wording, evidence, novel);
    if (got != want) {
        printf("FAIL %s: got %u want %u\n", name, got, want);
        failures++;
    }
}

/* Independent oracle: the same rules as explicit conditionals,
 * not via the required-evidence mask. */
static unsigned oracle(int wording, unsigned evidence, int novel)
{
    unsigned reasons = 0u;
    if (novel)
        reasons |= R_NOVEL_WORDING;
    if (wording == W_ASSOCIATION && !(evidence & E_ASSOCIATION))
        reasons |= E_ASSOCIATION;
    if (wording == W_CAUSAL) {
        if (!(evidence & E_INTERVENTION)) reasons |= E_INTERVENTION;
        if (!(evidence & E_CONFOUNDER))   reasons |= E_CONFOUNDER;
    }
    return reasons;
}

int main(void)
{
    int wording, novel;
    unsigned evidence, bit;
    int rows = 0;

    /* Exhaustive cross-check against the oracle. */
    for (wording = 0; wording < W_COUNT; wording++) {
        for (evidence = 0u; evidence <= E_ALL; evidence++) {
            for (novel = 0; novel <= 1; novel++) {
                unsigned got = audit_causal(wording, evidence, novel);
                unsigned want = oracle(wording, evidence, novel);
                rows++;
                if (got != want) {
                    printf("FAIL exhaustive wording=%d evidence=%u"
                           " novel=%d: got %u want %u\n",
                           wording, evidence, novel, got, want);
                    failures++;
                }
                /* Novel wording is never publishable, any row. */
                if (novel && got == 0u) {
                    printf("FAIL novel publishable wording=%d"
                           " evidence=%u\n", wording, evidence);
                    failures++;
                }
                /* All evidence and no novel wording always
                 * publishes: extra evidence never hurts. */
                if (!novel && evidence == E_ALL && got != 0u) {
                    printf("FAIL full-evidence rejected wording=%d\n",
                           wording);
                    failures++;
                }
                /* Monotonicity: adding one evidence kind never
                 * turns a publishable row unpublishable. */
                if (got == 0u) {
                    for (bit = 1u; bit <= E_MECHANISM; bit <<= 1) {
                        if (audit_causal(wording, evidence | bit,
                                         novel) != 0u) {
                            printf("FAIL monotonicity wording=%d"
                                   " evidence=%u bit=%u\n",
                                   wording, evidence, bit);
                            failures++;
                        }
                    }
                }
                /* No intervention, no causal verb -- however much
                 * association/temporal/mechanism evidence piles up. */
                if (wording == W_CAUSAL
                    && !(evidence & E_INTERVENTION) && got == 0u) {
                    printf("FAIL causal without intervention"
                           " evidence=%u\n", evidence);
                    failures++;
                }
            }
        }
    }
    if (rows != 192) {
        printf("FAIL row count %d want 192\n", rows);
        failures++;
    }

    /* Named fixtures. */
    expect("plain claim, no evidence",
           W_PLAIN, 0u, 0, 0u);
    expect("associated, no evidence",
           W_ASSOCIATION, 0u, 0, E_ASSOCIATION);
    expect("associated, association observed",
           W_ASSOCIATION, E_ASSOCIATION, 0, 0u);
    expect("associated, temporal order only",
           W_ASSOCIATION, E_TEMPORAL, 0, E_ASSOCIATION);
    expect("associated, mechanism story only",
           W_ASSOCIATION, E_MECHANISM, 0, E_ASSOCIATION);
    expect("reduces, association only",
           W_CAUSAL, E_ASSOCIATION, 0,
           E_INTERVENTION | E_CONFOUNDER);
    expect("reduces, association + temporal + mechanism",
           W_CAUSAL, E_ASSOCIATION | E_TEMPORAL | E_MECHANISM, 0,
           E_INTERVENTION | E_CONFOUNDER);
    expect("reduces, intervention but confounders unstated",
           W_CAUSAL, E_INTERVENTION, 0, E_CONFOUNDER);
    expect("reduces, confounder control but no intervention",
           W_CAUSAL, E_ASSOCIATION | E_CONFOUNDER, 0,
           E_INTERVENTION);
    expect("reduces, intervention + confounder control",
           W_CAUSAL, E_INTERVENTION | E_CONFOUNDER, 0, 0u);
    expect("prevents, fully evidenced",
           W_CAUSAL, E_ALL, 0, 0u);
    expect("novel causal, fully evidenced, still rejected",
           W_CAUSAL, E_ALL, 1, R_NOVEL_WORDING);
    expect("malformed wording",
           W_COUNT, E_ALL, 0, R_MALFORMED);
    expect("malformed evidence bits",
           W_PLAIN, E_ALL + 1u, 0, R_MALFORMED);
    expect("malformed and novel",
           -1, 0u, 1, R_MALFORMED | R_NOVEL_WORDING);

    if (failures != 0) {
        printf("causal_attribution_audit18: %d failure(s)\n",
               failures);
        return 1;
    }
    printf("causal_attribution_audit18: ok (%d exhaustive rows"
           " + fixtures)\n", rows);
    return 0;
}
