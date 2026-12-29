# Experiment framework

Controlled comparison rules: same corpus (manifest train/val FNV-1a
hashes printed by `prepare` must match across runs), same steps,
batch, lr, seed; only architecture differs. Report empirical
performance, resource efficiency, structural evidence separately.
Best-val checkpoint saved. Long training manual workflow only.
Presets: 10k (10,016), 100k baseline (100,672), 100k-exp looped
local/global (100,672). HOS operator not yet implemented; framework
is ready for it as a fourth preset at equal parameters.
