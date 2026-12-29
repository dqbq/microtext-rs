# Thesis direction (researcher's decision, 2026-12-29)

# Higher-Order Mathematical Foundations of Sequence Computation

*Toward Topological and Categorical Models of Byte-Level Intelligence*

**Decision:** the sequence operator is the mathematical core of the
thesis; topology is its theoretical foundation and analytical tool.
We do not merely insert topology into an existing sequence model. The
goal is a new mathematical framework in which the higher-order
structure of a sequence is itself the fundamental unit of computation.

**Central research question (working, novelty not yet claimed):**

> Can we develop a mathematically rigorous higher-order algebra of
> sequence computation, using topological and categorical structures to
> characterize expressive power, local-global consistency, and dynamical
> stability, and establish when such operators provide provable
> advantages over conventional sequence-processing architectures?

## Why

1. **Research continuity** — byte-level Bangla+English model,
   local/global heads, and looped architecture already exist; changing
   the core would waste experimental knowledge.
2. **Mathematical originality** — using topology alone creates no new
   AI; a new interaction algebra, operator, and consistency constraints
   over sequences can.
3. **Testability** — every claim is testable at small compute against
   conventional attention at comparable parameter budget, cost, and
   expressive capability.

## Chapters

1. **Higher-Order Sequence Operators** — a new operator algebra for
   higher-order interaction in byte sequences; expressivity compared
   mathematically with conventional pairwise interaction.
   Draft: [hos.md](hos.md).
2. **Sheaf-Theoretic Local-Global Consistency** — restriction and
   gluing conditions between local and global representations;
   consistency theorem and failure conditions.
3. **Dynamical Stability of Recurrent Sequence Computation** —
   shared-weight loops as discrete dynamical systems; fixed-point
   existence, convergence, stability.
4. **Information Geometry of Factorized Representations** — embedding
   dimensionality, information capacity, computational efficiency;
   provable capacity bounds and testable predictions.

Four chapters are not enough for a PhD. At least one important,
original, independently verifiable mathematical contribution must be
established. That is the main target.

## Important correction

We must not claim conventional attention "only understands pairwise
information". One attention operation uses pairwise scores, but multiple
layers, heads, and nonlinear transformations compose into complex
higher-order dependencies. The real, testable question is:

> Can an explicitly higher-order sequence operator represent or compute
> certain structured dependencies **more efficiently**, or with
> **stronger mathematical guarantees**, than conventional attention
> under comparable resource constraints?

If the answer turns out negative, we still gain new mathematical
knowledge. That is research.

## Current phase: Chapter 1 — Mathematical Verification

No new architecture or Rust implementation until the HOS Formalization
v0.2 specification ([hos.md](hos.md)) survives review: exact A1–A6,
A5 split into A5a aggregation stability (axiom) and A5b information
preservation (analysis obligation, not an axiom), stability sufficient
conditions, interaction count separated from FLOPs, general separation
proposition with Theorem 1 as `k=3` corollary, and failure modes
stated as possibilities with counterexample instances. Theorem 1
status: **proof accepted within scope, PROVISIONALLY VERIFIED —
REQUIRES INDEPENDENT REVIEW**; HOS framework: verification pending.
Mathematical validity, literature novelty, and practical significance
are separate claims.

Experiment reports separate: (1) empirical performance
(loss/perplexity), (2) resource efficiency (parameters, training
compute, inference cost), (3) structural evidence (which higher-order
dependencies help or hurt). Good Wikipedia results do not prove a
theorem; a true theorem does not guarantee practical advantage.

## Proving ground

Bangla conjuncts (যুক্তাক্ষর), byte-level encoding, morphological
structure, and mixed English-Bangla sequences, at tiny compute, from
scratch in Rust with zero dependencies.
