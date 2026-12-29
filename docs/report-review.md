# Review: external deep-research report (2026-12-29)

The researcher brought in a deep-research report proposing a PhD on
**topological and categorical foundations of AI**: simplicial neural
networks, sheaf theory, category-theoretic semantics, with expressivity
and stability theorems. Reviewed here as prior art / advice, not as
instructions. Verdict: **adopt the mathematical ambition, adapt the
ideas to our sequence-model core, reject the parts that fight our
rules.**

## What is valuable

- **Higher-order interactions.** Attention is pairwise; language is not.
  A Bangla conjunct, a word, a phrase are multi-byte units. Modelling
  interactions beyond pairs is a real open direction and fits byte-level
  Bangla+English directly.
- **Sheaf local-to-global consistency.** Our experimental model already
  has local heads (48-byte window) and global heads. Sheaf theory gives
  this a mathematical language: local sections, restriction maps, and a
  consistency (gluing) condition between scales. A consistency loss or
  constraint is a concrete, testable invention candidate.
- **Looped layers as a dynamical system.** Shared-weight looping is a
  discrete dynamical system; fixed-point existence, contraction, and
  stability analysis (Lyapunov-style) can turn our heuristic into a
  theorem-shaped claim.
- **Information bottleneck / rate-distortion** as a lens on the
  factorized embedding: rank as an explicit information budget.
- **Research hygiene**: annotated bibliography, claim database with
  assumptions, contradiction tracking, reproducible notes in git.
  Adopted for `docs/research.md`.

## What we adapt, not adopt wholesale

- **Simplicial complexes on sequences.** Instead of abandoning language
  modelling for graph/molecule benchmarks, treat byte n-grams as
  higher-order simplices over the sequence path: vertices are positions,
  edges are pairs, triangles are triples. A higher-order mixing operator
  over triples is definable, gradient-checkable, and measurable against
  attention at equal budget — our Experiment protocol.
- **Category theory** as design language (composition, symmetry,
  parameter sharing), not as the thesis itself. Theorems must pay rent
  in the model.

## What we reject

- **Python/PyTorch/TopoNetX prototypes.** Our scratch rule stands:
  Rust, zero dependencies, hand-derived backward. If a mechanism cannot
  be written by hand here, we do not understand it yet.
- **Benchmark tourism** (QM9, ModelNet). Our proving ground is
  Bangla+English byte modelling at tiny compute; that constraint is the
  point.
- **Unverifiable revolution claims.** Every direction must produce a
  definition, a proof attempt, and a controlled experiment, or be
  recorded as a negative result.

## Candidate thesis shape after this review

Central question stays ours (new sequence-mixing operator vs attention
at equal budget, with guarantees), sharpened by the report:

1. Higher-order (simplicial) byte interactions vs pairwise attention.
2. Sheaf-style local/global consistency for mixed-scale heads.
3. Dynamical-systems stability of looped shared layers.
4. Information-budget analysis of factorized embeddings.

Each is a chapter-sized question with a theorem goal and an experiment.
