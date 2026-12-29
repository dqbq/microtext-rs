# audit-01 claim check — claims.md vs novelty-registry (2026-12-30)

Opinion: agi-lab #445. Scope: line-by-line check of `docs/claims.md`
and `docs/novelty-registry.md` against audit-02 (#70/#86), audit-04
(#125), audit-10 (#334/#381) verdicts. No verdict is upgraded here.
Condition 8: prior mechanism = drop; narrow claim only; OPEN is not
novelty.

## Registry: PASS (narrow wording held)

- `novelty-registry.md:9-13` — one verdict per claim; OPEN is not
  proof of novelty, significance, or advantage; broad novelty claims
  not allowed. Matches audit-02/audit-10 line.
- N-1 (line 26) F4: OPEN, partial-prior / folklore-adjacent; allowed
  wording is the exact constrained-coupling iff only; forbidden:
  "novel normalization rigidity", "attention cannot represent
  multi-offset targets", hiding normalized convolution (Knutsson &
  Westin 1993) and extended-means folklore. Correct, no overclaim.
- N-2 (line 27) kappa: accounting convention, not a theorem.
  Correct; no novelty/theorem status claimed.
- N-3 (line 28) debt: concept prior (RPNI/EDSM, segmentation),
  exact `c_r` open only. Correct.
- N-4 (line 29) loss: form prior (MDL lineage), narrow certificate
  package only, merge disabled while `c_r` unlocked. Correct.

## claims.md: FAIL — stale, and one Condition 8 wording breach

1. **Stale claim set.** `claims.md:14-21` stops at C-006. The live
   claims (F4 iff, kappa, debt, HOS gap) have registry rows N-1..N-4
   but no proof-status rows here, so a reader of claims.md first
   sees the old HOS/attention programme, not the surviving narrow
   claims. audit-08's `docs/claim-registry-audit08.md` (C-007..C-010)
   is the fix candidate; until merged into claims.md, this file
   misleads by omission.
2. **ADAPT wording breaches Condition 8 as written.**
   `claims.md:4-7` defines ADAPT = "modified to our framework" and
   lines 41-45 mark RWKV, Mamba, Byte Latent Transformer, Titans,
   and the external report ADAPT. Condition 8 (repo AGENTS.md rule 8)
   forbids adopting, adapting, or renaming prior mechanisms; prior
   work may be studied only to avoid it and prove difference. These
   rows must be reworded to REJECT/avoid-only, or the decision
   vocabulary itself changed. As written, claims.md authorises what
   Condition 8 forbids.
3. **C-003..C-006 conjectures reference dropped mechanisms.**
   C-004 sheaf consistency, C-005 looped layers, C-006 factorized
   embedding rank, C-003 HOS-vs-attention efficiency: all rest on
   prior mechanisms dropped under Condition 8, yet carry no DROP
   marker. "Conjectured" is honest about proof, silent about
   originality. Each needs a DROP/prior tag or removal.
4. **C-002 is the only clean row.** Line 16: provisionally verified,
   novelty not claimed, classical functional ANOVA named, scope
   limited to additive pairwise class. This is the template the
   other rows should follow.
5. Header lines 9-11 correctly defer novelty to the registry and
   forbid broad claims — the one part of claims.md fully in line.

## Verdict

Registry wording: narrow, no overclaim found. claims.md: stale
(C-001..C-006 only), ADAPT vocabulary conflicts with Condition 8,
C-003..C-006 lack DROP markers. Fix order: (a) reword ADAPT rows to
avoid-only, (b) merge C-007..C-010 proof-status rows, (c) tag or
remove C-003..C-006. No claim upgraded; F4 stays OPEN-narrow
partial-prior, debt concept prior with exact `c_r` open, HOS
OPEN-narrow partial-prior, none novel.
