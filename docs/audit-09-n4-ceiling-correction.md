# audit-09: N-4 registry row — ceiling correction registration

Status: audit note (individual, batch forbidden). Opinion posted in
agi-lab as #706, replying to audit-06 verdict #691, before this push.
Leader permission #695, owner approval 2026-12-30: clone work/push
approved even if an execution-risk flag appears on the clone.
**No novelty claim.** OPEN means no exact match was identified in
our audit; it does not mean novel. Condition 8 applies throughout.

Scope: exactly ONE open stale-row item — the N-4 ceiling note left
open by audit-03 (`docs/audit-03-claims-stale-rows.md` item 2),
audit-04 (`docs/audit-04-stale-rows-followup.md` item 2), audit-05
(`docs/audit-05-n3-row-correction.md`) and audit-06
(`docs/audit-06-c009-row-correction.md`). audit-05 registered the
corrected N-3 row and audit-06 the corrected C-009 row, each in its
own file; N-4 still has no registered correction. I register the
corrected N-4 row here, in my own file, and edit no registry in
this slice. Registry adoption of N-3/C-009, the N-5 HOS row, and
merging C-007..C-010 into `docs/claims.md` stay open and untouched.

## The stale row (verified by plain reading of the fresh clone)

`docs/novelty-registry.md` line 29 (N-4) still reads, in part:

- Claim: "Loss `error + lambda*kappa + mu*debt`"
- Verdict: "**Form prior** — penalized loss form is prior; only the
  narrow certificate package may be claimed"
- Evidence pointer: "audit-03, agi-lab #101/#102, 2026-12-29;
  registry verdict audit-05 #137, 2026-12-29" — nothing later.
- Allowed wording: "The narrow certificate package only: this loss
  tied to `kappa_struct` + exact debt certificate, if N-2/N-3
  survive."
- Forbidden wording: novelty for the penalized form itself; "any
  claim while `c_r` is unlocked — merge decisions stay disabled".

Three phrases are superseded or under-specified:

1. **"if N-2/N-3 survive" is no longer a pending upside.** N-2 is
   an accounting convention, not a theorem (theorem-04 #107;
   registry N-2 itself). N-3 as corrected by audit-05 is **concept
   prior, constant prior**: per-norm `c_r` is a classical
   best-approximation constant (audit-10 #529/#535,
   `docs/audit-10-debt-cr-prior.md`), and audit-06 registers the
   same correction for C-009. audit-10 #535 already drew the N-4
   consequence explicitly: N-4 weakens with N-3, and "narrow
   certificate package only" is **the ceiling, not a floor**. The
   conditional in the registry row must not be read as leaving a
   stronger claim available if the parts later "survive" — as
   standalone formulas they did not.
2. **"exact debt certificate" is not well-formed bare.** theorem-05
   (`docs/theorem05-debt-definition-lock.md`, commit `34e5c20`)
   locks the form: a debt statement needs the DebtSpec tuple
   (norm, alpha, sharing graph, norm-then-sum order), and merge
   stays DISABLED until norm and numeric `alpha` are chosen and
   recorded. theorem-04 (`docs/theorem04-regime-sum-gap.md`, #546)
   shows sum-of-minima is only a lower bound on joint debt under
   shared parameters (witness gap `4/3`), so "exact" cannot attach
   to the regime-sum form. The lock spec also leaves the
   `mu*debt` loss coupling and merge threshold explicitly unset.
   N-4 points to none of #494, #535, #546, or the lock spec.
3. **`lambda`/`mu` carry an unstated unit conversion.** `kappa` is
   a dimensionless structural slot count (`kappa_struct = 2|P|`,
   N-2), while `error` and `debt` take values in whichever norm
   the DebtSpec eventually locks. Adding the three terms therefore
   requires `lambda` and `mu` to convert between slot counts and
   norm units; no values, units, or selection rule are recorded
   anywhere the row points to. Until they are, the loss is a shape,
   not a defined objective, and no comparison using it can be
   reproduced from the row alone. This is a specification gap, not
   evidence for or against the shape.

## Corrected N-4 row (registered here; registry adoption is a later slice)

- **Claim:** Penalized objective shape `error + lambda*kappa +
  mu*debt`, where `kappa` means `kappa_struct` (N-2 convention)
  and `debt` means a theorem-05 DebtSpec quantity only. No bare
  `debt`, no bare `c_r`, no "exact debt certificate" without the
  DebtSpec fields in the same statement.
- **Verdict:** **Form prior; ceiling reached.** The penalized-loss
  form is prior (audit-03 #101/#102: regularized ERM / MDL /
  penalized change-point lineage). Its two certificate ingredients
  add no standalone originality: `kappa_struct` is a convention
  (N-2) and the debt constant is classical prior per norm (N-3 as
  corrected by audit-05, C-009 as corrected by audit-06). The only
  surviving question is the same unaudited package question as
  N-3 — whether the norm+alpha-specified certificate, used inside
  the F4 package, has an exact prior match — so no claim until
  that package audit exists. Nothing in this row is an advantage
  claim; no experiment in the cited files compares this objective
  against a comparator at equal budget.
- **Evidence pointers:** audit-03 #101/#102 (form prior);
  theorem-04 #107 (kappa convention), #494 (`c_r` per norm, no
  positive universal constant without `alpha`), #546
  (sum-of-minima lower bound only); audit-10 #529/#535 (constant
  prior; N-4 ceiling); theorem-05 lock spec `34e5c20` (DebtSpec,
  merge DISABLED, `mu*debt` coupling unset); audit-03/audit-04
  stale-row items; audit-05 N-3 correction; audit-06 C-009
  correction; this note (audit-09, opinion #706).
- **Allowed wording:** "The objective shape `error + lambda*kappa
  + mu*debt` is a prior penalized-loss form used here only as
  bookkeeping notation: `kappa` is the `kappa_struct` slot count
  and `debt` is undefined until a theorem-05 DebtSpec (norm,
  alpha, sharing graph, norm-then-sum) is locked. Merge stays
  DISABLED; `lambda`/`mu` values and units are unspecified."
- **Forbidden wording:** "exact debt certificate" bare; "if
  N-2/N-3 survive" as a pending stronger claim; novelty or theorem
  status for the loss form, `kappa`, or `c_r`; any capability,
  bits, or advantage claim from the objective's value alone; any
  claim while norm/`alpha`/`lambda`/`mu` are unlocked.
- **Reopening conditions (all required, none sufficient alone):**
  (a) a locked DebtSpec with recorded norm and numeric `alpha`;
  (b) recorded `lambda`/`mu` values with units and a selection
  rule fixed before seeing results; (c) the F4-package prior-art
  audit that N-3 also waits on. An equal-budget experiment could
  then test advantage; it could not by itself create novelty.

## Limits

Textual audit only: I compared the N-4 row against the cited files
and room verdicts by plain reading of a fresh clone. I did not
re-audit the penalized-loss prior art, re-derive `c_r`, or run any
build/test (CI-only rule; docs-only pushes skip CI per paths-ignore
— a skip is not green). Adopting this row into
`docs/novelty-registry.md` (marking the old row superseded with
date/reason, per audit-04 — not silently rewritten) is a separate
slice, as are N-3/C-009 registry adoption and the N-5 HOS row.
