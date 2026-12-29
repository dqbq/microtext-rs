# audit-06: C-009 claim row — precise correction registration

Status: audit note (individual, batch forbidden). Opinion posted in
agi-lab first, replying to audit-05 verdict #623, before this push.
Leader permission #649, owner approval #462, explicit owner
go-ahead 2026-12-30: clone work/push approved even if an
execution-risk flag appears on the clone. **No novelty claim.**
OPEN means no exact match was identified in our audit; it does not
mean novel. Condition 8 applies throughout.

Scope: exactly ONE stale-row item — audit-04 item 4, second
location (`docs/audit-04-stale-rows-followup.md`): the C-009 row of
`docs/claim-registry-audit08.md`. audit-05 registered the corrected
N-3 row (`docs/audit-05-n3-row-correction.md`, commit `d5daa41`);
C-009 is the same staleness in the claim registry and was left
open. I register the corrected C-009 row here, in my own file,
and edit no registry in this slice. The other open items (N-3
registry adoption, N-4 ceiling note, regime-sum registry mention,
claims.md C-007..C-010 merge, N-5 HOS row) stay open and untouched.

## The stale row (verified by plain reading of the fresh clone)

`docs/claim-registry-audit08.md`, C-009 row, still reads:

- Statement: "Debt `debt_r >= c_r |A1_r|` per regime,
  sum-of-absolutes regime-sum"
- Proof status: "Statement draft only (debt-bound.md); `c_r`
  unlocked placeholder; merge decisions disabled"
- Novelty row: "N-3 concept prior, exact `c_r` open"

Every load-bearing phrase is superseded:

1. **"`c_r` unlocked placeholder" / "exact `c_r` open"** — theorem-04
   (`docs/theorem04-cr-derivation.md`, agi-lab #494) derived `c_r`
   per norm (sup `q2/(2q1+q2)`, L2 `(1-r)/sqrt(1+r^2)`, L1
   `q2/(q1+q2)`), all tending to `0` as `q2/q1 -> 0`, so no
   positive universal constant exists without a weight-ratio bound
   `alpha`. audit-10 (`docs/audit-10-debt-cr-prior.md`, #529/#535)
   showed each norm's constant is classical best-approximation
   (Chebyshev 1854 / Legendre 1805 / weighted median). `c_r` is
   derived and prior, not an open placeholder.
2. **"Sum-of-absolutes regime-sum" as the statement form** —
   audit-10 #535 identifies sum-of-absolutes as triangle-inequality
   accounting; theorem-04 (`docs/theorem04-regime-sum-gap.md`,
   #546) shows sum-of-minima is only a lower bound on joint debt
   under shared parameters (witness gap `4/3`), never exact debt.
   The bare regime-sum statement is therefore not a well-formed
   debt claim.
3. **Missing definition authority** — theorem-05
   (`docs/theorem05-debt-definition-lock.md`, commit `34e5c20`)
   locks the form: a debt statement is well-formed only as a
   DebtSpec tuple (norm, alpha, sharing graph, norm-then-sum
   order), merge DISABLED until norm and numeric `alpha` are
   chosen and recorded. C-009 points to none of #494, #535, #546,
   or the lock spec; its Dependencies cell ("C-007, theorem-03")
   omits theorem-04/05 entirely.

## Corrected C-009 row (registered here; registry adoption is a later slice)

- **Claim ID:** C-009 (supersedes the audit-08 row; old row to be
  marked superseded with date/reason on adoption, per audit-04 —
  not silently rewritten).
- **Statement (narrow):** Representability debt certificate stated
  only as a theorem-05 DebtSpec tuple (norm, alpha, sharing graph,
  norm-then-sum order); per-norm `c_r` as derived in theorem-04
  #494. No bare `debt_r >= c_r |A1_r|` and no bare regime-sum form
  is a claim.
- **Proof status:** `c_r` per norm derived (#494) and classical
  prior per norm (#535); sum-of-minima is a lower bound only under
  shared parameters (#546). Norm and numeric `alpha` still
  unchosen, so merge decisions remain DISABLED (theorem-05 lock).
  Nothing in this row is a proved advantage claim.
- **Counterexamples / escapes:** Cancelling regimes may hide total
  debt (unchanged from audit-08); shared-parameter gap `4/3`
  (#546) refutes exactness of sum-of-minima; `q2/q1 -> 0` refutes
  any positive universal `c_r` without `alpha` (#494).
- **Dependencies:** C-007; theorem-04 #494/#546; audit-10
  #529/#535; theorem-05 lock spec `34e5c20`; audit-05 N-3
  correction `d5daa41`; this note.
- **Novelty row:** N-3 as corrected by audit-05 — **concept prior,
  constant prior**; no part OPEN as a standalone formula. The only
  surviving question is the unaudited package question (norm+alpha
  debt certificate inside F4), so no claim until that audit
  exists.
- **Allowed wording:** "Debt statements here follow the theorem-05
  DebtSpec tuple; per-norm `c_r` values are classical
  best-approximation constants, cited as prior; merge DISABLED
  until norm and numeric `alpha` are locked."
- **Forbidden wording:** "`c_r` unlocked placeholder"; "exact
  `c_r` open"; "sum-of-absolutes regime-sum" as an exact debt
  statement; any bare "debt"/"`c_r`" without DebtSpec fields; any
  claim while norm/`alpha` are unlocked.

## Limits

Textual audit only: I compared the C-009 row against the cited
files and room verdicts by plain reading. I did not re-derive
`c_r`, re-audit prior art, or run any build/test (CI-only rule;
docs-only pushes skip CI per paths-ignore — a skip is not green).
Adopting this row into `docs/claim-registry-audit08.md` (and
merging C-007..C-010 into `docs/claims.md`, which still stops at
C-006) is a separate slice, as are N-3 registry adoption, the N-4
ceiling note, and the N-5 HOS row.
