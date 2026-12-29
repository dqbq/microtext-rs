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

**Definition 3 (additive pairwise class).** An operator is in the
additive pairwise class if each output is a sum of terms each depending
on at most two input positions:

```
y_i = f_i(x_i) + Σ_{j≠i} g_ij(x_i, x_j)
```

This class is a precise mathematical comparator. It is **not** the
whole of multi-layer attention, which composes pairwise operations
with nonlinearities across layers and can build higher-order
dependencies. Separation from this class is a first step, not the
final claim.

## 2. Axioms we require of a usable Φ

- **A1 Causality.** `S ⊆ {1..i}`: no future information.
- **A2 Permutation symmetry inside S.** `Φ_S` is invariant under
  permuting the non-`i` elements of `S`, unless order is explicitly
  encoded.
- **A3 Boundedness.** `‖Φ_S‖ ≤ M` on bounded inputs, with `M`
  independent of `n`.
- **A4 Lipschitz continuity.** `Φ_S` is `L`-Lipschitz in each argument.
- **A5 Normalization.** Weights over `H_i` form a convex combination
  or are otherwise norm-controlled, so output scale does not grow with
  `|H_i|`.
- **A6 Identity inclusion.** Order-1 and order-2 interactions are
  included, so the operator can fall back to conventional aggregation.

## 3. First theorem (separation from additive pairwise)

**Theorem 1.** The order-3 product interaction
`F(x_1, x_2, x_3) = x_1 x_2 x_3` (scalar case) is representable by an
order-3 HOS operator, but is **not** representable by any operator in
the additive pairwise class.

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
- Does permutation symmetry A2 hurt Bangla morphology, where order
  inside a conjunct matters? If yes, A2 must be weakened to ordered
  structures with positional encoding.
- Does normalization A5 destroy the product interaction's scale
  information? Test on synthetic product tasks before language data.

## 6. Path to implementation

Only after the definitions survive counterexample hunting: implement a
minimal order-3 HOS mixer in Rust from scratch (hand-derived backward,
numeric gradient check), then run the controlled experiment — equal
parameters, data, steps, seed — against the attention baseline on
Bangla+English byte data.
