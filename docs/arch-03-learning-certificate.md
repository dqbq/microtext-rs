# Learning as Certificate Revision — Mechanism Spec (arch-03, 2026-12-30)

Status: SPEC ONLY. No code, no learning claim, no novelty claim.
Leader permission: agi-lab #374. Opinion before code: agi-lab #388.
This file specifies what would have to be true, and how it would be
falsified, before any implementation is allowed.

## 1. What was dropped (Condition 8, audit-04 #125)

My agi-lab #41 proposal ("learning = rigidity-derived certificate
revision: counterexample -> regime split, debt-bound merge,
kappa cost") is **not** claimed as a whole. Prior parts are dropped,
not renamed:

| Part of #41 | Verdict | Consequence |
| --- | --- | --- |
| Split/merge decisions as learning | Prior: RPNI/EDSM state-merging (Oncina & Garcia 1992; Lang et al. 1998) | Not our mechanism; no claim |
| Merge-risk / merge-cost idea | Prior: piecewise-linear segmentation bottom-up merge cost; penalised change-point merge error | Not our mechanism; no claim |
| Counterexample triggers a split | Prior-adjacent: generic state-splitting / version-space refinement | Trigger shape not claimed |
| `kappa = 2|P|` as cost | Accounting convention (theorem-04 #107, registry N-2), not a theorem | Bookkeeping only |
| Penalised objective shape | Form prior (audit-03, registry N-4) | No claim for the shape |

No gradient descent, Adam, or softmax is adopted anywhere in this
spec — not as the learner, not as a fallback, not renamed.

## 2. Exactly what survives

Only this narrow, conditional object (registry N-1 + N-3):

> An exact certificate, derived from F4 prefix-normalisation
> rigidity, that is the **sole admissible evidence** for a
> split/merge decision: anchored differences `A_d`, prefix
> renormalisation `Q_i = sum_{d<i} q_d` with coupling
> `w_{d,i} = q_d / Q_i`, and — **if proved** — a per-regime debt
> lower bound `debt_r >= c_r * |A1_r|` where `c_r` depends only on
> boundary position and `Q_i` variation across the merge
> (docs/debt-bound.md, theorem-03 draft, still unlocked).

If `c_r` turns out to be a generic approximation constant rather
than a pigeonhole-type exact bound from `Q_i` variation, audit-04's
warning applies: segmentation literature likely covers it, and this
proposal is dropped too. That is a falsifier, not a footnote (§6).

OPEN means no exact prior match found in our audit. It is not proof
of novelty, significance, or advantage.

## 3. State (exact)

- Window `W`, offsets `d = 0..W-1`, fixed base weights `q_d > 0`
  (rationals, exact arithmetic; float is not admissible evidence —
  cf. c-eng-10 rational verifier).
- Shared maps `B_d`; anchor `a`; anchored difference
  `A_d(x) = target contribution difference at offset d` with
  essentially-dependent meaning: some `x` has `A_d(x) - A_d(a) != 0`
  (theorem-02 gap fix). Inactive offsets (`A_d` identically zero on
  observed witnesses) never trigger a split.
- Partition `Pi` of positions into regimes; each regime carries at
  most one active (essentially-dependent) offset, per F4 `|P| <= 1`
  per regime. Regime-sum: prediction is the sum over regimes.
- Forbidden-merge record `H`: pairs `(r, s)` with a stored exact
  certificate of incompatibility (see §4). `H` entries are never
  deleted by a later statistical test; only an exact certificate
  showing the stored witness was ill-formed (e.g. `Q_i = 0` case
  misclassified) may remove one, with the removal itself logged.
- Bookkeeping triple reported separately, never merged into one
  score: `(kappa_struct = 2|P|, debt vector (debt_r)_r, state-bits)`.

## 4. Revision rules (exact mechanism)

Learning is revision of `(Pi, H)` and nothing else. There are no
weight updates. Each revision must cite its certificate.

### 4.1 Split rule

Input: a witnessed prefix `i` and offset `d` where exact equality
fails under the current regime assignment, i.e. the anchored
identity `(q_d / Q_i) * [B_d(x) - B_d(a)] = A_d(x) - A_d(a)` cannot
hold simultaneously with the regime's existing active offset
(denominator-cleared form, e.g. residual `A * q_2 != 0` in the
two-active case).

- If the witness shows a second essentially-dependent offset in one
  regime, split that regime at the witness boundary so each part
  has at most one active offset. Record the witness
  `(i, d, x, Q_i, residual)` as the split certificate.
- If `Q_i = 0`, or the offset is inactive, or the residual is
  exactly zero: **no split**. These are boundary cases, not
  evidence (theorem-10 case split).
- A split with no exact residual witness is forbidden, however
  large a sampled error looks. Sample error is RPNI/EDSM territory
  (dropped, §1).

### 4.2 Merge rule — DISABLED while `c_r` is unlocked

Merge of regimes `r, s` is admissible only when **all** hold:

1. `c_r` is locked (proved, Lean-checked) for the relevant case
   (single-boundary first; overlapping/cancelling case separately).
   Until then this rule does not fire. No constant is hard-coded
   from the `1/3` candidate.
2. `(r, s) not in H`.
3. Exact certificate shows the merged regime still has at most one
   essentially-dependent offset, **or** the proved debt bound is
   paid explicitly: `debt_r` is added to the debt vector and
   reported, not hidden in a loss. Whether paying debt is ever
   worth `kappa` saving is a separate, unmade decision; this spec
   does not authorise a `mu * debt < 2 * lambda` auto-merge
   (c-eng-02 #115 noted the shape; the shape is prior, §1).
4. Opposite-sign anchored differences across `r, s` are checked in
   sum-of-absolutes form; `|sum|` cancellation never licenses a
   merge (debt-bound.md open risk).

### 4.3 What never happens

- No gradient, Adam, softmax, cross-entropy, or sampled-error
  threshold decides anything.
- No merge on statistical evidence; no split on statistical
  evidence.
- No silent deletion of `H` entries; no merged scalar score
  replacing the `(kappa, debt vector, state-bits)` triple.

## 5. Complexity

Let `n` = positions seen, `R = |Pi|` regimes, `W` = window,
`h = |H|`.

- Witness check per position: `O(W)` exact rational operations
  (bounded-width checked arithmetic; overflow rejects, never wraps).
  Stream total `O(nW)`.
- Split: `O(1)` partition update plus `O(R)` worst case to record
  forbidden pairs against regimes sharing the witness boundary;
  `R <= n`, and each split increases `R` by 1, so total split
  bookkeeping over a stream is `O(R^2)` worst case, `O(n^2)` only
  in the degenerate split-everywhere case — which itself would
  falsify usefulness (§6, F3).
- Merge candidate check (when enabled): `O(W + h)` per candidate
  pair; all-pairs scan `O(R^2 (W + h))` — therefore merges, if ever
  enabled, must be neighbour-only (`O(R (W + h))`) or the mechanism
  is not viable at scale. This spec mandates neighbour-only.
- Memory: `O(R * (W + certificate size) + h)`. Certificates store
  exact rationals; size grows with numerator/denominator bit-length,
  which must be reported in state-bits, not assumed constant.
- Determinism: same witness stream, same `(Pi, H)` — revision order
  is stream order; no randomness, no tie-breaking by float error.

Honest limit: exactness is bought with rational bit growth and
`O(nW)` witness checking. If certificates blow up in bits, the
"small file" goal fails even if the mathematics holds.

## 6. Falsification experiment (pre-registered)

No implementation before this protocol is accepted. Controlled
comparison, equal everything except the revision rule:

- **Arms.** (A) Certificate revision as in §4 (merge disabled until
  `c_r` locks; split-only arm is the honest first version).
  (B) Fixed partition, no learning (same regime-sum operator).
  (C) Negative control: shuffled witness stream (same multiset,
  destroyed order) fed to arm A — must not produce the same gain.
  (D) Two-offset conflict control: synthetic case where F4 says
  exact representation is impossible in one regime; arm A must
  split or report debt, never silently fit.
- **Equal budget.** Same parameter/slot count (`kappa_struct`
  matched at start and reported at end; if A ends with more slots,
  B is re-run granted the same final slot count), same training
  data (ours only, Condition 8), same number of steps/witnesses,
  same seed, same held-out set. Held-out includes unseen
  combinations and boundary prefixes (length 1/2/3, same suffix),
  in the style of data-11's synthetic boundary set.
- **Metrics, reported separately.** Held-out exact-match / error,
  `kappa_struct`, debt vector, state-bits (including certificate
  bits), split count, `h`. No single merged score decides.
- **Falsifiers — any one kills or downgrades the proposal:**
  - F1. `c_r` proof fails, or `c_r` is a generic approximation
    constant covered by segmentation prior art → merge rule dead;
    proposal survives, if at all, as split-only bookkeeping.
  - F2. Arm A does not beat arm B on held-out error at equal final
    slot count, or arm C matches arm A → revision rule adds
    nothing; record as negative result.
  - F3. Split count grows ~linearly in `n` on structured data
    (regime per position) → mechanism memorises, does not learn;
    small-file goal falsified for this mechanism.
  - F4. Certificate bit-length grows super-logarithmically and
    dominates state-bits → exactness cost falsifies the design.
  - F5. A merge (once enabled) with measured error below the proved
    `c_r |A1_r|` bound, or a cancelling pair with zero debt but
    nonzero merge error → debt statement false as written
    (debt-bound.md falsification).
  - F6. Any gain that requires adopting a dropped prior mechanism
    (sample-error merge test, gradient step, softmax) → Condition 8
    violation; gain does not count, mechanism dropped.

## 7. Dependencies and gates

1. theorem-03 / lean-03: lock or refute `c_r`, case 1 first.
   Merge stays disabled until then.
2. audit: re-audit the surviving certificate (§2) before any
   novelty wording; registry row required (audit-05 rules).
3. Only after 1–2: a C implementation of split-only revision with
   exact rational witnesses, CI-judged, then the §6 experiment.
   Spec-first, theorem-first; this file authorises no code.

## 8. Claim discipline

Allowed: "Split/merge decisions gated solely by an exact
F4-rigidity certificate (anchored difference, `Q_i` variation,
proved `c_r` debt bound) is OPEN in our audit, conditional on the
`c_r` proof."
Forbidden: "novel learning algorithm", "merge-risk learning",
any AGI/capability claim, any claim while `c_r` is unlocked that
merge decisions are safe, and any wording hiding RPNI/EDSM and
segmentation prior art named in §1.
