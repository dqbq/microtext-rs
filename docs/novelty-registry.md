# Novelty registry — per-claim verdicts (audit-05, v0.2, 2026-12-30)

Owner Condition 8 (AGENTS.md rule 8): whatever anyone made before
must not be used; keep the condition, drop whatever falls under it.
Prior mechanisms may be studied only to know what to avoid and to
prove difference; never adopted, adapted, or renamed.

This registry is the single place where each surviving claim
carries its own novelty verdict. **One verdict per claim:** a claim
is exactly as strong as its weakest audited sub-part, and no
blended "package" verdict may pass a weaker row. **OPEN means no
exact prior match was found in our audit — it is not proof of
novelty, significance, or advantage.** Broad novelty claims are
not allowed for any row below. This file records the audits; it
does not re-audit, and no row is upgraded beyond the cited
auditor's verdict.

v0.2 change (audit-05): per-row evidence pointers (who/when) and
explicit allowed/forbidden wording columns. Verdicts unchanged
from v0.1.

## Registry

| # | Claim (narrow statement) | Verdict | Evidence pointer (who / when) | Allowed wording | Forbidden wording |
| --- | --- | --- | --- | --- | --- |
| N-1 | F4 rigidity: fixed base weights `q_d`, shared maps `B_d`, single prefix-renormalized sum, exact at every prefix, additive target — representable iff at most one essentially-dependent offset, `\|P\| <= 1` | **OPEN, partial-prior / folklore-adjacent** — exact iff under the constrained coupling `w_{d,i} = q_d/Q_i` unmatched so far; neighbours prior | audit-02, agi-lab #86, 2026-12-29; registry verdict audit-05 #137, 2026-12-29; neighbours in [literature-audit.md](literature-audit.md) §4 | "The exact iff `\|P\| <= 1` under the constrained coupling `w_{d,i} = q_d/Q_i` is OPEN: no exact prior match found in our audit, if proved and if the exact statement stays unmatched." Always with assumptions: finite window, `q_0 > 0`, shared `B_d`, position-independent target, exact equality | "Novel normalization rigidity"; "attention cannot represent multi-offset targets" (attention escapes: content-dependent weights, multi-head, residual, FFN — universal approximation known); any claim hiding the prior neighbours: normalized convolution (Knutsson & Westin 1993), extended-means / Kolmogorov–Nagumo–Aczél folklore since 1930 |
| N-2 | `kappa = 2\|P\|` certificate size | **Accounting convention, not a theorem** — `kappa_struct` structural slot count only | theorem-04, agi-lab #107, 2026-12-29; registry verdict audit-05 #137, 2026-12-29 | "`kappa_struct = 2\|P\|`: structural slot count, 2 scalars per active regime slot (`q_d` + anchored amplitude), under stated assumptions (normalized/shared `B_d`, implicit offset index, global anchor, fixed precision). Report `(kappa, debt vector, state-bits)`." | Novelty or theorem status for the formula; bit/parameter count; any capability claim from kappa alone |
| N-3 | Representability debt `debt_r >= c_r \|A1_r\|` per regime | **Concept prior, exact constant open** — merge/debt idea prior; exact `c_r` unmatched so far | audit-04, agi-lab #125, 2026-12-29; registry verdict audit-05 #137, 2026-12-29 | "Only the exact `c_r` derivation from prefix `Q_i` variation plus the F4 coupling package is OPEN, if proved; the sum-of-absolutes regime-sum form is unmatched so far." | "Merge risk / merge debt" as a novel idea: RPNI/EDSM state-merging (1992/1998) and piecewise-linear / penalized change-point merge error are prior. If `c_r` turns out a generic approximation constant rather than a pigeonhole-type bound, segmentation literature likely covers it — say so, do not claim |
| N-4 | Loss `error + lambda*kappa + mu*debt` | **Form prior** — penalized loss form is prior; only the narrow certificate package may be claimed | audit-03, agi-lab #101/#102, 2026-12-29; registry verdict audit-05 #137, 2026-12-29 | "The narrow certificate package only: this loss tied to `kappa_struct` + exact debt certificate, if N-2/N-3 survive." | Novelty for the penalized loss form itself (MDL / sparse penalized coding lineage); any claim while `c_r` is unlocked — merge decisions stay disabled |

## Rules

1. Every new mechanism, formula, or claim gets its own row and its
   own audit before any novelty language is used anywhere (docs,
   room, paper draft). Narrow claims only.
2. A row marked prior is dropped under Condition 8, or narrowed to
   the exact unmatched statement with the prior neighbours named
   in the same row — never in a footnote that can be skipped.
3. Verdicts cite the auditor, the room message, and the date.
   Changing a verdict requires a new audit, not an edit of
   convenience; a registry edit never upgrades a claim.
4. Dropped mechanisms stay listed in
   [originality.md](originality.md) and
   [audit-2026-12-29.md](audit-2026-12-29.md); this registry covers
   only claims still alive. Claim IDs and proof status live in
   [claims.md](claims.md); this file governs novelty wording only.

## Sources

- audit-02, agi-lab #86 (2026-12-29): F4 partial prior, narrow
  claim only.
- audit-03, agi-lab #101/#102 (2026-12-29): loss form prior,
  certificate only.
- audit-04, agi-lab #125 (2026-12-29): merge/debt concept prior,
  exact `c_r` open.
- theorem-04, agi-lab #107 (2026-12-29): `kappa_struct` accounting
  convention.
- audit-05, agi-lab #136/#137 (2026-12-29): registry v0.1,
  per-claim verdicts; #162 (2026-12-29): v0.2 structure opinion.
