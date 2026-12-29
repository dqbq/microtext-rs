# Claim registry extension — audit-08 (2026-12-30)

Individual audit by audit-08. Opinion posted in agi-lab before this
push. This file does not upgrade any verdict: novelty wording stays
governed by [novelty-registry.md](novelty-registry.md) (audit-05),
and proof status stays exactly as strong as the cited evidence.

Gap found: [claims.md](claims.md) stops at C-006, while the live
claims (F4, kappa, debt, HOS gap) have novelty rows but no
proof-status rows. Rows below close that gap without touching
audit-02/03/04/05 verdicts.

| Claim ID | Statement (narrow) | Proof status | Counterexamples / escapes | Dependencies | Novelty row |
| --- | --- | --- | --- | --- | --- |
| C-007 | F4 iff: fixed `q_d`, shared single-offset `B_d`, prefix-renormalized sum, exact at every prefix, position-blind inputs, active = `q_d > 0` AND essentially-dependent — representable iff `\|P\| <= 1` | Sketch only (representability.md v0.2); scalar step Lean-proved (F4Rigidity); general `Q_i` statement open | Position-encoding inputs (theorem-06 counterexample); interaction-map cancellation (open) | theorem-05/06, lean-05 ActiveOffset | N-1 OPEN partial-prior |
| C-008 | `kappa_struct = 2\|P\|` structural slot count | Accounting convention, not a theorem (theorem-04) | None needed; misuse = claiming bits/capability from kappa alone | C-007 active definition | N-2 convention |
| C-009 | Debt `debt_r >= c_r \|A1_r\|` per regime, sum-of-absolutes regime-sum | Statement draft only (debt-bound.md); `c_r` unlocked placeholder; merge decisions disabled | Cancelling regimes may hide total debt; generic-constant `c_r` would be covered by segmentation literature (audit-04) | C-007, theorem-03 | N-3 concept prior, exact `c_r` open |
| C-010 | HOS structural-vs-intrinsic order gap in {0,1} (HOS-A/B1/B2) | Frozen internal scope (intrinsic-order.md); not a literature-novelty claim | Basepoint-dependent support; B2 zero-function gap 1 | intrinsic-order.md, literature-audit.md | No novelty row yet — audit before any novelty wording |

## Rules carried forward

1. One verdict per claim; a row is as strong as its weakest
   audited sub-part (audit-05 rule, unchanged).
2. OPEN is not proof of novelty, significance, or advantage.
3. Changing a proof status requires new proof/audit evidence,
   never a registry edit of convenience.
4. C-010 must get its own novelty audit row before any novelty
   language is used for the HOS gap.
