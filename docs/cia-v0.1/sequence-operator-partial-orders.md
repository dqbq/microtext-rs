# ORDER 004 — Sequence Operator on Partial Orders

Author: brainGAS (team off, owner order 2026-12-31).
A2 decided hybrid: precedence `P = (R union R_I)+`.
IO4 UNVERIFIED. Claims labelled PROVEN / DISPROVEN /
CONJECTURE / UNVERIFIED. No code, no training, no Phase 2.

Central question: can a Sequence Operator operate directly on a
partial order without inventing a total order or discarding
incomparable occurrences?

Three objects examined separately; not assumed equivalent.

## 1. Partial-order-preserving sequence representation

Definition candidate: operator input/output is a labelled
partial order `(E, l, P)` itself; "sequence" means causal
structure, not linear list.

- PROVEN: incomparability preserved exactly; no tie-break
  invented; isomorphic structures map to isomorphic outputs if
  operator is defined structurally.
- PROVEN: representation is not a sequence in the classical
  sense; any consumer expecting positions must be redesigned.
- UNVERIFIED: whether downstream learning/loss/memory formulas
  (Phase 2, frozen) can consume this representation.
- Literature: posets, event structures, causal sets PROVEN
  prior. Representation alone is not invention.

## 2. Set of all valid linear extensions

Definition candidate: output is `Lin(P)`, all total orders
extending `P`.

- PROVEN: `Lin(P)` determines `P` exactly: `a<b in P` iff `a`
  precedes `b` in every linear extension (classical, finite
  posets). No information lost.
- PROVEN: size can explode: antichain of n has `n!` extensions.
  Representation cost is factorial worst case; small-file target
  conflicts unless extensions are generated implicitly.
- PROVEN: selecting one extension invents order between
  incomparable elements (C9); averaging over extensions needs a
  measure, and uniform measure is an extra assumption, not
  derived from `P`. UNVERIFIED which measure, if any, is
  canonical for CIA.
- Literature: linear extensions classical order theory PROVEN
  prior.

## 3. Operator consuming causal structure directly

Definition candidate: operator `F(E,l,P)` defined by recursion
on causal structure (e.g. over down-sets / ideals), never
selecting an extension.

- PROVEN requirement: well-definedness needs invariance under
  choice of ideal decomposition order; without proof, hidden
  tie-break may enter through recursion order. This is the same
  identifiability shape as IO4, now for computation order.
- CONJECTURE: ideal/down-set recursion with commutative
  combination (combination independent of order) would be
  extension-free. Commutativity is a strong restriction;
  whether useful sequence computation survives it is UNVERIFIED.
- Counterexample attempt: non-commutative combination over two
  incomparable elements a,b gives different results for order
  a-then-b vs b-then-a, so operator secretly selects extension.
  PROVEN for that class.
- Literature: trace theory / Mazurkiewicz traces, dependence
  graphs, Petri-net unfoldings PROVEN prior ingredients.
  Novelty of CIA conjunction UNVERIFIED.

## 4. Comparison

- Object 1 preserves structure, defers consumption problem.
- Object 2 preserves information, factorial cost, measure
  problem.
- Object 3 solves consumption only under commutativity-type
  restrictions, unproven usefulness.
- PROVEN: 1 and 2 are information-equivalent (finite case);
  3 is a computation discipline over 1, not equivalent object.

## 5. Recommendation

CONJECTURE: adopt Object 1 as representation, Object 3
discipline as operator requirement (prove order-independence
or label UNVERIFIED), Object 2 only as analysis tool, never
stored. Owner decision pending. No Phase 2 until foundations
survive compatibility audit.

## 6. ORDER 004-01 integration (brainGAS)
Corrections in sequence-operator-004-01.md (b74a20b) supersede
original formulations above where they differ.
- Hybrid soundness decision: if old condition R_I subset R+
  remains, then (R union R_I)+ = R+ PROVEN, interactions add no
  new precedence. Hybrid interpretation adopted: R primitive
  constraints, R_I interaction-generated constraints,
  P=(R union R_I)+, A1 combined acyclicity, provenance of both
  UNVERIFIED. Soundness condition NOT retained.
- Two representation levels: order-level (E,l,P) abstraction;
  full CIA (E,l,R,I,P) P derived. P alone loses source of each
  precedence and joint-cause semantics (I1 vs I2 example).
  Abstraction must not silently replace full representation.
- Causal order != computational independence: central
  distinction. Adjacent-swap / trace theory prior art, no
  originality claim.
