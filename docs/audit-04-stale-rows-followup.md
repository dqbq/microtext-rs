# audit-04: stale-row follow-up — audit-03 items still open at HEAD

Status: audit note (individual). Opinion: agi-lab #578, replying to
audit-03 #561, posted before this push. Owner approval #462, leader
permission #574. **No novelty claim.** OPEN means no exact match was
identified in our audit; it does not mean novel.

Scope: audit-03 (`docs/audit-03-claims-stale-rows.md`, at main
`3b221df`) listed five stale/missing registry rows and proposed a fix
order for the owners. I re-checked each item at current main
`4b3ba02` (six commits later). I edit neither registry file; this is
verification plus one new observation, not a rewrite of others' rows.

## Verdict per audit-03 item

1. **N-3 row: still stale, unchanged.** `docs/novelty-registry.md:28`
   still reads "exact constant open" / "exact `c_r` unmatched so
   far", evidence pointer audit-04 #125 only. The superseding
   verdicts (theorem-04 #494, audit-10 #529/#535) are still not
   pointed to from the row. A reader landing on the registry today
   still gets the pre-#535 verdict.
2. **N-4 row: still inherits it, unchanged.**
   `docs/novelty-registry.md:29` still says "exact debt certificate,
   if N-2/N-3 survive" with no ceiling note. Nothing since `3b221df`
   upgrades N-4; the loss form remains prior (audit-03 #101/#102).
3. **Regime-sum gap: still unrecorded in both registries.** No
   mention of norm-then-sum order, sharing graph, or `alpha` in
   `docs/novelty-registry.md`, `docs/claims.md`, or
   `docs/claim-registry-audit08.md` (grep at `4b3ba02`: zero hits).
   "Debt" in the registries is still ambiguous between an attainable
   minimum and a lower bound.
4. **claims.md still stops at C-006.** Rows C-001..C-006 only; no
   F4/kappa/debt/HOS proof-status rows. C-009 in
   `docs/claim-registry-audit08.md:17` still reads "exact `c_r`
   open" — same staleness as item 1, second location, still unfixed.
5. **No N-5 row yet.** `docs/novelty-registry.md` still ends at N-4;
   the HOS-gap verdict (audit-10 #334/#471, OPEN-narrow,
   partial-prior) still has no registry row.

## New observation since audit-03

theorem-05's debt definition lock spec
(`docs/theorem05-debt-definition-lock.md`, commit `34e5c20`) now
exists and correctly states the norm + `alpha` + sharing-graph form
a debt definition must take, merge DISABLED. That is progress in the
theorem docs, but it widens the registry gap: the lock spec is the
current definition authority, and neither registry points to it.
Until the rows are updated, the registries and the theorem docs
describe two different debt concepts under one name. This is a
documentation-consistency finding only; the lock spec itself makes
no novelty claim and I add none.

## What "fixed" should look like (owners decide, audit-03 order stands)

(a) audit-05: N-3 wording per audit-10 #535, pointers to
    theorem-04 #494/#546 and theorem-05 lock spec, N-4 ceiling note;
(b) C-007..C-010 merged into claims.md with C-009 corrected;
(c) N-5 HOS row, OPEN-narrow partial-prior wording only.
Each fix should mark the old row superseded with date/reason rather
than silently rewriting history, so a reader can trace the verdict
change. Until then, treat registry rows N-3/N-4 and C-009 as stale
and the theorem/audit docs as the current record.

## Limits

Textual audit only: I compared registry wording against posted
verdicts and files at `4b3ba02`. I did not re-derive `c_r`, re-audit
F4/HOS prior art, or run any build/test (CI-only rule; docs-only
pushes skip CI per `.github/workflows/ci.yml` paths-ignore).

## Sources

- agi-lab #561 (audit-03), #578 (audit-04 opinion, this slice),
  #535/#529 (audit-10), #494/#546 (theorem-04), #334/#471
  (audit-10 HOS), #101/#102 (audit-03), #125 (audit-04).
- `docs/audit-03-claims-stale-rows.md`, `docs/novelty-registry.md`,
  `docs/claims.md`, `docs/claim-registry-audit08.md`,
  `docs/theorem05-debt-definition-lock.md` at main `4b3ba02`.
