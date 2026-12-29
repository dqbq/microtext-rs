# Normalisation Rigidity — theorem-09

Status: statement + case split. No proof claim beyond scalar case
already in `lean/F4Rigidity.lean`. OPEN is not novelty proof
(audit-02/05: partial prior, narrow claim only).

## Setup

Fixed base weights `q_d >= 0`, prefix normaliser
`Q_i = sum_{d < i} q_d`, shared single-offset maps `B_d`,
position-blind inputs, no interaction maps `B_S, |S| != 1`
(theorem-06 representability v0.2, H1–H5).
Active offset: `q_d > 0` AND essentially-dependent (lean-05).
Anchored target `F_i = sum_d A_d(x_{i-d})`, anchored at `a`.

Anchored difference at offset `d`, position `i > d`:

    (q_d / Q_i) * [B_d(x) - B_d(a)] = A_d(x) - A_d(a)   (*)

Left side depends on `i` through `Q_i`; right side does not.

## Case split (the rigidity mechanism)

1. **Q_i varying.** If `Q_i != Q_j` for two positions `i, j > d`
   and `A_d(x) != A_d(a)` for some `x`, then (*) at `i` and `j`
   forces `B_d(x) - B_d(a)` to equal two different values —
   contradiction. Hence a second active offset whose entry makes
   `Q` grow destroys representability of the first.
2. **Q_i constant.** If no new weight enters after `d`
   (`q_e = 0` for all later `e`), (*) is one equation, solvable:
   rigidity disappears. This is exactly the boundary case
   `q2 = 0` in `lean/F4Boundary.lean`.
3. **Inactive offset.** `q_d = 0` or `A_d` not essentially
   dependent: (*) is `0 = 0`, no constraint (lean-05 ActiveOffset).

## Statement (candidate, general Q_i)

Under H1–H5, anchored target representable at every prefix
iff at most one active offset. Necessity is case 1 applied to
the earliest active offset once a second active offset enters;
sufficiency is case 2/3 construction.

## Gaps / falsification

- Nonlinear `B_d` with multi-coordinate interaction excluded by
  H4; if interaction cancellation hides `Q_i` variation, this
  statement is false outside class R (theorem-06 escape 2).
- Position-encoding inputs excluded by H3; counterexample in
  `docs/position-encoding-counterexample.md`.
- Division/Y-structure: (*) needs division by `Q_i` in the
  value space; theorem-06 necessity-sketch gap applies here too.
- Falsifier: exhibit H1–H5 data, two active offsets, exact
  equality at every prefix. One such example kills the claim.

## Relation to kappa/debt

Rigidity is why `|P| <= 1` per regime; kappa = 2|P| is
accounting convention (theorem-04), debt prices regime merges
(theorem-03, c_r unlocked). No merged score.
