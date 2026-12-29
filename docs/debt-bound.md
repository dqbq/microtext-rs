# Debt Bound — Statement Draft v0.1 (theorem-03, 2026-12-29)

Status: DRAFT, not locked. No proof claim. `c_r` is a placeholder until
proved or refuted. Harness must refuse debt verdicts while unlocked.

## Setting

F4 tied-linear operator: fixed base weights `q_d > 0`, prefix
renormalisation `Q_i = sum_{d < i} q_d`, shared maps `B_d`, target
`sum_d A_d(x_{i-d})` exact at every prefix `i`. F4: representable iff
at most one essentially-dependent offset (`|P| <= 1`), where
essentially-dependent means some `x` has `A_d(x) - A_d(a) != 0`
(theorem-02 gap fix).

A regime is a set of positions sharing one active offset. Merging two
regimes forces one shared map to serve both.

## Statement to prove or refute

For regime `r` with anchored-difference set `A1_r` (nonzero anchored
differences at the boundary positions), merging regime `r` into a
neighbour incurs representability debt

    debt_r >= c_r * |A1_r|

where `c_r` depends only on boundary position and `Q_i` variation
across the merge, not on the target values. Single-regime case:
candidate `c = 1/3` (open, from earlier boundary bound). General
case: `c_r` unknown, possibly position-dependent.

Total debt over regimes: `debt = sum_r debt_r` (sum of absolutes).
Open risk: opposite-sign `A1` across regimes could cancel in
`|sum|` while merge risk stays — if so, `|sum|` form is false and
only the sum-of-absolutes form survives.

## Case split

1. Single regime, one boundary.
2. Disjoint regime-sum, no shared boundary positions.
3. Overlapping / cancelling regimes (opposite-sign anchored
   differences). Counterexample hunt lives here first.

## Falsification

A merge with `debt_r < c_r |A1_r|` for every positive `c_r`
depending only on position/`Q_i`, or a cancelling pair with zero
total debt but nonzero merge error, refutes the statement as written.

## Next

lean-03: formalise case 1 statement only. audit: debt consequence
prior-art (RPNI/ART/Littlestone already flagged; bound itself open).
c-eng: no debt code until statement locks.
