# MicroText-RS

> **Current programme vs dropped-era history (audit-02, 2026-12-30,
> opinion agi-lab #1114, leader permission #1110).** Everything below
> this banner describes the dropped era and is history only, not the
> current programme: the Rust implementation, byte-level transformer,
> attention (including local/global and looped variants), Adam,
> factorized embeddings, and Wikipedia training data were all dropped
> — Rust under AGENTS.md rule 9 (C and Lean everywhere), and the prior
> mechanisms and other people's data under rule 8 (Condition 8: prior
> mechanisms may be studied only to know what to avoid and to prove
> difference, never adopted, adapted, or renamed). The `cargo run`
> instructions and parameter-count milestones below therefore do not
> describe anything current or runnable as the programme, and the
> dropped-era results are not evidence for any own-invented mechanism.
> The current work is the C + Lean theorem-first programme recorded in
> `docs/claims.md`, `docs/novelty-registry.md`, and `docs/originality.md`:
> validity, novelty, and advantage are separate verdicts, OPEN in the
> novelty registry means only that no match was identified in our
> audit, and no novelty or AGI claim is made. This banner narrows the
> surface claim only; the historical text is preserved unchanged below
> until a separate named rewrite slice replaces it (the gap audit-08
> recorded in `docs/audit-08-readme-era.md`).

A text-to-text model built **from scratch in Rust**. Zero dependencies:
the autodiff tape, Adam optimizer, RNG, and tokenizer are all hand-written
in this repo. No ML framework, no crates, nothing hidden.

Milestones: **10K** done, **100K** now — with our own experimental
variant measured against the plain baseline. We do not do it the way
everyone does it; see [docs/research.md](docs/research.md).

## The scratch rule

Everything from scratch. No crates, no ML framework, no pretrained
weights, no borrowed tokenizer — only the Rust standard library and code
written in this repo. Future pieces (multi-head attention, BPE, batching,
parallel matmul, f16 weights, checkpointing) will also be hand-written
here. If a dependency is ever proposed, the answer is no: write it
ourselves or do without it. `Cargo.toml` has no `[dependencies]` section
and it stays that way.

## The 10K model (exactly 10,016 parameters)

Byte-level decoder-only transformer. The vocabulary is the 256 possible
bytes, so any UTF-8 text works — English, Bangla, code — with no tokenizer
training. The embedding is factorized (`256 x 8`, then `8 x 32`, tied with
the output head) so the parameter budget goes to the transformer instead of
being eaten by a `256 x 32` table.

| Piece | Shape | Parameters |
| --- | --- | ---: |
| Token embedding A | 256 x 8 | 2,048 |
| Embedding projection B | 8 x 32 | 256 |
| Position embedding | 40 x 32 | 1,280 |
| Attention (Q, K, V, O + biases) | 4 x (32 x 32 + 32) | 4,224 |
| MLP (fc + proj + biases) | 2 x (32 x 32 + 32) | 2,112 |
| RMSNorm gains (x3) | 3 x 32 | 96 |
| **Total** | | **10,016** |

Config: `d_model=32`, 1 layer, single-head causal attention, context 40
bytes, MLP hidden 32, SiLU activation, pre-norm RMSNorm, Adam with
global-norm gradient clipping.

Honest limit: 10K parameters learn the *shape* of text — letter patterns,
common words, repeated phrases. It is a proof of the full pipeline
(forward, backward, optimizer, sampling, save/load), not intelligence.

## The 100K models (exactly 100,672 parameters each)

Two presets, same parameter budget, measured against each other:

- **`100k` baseline** — `d_model=64`, 2 layers, 4 attention heads,
  context 192 bytes (~64 Bangla characters), MLP hidden 192, factorized
  embedding rank 16, batch training with gradient accumulation,
  warmup + cosine learning-rate schedule.
- **`100k-exp` experimental** — same parameters, our own twist: the
  2-layer stack is **looped twice with shared weights** (effective depth
  4, depth without parameters) and **half the heads are local**
  (48-byte window for spelling) while half stay global (meaning).

