# HOS — Higher-Order Sequence Algebra (working name)

Exploratory research concept, Chapter 1 draft. This is a working name
and a draft formalism, **not** an established discovery. Claims are
registered in [claims.md](claims.md) with proof status.

## 1. Definitions

Let a sequence be `X = (x_1, ..., x_n)`, `x_j ∈ R^d`.

**Definition 1 (higher-order structure).** For each position `i`, let
`H_i` be a family of subsets `S ⊆ {1, ..., n}` with `i ∈ S`. Each
`S ∈ H_i` is a higher-order structure at `i`; its **order** is `|S|`.
The operator is **causal** if every `S ∈ H_i` satisfies `S ⊆ {1..i}`,
and **local with window `w`** if additionally `S ⊆ {i-w+1..i}`.

**Definition 2 (HOS operator).** Given interaction maps
`Φ_S : (R^d)^{|S|} → R^d`, the HOS operator is

```
y_i = Σ_{S ∈ H_i} Φ_S(X_S)
```

where `X_S = (x_j)_{j∈S}`. The **order** of the operator is
`max |S|`. Conventional aggregation `y_i = Σ_j A_ij x_j` is the
order-2 special case in which every `Φ_{i,j}` is linear in `x_j` with
a scalar coefficient.

**Definition 3 (additive pairwise class).** A scalar function of three
variables is in the additive pairwise class if

```
g(x_1, x_2, x_3) = c + Σ_i f_i(x_i) + Σ_{i<j} f_ij(x_i, x_j)
```

where `c` is a constant and the `f_i`, `f_ij` are **arbitrary**
functions — no linearity, smoothness, or boundedness is assumed
(review question R-001). The domain must contain a grid
`{a_1, a_1+h_1} × {a_2, a_2+h_2} × {a_3, a_3+h_3}` with all
`h_k ≠ 0` (R-002); `R^3`, any bounded box with nonempty interior, and
discrete domains containing such a grid all qualify. On a domain where
some coordinate takes a single value, the statement is vacuous.

This class is a precise mathematical comparator. It is **not** the
whole of multi-layer attention, which composes pairwise operations
with nonlinearities across layers and can build higher-order
dependencies. Separation from this class is a first step, not the
final claim.

## 2. Axioms we require of a usable Φ

- **A1 Causality.** `S ⊆ {1..i}`: no future information.
- **A2 Position-aware interaction (revised, R-003).** Structures are
  ordered tuples `S = (j_1 < ... < j_r = i)` and `Φ_S` may depend on
  the relative offsets `i - j_t`. Permutation *invariance* inside `S`
  is **not** required: byte order carries meaning (anagrams, Bangla
  conjunct order, word order). The symmetry we do require is
  translation equivariance: structures with the same relative-offset
  pattern share parameters.
- **A3 Boundedness.** `‖Φ_S‖ ≤ M` on bounded inputs, with `M`
  independent of `n`.
- **A4 Lipschitz continuity on bounded domains (R-004).** `Φ_S` is
  `L`-Lipschitz in each argument on the bounded activation domain.
  For a product interaction `Φ = W(⊙_t P x_{j_t})` of order `r` with
  `‖x‖ ≤ B`, a usable bound is `L ≲ r ‖W‖ ‖P‖^r B^{r-1}`: the
  constant grows with order and domain radius. Global Lipschitz on
  all of `R^d` is false for products; boundedness of activations
  (e.g. RMSNorm) is what makes A4 achievable.
- **A5 Normalization.** Weights over `H_i` form a convex combination
  or are otherwise norm-controlled, so output scale does not grow with
  `|H_i|`.
- **A6 Identity inclusion.** Order-1 and order-2 interactions are
  included, so the operator can fall back to conventional aggregation.

## 3. First theorem

**Status: PROVISIONALLY VERIFIED — REQUIRES INDEPENDENT REVIEW.**
Mathematical validity, literature novelty, and practical significance
are three separate claims; none is upgraded without its own evidence.

### Strict separation between third-order product interactions and additive pairwise function classes

**Theorem 1.** The order-3 product interaction
`F(x_1, x_2, x_3) = x_1 x_2 x_3` (scalar case) is representable by an
order-3 HOS operator, but is **not** representable by any function in
the additive pairwise class of Definition 3, on any domain containing
a grid as in R-002.

**Proof.** Representability is immediate: take `H_3 = {{1,2,3}}` and
`Φ(x_1,x_2,x_3) = x_1 x_2 x_3`.

For non-representability, use the third mixed finite difference
`Δ_1 Δ_2 Δ_3`, where `Δ_k` is the forward difference in variable `k`
with step `h_k ≠ 0`. Every term of an additive pairwise operator misses
at least one of the three variables, so its third mixed difference is
exactly `0`; hence the whole operator's third mixed difference is `0`.
But for the product,

```
Δ_1 Δ_2 Δ_3 (x_1 x_2 x_3) = h_1 h_2 h_3 ≠ 0.
```

Contradiction. ∎

**Scope, stated honestly.** This separates explicit higher-order
interaction from *additive pairwise* computation at one step. It does
not separate HOS from multi-layer attention, which can simulate
products through composition and nonlinearity. The open question is
efficiency and guarantees under comparable resources (Claim C-003).

