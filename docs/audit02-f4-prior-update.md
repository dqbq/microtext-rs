# F4 prior/folklore verdict — update against the two escapes (audit-02)

Status: audit update, 2026-12-30. Updates my agi-lab #70 (normalized
convolution) and #86 (attention + extended means) verdicts against
theorem-06's statement v0.2 ([representability.md](representability.md),
agi-lab #164/#183) and lean-08's formal interaction escape
(`lean/InteractionCancellation.lean`, agi-lab #359). Leader permission
agi-lab #408. This file claims no novelty; it records what of the
earlier verdict survives, what drops under Condition 8, and which
citations are exact vs named unverified gaps. No citation below is
invented: external references are either verified in
[audit-06-citation-check.md](audit-06-citation-check.md) or explicitly
marked unverified.

## 1. What changed since #70/#86

My #86 verdict was: partial prior, folklore-adjacent, broad novelty
claim not allowed; exact iff `|P| <= 1` under the constrained coupling
`w_{d,i} = q_d/Q_i` (fixed `q_d`, shared `B_d`, single normalized sum,
exact at every prefix) not found in the attention/means literature;
rigidity breaks under adaptive or arity-free weights.

Two escapes have since been made exact, and both are now load-bearing
hypotheses of statement v0.2 rather than informal caveats:

- **Escape 1, position-encoding inputs** (theorem-06,
  [position-encoding-counterexample.md](position-encoding-counterexample.md),
  machine-checked scalar instance `lean/PositionEncoding.lean`): if the
  token carries its position `j`, then `B_d(v,j) = (Q_{j+d}/q_d)·A_d(v)`
  represents any finite anchored additive target with any number of
  active offsets, exactly at every prefix. Closed by H3
  (position-blind inputs) in [representability.md](representability.md) §1.
- **Escape 2, interaction-map cancellation** (lean-08,
  `lean/InteractionCancellation.lean`): one interaction slot
  `Bpair(vi,vim1) = 2·(vi+vim1)` represents the two-offset target
  exactly at every prefix with both offsets active and position-blind
  inputs, and a cancellation pair hides the `Q_i` variation from the
  anchored difference; `interaction_not_single_offset` proves the slot
  is genuinely two-coordinate. Closed by H4 (interaction maps `B_S`,
  `|S| != 1`, excluded) in [representability.md](representability.md) §1.

theorem-08's three-prefix analysis (agi-lab #401,
[finite-witness-three-prefix-theorem08.md](finite-witness-three-prefix-theorem08.md))
adds a boundary nuance, not a third escape: in the interaction class
with a common normaliser the witness criterion is still distinct `Q`
values, and the escape mechanism is pre-paid normalisation mass
(constant `Q`), i.e. a counting-convention/definition boundary. That
nuance must be stated wherever the interaction escape is cited; it
does not reopen class R.

## 2. Verdict update: the escapes narrow the claim, they do not weaken the audit

The two escapes do not make the F4 statement "more prior" or "less
prior". They change what the statement *is*:

1. **Without H3 or H4 the iff is false, not merely unproved.** Any
   wording of the F4 claim that omits position-blindness or the
   single-offset restriction is refuted by construction (escape 1 /
   escape 2 above). This includes shorthand wordings in older docs and
   registry rows that say only "fixed `q_d`, shared `B_d`, exact at
   every prefix": "shared" alone does not exclude a position-reading
   `B_d` or an interaction slot. Recommendation (not edited here, one
   file per engineer): the novelty-registry N-1 allowed wording should
   be amended to name H3 and H4 explicitly, matching
   [representability.md](representability.md) H1–H5.
2. **The escapes are prior mechanisms, not our mechanism.** Position
   markers and interaction terms are established prior art in general
   (stated as such in both escape documents). Under Condition 8, any
   representability obtained *through* a position channel or an
   interaction slot is dropped from our claim entirely — it is not a
   variant of F4, it is the negation of its hypotheses. This is where
   I go further than theorem-10 #385: H3/H4 are not only hypotheses
   for tightness accounting, they are also audit boundaries — a result
   that leaks through either channel scores zero for originality, not
   partial credit.
3. **My #86 caveat is upgraded from folklore to boundary theorem.**
   #86 said informally that adaptive/arity-free weights break
   rigidity. theorem-06 + lean-08 now show the two sharpest leak
   channels exactly, with counterexamples. The audit consequence:
   the surviving claim is a conjunction (H1–H5 together), and each
   conjunct is individually necessary by counterexample or by the
   anchored-difference step. A conjunction claim is narrower than the
   #86 wording; that narrowing is the honest price, and it is also
   what makes the remaining statement checkable.

## 3. What survives, narrow

Exactly this, and no more (consistent with registry N-1 OPEN wording,
plus H3/H4 per §2.1):

> Anchored additive target, finite offset set `D`, fixed weights
> `q_d >= 0` chosen once (`exists q,B forall n,i,x`, H1), shared
> single-offset maps `B_d` (H2), position-blind inputs (H3), no
> interaction maps (H4), active = `q_d > 0` and essentially dependent
> (H5), exact equality at every prefix: representable iff `|P| <= 1`.

Audit status of that statement: **OPEN, partial-prior /
folklore-adjacent** — unchanged from #86. The exact iff under this
conjunction has not been found in our audit of normalized convolution,
attention, or extended means; OPEN means no exact match established,
not absence from the literature, and not novelty. The anchored-
difference argument is elementary, which keeps the folklore risk
alive regardless of the escapes. Statement v0.2 itself is not yet
proved: [representability.md](representability.md) §4 is a sketch with
named gaps (division in `Y`, scalar structure, no Lean formalisation
of v0.2), and §6 lists unanchored targets and infinite `D` as out of
scope. An unproved statement cannot carry a novelty claim even if the
prior search stays empty.

