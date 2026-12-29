# HOS — Higher-Order Sequence Algebra

## Formalization v1.3 — domain and slot formalization (specification, no code)

**FORMALIZATION UNDER REVIEW** — not frozen, not verified.

Exploratory research concept, Chapter 1. Working name, draft formalism,
**not** an established discovery. Claims are registered in
[claims.md](claims.md). Mathematical validity, literature novelty, and
practical advantage are three separate claims, always.

**Review ledger:** Theorem 1 separation — accepted within scope.
General separation proposition — mathematically sound. Stability
proposition — formal proof in Section 6, uniformity audit pending.
Prefix consistency — assumptions formalized in Section 7. Canonical
decomposition — uniqueness proven conditional on existence
(Section 9), existence itself can fail. Information preservation —
characterized for convex aggregation (Section 5), remedies open.
Computational advantage — unestablished. No architecture or Rust
implementation until this specification survives review.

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
  **relative-offset parameter sharing** (shift-compatible parameter
  tying) — structures with equal relative-offset patterns share
  parameters wherever admissible. This is not full operator-level
  translation equivariance, which would additionally require
  transformation rules for sequence shift, boundary handling, `H_i`,
  and aggregation weights; none are claimed. Boundary-induced
  differences in the available structure family are permitted and
  governed by the window and causality rules.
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
- **A6 Representational availability.** Order-1 and order-2 structures
  are included, and the admissible parameterization of interaction maps
  and aggregation weights is such that the identity map and a specified
  conventional linear aggregation class are representable. Specified
  class, **compatible with A2 sharing (Path A)**: relative-offset-tied
  window linear aggregations `y_i = Σ_{j∈W_i} A_{i-j} x_j`, i.e.
  coefficients depend only on offset `δ = i-j`, not on absolute
  position. Arbitrary position-dependent `A_ij` is **not** claimed:
  under A2, `Φ_(j,i) = Φ_δ` is shared across positions with the same
  offset, so representable coefficients must factor as
  `A_{i,i-δ} = α_{i,δ} B_δ` with shared `B_δ` and nonnegative weights
  summing to 1 — arbitrary matrices admit no such factorization in
  general (counterexample: same offset, coefficients 1 and 2 at two
  positions with incompatible remaining weights). Weight-map
  compatibility condition: the admissible `α_{i,S}` rule and shared
  `Φ` must jointly realize the tied class; position-dependent `α`
  may modulate but not break the factorization. For the general
  offset-tied class, the fixed-weight algebraic construction uses
  **F3 padded slots**: fixed `α_δ > 0`, `Σ_{δ<w} α_δ = 1`,
  `B_δ = A_δ/α_δ`. This is not an F1 construction; F1 is subject to
  its available-slot boundary degeneracy. Representability holds
  under explicit conditions: F3 weights with `α_δ ≥ α_min > 0`, and
  admissible `Φ_S` including linear
  maps of norm up to `max_δ‖A_δ‖/α_min`, giving
  `‖Φ_δ‖ ≤ (sup_δ‖A_δ‖/α_min)·B` on `‖x‖ ≤ B` (signed scale lives inside
  `Φ_S`, e.g. `Φ_δ(x_j,x_i) = A_δ x_j / α_δ` for offset-tied weights `α_δ`; identity via F3 padding construction: `α_0=1/w`, shared `B_0=wI`, other terms zero (not an F1 construction)). Separate restrictions, not one condition: if a required structure
has zero weight, its map cannot contribute at that position (fixed
or input-dependent weights alike); input-dependent weights are a
different weight model (F2-style analysis); if maps are uniformly
norm-bounded, coefficient representability must satisfy
`‖A_δ‖ ≤ α_{i,δ}·M/B` (from `‖B_δ‖ ≤ M/B`).
  **Algebraic vs uniformly bounded representability are distinct.**
  Algebraic: for each finite operator, admissible maps exist as above.
  Uniformly bounded (A3-compatible): additionally requires
  `sup_δ ‖A_δ‖ < ∞` (operator norm; `A_δ` may be a matrix) (else no uniform `M` exists) and uniformly
  bounded structure-family size, since `α_S ≥ α_min > 0` with
  `Σα_S = 1` forces `|H_i| ≤ 1/α_min`. A6 claims the former in
  general and the latter only under those uniform bounds.

