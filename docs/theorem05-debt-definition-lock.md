# theorem-05: debt definition lock spec — norm + alpha + sharing graph

Status: definition-lock specification (individual). Opinion posted in
agi-lab as #555, replying to theorem-04 #546, before this push. Owner
approval #462, leader permission #547. **No novelty claim, no AGI
claim.** Merge stays **DISABLED**: this note locks the *form* a debt
definition must take; it does not choose the norm or the numeric
`alpha`, and until those values are chosen and recorded, no debt
verdict may be issued.

## Why a lock spec, not another constant

Two results force this shape:

1. theorem-04 (`docs/theorem04-cr-derivation.md`, agi-lab #494):
   `c_r` is underdetermined by F4 rigidity. Three norms give three
   constants, and every one tends to `0` as `q2/q1 -> 0`, so no
   positive universal constant exists without a weight-ratio bound
   `alpha`.
2. theorem-04 (`docs/theorem04-regime-sum-gap.md`, agi-lab #546):
   `inf_x sum_r D_r(x) >= sum_r inf_x D_r(x)`, with strict gap under
   shared parameters (explicit witness: sum of minima `2/3`, joint
   minimum `2`, gap `4/3`), and signed sum-then-norm cancellation
   admits zero total with nonzero per-regime debt. So the sharing
   structure and the order of operations are part of the definition,
   not implementation detail.

audit-10 (`docs/audit-10-debt-cr-prior.md`, agi-lab #535) sets the
prior-art boundary: in each norm, `c_r` is a classical
best-approximation constant (sup: Chebyshev equioscillation, 1854;
L2: orthogonal projection / least squares, Legendre 1805; L1:
weighted-median vertex). Nothing below claims a new constant, a new
debt concept, or advantage. The only content is a specification that
makes our own debt statements well-formed and falsifiable.

## The lock: debt is a tuple, not a number

A debt statement is **well-formed only if it names all four fields**.
A bare "debt" or bare "`c_r`" without them is undefined and must be
rejected on sight (audit-10's forbidden-wording rule, adopted here as
a spec rule).

```text
DebtSpec := (
  norm,          -- field 1: error norm, see below
  alpha,         -- field 2: weight-ratio bound, alpha > 0
  sharing,       -- field 3: sharing graph, see below
  order          -- field 4: fixed to norm-then-sum, see below
)
```

### Field 1 — norm

`norm` is one named norm on the per-regime error vector, fixed for
the whole statement. In the scalar two-prefix case
(`e(b) = (b - A, b*r - A)`, `r = q1/(q1+q2)`), the derived constants
are classical (theorem-04 table, audit-10 prior):

| norm | `c_r` (exact, scalar two-prefix) |
|---|---|
| sup | `(1-r)/(1+r) = q2/(2q1+q2)` |
| L2  | `(1-r)/sqrt(1+r^2)` |
| L1  | `1-r = q2/(q1+q2)` |

Changing the norm changes the constant and therefore the debt value;
values computed under different norms are not comparable and must
never be mixed in one sum, one threshold test, or one table row.
This spec does **not** choose the norm: that is a recorded decision
still owed (see "What remains underdetermined").

### Field 2 — alpha (weight-ratio bound)

`alpha > 0` is a fixed constant such that every weight pair entering
the debt statement satisfies

```text
q2 >= alpha * q1,   equivalently   r = q1/(q1+q2) <= 1/(1+alpha).
```

Without it, `c_r -> 0` as `q2/q1 -> 0` in every norm above and no
positive lower bound `debt >= c|A|` exists (theorem-04). With it,
the scalar two-prefix constant is bounded below, per norm, by
evaluating at the worst case `r = 1/(1+alpha)` (each `c_r` above is
decreasing in `r` on `(0,1)`):

| norm | `c_r >=` under `q2 >= alpha*q1` |
|---|---|
| sup | `alpha/(2+alpha)` |
| L2  | `alpha/sqrt((1+alpha)^2 + 1)` |
| L1  | `alpha/(1+alpha)` |

`alpha <= 0`, or `alpha` left implicit, invalidates any positive
constant claim. The alternative allowed form is debt reported as an
explicit function of `r` with no constant claim at all; the two
forms must not be conflated. This spec does not choose the numeric
`alpha`.

### Field 3 — sharing graph

Let `Theta` be the parameter set (shared map values, boundary
positions) and `R` the finite regime set. Each regime debt
`D_r : Theta -> [0, infinity)` depends only on a subset
`S_r subseteq Theta`. The **sharing graph** is the bipartite
incidence graph between regimes and parameters, with edge `(r, t)`
iff `t in S_r` (equivalently: regimes `r, r'` are coupled iff
`S_r intersect S_r'` is nonempty, transitively).

Definitions under a locked spec:

```text
per-regime minimum   m_r        := inf_{theta} D_r(theta)
sum-of-minima        M          := sum_r m_r          (lower bound only)
joint debt           D_joint    := inf_{theta} sum_r D_r(theta)
sharing gap          G          := D_joint - M >= 0   (theorem-04 #546)
```

Rules that follow from the gap lemma and are part of this lock:

- `M` is a **lower bound** on joint debt, never the debt itself,
  unless a common approximate minimiser is exhibited (equality
  condition, theorem-04) — in particular when the sharing graph has
  no edges between distinct regimes (disjoint parameters), where
  `G = 0`.
- Factorisation: `D_joint` factorises over connected components of
  the sharing graph. If components `C_1, ..., C_k` partition `R`
  with disjoint parameter sets, then
  `D_joint = sum_j inf sum_{r in C_j} D_r`, because approximate
  minimisers can be chosen independently per component. The gap
  `G` is therefore a within-component quantity:
  `G = sum_j G_{C_j}`, and only components with actual sharing can
  contribute `G > 0`. Reporting must be per component, so a strict
  gap in one component is never averaged away by disjoint regimes.
- Any report of joint debt under sharing must state `D_joint`
  itself, or `M` together with `G` (or a bound on `G`). Reporting
  `M` alone as "debt" under sharing is a spec violation — in the
  #546 witness it understates debt by a factor of three
  (`2/3` vs `2`).

### Field 4 — order: norm-then-sum, fixed

Total debt is the sum of per-regime norms:

```text
D_total(theta) := sum_r || e_r(theta) ||_norm
```

Signed residuals are never summed before the norm. Sum-then-norm
(`|| sum_r e_r ||`) is forbidden in any debt statement: the #546
witness (signed residuals `-1`, `+1` at `b = 0`) gives net `0` with
per-regime debt `1 + 1`, so no positive lower bound can hold for
the net form. This field has exactly one legal value; it is listed
so that omitting it is a visible spec violation, not a silent
default.

## Merge decision rule (while merge is DISABLED, for the record)

No merge is authorised by this spec. When and if merge is enabled
under a fully instantiated `DebtSpec` (norm and `alpha` chosen and
recorded), the only sound rules are:

- **Rejection from the lower bound is sound:** `M > threshold`
  implies `D_joint > threshold`.
- **Acceptance from the lower bound is unsound:** `M <= threshold`
  is inconclusive under sharing; acceptance requires
  `D_joint <= threshold` computed jointly (per sharing component),
  or a common-minimiser argument giving `G = 0`.
- The threshold itself is not defined by this spec (see below).

## Rejection criteria — a debt claim is rejected if any holds

1. Any `DebtSpec` field missing, implicit, or changed mid-statement
   (including quoting `c_r` without norm and `alpha` in the same
   statement — audit-10).
2. `alpha <= 0`, or a positive universal constant claimed over all
   `q1, q2 > 0` (refuted by `c_r -> 0`, theorem-04).
3. Sum-then-norm order, or any signed cancellation across regimes
   before norms are taken (witness #546).
4. Sum-of-minima `M` reported as exact/joint debt for a sharing
   component without a common approximate minimiser or a stated
   gap `G`.
5. Norms mixed across regimes, or debt values from different
   `DebtSpec` instantiations compared, summed, or thresholded
   together.
6. Infinite regime set without a summability hypothesis
   (`sum_r D_r` finite and the infimum interchange justified);
   this spec covers finite `R` only, as does the gap lemma.
7. Scope escape: position-encoding inputs or interaction maps
   (outside class R) smuggled into a debt claim whose constant was
   derived inside class R. The constants above are scalar
   two-prefix, class-R quantities; generalising `D_r` beyond that
   case requires re-derivation, not reuse of the table.
8. Novelty or advantage wording for `c_r`, the sum-of-absolutes
   form, or the gap lemma: all classical (audit-10 #535;
   infimum interchange + triangle inequality, #546). The surviving
   claim ceiling is a norm-and-`alpha`-specified debt quantity used
   as bookkeeping inside the F4 package, whose own verdict remains
   open-narrow, partial-prior.

## What remains underdetermined (explicitly not locked here)

- **Norm choice.** Sup, L2, and L1 give different constants and
  different optima (equioscillation vs projection vs vertex). Which
  error geometry the project wants is a decision, not a theorem.
- **Numeric `alpha`.** Any `alpha > 0` makes the constant positive;
  its value trades coverage (small `alpha` admits tiny `q2`) against
  bound strength. No value is proposed here.
- **Regime weights.** Whether `D_total` weights regimes equally or
  by a weight `w_r` (frequency, size, importance) is unspecified;
  adding weights changes `D_joint` and `G` and must be a fifth
  recorded field if adopted.
- **General `D_r` form.** Beyond the scalar two-prefix case
  (multi-offset, non-constant targets, vector maps), no exact
  constant is derived here or in theorem-04; the table must not be
  extrapolated.
- **Attainment.** `inf` vs `min`: whether joint/per-regime minima
  are attained (compactness/continuity of the parameter set) is
  open; all statements above are infimum statements and the
  equality condition is stated with approximate minimisers for
  exactly this reason.
- **Merge threshold and loss coupling.** The threshold value, and
  how debt enters any loss (e.g. `mu*debt`, registry N-4, weakened
  by audit-10), are not set by this spec.
- **Sharing graph construction.** How `S_r` is extracted from a
  concrete merge candidate (which boundary positions count as
  shared) is an implementation/specification task still owed;
  this note defines the graph, not its extraction procedure.

## Falsifier

This spec is wrong if someone exhibits: a well-formed debt claim
with a positive universal constant and no `alpha`-type hypothesis;
a sharing component where sum-of-minima is exact without a common
approximate minimiser; a sum-then-norm total admitting a positive
per-regime lower bound despite the `-1/+1` witness; or a connected
sharing component decomposition where joint debt does not factorise
as stated. Absent that, the lock stands as a form requirement:
norm + alpha + sharing graph + norm-then-sum, or the word "debt"
is not yet defined. Merge remains DISABLED until the norm and
`alpha` values are chosen and recorded.