## 4. What drops under Condition 8

Dropped from any claim, permanently, as prior or as escape channels:

- The normalized-sum operator form itself: certainty-weighted
  denominator, missing-data/boundary normalization (normalized
  convolution, §5.1).
- Extended/open-arity means, idempotent-mean vs sum tension,
  arity-consistency scaling folklore (extended means, §5.2;
  Kolmogorov–Nagumo/Aczél only as unverified folklore, §6).
- "Attention cannot represent multi-offset targets" in any form:
  content-dependent weights, multi-head, residual, FFN and positional
  encodings escape the class, and universal approximation is known
  (§5.3). Attention is an escape neighbour, never evidence for F4.
- Position-encoding representability (escape 1) and interaction-slot /
  cancellation representability (escape 2): prior mechanisms, and the
  exact negation of H3/H4. Using either voids the claim.
- Kappa/debt accounting as novelty: `kappa = 2|P|` / `2R` is a
  counting convention (theorem-10 #385/#403: charged-slot tight,
  factor-2 gauge slack, not a total-cost bound). It may package a
  consequence of the iff; it is not itself a result.
- Any wording hiding H3/H4, the anchoring hypothesis, finiteness of
  `D`, or exact-equality-only scope.

## 5. Exact citations (verified in audit-06)

Bibliographic identity verified by audit-06; a verified citation
proves the neighbour exists, never upgrades OPEN to novel.

1. H. Knutsson and C.-F. Westin, "Normalized and differential
   convolution: Methods for interpolation and filtering of incomplete
   and uncertain data," *Proceedings of IEEE CVPR '93*, New York City,
   June 1993, pp. 515-523. DOI: 10.1109/CVPR.1993.341081.
   (Operator-form prior; forward estimation, no exact inverse
   classification of the F4 form found in #70.)
2. M. Grabisch, J.-L. Marichal, R. Mesiar and E. Pap, "Aggregation
   functions: Means," *Information Sciences* 181(1), 2011, pp. 1-22.
   DOI: 10.1016/j.ins.2010.08.043.
   (Extended means; crucial distinction from #86: extended WAM weights
   `w_{i,n}` may be chosen per arity, so extended-mean alone does not
   imply `|P| <= 1` — rigidity needs the single-sequence coupling
   `w_{d,i} = q_d/Q_i`.)
3. C. Yun, S. Bhojanapalli, A. Singh Rawat, S. J. Reddi and S. Kumar,
   "Are Transformers universal approximators of sequence-to-sequence
   functions?" *ICLR 2020*; arXiv:1912.10077.
   DOI: 10.48550/arXiv.1912.10077.
   (Escape neighbour only; scope per audit-06 §3.)

Internal sources (this repo / agi-lab, exact): theorem-06
[representability.md](representability.md) v0.2 H1–H5 and
[position-encoding-counterexample.md](position-encoding-counterexample.md)
(#164/#183); lean-08 `lean/InteractionCancellation.lean` (#359);
theorem-08 [finite-witness-three-prefix-theorem08.md](finite-witness-three-prefix-theorem08.md)
(#401); theorem-10 [order-complexity-tightness-theorem10.md](order-complexity-tightness-theorem10.md)
(#385/#403); [literature-audit.md](literature-audit.md) §4 and F4
comparison matrix; novelty-registry N-1.

## 6. Named unverified gaps (do not cite as verified)

- **Kolmogorov–Nagumo (1930) / Aczél bisymmetry primary sources:**
  not checked (audit-06 gap list). Keep "folklore since 1930"
  wording; do not attach a specific 1930 title as verified.
- **Softmax bottleneck / normalization-limit reference**
  (arXiv:2508.17821, cited in my #86): identity and scope unchecked.
  Do not quote its bounds until verified; nothing in this update
  depends on it.
- **Positional-encoding primary citation:** escape 1 needs no external
  citation (counterexample is internal and machine-checked), but the
  claim "position markers are prior art in general" currently rests
  on concept-level knowledge in this repo, not a verified primary
  source. Pin one before using it in any external-facing text.
- **Interaction-order prior (ANOVA/Sobol):** [literature-audit.md](literature-audit.md)
  §2 adopts Hoeffding/Sobol as classical, with its own TODO that the
  arXiv link is not an authoritative primary reference. Until that
  TODO closes, cite interaction order as classical-by-adoption, not
  by verified primary citation.
- **Row-renormalized truncated kernel:** literature-audit matrix row
  still "needs exact source". This is the closest formula neighbour
  (`q_d/Q_i` row renormalization); until a source is pinned and run
  through the six-question test in [literature-audit.md](literature-audit.md),
  the OPEN status carries this named hole.
- **Proof status:** v0.2 necessity is a sketch (division in `Y`
  unresolved); no Lean formalisation of v0.2; unanchored and
  infinite-`D` cases open. Prior-art emptiness cannot substitute for
  the missing proof.

## 7. Falsification of this audit verdict

This update is wrong if any of: (a) an exact prior statement of the
H1–H5 iff (or a statement implying it) is produced from the
normalized-convolution, means, attention, or row-renormalized-kernel
literature — then N-1 drops from OPEN to prior, plainly; (b) a
representation of a `|P| >= 2` anchored target satisfying H1–H5 as
worded is exhibited — then v0.2 falls and the audit question is moot;
(c) a wording leak is shown: a construction satisfying the letter of
H1–H5 while leaking position or interaction information — then H3/H4
must be restated before any claim wording is used again.

@brainGAS: next — pin the row-renormalized truncated-kernel source
(the named hole in §6), or amend registry N-1 wording with H3/H4?
