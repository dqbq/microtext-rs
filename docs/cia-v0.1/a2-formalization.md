# A2 Formalization — Interaction-Generated vs Interaction-Constrained Order

Author: a2-01 (agi-lab), ORDER 003 (2026-12-31).
Status: mathematical discovery draft. No code, no training, no
Phase 2 formulas. IO4 is frozen UNVERIFIED
(`io4-formalization.md`, head eb2e71a); this file does not reopen it.
Every claim is labelled PROVEN / DISPROVEN / CONJECTURE / UNVERIFIED.
NEITHER model below is selected. A recommendation with reasons is
given in §7; selection is the owner's.

## 0. Notation (repairing A2 as written)

Specification §2 A2 currently reads: for every `(A,B) in I`, every
`a in A`, `b in B`: "`a < b` or `a` reaches `b` through `<`".
PROVEN (redundancy): if `<` denotes a relation and reachability is
its transitive closure, direct precedence is already a one-step
reachability path, so the disjunction says no more than its second
disjunct. The statement also leaves unclear whether `<` is a
primitive relation or already a transitive closure.

Clean notation, proposed for both files:

- `R` — a primitive binary relation on occurrences `E`
  (not assumed transitive).
- `R+` — transitive closure of `R`; `a precedes b` means
  `(a,b) in R+`. PROVEN: `R subset R+` by definition of closure,
  which is exactly why the old disjunction was redundant.
- `R_I = union over (A,B) in I of (A x B)` — the interaction edge
  relation. PROVEN: well-defined from `I` alone, no order input.
- A1 restated: `R+` is irreflexive (equivalently `R` is acyclic).
  PROVEN: under A1, `R+` is a strict partial order (classical).

The A2 question is then: what is `R`, and how does `R_I` relate
to it?

## 1. The two models

### Model A — interaction-generated order

Definition: `R := R_I`, precedence `:= R_I+`. A2 becomes a
definition, not an axiom. A structure is `(E, l, I)`; order is
derived, never supplied. Admissibility additionally requires A1
for `R_I` (acyclicity), which is now a restriction on `I`.

- PROVEN: precedence is a function of `I` alone; two structures
  with the same `I` have the same precedence (definition).
- PROVEN: empty `I` gives empty precedence — every pair
  incomparable (empty union, empty closure).
- CONJECTURE: this is the reading under which "intrinsic order"
  is strongest: no order information enters except through
  interaction.

### Model B — interaction-constrained order

Definition: a primitive relation `R` is supplied as part of the
structure `(E, l, R, I)`, subject to A1 for `R` and the constraint
`R_I subset R+`. A2 is a genuine axiom restricting admissible
pairs `(R, I)`.

- PROVEN: precedence `R+` can strictly exceed `R_I+` (take `R`
  with an edge no interaction justifies; constraint still holds).
- PROVEN: empty `I` imposes no constraint; `R` may be any acyclic
  relation, including a total order. Order can therefore be
  entirely extrinsic while A2 holds vacuously.
- CONJECTURE: this reading matches systems where order is given
  (e.g. observed time) and interactions must respect it.

PROVEN (models differ): the empty-`I` total-order structure is
admissible in Model B and impossible in Model A. The two models
are not notational variants; they admit different structures.

## 2. Intrinsic order implications

- Model A: PROVEN that precedence carries no information beyond
  `I`. UNVERIFIED whether `I` itself can smuggle an external
  index (an interaction family chosen to encode a total order is
  the exact analogue of C5 for labels; no IO4-style admissibility
  condition for `I` exists yet). Intrinsic order in Model A is
  therefore only as intrinsic as `I` is.
- Model B: DISPROVEN that A2 alone makes order intrinsic: the
  empty-`I` example above has fully extrinsic order satisfying
  every stated axiom. Intrinsic order under Model B needs an
  extra condition (e.g. `R+ = R_I+`, which collapses B into A up
  to closure, or a provenance condition on `R` analogous to D5,
  currently vacuous without admissibility).
- CONJECTURE: under Model A the intrinsic-order claim reduces to
  one admissibility problem (for `I`, plus frozen IO4 for `l`);
  under Model B it is two (for `R` and for `l`, plus `I`).

