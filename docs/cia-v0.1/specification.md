# Causal Interaction Algebra — Foundational Mathematical Specification v0.1

Author: cia-spec-03 (agi-lab), ORDER 001 (2026-12-31).
Status: mathematical discovery draft. No code, no training, no
architecture claim. Every claim below is labelled
PROVEN / DISPROVEN / CONJECTURE / UNVERIFIED.
Not-found-in-literature is NOT novelty proof (UNVERIFIED ceiling).
Debt detail lives in `debt-certificate.md` (theorem-194) in this
directory; this file does not duplicate it, it references it.

## 0. Honesty ceiling

- That the package below is new mathematics: UNVERIFIED.
- That any single ingredient below is new: DISPROVEN in most cases
  (see §8; posets, event structures, causal sets, Petri nets,
  monoidal composition and graphical causal models are prior art).
- The only candidate contribution is a specific *conjunction* of
  restrictions (intrinsic order + interaction composition + F4
  rigidity scope + debt certificate) held to one falsification
  standard: UNVERIFIED, and §7 tries to falsify it.

## 1. Primitives (candidates)

A CIA structure is a tuple `S = (E, l, <, I)` where:

- `E` is a finite set of *occurrences* (CONJECTURE: finiteness is a
  v0.1 restriction, not a derived fact; infinite case UNVERIFIED).
- `l : E -> Sigma` labels occurrences from an alphabet `Sigma`
  (definition; no claim).
- `<` is a binary relation on `E`, read "must precede / depends on"
  (definition; no claim).
- `I` is a finite set of *interactions*; each interaction is a pair
  `(A, B)` of disjoint subsets of `E`, read "the occurrences in `A`
  jointly enable / cause those in `B`" (definition; no claim).

Deliberately absent from the signature: any index function
`idx : E -> Nat`, any clock, any embedding, any positional encoding
(design requirement, CONJECTURE that it can be maintained — see
counterexample C5, which shows it fails without a label restriction).

## 2. Axiom candidates

- A1 (acyclicity): the transitive closure of `<` is irreflexive.
  Status: CONJECTURE as an axiom choice; PROVEN that without it
  `<` is not a strict partial order (a cycle `a<b<a` gives `a<a`
  by transitivity, contradicting irreflexivity).
- A2 (interaction soundness): notation — `R` primitive relation,
  `R+` its transitive closure (precedence), `R_I` the union of
  `A x B` over `(A,B) in I`; direct precedence is included in
  reachability, so no separate "or reaches" clause is needed
  (`a2-formalization.md` §0). Two models, neither selected:
  Model A generated — `R := R_I`, precedence `R_I+`, A2 a
  definition; Model B constrained — primitive `R` supplied with
  `R_I subset R+`, A2 an axiom. Status: CONJECTURE; which model
  is primitive is UNVERIFIED, owner decision, must be decided
  before any theorem using both.
- A3 (renaming invariance): for any bijection `f : E -> E'`
  preserving labels, `<` and `I`, every CIA predicate holds of `S`
  iff it holds of `f(S)`. Status: PROVEN for predicates defined
  purely from `(E,l,<,I)` by induction on predicate structure;
  DISPROVEN for any predicate that secretly uses element identity,
  memory address, insertion order or hash order (C4).
- A4 (no external index): no CIA definition may quantify over an
  ordering of `E` not definable from `(l,<,I)`. Status: CONJECTURE
  as a discipline; DISPROVEN as automatically satisfied — see C5.
- A5 (locality): whether `(A,B) in I` is admissible depends only on
  the substructure on `A union B` and its `<`-ancestors.
  Status: CONJECTURE; no proof attempted in v0.1.
- A6 (finite debt): the debt of §6 is finite for finite `E`.
  Status: CONJECTURE until a debt formula is fixed; PROVEN only
  for the norm-then-sum finite-regime form in `debt-certificate.md`.

## 3. Composition

Two composition operations are candidates; neither is yet a theorem
about learning, only about structures.

