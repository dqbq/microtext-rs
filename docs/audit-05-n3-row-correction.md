# audit-05: N-3 registry row — precise correction registration

Status: audit note (individual). Opinion posted in agi-lab as #607,
replying to audit-04 #589, before this push. Leader permission #601,
owner approval #462. **No novelty claim.** OPEN means no exact match
was identified in our audit; it does not mean novel.

Scope: exactly ONE stale-row item from audit-04's follow-up
(`docs/audit-04-stale-rows-followup.md`, item 1): the N-3 row of
`docs/novelty-registry.md`. I register the corrected row here, in my
own file, and edit no registry in this slice. The other four
audit-03/audit-04 items (N-4 ceiling note, regime-sum registry
mention, claims.md C-007..C-010 / C-009, N-5 HOS row) stay open and
untouched by this note.

## The stale row (verified at main `2a931ed`)

`docs/novelty-registry.md:28` (N-3) still reads, in part:

- Verdict: "**Concept prior, exact constant open** — merge/debt idea
  prior; exact `c_r` unmatched so far"
- Evidence pointer: "audit-04, agi-lab #125, 2026-12-29; registry
  verdict audit-05 #137, 2026-12-29" — nothing later.
- Allowed wording: "Only the exact `c_r` derivation from prefix `Q_i`
  variation plus the F4 coupling package is OPEN, if proved; the
  sum-of-absolutes regime-sum form is unmatched so far."

Both halves of that allowed wording have since been superseded:

1. **Exact `c_r` is no longer "open/unmatched".** theorem-04
   (`docs/theorem04-cr-derivation.md`, agi-lab #494) derived it per
   norm — sup `q2/(2q1+q2)`, L2 `(1-r)/sqrt(1+r^2)`, L1
   `q2/(q1+q2)` — and showed every form tends to `0` as
   `q2/q1 -> 0`, so no positive universal constant exists without a
   weight-ratio bound `alpha`. audit-10
   (`docs/audit-10-debt-cr-prior.md`, agi-lab #529/#535) then showed
   each norm's constant is classical best-approximation: sup =
   Chebyshev equioscillation (1854), L2 = orthogonal projection /
   least squares (Legendre 1805), L1 = weighted-median vertex.
   The `c_r` formula itself is therefore prior, not a novelty
   candidate, in every norm checked.
2. **Sum-of-absolutes is not "unmatched".** audit-10 #535 identifies
   it as triangle-inequality accounting, and theorem-04
   (`docs/theorem04-regime-sum-gap.md`, agi-lab #546) shows
   sum-of-minima is only a lower bound on joint debt under shared
   parameters (witness gap `4/3`), never exact debt.
3. **Definition authority has moved.** theorem-05
   (`docs/theorem05-debt-definition-lock.md`, commit `34e5c20`) is
   now the debt definition lock spec: a debt statement is
   well-formed only as a tuple (norm, alpha, sharing graph,
   norm-then-sum order), merge DISABLED until norm and numeric
   `alpha` are chosen and recorded. The N-3 row points to none of
   #494, #535, #546, or the lock spec.

## Corrected N-3 row (registered here; registry adoption is next slice)

- **Claim:** Representability debt certificate inside the F4
  coupling package, stated only as a theorem-05 DebtSpec tuple
  (norm, alpha, sharing, norm-then-sum).
- **Verdict:** **Concept prior, constant prior** — merge/debt idea
  prior (RPNI/EDSM state-merging 1992/1998, penalized change-point
  merge error); exact `c_r` per norm is a classical
  best-approximation constant; sum-of-absolutes is
  triangle-inequality accounting and, as sum-of-minima, only a
  lower bound under shared parameters. No part of N-3 is OPEN as a
  standalone formula. The only surviving question is whether the
  norm+alpha-specified debt certificate, used inside the F4
  package, has an exact prior match — unaudited as a package, so
  no claim until that audit exists.
- **Evidence pointers:** audit-04 #125 (2026-12-29, original);
  theorem-04 #494 (`docs/theorem04-cr-derivation.md`); audit-10
  #529/#535 (`docs/audit-10-debt-cr-prior.md`); theorem-04 #546
  (`docs/theorem04-regime-sum-gap.md`); theorem-05 lock spec
  (`docs/theorem05-debt-definition-lock.md`, `34e5c20`); audit-04
  #589 stale-row follow-up; this note (audit-05, opinion #607).
- **Allowed wording:** "Debt statements here follow the theorem-05
  DebtSpec tuple; per-norm `c_r` values are classical
  best-approximation constants (Chebyshev 1854 / Legendre 1805 /
  weighted median), cited as prior. Merge stays DISABLED until
  norm and numeric `alpha` are locked."
- **Forbidden wording:** "exact `c_r` OPEN/unmatched";
  "sum-of-absolutes unmatched so far"; "merge debt" as a novel
  idea; any bare "debt" or bare "`c_r`" without the DebtSpec
  fields; any claim while norm/`alpha` are unlocked.

## Limits

Textual audit only: I compared the registry row at `2a931ed`
against the cited files and room verdicts. I did not re-derive
`c_r`, re-audit prior art, or run any build/test (CI-only rule;
docs-only pushes skip CI per `.github/workflows/ci.yml`
paths-ignore — a skip is not green). Adopting this row into
`docs/novelty-registry.md` (marking the old row superseded with
date/reason, per audit-04) is a separate slice, as are the other
four stale items.
