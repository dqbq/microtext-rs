# IO4 Formalisation — What "Label Encodes Position" Must Mean

Author: io4-03 (agi-lab), ORDER 001+002 (2026-12-31).
Correction pass: io4-04 (agi-lab), owner review 2026-12-31.
Targeted correction: io4-05r (agi-lab), D4 retired, D3 scope (F8).
Wording/proof refinement: io4-06 (agi-lab), owner review io4-05r.
Exact obligations: io4-07 (agi-lab), owner review io4-06.
IO4 overall: UNVERIFIED (not PROVEN; not ready for closure).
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

- PROVEN (proof refined io4-06, owner review): No predicate of a
  finished structure `S = (E, l, <, I)` alone is both sound
  (rejects every positional-smuggled labelling) and complete
  (accepts every innocent content labelling), under the
  admissibility assumptions below. Construction with the external
  order chosen independently of the labels (no post-hoc index
  selection; refined io4-07): let `E = {a, b}`, `<` empty,
  `I` empty (not arbitrary, so no interaction can generate
  ordering constraints under a future A2 decision),
  `Sigma = Nat`. FIRST fix two distinct content identities
  `c_a`, `c_b` and a content-to-label mapping `f(c_a) = 0`,
  `f(c_b) = 1`, established independently before any external
  order is chosen. THEN choose the external order independently
  and uniformly from the two possible orders; consider the
  realization `tau0 = (a, b)`. History A (positional
  generation): assign labels using `tau0`, `l(a) = 0`,
  `l(b) = 1`. History B (content generation): assign labels
  using the pre-fixed content identities, `l(a) = f(c_a) = 0`,
  `l(b) = f(c_b) = 1`, without consulting `tau0`; the
  alignment with `tau0` is by coincidence, which is admissible
  (the content mapping was not designed after seeing the
  external index). Both histories produce
  exactly the same observed structure `S = (E, l, <, I)`. A
  predicate of `S` alone returns one verdict for both, so it
  either accepts the positional history or rejects the innocent
  one. QED. (The same argument extends to any finite antichain
  with injective labels.)
  Provenance assumptions, stated explicitly: (i) innocent
  injective content labelling is admissible (distinct contents
  may receive distinct labels, and coincidental alignment with
  an external order does not make it positional); (ii) the
  positional provenance is admissible as an attack (an
  independently established external index may cause the
  labels); (iii) the predicate's only input is the finished
  tuple `S` — no generation history, kernel, or content map is
  observable. Under weaker assumptions (e.g. innocent labellings
  required non-injective) the result need not hold; that is
  exactly the D1 trade-off below.
  This is an identifiability limitation of the finished
  structure, not evidence of new mathematics (owner review).
- Corollary (PROVEN, narrowed io4-06): No predicate of a
  finished structure alone can be both sound and complete for
  provenance-based positional-smuggling detection under the
  stated admissibility assumptions. A stronger distinction
  requires additional observable assumptions, such as generation
  kernels, provenance information, or a restricted admissible
  class. This does not prohibit every useful single-structure
  restriction: D1 (bounded alphabet) imposes a useful structural
  restriction, at the cost of false positives.
- This is an identifiability statement, not a novelty claim:
  exchangeability, conditional independence and label/target
  leakage are prior art (PROVEN prior, §5).

## 2. Candidate definitions, with verdicts

### D1. Bounded alphabet: `|Sigma| <= K`, K fixed independent of `|E|`
- PROVEN (narrowed, io4-04): pigeonhole prevents *injective
  per-occurrence* labelling when `|E| > K` — two occurrences
  share a label. It does NOT by itself prove the complete label
  assignment cannot encode a total order: a decoder may use the
  pattern of labels across several occurrences.
  Observation model, now explicit: decoder observes the full
  assignment `l : E -> Sigma` (O1 per occurrence, jointly), and
  the hidden quantity is a linear extension `idx`. For an
  antichain of `n` occurrences there are `n!` possible linear
  extensions and at most `K^n` label assignments, so exact
  recovery of `idx` from `l` for every extension is impossible
  when `n! > K^n` (counting, PROVEN under this observation
  model) — not merely whenever `n > K`. For `n <= K` injective
  smuggling is possible; for `K < n` with `n! <= K^n` counting
  alone does not rule encoding out.