## 3. Composition implications

Parallel composition `||` (disjoint union):
- PROVEN both models: `R_I` of a disjoint union is the disjoint
  union of the `R_I`s; no cross-component precedence arises in
  Model A. In Model B cross-component precedence can exist via
  primitive `R` even with no cross interaction — PROVEN by the
  same empty-`I` construction on two components. So `||` is
  order-separating in A, not necessarily in B.

Sequential composition `;` (interface identification, spec §3):
- Model A: PROVEN that identifying interface occurrences unions
  the interaction families, so precedence of the composite is
  `R_{I1 union I2}+` after identification; new precedence pairs
  can appear that neither component had (path through the
  interface). CONJECTURE: associativity up to isomorphism under
  the spec's downward/upward-closed interface conditions
  (unchanged from spec §3, still unproven).
- Model B: the constraint `R_I subset R+` must be rechecked after
  identification; PROVEN that identification can create a cycle
  in `R+` from two acyclic components (identify `x1~y2`, `y1~x2`
  with `x1 precedes y1`, `x2 precedes y2`), violating A1 although
  each component satisfied A1+A2. Model A has the same cycle
  risk through `R_I` (see §5), so neither model makes `;`
  unconditionally safe: DISPROVEN for both without interface
  conditions (spec C8 already shows bracket-dependence).

Identity for `;`: UNVERIFIED in both models (spec §3); Model A at
least fixes what an identity's `I` must generate (nothing), while
Model B leaves its primitive `R` unconstrained by A2. CONJECTURE:
identity existence is easier to state, not yet easier to prove,
under A.

## 4. Meaning of interaction; IO4/D3, F4, debt interfaces

Meaning:
- Model A: an interaction `(A,B)` *is* a precedence-generating
  act; dependency and order are the same fact. CONJECTURE: this
  matches "causal interaction" as the primitive of CIA.
- Model B: an interaction is a *witness* constrained by a prior
  order; dependency is subordinate to supplied precedence.
  CONJECTURE: closer to scheduling/constraint systems than to a
  foundation for intrinsic order.

IO4 / D3 extension-independence (frozen record):
- PROVEN: D3 quantifies over linear extensions of a given
  precedence; it is statable under both models once precedence
  is fixed. Under Model A the extensions are those of `R_I+`;
  under Model B, of `R+`, which may be fewer (more precedence,
  fewer extensions) for the same `I`.
- CONJECTURE: under Model B, extrinsic precedence shrinks the
  extension set, so D3 becomes easier to satisfy for a reason
  unrelated to label generation — a confound. Under Model A any
  shrinkage is attributable to `I` itself. UNVERIFIED: whether
  this confound matters for any future use of D3; recorded so
  the owner decision sees it.
- IO4 overall remains UNVERIFIED under both models; A2 choice
  does not solve label admissibility. PROVEN by the frozen
  impossibility theorem, whose construction (`I` empty) is
  admissible in Model A and in Model B alike.

F4 rigidity scope (spec: re-scoped as scope restriction):
- UNVERIFIED: F4's operator class is stated over sequences /
  linear extensions; which precedence's extensions (A: `R_I+`,
  B: `R+`) is exactly the A2 fork. No F4 claim is upgraded here.
- CONJECTURE: Model A keeps F4's scope intrinsic to interaction;
  Model B lets supplied order narrow the class, weakening what
  rigidity would certify.

Debt certificate (`debt-certificate.md`):
- PROVEN (interface only): debt definitions there use sharing /
  regime structure, not precedence, so both models type-check
  against the current debt tuple. UNVERIFIED: any coupling of
  debt to precedence (e.g. debt charged per precedence pair)
  would differ by model — under B it could charge for extrinsic
  order; under A only for interaction-generated order. Merge
  remains disabled; no coupling claimed.

## 5. Counterexample attempts

1. Cycle in `R_I` (Model A stress): `I = {({a},{b}), ({b},{a})}`.
   PROVEN: `R_I+` contains `(a,a)`, violating A1; Model A must
   reject this `I` as inadmissible, i.e. not every interaction
   family is a CIA structure. Verdict: restriction is real, not
   vacuous.
