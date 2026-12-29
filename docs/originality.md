# Originality inventory — condition 8 audit (2026-12-29)

## Dropped / to replace (prior inventions in current model)
- Transformer attention, multi-head, causal softmax: prior. DROP.
- RMSNorm, SiLU, residual stream layout: prior. DROP.
- Adam optimizer (and DAM built on it): prior base. DROP.
- Cross-entropy loss, softmax output: prior. REPLACE with own loss.
- Learned embedding + tied head: prior pattern. REPLACE.
- Wikipedia corpus (others' writing): prior data. DROP as training
  data; only our own generated/written text may train the model.
- Federated shard averaging, int4/int8 quantization: prior. DROP.
- Backprop/autodiff tape concept: prior mathematics. Our tape code
  is ours; the chain-rule method itself is classical — flagged for
  user ruling: mathematics itself cannot be un-invented.
- Byte-level modelling, train/val split, LR schedules: prior ideas.

## Ours (keep)
- Causal Interaction Algebra, intrinsic interaction order, HOS-A/B1/B2,
  F1-F4 theorems (audited, novelty still open).
- Mother-child curriculum generator and its dialogue text.
- Experiment framework rules, manifest hashing usage.
- All code text written in this repo.

## Consequence
Current 10M transformer training violates condition 8 and is stopped.
Next model must be designed from our mathematics first: own sequence
operator, own learning rule, own loss, own data. That is the PhD
program already framed in docs/causal-interaction-algebra.md.
