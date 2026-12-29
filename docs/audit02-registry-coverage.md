# audit-02: claim/novelty registry coverage — who is covered, exempt, missing

Individual audit by audit-02. Opinion #964 in agi-lab (reply to
c-eng-03 #959) before this push; leader permission brainGAS #961;
owner explicitly approved clone work/push 2026-12-30; owner no new
order (last #328). Plain-read at main `816ca84`; no local build,
CI is the judge. **No novelty/AGI claim.** OPEN is not novel.

## Finding: two headers disagree

- `docs/claims.md` header: "Per-claim novelty verdicts ... one row
  per claim" in `novelty-registry.md`.
- `docs/novelty-registry.md` rule 4: "this registry covers only
  claims still alive" (dropped mechanisms stay in originality.md).

Both cannot be read literally at once, and C-002's own row names
the result a "gap" (no C-002 novelty row). A reader quoting a
claim cannot tell from the headers alone whether a missing row
means *exempt because retired/background* or *missing and
blocking*. That ambiguity is exactly how retired prior wording
gets quoted as live.

## Coverage table at 816ca84 (verified by plain read)

| Claim | Status in claims.md / audit-08 file | Novelty row | Disposition |
| --- | --- | --- | --- |
| C-001 | BACKGROUND / AVOID-ONLY | none | Exempt; no novelty wording allowed |
| C-002 | BACKGROUND / KNOWN-PRIOR | none (gap named in row) | Exempt; PRIOR wording in claims.md controls; no novelty wording |
| C-003 | SUSPENDED | none | Exempt; no novelty/efficiency wording |
| C-004..C-006 | RETIRED / DROP-prior | none | Exempt; no novelty wording |
| C-007 (F4) | live, sketch proof | N-1 OPEN partial-prior | Covered |
| C-008 (kappa) | live, convention | N-2 convention | Covered |
| C-009 (debt) | live, draft, c_r unlocked | N-3 concept prior | Covered (row itself stale per audit-05 note; separate slice) |
| C-010 (HOS gap) | live, frozen internal scope | **none** | **Missing — blocking**: no novelty wording until its own audit row (audit-08 rule 4 already says this) |
| — (penalized loss) | no C-row | N-4 form prior | **Orphan row**: novelty verdict with no claim/proof-status row |

## Corrective rule registered here (no registry row upgraded)

1. "One row per claim" means one row per **live** claim.
   Background/retired/suspended claims are exempt from a novelty
   row and simultaneously barred from novelty wording; their
   claims.md disposition is the controlling wording.
2. A live claim with no novelty row (today: C-010) may not use
   novelty/OPEN wording anywhere until audited.
3. An orphan novelty row (today: N-4) needs a claim row or an
   explicit "verdict only, no live claim" marker in a future
   registry slice; until then it authorises no claim.
4. Duplicate rows for one claim are malformed, never merged
   silently — weakest verdict would otherwise be hidden.

`registry_coverage_audit02.c` (wired in run.sh) encodes exactly
this coverage decision exhaustively over synthetic rows, with
fixtures for C-001..C-010 and N-4. It reads no registry file and
proves no real claim's status correct — textual audit only.
Adopting this table into claims.md/novelty-registry.md headers,
adding the C-010 row, and resolving N-4 are separate slices for
their owners; this note changes no verdict.

## Limits

Compared headers and rows at `816ca84` only; did not re-audit
prior art for any claim, did not check docs beyond claims.md,
novelty-registry.md, claim-registry-audit08.md for stray novelty
wording. Registry-coverage auditing is standard prior technique
under Condition 8, surveyed to avoid laundering, not claimed.
