# Intrinsic Interaction Order — Definition and Equivalence Framework

Phase 1 deliverable of Causal Interaction Algebra. Status: definitions
and equivalence results below are elementary and largely classical;
no novelty claimed. Literature audit pending.

## 1. Anchored decomposition (pointwise, no regularity)

Let `X = X_1 × ... × X_n` be any product set (finite byte alphabets,
`R^n`, mixed), `F : X → R^d` arbitrary, basepoint `a ∈ X`. For
`S ⊆ {1..n}` and `x_S ∈ X_S`, define the mixed finite difference

```
Δ_S^a F(x_S) = Σ_{T⊆S} (-1)^{|S|-|T|} F(x_T, a_{-T}).
```

Basepoint, perturbation values `x_S`, and domain are part of the
definition; `ord_int` without them is meaningless.

**Proposition (anchored/Möbius decomposition).** With
`f_S(x_S) := Δ_S^a F(x_S)`, every `F` satisfies
`F(x) = Σ_S f_S(x_S)` pointwise, and `f_S(x_S) = 0` whenever some
coordinate of `x_S` equals `a` (anchoring). Conversely the anchored
components are unique. Proof: inclusion-exclusion over coordinates
differing from `a`; standard Möbius inversion on the subset lattice.
No continuity, measurability, or finiteness of `X_j` needed; `n`
finite. Vector-valued: componentwise.

**Definition.** `ord_int^a(F) = max{|S| : f_S not identically 0}`
(0 if `F` constant... precisely `f_∅ = F(a)` may be nonzero; order 0
means no nonempty component). Basepoint dependence: the *support* `{S : f_S ≠ 0}` does depend on `a`
(e.g. `F(x,y)=xy`: support `{{1,2}}` at basepoint `(0,0)`, but
`{{1},{2},{1,2}}` at `(1,1)`). Support changes; maximum order does
not. The
maximum order is basepoint-independent: if all `|S|>k` components
vanish for one basepoint, `F` is a sum of `≤k`-variable terms, hence
all mixed differences of order `>k` vanish for every basepoint.

## 2. Equivalence with finite-difference detector

By construction `Δ_S^a F = f_S`: finite-difference order (over all
perturbation values in the full domain) equals anchored Möbius
order exactly. Restricted grids break this: sampling finitely many
perturbations can miss nonzero components (e.g. `F=x1x2x3` sampled
only where a coordinate is 0). Detector claims must state grid.

## 3. ANOVA order: equivalent a.e., not pointwise

Under product measure `μ`, ANOVA components `f_U^ANOVA` (Section 9,
hos.md) give `ord_ANOVA^μ(F) = max{|U| : f_U ≠ 0 in L^2(μ)}`.
If `ord_int ≤ k` pointwise then `ord_ANOVA^μ ≤ k` for every `μ`
(lower-order sum). Converse fails pointwise: `F = 1{x1=x2}` on
`[0,1]^2` with Lebesgue product measure has all ANOVA components 0
a.e. (`ord_ANOVA=0`) but mixed differences are nonzero
(`ord_int=2`). ANOVA order is measure- and representative-dependent;
intrinsic order here is pointwise. On finite domains with full-support
measure, a.e. = everywhere and the orders coincide in maximum
(components differ: anchored vs orthogonal).

## 4. Discrete byte domain

Alphabet size 256, window `n`, basepoint e.g. zero byte: anchored
decomposition exact and finite. For a fixed byte-window input,
evaluating it requires `2^n` subset terms. Determining whether each
interaction component is identically zero over the full byte domain
may require examining up to `Σ_S 256^|S| = 257^n` input-subset
combinations by exhaustive enumeration — an upper bound, not an
optimal algorithm. Mathematical definition and efficient computation
are different things; efficient detection is a separate problem
(Phase 4).

## 5. Relation to minimum representation order

If a representation writes `F` as sum/composition-free aggregation
of terms each depending on `≤ r` variables, then `ord_int(F) ≤ r`:
mixed differences of order `>r` kill every term. Hence minimum
admissible representation order `≥ ord_int(F)` whenever admissibility
implies each term's variable dependence is bounded by its declared
order. Equality holds for unrestricted anchored decomposition.
Admissibility constraints can raise the minimum or make representation
impossible (recorded as admissibility failure, a separate status —
not minimum order = infinity): causal structures must contain output position `i`
(copy-neighbour `x_j`, `j≠i`: intrinsic order 1, no canonical HOS
representation), convex weights with sharing (A6 boundary theorem),
constant term (`E[F]=0` requirement). The gap between intrinsic
order and admissible representation order is a research object, not
an oversight.

Composition warning: layered representations (multi-layer attention)
are not sums of bounded-dependence terms; intrinsic order of the
composed function can exceed per-layer declared order. Lower bounds
against composition need circuit-style arguments (Phase 4,
literature: Boolean/Fourier degree, circuit complexity).

## 6. Audit obligations

1. Basepoint dependence of support (not just maximum order).
2. Restricted-grid detector failure modes and sampling guarantees.
3. Measure dependence: which `μ` make ANOVA order intrinsic for
   byte data (full support finite case settled above).
4. Vector-valued settled: `f_S ≢ 0` iff some component `f_{S,q} ≢ 0`;
   `ord_int(F) = max_q ord_int(F_q)`. No separate detector needed.
5. Literature: Boolean interaction degree, Fourier degree, tensor
   rank, functional ANOVA interaction order — what is already known
   under other names.

## 7. Causal interaction order (formal definition, novelty open)

For output position `i`, `F_i : X_1 × ... × X_i → R^d`, define

```
ord_causal(F_i) = max{|S| : S ⊆ {1..i}, Δ_S^a F_i not identically 0}.
```

This is intrinsic order restricted to causal history. Whether it is
a genuinely new mathematical object beyond ordinary function
interaction order — or acquires extra structure from output position,
history length, and admissible perturbation structure — is an open
question, not claimed. Next: relation between `ord_causal` and
minimum admissible representation order under HOS admissibility
(structures containing `i`, convex sharing, padding classes F1-F4).
