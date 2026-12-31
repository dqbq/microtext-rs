> **Dropped-era history, not the current programme (audit-122,
> 2026-12-31, claim agi-lab #4683, leader permission #4681).**
> Everything below this banner is the 2026-12-29 research
> direction preserved as history only. It authorises nothing
> and is not evidence for any own-invented mechanism. In
> particular:
>
> - "What we are trying ourselves" names prior mechanisms
>   retired in `docs/claims.md` under Condition 8 (AGENTS.md
>   rule 8: prior mechanisms may be studied only to avoid
>   them and prove difference, never adopted, adapted, or
>   renamed): factorized tied embedding is C-006 RETIRED /
>   DROP-prior, looped shared layers are C-005 RETIRED /
>   DROP-prior, and mixed local/global heads are C-004
>   RETIRED / DROP-prior. The byte-level Rust model and
>   Wikipedia training are likewise dropped: Rust under
>   AGENTS.md rule 9 (C and Lean everywhere), other people's
>   data and mechanisms under rule 8.
> - The "next candidates" (RWKV/Mamba-inspired gated decay,
>   BLT-inspired entropy patching, Titans-inspired surprise
>   memory, product-key memory / mixture-of-experts) are not
>   a live queue. RWKV, Mamba, Byte Latent Transformer, and
>   Titans are AVOID-ONLY / DROP-prior in the literature
>   decisions in `docs/claims.md`; an "inspired-by" variant
>   is still adaptation and authorises no implementation.
> - The central question's "provable advantages over
>   conventional architectures" is not a live claim:
>   multi-layer attention is C-001 BACKGROUND / AVOID-ONLY
>   prior art, the efficiency conjecture is C-003 SUSPENDED
>   / unestablished for undefined terms ("certain structured
>   dependencies", "comparable resources", "stronger
>   guarantees" were never defined), and building prior
>   attention as a comparator would itself violate
>   Condition 8 (see also R-008). No efficiency or advantage
>   claim may cite this file.
> - "Invent a new mathematical mechanism" and "Originality
>   is claimed only where it is real" state a target, not an
>   established result. Validity, novelty, and advantage are
>   three separate verdicts; OPEN in
>   `docs/novelty-registry.md` means only that no match was
>   identified in our audit; no novelty or AGI claim is
>   made, and a PhD degree is a university's to award.
> - The experiment protocol and log below are dropped-era
>   records (the log itself records C-003 still
>   unestablished); they are not evidence for any current
>   own-invented mechanism and authorise no rerun of the
>   dropped comparison.
>
> The controlling current documents are `docs/claims.md`,
> `docs/novelty-registry.md`, and `docs/originality.md`.
> This banner narrows the surface claim only, following the
> README (audit-02) and thesis (audit-12) banners; the
> historical text is preserved unchanged below until a
> separate named rewrite slice replaces it.
> `research_era_wording_audit122.c` guards this banner in CI.

# Architecture research: not the way everyone does it

## The research program

This project is run as PhD-level research in mathematics: the goal is
not to re-implement known architectures at bigger sizes, but to
**invent** — a new mathematical mechanism for sequence modeling, proven
on paper and measured in code, built entirely from scratch.

The central research question (sharpened by the researcher's decision
of 2026-12-29; full thesis direction in [thesis.md](thesis.md),
claim registry in [claims.md](claims.md), Chapter 1 draft in
[hos.md](hos.md)):

> Can we develop a mathematically rigorous higher-order algebra of
> sequence computation, using topological and categorical structures to
> characterize expressive power, local-global consistency, and dynamical
> stability, and establish when such operators provide provable
> advantages over conventional sequence-processing architectures?

The sequence operator is the mathematical core; topology is its
theoretical foundation and analytical tool. Higher-order structure of
the sequence is itself the fundamental unit of computation.

How we work, as researchers:

1. **Prior art first.** Survey what exists (below), cite it honestly,
   and state precisely what is *not* yet known or done. Originality is
   claimed only where it is real.
2. **Mathematics before code.** Every new mechanism starts as a
   definition: the operator, its complexity, its stability and gradient
   properties, what it can and cannot express. Conjectures are labelled
   conjectures until proven.
3. **Implementation from scratch.** The mechanism is implemented by
   hand in this repo, gradient-checked against numeric derivatives.
4. **Controlled experiments.** Equal parameters, data, steps, seed;
   held-out `val_loss` decides; ablations isolate each ingredient;
   negative results are recorded, not hidden.
5. **Write it up.** Each milestone becomes a paper-style report:
   problem, prior art, new mathematics, proofs, experiments, limits.
   Together they form a thesis.

Honest boundary: a PhD degree is awarded by a university, with a
supervisor and examination. This repo is the research itself — the
invention, the proofs, the experiments, and the writing — done to that
standard, whoever eventually examines it.

MicroText is built from scratch, and it will not just clone the standard
transformer recipe at bigger sizes. This file records what we studied,
what we are trying ourselves, and how every idea must prove itself:
**same parameter budget, same data, same steps, held-out `val_loss`
decides.** An idea that loses is removed, however fashionable it is.

## What the field is trying (surveyed 2026-12-29)

- **RWKV** — linear attention with per-channel time decay; trains in
  parallel like a transformer, infers like an RNN with constant memory.
  Lesson: decay/gating can replace pairwise attention for much of the
  sequence mixing. <https://aclanthology.org/anthology-files/anthology-files/anthology-files/pdf/findings/2023.findings-emnlp.936.pdf>
- **Mamba (selective SSM)** — a fixed-size recurrent state where each
  input token decides what to write and what to forget (input-dependent
  Δ, B, C). Linear time, no KV cache. Lesson: selectivity — the data
  itself controls memory. <https://arxiv.org/abs/2312.00752>
- **Byte Latent Transformer (BLT)** — tokenizer-free byte model that
  groups bytes into dynamically sized patches by next-byte entropy,
  spending compute where the data is complex. Lesson: our byte-level
  choice is sound; patching is a scaling axis for later, especially for
  Bangla where one character is 3 bytes.
  <https://arxiv.org/html/2412.09871>
- **Titans** — a neural long-term memory whose weights update at test
  time by gradient descent on an associative key-value loss, gated by a
  surprise metric, beside short-term attention. Lesson: memory can be a
  learned, writable module, not just a cache.
  <https://aiwiki.ai/wiki/titans_architecture>

We read these for mechanisms, not code. Everything in this repo is
hand-written; no implementation is copied.

## What we are trying ourselves

Already in the model, deliberately non-standard at this size:

1. **Factorized tied embedding** — `256 x rank` then `rank x d_model`,
   tied with the output head, so parameters go to reasoning, not tables.
2. **Looped shared layers** (`100k-exp`) — the layer stack runs twice
   with the same weights: effective depth 4 at the parameter cost of 2.
   Depth without parameters.
3. **Mixed local/global heads** (`100k-exp`) — half the heads attend
   only to the last 48 bytes (byte spelling, Bangla conjuncts), half
   attend globally (sentence meaning). Different heads, different jobs.
4. **Byte-level Bangla+English from day one** — no tokenizer, no vocab
   bias toward English.

Next candidates, in order, each behind the same experiment protocol:

5. **Gated decay mixing** — an RWKV/Mamba-inspired linear-time mixer
   beside or instead of some attention heads, hand-derived backward.
6. **Entropy patching** — BLT-inspired dynamic byte patches once the
   model is big enough that per-byte compute hurts.
7. **Surprise memory** — a Titans-inspired writable associative memory
   for long context, if context becomes the bottleneck.
8. **Product-key memory / mixture-of-experts** — capacity without
   proportional compute, if data outgrows parameters.

## Experiment protocol

- Compare at equal parameters, equal data, equal optimizer steps,
  equal seed. Report train loss, held-out `val_loss`, wall time, and
  generated samples in Bangla and English.
- The baseline is always the plain preset (`100k`); the challenger is
  `100k-exp` or its successor. Winner becomes the default; loser is
  documented here with its numbers and removed or kept behind a flag.
- Small data lies: conclusions from the 16 KB starter corpus are
  provisional until real Bangla+English data arrives.

## Experiment log

| Date | Comparison | Budget | Result |
| --- | --- | --- | --- |
| 2026-12-29 | 10k baseline, 20,000 steps | 10,016 params, starter corpus | val_loss 1.99 → 1.73; English word shapes, Bangla bytes broken (40-byte context ≈ 13 Bangla chars) |
| 2026-12-29 | 100k vs 100k-exp (Experiment 1) | 100,672 params each, 2,500 steps, batch 4, peak lr 0.003, starter corpus (13.8 KB train) | Best val_loss: baseline 1.688 @1,250 steps, experimental 1.686 @1,000 steps — a tie within noise. Both then overfit: final val_loss 2.21 / 2.24 while train loss fell to 0.76. Experimental took 8m36s vs baseline 5m34s (looped depth costs compute). Samples show Bangla word shapes and sentence punctuation, still gibberish. **Conclusion: inconclusive on architecture; data is the bottleneck** (13.8 KB vs ~2 MB needed at this size). Next: best-val checkpointing, then real data at scale, then re-run the comparison with multiple seeds. |

### Experiment 2 — Wikipedia bn+en, 100K baseline vs experimental (2026-12-29)

Both runs GREEN, 6,000 steps, batch 4, lr 0.003, best checkpoint at
final step for both (still improving, undertrained). Corpus fetch was
not identical between runs (bn identical 3,205,767 bytes; en fetch
differed), so this is not a perfectly controlled comparison:

- Baseline (run 52480669370, 11m24s): corpus 4,966,968 bytes, kept
  8,472 lines (duplicates 136, too short 6,832, quality 1,713), train
  4,366,534 / val 494,698 bytes. Train loss 5.5871 -> 1.9819,
  best val_loss **1.4239** at step 6000.
- Experimental looped/local-global (run 52480675437, 20m28s): corpus
  5,811,287 bytes, kept 10,760 lines (duplicates 172, too short 8,738,
  quality 2,086), train 5,130,060 / val 565,034 bytes. Train loss
  5.7426 -> 1.9380, best val_loss **1.5659** at step 6000.

Empirical: baseline better val_loss despite smaller corpus.
Resource: same 100,672 params; experimental ~1.8x wall time.
Structural: no evidence looped/local-global helps at this scale;
samples both Bangla/English word-shape gibberish. Conclusion: C-003
still unestablished; next controlled run must pin identical corpus
and train longer. Wikipedia results do not prove any theorem.

## Experiment 3 (2026-12-29, framework controlled)
Identical corpus proven by manifest hashes
(train ddfd0f7dcce30ee1, val b0025a30761adc0a), wiki bn+en incl.
Nazrul topics, 10,000 steps batch 4 lr 0.003, both 100,672 params.
Baseline best val_loss 1.4288; experimental (looped local/global)
1.4355. Both best at final step (undertrained). Verdict: baseline
marginally better, exp ~1.5x slower; no evidence looped/local-global
helps at 100K. C-003 still unestablished.