### A6 boundary representability theorem

**Boundary representability = nonzero-offset weight rigidity +
position-wise normalization feasibility.** Padding is a construction,
not a substitute for the theorem.

**Setup.** The theorem concerns the tied operator family over all
sequence lengths `n ≥ w`, so every offset `δ ∈ {0,...,w-1}` is
applicable at some position and coefficients are identifiable. (For
fixed `n < w`, offsets `δ ≥ n` never apply and are unconstrained;
restrict to the active offset set.) Tied linear operator
`y_i = Σ_{δ∈D_i} A_δ x_{i-δ}`,
`D_i = {0,...,min(w-1,i-1)}`, shared maps `Φ_δ = B_δ x_{i-δ}`,
weights `α_{i,δ} ≥ 0` in general (hence `>0` on support offsets), scalar weights, shared `B_δ` at every applicable position. Support `P = {δ : A_δ ≠ 0}`, zero offsets
`Z = {δ : A_δ = 0}`.

**Weight model classes** (each result below names its class):
**F1** fixed weights on **available slots only**:
`α_{i,δ}=α_δ` for `δ∈D_i`, `Σ_{δ∈D_i} α_δ = 1` each position.
Boundary degeneracy: `i=1` forces `α_0=1`, then `i=2` forces
`α_1=0`, inductively all later slot weights zero — F1 cannot
represent general tied operators with nonzero later offsets.
**F2** position-dependent weights, sum 1 on each `D_i`, rigidity on
nonzero offsets, flexibility on zero offsets. **F3** fixed weights
on **padded slots**: full slot set `D={0,...,w-1}` every position,
`Σ_{δ<w} α_δ = 1`, missing slots null. F1 ≠ F3 (missing slots exist
only in F3). **F4** fixed base weights with available-slot renormalization:
`α_{i,δ}=q_δ/Σ_{η∈D_i}q_η` (effective weights position-dependent);
distinct from F1/F2, not analyzed yet. The boundary theorem is F2;
padding is F3.

**Lemma (weight rigidity).** For `δ ∈ P`, `A_δ = α_{i,δ} B_δ` with
shared `B_δ ≠ 0` forces `α_{i,δ} = c_δ` constant across applicable
positions, `B_δ = A_δ/c_δ`. For `δ ∈ Z`, take `B_δ = 0`; its weight
is unconstrained by rigidity and may vary with position, supplying
normalization mass.

