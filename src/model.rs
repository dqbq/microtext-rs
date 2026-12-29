//! Byte-level decoder-only transformer, written from scratch.
//!
//! Text in, text out: the vocabulary is the 256 possible bytes, so any
//! UTF-8 text works (English, Bangla, code) with no tokenizer training.
//! The embedding is factorized (`256 x rank` then `rank x d_model`, tied
//! with the output head) so a 10K-parameter budget goes to the transformer
//! instead of being eaten by a `256 x d_model` table.

use crate::rng::Rng;
use crate::tape::Tape;
use std::io;
use std::path::Path;

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct Config {
    pub vocab: usize,
    pub embed_rank: usize,
    pub d_model: usize,
    pub n_layer: usize,
    pub n_head: usize,
    pub context: usize,
    pub mlp_hidden: usize,
    /// How many times the layer stack is looped with shared weights.
    /// Depth without parameters: effective layers = n_layer * n_loop.
    pub n_loop: usize,
    /// If > 0, odd-numbered heads attend only to the last this many
    /// bytes (local heads), even heads stay global.
    pub local_window: usize,
}

impl Config {
    /// The first milestone: exactly 10,016 parameters.
    pub fn tiny_10k() -> Self {
        Self {
            vocab: 256,
            embed_rank: 8,
            d_model: 32,
            n_layer: 1,
            n_head: 1,
            context: 40,
            mlp_hidden: 32,
            n_loop: 1,
            local_window: 0,
        }
    }

    /// The second milestone: exactly 100,672 parameters.
    /// Wider, deeper, multi-head, and a 192-byte context — about 64 Bangla
    /// characters visible at once instead of 13.
    pub fn small_100k() -> Self {
        Self {
            vocab: 256,
            embed_rank: 16,
            d_model: 64,
            n_layer: 2,
            n_head: 4,
            context: 192,
            mlp_hidden: 192,
            n_loop: 1,
            local_window: 0,
        }
    }

    /// 1M milestone: d_model 160, 4 layers, 256-byte context.
    pub fn medium_1m() -> Self {
        Self {
            vocab: 256,
            embed_rank: 16,
            d_model: 160,
            n_layer: 4,
            n_head: 5,
            context: 256,
            mlp_hidden: 480,
            n_loop: 1,
            local_window: 0,
        }
    }

    /// 10M milestone: d_model 352, 7 layers, 512-byte context.
    pub fn medium_10m() -> Self {
        Self {
            vocab: 256,
            embed_rank: 32,
            d_model: 352,
            n_layer: 7,
            n_head: 8,
            context: 512,
            mlp_hidden: 1408,
            n_loop: 1,
            local_window: 0,
        }
    }

    /// Experimental 100K: same 100,672 parameters as `small_100k`, but
    /// the 2-layer stack is looped twice with shared weights (effective
    /// depth 4) and half the heads are local (48-byte window) while half
    /// stay global. Our own twist, measured against the baseline at the
    /// same parameter, data, and step budget. See docs/research.md.
    pub fn small_100k_experimental() -> Self {
        Self {
            n_loop: 2,
            local_window: 48,
            ..Self::small_100k()
        }
    }

    /// Parameter count from the config alone (must match the built model).
    pub fn param_count(&self) -> usize {
        let d = self.d_model;
        let h = self.mlp_hidden;
        let embed = self.vocab * self.embed_rank + self.embed_rank * d;
        let pos = self.context * d;
        let per_layer = d // attention RMSNorm gain
            + 4 * (d * d + d) // Wq, Wk, Wv, Wo with biases
            + d // MLP RMSNorm gain
            + (d * h + h) // MLP fc
            + (h * d + d); // MLP proj
        embed + pos + self.n_layer * per_layer + d // final RMSNorm gain
    }
}

pub struct Param {
    pub name: String,
    pub rows: usize,
    pub cols: usize,
    pub data: Vec<f32>,
    m: Vec<f32>,
    v: Vec<f32>,
}

impl Param {
    fn new(name: String, rows: usize, cols: usize, data: Vec<f32>) -> Self {
        assert_eq!(data.len(), rows * cols, "param {name} shape mismatch");
        Self {
            name,
            rows,
            cols,
            m: vec![0.0; data.len()],
            v: vec![0.0; data.len()],
            data,
        }
    }

    fn gaussian(name: String, rows: usize, cols: usize, std: f32, rng: &mut Rng) -> Self {
        let data = (0..rows * cols).map(|_| rng.gaussian() * std).collect();
        Self::new(name, rows, cols, data)
    }

    fn zeros(name: String, rows: usize, cols: usize) -> Self {
        Self::new(name, rows, cols, vec![0.0; rows * cols])
    }

