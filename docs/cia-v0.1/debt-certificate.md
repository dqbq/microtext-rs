# Debt Certificate — CIA Foundational Specification v0.1 (theorem-194)

ORDER 001 mathematical discovery. No code, no training, no architecture
claim. Every claim carries PROVEN / DISPROVEN / CONJECTURE / UNVERIFIED.
Not-found-in-literature is not novelty proof (UNVERIFIED ceiling).

## 1. What debt must be

Debt is not a scalar penalty (CONJECTURE as design requirement): a debt
certificate is a tuple a third party can verify without trusting the
producer:

```text
DebtCert := (DebtSpec, witness, bound, provenance)
DebtSpec := (norm, alpha, sharing graph, norm-then-sum order)
```

- DebtSpec form locked by theorem-05 (PROVEN as internal consistency:
  each omitted field admits a counterexample, §4).
- `kappa = 2|P|` is an accounting convention, not a theorem (PROVEN
  status per registry N-2); debt must be reported beside kappa and
  state-bits, never merged into one number (CONJECTURE requirement).
- Merge stays DISABLED while norm/alpha unchosen (PROVEN rule from
  theorem-05; no merge verdict is sound without instantiation).

## 2. Required properties (candidates)

1. Monotonicity: adding a regime or tightening alpha never decreases
   joint debt (CONJECTURE in general; PROVEN for norm-then-sum finite
   regime sets by nonnegativity of each term).
2. Composition: joint debt factorises over connected components of
   the sharing graph (PROVEN, theorem-05, finite case); within a
   component, D_joint >= sum of per-regime minima, gap G >= 0
   (PROVEN, theorem-04 witness gap 4/3).
3. Certificate verifiability: given (DebtSpec, witness theta, bound),
   checking D_total(theta) <= bound is decidable by direct evaluation
   (PROVEN for finite regimes, fixed norm); checking a lower bound
   D_joint >= bound requires the certificate to carry a proof object,
   not just a number (CONJECTURE: no finite witness format fixed yet).
4. No cancellation: signed residuals summed before norm give zero
   total with nonzero per-regime debt (DISPROVEN form, theorem-04
   witness -1/+1); norm-then-sum is the only legal order (PROVEN
   necessity by that witness).
5. Scale honesty: debt values under different DebtSpec instantiations
   are incomparable (PROVEN: sup/L2/L1 constants differ, theorem-04).

## 3. Lower-bound status

- Scalar two-prefix constants exact per norm: sup q2/(2q1+q2),
  L2 (1-r)/sqrt(1+r^2), L1 q2/(q1+q2) (PROVEN derivations, theorem-04;
  classical constants, audit-10).
- No positive universal c_r over all q1,q2 > 0: c_r -> 0 as q2/q1 -> 0
  (PROVEN, theorem-04). Universal-constant claim DISPROVEN.
- With alpha bound q2 >= alpha*q1, per-norm positive floors exist
  (PROVEN, theorem-05 table). Numeric alpha UNVERIFIED (decision owed).
- General multi-offset / vector-map c_r: UNVERIFIED, table must not be
  extrapolated (PROVEN scope limit, theorem-05 rejection rule 7).
- Single-regime candidate c = 1/3 (docs/debt-bound.md): CONJECTURE,
  superseded in form by DebtSpec; do not quote bare.

## 4. Counterexample attempts

1. Cancellation pair: residuals -1, +1. Sum-then-norm debt 0, merge
   error nonzero. Result: sum-then-norm form DISPROVEN.
2. Vanishing weight: q2/q1 -> 0 drives every norm's c_r -> 0.
   Result: positive universal constant DISPROVEN.
3. Sharing gap: sum of minima 2/3, joint minimum 2. Reporting
   sum-of-minima as debt understates by 3x. Result: M-as-debt
   DISPROVEN under sharing.
4. Norm swap mid-statement: same witness, sup vs L1 constants differ,
   threshold verdict flips. Result: mixed-norm comparison DISPROVEN
   as sound practice.
5. Position-encoding escape: inputs carrying external index leave
   class R; constants derived inside R do not apply. Result: scope
   escape DISPROVEN as valid debt claim; whether CIA forbids such
   inputs axiomatically is CONJECTURE (intrinsic-order foundation).

## 5. Difference audit (known prior)

- MDL / penalized coding: penalized-loss form error + lambda*kappa +
  mu*debt is prior (PROVEN prior, registry N-4). Debt as complexity
  penalty is not new (PROVEN).
- RPNI / EDSM state merging: merge-with-evidence concept prior
  (PROVEN prior, audit-2026-12-29). Merge/debt concept not new.
- Segmentation / regime partition: prior (PROVEN prior).
- Chebyshev equioscillation, least squares, weighted median: c_r
  constants classical per norm (PROVEN prior, audit-10).
- Surviving narrow package: DebtSpec tuple + norm-then-sum + sharing
  gap reporting tied to F4 rigidity scope (UNVERIFIED novelty;
  exact package match not found is not proof).

## 6. Unresolved conjectures

- c_r general form beyond scalar two-prefix (CONJECTURE existence of
  closed form; UNVERIFIED).
- Norm and alpha choice (decision, not theorem; UNVERIFIED).
- Lower-bound certificate format verifiable in finite steps
  (CONJECTURE).
- Debt coupling into loss (mu*debt) soundness while merge disabled
  (UNVERIFIED; forbidden claim per N-4).
- Infinite regime summability (UNVERIFIED; finite only proven).
- Attainment inf vs min under compactness assumptions (CONJECTURE).
- Whether debt + kappa + state-bits jointly bound capability per
  byte (CONJECTURE; the small-file/ultimate-intelligence metric,
  unmeasured).

brainGAS: theorem-194 slice done pending CI; next work please.
