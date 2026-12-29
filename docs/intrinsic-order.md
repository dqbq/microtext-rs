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

**Definition.** `ord_int^a(F) = max({|S| : S≠∅, f_S ≢ 0} ∪ {0})`.
Zero function and nonzero constants have order 0; every nonconstant
function of a single coordinate has order 1. Basepoint dependence: interaction support
`supp_int^a(F) = {S ≠ ∅ : f_S ≢ 0}` (constant component excluded;
full component support would add `∅` when `F(a)≠0`) does depend on
`a` (e.g. `F(x,y)=xy`: `{{1,2}}` at `(0,0)`, but
`{{1},{2},{1,2}}` at `(1,1)`, full support there also containing
`∅` since `f_∅=1`). Support changes; maximum order does not. The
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
Assume `F ∈ L^2(μ)`, `μ` product probability measure (ANOVA is not
defined for arbitrary `F`; anchored decomposition needs no such
assumption). Theorem form (Option B): if `F` has an `L^2(μ)`-valid
decomposition into summands each depending on at most `k`
coordinates, then `ord_ANOVA^μ(F) ≤ k`. Sufficient condition
(Option A): anchored components measurable and in `L^2(μ)` with
`ord_int ≤ k` — pointwise anchored decomposition alone does not
guarantee measurable/square-integrable fixed-coordinate sections. `F` as `L^2` element is an a.e. equivalence class,
not a pointwise function. Converse fails pointwise: `F = 1{x1=x2}` on
`[0,1]^2` with Lebesgue product measure has all ANOVA components 0
a.e. (`ord_ANOVA=0`) but mixed differences are nonzero
(`ord_int=2`). ANOVA order is measure-dependent and invariant under changes of
representative on null sets (it depends on the `L^2(μ)` equivalence
class). Pointwise intrinsic order, in contrast, may change under
such modifications: `F=0` and `G=1{x=y}` share an equivalence class
and ANOVA order 0, but intrinsic orders 0 and 2. On finite domains with full-support
measure, a.e. = everywhere and the orders coincide in maximum
(components differ: anchored vs orthogonal).

## 4. Discrete byte domain

