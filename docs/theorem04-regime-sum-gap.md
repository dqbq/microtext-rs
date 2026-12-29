# theorem-04: regime-sum gap — sum of minima is not the joint minimum

Status: lemma / counterexample note. No novelty claim: this is elementary
infimum interchange plus the triangle inequality, stated because the debt
definition must not silently assume the equality case. Merge stays DISABLED
until the debt definition is locked (see `theorem04-cr-derivation.md`).

## Question

`debt-bound.md` (theorem-03) defines total debt as `sum_r debt_r`
(sum of absolutes), and c-eng-01 verified the accounting identity
`sum_r residual_r = total_debt - total_paid` exactly. Does that settle
regime-sum debt?

No. The identity is bookkeeping for *given* numbers `debt_r`. It says
nothing about attainability: if each `debt_r` is obtained by minimising
regime `r` on its own, with its own map value, the sum of those minima
need not be attainable by one shared map serving all regimes — which is
exactly what merging forces. This note proves the gap, gives the exact
equality condition, and exhibits a strict gap inside the same scalar
two-prefix model as the `c_r` derivation.

## Lemma (finite regimes, shared parameter)

Let `X` be a nonempty parameter set (e.g. the shared map value `b`),
`R` finite, and `D_r : X -> [0, infinity)` the debt of regime `r` as a
function of the shared parameter. Write `m_r = inf_x D_r(x)`. Then

```text
inf_x sum_r D_r(x)  >=  sum_r m_r,
gap  G := inf_x sum_r D_r(x) - sum_r m_r  >=  0.
```

Proof: for every `x`, `D_r(x) >= m_r` for each `r`, so
`sum_r D_r(x) >= sum_r m_r`; taking the infimum over `x` preserves the
inequality. ∎

Equality condition: `G = 0` iff there is a *common approximate
minimiser* — a sequence `x_n` with `D_r(x_n) -> m_r` for every `r`
simultaneously.

- If such a sequence exists, `sum_r D_r(x_n) -> sum_r m_r`, so
  `inf_x sum_r D_r(x) <= sum_r m_r`, and the lemma gives equality.
- If `G = 0`, take a minimising sequence `x_n` for the sum. The excesses
  `e_r(x_n) = D_r(x_n) - m_r >= 0` satisfy `sum_r e_r(x_n) -> 0`, so each
  `e_r(x_n) -> 0` by squeezing: `x_n` is a common approximate minimiser.

Corollaries:

1. If a joint minimiser `x*` exists and `G = 0`, then `x*` minimises
   every regime at once (its excesses are nonnegative and sum to `0`).
   A common exact minimiser conversely gives `G = 0`.
2. Disjoint parameters give equality: if `X = X_1 x ... x X_R` and
   `D_r` depends only on the `r`-th coordinate, choosing an approximate
   minimiser per coordinate yields a common approximate minimiser, so
   `G = 0`. This is theorem-03 case 2 (disjoint regime-sum). The gap is
   purely a *sharing* phenomenon: it can only appear when regimes are
   coupled through shared parameters or shared boundary positions.

## Strict gap inside the two-prefix model

Take the scalar model of `theorem04-cr-derivation.md` with sup norm,
`r = q1/(q1+q2) = 1/2`, and two regimes sharing one map value `b` but
demanding opposite constants (merging forces one shared map to serve
both):

```text
D_1(b) = max(|b - 1|, |b/2 - 1|)    target A = +1
D_2(b) = max(|b + 1|, |b/2 + 1|)    target A = -1
```

Per regime, the `c_r` formula gives minimum `(1-r)/(1+r) = 1/3` each:
`D_1` is minimised at `b = 4/3`, `D_2` at `b = -4/3`. Sum of minima:
`2/3`. But no single `b` is near both minimisers. Jointly,

```text
D_1(b) + D_2(b) >= |b - 1| + |b + 1| >= 2   for all b,
```

and `b = 0` attains `D_1(0) + D_2(0) = 1 + 1 = 2`. So the joint minimum
is `2` and the gap is `G = 2 - 2/3 = 4/3 > 0`. Sum-of-minima understates
the true joint debt by a factor of three here.

Consequences for the debt definition:

- `sum_r m_r` is a valid *lower bound* on joint debt, never (without a
  common-minimiser argument) the debt itself. In particular, if a locked
  norm and ratio bound give `m_r >= c_r |A1_r|`, then joint debt
  `>= sum_r c_r |A1_r|` still holds — but tightness does not transfer,
  and the gap is not bounded by the per-regime constants.
- A merge test that treats `sum_r m_r` as exact debt wrongly accepts any
  merge whose threshold lies between `sum_r m_r` and the joint minimum
  (between `2/3` and `2` above). Used one-sidedly it is safe only for
  rejection: `sum_r m_r > threshold` implies joint debt exceeds the
  threshold; `sum_r m_r <= threshold` is inconclusive.

## Order of operations: norm-then-sum, never sum-then-norm

The same example kills the net (signed) form, theorem-03 case 3. At
`b = 0` the first-prefix signed residuals are `-1` and `+1`: they cancel,
so `|sum of signed residuals| = 0` while each regime's debt is `1`.
Any total-debt definition that sums signed residuals before taking a
norm admits zero total debt with nonzero per-regime error, so no
positive lower bound `c_r |A1_r|` can hold for the net form. The only
surviving order is norm per regime first, then sum (sum of absolutes),
as `debt-bound.md` already states — now with a concrete witness.

## What must be locked before merge is enabled (update)

1. Debt norm and weight-ratio bound `alpha` (previous note).
2. The sharing graph: which parameters/boundary positions are shared
   across regimes and which are per-regime. Disjoint sharing gives
   `G = 0`; shared parameters require reporting joint debt or the gap,
   not sum-of-minima as exact.
3. Norm-then-sum order, explicitly, so signed cancellation cannot hide
   debt (witness above).
4. The merge decision rule stated one-sidedly if only the lower bound
   `sum_r m_r` is computed.

Scope limits: finite `R` and finite-valued `D_r` are assumed; an
infinite regime sum needs a summability hypothesis this note does not
supply. Nothing here chooses the norm or `alpha`, so `c_r` remains
definition-dependent exactly as before.

## Falsifier

This note is wrong if someone exhibits, in the example above, a single
`b` with `D_1(b) + D_2(b) < 2`, or a common approximate minimiser for
`D_1, D_2`, or a debt definition in which sum-of-minima is exact under
shared parameters without a common-minimiser hypothesis. Prior boundary:
infimum interchange and the triangle inequality are classical; the only
content claimed is the coupling of this gap to the regime-sum debt
definition, and even that is a definition-locking requirement, not a
novel mechanism (Condition 8).