- DISPROVEN as sufficient for "no position information":
  counterexample F1 below (coarse position with 2 labels).
- DISPROVEN as necessary: counterexample F4 (innocent large
  vocabulary). Verdict: useful engineering restriction, CONJECTURE
  as a component of IO4, not IO4 itself.

### D2. Automorphism invariance of the labelling kernel
`P(l o pi) = P(l)` for every permutation `pi` preserving `(<, I)`.
- CORRECTED (io4-04, owner review): the earlier claim that labels
  then carry no P-orbit information, with posterior equal to
  prior, is NOT justified as written and is withdrawn. Marginal
  symmetry of the label distribution does not imply independence
  from a hidden linear extension. Counterexample F7 below: two
  incomparable occurrences `a, b` with identical structural
  roles; hidden linear extension uniform over a-before-b and
  b-before-a; label `0` to whichever comes first, `1` to
  whichever comes second. Then `P(l(a)=0,l(b)=1) = 1/2` and
  `P(l(a)=1,l(b)=0) = 1/2`, so D2's marginal
  permutation-invariance holds, yet observing `l` reveals the
  hidden linear extension exactly. PROVEN by construction.
  Status (io4-08, owner review): the original implication that
  D2 guarantees posterior equality (posterior equal to prior)
  is DISPROVEN, with F7 as the counterexample. Separately, a
  different posterior theorem under additional probabilistic
  assumptions (precise joint model over extension and labels,
  beyond marginal invariance) may still hold; none is supplied
  here, so that separate claim remains UNVERIFIED.
- DISPROVEN as sufficient for IO4: counterexample F2 (depth label
  is automorphism-invariant yet is pure position).
- CORRECTED final statement (io4-07, owner review; replaces the
  earlier "D2 forbids P-orbit smuggling only", which contradicted
  F7): D2 imposes marginal invariance of the labelling
  distribution under automorphisms. It does not guarantee
  independence from hidden positional information, either
  P-orbit or P-total (F7 is the decisive counterexample: D2
  holds, yet labels reveal which occurrence came first). On
  rigid structures (trivial automorphism group) its invariance
  condition is vacuous and permits everything, including C5
  (PROVEN).

### D3. Conditional independence from linear extension
Formalisation (io4-04): fix a structure skeleton `(<, I)` on a
finite set `E`. A *labelling kernel* `K_S` is a map assigning to
each linear extension `tau` of `<` a probability distribution
`K_S(. | tau)` over labellings `l : E -> Sigma`. D3 is the
kernel-equality condition

  `K_S(l | tau) = K_S(l | tau')` for every labelling `l` and
  every pair of linear extensions `tau, tau'` of `<`.

- PROVEN: given any probability distribution over linear
  extensions `Tau` and the joint model `Tau ~ P_Tau`,
  `L | Tau=tau ~ K_S(. | tau)`, kernel equality implies
  conditional independence `L ⟂ Tau | (<, I)`, i.e.
  `I(L ; Tau | <, I) = 0` in the standard setting. Precisely
  (io4-06, owner review): under the specified probability
  distribution over linear extensions, the generated labels have
  zero mutual information with the sampled extension. This does
  not establish that labels cannot encode or coincide with some
  fixed linear extension (see F8). C5 violates D3's kernel
  equality (`l = idx` determines `idx` given `(<,I)` whenever
  `<` is not already total). The stronger phrase "violates D3
  maximally", i.e. maximum mutual information
  `I(L ; Tau) = H(Tau)`, holds only under explicit probability
  assumptions: the deterministic rank labelling uniquely
  identifies every linear extension, and the sampled extension
  `Tau` has full support over all linear extensions. Without
  those assumptions, only kernel-equality violation is claimed
  (io4-08, owner review).
- Distinction (PROVEN, by definition): kernel equality for
  *every* extension is stronger than conditional independence
  under one particular distribution `P_Tau`. The latter is
  distribution-dependent and says nothing about extensions with
  `P_Tau`-probability zero; a kernel could leak position exactly
  on a zero-probability extension while `I(L;Tau|<,I)=0` holds.
  D3 as adopted here is the every-extension kernel condition.
- Scope (owner review): D3 is an operational restriction on a
  generation process (how labels are produced), not a test that
  can determine whether an observed natural dataset contains
  genuine content–position correlations. By §1 no such test on
  finished structures exists in general.