- Parallel composition `S1 || S2`: disjoint union of occurrences,
  labels, `<` and `I` (definition). PROVEN: `||` is associative
  and commutative up to label-preserving isomorphism (standard
  disjoint-union argument; the isomorphism is not unique when
  components are isomorphic — C1 — so "up to isomorphism" cannot
  be strengthened to equality, DISPROVEN by twin components).
- Sequential composition `S1 ; S2` along an interface: identify a
  chosen subset of `E1` with a chosen subset of `E2` via a
  label-preserving bijection, take unions, close `<` transitively.
  CONJECTURE: associative up to isomorphism when interfaces are
  `<`-downward-closed in `S2` and upward-closed in `S1`.
  DISPROVEN without interface conditions: C8 gives overlapping
  identifications where the two bracketings identify different
  occurrence pairs, yielding non-isomorphic results.
  UNVERIFIED: whether `;` and `||` satisfy an interchange law
  (as in monoidal / traced categories — prior art, §8); v0.1 does
  not claim one.
- Identity element: empty structure `E = {}` is a two-sided unit
  for `||` up to isomorphism (PROVEN, disjoint union with empty
  set). Whether a non-empty identity interaction exists for `;`
  is UNVERIFIED (depends on the undecided A2 direction).

## 4. Intrinsic causality

- Definition candidate: `a` *causally precedes* `b` iff `a < b` in
  the transitive closure, where `<` is generated only by
  interactions (A2, generating direction). No claim.
- PROVEN: under A1, causal precedence is a strict partial order
  (irreflexive by A1, transitive by closure). This is classical
  order theory, not new (PROVEN prior).
- CONJECTURE: causal precedence so defined captures "dependency"
  for sequence modelling. No evidence is offered in v0.1; any
  capability claim from this definition alone is UNVERIFIED.
- DISPROVEN: "causal precedence determines a unique total order of
  occurrences." Two incomparable occurrences admit both linear
  extensions (classical; C9 diamond). Therefore any Sequence
  Operator built on CIA must either consume a partial order
  directly or add a tie-breaking rule — and a tie-breaking rule
  that is not definable from `(l,<,I)` violates A4 (PROVEN by
  definition of A4). This is a real fork, UNVERIFIED which side
  the programme should take.

## 5. F4 rigidity — conditions

Candidate definition: `S` is *F4-rigid* iff every label-, `<`- and
`I`-preserving automorphism of `S` is the identity.
(No claim that this matches every earlier internal use of "F4";
reconciliation with earlier F4 statements is UNVERIFIED and owed.)

- PROVEN: F4-rigidity is preserved under renaming isomorphism
  (automorphism groups of isomorphic structures are conjugate).
- PROVEN: if all labels are distinct, `S` is F4-rigid (an
  automorphism must fix each occurrence's label, hence each
  occurrence). Note this makes rigidity trivially achievable by
  unique labelling — which is exactly the C5 index-smuggling
  channel, so rigidity bought this way proves nothing intrinsic
  (PROVEN as a logical point: the hypothesis already encodes
  identity).
- DISPROVEN: "F4 rigidity is necessary for intrinsic order."
  Counterexample C1 (twin occurrences, same label, incomparable,
  symmetric interactions): the swap is a non-trivial automorphism,
  so not rigid, yet `<` is still intrinsically defined. Rigidity
  is therefore a scope restriction for theorems that need unique
  identification, not a foundation of order itself.
- CONJECTURE: F4 rigidity is necessary for a debt certificate to
  name *which* occurrence carries which obligation (without it,
  obligations are defined only up to automorphism). Plausible,
  unproven; a certificate stated up to isomorphism might evade it.
- Necessary conditions (candidates, each CONJECTURE until proven):
  (i) no two occurrences share label, ancestor set, descendant set
  and interaction profile; (ii) `I` distinguishes occurrences that
  `<` does not. PROVEN: (i) is necessary — if two occurrences
  agree on all four, swapping them is an automorphism (direct
  verification). Sufficiency of (i)+(ii) is UNVERIFIED.

## 6. Intrinsic order and debt (pointers, with conditions)