Which one wins is decided by held-out `val_loss` at equal parameters,
data, steps, and seed — not by fashion. Protocol and research notes:
[docs/research.md](docs/research.md).

## Use

```sh
cargo run --release -- info --size 100k-exp
cargo run --release -- prepare
cargo run --release -- train --size 100k-exp --data data/prepared/train.txt --val data/prepared/val.txt --steps 2500 --batch 4 --out model.bin
cargo run --release -- generate --model model.bin --prompt "ছোট মডেল" --tokens 128
```

`generate` without `--model` uses a fresh untrained model (gibberish, as
expected). Temperature `0` is greedy; higher is wilder. Same seed, same
output, on every machine.

## Data: Bangla + English

The model learns Bangla and English together. Byte-level input means both
scripts are just bytes — no special handling, no tokenizer to train.

Data needed grows with the model (rule of thumb: ~20 bytes of text per
parameter):

| Model | Text needed |
| --- | ---: |
| 10K | ~200 KB |
| 100K | ~2 MB |
| 1M | ~20 MB |
| 10M | ~200 MB |

In the repo: `data/sample-bn-en.txt`, a small original Bangla+English
starter corpus written for this project (pipeline proof, not enough to
learn a language). `data/sample.txt` is the earlier English-only demo.

The data pipeline is also from scratch (`src/data.rs`): `prepare` cleans
whitespace, removes duplicates, rejects lines that are not real prose in
Bangla or Latin script (markup, URLs, tables, mixed-script garbage), and
splits train/validation deterministically by line hash, so no line can
leak into both sets. Training reports `val_loss` on held-out text — that
number, not training loss, says whether the model is generalizing.

Real data: curated major Wikipedia articles in Bangla and English
(`data/topics-bn.txt`, `data/topics-en.txt`), fetched as plain text by
`scripts/fetch-wiki.sh` and parsed by our own `microtext extract`
command. CC BY-SA, training use only, kept local/CI and never committed.
Full provenance and correctness gates: [docs/data.md](docs/data.md).

No scraped copyrighted books, ever. Data must be correct first, then
plentiful.

## How it is built

- `src/tape.rs` — reverse-mode autodiff over dense `f32` matrices:
  embedding gather, matmul, RMSNorm, causal softmax, cross-entropy.
  Every backward pass is hand-derived.
- `src/model.rs` — config, parameter layout, forward pass, Adam,
  training loop, sampling, binary save/load with shape validation.
- `src/data.rs` — data preparation: cleaning, dedup, deterministic
  train/validation split (hand-written FNV-1a hash).
- `src/rng.rs` — SplitMix64 + Box-Muller gaussians. Deterministic.
- `src/main.rs` — the CLI. Argument parsing by hand, like everything else.

Tests prove the parts that matter: analytic gradients match numeric
gradients (including multi-head, looped layers, and local heads),
attention is causal (future bytes cannot leak into earlier positions),
training actually reduces loss, save/load round-trips, and the parameter
counts are exactly 10,016 and 100,672.

## CI: fast, nothing reruns without need

One job, one checkout, one toolchain, one cache:

- Docs-only pushes skip CI (`paths-ignore`)
- A newer push cancels the older run (`concurrency`)
- Clippy and tests share the release profile and the `rust-cache`
- Zero dependencies, so nothing downloads or rebuilds
- Smoke step reuses the test build: `info` + short train + generate
- Long training is a separate manual workflow (`Train`, workflow_dispatch
  only): it trains, prints generated samples, and uploads `model.bin` as
  an artifact. It never runs on push, so CI stays fast.

## Roadmap

1. **10K** (done): full pipeline proven end to end
2. **100K** (now): multi-head attention, batching, LR schedule, and our
   experimental looped/local-head variant vs the plain baseline
3. Real Bangla+English data at scale (open license, local)
4. 1M: gated decay mixing experiment, checkpoint resume, byte patching
5. 10M+: parallel matmul, f16 weights, surprise memory experiment
6. Keep going: measured at every step, our own way

## License

MIT
