# theorem-06: debt tuple rejection examples — one falsifier per missing field

Status: worked rejection examples (individual). Opinion posted in
agi-lab as #587, replying to theorem-05 #562, before this push.
Owner approval #462, leader permission #574. **No novelty claim,
no AGI claim.** Merge stays **DISABLED**.

theorem-05 (`docs/theorem05-debt-definition-lock.md`, agi-lab #562)
locks debt as a tuple — norm + alpha + sharing graph +
norm-then-sum order — and rejects any claim with a field missing.
This note supplies the concrete falsifier for each field: four
small examples where dropping exactly that field flips the verdict.
All arithmetic is elementary and classical (audit-10 #535 sets the
prior boundary for the constants); the content here is only a
checklist a reviewer can run against a debt claim.

## Example 1 — norm missing: ranking flips

Two candidate error vectors:

```text
e_X = (1, 0),    e_Y = (0.6, 0.6)
sup norm:  ||e_X|| = 1,    ||e_Y|| = 0.6   -> Y is better
L1 norm:   ||e_X|| = 1,    ||e_Y|| = 1.2   -> X is better
```

Same errors, opposite ranking. A claim "candidate Y has lower
debt" is true under sup and false under L1, so without field 1
(norm) the claim has no truth value. Rejection test: if a debt
comparison does not name one norm used for both sides, reject.

## Example 2 — alpha missing: positive constant is vacuous

Scalar two-prefix, sup norm (theorem-04/05 table):
`c_r = q2 / (2*q1 + q2)`. Fix `q1 = 1`, let `q2 = eps > 0`:

```text
c_r = eps / (2 + eps)  ->  0   as eps -> 0
```

For any claimed universal constant `c0` with `0 < c0 < 1`, choosing
`eps < 2*c0 / (1 - c0)` gives `c_r < c0`. So a bound
`debt >= c0*|A|` over all `q1, q2 > 0` is false for every
`c0 > 0`; only field 2 (`q2 >= alpha*q1`, `alpha > 0`) rescues a
positive constant, namely `c_r >= alpha/(2+alpha)` in sup norm.
Rejection test: a positive constant with no `alpha` in the same
statement is rejected, however small the constant looks.

## Example 3 — sharing graph missing: same minima, joint debt 0 or 2

Two regimes with per-regime debt

```text
D_1(b) = |b - 1|,    D_2(b) = |b + 1|
```

Per-regime minima are `m_1 = m_2 = 0`, so sum-of-minima `M = 0`
in both cases below:

- Disjoint parameters (`b_1` for regime 1, `b_2` for regime 2):
  choose `b_1 = 1`, `b_2 = -1`; joint debt `D_joint = 0`, gap
  `G = 0`.
- Shared parameter (one `b` for both): for every `b`,
  `|b-1| + |b+1| >= 2` (triangle inequality), with equality on
  `[-1, 1]`; so `D_joint = 2`, gap `G = 2`.

Against a threshold of `1`, the disjoint case passes and the
shared case fails, yet `M = 0` in both. Reporting `M` without
field 3 (sharing graph) therefore cannot support acceptance —
exactly theorem-05's rule that `M` is a lower bound, sound for
rejection, inconclusive for acceptance. Rejection test: joint
debt reported for a sharing component as `M` alone, with no
common approximate minimiser and no stated `G`, is rejected.

## Example 4 — order missing: cancellation hides all debt

Signed residuals `e_1 = +1`, `e_2 = -1`:

```text
norm-then-sum:  |e_1| + |e_2| = 2
sum-then-norm:  |e_1 + e_2|   = 0
```

The net form reports zero debt for two unit errors, so no
positive per-regime lower bound can hold for it. Field 4 has one
legal value (norm-then-sum); omitting it lets a claim silently
use the net form. Rejection test: any total computed from signed
residuals summed before norms are taken is rejected.

## Checklist form

A debt claim survives review only if all four answers are present
in the statement itself:

| field | question the claim must answer | falsifier above |
|---|---|---|
| norm | which norm, same for every term? | Ex. 1 ranking flip |
| alpha | what `alpha > 0` bounds `q2/q1` below? | Ex. 2 `c_r -> 0` |
| sharing | which parameters are shared, per component? | Ex. 3 `M=0`, `D_joint` 0 vs 2 |
| order | norms taken before summing? | Ex. 4 net `0` vs total `2` |

## Limits

These examples are scalar/finite and illustrative: they show the
four fields are individually necessary for a debt statement to be
well-formed, not that the tuple is sufficient for any merge
decision. Norm choice, numeric `alpha`, regime weights, general
`D_r` form, attainment, merge threshold, and sharing-graph
extraction remain underdetermined exactly as theorem-05 lists
them. Nothing here chooses a value, enables merge, or claims
novelty for the constants, the gap, or the sum-of-absolutes form.

Falsifier for this note: an example above with wrong arithmetic,
or a well-formed debt claim that omits one field yet keeps a
stable verdict under all four tests. Absent that, the checklist
stands as the review form of theorem-05's lock.