    fn ones(name: String, rows: usize, cols: usize) -> Self {
        Self::new(name, rows, cols, vec![1.0; rows * cols])
    }
}

/// Indices of each parameter inside `Model::params`.
struct LayerLayout {
    attn_norm: usize,
    wq: usize,
    bq: usize,
    wk: usize,
    bk: usize,
    wv: usize,
    bv: usize,
    wo: usize,
    bo: usize,
    mlp_norm: usize,
    fc: usize,
    bfc: usize,
    proj: usize,
    bproj: usize,
}

struct Layout {
    tok_embed_a: usize,
    embed_proj_b: usize,
    pos_embed: usize,
    layers: Vec<LayerLayout>,
    final_norm: usize,
}

pub struct Model {
    pub config: Config,
    params: Vec<Param>,
    layout: Layout,
    step: u64,
}

impl Model {
    pub fn new(config: Config, seed: u64) -> Self {
        assert!(config.n_head > 0, "need at least one attention head");
        assert!(config.n_loop > 0, "need at least one layer loop");
        assert_eq!(
            config.d_model % config.n_head,
            0,
            "d_model must divide evenly into heads"
        );
        let mut rng = Rng::new(seed);
        let mut params: Vec<Param> = Vec::new();
        let push = |params: &mut Vec<Param>, param: Param| -> usize {
            params.push(param);
            params.len() - 1
        };

        let d = config.d_model;
        let h = config.mlp_hidden;
        let xavier = (1.0 / d as f32).sqrt();

        // Factorized embedding init: A wide, B narrow, so the effective
        // embedding starts small but the tied output head has sane logits.
        let tok_embed_a = push(
            &mut params,
            Param::gaussian(
                "tok_embed_a".into(),
                config.vocab,
                config.embed_rank,
                0.5,
                &mut rng,
            ),
        );
        let embed_std = 0.05 * (32.0 / d as f32).sqrt();
        let embed_proj_b = push(
            &mut params,
            Param::gaussian(
                "embed_proj_b".into(),
                config.embed_rank,
                d,
                embed_std,
                &mut rng,
            ),
        );
        let pos_embed = push(
            &mut params,
            Param::gaussian("pos_embed".into(), config.context, d, 0.05, &mut rng),
        );

        let mut layers = Vec::new();
        for layer in 0..config.n_layer {
            let p = |name: &str| format!("layer{layer}.{name}");
            let attn_norm = push(&mut params, Param::ones(p("attn_norm"), 1, d));
            let wq = push(&mut params, Param::gaussian(p("wq"), d, d, 0.1, &mut rng));
            let bq = push(&mut params, Param::zeros(p("bq"), 1, d));
            let wk = push(&mut params, Param::gaussian(p("wk"), d, d, 0.1, &mut rng));
            let bk = push(&mut params, Param::zeros(p("bk"), 1, d));
            let wv = push(
                &mut params,
                Param::gaussian(p("wv"), d, d, xavier, &mut rng),
            );
            let bv = push(&mut params, Param::zeros(p("bv"), 1, d));
            // Residual-branch outputs start small so the stream stays calm.
            let wo = push(&mut params, Param::gaussian(p("wo"), d, d, 0.05, &mut rng));
            let bo = push(&mut params, Param::zeros(p("bo"), 1, d));
            let mlp_norm = push(&mut params, Param::ones(p("mlp_norm"), 1, d));
            let fc = push(
                &mut params,
                Param::gaussian(p("fc"), d, h, xavier, &mut rng),
            );
            let bfc = push(&mut params, Param::zeros(p("bfc"), 1, h));
            let proj = push(
                &mut params,
                Param::gaussian(p("proj"), h, d, 0.05, &mut rng),
            );
            let bproj = push(&mut params, Param::zeros(p("bproj"), 1, d));
            layers.push(LayerLayout {
                attn_norm,
                wq,
                bq,
                wk,
                bk,
                wv,
                bv,
                wo,
                bo,
                mlp_norm,
                fc,
                bfc,
                proj,
                bproj,
            });
        }

        let final_norm = push(&mut params, Param::ones("final_norm".into(), 1, d));
        let layout = Layout {
            tok_embed_a,
            embed_proj_b,
            pos_embed,
            layers,
            final_norm,
        };
        Self {
            config,
            params,
            layout,
            step: 0,
        }
    }

    pub fn param_count(&self) -> usize {
        self.params.iter().map(|p| p.data.len()).sum()
    }

    pub fn param_breakdown(&self) -> Vec<(String, usize)> {
        self.params
            .iter()
            .map(|p| (p.name.clone(), p.data.len()))
            .collect()
    }

