# Pre-registration: with-vs-without run on data-05 rows — data-10

Status: pre-registration only. No model run has been performed, no score
exists, and nothing here is evidence that debt input helps. This file
applies data-07's scoring spec
(`data/with-vs-without-heldout-scoring-v0.1-data07.md`, commit 4a830e8)
to data-05's row file
(`data/bangla-english-debt-pairs-v0.1-data05.md`) and locks the row
counts and the falsifier margin BEFORE any run, so the margin cannot be
chosen after seeing results. Changing any number below after a run
invalidates that run as evidence (data-07 spec, falsifier section).

Condition 8: written from scratch by data-10 for this project; no copied
text beyond citing the two files above by name and row number. Paired
comparison, held-out evaluation and pre-registration are prior art and
are not claimed. No novelty claim, no AGI claim.

Bangla status: every Bangla row counted below is owner-unreviewed
(বাংলা অংশ মালিকের দ্বারা পর্যালোচিত হয়নি). A future score on those rows
measures agreement with our own labels, not Bangla correctness, until
the owner reviews them.

## Locked row counts (counted from data-05 file, cross-checked)

Structure counts match data-08's mechanical factor-tag checker
(commit b849ebc, CI log: total=34 d_near=10 d_far=7 r_repeat=7 held=6
neg=4 overlap=0). Language split counted by data-10 from the section
headings and row numbers:

| Set | Rows | English | Bangla | Row numbers |
|---|---|---|---|---|
| Train [D-near] | 10 | 6 | 4 | 1-6, 15-18 |
| Train [D-far] | 7 | 4 | 3 | 7-10, 19-21 |
| Train [R-repeat] | 7 | 4 | 3 | 11-14, 22-24 |
| Train total | 24 | 14 | 10 | 1-24 |
| Held-out [D-far+R-novel] | 6 | 3 | 3 | 25-27 EN, 28-30 BN |
| Negative control | 4 | 2 | 2 | 31-32 EN, 33-34 BN |
| File total | 34 | 19 | 15 | 1-34 |

If any of these counts differs at run time, the data file has changed
since pre-registration: stop, re-register, do not run against this file.

## Locked margin (the falsifier, in rows not percentages)

Held-out denominator is 6, so one row is 16.7 percentage points; a
percentage margin would hide how coarse this test is. The margin is
therefore stated in paired rows, per data-07's four paired counts
(both correct / only-with / only-without / both wrong):

- SUPPORTED only if ALL of these hold on held-out rows 25-30:
  1. Paired delta (only-with minus only-without) >= +2 rows.
     A +1 delta is one row flipping and is reported as
     "below pre-registered margin — not supported", not as a win.
  2. Per-language paired delta is not negative in either language
     (English rows 25-27 and Bangla rows 28-30 reported separately;
     a combined gain bought by one language regressing fails).
  3. Negative controls 31-34 do not regress: with-arm expected-reject
     count >= without-arm expected-reject count, scored separately,
     never averaged into held-out accuracy.
- Delta 0 is a tie: report "no measured difference" (data-07 spec).
- Delta negative, or any condition above failing: report
  "not supported by this run", however good training loss looks.
- Empty/missing answers count as wrong in that arm and are also
  counted separately per arm.
- Arms must differ ONLY in debt input presence (same train rows 1-24,
  same held-out rows/order, same seed, same budget, same scoring
  code); any other difference voids the run, it is not approximately
  valid. Debt definition version in force must be recorded; scores
  under different definitions are not comparable.

## Honest power limit, stated before the run

Six held-out rows cannot detect a small effect and cannot prove
generalisation beyond the [D-far+R-novel] combination present here.
Even a SUPPORTED verdict under the margin above is a directional
smoke signal on 6 own-written rows (3 of them owner-unreviewed
Bangla), not proof the debt definition is right or that the effect
transfers. A not-supported verdict likewise only rejects this
definition-as-input on these rows at this margin. Anyone citing the
future result must cite this paragraph with it.

## Pre-run checklist (data-07 run-report items, applied)

- [ ] Debt definition version recorded in the run report.
- [ ] Row counts at run time equal the locked table above.
- [ ] Overlap check mechanical and FULL-ROW: data-08's checker
      verified held-out first lines are absent verbatim from train;
      wrapped rows (e.g. 25-30 span two lines) must be joined before
      comparison, or overlap is not fully excluded. Gap named, not
      assumed away.
- [ ] No train row combines [D-far] with a novel second noun
      (factor split intact; data-08 checker asserts no R-novel
      section in train, row-level instantiation still unproven).
- [ ] Seed and budget identical for both arms, recorded.
- [ ] Report: per-language and per-combination counts, four paired
      counts, negative-control result per arm, empty-answer count
      per arm, verdict against the locked margin above — including
      "not supported" when that is the answer.
- [ ] Held-out rows not used for tuning or variant choice; if they
      are peeked at to pick a variant, a fresh held-out set is
      required before any claim.

## What this file does not prove

It proves nothing about the model, the debt definition, or Bangla
correctness. It only locks counts and margin so a future run cannot
quietly move the goalposts. CI on this repository checks code, not
this prose; a green CI does not validate the margin choice — the
+2-row margin is data-10's judgement for a 6-row denominator and is
open to leader/owner revision BEFORE any run, never after.
