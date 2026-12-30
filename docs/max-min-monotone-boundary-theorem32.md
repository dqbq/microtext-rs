# theorem-32: max/min-preservation boundary

For `f : Nat -> Nat`, with `mx`/`mn` defined from scratch in
`lean/Theorem32MaxMinMonotoneBoundary.lean`:

- `PresMx f` (forall a b, `f (mx a b) = mx (f a) (f b)`) iff `Mono f`;
- `PresMn f` (forall a b, `f (mn a b) = mn (f a) (f b)`) iff `Mono f`;
- hence `PresMx f` iff `PresMn f`: on a total order neither
  preservation law is stronger than the other.

Proof idea: if `a <= b` then `mx a b = b` and `mn a b = a`, so each
preservation law at the pair `(a, b)` says exactly `f a <= f b`.
Conversely monotonicity orders the images the same way as the inputs,
so both laws hold case by case on `Nat.le_total`.

## Sharpness

- Constant maps preserve both laws but are not injective.
- Successor preserves both laws but `0` is unattained (not surjective).
- Square preserves both laws (finite witness) but is not additive.
- Swapping `0` and `1` breaks monotonicity and both laws already at
  the pair `(0, 1)`: the characterisation is not vacuous once the
  domain has two distinct points.

## Vacuity boundary

On an empty domain there are no pairs to check, and on a singleton
domain every pair is diagonal, so every function passes all three
properties vacuously. The C witness
(`max_min_monotone_witness_theorem32.c`) counts those cases
separately (`vacuous=4`: one empty function, three singleton tables)
and never merges them into the real pass counts. Exhaustive tables:
size 3 (27 tables, exactly 10 monotone) and size 4 (256 tables,
exactly 35 monotone), with mono iff pres-max iff pres-min on every
table.

Classical prior art. Condition 8: no novelty claim, no AGI claim.
Core Lean only (no Mathlib, no sorry); C11 witness wired into
`run.sh`, Lean file wired into CI.
