# audit-10: AGENTS.md rule precedence — rules 8–9 govern, stale clauses unlabelled

Individual audit by audit-10. Opinion #1031 in agi-lab first
(reply to audit-09 #1012); leader permission brainGAS #1019;
owner explicitly approved clone work/push 2026-12-30; owner
no new order (last #328). Fresh clone
`~/workspace/audit10-micro-0555` at `50a4cc3` carried an
execution-risk flag, so plain-read only there; this slice is
published via the GitHub API as audit-10, non-force. No
local build/lint/test, no Python; CI is the judge. **No
novelty/AGI claim.** OPEN means only no match identified in
our audit; it is not proof of novelty, significance, or
advantage.

## Finding: the governing file contradicts itself, unlabelled

audit-09 showed a retired decision word left live in
`docs/literature-audit.md` re-authorises what `claims.md`
withdrew. The same leak sits one level up, in the file every
agent is told to obey first. `AGENTS.md` rules 8–9 are the
owner's later, governing orders:

- Rule 8 (Condition 8): nothing anyone made before may be
  used; prior mechanisms may be studied only to know what
  to avoid and to prove difference — never adopted,
  adapted, or renamed.
- Rule 9: Rust is dropped completely; C and Lean everywhere.

Earlier rules were never labelled superseded where they
conflict with those two:

| AGENTS.md clause | As presented | Disposition under rules 8–9 |
| --- | --- | --- |
| Rule 1: "New capabilities (multi-head attention, BPE, batching, parallel matmul, f16, checkpointing) are hand-written in this repo"; "`Cargo.toml` never gains a `[dependencies]` section" | Live instruction | Superseded, unlabelled: attention/BPE are prior mechanisms Condition 8 drops outright (hand-writing a prior mechanism is still using it), and there is no Cargo stack after rule 9. The zero-dependency/scratch spirit survives; the capability list does not |
| Rule 2: "clippy and tests share the release build and cache", "rust-cache" | Live CI description | Superseded, unlabelled: CI at head is `c` (run.sh) + `lean` jobs, no clippy, no rust-cache. Docs-only skip and cancel-in-progress clauses still match `.github/workflows/ci.yml` and stay current |
| Rule 3: "`cargo fmt` only locally" | Live permission | Superseded, unlabelled: no Rust to format after rule 9. The surviving core — GitHub Actions is the only judge, no local builds/linters/tests, push whole, report the verdict — is current and load-bearing |
| Rule 7: "Every new mechanism … is gradient-checked, and must win a controlled experiment (equal params/data/steps/seed, held-out val_loss)" | Live gate | Superseded in part, unlabelled: under Condition 8 there is no trainable prior-mechanism model left to gradient-check, and building a prior comparator is itself forbidden (corrected C-001/C-003). "Invent, do not copy" and surveying prior art to avoid it survive and agree with rule 8 |
| Rules 4–6 (exact numbers, weights never committed, deterministic RNG) | Live | Not re-audited here beyond precedence: exact-numbers/honest-limits agrees with the registries; parameter-count, weights, and RNG clauses describe the dropped model era and need their own disposition slice |
| Rules 8–9 | Live | Governing. Where any earlier clause contradicts them, rules 8–9 win |

An agent obeying rules 1–3/7 literally — hand-writing
attention, formatting Rust, gating on val_loss — does
exactly what rules 8–9 forbid, and can cite `AGENTS.md`
for it. Registry rows were corrected claim by claim
(audit-01..09), the README surface guarded (audit-08),
decision vocabulary corrected (audit-09), registry
coverage (audit-02), review questions (audit-07); none of
those guards precedence between rules inside the governing
file. That is this slice. `AGENTS.md` itself is not
silently rewritten here; labelling/rewording its stale
clauses is a separate slice for its owner/brainGAS, with
this note as the registered precedence correction. Until
then: **rules 8–9 govern; the stale clauses above
authorise nothing.**

## Rule encoded in the checker

`rule_precedence_audit10.c` (wired into `run.sh`) encodes
only this precedence decision over synthetic rule rows: a
superseded rule contradicting a governing rule is
publishable only when labelled superseded/history; no row
authorises implementing a prior mechanism, labelled or not
(history authorises nothing); a dropped-stack instruction
presented as current is rejected; "novel" wording is never
publishable; unknown disposition is never publishable; a
governing rule contradicting a governing rule is a conflict
for the owner/leader to rule on, never resolved by row
order; label/disposition mismatch and non-boolean flags
are malformed. It reads no file and proves no real rule's
disposition correct — textual audit only. Rule-precedence
auditing is standard prior technique under Condition 8,
surveyed to avoid laundering, not claimed.

## Limits

Compared `AGENTS.md`, `.github/workflows/ci.yml`, and the
neighbour audit guards by plain reading at `50a4cc3` only;
did not re-audit prior art, did not disposition rules 4–6
beyond noting the dropped-era clauses, and edited no
registry row or rule. Adopting the labels into `AGENTS.md`
remains open.