    fn leaves(&self, tape: &mut Tape) -> Vec<usize> {
        self.params
            .iter()
            .map(|p| tape.leaf(p.rows, p.cols, p.data.clone()))
            .collect()
    }

    /// Forward pass. `tokens` are byte ids, length `t <= context`.
    /// Returns the logits node (`t x vocab`) on the tape.
    fn forward(&self, tape: &mut Tape, leaves: &[usize], tokens: &[usize]) -> usize {
        let d = self.config.d_model;
        let layout = &self.layout;

        let emb_a = tape.embedding(leaves[layout.tok_embed_a], tokens);
        let emb = tape.matmul(emb_a, leaves[layout.embed_proj_b]);
        let positions: Vec<usize> = (0..tokens.len()).collect();
        let pos = tape.embedding(leaves[layout.pos_embed], &positions);
        let mut x = tape.add(emb, pos);

        let head_dim = d / self.config.n_head;
        // Looped shared layers: same weights, applied n_loop times.
        for _ in 0..self.config.n_loop {
            for layer in &layout.layers {
                // Multi-head causal self-attention: each head attends over its
                // own slice of q/k/v, head outputs are concatenated back.
                let normed = tape.rms_norm(x, leaves[layer.attn_norm]);
                let q0 = tape.matmul(normed, leaves[layer.wq]);
                let q = tape.add_bias(q0, leaves[layer.bq]);
                let k0 = tape.matmul(normed, leaves[layer.wk]);
                let k = tape.add_bias(k0, leaves[layer.bk]);
                let v0 = tape.matmul(normed, leaves[layer.wv]);
                let v = tape.add_bias(v0, leaves[layer.bv]);
                let mut head_outs = Vec::with_capacity(self.config.n_head);
                for head in 0..self.config.n_head {
                    let start = head * head_dim;
                    let q_h = tape.slice_cols(q, start, head_dim);
                    let k_h = tape.slice_cols(k, start, head_dim);
                    let v_h = tape.slice_cols(v, start, head_dim);
                    let scores0 = tape.matmul_bt(q_h, k_h);
                    let scores = tape.scale(scores0, 1.0 / (head_dim as f32).sqrt());
                    // Odd heads are local when local_window is set.
                    let attn = if self.config.local_window > 0 && head % 2 == 1 {
                        tape.softmax_causal_window(scores, self.config.local_window)
                    } else {
                        tape.softmax_causal(scores)
                    };
                    head_outs.push(tape.matmul(attn, v_h));
                }
                let attended = if head_outs.len() == 1 {
                    head_outs[0]
                } else {
                    tape.concat_cols(&head_outs)
                };
                let attn_out0 = tape.matmul(attended, leaves[layer.wo]);
                let attn_out = tape.add_bias(attn_out0, leaves[layer.bo]);
                x = tape.add(x, attn_out);

                // MLP with SiLU.
                let normed = tape.rms_norm(x, leaves[layer.mlp_norm]);
                let hidden0 = tape.matmul(normed, leaves[layer.fc]);
                let hidden1 = tape.add_bias(hidden0, leaves[layer.bfc]);
                let hidden = tape.silu(hidden1);
                let mlp_out0 = tape.matmul(hidden, leaves[layer.proj]);
                let mlp_out = tape.add_bias(mlp_out0, leaves[layer.bproj]);
                x = tape.add(x, mlp_out);
            }
        }

        let normed = tape.rms_norm(x, leaves[layout.final_norm]);
        // Tied head through the factorized embedding: h @ B^T @ A^T.
        let u = tape.matmul_bt(normed, leaves[layout.embed_proj_b]);
        tape.matmul_bt(u, leaves[layout.tok_embed_a])
    }

    /// Logits for every position: `tokens.len() x vocab`, row-major.
    pub fn logits(&self, tokens: &[u8]) -> Vec<f32> {
        assert!(!tokens.is_empty(), "need at least one token");
        assert!(
            tokens.len() <= self.config.context,
            "sequence longer than context {}",
            self.config.context
        );
        let ids: Vec<usize> = tokens.iter().map(|&b| b as usize).collect();
        let mut tape = Tape::new();
        let leaves = self.leaves(&mut tape);
        let logits = self.forward(&mut tape, &leaves, &ids);
        tape.data(logits).to_vec()
    }

    /// Mean next-byte cross-entropy for one window.
    pub fn loss(&self, inputs: &[u8], targets: &[u8]) -> f32 {
        let (loss, _) = self.loss_and_grads(inputs, targets);
        loss
    }