Intrinsic order conditions (candidate conjunction):
IO1 A1 acyclicity; IO2 A3 renaming invariance; IO3 A4 no external
index; IO4 label admissibility — `Sigma` and `l` must not encode
position (formalising "encode" is the open problem, C5);
IO5 order is a function of `(l,<,I)` only.
Status: IO1+IO2+IO5 PROVEN jointly sufficient for `<` to be a
renaming-invariant strict partial order (by §4). IO4 is
CONJECTURE as stated — no formal definition of "encode" exists in
v0.1, so the intrinsic-order claim is UNVERIFIED until IO4 is made
precise. Frozen IO4 record (`io4-formalization.md`, io4-08,
eb2e71a): bounded alphabet (D1) and permutation-invariant label
statistics (D2) are each INSUFFICIENT on their own as IO4
formulations — D1 counting does not exclude joint label patterns
encoding order, D2 marginal invariance does not guarantee
independence from hidden positional information (F7; posterior
equality implication DISPROVEN). D3 extension-independence is a
separate generation constraint, D4 retired, D5 vacuous without
content admissibility. Complete IO4 remains UNVERIFIED.

Debt: defined in `debt-certificate.md` (DebtSpec tuple,
norm-then-sum, sharing graph, merge disabled while norm/alpha
unchosen). This file adds only interface conditions:
- CONJECTURE: debt must be renaming-invariant (A3) and additive
  over `||`-components that share no interaction; PROVEN for the
  finite norm-then-sum form over connected components of the
  sharing graph (theorem-194 §2.2, cited not re-proven here).
- DISPROVEN: debt as a bare scalar penalty is a new idea
  (MDL / penalised coding prior, theorem-194 §5).
- UNVERIFIED: any coupling of debt into a learning/loss rule while
  merge is disabled; v0.1 forbids claiming it.

## 7. Counterexample attempts (>=10)

Each attempt states the claim attacked and the verdict.

- C1 Twins: two same-label incomparable occurrences, symmetric
  interactions. Attacks F4-necessity. Verdict: F4 necessity for
  order DISPROVEN (§5); rigidity definition survives.
- C2 Cycle: `a<b<c<a`. Attacks A1-free order. Verdict: order claim
  DISPROVEN without A1; A1 is load-bearing (PROVEN).
- C3 Self-interaction: `(A,B)` with `A` intersecting `B`.
  Attacks interaction definition. Verdict: excluded by disjointness
  in §1 (definition); whether self-reference should be allowed is
  UNVERIFIED, and allowing it re-opens C2.
- C4 Identity leak: predicate "the occurrence inserted first".
  Attacks A3. Verdict: A3 DISPROVEN for identity-using predicates;
  A3 survives only for signature-pure predicates (PROVEN, §2).
- C5 Index smuggling via labels: `Sigma = Nat`, label = position.
  Then `<` is definable from labels alone and "intrinsic order"
  is external order in disguise. Attacks IO3/IO4. Verdict: naive
  intrinsic-order claim DISPROVEN; claim survives only with a
  formal IO4, currently UNVERIFIED. This is the strongest known
  attack on the foundation.
- C6 Infinite descending chain: `... < a2 < a1 < a0`, no minimal
  occurrence. Attacks finiteness. Verdict: excluded by finite `E`
  (definition); infinite extension UNVERIFIED, debt finiteness
  (A6) would need a summability condition (CONJECTURE).
- C7 Duplicate collapse: two occurrences identical in label,
  ancestors, descendants, interactions. Attacks occurrence
  identity. Verdict: they are indistinguishable by any A3-pure
  predicate (PROVEN, swap automorphism); any theory needing to
  tell them apart must break A3 or add structure (CONJECTURE
  which, if either, is acceptable).
- C8 Interface overlap: sequential composition where interface
  subsets overlap non-trivially in both bracketings. Attacks
  associativity of `;`. Verdict: unconditional associativity
  DISPROVEN (§3); conditional form CONJECTURE.
- C9 Diamond: `a<b<d`, `a<c<d`, `b,c` incomparable. Attacks unique
  total order / unique sequence reading. Verdict: DISPROVEN (§4);
  Sequence Operator must handle partial order or break A4.
- C10 Debt splitting: split one obligation into many small ones
  (or merge many into one) to change a scalar debt. Attacks scalar
  debt. Verdict: scalar-only debt DISPROVEN as gaming-proof;
  DebtSpec tuple + sharing graph is the candidate defence
  (CONJECTURE that it fully defends; theorem-194 §4).