Alphabet size 256, window `n`, basepoint e.g. zero byte: anchored
decomposition exact and finite. Evaluating a single mixed-difference
component `Δ_S^a F(x_S)` requires `2^|S|` summands, at most `2^n`.
Naively evaluating all anchored components at a fixed input requires
`Σ_S 2^|S| = 3^n` function evaluations, before shared-evaluation or
transform methods. (Evaluating `F` itself needs one call.) Determining whether each
interaction component is identically zero over the full byte domain
may require examining up to `Σ_S 256^|S| = 257^n` input-subset
component-input pairs by exhaustive enumeration. Naively evaluating
every finite difference by its defining sum costs up to
`Σ_S 256^|S| 2^|S| = 513^n` arithmetic operations. Neither `257^n`
nor `513^n` is an optimal complexity result; shared evaluations may
do better. Mathematical definition and efficient computation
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
not minimum order = infinity). Two admissibility models must be
distinguished. **HOS-A:** structures contain `i`, maps may ignore
`x_i` — copy-neighbour `F_i = x_j` (`j≠i`) is representable at
structural order 2 via `S=(j,i)`, `Φ_S(x_j,x_i)=x_j`, `α=1`:
intrinsic order 1, representation order 2, a gap example, not
impossibility. **HOS-B1:** each interaction map genuinely (essentially) depends on
coordinate `i`. **HOS-B2:** each map anchored at `i`:
`Φ_S(X_S)=0` whenever `x_i = a_i`. B1 ≠ B2: a nonconstant map
depending on `x_i` may satisfy B1 without B2. The zero map
satisfies B2 but not B1; a nonzero constant map satisfies neither. Copy-neighbour may fail under
B2 (all maps vanish at `x_i=a_i`, hence so does any weighted sum;
copy-neighbour not B2-representable whenever `X_j` contains a nonzero value, since its whole slice at `x_i=a_i` is not identically zero — the condition is the entire slice, not merely basepoint value `a_j`). B1 does **not** forbid
copy-neighbour with multiple terms: cancellation
`½(x_j+g(x_i)) + ½(x_j-g(x_i)) = x_j` with both maps genuinely
depending on `x_i`. Single-term B1 may fail; multi-term B1 succeeds. Constant term:
`F_i = c` is HOS-representable by a constant map; `E[F]=0` is only
the canonical ANOVA formulation's restriction (mean component
excluded), not a general HOS admissibility condition. Convex
sharing constraints (A6 boundary theorem, classes F1-F4) also move
minimum order. The gap between intrinsic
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
ord_causal^a(F_i) = max({|S| : S≠∅, S ⊆ {1..i}, Δ_S^a F_i ≢ 0} ∪ {0}).
```

This is intrinsic order restricted to causal history. Whether it is
a genuinely new mathematical object beyond ordinary function
interaction order — or acquires extra structure from output position,
history length, and admissible perturbation structure — is an open
question, not claimed. Next: relation between `ord_causal` and
minimum admissible representation order under HOS admissibility
(structures containing `i`, convex sharing, padding classes F1-F4).

## 8. Minimum admissible representation order (setup)

For representation class `R` with `R_r` = representations whose terms
each depend on at most `r` coordinates: `F ∈ R_r` implies
`ord_causal(F) ≤ r`, hence `ord_causal(F) ≤ r_min^R(F)` when an
admissible representation exists, with separate
`status_R(F) ∈ {representable, not representable}`. Classes to
formalize separately: HOS-A, HOS-B1, HOS-B2, convex shared-map F1-F4,
unrestricted anchored decomposition (baseline). For each: existence,
minimum structural order, gap vs intrinsic order, equality
conditions, boundary/normalization effects. Central question:
**when does intrinsic interaction order equal minimum causal
representation order, and what is the algebraic cause of the gap
when not?** Research question, not yet a theorem.

## 9. Structural vs dependence order; HOS-A theorem

Two quantities: structural order `r_struct(S) = |S|` and dependence
order `r_dep(Φ_S) = |EssVar(Φ_S)|`. They need not agree
(`S=(j,i)`, `Φ_S=x_j`: structural 2, dependence 1). Minimum
structural and minimum dependence order are analyzed separately.

**Theorem (HOS-A minimum structural order).** Assumptions: output
position `i`, structures contain `i`, arbitrary interaction maps,
nonnegative convex weights summing to 1, no shared-map restriction.
Then every causal `F_i` is representable, and

```
r_min^struct(F_i) = 1                          if F_i = 0 or nonzero constant
                                               (normalized HOS-A needs an
                                               active {i} structure; no
                                               null-representation convention),
                  = max_{T ∈ supp_int(F_i)} |T ∪ {i}|   otherwise.
