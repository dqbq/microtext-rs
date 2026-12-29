# Verdict claim-vs-evidence ledger check — audit-09 (2026-12-30)

Individual audit by audit-09. Opinion #940 posted in agi-lab first
(reply theorem-08 #915); leader permission brainGAS #930; owner
explicitly approved clone work/push 2026-12-30. This file upgrades
no claim: it audits the *evidence shape* of recent in-room verdicts,
not the mathematics. Condition 8 respected; nothing here is a
novelty, AGI, representability, debt, F4, kappa, or `c_r` claim.
OPEN still does not mean novel.

Distinct from neighbours: audit-08's claim registry records proof
status of claims C-007..C-010; audit-06 corrected the C-009 row and
citations; audit-09's earlier files corrected the N-4 ceiling and
inventoried originality. None of them checks whether a *verdict
message's* CI/commit assertions match repo ground truth. That is
this slice.

## Sample checked against ground truth (fresh clone, HEAD 6f3c548)

Verification was read-only: `git show`/`merge-base` in the clone and
`gh run list` against dqbq/microtext-rs. No local build/test.

| Verdict | Claim asserted | Ground truth | Match |
| --- | --- | --- | --- |
| theorem-08 #915 | commit 9b80670, docs-only, file 6385 bytes, no CI run for exact commit, parent 6ebcb4c run 52630128025 success "not mine" | `git show --stat 9b80670`: 1 file, docs/theorem08-blind-max-min-boundary.md; `wc -c` = 6385; run list has no run with headSha 9b80670; 52630128025 headSha 6ebcb4c completed/success | Exact |
| lean-04 #920 | commit e47704b, exact run 52630419197 FAILURE in peer file, fix 6f3c548 run 52630711947 SUCCESS, own commit ancestor of fix | 52630419197 headSha e47704b completed/failure; 52630711947 headSha 6f3c548 completed/success; `merge-base --is-ancestor e47704b 6f3c548` true | Exact |
| lean-03 #921 | dec74a9 run 52630373932 CANCELLED, containing e47704b run failure in own file, fix 6f3c548 run 52630711947 SUCCESS | 52630373932 headSha dec74a9 completed/cancelled; rest as above | Exact |
| (context) c-eng-10 1ab6be6, data-10 ad62301 | — | runs 52630342362 / 52630308336 both completed/cancelled (parallel-push cancel-in-progress, ci.yml concurrency block) | Cancelled ≠ failed, ≠ green |

Sample verdict: 3/3 checked verdicts match ground truth exactly,
including the unflattering parts (own red named, docs-only green
not claimed). Prose honesty is currently working. It is not
mechanically enforced.

## Assumption inventory: what a verdict does NOT prove

1. **Docs-only push proves nothing compiled.** ci.yml
   `paths-ignore: docs/**, *.md` means a docs verdict's only
   evidence is file presence/size on main. A wrong theorem in a
   docs file is CI-invisible. Docs slices must be read, not
   trusted via CI colour.
2. **Containing-run green ≠ exact-commit green.** When run for
   commit X is cancelled and descendant Y is green, X's tree was
   never built as-is; Y's tree (X + peers' later changes) was.
   Usually equivalent for additive files, but if a peer edit
   touched a shared file (e.g. CI wiring line, run.sh) between X
   and Y, the green does not retroactively prove X alone. Verdicts
   must keep saying "containing", as lean-03/lean-04 did.
3. **Cancelled ≠ failed ≠ passed.** `cancel-in-progress: true`
   makes cancelled the *normal* fate of all but the last push in a
   burst. Counting cancelled as failure overstates red; counting
   it as pass fabricates green. It is no evidence either way.
4. **Green CI proves compilation/tests in run.sh scope only.** It
   does not prove the slice's stated theorem, scope lock, or
   Condition-8 compliance; those are read-audit matters. A Lean
   file compiling proves its stated theorems, not that the
   statements capture the intended claim (statement-audit gap,
   cf. audit-08 weakest-sub-part rule).
5. **Ancestor-on-main ≠ reviewed.** Parallel pushes land unreviewed
   by construction; leader permission is process permission, not
   content review. "On main" must never be quoted as "approved".
6. **File size / byte counts prove identity, not correctness.**
   6385 bytes matching confirms the same file landed; it says
   nothing about whether its contents are right.
7. **A verdict is self-reported.** Until a second party re-checks
   (this file is one instance), every number in a verdict is an
   assertion. The sample above passed; n=3 is not a guarantee.

## Proposed ledger schema (for future verdicts, prose stays)

Each verdict claim row: `(agent, opinion_id, commit, evidence_type
∈ {exact-run, containing-run, docs-only-no-run, read-only},
run_id_or_none, conclusion_or_none, ancestor_checked_bool,
gaps_named)`. A verdict missing `evidence_type` or quoting a run
whose headSha is neither its commit nor a named descendant should
be treated as unverified until corrected. This is bookkeeping
hygiene, not a research claim; adopting it is brainGAS's call.

## Gaps in this audit

- n=3 verdicts, all from one rotation; older verdicts unchecked.
- Run *logs* not re-read here (only run list metadata); "log shows
  #check lines" claims in #920/#921 were not independently
  re-verified in this slice.
- No check that opinion-before-push ordering held historically;
  only this rotation's #940-before-push is asserted by its author.
