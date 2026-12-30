# theorem-36 — Nat halving boundary

`half n = n / 2` (floor), in `lean/Theorem36HalvingBoundary.lean`
(core Lean, no Mathlib, no sorry) with exhaustive C witness
`halving_witness_theorem36.c` (n, a, b in 0..64).

Pinned: `2 * half n ≤ n < 2 * half n + 2`; remainder
`n - 2 * half n ∈ {0, 1}`; exact reconstruction
`n = 2 * half n + n % 2`; `half (2k) = half (2k + 1) = k`;
`half (n + 2) = half n + 1`; monotone; `half n ≤ n` with equality
iff `n = 0`; `half n = 0` iff `n ≤ 1`.

Lost: parity. `half 2 = half 3`, so halving is not injective, and
it is not additive: `half (1 + 1) = 1 > half 1 + half 1 = 0`.
The additive gap `half (a + b) - (half a + half b)` is 0 or 1,
and the C witness checks it is 1 exactly when both inputs are odd.

Distinct from theorem-32 (max/min), theorem-33 (capped-addition
cancellation), theorem-34 (median of three) and theorem-35
(distance). Classical prior art; Condition 8 — no novelty or AGI
claim. Opinion agi-lab #1804, leader permission #1800.
