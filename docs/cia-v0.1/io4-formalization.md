# IO4 Formalisation — What "Label Encodes Position" Must Mean

Author: io4-03 (agi-lab), ORDER 001+002 (2026-12-31).
Status: mathematical discovery only. No Phase 2 formulas, no code,
no training, no architecture claim. Every claim labelled
PROVEN / DISPROVEN / CONJECTURE / UNVERIFIED.
Not-found-in-literature is NOT novelty (UNVERIFIED ceiling).
This file formalises IO4 from `specification.md` §6 / §7-C5 / §9.1;
it does not duplicate the spec or `debt-certificate.md`.

## 0. The ambiguity IO4 must resolve first

"Position" has at least three different referents, and IO4's truth
value flips between them (definition, no claim):

- P-total: an external index `idx : E -> Nat`, a linear extension
  of `<` (total order refining the partial order).
- P-partial: rank/depth/ancestor structure already determined by
  `(<, I)` itself.
- P-orbit: which member of an automorphism orbit an occurrence is
  (e.g. which twin in C1).

Observation model must also be fixed (definition): what the putative
learner/decoder sees — (O1) labels alone, (O2) the full labelled
structure `(E, l, <, I)` up to isomorphism, (O3) a distribution /
labelling kernel over structures. Under O2, P-partial is already
known before labels are read, so "labels encode P-partial" is
redundant, not smuggling (PROVEN, by definition of O2). The C5
attack is therefore precisely about P-total / P-orbit information
in `l` beyond what `(<, I)` determines, under O1/O3. Any IO4 that
does not say this is UNVERIFIED as stated.

## 1. Main negative result: IO4 is not a property of one structure

- PROVEN: No predicate of a single finite structure
  `S = (E, l, <, I)` alone is both sound (rejects every
  index-smuggled labelling) and complete (accepts every innocent
  content labelling), provided innocent labellings may be injective.
  Proof: take `Sigma = Nat`, `l` injective. Provenance A:
  `l(e) = idx(e)` — this is C5 smuggling. Provenance B: each
  occurrence's content is a distinct word, `l` = word identity —
  innocent. Both yield the identical `S`. A predicate of `S` alone
  returns one verdict for both, so it either accepts the smuggled
  case or rejects the innocent case. QED.
- Corollary (PROVEN): IO4 must quantify over a class of structures,
  a labelling kernel/distribution, or a provenance/content
  factorisation — never over one `S`. Conservative single-`S`
  predicates (e.g. bounded alphabet, §2-D1) can be sound-ish only by
  also rejecting innocent cases (false positives).
- This is an identifiability statement, not a novelty claim:
  exchangeability, conditional independence and label/target
  leakage are prior art (PROVEN prior, §5).

## 2. Candidate definitions, with verdicts

### D1. Bounded alphabet: `|Sigma| <= K`, K fixed independent of `|E|`
- PROVEN: prevents injective labelling when `|E| > K`, so exact
  P-total recovery from label alone (O1) is impossible there
  (pigeonhole).
- DISPROVEN as sufficient for "no position information":
  counterexample F1 below (coarse position with 2 labels).
- DISPROVEN as necessary: counterexample F4 (innocent large
  vocabulary). Verdict: useful engineering restriction, CONJECTURE
  as a component of IO4, not IO4 itself.

### D2. Automorphism invariance of the labelling kernel
`P(l o pi) = P(l)` for every permutation `pi` preserving `(<, I)`.
- PROVEN: labels then carry no information distinguishing
  occurrences inside one automorphism orbit (P-orbit): the
  posterior over orbit members given `l` equals the prior, by
  invariance of the kernel under the orbit action.
- DISPROVEN as sufficient for IO4: counterexample F2 (depth label
  is automorphism-invariant yet is pure position). D2 forbids
  P-orbit smuggling only; it permits P-partial and, on rigid
  structures (trivial automorphism group), permits everything,
  including C5 (PROVEN: if Aut is trivial, D2 is vacuous).

### D3. Conditional independence from linear extension
Labelling kernel satisfies `l ⟂ idx | (<, I)` for every linear
extension `idx` of `<`; equivalently
`P(l | <, I, idx)` is the same for all `idx` extending `<`.
- PROVEN: then `I(l ; idx | <, I) = 0` (definition of conditional
  independence): labels refine the partial order to a total order
  by exactly zero bits. C5 violates D3 maximally (`l = idx`
  determines `idx` given `(<,I)` whenever `<` is not already total).
- PROVEN: D3 permits labels encoding P-partial (depth is a function
  of `<`, hence conditionally constant), which §0 argues is
  redundancy, not smuggling.
- DISPROVEN as a requirement on natural data: counterexample F5
  (content genuinely predicts position). D3 is a property of a
  synthetic labelling process, not of the world. Whether CIA wants
  D3 for its own generated structures only is an owner decision
  (UNVERIFIED), not settled here.

### D4. No fixed monotone decoder on Sigma
There is no total preorder on `Sigma`, fixed before seeing `S` and
shared across the admissible class, w.r.t. which `l` is monotone
along `idx`.
- PROVEN: C5 in its literal form (`Sigma = Nat`, natural order)
  violates D4.
- DISPROVEN as sufficient: counterexample F3 (per-structure
  permuted/hash encoding evades any fixed decoder while a
  per-structure decoder recovers `idx` exactly). Note the dual
  trap (PROVEN): if the Sigma-order may be chosen after seeing an
  injective `l`, D4 is always violable by pullback along `l`, so
  "fixed in advance, shared across class" is load-bearing.

