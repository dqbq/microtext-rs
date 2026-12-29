# HOS — Higher-Order Sequence Algebra

## Formalization v0.2 (specification, no code)

Exploratory research concept, Chapter 1. Working name, draft formalism,
**not** an established discovery. Claims are registered in
[claims.md](claims.md). Mathematical validity, literature novelty, and
practical advantage are three separate claims, always.

**Status: Theorem 1 proof accepted within its stated scope. HOS
framework: verification pending. No architecture or Rust implementation
until this specification survives review.**

## 1. Function space and norm (R-006)

A sequence of length `n` is `X = (x_1, ..., x_n) ∈ (R^d)^n`. The
sequence norm is the sup norm over positions:

```
‖X‖_seq = max_j ‖x_j‖_2
```

An operator is a family `{T_n}` with `T_n : (R^d)^n → (R^d)^n`, one for
each length, required to be consistent across lengths (Section 7).
Stability statements are Lipschitz statements with respect to
`‖·‖_seq`, with constants independent of `n` only when uniformity
assumptions below hold explicitly.

## 2. Definitions

**Definition 1 (higher-order structure).** For position `i`, a
structure is an ordered tuple `S = (j_1 < ... < j_r = i)`; its order is
`r = |S|`. `H_i` is the family of structures at `i`. The operator is
**causal** if all `j_t ≤ i`, **local with window `w`** if also
`j_t ≥ i-w+1`, and **order-`k`** if `r ≤ k` throughout.

**Definition 2 (HOS operator with aggregation rule).**

```
y_i = Σ_{S ∈ H_i} α_{i,S} Φ_S(X_S),   α_{i,S} ≥ 0,   Σ_S α_{i,S} = 1
```

where `X_S = (x_{j_1}, ..., x_{j_r})` and `Φ_S : (R^d)^r → R^d` is
the interaction map. Two aggregation variants are distinguished:

- **Fixed weights:** `α` independent of `X`.
- **Input-dependent weights:** `α = α(X)` (attention-like). Stability
  then additionally requires control of `α` (Section 6).

Conventional aggregation `y_i = Σ_j A_ij x_j` is the order-2 special
case with `Φ` linear in the non-`i` argument.

**Definition 3 (additive pairwise class).** A scalar function of three
variables is in the additive pairwise class if

```
g(x_1, x_2, x_3) = c + Σ_i f_i(x_i) + Σ_{i<j} f_ij(x_i, x_j)
```

with `f_i`, `f_ij` **arbitrary** functions (R-001: no regularity
assumed), on a domain containing a grid
`{a_1,a_1+h_1} × {a_2,a_2+h_2} × {a_3,a_3+h_3}`, `h_k ≠ 0` (R-002).

## 3. Axioms A1–A6 (exact form)

- **A1 Causality.** Every `S ∈ H_i` satisfies `S ⊆ {1..i}`.
- **A2 Position-aware interaction.** `Φ_S` may depend on the relative
  offsets `(i-j_1, ..., i-j_r)`. Permutation invariance inside `S` is
  not required (byte order carries meaning). Required symmetry:
  **translation equivariance** — structures with equal relative-offset
  patterns share parameters (Section 7).
- **A3 Boundedness.** `‖Φ_S(X_S)‖ ≤ M` whenever `‖X‖_seq ≤ B`, with
  `M` independent of `i`, `S`, and `n`.
- **A4 Lipschitz on bounded domains.** Each `Φ_S` is `L`-Lipschitz in
  each argument on `{‖x‖ ≤ B}`, uniformly in `i`, `S`, `n`. For a
  product interaction of order `r`, `L ≲ r‖W‖‖P‖^r B^{r-1}` (R-004);
  global Lipschitz on `R^d` is false for products.
- **A5a Aggregation stability.** Aggregation weights form a convex
  combination as in Definition 2. Then `‖y_i‖ ≤ M` under A3: output
  scale is controlled independently of `|H_i|`.
- **A5b Information preservation — NOT an axiom.** Whether
  normalization loses information is an analysis obligation
  (Section 5), not an assumption.
- **A6 Identity inclusion.** Order-1 and order-2 structures are
  included, so copy and conventional aggregation are representable.

## 4. Separation proposition (Theorem 1 as corollary)

**Proposition (general separation).** For `k ≥ 2`, the order-`k`
product `F(x_1,...,x_k) = x_1···x_k` is representable by an order-`k`
HOS operator, but not by the additive class of order `< k` (sums of
terms each depending on at most `k-1` variables), on any domain
containing the required `2^k` grid points.

**Proof.** Representability: one structure, `Φ = product`. For
non-representability, the `k`-th mixed finite difference, evaluated at
the `2^k` grid points, equals `h_1···h_k ≠ 0` for the product, while
every lower-order term misses at least one variable and contributes
exactly `0`. ∎

**Theorem 1** is the `k = 3` case: strict separation between
third-order product interactions and additive pairwise function
classes. **Status: PROVISIONALLY VERIFIED — REQUIRES INDEPENDENT
REVIEW.**

**Scope and literature.** This is the classical functional-ANOVA
interaction-order statement. No novelty is claimed for the separation.
It does not separate HOS from multi-layer attention, which composes
pairwise operations with nonlinearities. The open question is
efficiency and guarantees at comparable resources (Claim C-003).

## 5. A5b analysis obligation: what normalization loses (R-007)

