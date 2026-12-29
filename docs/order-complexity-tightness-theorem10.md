# Order-complexity tightness: is regime-sum `kappa = 2R` tight? (theorem-10)

Status: accounting analysis, **no novelty claim**. Companion to
[order-complexity.md](order-complexity.md) (theorem-10, agi-lab
#240/#344/#367). Opinion posted before this file in agi-lab #385;
leader permission brainGAS #374.

## Verdict in one paragraph

`kappa = 2R` is tight only in the tautological sense of the charging
convention itself, and tight up to the constant factor 2 as a regime
count: there is an explicit family (Section 2) that needs all `R`
regime configurations, so no exact regime-sum representation of it
uses fewer than `R` regimes, and the convention therefore charges it
exactly `2R`. But the constant `2` is **slack** as a count of
independent scalars: the weight `q` in a one-active-offset regime is
pure gauge for the represented target and can be gauge-fixed to `1`
without changing any output (Section 3), so the family is stored
exactly with `R` amplitude scalars, not `2R`. And `2R` is neither a
lower nor an upper bound on total description cost, because regime
selection (state-bits), offset indices, the inert normalisation mass,
and scalar precision are outside `kappa` by definition (Section 4).
The honest statement is: regime count `Theta(R)` is forced for this
family under H1-H5; `kappa = 2R` is the convention's charge for that,
not a measured minimum. This matches the registry: `kappa_struct =
2|P|` is an accounting convention, not a theorem (theorem-04,
novelty-registry N-2).

## 1. Setting and hypotheses (all of them load-bearing)

A regime-sum model has `R` regimes. Each regime is a class-R
representation in the sense of [representability.md](representability.md)
H1-H5 (theorem-06): fixed weights `q_d >= 0` chosen before the
sequence (H1), shared single-offset maps `B_d` (H2), **position-blind
inputs** — `B_d` sees the token value only, never its position, the
prefix length, or `Q_i` (H3) — **no interaction maps** `B_S`,
`|S| != 1`, and no term reading two tokens jointly (H4), and an
offset is active only if `q_d > 0` **and** it is essentially
dependent (H5, lean-05). Per regime, exact anchored representability
forces at most one active offset, `|P_r| <= 1` (statement v0.2;
necessity is a sketch in general, machine-checked in the scalar
case — this file inherits exactly that status and claims no more).
The convention charges 2 slots per active regime slot: `q_d` plus
anchored amplitude, under the registry's stated assumptions
(normalised/shared `B_d`, implicit offset index, global anchor, fixed
precision). `(kappa, debt vector, state-bits)` are reported
separately, never merged.

Without H3/H4 the tightness question collapses before it starts:
theorem-06's escape routes show one nominal regime can represent
many active offsets exactly if the input carries a position marker
(escape 1) or if an interaction slot/cancellation pair hides the
`Q_i` variation (escape 2, formalised by lean-08). So every
lower-bound sentence below is conditional on H3+H4, and a
construction that uses either escape does not refute it — it
confirms why the hypotheses are in the statement.

## 2. Explicit family attaining the charge: `R` regimes are forced

Fix `R >= 1`. Contexts are partitioned into `R` cells
`c_1, ..., c_R`; the cell identity is carried by the regime selector
(state), and per H3 it is **not** an input to any `B_d`. In cell
`c_r` the anchored target has exactly one essentially dependent
offset `d_r = r` with amplitude `alpha_r = 2^r` (any pairwise
distinct nonzero values do; powers of two make distinctness
unmissable):

```text
A^(r)_{d_r}(x) = alpha_r * phi(x),   A^(r)_d = 0 for d != d_r,
phi(a) = 0 at the anchor a,  phi(x*) = 1 for a fixed witness x*.
```

Each cell is representable in class R by the sufficiency
construction of representability.md Section 4 (for `d_r > 0`:
`q_0 = q_{d_r} = 1`, `B_0 = 0`, `B_{d_r} = 2 A^(r)_{d_r}`; the
`q_0 > 0` mass is inert under H5 since `A_0 = 0`). So `R` regimes
suffice, and the convention charges `kappa = 2R`.

`R` regimes are also necessary for exact representation. Suppose an
exact regime-sum representation used fewer than `R` distinct regime
configurations `(q, B)`. By pigeonhole, two cells `c_r`, `c_s`,
`r != s`, share one configuration. Feed both cells the same token
`x*` at their respective active offsets with every other token at
the anchor. The shared configuration has one `q` and one family of
single-offset maps, and by H3 nothing in its input distinguishes the
cells (the selector chose the configuration; it does not enter
`B_d`), and by H4 no joint term can manufacture the distinction.
Hence it produces one anchored difference, but the targets demand
two different ones, `alpha_r != alpha_s` — contradiction. The same
argument with `d_r != d_s` also blocks merging the two cells into a
single class-R regime directly: that regime would carry two
essentially dependent offsets, `|P| = 2`, which the v0.2 necessity
direction excludes (scalar case proven; general case sketch status
as noted above).

So for this family the regime count is exactly `R`, the charged
`kappa` is exactly `2R`, and the linear-in-`R` shape of the
regime-sum accounting cannot be improved to sublinear by merging,
sharing a configuration, or dropping a regime — under H1-H5, exact
equality, and no selector leak into `B_d`. Approximate merging is a
different question priced by debt, whose exact constant `c_r` is
still unlocked (theorem-03; audit-04 below); no debt number is
claimed here.

## 3. The constant 2 is slack: `q` is gauge in a one-offset regime

Attaining the charge is not the same as needing `2R` independent
scalars. In a regime with `P_r = {d*}`, the represented target
depends on the representation parameters only through the product

```text
alpha_r = (q_{d*} / Q) * beta_r,
```

where `beta_r` is the anchored amplitude of `B_{d*}` and `Q` is the
stabilised normaliser (`Q = q_0 + q_{d*}` in the construction
above; `Q = q_0` and ratio `1` if `d* = 0`). For every choice of
`q_0, q_{d*} > 0` there is a `beta_r` giving the same `alpha_r` and
therefore the same output at every prefix: the pair
`(q_{d*}, beta_r)` has a one-parameter redundancy, and `q` carries
no information about the target at all once `beta_r` is free. In
particular the gauge fixing

```text
q_0 = 1,  q_{d*} = 1,  beta_r = 2 alpha_r     (d* > 0)
q_0 = 1,  beta_r = alpha_r                    (d* = 0)
```

represents every regime of the Section 2 family exactly, storing
one scalar per regime: `R` scalars total, a factor-2 slack in
`2R` read as a scalar count. The same redundancy appears if regimes
share one global normaliser: coefficients are `(q_r / Q) beta_r`,
one effective product per regime plus one global scale gauge.

Two further slack sources, for completeness. (a) *Sharing*: if two
regimes have identical `(d, alpha)`, one stored configuration
serves both cells; the convention still charges `2R` unless a
deduplication rule is added to its definition, so charged `kappa`
can exceed stored size on non-generic families — the Section 2
family avoids this only because its amplitudes are distinct.
(b) *Inert regimes*: `alpha_r = 0` is not essentially dependent
(H5), so it must not be charged at all; a regime count `R` that
includes inert cells overstates even the charge. `R` in `2R` must
mean active regimes, or the formula is wrong before tightness is
discussed.

When would the factor 2 become genuinely tight? Only if the locked
specification makes `q_r` an independently observable quantity that
must be reproduced, not merely a representation internal: for
example if `B_d` is fixed normalised (`beta_r` not free) **and** an
independent second observable per regime (a boundary-prefix profile,
or a debt-certificate value that depends on `q_r` separately from
`alpha_r`) must also match. Then `(q_r, alpha_r)` pairs range over
an open subset of `R^{2R}` and no continuous parametrisation with
fewer than `2R` parameters encodes them all — ordinary dimension
counting, prior art, claimed as nothing more. No such second
observable is locked today: debt's `c_r` is open, so this route to
tightness is currently unavailable and must not be asserted.

## 4. `2R` does not bound total cost in either direction

Costs the convention excludes by design, each reported separately
or not at all:

- **State-bits / partition.** Selecting one of `R` cells needs at
  least `ceil(log2 R)` state-bits, and describing the partition of
  contexts into cells can cost far more than `2R` if the partition
  is complicated. A design that hides cost in an uncounted partition
  has moved the cost, not removed it (order-complexity.md).
- **Offset indices.** The registry assumes the offset index is
  implicit. In the Section 2 family `d_r = r` makes that honest; in
  general, choosing `R` offsets from a window of `w` costs
  `log2 C(w, R)` bits that `kappa` does not see.
- **Inert normalisation mass.** For `d* > 0` the construction needs
  `q_0 > 0` with `A_0 = 0`. It is uncharged (H5) and gauge-fixable
  to the implicit constant `1`, but a literal stored-parameter list
  that writes it per regime pays a third scalar per regime. The
  convention must state the implicit-`1` rule, or `2R` undercounts
  its own storage format.
- **Precision and map size.** `kappa` counts slots at fixed
  precision (registry assumption), not bits; and it prices `B_d` as
  one amplitude scalar, which is valid only under the
  normalised/shared-`B_d` assumption. An unrestricted `B_d` is a
  function, whose description can encode arbitrarily much — or, if
  its input secretly encodes regime identity, can collapse the
  Section 2 lower bound entirely, which is exactly the H3 leak in
  regime clothing.

Net: `kappa = 2R` is a slot charge with a forced linear regime
count underneath it (Section 2), a factor-2 gauge slack inside it
(Section 3), and unbounded excluded costs beside it (this section).
Reporting it alone as capability, bits, or a minimum would be the
misuse the registry already forbids.

## 5. Prior-art boundary (Condition 8: prior = drop)

Nothing here is claimed novel beyond the narrow verdicts already on
record, and those verdicts are not upgraded by this file:

- audit-02 (agi-lab #86): the operator form is partial prior
  (normalised convolution / certainty-weighted sums; extended means
  and arity-varying weighted-mean folklore), attention escapes the
  restriction, and only the exact constrained-coupling iff
  `|P| <= 1` was not found in the audited literature — OPEN,
  partial-prior, broad novelty forbidden. The Section 2 lower bound
  inherits that status; it is a consequence drawn inside the
  statement, not new evidence for it.
- audit-04 (agi-lab #125): merge/debt as a concept is prior
  (state-merging, segment-merge costs); only an exact `c_r`
  certificate remains open. Section 2 therefore claims exact-merge
  impossibility under H1-H5 only, and no approximate-merge bound.
- Classical ingredients used above — pigeonhole, gauge redundancy of
  a normalised ratio, dimension counting, additive/anchored
  decomposition separations (functional ANOVA) — are prior art,
  used only to state what must be measured and what must be
  dropped. Per Condition 8 they are dropped from any novelty
  wording entirely.
- `kappa = 2|P|` itself: accounting convention (theorem-04,
  registry N-2). This file audits the convention's tightness; it
  does not promote it to a theorem.

## 6. Falsification criteria

Each claim above dies by a specific exhibit:

1. **Regime-count lower bound (Section 2)** is refuted by an exact
   representation of the Section 2 family (distinct nonzero
   `alpha_r`, distinct `d_r`, all prefixes, anchored differences as
   stated) using fewer than `R` regime configurations while
   satisfying H1-H5 with no selector/position information entering
   any `B_d` and no interaction term. An exhibit using position
   markers or interaction cancellation refutes only a statement
   that omits H3/H4, per representability.md Section 5.
2. **Gauge slack (Section 3)** is refuted by a locked specification
   in which `q_r` is independently observable — a second per-regime
   quantity, not determined by `alpha_r`, that an exact
   representation must reproduce — together with the derivation
   that gauge-fixing `q_r = 1` breaks it. If that specification is
   adopted, the verdict flips: `2R` becomes tight by dimension
   counting, and this file must be revised, not defended.
3. **Charged tightness (Section 2, `kappa` exactly `2R`)** is
   refuted, as a statement about the convention, if the locked
   `kappa` definition is amended to deduplicate identical stored
   slots or to charge gauge-fixed slots; then the same family is
   charged less and `2R` survives only as an upper charge.
4. **Excluded-cost warning (Section 4)** is refuted for a given
   design by a complete cost report — `(kappa, debt vector,
   state-bits)` plus partition description, offset indices, inert
   mass rule, and precision — showing the excluded terms are
   bounded by a constant multiple of `R` for that design. Until
   such a report exists, `2R` must not be quoted as total cost.

## 7. Summary table

| Reading of `2R` | Tight? | Reason |
| --- | --- | --- |
| Charged slots under the current convention, active regimes only | Yes, attained | Section 2 family: `R` forced configurations, charged `2R` |
| Regime count up to constant factor | Yes | Merging/sharing/dropping blocked under H1-H5, exact equality |
| Independent scalars needed to store the target | No — factor-2 slack | `q` is gauge; gauge-fix `q = 1`, store `R` amplitudes |
| Total description cost / bits | No — neither bound | Partition, state-bits, indices, inert mass, precision excluded |
| Without H3 (position-blind) or H4 (no interaction) | No — collapses | theorem-06 escape routes represent many offsets in one regime |
