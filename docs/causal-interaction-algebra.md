# Causal Interaction Algebra — research direction

Status: research program, not established results. HOS v1.3 is not
revolutionary and no novelty is claimed. This document records the
reframing: from higher-order sequence aggregation to a mathematical
theory of causal interaction complexity.

Central question: **What is the intrinsic mathematical complexity of
causal sequence interactions, and can we characterize the minimum
order, representation cost, and stability required to compute them?**

## The core weakness to fix first

HOS Definition 2 allows arbitrary interaction maps, so structure
order is not interaction order: an order-3 map may ignore two
arguments. The algebra does not yet define genuine interaction
order. First task: define intrinsic interaction order of a causal
sequence operator independent of chosen representation/architecture.

## Direction A — Intrinsic Interaction Order (first priority)

Candidate detectors, to be reconciled, not assumed equivalent:

- Finite-difference: `I_S(F) = Δ_{j1}···Δ_{jr} F` on a specified
  domain/grid; `ord_int(F) = max{|S| : I_S(F) not identically 0}`.
- ANOVA support: max `|U|` with `f_U ≠ 0` under a product measure
  (Section 9 of hos.md); measure-dependent, must be stated.
- Discrete byte domain: finite product set, Möbius/ANOVA exact;
  finite differences with basepoints need care.

Obligations: prove equivalence where true (finite product domains,
polynomials), find counterexamples where false (pathological
additive functions, measure choice, restricted grids), state domain
and admissible perturbations for continuous/discrete/vector inputs
separately. Relation to Boolean interaction degree / Fourier degree
must be checked in literature audit before any novelty claim.

## Direction B — Causal Interaction Complexity

Candidate measure `C(F) = Σ_S ω(S)·1[I_S(F) ≠ 0]` with structural
cost `ω`. Research definition only. Questions: minimal interaction
representation, when order-3 is necessary, when order-2 composition
is cheaper, causal lower bounds. Minimal representation cost, not
interaction count alone.

## Direction C — Local-global consistency as algebraic law

Local operators `F_U, F_V` agreeing on overlaps
`F_U|_{U∩V} = F_V|_{U∩V}`: when do locally valid higher-order
interactions glue to a global causal operator? Sheaf theory as
existence/uniqueness foundation (thesis Chapter 2), not a loss term.

## Direction D — Stability vs expressivity vs information

Convex aggregation bounds output but loses kernel information.
Trade-off theorem target: restricted classes where aggregation is
injective, heads needed (rank formula), joint stability +
preservation guarantees.

## Theorem target (conjecture, not proven)

Causal Interaction Representation Theorem: for a specified class of
causal sequence operators — (1) intrinsic interaction order is
well-defined; (2) no admissible representation below that order;
(3) constructive representation at that order; (4) explicit
stability and cost bounds; (5) resource comparison with conventional
attention on the same class. Each part proven separately; attention
lower bound is hardest (multi-layer composition builds higher-order
dependencies).

## Proving ground and non-claims

Bangla byte-level structure (conjuncts ক্ষ জ্ঞ ত্র শ্র) is a proving
ground, not evidence: conventional models can learn these
dependencies. Question is where explicit higher-order interaction is
necessary or resource-efficient, answered by synthetic controlled
experiments plus lower bounds. Not contributions by themselves:
order-3/4 mixer, hypergraph instead of attention, sheaf loss, more
heads, lower Bangla loss, known convex-aggregation properties.

## Phases

1. Mathematical foundation: intrinsic order + causal complexity,
   representation-independence.
2. Fundamental theorems: minimal order, existence, uniqueness,
   lower bounds.
3. Local-global theory.
4. Stability/information trade-off.
5. Computational validation: Rust from scratch, synthetic tasks,
   then Bangla byte experiments.

Literature relations to verify before novelty claims: functional
ANOVA, Hoeffding decomposition, Boolean interaction/Fourier degree,
tensor rank, circuit complexity, causal operator theory,
factorization machines, higher-order interaction networks, convex
factorization / normalized operator representations.