```

Proof. Convex weights are no restriction: scale maps by inverse
weights (drop zero-weight terms). Construction: anchored components
`f_T`; embed each into structure `T ∪ {i}` with map ignoring `x_i`
when `i ∉ T`; constant component into `{i}`. Lower bound: if
`f_T ≢ 0`, some representation term must essentially depend on every
variable in `T` (else `Δ_T` of the sum vanishes), and its structure
contains `i`, so structural order `≥ |T ∪ {i}|`. ∎

**Gap characterization.** `r_min^struct - ord_causal ∈ {0, 1}`:
gap 0 iff some maximum-order interaction component contains `i`;
gap 1 iff every maximum-order component excludes `i` (copy-neighbour:
ord 1, structural 2), and for zero/nonzero-constant functions
(ord 0, structural 1). Maximum-order support membership is
basepoint-independent even though lower-order support changes.
Scope: arbitrary maps, no sharing, no norm bound, no dependence or
anchoring requirement, no structure budget — baseline theorem, not
an F1-F4/B1/B2 result. Equality question answered exactly for HOS-A. Next classes
HOS-B1/B2 and F1-F4 will move both existence and gap.

## 10. HOS-B2 minimum structural order theorem

HOS-B2: structures contain `i`, every map anchored at `i`
(`Φ_S = 0` when `x_i = a_i`), arbitrary otherwise, convex weights.

**Theorem.** `F_i` is HOS-B2 representable iff its basepoint slice
vanishes: `F_i(x_1,...,x_{i-1}, a_i) = 0` for all history. When
representable and nonzero, `r_min^struct = ord_causal(F_i)` (gap 0);
zero function has structural order 1 (active `{i}` zero map), gap 1.

Proof. Necessity: every term vanishes at `x_i=a_i`, hence so does any
weighted sum. Sufficiency: slice vanishing plus anchored uniqueness
forces `f_T = 0` for all `T ∌ i` (their sum is the slice) and
`f_∅ = F_i(a) = 0`; remaining components `f_T`, `i ∈ T`, are
themselves anchored at `i`, giving a B2 representation at structural
order `max|T| = ord_causal`. Lower bound is the general
`ord_causal ≤ r_min` argument. ∎

Contrast HOS-A: B2 trades universal representability for exact
order equality on its representable class. Copy-neighbour and
nonzero constants are not representable (slice nonzero).

**Anchor dependence.** HOS-B2 representability depends on the anchor
`a_i`: condition is slice vanishing at that anchor (e.g.
`F_i = x_i - c` representable iff `a_i = c`). Causal order's value is
basepoint-independent; B2 class membership need not be; equality of
orders holds conditionally on representability at the specified
anchor. Assumptions: finite structures, arbitrary maps, no sharing,
no norm bound, free convex weights, anchor fixed throughout.

## 11. HOS-B1 minimum structural order theorem

HOS-B1: structures contain `i`, every map essentially depends on
`x_i`, meaning some fixed other coordinates and `u≠v` in `X_i` give
different map values. Assumptions: `|X_i| ≥ 2` (else no map can depend on `x_i` and
no admissible representation exists at all), representation terms may
repeat a structure with different maps, arbitrary maps, convex
weights, no sharing/norm bound.

**Theorem.** Under these assumptions every causal `F_i` is HOS-B1
representable and `r_min^struct` equals the HOS-A formula:
1 for zero/nonzero-constant, else `max_{T∈supp_int} |T ∪ {i}|`.
Gap vs `ord_causal` is again in `{0,1}` with HOS-A's characterization.

Proof. Lower bound: B1 terms are HOS-A terms. Construction: `M = |P([i])| = 2^i` anchored components (zero
components included in the count), structures `S_T = T∪{i}`,
pairs `Φ_T^± = M·f_T ± λh(x_i)` with weights `1/(2M)` each, `h`
nonconstant (exists since `|X_i|≥2`). A fixed `h` does not suffice:
if `i∈T`, `f_T` may already contain `h(x_i)` and one side can lose
`x_i`-dependence. Choose scalar `λ≠0` outside a finite exceptional
set: for fixed `T` and sign, independence of `M·f_T ± λh` from `x_i`
forces at most one exceptional `λ` (compare values at `u,v` with
`h(u)≠h(v)`); finitely many components give finitely many
exceptions. Then every map essentially depends on `x_i`, weights
positive summing to 1, output exactly `F_i`. Constants/zero: pair
`c±λh` on `{i}`. ∎

Caveats: without repeated structures the construction can fail
(`i=1`, only structure `{1}`, constant `F` impossible in B1).
Cancellation is exactly why anchored-component arguments do not
directly characterize B1; essential dependence is a per-term
property, not preserved under summation.

## 12. Phase 1 baseline (frozen)

HOS-A: universal representability, possible order gap.
HOS-B1: universal representability (cancellation), same order
formula as A. HOS-B2: restricted representability, zero gap for
nonzero outputs. This document is the corrected Phase 1 baseline.
Next: F1-F4 shared-map/normalization theorems (cancellation may not
transfer), then literature audit against classical decomposition and
constrained representation theory. No novelty claimed.