**Theorem (without absorbers, F2).** Let `s_i = Σ_{δ∈P∩D_i} c_δ`.
*Nonnegative weights* (Definition 2's full class, `α ≥ 0`):
representable iff constants `c_δ > 0` on `P` exist with, for every
`i`: `s_i ≤ 1` if `Z∩D_i ≠ ∅`, and `s_i = 1` if `Z∩D_i = ∅`
(remainder distributes nonnegatively over zero offsets; e.g. identity
`A_0=I, A_1=0` with weights `(1,0)`). *Strictly positive weights*
(`α > 0`): same with `s_i < 1` when `Z∩D_i ≠ ∅`, since zero-offset
weights must also be positive. Special cases: `A_0 ≠ 0` forces `c_0 = 1` at `i=1`,
blocking every later nonzero offset — the earlier v0.9 claim holds
only in this case. `A_0 = 0` lets offset 0 supply mass: e.g. `w=2`,
`A_0=0`, `A_1=2`, `B_1=2`, weights `(1)` at `i=1`, `(1/2,1/2)` after
— representable with no absorber, refuting the v0.9 statement.
All-zero operator: any positive weights, all `B_δ=0`. Mixed zero
offsets: feasibility is exactly the two displayed conditions.

**Absorber definition.** An absorber is a zero-output normalization
component: `Φ_abs,i ≡ 0`, weight `β_i`; it takes normalization mass
and adds nothing to the target operator. Formally it lives in the
extended aggregation index family `H̃_i = H_i ∪ {abs_i}` with
normalization `Σ_{S∈H_i} α_{i,S} + β_i = 1`; like F3 null slots it
is a formal aggregation slot, not a Definition 1 ordered-tuple
structure. A learned nonzero map is not an absorber — it changes
the representability equation.
**Theorem (with absorbers, F2).** Residual `r_i = 1 - s_i ≥ 0`
required. Allocation: if `Z∩D_i = ∅`, absorber weight `β_i = r_i`
forced; if zero offsets exist with nonnegative weights,
`β_i ∈ [0, r_i]` freely chosen, remainder to zero offsets; if
zero-offset weights strictly positive, `β_i < r_i` and `r_i > 0`
required. Absorber admissible wherever `β_i > 0`.

**Padding construction.** Extended aggregation index family: fixed
slots `D = {0,...,w-1}` at every position, of which `δ ≥ i` are null
symbols — not Definition 1 ordered-tuple structures, not subsets in
Section 9's `A_i`. Null slot: output identically zero, reads no
input, 0-Lipschitz, skipped in cost count. Set slot weights with
`Σ_{δ=0}^{w-1} α_δ = 1` exactly (e.g. `α_δ = 1/w`, `B_δ = wA_δ`);
then absorber mass is exactly null-slot weight
`β_i = Σ_{δ∉D_i} α_δ`, no residual. (Choosing `Σα_δ < 1` would leave
residual `ρ = 1-Σα_δ` needing a further absorber; the construction
avoids this by normalizing slot weights to 1.)

**Uniformity cost.** Padding establishes algebraic representability
for every finite tied operator with fixed finite window width.
Uniform A3-compatible representability requires the ratio condition
`sup_{δ∈P} ‖A_δ‖/c_δ < ∞` on the nonzero support (F2; zero offsets
excluded, avoiding 0/0), resp. `sup_δ ‖A_δ‖/α_δ < ∞` over all slots
in F3 where `α_δ>0` (sufficient: `sup‖A_δ‖<∞` and `inf α_δ > 0`). With `α_δ=1/w`,
`‖B_δ‖ = w‖A_δ‖` and `M ≤ wB·sup_δ‖A_δ‖`, which is not
length-independent if `w` grows with `n`. Representability does not
imply uniform stability.

**Consequence for A6.** Defensible form: offset-tied class, shared
maps, and either normalization feasibility per the theorem above or
null-slot padding. Identity is `A_0=I` (needs padding/absorber if
other nonzero offsets coexist; alone, `α_0=1` works).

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

## 5. A5b: information-loss characterization of convex aggregation (R-007)

Stability and information preservation are separate questions and are
not merged into one theorem. **Does convex aggregation preserve
higher-order interaction information? In general, no:**

**Proposition (aggregation kernel, fixed weights).** Fix position `i`
with `m = |H_i|` structures and fixed convex weights `α_S > 0`. The
aggregation map `A : (R^d)^m → R^d`, `A((v_S)) = Σ_S α_S v_S`, is
linear with rank exactly `d` (positive weights; each output coordinate
is a nonzero linear functional), hence `dim ker A = (m-1)d` exactly.
For `m ≥ 2` it is never injective: distinct interaction configurations
collide, e.g. `(a, -a)` and `(0, 0)` at equal weights. Fibers are
affine subspaces `A^{-1}(y)` of dimension `(m-1)d`.

Corollaries and variants:

- Magnitude/opposition information inside the kernel is unrecoverable
  from `y_i` alone, however bounded the output is. This is
  interaction-configuration information loss; whether it is
  task-relevant loss depends on the task — kernel differences may be
  irrelevant for a given label.
- Softmax weights add a second loss: `softmax(z + c·1) = softmax(z)`,
  so absolute logit offset is unrecoverable from the weights. Calling
  that offset "evidence strength" requires logit calibration and is
  not claimed here.
- Input-dependent weights make `A` generally nonlinear; there is no
  kernel in the linear sense and fibers are arbitrary level sets, not
  affine subspaces. The domain must be fixed before any dimension
  argument: if weights depend on the whole sequence `X`, the
  aggregation map is not determined by the interaction tuple alone.
  Correct statement: **fix all external context and suppose the
  weights define a continuous function of the interaction tuple
  `v ∈ (R^d)^m`; then `A : (R^d)^m → R^d` cannot be injective on any
  nonempty open subset when `m ≥ 2`**. Proof idea: if `A` were
  injective on an open set, composing with coordinate inclusion
  `R^d ↪ R^{md}` gives a continuous injection into `R^{md}` whose
  image lies in a `d`-dimensional coordinate subspace; invariance of
  domain would force the image open in `R^{md}`, contradiction since
  `md > d`. Without
  continuity, or without fixing external context, this argument does
  not apply and non-injectivity must not be claimed from it.

| Property | Fixed weights | Input-dependent weights |
| --- | --- | --- |
| Aggregation map | Linear | Generally nonlinear |
| Kernel | Linear subspace, dim `(m-1)d` | Not defined as kernel in general |
| Fibers | Affine subspaces | Arbitrary level sets |
| Non-injectivity | Certain for `m ≥ 2` | Certain under continuity on open domain; otherwise unproven |

**Preservation remedies (open, to be tested, not assumed):**

1. **Order-stratified aggregation:** output the tuple of per-order
   sums `(y_i^{(1)}, y_i^{(2)}, y_i^{(3)})` in **separate output
   coordinates** (direct sum), each order's weights positive. Then
   each order map has rank `d` (if that order is present) and total
   kernel dimension is exactly `Σ_r (m_r - 1)d` over orders present;
   cross-order cancellation is eliminated, within-order remains.
   Warning: merely computing orders separately and then linearly
   mixing them back into `R^d` reintroduces kernel; preservation holds
   only if the downstream map is injective on the stratified output
   range. Separate accounting alone removes no information loss.
2. **Magnitude channel:** append an unnormalized statistic such as
   log-sum-exp of interaction norms.
3. **Multi-head aggregation:** several weightings, one per head. Exact
   formula: with head weight matrix `H` (each row one head's weights
   over the `m` structures, each head aggregating the same
   `d`-dimensional interaction vectors), stacked aggregation has
   `dim ker A_multi = (m - rank H)·d`. More heads help only through
   rank: `rank H ≤ min(h, m)`, and linearly dependent weight vectors
   shrink the kernel less than head count suggests. Multi-head is not
   an information-preserving remedy in general; it reduces loss only
   under rank conditions, and full preservation needs `rank H = m`
   (at least `m` independent heads) plus injective downstream map.

Proof obligations: characterize fibers for input-dependent weights;
state conditions under which remedies restore injectivity on a
restricted interaction class; measure loss on synthetic tasks where
magnitude/opposition is the label.

## 6. Stability proposition (complete proof, sufficient conditions)

**Assumptions.** (i) Each `H_i` is finite. (ii) Weights for `X` and
`X'` are defined on the **same** structure index set `H_i` (index
alignment). (iii) Order at most `k`. (iv) Per-argument Lipschitz
constant `L` and bound `M` are **uniform over all `n`, `i`, `S`**
(A3, A4). (v) `X, X'` lie in the same bounded admissible domain
`‖X‖_seq, ‖X'‖_seq ≤ B` — this is bounded-domain Lipschitz stability,
not global stability. (vi) For input-dependent weights, `L_α` is
uniform over all `n, i`; softmax alone does not provide `L_α` — the
logit function's Lipschitz constant and input dependence must be
controlled.

**Proposition.** Under A1–A5a: fixed weights need (i)–(v); input-dependent weights need (i)–(vi):

- Fixed weights: `‖T(X) - T(X')‖_seq ≤ kL ‖X - X'‖_seq`.
- Input-dependent weights with uniform bound
  `‖α_i(X) - α_i(X')‖_1 ≤ L_α ‖X-X'‖_seq` for all `n, i`:
  `‖T(X) - T(X')‖_seq ≤ (kL + M·L_α) ‖X - X'‖_seq`.

Constants are independent of `n` precisely because of uniformity (iv).

**Proof.** Fix `i` and `S = (j_1,...,j_r)`, `r ≤ k`. Telescope over
arguments, changing one at a time and applying per-argument Lipschitz
(A4) at each step:

```
‖Φ_S(X_S) - Φ_S(X'_S)‖ ≤ Σ_t L‖x_{j_t} - x'_{j_t}‖ ≤ rL‖X-X'‖_seq ≤ kL‖X-X'‖_seq.
```

Fixed weights: `y_i - y'_i = Σ_S α_S (Φ_S(X_S) - Φ_S(X'_S))`, so by
triangle inequality and `Σ α_S = 1`, `‖y_i - y'_i‖ ≤ kL‖X-X'‖_seq`.
Taking max over `i` gives the claim.

Input-dependent weights: split
`y_i - y'_i = Σ_S α_S(X)(Φ_S(X_S)-Φ_S(X'_S)) + Σ_S (α_S(X)-α_S(X'))Φ_S(X'_S)`.
First sum bounded by `kL‖X-X'‖_seq` as above; second by
`M‖α_i(X)-α_i(X')‖_1 ≤ M·L_α‖X-X'‖_seq` using A3. ∎

**Scope.** This is stability of the HOS aggregation form, not
training dynamics, gradient-descent convergence, or learned-parameter
stability. **Audit notes.** Telescoping intermediates must stay in A4's domain;
the sup-norm ball `‖X‖_seq ≤ B` guarantees this (no convexity of a
general domain is assumed). Finite `H_i` alone is not enough: uniform constants,
weight index alignment between the two inputs, and a common admissible
input domain are all required. Without uniformity (iv), no `n`-independent constant
follows. Without same index set (ii) — e.g. structure family depending
on input — the proof breaks at the first line. The `M·L_α` term
requires the stated uniform `L_1` weight bound; softmax weights do not
automatically provide a useful `L_α`.

## 7. Prefix consistency: assumptions and proof (R-009)

**Assumptions.** (P1) `H_i` depends only on `i` and the window/order
parameters, not on total length `n` or future positions.
(P2) Interaction parameters depend only on relative-offset pattern
(A2 sharing). (P3) Aggregation weights `α_{i,S}` depend only on inputs
at positions `≤ i` (weight-rule locality), including any normalization
denominator, which ranges over `H_i` only — never over the whole
sequence. (P4) `Φ_S` depends only on `X_S`.

**Proposition.** Under A1, A2, and P1–P4, for `i ≤ m ≤ n`:
`(T_n(X))_i = (T_m(X_1..X_m))_i`.

**Proof.** By A1 every `S ∈ H_i` lies in `{1..i} ⊆ {1..m}`; by P1 the
family `H_i` is the same in both computations; by P2 the parameters of
each `Φ_S` are the same; by P4 each `Φ_S(X_S)` is the same; by P3 each
weight `α_{i,S}` is the same. Hence the convex sums agree term by
term. ∎

**Failure example.** Softmax normalization over all positions of the
sequence violates P3: extending the sequence changes the denominator,
hence `y_i`, hence prefix consistency fails. Causality and parameter
sharing alone do not suffice.

## 8. Complexity: interaction count vs FLOPs (R-008)

Maximum (interior-position) interaction count (structures containing
`i`, order ≤ k, window `w`):

```
N(w,k) = Σ_{r=1}^{min(k,w)} C(w-1, r-1),   total ≤ n·N(w,k) = O(n·w^{k-1}) for fixed k
```

Near the sequence start fewer previous positions exist; exact
position-specific count is
`N_i(w,k) = Σ_{r=1}^{min(k,i)} C(min(w-1, i-1), r-1) ≤ N(w,k)`, and
total count `Σ_i N_i(w,k) ≤ n·N(w,k)`.

This is a **count**, not computational cost: `O(n·w^{k-1})` is an
interaction-count upper bound for fixed `k` and proves no
computational advantage by itself. Order-`r` interaction maps have
order-dependent cost `C_Φ(r,d)`; forward cost is

```
C_HOS = n · Σ_{r=1}^{min(k,w)} C(w-1, r-1) · C_Φ(r,d)
```

This `n·(...)` form is an interior-position upper-bound estimate, not
exact total cost. Exact total (uniform per-order cost) is
`C_HOS,total = Σ_{i=1}^n Σ_{r=1}^{min(k,i)} C(min(w-1,i-1), r-1)·C_Φ(r,d)`;
structure-specific map costs require the finer sum over structures.
Plus, accounted separately: weight generation/normalization cost,
aggregation cost, backward-pass cost, and memory traffic /
intermediate storage. A single "forward+backward factor" is shorthand,
not a rigorous complexity statement. Fair comparison with local
attention (`O(n·w·d + n·d^2)` per layer) must put projection cost,
head count, activation width, backward pass, and memory traffic in
the same accounting on both sides; comparing only with full `O(n^2)`
attention is not a fair efficiency claim.

## 9. Canonical decomposition: uniqueness conditional on existence (R-010)

Two different questions must not be conflated: (a) removing
lower-order components from each interaction term, and (b) unique
decomposition of the whole operator. Full support of a measure alone
settles neither.

**Setup.** Fix position `i`, window variables `X_W`, a **product**
measure `μ` on inputs, square-integrable interaction maps, fixed
aggregation weights absorbed into `Φ_S`, and hierarchical
orthogonality: for every structure `S` and proper subset `T ⊊ S`,
`E_μ[Φ_S(X_S) | X_T] = 0`.

**Proposition (uniqueness given existence).** Under the setup above,
if `y_i = Σ_{S∈H_i} Φ_S(X_S)` with each `Φ_S` satisfying hierarchical
orthogonality, the decomposition is unique `μ`-almost everywhere.

**Proof.** Distinct components are pairwise orthogonal in `L^2(μ)`:
for `S ≠ U`, one is not a subset of the other, say `j ∈ S \ U`.
Here `X_{-j}` denotes all window coordinates except `j`.
`Φ_S` depends only on `X_S` and `X_j` is independent of the other
coordinates under the product measure `μ`, so conditioning on all
coordinates except `j` gives the same result as conditioning on
`S \ {j}` alone:

```
E[Φ_S | X_{-j}] = E[Φ_S | X_{S\{j}}] = 0
```

by hierarchical orthogonality. (This step uses independence, **not**
the tower property: `σ(X_{S\{j}}) ⊆ σ(X_{-j})`, and conditioning
first on the smaller σ-algebra then the larger does not in general
recover the larger conditional expectation.) Since `j ∉ U`, `Φ_U` is
`X_{-j}`-measurable, hence
`E[⟨Φ_S, Φ_U⟩] = E[⟨E[Φ_S|X_{-j}], Φ_U⟩] = 0`. If two decompositions
agree, their difference is a sum of pairwise orthogonal terms equal
to zero, so each term is zero `μ`-almost everywhere — uniqueness is
a.e., not pointwise everywhere. ∎

**Existence can fail (counterexample).** Let `j ≠ i` in the window and
`y_i = x_j` (copy a neighbour). Any representing term containing `j`
and `i`, e.g. `Φ_{i,j} = x_j`, violates orthogonality for proper
subset `{j}`: `E[Φ_{i,j} | x_j] = x_j ≠ 0`. Terms not containing `j`
cannot produce dependence on `x_j`. So no canonical decomposition
exists within structures containing `i`; existence requires the
operator's ANOVA components on subsets not containing `i` to vanish,
or enlarging the family beyond `i`-structures. Input-dependent weights
break the setup entirely: `α_S(X)Φ_S(X_S)` is not a function of `X_S`
alone.

**Theorem (Canonical HOS Representation Criterion).** Fix a window
`W`, position `i ∈ W`, a product probability measure `μ` on `X_W`, and
a fixed finite admissible structure family `H_i` of ordered tuples
(Definition 1). Structures are ordered tuples; ANOVA components are
indexed by subsets — the two are not type-identical. Define the
admissible ANOVA subset family

```
A_i = { S̲ : S ∈ H_i },   S̲ = underlying set of tuple S.
```

Let `F ∈ L^2(μ; R^d)` be a square-integrable causal output function
of `X_W` (vector-valued `L^2`; conditional expectation componentwise;
scalar case is `d = 1`), with full ANOVA decomposition
`F = Σ_{U⊆W} f_U(X_U)` (including constant term `f_∅ = E_μ[F]`), each
`f_U` satisfying hierarchical orthogonality `E_μ[f_U | X_T] = 0` for
all `T ⊊ U`. **Scope: fixed aggregation weights**, absorbed into
`Φ_S`. With input-dependent weights, `α_S(X)Φ_S(X_S)` is generally not
a function of `X_S` alone and this theorem does not apply. Then
`F = Σ_{S∈H_i} Φ_S(X_{S̲})` with each `Φ_S`
satisfying hierarchical orthogonality holds if and only if

```
f_U = 0 μ-a.e. for every U ⊆ W with U ∉ A_i,
```

and then the representation is unique `μ`-almost everywhere, with
`Φ_S = f_{S̲}` a.e.

**Proof.** ANOVA components are pairwise orthogonal in `L^2(μ)` by the
independence argument above (for `U ≠ V`, some coordinate lies in one
and not the other), so the full ANOVA decomposition is unique a.e.
(⇒) If `F = Σ_{S∈H_i} Φ_S(X_{S̲})` with hierarchical orthogonality,
extending by zero on subsets outside `A_i` yields an ANOVA
decomposition of `F`; by uniqueness `f_{S̲} = Φ_S` on `A_i` and
`f_U = 0` off it. (⇐) If `f_U = 0` for all `U ∉ A_i`, then
`F = Σ_{S∈H_i} f_{S̲}` a.e. and the components satisfy hierarchical
orthogonality, giving a canonical HOS decomposition; uniqueness
follows from the conditional uniqueness proposition. ∎

**Boundary reading.** The criterion is
`supp_ANOVA(F) ⊆ A_i`: any nonzero ANOVA component outside the
admissible structures makes canonical representation impossible in
this formalism. This connects known ANOVA decomposition to admissible
sequence structures; it is not claimed as a new theorem or algebraic
discovery. The condition `U ∉ A_i` covers three distinct
exclusions: subsets not containing `i`; subsets containing `i` but
exceeding the order limit `k` (e.g. `W={1,2,3,4}`, `i=4`, `k=2`:
`{1,2,4}` contains `i` yet is inadmissible); and subsets containing
`i` within order but absent from the family for other reasons
(window shape, offset pattern). Vanishing of non-`i` components alone
is **not** sufficient. Constant term: every structure contains `i`
(Definition 1), so `∅ ∉ A_i` necessarily; canonical representation
therefore **requires `f_∅ = E_μ[F] = 0`**. Keeping a constant term
would require changing Definition 1 to admit an empty structure — a
formalism change, not a free option. Equality is `L^2`/a.e.; pointwise-everywhere versions
need extra regularity (e.g. continuity plus full support). This
theorem is the Chapter 1 boundary: it says exactly which sequence
operators admit canonical HOS representation and which do not.
Existence at the architecture level — which trained operators land
inside the boundary — remains open, as do choice of `μ`, boundary
structures, and admissible function space. Uniqueness is not claimed
from full support alone.

## 10. Failure modes when an axiom is absent

Possible failures, not inevitable outcomes. Each row needs a concrete
counterexample instance before it is used in any proof.

| Axiom absent | Possible failure mode |
| --- | --- |
| A1 causality | Future-dependent operator: valid as a function, unsuitable for causal generation (train/test mismatch). |
| A2 position-awareness (invariance instead) | If representation is truly permutation-invariant and no positional signal recovers order, anagram configurations may become indistinguishable at that structure. |
| A2 parameter sharing | Parameters *may* grow with sequence length and length generalization *may* fail; not inevitable if another sharing scheme is used. |
| A3 boundedness | Product interactions grow like `B^r`; other unbounded interactions may behave differently. |
| A4 Lipschitz | Discontinuous interactions *can* cause training instability; discontinuity alone does not make all training unstable. |
| A5a normalization | Output scale *can* grow with the number of structures, depending on aggregation rule and term count. |
| A6 representational availability | Identity and the specified offset-tied linear aggregation class are not guaranteed representable. Note: structure order is not interaction order — an order-2 map `Φ_(j,i)(x_j,x_i)=x_j` copies while ignoring an argument; zero-factor vanishing holds for product interactions, not arbitrary `Φ_S`. |

## 11. Proof obligations before implementation

1. Independent audit of stability proof uniformity assumptions (Section 6).
2. A5b remedies: preservation conditions for order-stratified /
   magnitude-channel / multi-head aggregation (Section 5).
3. Canonical-form existence conditions and choice of measure (Section 9).
5. Counterexample hunt: can 2-layer attention simulate order-3
   products at equal budget? Does position-aware A2 suffice for Bangla
   morphology? Does A5a destroy task-relevant magnitude?
6. Literature check: functional ANOVA, factorization machines,
   polynomial/hypergraph networks — what exactly is already known.

Only after these: minimal order-3 HOS mixer in Rust from scratch,
hand-derived backward, numeric gradient check, controlled experiment
at equal parameters/data/steps/seed.