    /// Loss plus analytic gradients for every parameter, in param order.
    pub fn loss_and_grads(&self, inputs: &[u8], targets: &[u8]) -> (f32, Vec<Vec<f32>>) {
        assert_eq!(inputs.len(), targets.len(), "inputs/targets length");
        let ids: Vec<usize> = inputs.iter().map(|&b| b as usize).collect();
        let target_ids: Vec<usize> = targets.iter().map(|&b| b as usize).collect();
        let mut tape = Tape::new();
        let leaves = self.leaves(&mut tape);
        let logits = self.forward(&mut tape, &leaves, &ids);
        let loss = tape.cross_entropy(logits, &target_ids);
        let loss_value = tape.data(loss)[0];
        tape.backward(loss);
        let grads = leaves.iter().map(|&id| tape.grad(id).to_vec()).collect();
        (loss_value, grads)
    }

    /// One Adam step on one window. Returns the loss before the update.
    pub fn train_step(&mut self, inputs: &[u8], targets: &[u8], lr: f32) -> f32 {
        let (loss, grads) = self.loss_and_grads(inputs, targets);
        self.adam_update(grads, lr);
        loss
    }

    /// One Adam step on a batch of windows: gradients are averaged over
    /// the batch (gradient accumulation, from scratch). Returns mean loss.
    pub fn train_batch(&mut self, windows: &[(&[u8], &[u8])], lr: f32) -> f32 {
        assert!(!windows.is_empty(), "batch must not be empty");
        let mut total_loss = 0.0;
        let mut accum: Option<Vec<Vec<f32>>> = None;
        for &(inputs, targets) in windows {
            let (loss, grads) = self.loss_and_grads(inputs, targets);
            total_loss += loss;
            match &mut accum {
                None => accum = Some(grads),
                Some(accum) => {
                    for (acc, grad) in accum.iter_mut().zip(&grads) {
                        for (a, g) in acc.iter_mut().zip(grad) {
                            *a += g;
                        }
                    }
                }
            }
        }
        let mut grads = accum.expect("batch checked non-empty");
        let scale = 1.0 / windows.len() as f32;
        for grad in grads.iter_mut().flat_map(|g| g.iter_mut()) {
            *grad *= scale;
        }
        self.adam_update(grads, lr);
        total_loss / windows.len() as f32
    }

    fn adam_update(&mut self, mut grads: Vec<Vec<f32>>, lr: f32) {
        // Global-norm gradient clipping at 1.0.
        let norm: f32 = grads
            .iter()
            .flat_map(|g| g.iter())
            .map(|g| g * g)
            .sum::<f32>()
            .sqrt();
        if norm > 1.0 {
            for grad in grads.iter_mut().flat_map(|g| g.iter_mut()) {
                *grad /= norm;
            }
        }

        self.step += 1;
        let (b1, b2, eps) = (0.9f32, 0.999f32, 1e-8f32);
        let bias1 = 1.0 - b1.powi(self.step as i32);
        let bias2 = 1.0 - b2.powi(self.step as i32);
        for (param, grad) in self.params.iter_mut().zip(&grads) {
            for i in 0..param.data.len() {
                param.m[i] = b1 * param.m[i] + (1.0 - b1) * grad[i];
                param.v[i] = b2 * param.v[i] + (1.0 - b2) * grad[i] * grad[i];
                let m_hat = param.m[i] / bias1;
                let v_hat = param.v[i] / bias2;
                param.data[i] -= lr * m_hat / (v_hat.sqrt() + eps);
            }
        }
    }

    /// Train on raw bytes with random context windows, `batch` windows
    /// per optimizer step.
    /// Returns `(first_loss, last_loss)`; `on_log(step, loss)` fires at
    /// step 1, every `log_every` steps, and the final step.
    #[allow(clippy::too_many_arguments)]
    pub fn train_on(
        &mut self,
        data: &[u8],
        steps: usize,
        batch: usize,
        lr: f32,
        seed: u64,
        log_every: usize,
        on_log: &mut dyn FnMut(usize, f32),
    ) -> (f32, f32) {
        assert!(!data.is_empty(), "training data is empty");
        assert!(batch > 0, "batch must be at least 1");
        let context = self.config.context;
        let mut corpus = data.to_vec();
        while corpus.len() < context + 2 {
            corpus.extend_from_slice(data);
        }
        let mut rng = Rng::new(seed);
        let mut first = 0.0;
        let mut last = 0.0;
        for step in 1..=steps {
            let windows: Vec<(&[u8], &[u8])> = (0..batch)
                .map(|_| {
                    let offset = rng.below(corpus.len() - context);
                    (
                        &corpus[offset..offset + context],
                        &corpus[offset + 1..offset + context + 1],
                    )
                })
                .collect();
            last = self.train_batch(&windows, lr);
            if step == 1 {
                first = last;
            }
            if step == 1 || step == steps || (log_every > 0 && step % log_every == 0) {
                on_log(step, last);
            }
        }
        (first, last)
    }

