# Representability in class R — statement v0.2 (theorem-06)

Status: STATEMENT v0.2, not locked, **no proof claim**. The argument in
§4 is a proof-direction sketch only. It supersedes the unamended
class-R wording behind theorem-05 #114 by closing, explicitly, the two
escape routes found in counterexample hunting (#145/#146):
(1) position-encoding inputs, (2) interaction-map cancellation.
Inside class R as defined below, no counterexample was found; outside
it, both escapes are real, so neither hypothesis may stay implicit.

Relation to prior documents: this is the F4 setting of
[docs/f1-f4.md](f1-f4.md) with its hypotheses made exact, using the
anchored-difference notion of [docs/debt-bound.md](debt-bound.md) and
the position-encoding counterexample in
[docs/position-encoding-counterexample.md](position-encoding-counterexample.md).
No novelty is claimed for position markers or interaction terms in
general (prior art, stated only to mark the difference, Condition 8);
the content here is which hypotheses the iff needs, and what breaks
without each one.

## 1. Class R, exact hypotheses

Fix a finite offset set `D` of nonnegative integers with `0 ∈ D`, a
value space `X`, an output space `Y` (an abelian group, so anchored
differences make sense), and a fixed anchor `a ∈ X`.

**Target.** An anchored additive target is a family `A_d : X → Y`,
`d ∈ D`, with `A_d(a) = 0` for every `d`, acting on a sequence
`x = (x_0, x_1, …)` at position `i` by

```text
T_i(x) = Σ_{d ∈ D, d ≤ i} A_d(x_{i-d}).
```

The anchoring `A_d(a) = 0` is a hypothesis of v0.2, not a WLOG step:
subtracting constants from the `A_d` changes `T_i` by an
`i`-dependent amount, so unanchored targets are a separate case
(§6), not silently absorbed here.

**Representation.** `T` is representable in class R if there exist
weights `q_d ≥ 0` (`d ∈ D`) and maps `B_d : X → Y` (`d ∈ D`) such
that, with `Q_i = Σ_{d ∈ D, d ≤ i} q_d`,

```text
Q_i > 0 for every i ≥ 0,   and
T_i(x) = Σ_{d ∈ D, d ≤ i} (q_d / Q_i) · B_d(x_{i-d})
         for every length, every position i, and every sequence x.
```

(H1) **Fixed `q_d`, quantifier order.** `q` and `B` are chosen once,
after the target `A` but before the sequence, its length, and the
position: `∃ q ∃ B ∀ n ∀ i ∀ x`. In particular `q_d` does not depend
on `i`, `n`, or `x`; a per-instance or per-position weight is a
different class. Since `Q_0 = q_0`, the condition `Q_i > 0` forces
`q_0 > 0`.

(H2) **Shared single-offset maps.** Each `B_d` is one map, the same at
every position and every length, applied only to the single token
`x_{i-d}`. The sum above is the whole representation: no extra
correction terms, no per-position variants `B_{d,i}`, no
length-dependent variants.

(H3) **Position-blind inputs (closes escape route 1).** The token fed
to `B_d` is the value `x_{i-d} ∈ X` and nothing else. `B_d` has no
access — direct or encoded — to the source position `i-d`, the output
position `i`, the prefix length, or `Q_i`. Formally: the encoding of
a value into `X` is position-independent (the same value at two
positions is the same element of `X`), and `B_d` is a function on `X`
alone, so equal values give equal `B_d` outputs wherever they occur.
No coordinate channel, no order-statistic features, no
position-dependent preprocessing of the input.

(H4) **Interaction maps excluded (closes escape route 2).** There are
no maps `B_S` for `|S| ≠ 1`, and no term in the representation reads
two or more tokens jointly. In particular there is no interaction
term available to cancel the `1/Q_i` variation of a single-offset
term, and no pair of terms whose cancellation simulates a second
offset inside one shared `B_d`. A representation using any such term
is outside class R, however it is written.

(H5) **Active offset.** Offset `d` is *essentially dependent* (in the
target) if `A_d(x) ≠ A_d(a) = 0` for some `x ∈ X`; write
`P = {d ∈ D : A_d essentially dependent}`. Offset `d` is *active* in
a representation if `q_d > 0` **and** `d` is essentially dependent
(lean-05's conjunction, #148). Neither half alone counts: `q_d > 0`
with `A_d ≡ 0` is inert normalisation mass (e.g. the forced
`q_0 > 0` when `A_0 ≡ 0`), and an essentially dependent `A_d` with
`q_d = 0` contributes nothing to the sum.

## 2. Statement v0.2 (iff claim)

> An anchored additive target `T` over `D` is representable in class
> R (H1–H5) **iff** `|P| ≤ 1`: at most one essentially dependent
> offset. Moreover, in any class-R representation of `T`, every
> `d ∈ P` is active (`q_d > 0`), so `|P| ≥ 2` cannot be evaded by
> setting some `q_d = 0`.

This is a claim to prove or refute, at statement level. It is not
asserted as proved here, and no Lean formalisation of v0.2 exists yet.

## 3. Why each escape route must be closed in the statement

**Escape 1, position-encoding inputs.** Without H3 the iff is false,
not merely unproved: if the token carries its position `j`, then
`B_d(v, j) = (Q_{j+d}/q_d) · A_d(v)` represents any finite anchored
target with any number of active offsets, exactly at every prefix
(machine-checked scalar instance in
[docs/position-encoding-counterexample.md](position-encoding-counterexample.md)).
Representability then leaks in through the input, not the operator.
H3 is therefore part of the class definition, and any future variant
that wants position information must state so and restate the iff.

**Escape 2, interaction-map cancellation.** The necessity direction
isolates one offset by an anchored difference: vary only `x_{i-d}`,
hold every other token at the anchor. Under H2+H4 exactly one term of
the sum moves, so the difference equation mentions only `q_d`, `Q_i`,
and `B_d`. If an interaction term `B_S` with `d ∈ S`, `|S| ≥ 2`, were
allowed, it would move too, and its variation could cancel the
`q_d/Q_i` factor's `i`-dependence — two effective offsets hiding
inside what is nominally one shared map, making "shared single-offset
`B_d`" vacuous. H4 excludes this by construction of the class; it
does not claim interaction maps are uninteresting, only that they are
a different class needing its own statement.

## 4. Proof-direction sketch (sketch only, not a proof)

*Sufficiency (`|P| ≤ 1` ⇒ representable).* If `P = ∅`, every
`A_d ≡ 0` by anchoring; take any valid `q` (e.g. `q_0 = 1`, rest `0`)
and `B_d ≡ 0`. If `P = {0}`, take `q_0 = 1`, other `q_d = 0`,
`B_0 = A_0`. If `P = {d*}` with `d* > 0`, take `q_0 = q_{d*} = 1`,
other `q_d = 0`, `B_0 ≡ 0`, `B_{d*} = 2·A_{d*}`: for `i < d*` both
sides are `0` (anchoring), and for `i ≥ d*`, `Q_i = 2` and the sum is
`(1/2)·2·A_{d*}(x_{i-d*}) = T_i(x)`. Note this uses H5: `q_0 > 0`
with `A_0 ≡ 0` is inert, not a second active offset.

*Necessity (representable ⇒ `|P| ≤ 1`).* Suppose `d ∈ P` with witness
`x`, `A_d(x) ≠ 0`. Anchored difference at offset `d` (vary only
`x_{i-d}` between `x` and `a`, all other tokens `a`), valid for every
`i ≥ d`, gives under H2–H4

```text
(q_d / Q_i) · [B_d(x) − B_d(a)] = A_d(x) − A_d(a) = A_d(x) ≠ 0.
```

Hence `q_d > 0` (so `d` is active, H5) and `B_d(x) ≠ B_d(a)`, and
`Q_i = q_d·[B_d(x) − B_d(a)] / A_d(x)` is constant in `i` for all
`i ≥ d` — this step is exactly where H3 is used: `B_d(x)` must not
depend on where `x` sits. If `d_1 < d_2` were both in `P`, constancy
of `Q_i` for `i ≥ d_1` gives `Q_{d_2} = Q_{d_2−1}` (both indices
`≥ d_1`), i.e. `q_{d_2} = 0`, contradicting `q_{d_2} > 0`. So
`|P| ≤ 1`.

Gaps a real proof must still close: division in `Y` (the sketch
divides by `A_d(x)`; over a general abelian group this needs a
scalar/module formulation or a restriction of `Y`), the exact
algebraic structure on `Y` and on the scalars `q_d/Q_i`, and a Lean
formalisation. Until then this section is a direction, not a result.

## 5. Falsification criterion

Statement v0.2 is refuted by exhibiting any one of:

1. an anchored target with `|P| ≥ 2` together with explicit `q`, `B`
   satisfying H1–H5 and the representation equation at every prefix
   (a finite check at the boundary positions `i = d_2 − 1, d_2` for
   the two smallest offsets in `P`, plus the general identity, would
   be the form to present); or
2. an anchored target with `|P| ≤ 1` and a proof that no `q`, `B`
   satisfying H1–H5 represent it; or
3. a representation of a `|P| ≥ 2` target that satisfies H1, H2, H5
   and violates only H3 or only H4 in a way the hypotheses as worded
   fail to exclude — i.e. a wording leak, which refutes v0.2 as
   written even if a repaired v0.3 survives.

A construction that uses position information or interaction terms
openly does not refute v0.2; it confirms §3. It refutes only a
statement that omits H3/H4.

## 6. What would break it / open edges

- **Unanchored targets.** If `A_d(a) ≠ 0` for non-essentially-dependent
  `d`, constant offsets interact with `Q_i` and the sufficiency
  construction above fails as written. v0.2 does not cover this;
  extending it needs the constants carried explicitly, not normalised
  away.
- **Infinite `D`.** Finiteness is used for `Q_i` to stabilise and for
  the sufficiency weights. Infinite offset families need a uniform
  bound discussion (cf. F3 in [docs/f1-f4.md](f1-f4.md)) and are out
  of scope here.
- **Algebraic structure of `Y`.** As noted in §4, the necessity sketch
  divides. Over torsion or non-divisible `Y`, `q_d/Q_i` scaling and
  the constancy conclusion need re-examination; v0.2 may need `Y` a
  vector space over `ℚ` (or similar) stated in H1's setting.
- **Approximate representability.** v0.2 is exact-equality only. The
  debt question — how much error merging regimes forces — is
  [docs/debt-bound.md](debt-bound.md), still unlocked; nothing here
  bounds approximate error.
- **Debt-bound dependence.** If v0.2 falls, the debt statement's
  regime-merging premise must be re-examined; if v0.2 is proved, it
  still does not prove any debt bound.

## 7. Next

lean: formalise the §4 necessity step for two offsets under H1–H5
(scalar case first), or find the `Y`-structure obstruction.
theorem: unanchored-target extension, stated separately.
audit: check v0.2 wording against H3/H4 leaks (falsification form 3).