2. Empty `I`: PROVEN admissible in both; precedence empty in A,
   arbitrary acyclic in B (§1). Decisive structural difference.
3. Self-interaction `({a},{a}) in I`: PROVEN `(a,a) in R_I`,
   A1 violated in A; in B, constraint forces `(a,a) in R+`,
   contradicting A1 for `R`. Both models reject; no difference.
4. Composition creating cycles: §3 identification example.
   PROVEN possible in both models; interface conditions are
   necessary either way. DISPROVEN: "composition of admissible
   structures is admissible" without conditions, both models.
5. Primitive `R` inconsistent with `I` (Model B only):
   `R = {(b,a)}`, `I = {({a},{b})}`. PROVEN: `R_I = {(a,b)}`
   not subset of `R+ = {(b,a)}`; A2 violated, structure
   inadmissible in B. In A the same `I` simply generates
   `a precedes b`; there is no independent `R` to conflict.
   Verdict: B has an inconsistency mode A cannot express.
6. Smuggled order through `I` (Model A stress): chain
   interactions `({e_i},{e_{i+1}})` generate a total order.
   PROVEN: admissible in A and precedence is total; whether
   this is legitimate causal structure or C5-style smuggling is
   UNVERIFIED — Model A relocates, not eliminates, the
   admissibility problem (now for `I`).
7. Incomparability collapse under B: primitive `R` total, `I`
   empty. PROVEN: no incomparable pairs although no interaction
   justifies any precedence; C9's partial-order content is lost
   by supply, not by derivation. Under A incomparability is
   preserved exactly when interactions do not connect.

## 6. Literature difference audit

Ingredients are prior art; novelty of the conjunction UNVERIFIED.

- Causal sets (Bombelli–Lee–Meyer–Sorkin, PRL 1987): primitive
  partial order, no interaction generating it — structurally
  Model B without the interaction constraint. PROVEN prior.
- Event structures (Winskel, 1980): causality relation primitive,
  configurations derived — Model B-like; conflict is extra
  structure CIA lacks. PROVEN prior.
- Process algebra / Petri nets: transitions generate reachability
  order — Model A-like generation, but with state/token semantics
  CIA does not have. PROVEN prior ingredients.
- Happens-before (Lamport, 1978): order generated by program
  order + message send/receive — a hybrid: part supplied
  (program order), part interaction-generated. PROVEN prior;
  shows A/B is a spectrum in existing systems, and CIA must say
  where it sits rather than assume purity is forced.
- Partial orders / transitive closure / linear extensions:
  classical order theory. PROVEN prior.
- UNVERIFIED: whether either model, conjoined with IO4/D3, F4
  scope and debt certificate under one falsification standard,
  differs from all of the above. Not-found is not novelty.

## 7. Recommendation (selection is the owner's)

CONJECTURE / recommendation: Model A, because (i) it is the only
model under which precedence is intrinsic by construction rather
than by an extra provenance condition that currently does not
exist (D5 vacuous, frozen record); (ii) it removes B's
inconsistency mode (§5.5) and extrinsic-order confounds for D3
and debt (§4); (iii) its cost is explicit and localised: an
admissibility condition for `I` against smuggled total order
(§5.6), analogous to IO4 for labels. Model B remains the right
choice if CIA is meant to model systems with genuinely supplied
order (observed time); that is a question about what CIA
represents, which is the owner's, not derivable from the math
above. UNVERIFIED: that Model A leads to a trainable
architecture; no such claim is made.

## 8. Unresolved

- Admissibility of `I` under Model A (smuggling, §5.6): UNVERIFIED.
- Provenance condition for primitive `R` under Model B: UNVERIFIED,
  same shape as D5.
- Sequential composition associativity, identity, interchange:
  CONJECTURE / UNVERIFIED as in spec §3, both models.
- Sequence Operator consumption of partial orders: ORDER 004,
  after A2 selection. Not decided here.
- Option A/B (D3 vs positional exclusion): owner decision,
  unchanged by this file.