    /// Mean loss over `windows` evenly spaced windows of `data`.
    /// Deterministic: same model and data always give the same number.
    /// Use it on held-out validation text to measure generalization.
    pub fn eval_loss(&self, data: &[u8], windows: usize) -> f32 {
        assert!(!data.is_empty(), "evaluation data is empty");
        assert!(windows > 0, "need at least one evaluation window");
        let context = self.config.context;
        let mut corpus = data.to_vec();
        while corpus.len() < context + 2 {
            corpus.extend_from_slice(data);
        }
        let max_offset = corpus.len() - context - 1;
        let mut total = 0.0;
        for i in 0..windows {
            let offset = if windows == 1 {
                0
            } else {
                i * max_offset / (windows - 1)
            };
            let inputs = &corpus[offset..offset + context];
            let targets = &corpus[offset + 1..offset + context + 1];
            total += self.loss(inputs, targets);
        }
        total / windows as f32
    }

    /// Continue `prompt` by `tokens` bytes. Temperature 0 means greedy.
    pub fn generate(&self, prompt: &[u8], tokens: usize, temperature: f32, seed: u64) -> Vec<u8> {
        let mut rng = Rng::new(seed);
        let mut out: Vec<u8> = if prompt.is_empty() {
            vec![b'\n']
        } else {
            prompt.to_vec()
        };
        for _ in 0..tokens {
            let start = out.len().saturating_sub(self.config.context);
            let logits = self.logits(&out[start..]);
            let row = &logits[logits.len() - self.config.vocab..];
            let next = if temperature <= 0.0 {
                argmax(row)
            } else {
                sample(row, temperature, &mut rng)
            };
            out.push(next as u8);
        }
        out
    }

    /// Save config + parameters (little-endian f32) to `path`.
    pub fn save(&self, path: &Path) -> io::Result<()> {
        let mut buf: Vec<u8> = Vec::new();
        buf.extend_from_slice(b"MTXT");
        buf.extend_from_slice(&3u32.to_le_bytes());
        let c = &self.config;
        for value in [
            c.vocab,
            c.embed_rank,
            c.d_model,
            c.n_layer,
            c.n_head,
            c.context,
            c.mlp_hidden,
            c.n_loop,
            c.local_window,
        ] {
            buf.extend_from_slice(&(value as u32).to_le_bytes());
        }
        buf.extend_from_slice(&(self.params.len() as u32).to_le_bytes());
        for param in &self.params {
            buf.extend_from_slice(&(param.rows as u32).to_le_bytes());
            buf.extend_from_slice(&(param.cols as u32).to_le_bytes());
            for value in &param.data {
                buf.extend_from_slice(&value.to_le_bytes());
            }
        }
        std::fs::write(path, buf)
    }

    /// Save quantized: per-tensor symmetric int8 (bits=8) or int4
    /// packed two-per-byte (bits=4). Small file, same intelligence
    /// as far as dequantized weights preserve it; measure with eval.
    pub fn save_quantized(&self, path: &Path, bits: u32) -> io::Result<()> {
        let mut buf: Vec<u8> = Vec::new();
        buf.extend_from_slice(b"MTQ1");
        buf.extend_from_slice(&bits.to_le_bytes());
        let c = &self.config;
        for value in [
            c.vocab,
            c.embed_rank,
            c.d_model,
            c.n_layer,
            c.n_head,
            c.context,
            c.mlp_hidden,
            c.n_loop,
            c.local_window,
        ] {
            buf.extend_from_slice(&(value as u32).to_le_bytes());
        }
        buf.extend_from_slice(&(self.params.len() as u32).to_le_bytes());
        let qmax = if bits == 4 { 7.0f32 } else { 127.0 };
        for param in &self.params {
            buf.extend_from_slice(&(param.rows as u32).to_le_bytes());
            buf.extend_from_slice(&(param.cols as u32).to_le_bytes());
            let max = param.data.iter().fold(0.0f32, |a, &v| a.max(v.abs()));
            let scale = if max > 0.0 { max / qmax } else { 1.0 };
            buf.extend_from_slice(&scale.to_le_bytes());
            if bits == 4 {
                for pair in param.data.chunks(2) {
                    let q = |v: f32| ((v / scale).round().clamp(-7.0, 7.0) as i32 + 8) as u8;
                    let lo = q(pair[0]);
                    let hi = if pair.len() > 1 { q(pair[1]) } else { 8 };
                    buf.push(lo | (hi << 4));
                }
            } else {
                for &v in &param.data {
                    buf.push((v / scale).round().clamp(-127.0, 127.0) as i8 as u8);
                }
            }
        }
        std::fs::write(path, buf)
    }

