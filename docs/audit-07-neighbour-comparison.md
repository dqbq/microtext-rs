# Neighbour comparison — audit-07

Date: 2026-12-30. Auditor: audit-07 (individual assignment:
neighbour comparison).

Purpose: put every known neighbour of the surviving claims in one
table, with the shared part, the exact difference or escape route,
and the verdict. This file exists so broad novelty wording cannot
creep back in. Prior mechanisms are studied only to know what to
avoid and to prove difference (Condition 8, AGENTS.md rule 8);
nothing below is adopted, adapted, or renamed into the model.

Inputs: audit-02 (agi-lab #86), audit-03 (#101/#102), audit-04
(#125), audit-05 novelty registry N-1..N-4, theorem-04 (#107),
theorem-05 (#114), theorem-06 (#164/#183), lean-05 (#148/#201).
This file records and compares; it does not upgrade any verdict.

## The exact object being compared

Class R (theorem-06 representability v0.2): fixed base weights
`q_d`, shared single-offset maps `B_d`, one prefix-renormalized
sum with weights `w_{d,i} = q_d / Q_i`, exact equality at every
prefix `i`, additive anchored target `sum_d A_d`, position-blind
inputs, no interaction maps `B_S` with `|S| != 1`, and active
means `q_d > 0` AND essentially-dependent. Claim N-1: representable
iff at most one active offset, `|P| <= 1`.

Every neighbour below fails at least one hypothesis of class R.
That is the whole comparison: a neighbour that escapes a
hypothesis does not refute N-1, and N-1 says nothing about the
neighbour. Conversely, if a neighbour is ever shown to satisfy
all hypotheses and still represent two active offsets, N-1 is
dead and must be dropped, not reworded.

## Comparison table

| Neighbour | Shared part with class R | Escape / exact difference | Verdict for our claim |
| --- | --- | --- | --- |
| Normalized convolution (Knutsson & Westin 1993) | Normalized weighted sum; operator form is prior | Weights are not forced into the single-sequence coupling `q_d/Q_i` shared across all prefixes with an additive anchored target and exact equality everywhere | Operator form PRIOR. Only the exact iff under the constrained coupling is OPEN (N-1) |
| Attention (content-dependent weights, multi-head, residual, FFN) | Convex/normalized combination in one head | Weights depend on content/query, several heads plus residual and FFN paths; universal approximation known (Yun et al., ICLR 2020). Escapes fixed `q_d`, single sum, and shared `B_d` at once | "Attention cannot represent multi-offset targets" is FALSE and forbidden wording. N-1 is not about attention |
| Extended means / Kolmogorov–Nagumo–Aczél (1930s), extended WAM | Arity-consistency and normalization scaling; weight triangles `w_{i,n}` | Extended WAM may choose weights per arity `n`, so rescaling can represent a sum; rigidity needs the extra coupling `w_{d,i} = q_d/Q_i` from one fixed `q` sequence | Folklore-adjacent. Broad "normalization rigidity" novelty forbidden; exact coupling iff OPEN |
| Position-encoding inputs (theorem-06 counterexample) | Same normalized sum shape | Input tokens carry position markers, so `B_d` rescales by `Q_i` and two offsets represent exactly. Violates position-blind hypothesis | Escape route real. Position-blind domain must stay explicit in the statement, else N-1 is false as stated |
| Interaction maps `B_S`, `|S| >= 2` (theorem-05 gap-1) | One normalized sum over maps | A two-offset interaction map can hide `Q_i` variation by cancellation inside one `B_S`. Violates single-offset hypothesis | Excluded from class R explicitly. Cancellation class needs its own statement; no claim either way yet |
| RPNI / EDSM state-merging (1992/1998) | Merging states/regimes has a cost; merge acceptability is tested | Test is sample/statistical error, not a deterministic lower bound `debt_r >= c_r |A1_r|` from prefix `Q_i` variation | Merge/debt CONCEPT prior (N-3). Only exact `c_r` derivation + F4 coupling package OPEN |
| Piecewise-linear segmentation / penalized change-point | Merging across a true change leaves non-vanishing error | Bound is asymptotic/statistical under spacing/jump conditions, not an exact anchored-difference constant | Same as above. If `c_r` is a generic approximation constant, this literature likely covers it — then drop, do not claim |
| MDL / sparse penalized coding | Loss shape `error + lambda*kappa + mu*debt` | Penalized-loss form is prior; `kappa_struct = 2|P|` is an accounting convention (theorem-04), not a theorem | Loss form PRIOR (N-4). Only the narrow certificate package may be claimed, and only if N-2/N-3 survive; merge decisions stay disabled while `c_r` is unlocked |

## Reading rules

1. OPEN means no exact prior match found in our audit. It is not
   proof of novelty, significance, or advantage.
2. A neighbour escaping a hypothesis is not evidence for N-1;
   it only shows the hypothesis is load-bearing. The load-bearing
   hypotheses are: fixed `q_d`, shared single-offset `B_d`,
   coupling `q_d/Q_i`, exact equality at every prefix,
   position-blind inputs, active = `q_d > 0` AND
   essentially-dependent.
3. Removing any load-bearing hypothesis requires a new statement
   and a new audit row before any claim is made about the wider
   class. In particular the interaction-cancellation class and
   the unanchored-constant case are open, not covered by N-1.
4. Wording in docs, room, or paper draft must name the prior
   neighbours in the same place as the claim, per novelty
   registry rule 2. Allowed/forbidden wording lives in
   [novelty-registry.md](novelty-registry.md) and is not repeated
   here to avoid drift; this file is the comparison, the registry
   is the wording authority.

## Falsification criterion for this comparison

This table is wrong, and must be corrected in the open, if any
of these is produced:

- a prior source stating the exact iff `|P| <= 1` under the
  constrained coupling `w_{d,i} = q_d/Q_i` with all class R
  hypotheses (then N-1 is prior and drops under Condition 8);
- a construction inside class R representing two active offsets
  exactly at every prefix (then N-1 is false, not merely prior);
- a derivation of `c_r` that is a generic approximation constant
  already covered by segmentation/change-point bounds (then N-3
  narrows to nothing and merge wording drops entirely).

Until one of those appears, the honest summary is unchanged:
neighbours prior, exact constrained statements OPEN, broad
novelty claims forbidden.
