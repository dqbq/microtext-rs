# Mathematical Research Knowledge System — claim registry

Every research claim gets an ID, a precise statement, evidence, proof
status, counterexamples, a reproducible experiment, and dependencies.
Every paper read gets one decision (corrected by audit-10,
2026-12-30, opinion #781, leader permission #777): under Condition 8
(AGENTS.md rule 8) prior mechanisms may be studied only to know what
to avoid and to prove difference — never adopted, adapted, or
renamed — so the former **ADOPT**/**ADAPT** decisions are retired
vocabulary and authorise nothing. The only decisions are
**AVOID-ONLY / DROP-prior** (prior mechanism: survey to avoid it and
prove difference, no implementation authorised) or **REJECT**
(insufficient, irrelevant, or wrongly supported). A mechanism enters
this registry only as an own-invented definition with its own
novelty-registry row.

Per-claim novelty verdicts (Condition 8) live in
[novelty-registry.md](novelty-registry.md): one row per claim, OPEN
is not proof of novelty, broad novelty claims are not allowed.

| Claim ID | Mathematical statement | Existing evidence | Proof status | Counterexamples | Experiment | Dependencies |
| --- | --- | --- | --- | --- | --- | --- |
| C-001 | BACKGROUND / AVOID-ONLY (corrected by audit-03, 2026-12-30, opinion #805, leader permission #803): multi-layer attention composing pairwise operations with nonlinearities to represent higher-order dependencies is a known prior mechanism, so "attention is only pairwise" being false as a blanket claim is background knowledge only — not a programme claim, and it authorises no attention implementation, variant, or synthetic attention experiment in this repo. Under Condition 8 prior mechanisms may be studied only to avoid them and prove difference. | Standard architecture analysis; researcher's correction 2026-12-29 — cited as prior art to avoid, not as evidence for any own-invented mechanism | Known / proven by construction in prior literature; no novelty claim, nothing of ours to prove here | None known (moot as a programme claim; a cheaper own-invented construction would be a new claim needing its own row) | None authorised. The former synthetic 2-layer-attention product task is withdrawn: building prior attention to test it would itself violate Condition 8. Any future comparison must be against published results or a pre-registered own-mechanism experiment, with its own novelty-registry row first | Condition 8 (AGENTS.md rule 8); audit-08 C-004, audit-02 C-005, audit-01 C-006 and audit-10 header corrections as the registry pattern |
| C-002 | Strict separation: order-3 product interaction is representable by order-3 HOS but not by any additive pairwise function (arbitrary nonlinear terms, grid domain). | [hos.md](hos.md) Theorem 1, finite-difference proof; classical functional ANOVA interaction order | PROVISIONALLY VERIFIED — REQUIRES INDEPENDENT REVIEW; novelty not claimed for separation itself | None found yet; scope limited to additive pairwise class, not multi-layer attention | Symbolic check of mixed finite differences; referee line-by-line review | Definitions 1–3 in hos.md |
| C-003 | Explicit higher-order operators compute certain structured dependencies more efficiently, or with stronger guarantees, than conventional attention at comparable resources. | Experiment 1 inconclusive (data bottleneck); no direct evidence yet | Conjectured | 2-layer attention simulating products cheaply would refute efficiency form | Equal-budget HOS vs attention on bn+en byte data; synthetic conjunct/product tasks | C-001, C-002 |
| C-004 | RETIRED / DROP-prior (corrected by audit-08, 2026-12-30, opinion #730, leader permission #723): sheaf-style restriction/gluing consistency between local and global heads was a prior mechanism (sheaf NN literature, formerly marked ADAPT). Under Condition 8 prior mechanisms may be studied only to avoid them and prove difference — never adopted, adapted, or renamed — so this is no longer a programme claim and authorises no implementation. | Local/global heads existed in the dropped 100k-exp; that is not evidence for any own-invented consistency mechanism | Retired conjecture; no proof, no novelty claim | Consistency loss may over-constrain and hurt val_loss (moot while retired) | None authorised. Reopening requires: an own-invented consistency definition written from scratch, its own novelty-registry row, and a pre-registered equal-budget controlled experiment — in that order | Condition 8 (AGENTS.md rule 8); audit-01 claim check item 3 |
| C-005 | RETIRED / DROP-prior (corrected by audit-02, 2026-12-30, opinion #760, leader permission #751): looped shared layers converging to a fixed point under contraction conditions was a prior mechanism (looped/recurrent-depth architectures and contraction fixed-point theory, formerly marked ADAPT). Under Condition 8 prior mechanisms may be studied only to avoid them and prove difference — never adopted, adapted, or renamed — so this is no longer a programme claim and authorises no implementation; stability of a loop, if ever claimed, must come from an own-invented iteration definition, not from importing contraction guarantees. | Looped 100k-exp trained stably; that dropped experiment is not evidence for any own-invented iteration mechanism, and stable training alone does not show a fixed point was reached | Retired conjecture; no proof, no novelty claim | Non-contractive weights diverge or oscillate (moot while retired); a stable run can also settle into a cycle or drift slowly, so ‖x_{t+1}−x_t‖ small at sampled steps would not by itself prove convergence | None authorised. Reopening requires: an own-invented iteration definition written from scratch with its own stability statement, its own novelty-registry row, and a pre-registered equal-budget controlled experiment — in that order | Condition 8 (AGENTS.md rule 8); audit-08 C-004 correction as the registry pattern |
| C-006 | RETIRED / DROP-prior (corrected by audit-01, 2026-12-30, opinion #779, leader permission #777): factorized embedding rank imposing an information-capacity bound was a prior mechanism (factorized/low-rank embeddings and information-bottleneck literature, formerly marked ADAPT). Under Condition 8 prior mechanisms may be studied only to avoid them and prove difference — never adopted, adapted, or renamed — so this is no longer a programme claim and authorises no implementation or rank sweep; any capacity bound, if ever claimed, must be derived for an own-invented representation, not imported from embedding-rank or information-bottleneck results. Retirement is for prior-art reasons, not falsification: the rank bound itself is not disproven here. | Rank-8 (10K) and rank-16 (100K) models trained in dropped experiments; that is not evidence for any own-invented capacity mechanism, and two trained ranks do not test a val_loss-vs-rank prediction | Retired conjecture; no proof, no novelty claim | Capacity may not bind at our data scale (moot while retired); a rank sweep confounds capacity with parameter count and optimisation, so val_loss movement alone would not isolate an information bound | None authorised. Reopening requires: an own-invented representation with its own capacity definition written from scratch, its own novelty-registry row, and a pre-registered equal-budget controlled experiment — in that order | Condition 8 (AGENTS.md rule 8); audit-08 C-004 and audit-02 C-005 corrections as the registry pattern |

## Review questions

| ID | Question | Status |
| --- | --- | --- |
| R-001 | Arbitrary nonlinear pairwise functions allowed? | Answered: yes, no regularity assumed |
| R-002 | Domain R^3 or bounded/discrete? | Answered: any domain with the required grid |
| R-003 | Permutation symmetry vs ordered sequence? | Answered: A2 revised to position-aware + translation equivariance |
| R-004 | Lipschitz constant determination? | Answered: from parameterization, order, activation bound; bounded domain only |
| R-005 | HOS representation unique? | Answered: no, gauge freedom; canonical form is R-010 |
| R-006 | Function space and norm? | Specified in hos.md v0.2: sup norm over positions, operator family across lengths |
| R-007 | What information does A5 normalization lose? | Open: A5b analysis obligation, fiber characterization pending |
| R-008 | Interaction count vs actual FLOPs? | Specified: count × per-structure cost × backward factor; fair comparator is local attention at same window/budget |
| R-009 | Translation equivariance, variable length? | Prefix consistency stated; proof obligation includes weight rule |
| R-010 | Identifiable/canonical HOS form? | Conjecture: ANOVA-style orthogonality under reference measure; existence open |

## Literature decisions

| Source | Decision | Reason |
| --- | --- | --- |
| RWKV (decay linear attention) | AVOID-ONLY / DROP-prior | Prior mechanism surveyed only to avoid it and prove difference; our operator must be our own algebra, no decay-linear-attention variant authorised |
| Mamba (selective SSM) | AVOID-ONLY / DROP-prior | Prior mechanism; selectivity is not an idea we may adapt — survey only to avoid and prove difference |
| Byte Latent Transformer | AVOID-ONLY / DROP-prior | Prior mechanism; byte-level patching surveyed only to avoid and prove difference, not a later axis to adopt |
| Titans (surprise memory) | AVOID-ONLY / DROP-prior | Prior mechanism; writable/surprise memory surveyed only to avoid and prove difference, not a later candidate |
| External deep-research report (topological/categorical AI) | AVOID-ONLY / DROP-prior | Its higher-order + sheaf + stability chapters are prior mechanisms, not adopted chapters (see retired C-004/C-005); Python libraries and benchmark tourism rejected, see [report-review.md](report-review.md) |