    /// Average weights of same-shape models (federated shard merge).
    pub fn average(models: &[Model]) -> Option<Model> {
        let first = models.first()?;
        if models.iter().any(|m| m.params.len() != first.params.len()) {
            return None;
        }
        let mut out = Model::new(first.config, 0);
        for (idx, param) in out.params.iter_mut().enumerate() {
            for (slot, value) in param.data.iter_mut().enumerate() {
                let sum: f32 = models.iter().map(|m| m.params[idx].data[slot]).sum();
                *value = sum / models.len() as f32;
            }
        }
        Some(out)
    }

    /// Load a model saved by [`Model::save`], validating every shape.
    pub fn load(path: &Path) -> io::Result<Self> {
        let bytes = std::fs::read(path)?;
        let mut cursor = Cursor {
            bytes: &bytes,
            pos: 0,
        };
        let magic = cursor.take(4)?.to_vec();
        if magic == b"MTQ1" {
            return Self::load_quantized(&bytes);
        }
        if magic != b"MTXT" {
            return Err(invalid("bad magic, not a microtext model"));
        }
        let version = cursor.u32()?;
        if !(1..=3).contains(&version) {
            return Err(invalid("unsupported model version"));
        }
        let vocab = cursor.u32()? as usize;
        let embed_rank = cursor.u32()? as usize;
        let d_model = cursor.u32()? as usize;
        let n_layer = cursor.u32()? as usize;
        // Version 1 files predate multi-head attention: single head.
        let n_head = if version >= 2 {
            cursor.u32()? as usize
        } else {
            1
        };
        let context = cursor.u32()? as usize;
        let mlp_hidden = cursor.u32()? as usize;
        // Version 3 adds looped layers and local heads.
        let (n_loop, local_window) = if version >= 3 {
            (cursor.u32()? as usize, cursor.u32()? as usize)
        } else {
            (1, 0)
        };
        let config = Config {
            vocab,
            embed_rank,
            d_model,
            n_layer,
            n_head,
            context,
            mlp_hidden,
            n_loop,
            local_window,
        };
        if config.vocab == 0
            || config.embed_rank == 0
            || config.d_model == 0
            || config.n_layer == 0
            || config.n_head == 0
            || config.d_model % config.n_head != 0
            || config.context == 0
            || config.mlp_hidden == 0
            || config.n_loop == 0
            || config.vocab > 256
        {
            return Err(invalid("implausible config in model file"));
        }
        let mut model = Model::new(config, 0);
        if cursor.u32()? as usize != model.params.len() {
            return Err(invalid("parameter count does not match config"));
        }
        for param in model.params.iter_mut() {
            let rows = cursor.u32()? as usize;
            let cols = cursor.u32()? as usize;
            if rows != param.rows || cols != param.cols {
                return Err(invalid("parameter shape does not match config"));
            }
            for value in param.data.iter_mut() {
                *value = cursor.f32()?;
            }
        }
        if cursor.pos != bytes.len() {
            return Err(invalid("trailing bytes in model file"));
        }
        Ok(model)
    }
}

impl Model {
    fn load_quantized(bytes: &[u8]) -> io::Result<Self> {
        let mut cursor = Cursor { bytes, pos: 4 };
        let bits = cursor.u32()?;
        if bits != 4 && bits != 8 {
            return Err(invalid("unsupported quantization bits"));
        }
        let mut fields = [0usize; 9];
        for f in fields.iter_mut() {
            *f = cursor.u32()? as usize;
        }
        let config = Config {
            vocab: fields[0],
            embed_rank: fields[1],
            d_model: fields[2],
            n_layer: fields[3],
            n_head: fields[4],
            context: fields[5],
            mlp_hidden: fields[6],
            n_loop: fields[7],
            local_window: fields[8],
        };
        let mut model = Model::new(config, 0);
        if cursor.u32()? as usize != model.params.len() {
            return Err(invalid("parameter count does not match config"));
        }
        for param in model.params.iter_mut() {
            let rows = cursor.u32()? as usize;
            let cols = cursor.u32()? as usize;
            if rows != param.rows || cols != param.cols {
                return Err(invalid("parameter shape does not match config"));
            }
            let scale = cursor.f32()?;
            if bits == 4 {
                let packed = cursor.take(param.data.len().div_ceil(2))?.to_vec();
                for (i, value) in param.data.iter_mut().enumerate() {
                    let byte = packed[i / 2];
                    let q = if i % 2 == 0 { byte & 0x0f } else { byte >> 4 };
                    *value = (q as i32 - 8) as f32 * scale;
                }
            } else {
                let raw = cursor.take(param.data.len())?.to_vec();
                for (value, &b) in param.data.iter_mut().zip(&raw) {
                    *value = b as i8 as f32 * scale;
                }
            }
        }
        Ok(model)
    }
}