Output-scale control is not information preservation. Examples:

- Convex combination: `(Φ_1, Φ_2) = (a, -a)` with equal weights and
  `(0, 0)` both give `y_i = 0`; interaction magnitude and opposition
  are invisible in the output.
- Softmax weights are invariant to adding a constant to all logits;
  absolute evidence strength is lost unless carried separately.

Proof obligations before A5b can be adopted in any form:

1. Characterize the fibers of the aggregation map: which input
   configurations collide.
2. State sufficient conditions for injectivity on a restricted class
   (e.g. weight lower bounds, linearly independent interaction ranges,
   an auxiliary unnormalized magnitude channel such as log-sum-exp).
3. Measure the loss on synthetic tasks where magnitude is the label.

## 6. Stability: sufficient conditions (conjecture → proposition form)

**Proposition (stability, sufficient conditions).** Assume A1–A5a,
order at most `k`, per-argument Lipschitz constant `L` uniform in
`i, S, n` (A4), and bounded interactions `‖Φ_S‖ ≤ M` (A3).

- Fixed weights: `T` is `kL`-Lipschitz w.r.t. `‖·‖_seq`, independent
  of `n`. Reason: per-argument `L` gives joint bound `rL ≤ kL` under
  the sup norm by telescoping over arguments; convex combination
  preserves the bound.
- Input-dependent weights: if additionally
  `‖α_i(X) - α_i(X')‖_1 ≤ L_α ‖X-X'‖_seq` uniformly, then `T` is
  `(kL + M·L_α)`-Lipschitz, independent of `n`.

Status: proof sketch complete; formal write-up and uniformity audit
pending. Without uniformity in `n`, `n`-independence does not follow.

## 7. Translation equivariance and variable length (R-009)

A2 parameter sharing by relative offsets plus A1 causality imply
**prefix consistency**: for `i ≤ m ≤ n`,

```
(T_n(X))_i = (T_m(X_1..X_m))_i
```

whenever aggregation weights also depend only on relative offsets and
causal inputs. Boundary effect: near `i = 1` the window is truncated,
so `H_i` is smaller; this is a defined behaviour, not an exception.
Proof obligation: verify weight rule satisfies the same locality.

## 8. Complexity: interaction count vs FLOPs (R-008)

Interaction count per position (structures containing `i`, order ≤ k,
window `w`):

```
N(w,k) = Σ_{r=1}^{min(k,w)} C(w-1, r-1),   total ≤ n·N(w,k) = O(n·w^{k-1}) for fixed k
```

This is a **count**, not computational cost. Actual cost multiplies by
per-structure cost `C_Φ(r, d)` (projections, product, normalization)
and a backward-pass constant factor:

```
FLOPs ≈ n · N(w,k) · C_Φ(k,d) · (forward+backward factor)
```

Fair comparison requires the same window and resource budget for the
comparator: local attention costs `O(n·w·d + n·d^2)` per layer.
Comparing local HOS only with full `O(n^2)` attention is not a fair
efficiency claim.

## 9. Identifiability and canonical form (R-010)

Representation is not unique (R-005): gauge freedom includes moving
terms between structures and adding cancelling pairs. Candidate
canonical form, ANOVA-style: fix a reference product measure `μ` on
inputs and require, for every structure `S` and proper subset
`T ⊊ S`,

```
E_μ[ Φ_S(X_S) | X_T ] = 0
```

plus A5a normalization. Conjecture: under `μ` with full support, this
makes the decomposition unique. Status: conjecture; existence of the
decomposition for sequence operators and the choice of `μ` are open.

## 10. Failure modes when an axiom is absent

Possible failures, not inevitable outcomes. Each row needs a concrete
counterexample instance before it is used in any proof.

| Axiom absent | Possible failure mode |
| --- | --- |
| A1 causality | Future-dependent operator: valid as a function, unsuitable for causal generation (train/test mismatch). |
| A2 position-awareness (invariance instead) | If representation is truly permutation-invariant, anagram configurations in a window are indistinguishable at that structure; order information lost. |
| A2 parameter sharing | Parameters *may* grow with sequence length and length generalization *may* fail; not inevitable if another sharing scheme is used. |
| A3 boundedness | Product interactions grow like `B^r`; other unbounded interactions may behave differently. |
| A4 Lipschitz | Discontinuous interactions *can* cause training instability; discontinuity alone does not make all training unstable. |
| A5a normalization | Output scale *can* grow with `|H_i|`, depending on aggregation rule and term count. |
| A6 identity inclusion | If defined as pure order-≥3, copy/simple aggregation is not representable (vanishes when any factor is zero). |

## 11. Proof obligations before implementation

1. Formal stability proof with uniformity audit (Section 6).
2. A5b fiber characterization and preservation conditions (Section 5).
3. Prefix-consistency proof including the weight rule (Section 7).
4. Canonical-form existence/uniqueness or counterexample (Section 9).
5. Counterexample hunt: can 2-layer attention simulate order-3
   products at equal budget? Does position-aware A2 suffice for Bangla
   morphology? Does A5a destroy task-relevant magnitude?
6. Literature check: functional ANOVA, factorization machines,
   polynomial/hypergraph networks — what exactly is already known.

Only after these: minimal order-3 HOS mixer in Rust from scratch,
hand-derived backward, numeric gradient check, controlled experiment
at equal parameters/data/steps/seed.