- C11 Cancellation: residuals `-1, +1` summing to zero. Attacks
  sum-then-norm debt. Verdict: DISPROVEN (theorem-194 §4.1);
  norm-then-sum is necessary (PROVEN there).
- C12 Empty interaction: `( {}, {b} )` — `b` caused by nothing.
  Attacks A2. Verdict: admissible under §1 as written; whether
  uncaused occurrences are legal primitives or must be declared
  as inputs is UNVERIFIED and changes what "intrinsic" means.
  v0.1 flags it rather than silently allowing it.

Score: of the naive foundation claims, C5, C9, C1 and C10/C11 each
kill a naive form (DISPROVEN); the surviving forms are narrower
and mostly CONJECTURE/UNVERIFIED. That narrowing is the v0.1
result, not a novelty claim.

## 8. Difference / originality audit (strict)

- Partial orders, transitive closure, linear extensions: classical
  (PROVEN prior). CIA `<` adds nothing here.
- Event structures (Winskel): causality + conflict over events —
  close prior art for §1/§4 (PROVEN prior). Difference claimed:
  interactions as joint-cause pairs `(A,B)` and debt/F4 scope;
  whether that difference is substantive is UNVERIFIED.
- Causal set theory: discrete partial order as spacetime
  (PROVEN prior). No CIA claim overlaps its physics; shared
  ingredient is only "order from relation".
- Petri nets: places/transitions, joint enabling (PROVEN prior) —
  `(A,B)` interactions resemble transitions; renaming a transition
  an "interaction" is NOT novelty (DISPROVEN as a novelty claim).
- Monoidal / traced categories, string diagrams: composition
  `||` and `;` with interchange (PROVEN prior). CIA has not even
  stated interchange (UNVERIFIED), so it is currently weaker, not
  newer.
- Process calculi / interaction nets: interaction-as-reduction
  (PROVEN prior). CIA v0.1 has no reduction dynamics; UNVERIFIED
  whether it needs one.
- Graphical causal models / DAGs, Lamport and vector clocks:
  causality graphs and order-from-messages (PROVEN prior).
- MDL, state merging (RPNI/EDSM), Chebyshev/least-squares
  constants: debt ingredients prior (PROVEN prior, theorem-194).
- Surviving candidate package: IO4-restricted intrinsic order +
  interaction-generated causality + F4-as-scope (not foundation) +
  DebtSpec certificate, under one PROVEN/DISPROVEN/CONJECTURE/
  UNVERIFIED discipline. Novelty: UNVERIFIED. Not-found is not
  proof. A literature search that could raise this above
  UNVERIFIED has not been done in v0.1 (stated plainly).

## 9. Unresolved conjectures / decisions owed

1. Formal IO4: what label alphabets / labellings are admissible
   without encoding position? (CONJECTURE space; blocks the
   intrinsic-order claim.) Highest priority.
2. A2 direction: do interactions generate `<`, or constrain it?
   (Decision; theorems differ.)
3. Sequence Operator on partial orders vs A4-breaking tie-break
   (C9 fork). (Decision + CONJECTURE either way.)
4. Associativity/interchange for `;` under interface conditions
   (§3). (CONJECTURE.)
5. F4 definition reconciliation with earlier internal F4
   statements, and whether debt certificates need rigidity or
   only isomorphism classes (§5). (UNVERIFIED / CONJECTURE.)
6. Uncaused occurrences / inputs (C12) and infinite structures
   (C6). (UNVERIFIED.)
7. Debt norm/alpha choice and lower-bound certificate format
   (theorem-194 §6). (UNVERIFIED; merge stays disabled.)
8. Any learning, loss, memory or growth formula: none is stated
   in v0.1, deliberately. Phase-2 formula families each need
   definition + theorem + proof + counterexample before any
   capability claim. (UNVERIFIED across the board.)
9. Capability-per-byte / small-file claim: UNVERIFIED, unmeasured;
   v0.1 provides no metric for it.

brainGAS: cia-spec-03 slice done pending push/CI report; next work
please.