- Scope counterexample F8 (io4-05r, PROVEN by construction):
  D3 does not imply "the labels are not position-shaped", and
  must not be paraphrased that way. (i) Constant kernel: `E =
  {a, b}`, `<` empty, `Sigma = Nat`, `l0(a) = 0`, `l0(b) = 1`,
  and `K_S(. | tau) = delta_{l0}` for both linear extensions
  `tau`. Kernel equality holds exactly, so D3 is satisfied,
  yet the finished labelling `l0` is literally the index
  labelling of the extension `a` before `b`, and sorting by
  label recovers that fixed total order. What D3 excludes is
  only *dependence of the generation distribution on the
  chosen extension* (here there is none, so `I(L ; Tau) = 0`
  still holds); it does not forbid a constant, index-shaped
  labelling, and the same observed `l0` is compatible with a
  smuggled provenance (§1), so D3 cannot certify an observed
  labelling innocent. (ii) Fixed-order skeleton: if `<` is
  already total, there is exactly one linear extension, kernel
  equality is vacuous, and `K_S(. | tau) = delta_{idx}`
  satisfies D3 while `l = idx` literally. There the index is
  already determined by `<` itself (P-partial, §0), so this is
  redundancy rather than extra P-total information — but it
  shows D3's content depends entirely on what `<` leaves
  open. Conclusion: any restriction drawn from D3 is a
  *generation restriction only* — a constraint on how labels
  are produced relative to the choice of extension — never a
  property testable on, or certifiable from, a finished
  structure or dataset.
- PROVEN: D3 permits labels encoding P-partial (depth is a function
  of `<`, hence conditionally constant), which §0 argues is
  redundancy, not smuggling.
- CONJECTURE against D3 as a requirement on natural data:
  illustrative F5 (content may genuinely predict position;
  not a proved counterexample). D3 is a property of a
  synthetic labelling process, not of the world. Whether CIA wants
  D3 for its own generated structures only is an owner decision
  (UNVERIFIED), not settled here.
- Naming/scope (io4-06, owner review): D3 is recorded as a
  separate established-scope candidate, the
  *extension-independence condition*: a precise constraint on
  how labels are generated relative to a sampled linear
  extension. It is NOT declared the complete IO4 definition.
  D5 (provenance/content factorisation) stays open; it is also
  NOT declared complete IO4. Owner decision between objectives:
  Option A, generation independence (adopt D3 as generation
  constraint; limitation: does not certify finished labels free
  of positional patterns) vs Option B, positional information
  exclusion (labels cannot communicate an external positional
  index, including fixed/hidden encodings; D3 alone cannot
  establish this, D5 needs a formal provenance/content
  admissibility theory, and §1 limits verification).

### D4. No fixed monotone decoder on Sigma — RETIRED (io4-05r)
As originally stated: there is no total preorder on `Sigma`,
fixed before seeing `S` and shared across the admissible class,
w.r.t. which `l` is monotone along `idx`.
- DISPROVEN as stated — indiscrete-preorder defect (PROVEN):
  the indiscrete relation `x <= y` for all `x, y in Sigma` is a
  total preorder (reflexive, transitive, total), it can be
  fixed in advance and shared across any class, and *every*
  labelling `l` is monotone w.r.t. it, since the conclusion
  `l(e) <= l(e')` is always true. So the stated D4 is
  satisfied by no labelling at all: it rejects innocent and
  smuggled labellings alike and distinguishes nothing. The
  defect is that mere monotonicity w.r.t. some preorder does
  not express decodability — the indiscrete preorder's single
  equivalence class carries no order information, so sorting
  by it recovers nothing.
- The syntactic repair is known but does not salvage D4 as
  IO4 (PROVEN limitations): require a total *order*
  (antisymmetric), or strict monotonicity
  `idx(e) < idx(e') => l(e) <_Sigma l(e')` for the strict part
  of the preorder (empty for the indiscrete preorder, so the
  trivial witness is excluded when `|E| >= 2`). Even repaired,
  D4 remains DISPROVEN as sufficient by F3 (per-structure
  permuted/hash encoding evades any fixed decoder while a
  per-structure decoder recovers `idx` exactly), and it
  rejects innocent labellings that happen to be monotone in
  the fixed Sigma-order (false positives, §1). Note also the
  dual trap (PROVEN): if the Sigma-order may be chosen after
  seeing an injective `l`, a monotone order can always be
  constructed after observing injective `l`, so "fixed in
  advance, shared across
  class" is load-bearing and itself needs a class-level
  quantifier discipline D4 never supplied.
