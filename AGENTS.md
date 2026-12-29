# AGENTS.md — MicroText-RS rules

1. **Everything from scratch.** Zero dependencies, forever. No crates, no
   ML framework, no pretrained weights, no borrowed tokenizer. Only the
   Rust standard library. New capabilities (multi-head attention, BPE,
   batching, parallel matmul, f16, checkpointing) are hand-written in
   this repo or not added at all. `Cargo.toml` never gains a
   `[dependencies]` section.
2. **CI is optimized and fast; nothing reruns without need.** One job,
   docs-only pushes skip CI, newer pushes cancel older runs, clippy and
   tests share the release build and cache. Do not add matrix jobs,
   duplicate checks, or steps that rebuild what is already built.
3. **GitHub Actions is the only judge.** No local builds, linters, or
   tests; `cargo fmt` only locally. Push once, push whole, watch CI to
   the verdict, report it pass or fail. One consolidated fix round if red.
4. **Exact numbers, honest limits.** Parameter counts are measured from
   the built model and asserted in tests, never rounded up in claims.
   A small model is described as what it is, not as intelligence.
5. **Weights are never committed.** `model.bin` and `*.bin` stay in
   `.gitignore`. Training data committed to the repo must be ours or
   clearly licensed.
6. **Deterministic by default.** Same seed, same model, same output, on
   every machine. Randomness goes through the hand-written RNG only.
7. **Invent, do not copy.** This is PhD-level mathematics research.
   Prior art is surveyed and cited for mechanisms and open problems;
   implementations and mathematics here are our own. Every new
   mechanism starts as a definition with complexity/stability/gradient
   analysis, is gradient-checked, and must win a controlled experiment
   (equal params/data/steps/seed, held-out val_loss) or be recorded as
   a negative result. See `docs/research.md`.
8. **Nothing anyone made before may be used (user condition,
   2026-12-29: "ja kew age korche ba toiri korche oita konovabei
   bebohar korbo na").** Every mechanism, architecture, algorithm,
   formula, and dataset design in the model must be our own invention.
   Known prior mechanisms may be studied only to know what to avoid
   and to prove difference; they may not be adopted, adapted, or
   renamed. Existing violations must be listed honestly and replaced
   by our own inventions, in order, without claiming otherwise.
   Toolchain/infrastructure (compiler, CI, OS) is not part of the
   model; if the user extends the condition there, record it here.
