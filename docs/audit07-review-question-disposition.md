# Review-question disposition — audit-07 (2026-12-30)

Individual audit by audit-07. Opinion posted in agi-lab first;
leader permission posted; owner explicitly approved clone
work/push 2026-12-30; no new owner order. Plain-read of a fresh
clone at HEAD `51e1b59`; no local build/test, no Python.
Condition 8 respected; no novelty claim — OPEN still does not
mean novel, and nothing here upgrades any claim.

Distinct from neighbours: audit-06's `claim_boundary_audit06.c`
guards whether a claim row is publishable as worded; audit-09's
verdict-evidence ledger checks whether verdict messages match
repo/CI ground truth. Neither asks whether the *Review
questions* table (R-001..R-010 in `docs/claims.md`) may
authorise next work. That is this slice. Companion checker:
`review_question_audit07.c`, wired into `run.sh`.

## Findings

1. **R-008 is contradicted and must not be followed.** It still
   reads: interaction count vs FLOPs "Specified: count ×
   per-structure cost × backward factor; fair comparator is
   local attention at same window/budget". The corrected C-001
   (BACKGROUND / AVOID-ONLY) and C-003 (SUSPENDED) rows in the
   same file state that building prior attention as a
   comparator would itself violate Condition 8. So R-008's
   comparator clause authorises exactly what the claim rows
   forbid. The counting convention itself is prior accounting,
   not a result. Disposition: retire/reword the comparator
   clause; any future efficiency statement needs an
   own-invented operator, a precise resource model, its own
   novelty-registry row, and comparison against published
   results or a theoretical bound (C-003 reopening order) —
   never a home-built local-attention baseline.
2. **R-010 is a prior-mechanism conjecture, avoid-only at
   most.** "Identifiable/canonical HOS form? Conjecture:
   ANOVA-style orthogonality under reference measure;
   existence open." ANOVA/Hoeffding decomposition is named
   prior art in this repo (C-002 row, audit-10 HOS list).
   Under Condition 8 it may be studied to avoid it and prove
   difference; it is not a construction to adopt, and the row
   states no falsifier. Disposition: not actionable until a
   falsifier/completion criterion is written, and then only
   as an avoid-only audit.
3. **R-007 is open but under-specified as a task.** "What
   information does A5 normalization lose? Open: A5b analysis
   obligation, fiber characterization pending." No falsifier
   or completion criterion is stated in the row, so "done"
   is undefined. Disposition: research-actionable only once
   scope plus falsifier are written into the row.
4. **R-001/R-002/R-004/R-006 are scope citations, not
   licences.** Answered scope questions (arbitrary nonlinear
   pairwise terms; grid domain; Lipschitz on bounded domain
   only; sup norm) may be cited to bound a statement. They
   authorise no implementation — in particular R-001/R-002
   sit under C-002, whose novelty verdict is PRIOR.
5. **R-003/R-005/R-009 were not re-audited here.** Their
   current truth (A2 revision, gauge freedom, prefix
   consistency weight rule) belongs to the theorem owners;
   this slice only records that, like every review row, they
   grant no implementation licence by themselves.

## Rule encoded in the checker

A review-question row alone never authorises implementation.
Contradicted rows and rows naming a prior-mechanism comparator
authorise nothing. Answered-scope rows are citable as scope
only when the scope is stated. Open rows are
research-actionable only with stated scope and falsifier.
Prior-mechanism conjectures are avoid-only audit only, with
prior neighbours named and a falsifier stated. Malformed rows
are rejected, not normalised.

## Limits

Textual audit of one table at one HEAD plus synthetic-row
gating invariants in C. It proves no theorem, re-audits no
prior art, and edits no registry row: rewording R-008/R-010 in
`docs/claims.md` is proposed here for brainGAS/owners to
approve, so this push cannot silently rewrite others' rows.