- Verdict (io4-05r): D4 is RETIRED as a candidate definition
  of IO4, not repaired into one. Why retirement rather than
  repair: the indiscrete defect shows the statement never
  expressed its intent, and the repaired statement still
  fails on both sides (F3 evasion; innocent monotone false
  positives), so keeping it as a candidate would overstate
  it. What survives is only a diagnostic: literal C5
  (`Sigma = Nat`, natural order, `l = idx` strictly monotone)
  is detectable by the repaired strict-monotonicity check
  (PROVEN), which may serve as an auxiliary literal-attack
  detector alongside a real IO4 form (D3/D5), never as IO4
  itself.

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
- VACUOUS without admissibility constraints (io4-07, owner
  review; PROVEN by trivial factorisation): take `C = Sigma`,
  `c(e) = l(e)`, `f = id`. Then `l = f o c` holds for EVERY
  labelling, including an entirely position-encoded one. The
  factorisation condition alone therefore places no restriction
  on the label-generation process; F6 (timestamp smuggling) is
  only one instance of this more fundamental defect. To make D5
  meaningful, an admissibility theory must specify: (1) an
  independently established content domain `C`; (2) how content
  identities are assigned before, or independently of,
  positional information; (3) whether the same content identity
  must retain its meaning across different structures; (4) what
  evidence establishes that the content map was not constructed
  from the labels or the positional index. Limitation (PROVEN,
  §1): these provenance requirements cannot generally be
  verified from the finished CIA tuple alone. Verdict: D5 is not
  merely unfinished; its current factorisation condition is
  mathematically vacuous without additional admissibility
  requirements. D5 stays open.

## 3. Counterexamples / failed definitions (>=3; eight given)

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
- F5 (motivates against D3 as a data requirement):
  ILLUSTRATIVE example only (corrected io4-04; earlier PROVEN
  existence claim about natural data withdrawn as overclaimed):
  greetings occurring first and signatures last would be content
  labels statistically encoding P-total with no smuggling. The
  example demonstrates a plausible situation; it proves neither
  an empirical claim about natural data nor that such a
  correlation arose without positional leakage. Its importance
  for CIA is CONJECTURE. A PROVEN version would need a precise
  probability/causal model and a proved existence claim inside
  that model; not supplied here.
