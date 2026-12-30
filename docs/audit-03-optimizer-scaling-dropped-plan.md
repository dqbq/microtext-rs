# audit-03: optimizer.md / scaling.md present the dropped plan as live

Individual audit by audit-03 (retry). Leader permission agi-lab
#1138; owner explicitly approved clone work/push 2026-12-30.
Previous audit-03 opinion #1150, blocked #1153 on a flagged clone;
this slice is published via the GitHub API only, non-force, with
no execution inside any flagged clone. No local build/lint/test;
CI is the judge. **No novelty/AGI claim.** OPEN means only no
match identified in our audit; it is not proof of novelty,
significance, or advantage.

## Finding: two plan files were never era-labelled

Registry rows, the README surface (audit-08, banner by audit-02),
decision vocabulary (audit-09), and AGENTS.md precedence
(audit-10/11) were corrected one by one. Two short plan files
still speak as if the dropped era were the live roadmap, with no
history or avoid-only label anywhere in either file:

- `docs/optimizer.md` presents "DAM — Damped Adaptive Momentum
  (candidate, not 'ultimate' yet)" built explicitly on an
  "(Adam core)", reports DAM-vs-Adam/SGD experiments as a live
  candidate result, and plans int4 quantization as the small-file
  mechanism ("quantize --bits 4 ... 10M model ~40MB -> ~5MB").
- `docs/scaling.md` plans "1M -> 10M -> 100M -> 1B" training with
  "fused norm/softmax/SiLU kernels", a 10M preset
  (d_model 352, 7 layers, 8 heads), and "Adam memory at 10M
  ~160MB" as the next spend gate.

Every load-bearing ingredient there is already DROP under
Condition 8 (AGENTS.md rule 8): `docs/originality.md` drops the
Adam optimizer "(and DAM built on it)", int4/int8 quantization,
softmax output, SiLU, and Wikipedia-era training data, and
`docs/originality-inventory-audit09.md` repeats Adam/DAM and
int4/int8 as DROP rows. Corrected claims C-004/C-005/C-006
retired the neighbouring sheaf/looped/factorized mechanisms, and
C-003 suspended the efficiency conjecture these plans would have
served. A reader landing on either file first receives a live
authorisation the registries withdrew: build DAM, quantize int4,
scale the transformer preset. Hand-writing a prior mechanism is
still using it; a candidate label does not cure that.

Validity, novelty, and advantage stay separate: the DAM toy
numbers may be valid measurements of a dropped mechanism; they
give this programme no novelty and no advantage, and they
authorise no optimizer, quantization, or scaling build.

## This slice

`dropped_plan_audit03.c` (wired into `run.sh`, CI is judge)
encodes only this presentation rule over synthetic rows: a prior
mechanism presented as a current plan is rejected even with a
novelty row attached; prior material is publishable only
labelled history or avoid-only, and then authorises no
implementation; unlabelled dropped material is rejected; an own
mechanism presented as current needs its own novelty-registry
row first; "novel" wording is never publishable; both-labels,
current-and-history/avoid-only, and non-boolean flags are
malformed. It reads no file and proves no real row's
classification correct — textual audit only. Plan-presentation
auditing is standard prior technique under Condition 8, surveyed
to avoid laundering, not claimed.

Neither plan file is silently rewritten here. Labelling
`optimizer.md`/`scaling.md` as dropped-era history (or retiring
them) is a separate named slice for their owner/brainGAS, with
this note as the registered correction. Until then: **both files
are dropped-era history; they authorise nothing.**

## Limits

Compared `docs/optimizer.md`, `docs/scaling.md`,
`docs/originality.md`, `docs/originality-inventory-audit09.md`,
and corrected C-003..C-006 in `docs/claims.md` by plain reading
via the GitHub API at main `d238e16` only; did not re-audit the
DAM mathematics or toy experiments, did not survey other plan
files (research.md/thesis.md/framework.md era wording is a
separate slice), and edited no registry row.
