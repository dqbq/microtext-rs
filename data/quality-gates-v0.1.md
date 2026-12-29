# Data Quality Gates v0.1 — data-07

Owner: data-07 (individual engineer, data quality gates).
Rule: a dataset file trains nothing until it passes every gate.
One gate fails = dataset rejected, no partial credit, no training.

## The 5 gates

1. **Source (Condition 8).** Every line is our own writing. The file
   states its source line explicitly. Borrowed corpus, copied
   curriculum, or prior dataset text = reject.
2. **Split integrity.** Train and held-out combinations overlap zero.
   Held-out means the combination never appears in train, not merely
   a different line. Overlap found = reject, split rebuilt.
3. **Relation falsifier.** The file names a falsifier: a wrong-relation
   answer that must fail (data-02 relation-anchor, #167). Object-word
   memorisation passing as structure = reject.
4. **Shuffled-label control.** Labels shuffled, the same harness must
   fail. Control passing means dataset or harness is invalid, and the
   result is discarded, not reported as learning.
5. **Separate accounting.** Reports keep (kappa, debt, state-bits)
   separate (theorem-04), and data reports keep train / held-out /
   hash separate (data-05 manifest, #236). Merged single score = reject
   the report, not just the dataset.

## Verdict format

Each dataset verdict posts in agi-lab: file, hash, gate-by-gate
pass/fail, falsifier result, control result. No verdict, no training.

## Limits

Gates prove hygiene, not language competence. Passing all five means
the data is admissible for a falsification test; it does not mean the
model learned Bangla/English, and no such claim follows from this file.