**Literature relation.** Interaction order in additive decompositions
is classical (functional ANOVA): Theorem 1 is the ANOVA statement that
a pure third-order interaction has no pairwise representation. We claim
no novelty for the separation itself. Any contribution must come from
the operator design, its efficiency/guarantees for sequences, and
measured advantage — not from rediscovering ANOVA.

## 3b. Review questions R-001–R-005 (answered 2026-12-29)

- **R-001** Arbitrary nonlinear pairwise functions allowed? **Yes** —
  Definition 3 places no regularity on `f_i`, `f_ij`; the finite
  difference argument needs none.
- **R-002** Domain? Any domain containing a `2×2×2` grid with nonzero
  steps; see Definition 3. Bounded and discrete domains qualify when
  the grid exists.
- **R-003** Permutation symmetry vs ordered sequence? Invariance is
  wrong for sequences; A2 revised to position-aware interaction with
  translation equivariance (parameter sharing by relative offsets).
- **R-004** Lipschitz constant? Determined by parameterization, order,
  and activation bound; see A4. Not a free constant.
- **R-005** Is HOS representation unique? **No.** Gauge freedom:
  move a term `ψ` from `Φ_S` to `Φ_T` (`Φ_S+ψ`, `Φ_T−ψ`), split one
  structure into two, or add cancelling pairs — same operator, many
  representations. Identifiability needs extra constraints
  (normalization, minimality, sparsity); without them, parameters are
  not interpretable individually.

## 3c. Axiom audit: consistency and removal counterexamples

Consistency notes: A3+A4 with product interactions are consistent only
on bounded domains (R-004). A5 convex normalization is in tension with
product scale information; unresolved, see counterexample hunt. Revised
A2 is consistent with A1 (offsets are nonnegative under causality).

| Axiom removed | Counterexample / failure |
| --- | --- |
| A1 causality | Output at `i` reads future bytes; generation becomes invalid (train/test mismatch). |
| A2 position-awareness (replaced by invariance) | Anagram inputs with same byte multiset in a window become indistinguishable at that structure; word/conjunct order lost. |
| A2 parameter sharing | Each absolute position needs own parameters; parameter count grows with `n`, no length generalization. |
| A3 boundedness | Product of order `r` grows like `B^r`; deep composition explodes. |
| A4 Lipschitz | Discontinuous `Φ` (e.g. threshold product) gives unbounded gradient sensitivity; training unstable. |
| A5 normalization | Output scale grows with `|H_i| ~ w^{k-1}`; residual stream blows up with window/order. |
| A6 identity inclusion | Pure order-≥3 operator vanishes whenever any factor is zero; cannot represent copy or simple aggregation. |

## 3d. Second theorem candidate

**Candidate Theorem 2 (general separation).** For any `k ≥ 2`, the
order-`k` product `x_1···x_k` is representable by order-`k` HOS but
not by the additive class of order `< k` (sums of terms each depending
on at most `k−1` variables). Proof generalizes Theorem 1: the `k`-th
mixed finite difference of the product is `h_1···h_k ≠ 0`, while every
lower-order term misses a variable and contributes `0`. Status:
proof sketch complete; same ANOVA caveat as Theorem 1.

**Candidate Theorem 3 (approximation, conjectured).** On a compact
domain, order-`k` HOS with polynomial `Φ` of degree `m` uniformly
approximates any continuous `k`-way interaction, with error decaying
in `m` (Stone–Weierstrass). The useful form needs a rate and a
parameter count; without those it is a restatement of known
approximation theory. Status: conjecture, needs sharpening.

## 4. Candidate lemmas

- **Lemma (complexity).** A causal local HOS operator of order `k` and
  window `w` has at most `Σ_{r=1..k} C(w-1, r-1)` structures per
  position, hence `O(n · w^{k-1})` interactions for fixed `k`, versus
  `O(n^2)` pairwise scores for full attention. Proof: counting.
  Status: proven by counting, formal write-up pending.
- **Lemma (stability, conjectured).** Under A3–A5, the HOS operator is
  Lipschitz with constant independent of `n`. Proof attempt via
  triangle inequality over the convex combination; the dependence on
  `k` and `L` must be made explicit. Status: conjecture.
- **Lemma (composition, open).** Composition of two order-`k` HOS
  operators is an order-`k^2` HOS operator (before nonlinearity), with
  structure family given by unions. Status: open; nonlinearity and
  normalization may break the clean statement.

## 5. Counterexample hunt (required before implementation)

- Can a 2-layer attention network with small width simulate the
  order-3 product as cheaply as HOS? If yes at equal budget, the
  efficiency claim dies and must be recorded as a negative result.
- Does position-aware A2 (relative offsets) suffice for Bangla
  morphology, or do absolute positions / morpheme boundaries matter?
- Does normalization A5 destroy the product interaction's scale
  information? Test on synthetic product tasks before language data.

## 6. Path to implementation

Only after the definitions survive counterexample hunting: implement a
minimal order-3 HOS mixer in Rust from scratch (hand-derived backward,
numeric gradient check), then run the controlled experiment — equal
parameters, data, steps, seed — against the attention baseline on
Bangla+English byte data.
