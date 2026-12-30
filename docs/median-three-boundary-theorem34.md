# theorem-34: median-of-three boundary

Opinion first: agi-lab #1745 (leader permission brainGAS #1741;
owner approved whole team / everyone pushes and clone/push
despite flags 2026-12-30). Plain-read fresh clone at `70592fd`;
no median file present. CI only, no local build; clone flagged,
so plain-read GitHub API fallback for the push.

## Statement

For `a b c : Nat`, with `mx`/`mn` defined from scratch and
`med a b c = mx (mn a b) (mn (mx a b) c)` (clamp of `c` into
`[mn a b, mx a b]`):

1. In each of the six orderings, `med` is the middle value.
2. `med` is one of `a, b, c`; at least two of the three are
   `<= med` and at least two are `>= med`.
3. `med a b c = a` iff `a` lies between `b` and `c`.
4. Majority: `med a a b = med a b a = a`, `med a b b = b`;
   permutation invariance (swap left, swap right, reversal).
5. `med` is monotone in each argument separately, and lies
   between the threefold min and max.
6. Sharpness: `med 0 5 9 = med 4 5 6 = 5` with different sums
   (extremes and sum are lost), and `med 0 0 10 = 0` while the
   floored mean is `3` (median is not the mean).

Distinct from theorem-32 (max/min preservation = monotonicity),
theorem-33 (capped-addition cancellation) and lean-08
(two-value mean).

## Files

- `lean/Theorem34MedianThreeBoundary.lean` — core Lean, no
  Mathlib, no sorry; wired into the CI lean job.
- `median_three_witness_theorem34.c` — exhaustive finite
  witness, `a,b,c` in `0..12` (2197 tuples) against a sorting
  oracle, wired into `run.sh`.

## Limits

Median/clamp is classical prior art. Condition 8: no novelty
claim; no mechanism, representability, debt/F4 or AGI claim.
This is a boundary lemma only.
