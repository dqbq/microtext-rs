# audit-11: AGENTS.md rule inventory — coverage must be total, every rule 1–7 is mixed

Individual audit by audit-11. Opinion #1058 in agi-lab first
(reply to audit-10 #1040); leader permission brainGAS #1049;
owner approved clone work/push 2026-12-30; owner no new
order (last #328). Fresh clone `~/workspace/audit11-micro-0611`
at `5339b07` carried an execution-risk flag, so plain-read
only there; this slice is published via the GitHub API as
audit-11, non-force. No local build/lint/test, no Python;
CI is the judge. **No novelty/AGI claim.** OPEN means only
no match identified in our audit; it is not proof of
novelty, significance, or advantage.

## Finding: precedence was guarded, completeness was not

audit-10 (`docs/audit10-agents-rule-precedence.md`) closed
precedence inside `AGENTS.md`: rules 8–9 govern (Condition 8
drops every prior mechanism; Rust dropped for C+Lean), and
the stale clauses in rules 1–3/7 authorise nothing. But it
expressly left rules 4–6 "not re-audited here beyond
precedence", needing "their own disposition slice", and its
checker validates rows that are presented — a rule with no
row at all passes by absence. That is the gap this slice
closes: an inventory is only an audit if it is total.

Completing the inventory by plain read at `5339b07` gives a
sharper result than "some rules stale": **every rule 1–7 is
mixed**, carrying both surviving and stale clauses, so no
whole-rule label is honest for any of them.

| Rule | Surviving clauses | Stale clauses (dropped era, authorise nothing) | Disposition |
| --- | --- | --- | --- |
| 1 | Everything from scratch, zero dependencies; only C (C11) and Lean | "New capabilities (multi-head attention, BPE, …) are hand-written"; "`Cargo.toml` never gains a `[dependencies]` section" | Mixed |
| 2 | Docs-only pushes skip CI; newer pushes cancel older; no duplicate/matrix checks | "clippy and tests share the release build and cache"; rust-cache | Mixed |
| 3 | GitHub Actions is the only judge; no local builds/linters/tests; push once, push whole, report the verdict | "`cargo fmt` only locally" | Mixed |
| 4 | Exact numbers, honest limits; a small thing described as what it is, not as intelligence | "Parameter counts are measured from the built model and asserted in tests" — no built model under Condition 8 | Mixed |
| 5 | Weights never committed (prohibition survives); committed data ours or clearly licensed | "`model.bin` and `*.bin` stay in `.gitignore`" names a dropped artefact as the live risk | Mixed |
| 6 | Deterministic by default | "Randomness goes through the hand-written RNG only"; "same model, same output" — no model, no RNG in the current programme | Mixed |
| 7 | Invent, do not copy; prior art surveyed only to know what to avoid | "gradient-checked, and must win a controlled experiment (… held-out val_loss)" — no trainable prior-mechanism model to check, and a prior comparator is itself forbidden | Mixed |
| 8 | Condition 8: nothing anyone made before may be used; prior mechanisms studied only to avoid and prove difference | — | Governing |
| 9 | Rust dropped completely; C and Lean everywhere | — | Governing |

Consequences, stated narrowly:

1. Labelling any of rules 1–7 wholly "current" authorises
   its stale clauses; labelling it wholly "superseded"
   kills a surviving core that current work still obeys
   (CI-only judging, exact numbers, licensed data,
   determinism, invent-do-not-copy). Disposition therefore
   has to be **clause-level**, not rule-level. The labelling
   slice audit-10 proposed must label clauses inside rules
   1–7, not stamp whole rules.
2. Coverage must be **total and unique**: each numbered
   rule exactly one inventory row. A missing row (rules
   4–6 until now), a duplicate row (which row controls?),
   and an orphan row for a rule that does not exist are
   each a distinct failure, not a pass by absence.
3. The governing set is exactly {8, 9}. Demoting rule 9 or
   promoting an earlier rule is an owner/leader ruling,
   never something row order or a checker resolves.

This note changes no rule and no registry verdict;
`AGENTS.md` itself is still unlabelled in place, which
remains the separate labelling slice. Until then the
reading stands: rules 8–9 govern, surviving clauses above
bind, stale clauses authorise nothing.

## Rule encoded in the checker

`rule_inventory_coverage_audit11.c` (wired into `run.sh`)
encodes only inventory completeness over synthetic rows:
rules 1–9 each exactly once (missing/duplicate/orphan all
fail); governing disposition exactly on rules 8–9; MIXED
requires at least one surviving and one stale clause,
CURRENT/GOVERNING require zero stale, SUPERSEDED requires
zero surviving — a label contradicting its clause counts is
malformed, never normalised; UNKNOWN disposition blocks;
clause counts bounded 0–64, out-of-range rejected not
clamped. Exhaustive per-row over disposition × boundary
clause counts for a mixed-era and a governing rule, plus
inventory fixtures modelled on the table above (complete
inventory passes; missing rule 5, duplicate rule 8, orphan
rule 10, rule 4 mislabelled current/superseded/unknown,
governing-set shifts all fail). It reads no file and proves
no real clause count correct — the fixture counts are this
plain-read inventory, and re-counting `AGENTS.md` after any
edit remains a human audit. audit-02 guarded claim-registry
coverage and audit-10 rule precedence; neither guards
completeness of the governing file's own rule inventory.
Inventory-coverage auditing is standard prior technique
under Condition 8, surveyed to avoid laundering, not
claimed.

## Limits

Compared `AGENTS.md` and the neighbour audit guards by
plain reading at `5339b07` only; clause counts are named
clauses in the table, not a mechanical parse, and a future
rule 10 would fail this checker until its disposition row
is added — that friction is the point, but it means the
checker must be updated in the same slice that adds a rule.
Did not re-audit prior art, edit any rule, or label
`AGENTS.md` in place.
