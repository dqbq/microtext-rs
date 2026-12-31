# ORDER 004-01 — Sequence Operator corrections

Author: brainGAS. IO4 frozen UNVERIFIED. No Phase 2.

## 1. Object 1 renamed
Labelled causal partial-order representation `S=(E,l,P)`, not
classical sequence. Structural invariance law required:
`F(phi(S)) ~= phi(F(S))` for input isomorphism phi. PROVEN
requirement statement; operator satisfying it UNVERIFIED.

## 2. Object 2 corrected equivalence
`P = intersection over tau in Lin(P) of tau` (finite posets,
classical PROVEN prior).
Correct equivalence: `(E,l,Lin(P)) <-> (E,l,P)`. Labels and
occurrence identities must be retained; label strings alone can
erase identity under repetition. PROVEN by counterexample
(same E,P different l, same Lin(P)).
Factorial: explicit enumeration antichain n! output; implicit
representation compact, store P generate on demand. Small-file
conflicts explicit enumeration, not Object 2 concept. PROVEN.
Uniform counting measure definable on finite Lin(P);
probability interpretation extra assumption. PROVEN distinction.

## 3. Hybrid A1 prerequisite
`P=(R union R_I)+` is strict partial order only if
`R union R_I` acyclic. Separate acyclicity insufficient:
R={(a,b)}, R_I={(b,a)} each acyclic, union cyclic. PROVEN.
A1 applies to combined primitive relation.

## 4. Adjacent-swap extension-independence theorem
Theorem: Eval: Lin(P)->Y extension-independent iff invariant
under every legal adjacent incomparable swap.
Proof: (=>) invariance necessary, swaps stay in Lin(P).
(<=) any two linear extensions connected by finite adjacent
incomparable swaps (classical connectivity, Defant-Kravitz
2021 Prop 1.3, PROVEN prior); invariance along path gives
equal Eval. QED under stated finite assumptions.
Sufficient local commutativity: `T_a o T_b = T_b o T_a`
whenever a,b independent. Causally ordered need not commute;
global commutativity not required. PROVEN sufficient.

## 5. Incomparable vs independent
Incomparable: neither precedes other in P.
Independent: exchanging processing order preserves relevant
computation (formal: swap invariance of Eval for that pair in
context). Joint interaction I={({a,b},{c})}: a,b incomparable
but jointly enable c; commutativity not established.
PROVEN distinction, independence definition candidate above,
full semantics UNVERIFIED.

## 6. Operator definition levels
Denotational: result defined directly from (E,l,P), no
extension chosen. Candidate output types distinct: state
transformation / new labelled partial order / set of results /
event-indexed outputs. Choice UNVERIFIED, owner/research.
Evaluation: implementation may process in legal order;
different legal orders equivalent under independence semantics.
Ideal-decomposition invariance required only when evaluation
uses arbitrary decomposition choices. Noncommutative ops
introduce tie-break only when single result selected without
preserving alternatives or proving swap invariance. PROVEN
qualifications.

## 7. Literature audit
Trace theory (Mazurkiewicz), dependence graphs, Petri unfoldings,
event structures: local commutativity / independence prior
ingredients PROVEN. CIA conjunction novelty UNVERIFIED.
Not presented as original invention.

Status: Object1 primary, Object2 analysis, Object3 local swap
invariance research open. Actual Sequence Operator not yet
defined. No learning/loss/memory/growth/training.