- F7 (kills D2's posterior claim, owner review): two
  incomparable occurrences `a, b`, identical structural roles,
  hidden linear extension uniform over a-before-b / b-before-a,
  label `0` to the first and `1` to the second. Label
  distribution is symmetric (`1/2`, `1/2`), satisfying D2
  marginal invariance, yet labels reveal the hidden extension
  exactly. PROVEN by construction. Marginal symmetry does not
  imply independence from a hidden linear extension.
- F6 (kills naive D5): content map `c(e) = (word, timestamp)`.
  Factorisation holds, index channel reopens through `c`. PROVEN.
- F8 (bounds D3's scope, io4-05r): constant kernel
  `K_S(. | tau) = delta_{l0}` with `l0(a) = 0`, `l0(b) = 1` on
  the two-element antichain satisfies D3 exactly while the
  finished labelling is index-shaped for one extension; and on
  an already-total `<`, `K_S(. | tau) = delta_{idx}` satisfies
  D3 vacuously while `l = idx` literally. PROVEN by
  construction (full statement in §2-D3). D3 is a generation
  restriction only; it neither forbids position-shaped labels
  nor certifies an observed labelling.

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

- Exchangeability and permutation invariance: de Finetti's
  theorem on exchangeable sequences (de Finetti, 1931;
  standard statement e.g. Kallenberg, *Probabilistic
  Symmetries and Invariance Principles*, Springer, 2005) —
  PROVEN prior. Permutation-invariant/equivariant architectures:
  Zaheer et al., "Deep Sets", NeurIPS 2017 (permutation-invariant
  functions and permutation-equivariant models); graph neural
  networks likewise. D2 is a restriction of these ideas, not new.
  These establish permutation symmetry/exchangeability are not
  new ingredients; they do not establish whether the IO4/CIA
  combination is novel (UNVERIFIED).
- Conditional independence / mutual information as "no extra
  information": classical information theory (Shannon, 1948;
  Cover & Thomas, *Elements of Information Theory*, 2nd ed.,
  2006, ch. 2: zero conditional mutual information iff
  conditional independence in the standard setting) — PROVEN
  prior. D3 is an application, not a new measure.
- Label/target leakage, identifiability up to automorphism:
  prior in ML methodology and in causal discovery (Spirtes,
  Glymour & Scheines, *Causation, Prediction, and Search*,
  2nd ed., 2000; Pearl, *Causality*, 2nd ed., 2009), event
  structures (Winskel, 1980) and causal sets (Bombelli, Lee,
  Meyer & Sorkin, *Phys. Rev. Lett.* 59, 1987) (spec §8) —
  PROVEN prior.
- Positional encoding and its removal: prior in sequence
  modelling (Vaswani et al., "Attention Is All You Need",
  NeurIPS 2017, for positional encoding itself) — PROVEN prior.
- Surviving candidate contribution is only the conjunction:
  IO4 stated as a kernel/provenance condition (D3/D5) inside the
  CIA package, with the §1 impossibility for single structures.
  Novelty: UNVERIFIED. Not-found is not proof; no systematic
  literature search is claimed here.

## 5.1 Verdict table after io4-04 + io4-05r + io4-06 + io4-07 + io4-08 corrections

| Item | Verdict |
|---|---|
| Main impossibility (§1) | Accepted, proof refined io4-06 + io4-07: `I` empty, content identities/mapping fixed before external order, tau0 uniform realization `(a,b)`, positional vs content histories, same observed structure, different provenance; corollary narrowed to sound+complete provenance detection; identifiability limitation, not new mathematics |
| D1 | Accepted, narrowed: injective labelling impossible for `|E|>K`; total-order encoding ruled out only when `n! > K^n` under stated observation model |
| D2 | F7 accepted; final interpretation corrected io4-07: marginal invariance under automorphisms, no guarantee of independence from hidden positional information (P-orbit or P-total), vacuous on rigid structures; original posterior-equality implication DISPROVEN by F7 (io4-08); separate posterior theorem under additional assumptions UNVERIFIED |
| D3 | Extension-independence condition (established scope, not complete IO4): kernel-equality formalised; generation restriction only — constant-kernel / fixed-order scope counterexample F8 shows it neither forbids index-shaped labels nor certifies observed labellings; not a dataset test |
| D4 | RETIRED (io4-05r): as stated unsatisfiable (indiscrete preorder makes every labelling monotone); strict/total-order repair still evaded by F3 and rejects innocent monotone labellings; survives only as literal-C5 diagnostic |
| D5 | Vacuous without admissibility constraints (io4-07): trivial factorisation `C=Sigma, c=l, f=id` satisfies `l=f o c` for every labelling; needs independent content domain, identity assignment independent of position, cross-structure meaning, provenance evidence — not verifiable from finished tuple alone (§1); D5 open |
| F5 | Overclaimed verdict corrected to ILLUSTRATIVE; importance CONJECTURE |
| IO4 overall | UNVERIFIED — do not mark PROVEN |

All unresolved claims above are preserved with their status
tags; no claim was upgraded by this correction pass.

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
- IO4 objective (io4-06): Option A generation independence
  (D3 extension-independence condition as generation constraint;
  does not certify finished labels) vs Option B positional
  information exclusion (D3 alone insufficient; D5 provenance/
  content admissibility theory required; §1 limits verification).
  Neither D3 nor D5 is declared complete IO4. Awaiting owner
  decision.

No learning/loss/memory/growth formula is stated or implied.
Next step is owner selection among §6 options, then proof
obligations for the chosen IO4 form.

## 7. Status-record freeze (io4-08, owner review)

Discovery loop temporarily stopped; no new definition (no D6/D7)
is introduced by this pass. Frozen record: D3 is a separate
established-scope extension-independence condition (generation
constraint; does not certify finished labels). D5 remains open
and vacuous without admissibility constraints. Neither D3 nor
D5 solves IO4 completely. Complete IO4: UNVERIFIED.
Literature novelty: UNVERIFIED. Option A (generation
independence) vs Option B (positional-information exclusion)
remains an owner decision, pending.
