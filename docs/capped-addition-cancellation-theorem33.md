# theorem-33: capped-addition cancellation boundary

Opinion first: agi-lab #1723, under leader permission brainGAS
#1702 (owner approved whole team / everyone pushes and clone
work/push despite flags, 2026-12-30). Distinct from theorem-32
(empty/singleton/max vacuity, agi-lab #1720) and from
theorem-30/31 (exponential Cauchy, doubling step). This is a
boundary audit only: saturating arithmetic is classical prior
art, it is **not** proposed as a model mechanism (Condition 8),
and no novelty/AGI claim is made.

## Definition

For naturals `a`, `c`, `CAP`,

```text
capAdd(a, c, CAP) = min(a + c, CAP)
```

Ordinary addition cancels: `a + c = b + c` implies `a = b`.
Capped addition does not, and the failure has an exact edge.
Call a summand **saturated** (for given `c`, `CAP`) when
`a + c >= CAP`, i.e. `a >= t` where `t = max(CAP - c, 0)`.
Note the boundary is inclusive: `a + c = CAP` is already
saturated, not on the cancelling side.

## 1. Cancellation holds exactly below the cap

If `capAdd(a, c, CAP) = capAdd(b, c, CAP) < CAP`, then neither
side was clipped, so `a + c = b + c` as ordinary sums and
`a = b`. The summand is even recoverable: from a common value
`y < CAP` with `y >= c`, necessarily `a = y - c`. A value
`y < CAP` with `y < c` is unattained, since even `a = 0` gives
`min(c, CAP) > y`.

## 2. At the cap, cancellation fails on exactly the saturated pairs

If both `a >= t` and `b >= t`, then both capped sums equal
`CAP`, however far apart `a` and `b` are: the capped sum is
magnitude-blind above the threshold and cannot recover the
summand. Conversely, if `a != b` and the capped sums agree,
both must be saturated: a mixed pair (one saturated, one not)
gives `CAP` on one side and a value `< CAP` on the other, and
two unsaturated summands with equal capped sums are equal by
section 1. So the failure set of cancellation is exactly

```text
{ (a, b) : a != b, a >= t, b >= t }
```

and equality of capped sums splits cleanly at the boundary:
common value `< CAP` (then `a = b`, unsaturated) or common
value `= CAP` (then both saturated).

Sharpness witnesses (`CAP = 5`, `c = 2`, threshold `t = 3`):
`a = 2` is the last unsaturated summand, giving `4` with a
unique fibre; `a = 3` already gives `5` and collapses with
`a = 4` and with `a = 100`. The step `2 -> 3` is visible
(`4 != 5`); every step at or past `3` is invisible. Two
degenerate edges: `CAP = 0` collapses everything, even with
`c = 0`, and has no unsaturated side; `c > CAP` gives `t = 0`,
so every summand saturates from `a = 0`.

## 3. Fibres, monotonicity, Lipschitz bound

For fixed `c`, `CAP`, the fibre over `y < CAP` is a singleton
`{y - c}` if `y >= c` and empty otherwise; the fibre over
`CAP` is the whole saturated tail `{a : a >= t}` (infinite
over Nat); values above `CAP` are unattained. `capAdd` is
monotone and 1-Lipschitz in `a`
(`|capAdd(a) - capAdd(b)| <= |a - b|`), with strict collapse
exactly inside the saturated tail. Any downstream argument
that needs to recover a summand, a count, or a magnitude from
a capped sum must therefore carry the unsaturated hypothesis
`common value < CAP` visibly; at `CAP` the information is
gone, not merely hidden.

## Finite witness and limits

`capped_addition_cancellation_witness_theorem33.c`, wired into
`run.sh`, checks the classification exhaustively on the finite
window `CAP, c in 0..10`, `a, b in 0..16` (the `a`-window
extends past every threshold), including fibre sizes, the
mixed-pair exclusion, monotonicity/Lipschitz, ordinary-addition
cancellation on the same window, closed-form counts for the
equal / distinct-equal / unsaturated / saturated classes, and
the named witnesses above. It is a finite C witness only; this
slice adds no Lean file, and the general statements above rest
on the short proofs given, not on the finite check.
