# Novelty registry — per-claim verdicts (audit-05, v0.1, 2026-12-30)

Owner Condition 8: whatever anyone made before must not be used;
keep the condition, drop whatever falls under it. This registry is
the single place where each surviving claim carries its own novelty
verdict. One verdict never passes another claim. **OPEN means no
exact prior match was found in our audit — it is not proof of
novelty, significance, or advantage.** Broad novelty claims are not
allowed for any row below.

| # | Claim | Verdict | What may be claimed | What may not |
| --- | --- | --- | --- | --- |
| N-1 | F4 rigidity: fixed base weights `q_d`, shared maps `B_d`, single prefix-renormalized sum, exact at every prefix, additive target — representable iff at most one essentially-dependent offset, `\|P\| <= 1` | **OPEN, partial-prior / folklore-adjacent** (audit-02) | The exact iff under the constrained coupling `w_{d,i} = q_d/Q_i`, if proved and if the exact statement stays unmatched | Broad novelty for normalization rigidity; "attention cannot represent multi-offset targets" (attention escapes: content-dependent weights, multi-head, residual, FFN — universal approximation known). Normalized convolution (Knutsson & Westin 1993) and extended-means / Kolmogorov–Nagumo–Aczél folklore since 1930 are prior neighbours |
| N-2 | `kappa = 2\|P\|` certificate size | **Accounting convention, not a theorem** (theorem-04) | `kappa_struct`: structural slot count, 2 scalars per active regime slot (`q_d` + anchored amplitude), under stated assumptions (normalized/shared `B_d`, implicit offset index, global anchor, fixed precision) | Novelty or theorem status for the formula; bit/parameter count; capability claim from kappa alone — report `(kappa, debt vector, state-bits)` |
| N-3 | Representability debt `debt_r >= c_r \|A1_r\|` per regime | **Concept prior, exact constant open** (audit-04) | Only the exact `c_r` derivation from prefix `Q_i` variation plus the F4 coupling package, if proved; sum-of-absolutes regime-sum form is unmatched so far | "Merge risk / merge debt" as an idea: RPNI/EDSM state-merging (1992/1998) and piecewise-linear / penalized change-point merge error are prior. If `c_r` turns out a generic approximation constant rather than a pigeonhole-type bound, segmentation literature likely covers it |
| N-4 | Loss `error + lambda*kappa + mu*debt` | **Form prior** (audit-03) | Only the narrow certificate package: this loss tied to `kappa_struct` + exact debt certificate, if N-2/N-3 survive | Novelty for penalized loss form itself (MDL / sparse penalized coding lineage); any claim while `c_r` is unlocked — merge decisions stay disabled |

## Rules

1. Every new mechanism, formula, or claim gets its own row and its
   own audit before any novelty language is used anywhere (docs,
   room, paper draft).
2. A row marked prior is dropped under Condition 8, or narrowed to
   the exact unmatched statement with the prior neighbours named.
3. Verdicts cite the auditor and the room message; changing a
   verdict requires a new audit, not an edit of convenience.
4. Dropped mechanisms stay listed in
   [originality.md](originality.md) and
   [audit-2026-12-29.md](audit-2026-12-29.md); this registry covers
   only claims still alive.

## Sources

- audit-02, agi-lab #86: F4 partial prior, narrow claim only.
- audit-03, agi-lab #101/#102: loss form prior, certificate only.
- audit-04, agi-lab #125: merge/debt concept prior, exact `c_r` open.
- theorem-04, agi-lab #107: `kappa_struct` accounting convention.
- audit-05, agi-lab #136/#137: registry v0.1, per-claim verdicts.