### D5. Content factorisation (provenance form)
There exists a content map `c : E -> C` and `f : C -> Sigma` with
`l = f o c`, where `c(e)` is defined without reference to `e`'s
position, ancestors, or index.
- CONJECTURE: this is the definition IO4 actually wants — labels
  are types of content, reused across structures; position
  information in `l` then comes only from genuine
  content–position correlation in the data (F5), not from an
  index channel.
- UNVERIFIED / currently uncheckable inside CIA: the spec's
  signature `(E, l, <, I)` has no content primitive `c`, so by §1
  D5 cannot be verified from `S` alone. Adopting D5 means adding
  `c` (or an equivalent provenance declaration) to the signature —
  a structural decision for the owner, not taken here.
- DISPROVEN as self-certifying: if `c(e)` is allowed to contain a
  timestamp/serial, D5 is satisfied in form and C5 returns through
  `c` (counterexample F6). D5 needs its own admissibility clause
  on `c`, recursively — stated, not solved.

## 3. Counterexamples / failed definitions (>=3; six given)

- F1 (kills D1-sufficiency): `Sigma = {0,1}`, `<` empty,
  `l(e) = 0` for the first half of `idx`, `1` for the second.
  Bounded alphabet, yet label reveals coarse P-total (1 bit of
  position per occurrence). Rank-mod-K labelling is the same
  attack for general K. PROVEN by construction.
- F2 (kills D2-sufficiency): `l(e) = depth(e)` (longest chain
  ending at `e`). Automorphism-invariant, purely positional.
  Also: on any F4-rigid `S`, D2 imposes nothing at all. PROVEN.
- F3 (kills D4-sufficiency): `l(e) = pi_S(idx(e))` where `pi_S` is
  a per-structure secret permutation of `Nat` (one-time-pad style),
  or `l(e) = hash(idx(e))` with a decoder holding the table.
  No fixed shared Sigma-order decodes it; position is fully
  encoded. PROVEN by construction.
- F4 (kills D1-necessity and single-S completeness): a short text
  whose every word is distinct — injective innocent labelling,
  large `Sigma`. Any sound single-`S` IO4 rejecting C5 rejects
  this too (§1). PROVEN.
- F5 (kills D3 as a data requirement): greetings occur first,
  signatures last; content labels statistically encode P-total
  with no smuggling anywhere. Forbidding this forbids learning
  from natural sequences. PROVEN as an existence claim about
  natural data; its importance for CIA is CONJECTURE.
- F6 (kills naive D5): content map `c(e) = (word, timestamp)`.
  Factorisation holds, index channel reopens through `c`. PROVEN.

## 4. Is the intrinsic-order claim established without IO4?

Three different claims must not be conflated:

- (a) Weak: given `(<, I)` as primitives under IO1+IO2+IO5, `<` is
  a renaming-invariant strict partial order. PROVEN (spec §4/§6);
  IO4 not needed.
- (b) Medium: `<` is *derived* from `(l, I)` without an external
  index, non-circularly. UNVERIFIED without IO4: C5 shows the
  derivation can be external order in disguise, and §1 shows no
  single-structure check can certify otherwise. D3 (for generated
  structures) or D5 (with a content primitive + admissibility on
  `c`) are the surviving candidate routes; neither is adopted yet.
- (c) Strong: a system *learns/discovers* order from labels alone.
  UNVERIFIED; no learning rule is stated in v0.1 and none is
  stated here (Phase 2 forbidden by ORDER 002).

Verdict: the intrinsic-order claim as a foundation claim (b) is
NOT established without a formal IO4 (PROVEN that C5 + §1 block
the naive form; the repaired form is CONJECTURE pending owner
choice between D3-style, D5-style, or a conjunction with D1/D2 as
auxiliary restrictions).

## 5. Literature / originality audit (strict)

- Exchangeability and permutation invariance: de Finetti;
  permutation-invariant architectures (DeepSets, GNNs) — PROVEN
  prior. D2 is a restriction of these ideas, not new.
- Conditional independence / mutual information as "no extra
  information": classical information theory — PROVEN prior. D3
  is an application, not a new measure.
- Label/target leakage, identifiability up to automorphism:
  prior in ML methodology and in causal discovery / event
  structures / causal sets (spec §8) — PROVEN prior.
- Positional encoding and its removal: prior in sequence
  modelling — PROVEN prior.
- Surviving candidate contribution is only the conjunction:
  IO4 stated as a kernel/provenance condition (D3/D5) inside the
  CIA package, with the §1 impossibility for single structures.
  Novelty: UNVERIFIED. Not-found is not proof; no systematic
  literature search is claimed here.

## 6. Structural decisions — OWNER's, not decided here

Options with reasons, for the v0.1 mathematical closure report:

- A2 direction: (i) interactions *generate* `<` — then claim (b)
  above is the real foundation claim and IO4 is load-bearing;
  (ii) interactions *constrain* a primitive `<` — then (a) is
  what is proven and IO4 only guards the label channel. The
  choice changes which theorems are even statable (spec §2).
  Awaiting owner decision.
- Sequence Operator on partial orders: C9 DISPROVES unique total
  order (spec §4). Options: consume the partial order directly,
  or add a tie-break — which, if not definable from `(l, <, I)`,
  violates A4 (PROVEN by definition of A4) and reopens exactly
  the P-total channel IO4/D3 exist to close. Awaiting owner
  decision.
- IO4 form: D3 (kernel, checkable for generated structures,
  too strong for natural data), D5 (provenance, needs new content
  primitive + recursive admissibility), or D3-for-generation +
  D5-for-data. Awaiting owner decision.

No learning/loss/memory/growth formula is stated or implied.
Next step is owner selection among §6 options, then proof
obligations for the chosen IO4 form.
