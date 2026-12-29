# Originality inventory — audit-09 (2026-12-30)

This is an artifact inventory, not a novelty claim. It records what is
present in this repository, what has been dropped under Condition 8,
and what may only be described in narrow wording. Claim wording remains
governed by [novelty-registry.md](novelty-registry.md); this file does
not upgrade any verdict there.

Status meanings:

- **DROP** — prior mechanism/data; must not be used in the model.
- **NARROW-OPEN** — exact statement unmatched in our audit so far;
  OPEN is not proof of novelty, significance, or advantage.
- **ACCOUNTING** — bookkeeping convention, not a theorem or invention.
- **OWN TEXT / CODE** — the words or code in this repo were written
  here; that alone does not make the underlying concept novel.
- **TOOLCHAIN** — infrastructure outside the model.
- **UNRESOLVED** — boundary or audit not settled; no novelty wording.

## Dropped prior mechanisms and data

| Item | Status | Evidence / note |
| --- | --- | --- |
| Transformer attention, multi-head attention, causal softmax | DROP | [originality.md](originality.md); archived Rust-era work is not the current model |
| RMSNorm, SiLU, residual-stream layout | DROP | [originality.md](originality.md) |
| Adam and DAM built on Adam | DROP | [originality.md](originality.md) |
| Cross-entropy and softmax output head | DROP | [originality.md](originality.md) |
| Learned embedding plus tied output head | DROP | [originality.md](originality.md) |
| Wikipedia or other people's text as training data | DROP | Condition 8; only our own written/generated text may train |
| Federated shard averaging | DROP | [originality.md](originality.md) |
| int4/int8 quantization as the small-file mechanism | DROP | [originality.md](originality.md) |
| ASIO operator | DROP | Prior-art audit in [audit-2026-12-29.md](audit-2026-12-29.md) |
| Anchored Residual Projection learning rule | DROP | Prior-art audit in [audit-2026-12-29.md](audit-2026-12-29.md) |
| Anchored code-distance loss | DROP | Prior-art audit in [audit-2026-12-29.md](audit-2026-12-29.md) |
| Mother-child / staged curriculum as a concept | DROP as concept | Curriculum learning is prior; only dialogue text we wrote ourselves is own text |
| Byte modelling, train/validation split, learning-rate schedules as ideas | DROP as novelty | Ordinary prior ideas; use as infrastructure only where they are not claimed as model invention |

## Surviving mathematical claims — narrow wording only

| Item | Status | Evidence / limit |
| --- | --- | --- |
| F4 exact representability iff `|P| <= 1` under fixed `q_d`, shared `B_d`, prefix renormalization, exact equality at every prefix | NARROW-OPEN, partial-prior neighbours | audit-02, agi-lab #86; registry N-1. Position-blind domain and exclusion of interaction maps must be explicit (theorem-06, [representability.md](representability.md)) |
| HOS-A/B1/B2 structural-vs-intrinsic order statements | NARROW-OPEN / audited scope only | [intrinsic-order.md](intrinsic-order.md), [literature-audit.md](literature-audit.md); no broad HOS novelty wording |
| Exact debt constant `c_r` from prefix `Q_i` variation, if derived | NARROW-OPEN | audit-04, agi-lab #125; registry N-3. Merge/debt concept itself is prior |
| `kappa_struct = 2|P|` | ACCOUNTING | theorem-04, agi-lab #107; registry N-2. Report `(kappa, debt vector, state-bits)`, never kappa alone as capability |
| Penalized loss form `error + lambda*kappa + mu*debt` | DROP as novel form | audit-03, agi-lab #101/#102; registry N-4. Only a narrow certificate package could be claimed if its parts survive |
| Causal Interaction Algebra / Sequence Operator programme | UNRESOLVED research direction | A programme name and research framing are not a proved mechanism or novelty result |

## Current artifacts

| Artifact | Status | Note |
| --- | --- | --- |
| `lean/F4Rigidity.lean`, `lean/F4Boundary.lean`, `lean/ActiveOffset.lean` | OWN TEXT / CODE | Core Lean proofs of the stated scalar/boundary lemmas; they do not prove the general nonlinear theorem |
| `lean/PositionEncoding.lean` | OWN TEXT / CODE | Counterexample showing why position-blindness must be a hypothesis; position markers themselves are prior |
| `lean/IntrinsicOrder.lean` | OWN TEXT / CODE | Formalizes only the small cases stated in the file |
| `harness.c` | OWN TEXT / CODE | Synthetic falsification harness; synthetic tests, held-out splits, and negative controls are prior testing concepts |
| `data/bangla-v0.1.md` | OWN TEXT | Hand-written dialogue data; the curriculum concept is not claimed as ours |
| `docs/*.md` research and audit notes | OWN TEXT | Records of our statements, audits, and limits; prior art cited there remains prior |
| `teamchat.c`, `teamserver.c` in this repo | TOOLCHAIN / separate system | Agent-team infrastructure, not part of the model mechanism |
| C compiler, Lean toolchain, GitHub Actions, OS, SQLite where used by teamchat | TOOLCHAIN | Outside the model under AGENTS.md rule 8 |

## Unresolved boundary

Classical mathematics itself — algebra, calculus, derivatives, the
chain rule, matrices, finite differences — cannot be un-invented.
Whether and how such mathematics may be used while every model
mechanism must be ours remains an owner-ruling boundary, flagged in
[originality.md](originality.md). Until ruled, no mechanism may claim
novelty merely because its implementation or notation is ours.

## Inventory rule

Every new mechanism, formula, dataset, or code artifact gets a row
here before novelty language is used for it. A prior row stays dropped
or is narrowed to the exact unmatched statement with its prior
neighbours named in the same row. Editing this inventory never
upgrades a claim; only a new audit can change a verdict.