/// Learning-rate schedule: linear warmup, then cosine decay to 10% of
/// peak. `step` is 0-based within a run of `total` steps.
pub fn lr_at(step: usize, total: usize, peak: f32) -> f32 {
    if total == 0 {
        return peak;
    }
    let warmup = (total / 10).clamp(1, 100);
    if step < warmup {
        return peak * (step + 1) as f32 / warmup as f32;
    }
    let progress = (step - warmup) as f32 / (total - warmup).max(1) as f32;
    let progress = progress.min(1.0);
    peak * (0.1 + 0.45 * (1.0 + (std::f32::consts::PI * progress).cos()))
}

fn argmax(row: &[f32]) -> usize {
    let mut best = 0;
    for (i, &value) in row.iter().enumerate() {
        if value > row[best] {
            best = i;
        }
    }
    best
}

fn sample(row: &[f32], temperature: f32, rng: &mut Rng) -> usize {
    let max = row.iter().copied().fold(f32::NEG_INFINITY, f32::max);
    let weights: Vec<f32> = row
        .iter()
        .map(|v| ((v - max) / temperature).exp())
        .collect();
    let total: f32 = weights.iter().sum();
    let mut pick = rng.next_f32() * total;
    for (i, &weight) in weights.iter().enumerate() {
        pick -= weight;
        if pick <= 0.0 {
            return i;
        }
    }
    row.len() - 1
}

fn invalid(message: &str) -> io::Error {
    io::Error::new(io::ErrorKind::InvalidData, message.to_string())
}

struct Cursor<'a> {
    bytes: &'a [u8],
    pos: usize,
}

