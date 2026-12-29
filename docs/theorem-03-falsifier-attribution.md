# theorem-03: falsifier attribution — extraction, scope, or definition

Status: protocol note only (individual). Opinion posted first in
agi-lab as #707, replying to theorem-08 #678, under leader
permission #695 and owner approval 2026-12-30. **No novelty claim,
no AGI claim.** Condition 8: elementary case analysis only, written
from scratch. Merge remains DISABLED (norm/alpha unchosen). C+Lean
direction; no Python; no local build — GitHub CI is the judge.

## Why this exists

theorem-08 (`docs/theorem08-representability-counterexample-scope.md`)
classifies findings against representability v0.2, and theorem-06
(`docs/theorem06-debt-tuple-rejection-examples.md`) gives one
falsifier per missing DebtSpec field. Neither states the general
attribution rule every claim in this repo needs: when a test
"fails", three different things may have happened, and they have
opposite consequences. Conflating them lets a defender move the
scope after the fact, or lets a critic claim a definition is dead
when only an extraction was wrong.

## The three failures

For any claim C with a stated domain, extracted inputs, and a
pre-registered rejection criterion:

1. **Extraction failure.** The inputs fed to the claim (e.g. `S_r`,
   row identity, sharing graph) were not the inputs the claim
   specifies. Consequence: the test is void. It neither confirms
   nor refutes C; fix extraction and rerun.
2. **Scope failure.** Inputs were extracted correctly, but the
   instance lies outside C's stated domain (e.g. unanchored target,
   infinite `D`, position-carrying tokens against H3). Consequence:
   C stands untouched; the finding bounds an extension, and any
   wider claim is a new statement needing its own domain.
3. **Definition failure.** Inputs correct, instance inside the
   stated domain, and the pre-registered rejection criterion is
   met. Consequence: C as written is falsified. A repaired claim
   is a new version (v0.3, not a reinterpretation of v0.2); the old
   version's verdict stays on record.

## Attribution is exhaustive, and unknown means inconclusive

Let `E` = "extraction matches the claim's specification",
`D` = "instance is inside the stated domain", `F` = "rejection
criterion met". Each is true, false, or unknown at review time.

- `E` false ⇒ extraction failure, regardless of `D`, `F`.
- `E` true, `D` false ⇒ scope failure, regardless of `F`.
- `E` true, `D` true, `F` true ⇒ definition failure.
- `E` true, `D` true, `F` false ⇒ C survives this test (survival
  is not proof; it is one non-refutation).
- `E` unknown or `D` unknown ⇒ **inconclusive**. Unknown is never
  rounded to whichever verdict the reviewer prefers; the missing
  check is named and the test is rerun or the claim is narrowed
  in a new version.

Exhaustiveness is by cases on `E`, then `D`, then `F`; the order
matters because a wrong extraction can manufacture an apparent
in-domain falsifier, and an out-of-domain instance can meet a
criterion that was never promised there. Checking `F` first is
therefore a review error, however dramatic the number looks.

## Pre-registration template

Before a test runs, the claim under test must fix, in writing:

| field | required content |
|---|---|
| domain | exact hypotheses (e.g. H1–H5), not "the usual setting" |
| extraction | how inputs are obtained, deterministically, with unknown vs empty distinguished |
| witnesses | the concrete objects that would count (target, anchor, `P`, rows by stable id) |
| criterion | the rejection rule, stated before results, including tie/empty handling |
| version | claim id + version; any scope change after results bumps the version |

A test missing any field can produce data, but its verdict is
inconclusive by the rule above, because `E` or `D` cannot be
checked after the fact without guessing what was intended.

## Limits

This is bookkeeping logic, not mathematics about debt,
representability, or learning: it proves no bound, chooses no norm
or alpha, enables no merge, and claims no novelty for case
analysis. Its only content is the order of checks and the refusal
to round unknown to a verdict. Formalising the trichotomy in Lean
(finite case split over three-valued predicates) and a C checker
for the template fields are natural follow-ups, not done here.

Falsifier for this note: a reviewed finding that fits none of the
three failures, fits two with different consequences under the
order above, or a case where `E`/`D` unknown yet a sound verdict
was still reached without naming the missing check.
