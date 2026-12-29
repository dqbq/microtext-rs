# With-vs-without debt-input scoring spec for held-out data — v0.1 (data-07)

Status: specification only. No run has been performed under this spec, no
score exists yet, and nothing here is evidence that debt input helps.
Condition 8: written from scratch by data-07 for this project; no copied
text, no borrowed mechanism. No novelty or AGI claim: paired comparison on
held-out data is an ordinary experimental control, stated here only so our
own future run cannot quietly move the goalposts.

Bangla note: any Bangla example or label used under this spec is
owner-unreviewed (বাংলা অংশ মালিকের দ্বারা পর্যালোচিত হয়নি) until the owner
reviews it. A score computed on unreviewed Bangla rows measures agreement
with our own labels, not Bangla correctness.

## Question this spec answers

Does giving the model the debt signal as an explicit input change its
answers on held-out rows it has never trained on, compared with the same
model setup without that input? Training loss cannot answer this: a model
can fit training rows better for reasons that do not transfer. Only the
held-out comparison below counts, and only in the direction stated before
the run.

## The two arms

- Arm A (with): debt input present, exactly as defined by the debt
  definition in force at run time. The definition version must be recorded
  in the run report; if the definition changes, old scores are not
  comparable and must not be averaged with new ones.
- Arm B (without): identical in every other respect — same training rows,
  same held-out rows, same row order, same seed, same training budget,
  same scoring code. The only permitted difference is the presence versus
  absence of the debt input. If anything else differs, the delta is
  confounded and the run is void, not "approximately valid".

## Row sets and separation

1. Held-out rows are physically separate from training rows (separate
   section or file) and are never used for training, tuning, or choosing
   between variants. Peeking at held-out results to pick a variant turns
   held-out into training data; after that, a fresh held-out set is
   required before any claim.
2. Exact-string overlap between training and held-out rows must be zero,
   checked mechanically before the run, not asserted from memory.
3. Negative-control rows (expected-reject: no antecedent, ambiguous
   reference, factor mismatch) are scored separately as reject/accept.
   They are never averaged into held-out accuracy, because a model could
   gain accuracy by accepting everything while failing every control.

## Scoring rule

- Primary score, per arm: fraction of held-out rows answered exactly as
  labelled. Report counts (correct / total), not only percentages, so a
  small denominator cannot hide behind a large-looking percentage.
- Report the score split by language (English rows, Bangla rows) as well
  as combined. A combined gain driven by one language while the other
  regresses must be visible, not averaged away.
- Report the score split by factor combination where rows carry factor
  tags, so an unseen-combination failure is distinguishable from a
  single-factor failure.
- Paired comparison: because both arms answer the same rows, also report
  the four paired counts — both correct, only-with correct, only-without
  correct, both wrong. The headline delta is
  (only-with − only-without) / total held-out rows.
- Ties: an exact tie (delta = 0) is a result, reported as "no measured
  difference", never rounded into a win for either arm.
- Empty or missing answers count as wrong in that arm and are also
  counted separately, so silence cannot masquerade as a wrong-but-close
  answer.
- A run with zero held-out rows, or with either arm missing, produces no
  score at all; the report must say "not run / incomplete", not 0%.

## Falsifier, stated before any run

The debt-input claim is supported only if, on held-out rows, arm A beats
arm B by a margin stated in the run report before the run starts, with
negative controls not regressing. If the delta is zero, negative, below
the pre-stated margin, or bought by failing negative controls, the claim
is not supported by that run — however good training loss looks. Changing
the margin after seeing results invalidates the run as evidence.

## What this spec does not prove

- It does not prove the debt definition is the right one; it only tests
  the definition in force, as an input, on these rows.
- It does not prove Bangla correctness (owner-unreviewed, above).
- It does not prove generalisation beyond the factor combinations present
  in the held-out set.
- CI passing on the repository does not validate this spec's content; CI
  checks code, this file is prose. The spec stands or falls by whether a
  future run follows it and reports honestly.

## Run report checklist (for whoever runs it)

Record: debt definition version; training and held-out row counts and
their source files; overlap check result; seed and budget for both arms;
per-language and per-combination counts; the four paired counts; negative
control results per arm; the pre-stated margin; and the verdict against
the falsifier, including "not supported" when that is the answer.