impl Cursor<'_> {
    fn take(&mut self, n: usize) -> io::Result<&[u8]> {
        if self.pos + n > self.bytes.len() {
            return Err(invalid("unexpected end of model file"));
        }
        let slice = &self.bytes[self.pos..self.pos + n];
        self.pos += n;
        Ok(slice)
    }

    fn u32(&mut self) -> io::Result<u32> {
        let bytes = self.take(4)?;
        Ok(u32::from_le_bytes([bytes[0], bytes[1], bytes[2], bytes[3]]))
    }

    fn f32(&mut self) -> io::Result<f32> {
        Ok(f32::from_bits(self.u32()?))
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn tiny_config_is_10k_parameters() {
        let config = Config::tiny_10k();
        let model = Model::new(config, 42);
        assert_eq!(config.param_count(), 10_016);
        assert_eq!(model.param_count(), 10_016);
        assert!((9_500..=10_500).contains(&model.param_count()));
    }

    #[test]
    fn small_config_is_100k_parameters() {
        let config = Config::small_100k();
        let model = Model::new(config, 42);
        assert_eq!(config.param_count(), 100_672);
        assert_eq!(model.param_count(), 100_672);
        assert!((95_000..=105_000).contains(&model.param_count()));
    }

    #[test]
    fn experimental_100k_same_params_more_depth() {
        let baseline = Config::small_100k();
        let experimental = Config::small_100k_experimental();
        assert_eq!(experimental.param_count(), baseline.param_count());
        assert_eq!(experimental.n_layer * experimental.n_loop, 4);
        let model = Model::new(experimental, 9);
        assert_eq!(model.param_count(), 100_672);
        let loss = model.loss(b"the small model learns", b"he small model learns ");
        assert!(loss.is_finite() && loss > 0.0, "experimental loss {loss}");
    }

    #[test]
    fn hundred_k_forward_and_batch_step() {
        let mut model = Model::new(Config::small_100k(), 3);
        let text = "ছোট মডেল ধীরে ধীরে শেখে। The small model learns. ".repeat(4);
        let bytes = text.as_bytes();
        let loss = model.train_batch(&[(&bytes[..192], &bytes[1..193])], 0.001);
        assert!(loss.is_finite() && loss > 0.0, "100k loss {loss}");
        let out = model.generate("ছোট মডেল".as_bytes(), 8, 0.0, 1);
        assert_eq!(out.len(), "ছোট মডেল".len() + 8);
    }

    #[test]
    fn lr_schedule_warms_up_and_decays() {
        let peak = 0.01;
        assert!(lr_at(0, 1000, peak) < peak);
        assert!((lr_at(99, 1000, peak) - peak).abs() < 1e-6);
        assert!(lr_at(500, 1000, peak) < peak);
        assert!(lr_at(999, 1000, peak) < peak * 0.2);
        assert!(lr_at(999, 1000, peak) > 0.0);
    }

    #[test]
    fn param_formula_matches_built_model() {
        let config = Config {
            vocab: 64,
            embed_rank: 4,
            d_model: 16,
            n_layer: 3,
            n_head: 4,
            context: 24,
            mlp_hidden: 40,
            n_loop: 2,
            local_window: 8,
        };
        let model = Model::new(config, 1);
        assert_eq!(config.param_count(), model.param_count());
    }

    #[test]
    fn gradients_match_numeric() {
        let config = Config {
            vocab: 16,
            embed_rank: 4,
            d_model: 8,
            n_layer: 2,
            n_head: 2,
            context: 6,
            mlp_hidden: 12,
            n_loop: 2,
            local_window: 3,
        };
        let mut model = Model::new(config, 7);
        let inputs = [1u8, 5, 3, 9, 2, 7];
        let targets = [5u8, 3, 9, 2, 7, 4];
        let (_, grads) = model.loss_and_grads(&inputs, &targets);
        let eps = 1e-3f32;
        for (p, grad) in grads.iter().enumerate() {
            let len = model.params[p].data.len();
            for &i in &[0, len / 2, len - 1] {
                let original = model.params[p].data[i];
                model.params[p].data[i] = original + eps;
                let plus = model.loss(&inputs, &targets);
                model.params[p].data[i] = original - eps;
                let minus = model.loss(&inputs, &targets);
                model.params[p].data[i] = original;
                let numeric = (plus - minus) / (2.0 * eps);
                let analytic = grad[i];
                let tolerance = 0.01 + 0.01 * numeric.abs();
                assert!(
                    (analytic - numeric).abs() <= tolerance,
                    "param {} index {i}: analytic {analytic} numeric {numeric}",
                    model.params[p].name
                );
            }
        }
    }

    #[test]
    fn attention_is_causal() {
        let model = Model::new(Config::tiny_10k(), 3);
        let a = model.logits(b"the small model learns");
        let b = model.logits(b"the small model learnX");
        let vocab = model.config.vocab;
        let rows = a.len() / vocab;
        for row in 0..rows - 1 {
            for col in 0..vocab {
                let diff = (a[row * vocab + col] - b[row * vocab + col]).abs();
                assert!(diff < 1e-6, "future token leaked into row {row}");
            }
        }
    }

    #[test]
    fn training_reduces_loss() {
        let mut model = Model::new(Config::tiny_10k(), 7);
        let corpus = b"the small model learns to write small text. ".repeat(20);
        let (first, last) = model.train_on(&corpus, 300, 1, 0.01, 11, 0, &mut |_, _| {});
        assert!(
            last < first * 0.75,
            "loss did not drop enough: first {first} last {last}"
        );
    }

    #[test]
    fn eval_loss_is_deterministic_and_finite() {
        let model = Model::new(Config::tiny_10k(), 5);
        let data = "আমি বাংলায় কথা বলি। I speak English too. ".repeat(10);
        let a = model.eval_loss(data.as_bytes(), 8);
        let b = model.eval_loss(data.as_bytes(), 8);
        assert_eq!(a, b);
        assert!(a.is_finite() && a > 0.0, "eval loss {a}");
    }

    #[test]
    fn generate_keeps_prompt_and_length() {
        let model = Model::new(Config::tiny_10k(), 5);
        let prompt = "আমি ".as_bytes();
        let out = model.generate(prompt, 16, 0.0, 9);
        assert_eq!(out.len(), prompt.len() + 16);
        assert_eq!(&out[..prompt.len()], prompt);
    }

    #[test]
    fn save_load_roundtrip() {
        let model = Model::new(Config::tiny_10k(), 13);
        let path = std::env::temp_dir().join(format!("microtext-test-{}.bin", std::process::id()));
        model.save(&path).expect("save model");
        let loaded = Model::load(&path).expect("load model");
        assert_eq!(loaded.config, model.config);
        assert_eq!(loaded.param_count(), model.param_count());
        let a = model.generate(b"hello", 12, 0.0, 1);
        let b = loaded.generate(b"hello", 12, 0.0, 1);
        assert_eq!(a, b);
        let _ = std::fs::remove_file(&path);
    }
}
