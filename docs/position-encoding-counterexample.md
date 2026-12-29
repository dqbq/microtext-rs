# Position-encoding escape from F4 rigidity (theorem-06)

Status: formal counterexample to the **unamended** class-R statement
(theorem-05 #114). It does not refute F4 inside class R; it shows one
hypothesis the statement must carry explicitly. No novelty claim:
position markers are prior art in general; the point here is only
which hypothesis closes the escape.

## Class R as stated

Fixed `q_δ ≥ 0`, shared single-offset maps `B_δ`, one normalised sum

```
y_i = Σ_{δ∈D_i} (q_δ / Q_i) · B_δ(x_{i-δ}),   Q_i = Σ_{η∈D_i} q_η,
```

exact at every prefix `i`, target additive `Σ_δ A_δ(x_{i-δ})`.
Claimed characterisation: representable iff at most one
essentially-dependent offset, `|P| ≤ 1` (docs/f1-f4.md, F4).

The rigidity step: anchored difference at offset `δ` gives
`(q_δ/Q_i)·[B_δ(x) − B_δ(a)] = A_δ(x) − A_δ(a)`, left side
independent of `i` only because `B_δ` sees the token value alone.
If the token also encodes its position, `B_δ` can rescale by `Q_i`
and the step collapses.

## Counterexample (two active offsets, exact everywhere)

Enrich each token with its position: input at position `j` is
`(v_j, j)`. Take offsets `δ ∈ {0, 1}`, `q_0 = q_1 = 1`, target

```
y_0 = v_0,        y_i = v_i + v_{i-1}  (i ≥ 1),
```

two essentially-dependent offsets, `|P| = 2`. Prefix weights:
`Q_0 = 1`, `Q_i = 2` for `i ≥ 1`. Define shared maps that read the
position marker (source position `j`, so output position is
`i = j + δ`, known to `B_δ`):

```
B_0(v, j) = v   if j = 0,   2v if j ≥ 1     (= Q_j / q_0 · v)
B_1(v, j) = 2v                              (= Q_{j+1} / q_1 · v)
```

Check: `y_0 = (1/1)·B_0(v_0,0) = v_0`. For `i ≥ 1`:
`y_i = (1/2)·B_0(v_i,i) + (1/2)·B_1(v_{i-1},i−1)
     = (1/2)(2v_i) + (1/2)(2v_{i-1}) = v_i + v_{i-1}`. Exact.

General form: `B_δ(v, j) = (Q_{j+δ}/q_δ)·A_δ(v)` represents any
finite additive target with any number of active offsets, as long as
the marker reveals `j` (equivalently `Q_{j+δ}`; a marker revealing
only `Q_{j+δ}` suffices).

Machine-checked scalar instance: `lean/PositionEncoding.lean`
(core Lean, no Mathlib), wired into CI.

## Required statement amendment

Class R must state **position-blind domain**: `B_δ` is a function of
the token value only — same value at different positions gives the
same `B_δ` output; no position, prefix-length, or `Q_i` access,
directly or encoded in the token. With that hypothesis the anchored
difference argument stands; without it, `|P| ≤ 1` is false as shown.

Companion hypotheses already identified: active means `q_δ > 0` and
essentially-dependent (lean-05 #148); interaction maps `B_S` are a
separate class (theorem-05 gap-1, theorem-06 escape-2, still open).

## Falsification / scope

This kills only statements omitting position-blindness. It says
nothing about interaction-map cancellation, and nothing about
whether position-blindness is the right modelling choice — that is a
design decision for the operator, recorded here so it is made
explicitly, not by accident.
