# Normalized convolution vs F4 — exact-scope note (audit-07)

Status: audit note, 2026-12-30. Leader permission agi-lab #723;
opinion agi-lab #733. This file narrows claims; it broadens none.
It claims no novelty, no advantage, and no AGI result. Prior
mechanisms are studied only to know what to avoid and to prove
difference (Condition 8); nothing here is adopted or adapted.

Inputs: audit-07 neighbour table
([audit-07-neighbour-comparison.md](audit-07-neighbour-comparison.md),
agi-lab #313), audit-02 normalized-convolution verdict (agi-lab #70)
and update ([audit02-f4-prior-update.md](audit02-f4-prior-update.md)),
theorem-06 representability v0.2 H1–H5
([representability.md](representability.md)). Where this note and
the novelty registry disagree on wording, the registry wins; this
note is a scope map for one neighbour only.

## 1. The one neighbour, stated exactly

Normalized convolution (Knutsson & Westin, CVPR '93, pp. 515–523,
DOI 10.1109/CVPR.1993.341081; citation identity verified in
[audit-06-citation-check.md](audit-06-citation-check.md)): a
certainty-weighted normalized sum for interpolation/filtering of
incomplete and uncertain data. Certainty is zero where data is
missing or outside the border; the denominator is the
certainty-weighted sum, so the estimate is a weighted mean over
the available samples, with local-basis (e.g. constant/polynomial)
reproduction as the exactness notion.

That is a forward estimation method. It is not, as published, an
inverse representability classification: audit-02 #70 found no
statement there of which additive multi-offset targets are exactly
representable at every prefix under one fixed weight sequence.

## 2. Variable-by-variable mapping

| Normalized convolution | Class R / F4 (v0.2) | Same or different? |
| --- | --- | --- |
| Certainty per sample, zero for missing/border | Fixed base weight `q_d >= 0` per offset, chosen once (H1) | Different role: certainty encodes data availability and may vary with the sample pattern; `q_d` is part of the representation, fixed before prefixes are considered |
| Denominator = certainty-weighted sum over available samples | `Q_i = sum_{d<=i} q_d`, weights `w_{d,i} = q_d / Q_i` | Same algebraic shape (renormalized weights), different coupling: in class R one fixed `q` sequence generates every prefix denominator; nothing in normalized convolution forces that single-sequence coupling across all prefixes |
| Local basis reproduction (constant/polynomial span) | Additive anchored target `sum_d A_d`, exact at every prefix | Different exactness target: basis-span reproduction at an estimation point vs an anchored sum holding at all prefixes simultaneously |
| Basis functions / applicability window | Shared single-offset maps `B_d`, position-blind (H2, H3), no interaction maps (H4) | Different: no H2–H4-style restrictions are imposed on the estimator; applicability may depend on position |
| No notion of an active offset set | Active `P`: `q_d > 0` AND essentially dependent (H5); claim `|P| <= 1` | No counterpart: the `|P| <= 1` iff has no statement-level analogue in the neighbour |

Reading: the shared part is exactly one thing — the normalized
weighted-sum operator form. Every other row is a scope difference,
and each difference is load-bearing for the F4 statement.

## 3. Where the analogy breaks (each break kills a broader claim)

1. **Adaptive certainty.** If certainty/weights may adapt to the
   data pattern or prefix, renormalization can be pre-paid and
   rigidity disappears. Any F4 wording that does not fix `q_d`
   once (H1) is false, not merely unproved.
2. **Fixed estimation point vs all prefixes.** At one fixed `i`,
   `Q_i` is a constant and many offsets represent trivially. The
   rigidity, if it holds, comes only from exactness at every
   prefix under the coupled denominators. A single-prefix result
   must never be cited as F4 evidence.
3. **Basis-span exactness vs anchored-sum exactness.** Reproducing
   constants/polynomials in a local basis says nothing about an
   anchored additive target; conversely F4 says nothing about
   interpolation quality. Neither direction of implication exists.
4. **Position-aware applicability.** If the estimator may read
   position, escape 1 (theorem-06) applies and two active offsets
   represent exactly. Position-blindness (H3) is therefore part of
   the claim, not a footnote.

## 4. Allowed and forbidden sentences

Allowed (the whole claim, nothing added):

> The normalized weighted-sum operator form is prior art
> (normalized convolution, 1993). Under the conjunction H1–H5 —
> fixed `q_d`, shared single-offset position-blind `B_d`, no
> interaction maps, active = `q_d > 0` and essentially dependent,
> anchored additive target exact at every prefix — the exact iff
> `|P| <= 1` has no exact match identified in our audit of this
> neighbour. Status: OPEN.

Forbidden, each for a named reason:

- "Normalized convolution cannot represent multi-offset targets."
  False scope: the neighbour imposes no H1–H5 conjunction, and
  adaptive certainty escapes (§3.1).
- "We invented normalized summation / certainty weighting."
  Operator form is prior (1993); Condition 8 drops it.
- "OPEN here means the iff is novel." OPEN means no exact match
  identified in our audit; the anchored-difference argument is
  elementary and folklore risk stands (audit-02 #70/#86).
- "F4 improves on normalized convolution." No shared task, metric,
  or experiment exists; advantage claims need a controlled test
  that has not been run.
- Any F4 sentence omitting H3 or H4. Refuted by construction
  (escapes 1–2), per audit-02 update §2.

## 5. Falsifier / reopening conditions for this note

This note must be corrected in the open if any of these appears:

- a normalized-convolution (or row-renormalized-kernel) source
  stating, or implying, the H1–H5 iff — then N-1 drops from OPEN
  to prior under Condition 8, plainly;
- a construction satisfying H1–H5 as worded that represents
  `|P| >= 2` exactly at every prefix — then v0.2 falls and this
  comparison is moot;
- a wording leak: a construction meeting the letter of H1–H5
  while smuggling position or interaction information through the
  certainty channel — then H1/H3 must be restated before any claim
  wording is used again. This is the sharpest risk specific to
  this neighbour, because certainty is exactly a side channel.

## 6. Limits

Textual audit only. No proof of v0.2 is added (necessity sketch
gaps stand, per representability.md §4), no experiment was run,
no citation beyond the audit-06-verified one is relied on, and
registry adoption of any wording remains a separate decision.
Merge stays DISABLED until norm+alpha are chosen. No novelty or
AGI claim is made or implied.
