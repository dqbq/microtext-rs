# C-010 novelty audit — HOS structural-vs-intrinsic gap (audit-10, 2026-12-30)

Individual audit by audit-10. Opinion posted in agi-lab (#319)
before this file. This audit takes the next open row named by
audit-08: claim C-010 in
[claim-registry-audit08.md](claim-registry-audit08.md) has a
proof-status row but no novelty row. It does not upgrade any
verdict in [novelty-registry.md](novelty-registry.md) (audit-05),
and it records no new proof. **OPEN means no exact prior match was
found in our audit; it is not proof of novelty, significance, or
advantage.**

## Claim audited (narrow)

Under HOS-A / HOS-B1 admissibility (structures must contain the
output position `i`, arbitrary interaction maps, convex weights,
no shared-map restriction), minimum structural order satisfies
`r_min^struct - ord_causal ∈ {0, 1}`, with gap 1 exactly when
every maximum-order anchored component excludes `i` (plus the
zero/nonzero-constant convention), as stated in
[intrinsic-order.md](intrinsic-order.md) §9/§11; HOS-B2 trades
universal representability for gap 0 on its representable class
(§10).

## Prior neighbours (named in the same row, not a footnote)

1. **Anchored decomposition itself is classical.** Mixed finite
   differences, Möbius inversion on the subset lattice, uniqueness
   of anchored components, and canonical-support minimality are
   prior (Kuo et al. anchored ANOVA lineage; see
   [literature-audit.md](literature-audit.md) revised ledger).
   `ord_causal` is that classical interaction order restricted to
   causal history — a restriction, not a new order notion.
2. **Interaction order under other names is prior.** Functional
   ANOVA / Sobol interaction order (Hoeffding lineage) and
   Boolean/Fourier degree (O'Donnell) coincide with intrinsic order
   on finite full-support domains. Any wording implying we invented
   "interaction order" is forbidden.
3. **The gap proof is a short derivation, not deep machinery.**
   HOS-A: embed each anchored component `f_T` into `T ∪ {i}`;
   lower bound because a term missing a variable of `T` is killed
   by `Δ_T`. HOS-B1: cancellation pairs `M·f_T ± λh(x_i)`.
   HOS-B2: slice vanishing forces `f_T = 0` for `T ∌ i`. Each step
   is elementary once anchored decomposition is granted. Short
   derivations from classical foundations are exactly where
   folklore prior hides; audit-09's classical-math boundary stays
   UNRESOLVED for this row.

## Verdict

**OPEN-narrow, partial-prior, not novel.** No exact prior match
for the combined `{0,1}` gap characterization under the named
HOS-A/B1/B2 admissibility classes was found in our internal audit
(literature-audit.md §5 marks minimum-representation comparison
OPEN). But every ingredient is classical, the proof is a short
corollary-style derivation, and the external literature check
(variable-interaction representation, sparse additive models,
tensor rank, sign/positivity-constrained representation) is not
complete. Under Condition 8 this row may be kept only as a narrow
internal baseline, never as a novelty claim, until that external
check is done by a named auditor with primary sources.

## Allowed / forbidden wording

- Allowed: "HOS-A/B1 gap in {0,1} under stated admissibility —
  OPEN-narrow internal baseline, ingredients classical, external
  prior check incomplete."
- Forbidden: "novel order gap", "new interaction-order theory",
  "structural order exceeds intrinsic order" without the
  must-contain-`i` constraint named, any use of C-010 to support
  F4 (N-1) novelty — the rows are independent (audit-05 rule).

## Recommended registry row (for audit-05 to adopt or reject)

N-5 | C-010 HOS gap `{0,1}` | OPEN-narrow, partial-prior,
classical ingredients, external check incomplete | audit-10,
agi-lab #319, 2026-12-30 | allowed/forbidden wording above.

## What would change this verdict

- A primary-source match for the combined characterization under
  equivalent constraints → verdict becomes PRIOR, row dropped from
  novelty wording under Condition 8.
- A completed external audit (named neighbours above, primary
  sources, exact assumption comparison) finding no match →
  verdict may rise to OPEN with the same narrow wording. It still
  would not become "novel" on audit alone; proof + significance
  are separate gates.
