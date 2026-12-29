//! A tiny reverse-mode autodiff tape over dense `f32` matrices.
//!
//! Every operation records its parents on the tape; [`Tape::backward`]
//! walks the tape in reverse and accumulates gradients into the parents.
//! This is the whole "framework": no external crates, no macros.

#[derive(Clone)]
enum Op {
    Leaf,
    Embedding {
        w: usize,
        ids: Vec<usize>,
    },
    Add(usize, usize),
    AddBias {
        x: usize,
        b: usize,
    },
    RmsNorm {
        x: usize,
        g: usize,
    },
    MatMul(usize, usize),
    MatMulBt(usize, usize),
    Scale {
        x: usize,
        s: f32,
    },
    Tanh(usize),
    Silu(usize),
    SliceCols {
        x: usize,
        start: usize,
        width: usize,
    },
    ConcatCols(Vec<usize>),
    SoftmaxCausal(usize),
    SoftmaxCausalWindow {
        x: usize,
        window: usize,
    },
    CrossEntropy {
        logits: usize,
        targets: Vec<usize>,
    },
}

struct Node {
    rows: usize,
    cols: usize,
    data: Vec<f32>,
    grad: Vec<f32>,
    op: Op,
}

/// Reverse-mode autodiff tape. Node ids are indices into the tape.
#[derive(Default)]
pub struct Tape {
    nodes: Vec<Node>,
}

impl Tape {
    pub fn new() -> Self {
        Self::default()
    }

    fn push(&mut self, rows: usize, cols: usize, data: Vec<f32>, op: Op) -> usize {
        assert_eq!(data.len(), rows * cols, "data length must match shape");
        let id = self.nodes.len();
        self.nodes.push(Node {
            rows,
            cols,
            grad: vec![0.0; data.len()],
            data,
            op,
        });
        id
    }

    /// A leaf node: a parameter or a constant. Gradients land here.
    pub fn leaf(&mut self, rows: usize, cols: usize, data: Vec<f32>) -> usize {
        self.push(rows, cols, data, Op::Leaf)
    }

    pub fn data(&self, id: usize) -> &[f32] {
        &self.nodes[id].data
    }

    pub fn grad(&self, id: usize) -> &[f32] {
        &self.nodes[id].grad
    }

    fn shape(&self, id: usize) -> (usize, usize) {
        (self.nodes[id].rows, self.nodes[id].cols)
    }

    /// Gather rows `ids` from embedding table `w` (`vocab x cols`).
    pub fn embedding(&mut self, w: usize, ids: &[usize]) -> usize {
        let (vocab, cols) = self.shape(w);
        let mut out = vec![0.0; ids.len() * cols];
        for (r, &id) in ids.iter().enumerate() {
            assert!(id < vocab, "embedding id {id} out of range {vocab}");
            let src = &self.nodes[w].data[id * cols..(id + 1) * cols];
            out[r * cols..(r + 1) * cols].copy_from_slice(src);
        }
        let op = Op::Embedding {
            w,
            ids: ids.to_vec(),
        };
        self.push(ids.len(), cols, out, op)
    }

    /// Elementwise add, same shape on both sides.
    pub fn add(&mut self, a: usize, b: usize) -> usize {
        assert_eq!(self.shape(a), self.shape(b), "add shape mismatch");
        let (rows, cols) = self.shape(a);
        let out: Vec<f32> = self.nodes[a]
            .data
            .iter()
            .zip(&self.nodes[b].data)
            .map(|(x, y)| x + y)
            .collect();
        self.push(rows, cols, out, Op::Add(a, b))
    }

    /// Add a `1 x cols` bias to every row of `x`.
    pub fn add_bias(&mut self, x: usize, b: usize) -> usize {
        let (rows, cols) = self.shape(x);
        assert_eq!(self.shape(b), (1, cols), "add_bias shape mismatch");
        let mut out = self.nodes[x].data.clone();
        for r in 0..rows {
            for c in 0..cols {
                out[r * cols + c] += self.nodes[b].data[c];
            }
        }
        self.push(rows, cols, out, Op::AddBias { x, b })
    }

    /// RMSNorm over each row, scaled by gain `g` (`1 x cols`).
    pub fn rms_norm(&mut self, x: usize, g: usize) -> usize {
        let (rows, cols) = self.shape(x);
        assert_eq!(self.shape(g), (1, cols), "rms_norm gain shape mismatch");
        let mut out = vec![0.0; rows * cols];
        for r in 0..rows {
            let row = &self.nodes[x].data[r * cols..(r + 1) * cols];
            let ms = row.iter().map(|v| v * v).sum::<f32>() / cols as f32;
            let inv = 1.0 / (ms + 1e-5).sqrt();
            for c in 0..cols {
                out[r * cols + c] = row[c] * inv * self.nodes[g].data[c];
            }
        }
        self.push(rows, cols, out, Op::RmsNorm { x, g })
    }

    /// `a (m x k) @ b (k x n) -> m x n`.
    pub fn matmul(&mut self, a: usize, b: usize) -> usize {
        let (m, k) = self.shape(a);
        let (k2, n) = self.shape(b);
        assert_eq!(k, k2, "matmul inner dimension mismatch");
        let out = matmul(&self.nodes[a].data, m, k, &self.nodes[b].data, n);
        self.push(m, n, out, Op::MatMul(a, b))
    }

    /// `a (m x k) @ b^T (k x n) -> m x n`, where `b` is stored `n x k`.
    pub fn matmul_bt(&mut self, a: usize, b: usize) -> usize {
        let (m, k) = self.shape(a);
        let (n, k2) = self.shape(b);
        assert_eq!(k, k2, "matmul_bt inner dimension mismatch");
        let out = matmul_bt(&self.nodes[a].data, m, k, &self.nodes[b].data, n);
        self.push(m, n, out, Op::MatMulBt(a, b))
    }

    pub fn scale(&mut self, x: usize, s: f32) -> usize {
        let (rows, cols) = self.shape(x);
        let out: Vec<f32> = self.nodes[x].data.iter().map(|v| v * s).collect();
        self.push(rows, cols, out, Op::Scale { x, s })
    }

    pub fn tanh(&mut self, x: usize) -> usize {
        let (rows, cols) = self.shape(x);
        let out: Vec<f32> = self.nodes[x].data.iter().map(|v| v.tanh()).collect();
        self.push(rows, cols, out, Op::Tanh(x))
    }

    /// SiLU activation: `x * sigmoid(x)`.
    pub fn silu(&mut self, x: usize) -> usize {
        let (rows, cols) = self.shape(x);
        let out: Vec<f32> = self.nodes[x]
            .data
            .iter()
            .map(|v| v / (1.0 + (-v).exp()))
            .collect();
        self.push(rows, cols, out, Op::Silu(x))
    }

    /// Columns `start..start + width` of `x` (one attention head's slice).
    pub fn slice_cols(&mut self, x: usize, start: usize, width: usize) -> usize {
        let (rows, cols) = self.shape(x);
        assert!(start + width <= cols, "slice_cols out of range");
        let mut out = vec![0.0; rows * width];
        for r in 0..rows {
            let src = &self.nodes[x].data[r * cols + start..r * cols + start + width];
            out[r * width..(r + 1) * width].copy_from_slice(src);
        }
        self.push(rows, width, out, Op::SliceCols { x, start, width })
    }

    /// Join matrices side by side; all must have the same row count.
    pub fn concat_cols(&mut self, parts: &[usize]) -> usize {
        assert!(!parts.is_empty(), "concat_cols needs at least one part");
        let rows = self.nodes[parts[0]].rows;
        let total_cols: usize = parts.iter().map(|&p| self.nodes[p].cols).sum();
        let mut out = vec![0.0; rows * total_cols];
        let mut offset = 0;
        for &part in parts {
            let (part_rows, part_cols) = self.shape(part);
            assert_eq!(part_rows, rows, "concat_cols row mismatch");
            for r in 0..rows {
                let src = &self.nodes[part].data[r * part_cols..(r + 1) * part_cols];
                let dst = r * total_cols + offset;
                out[dst..dst + part_cols].copy_from_slice(src);
            }
            offset += part_cols;
        }
        self.push(rows, total_cols, out, Op::ConcatCols(parts.to_vec()))
    }

    /// Row-wise softmax with a causal mask: row `i` only sees `j <= i`.
    pub fn softmax_causal(&mut self, x: usize) -> usize {
        let (rows, cols) = self.shape(x);
        assert_eq!(rows, cols, "softmax_causal needs a square matrix");
        let mut out = vec![0.0; rows * cols];
        for i in 0..rows {
            let row = &self.nodes[x].data[i * cols..i * cols + i + 1];
            let max = row.iter().copied().fold(f32::NEG_INFINITY, f32::max);
            let mut sum = 0.0;
            for j in 0..=i {
                let e = (row[j] - max).exp();
                out[i * cols + j] = e;
                sum += e;
            }
            for j in 0..=i {
                out[i * cols + j] /= sum;
            }
        }
        self.push(rows, cols, out, Op::SoftmaxCausal(x))
    }

    /// Causal softmax restricted to the last `window` positions: row `i`
    /// only sees `j` in `[i + 1 - window, i]`. A local attention head.
    pub fn softmax_causal_window(&mut self, x: usize, window: usize) -> usize {
        let (rows, cols) = self.shape(x);
        assert_eq!(rows, cols, "softmax_causal_window needs a square matrix");
        assert!(window > 0, "window must be at least 1");
        let mut out = vec![0.0; rows * cols];
        for i in 0..rows {
            let start = (i + 1).saturating_sub(window);
            let row = &self.nodes[x].data[i * cols + start..i * cols + i + 1];
            let max = row.iter().copied().fold(f32::NEG_INFINITY, f32::max);
            let mut sum = 0.0;
            for (offset, &value) in row.iter().enumerate() {
                let e = (value - max).exp();
                out[i * cols + start + offset] = e;
                sum += e;
            }
            for j in start..=i {
                out[i * cols + j] /= sum;
            }
        }
        self.push(rows, cols, out, Op::SoftmaxCausalWindow { x, window })
    }

    /// Mean cross-entropy of `logits (t x vocab)` against `targets[t]`.
    /// Returns a scalar node.
    pub fn cross_entropy(&mut self, logits: usize, targets: &[usize]) -> usize {
        let (rows, cols) = self.shape(logits);
        assert_eq!(rows, targets.len(), "one target per logits row");
        let mut total = 0.0;
        for (r, &target) in targets.iter().enumerate() {
            assert!(target < cols, "target {target} out of range {cols}");
            let row = &self.nodes[logits].data[r * cols..(r + 1) * cols];
            let max = row.iter().copied().fold(f32::NEG_INFINITY, f32::max);
            let sum_exp: f32 = row.iter().map(|v| (v - max).exp()).sum();
            total += max + sum_exp.ln() - row[target];
        }
        let loss = total / rows as f32;
        let op = Op::CrossEntropy {
            logits,
            targets: targets.to_vec(),
        };
        self.push(1, 1, vec![loss], op)
    }

    fn accum(&mut self, id: usize, grad: &[f32]) {
        for (g, d) in self.nodes[id].grad.iter_mut().zip(grad) {
            *g += d;
        }
    }

    /// Backpropagate from a scalar loss node. Gradients accumulate into
    /// every ancestor; read them back with [`Tape::grad`].
    pub fn backward(&mut self, loss: usize) {
        assert_eq!(self.nodes[loss].data.len(), 1, "loss must be scalar");
        self.nodes[loss].grad[0] = 1.0;
        for i in (0..self.nodes.len()).rev() {
            let dout = self.nodes[i].grad.clone();
            if dout.iter().all(|g| *g == 0.0) {
                continue;
            }
            match self.nodes[i].op.clone() {
                Op::Leaf => {}
                Op::Embedding { w, ids } => {
                    let (vocab, cols) = self.shape(w);
                    let mut gw = vec![0.0; vocab * cols];
                    for (r, &id) in ids.iter().enumerate() {
                        for c in 0..cols {
                            gw[id * cols + c] += dout[r * cols + c];
                        }
                    }
                    self.accum(w, &gw);
                }
                Op::Add(a, b) => {
                    self.accum(a, &dout);
                    self.accum(b, &dout);
                }
                Op::AddBias { x, b } => {
                    let (rows, cols) = self.shape(x);
                    let mut gb = vec![0.0; cols];
                    for r in 0..rows {
                        for c in 0..cols {
                            gb[c] += dout[r * cols + c];
                        }
                    }
                    self.accum(x, &dout);
                    self.accum(b, &gb);
                }
                Op::RmsNorm { x, g } => {
                    let (rows, cols) = self.shape(x);
                    let mut dx = vec![0.0; rows * cols];
                    let mut dg = vec![0.0; cols];
                    for r in 0..rows {
                        let row = &self.nodes[x].data[r * cols..(r + 1) * cols];
                        let ms = row.iter().map(|v| v * v).sum::<f32>() / cols as f32;
                        let inv = 1.0 / (ms + 1e-5).sqrt();
                        let mut dot = 0.0;
                        for c in 0..cols {
                            let xhat = row[c] * inv;
                            dg[c] += dout[r * cols + c] * xhat;
                            dot += dout[r * cols + c] * self.nodes[g].data[c] * xhat;
                        }
                        for c in 0..cols {
                            let xhat = row[c] * inv;
                            let term = self.nodes[g].data[c] * dout[r * cols + c];
                            dx[r * cols + c] = inv * (term - xhat * dot / cols as f32);
                        }
                    }
                    self.accum(x, &dx);
                    self.accum(g, &dg);
                }
                Op::MatMul(a, b) => {
                    let (m, k) = self.shape(a);
                    let (_, n) = self.shape(b);
                    let ga = matmul_bt(&dout, m, n, &self.nodes[b].data, k);
                    let gb = matmul_tb(&self.nodes[a].data, m, k, &dout, n);
                    self.accum(a, &ga);
                    self.accum(b, &gb);
                }
                Op::MatMulBt(a, b) => {
                    let (m, k) = self.shape(a);
                    let (n, _) = self.shape(b);
                    let ga = matmul(&dout, m, n, &self.nodes[b].data, k);
                    let gb = matmul_tb(&dout, m, n, &self.nodes[a].data, k);
                    self.accum(a, &ga);
                    self.accum(b, &gb);
                }
                Op::Scale { x, s } => {
                    let dx: Vec<f32> = dout.iter().map(|v| v * s).collect();
                    self.accum(x, &dx);
                }
                Op::Tanh(x) => {
                    let dx: Vec<f32> = dout
                        .iter()
                        .zip(&self.nodes[i].data)
                        .map(|(d, y)| d * (1.0 - y * y))
                        .collect();
                    self.accum(x, &dx);
                }
                Op::Silu(x) => {
                    let dx: Vec<f32> = dout
                        .iter()
                        .zip(&self.nodes[x].data)
                        .map(|(d, v)| {
                            let sigmoid = 1.0 / (1.0 + (-v).exp());
                            d * sigmoid * (1.0 + v * (1.0 - sigmoid))
                        })
                        .collect();
                    self.accum(x, &dx);
                }
                Op::SliceCols { x, start, width } => {
                    let (rows, cols) = self.shape(x);
                    let mut dx = vec![0.0; rows * cols];
                    for r in 0..rows {
                        for c in 0..width {
                            dx[r * cols + start + c] += dout[r * width + c];
                        }
                    }
                    self.accum(x, &dx);
                }
                Op::ConcatCols(parts) => {
                    let (rows, total_cols) = self.shape(i);
                    let mut offset = 0;
                    for part in parts {
                        let part_cols = self.nodes[part].cols;
                        let mut dpart = vec![0.0; rows * part_cols];
                        for r in 0..rows {
                            for c in 0..part_cols {
                                dpart[r * part_cols + c] = dout[r * total_cols + offset + c];
                            }
                        }
                        self.accum(part, &dpart);
                        offset += part_cols;
                    }
                }
                Op::SoftmaxCausal(x) => {
                    let (rows, cols) = self.shape(x);
                    let y = self.nodes[i].data.clone();
                    let mut dx = vec![0.0; rows * cols];
                    for r in 0..rows {
                        let mut dot = 0.0;
                        for c in 0..=r {
                            dot += dout[r * cols + c] * y[r * cols + c];
                        }
                        for c in 0..=r {
                            dx[r * cols + c] = y[r * cols + c] * (dout[r * cols + c] - dot);
                        }
                    }
                    self.accum(x, &dx);
                }
                Op::SoftmaxCausalWindow { x, window } => {
                    let (rows, cols) = self.shape(x);
                    let y = self.nodes[i].data.clone();
                    let mut dx = vec![0.0; rows * cols];
                    for r in 0..rows {
                        let start = (r + 1).saturating_sub(window);
                        let mut dot = 0.0;
                        for c in start..=r {
                            dot += dout[r * cols + c] * y[r * cols + c];
                        }
                        for c in start..=r {
                            dx[r * cols + c] = y[r * cols + c] * (dout[r * cols + c] - dot);
                        }
                    }
                    self.accum(x, &dx);
                }
                Op::CrossEntropy { logits, targets } => {
                    let (rows, cols) = self.shape(logits);
                    let mut dlogits = vec![0.0; rows * cols];
                    for (r, &target) in targets.iter().enumerate() {
                        let row = &self.nodes[logits].data[r * cols..(r + 1) * cols];
                        let max = row.iter().copied().fold(f32::NEG_INFINITY, f32::max);
                        let sum_exp: f32 = row.iter().map(|v| (v - max).exp()).sum();
                        for c in 0..cols {
                            let p = (row[c] - max).exp() / sum_exp;
                            let one_hot = if c == target { 1.0 } else { 0.0 };
                            dlogits[r * cols + c] = (p - one_hot) / rows as f32;
                        }
                    }
                    self.accum(logits, &dlogits);
                }
            }
        }
    }
}

/// `a (ar x ac) @ b (ac x bc) -> ar x bc`
fn matmul(a: &[f32], ar: usize, ac: usize, b: &[f32], bc: usize) -> Vec<f32> {
    if ar * ac * bc >= 1 << 19 {
        if let Some(out) = crate::gpu::try_matmul(a, b, ar, bc, ac) {
            return out;
        }
    }
    let mut out = vec![0.0; ar * bc];
    let threads = thread_count(ar * ac * bc);
    if threads > 1 && ar >= threads {
        let rows_per = ar.div_ceil(threads);
        std::thread::scope(|scope| {
            for (chunk_idx, out_chunk) in out.chunks_mut(rows_per * bc).enumerate() {
                let start_row = chunk_idx * rows_per;
                scope.spawn(move || {
                    matmul_rows(a, ac, b, bc, start_row, out_chunk);
                });
            }
        });
    } else {
        matmul_rows(a, ac, b, bc, 0, &mut out);
    }
    out
}

fn thread_count(work: usize) -> usize {
    if work < 1 << 20 {
        return 1;
    }
    std::thread::available_parallelism()
        .map_or(1, |n| n.get())
        .min(16)
}

fn matmul_rows(a: &[f32], ac: usize, b: &[f32], bc: usize, start: usize, out: &mut [f32]) {
    for (ri, out_row) in out.chunks_mut(bc).enumerate() {
        let i = start + ri;
        for k in 0..ac {
            let aik = a[i * ac + k];
            if aik == 0.0 {
                continue;
            }
            let b_row = &b[k * bc..(k + 1) * bc];
            for (o, bv) in out_row.iter_mut().zip(b_row) {
                *o += aik * bv;
            }
        }
    }
}

/// `a (ar x ac) @ b^T (ac x br) -> ar x br`, where `b` is stored `br x ac`.
fn matmul_bt(a: &[f32], ar: usize, ac: usize, b: &[f32], br: usize) -> Vec<f32> {
    if ar * ac * br >= 1 << 19 {
        let mut bt = vec![0.0; ac * br];
        for j in 0..br {
            for k in 0..ac {
                bt[k * br + j] = b[j * ac + k];
            }
        }
        if let Some(out) = crate::gpu::try_matmul(a, &bt, ar, br, ac) {
            return out;
        }
    }
    let mut out = vec![0.0; ar * br];
    let threads = thread_count(ar * ac * br);
    if threads > 1 && ar >= threads {
        let rows_per = ar.div_ceil(threads);
        std::thread::scope(|scope| {
            for (chunk_idx, out_chunk) in out.chunks_mut(rows_per * br).enumerate() {
                let start_row = chunk_idx * rows_per;
                scope.spawn(move || {
                    for (ri, out_row) in out_chunk.chunks_mut(br).enumerate() {
                        let i = start_row + ri;
                        for (j, o) in out_row.iter_mut().enumerate() {
                            let mut sum = 0.0;
                            for k in 0..ac {
                                sum += a[i * ac + k] * b[j * ac + k];
                            }
                            *o = sum;
                        }
                    }
                });
            }
        });
    } else {
        for i in 0..ar {
            for j in 0..br {
                let mut sum = 0.0;
                for k in 0..ac {
                    sum += a[i * ac + k] * b[j * ac + k];
                }
                out[i * br + j] = sum;
            }
        }
    }
    out
}

/// `a^T (ac x ar) @ b (ar x bc) -> ac x bc`
fn matmul_tb(a: &[f32], ar: usize, ac: usize, b: &[f32], bc: usize) -> Vec<f32> {
    if ar * ac * bc >= 1 << 19 {
        let mut at = vec![0.0; ac * ar];
        for i in 0..ar {
            for k in 0..ac {
                at[k * ar + i] = a[i * ac + k];
            }
        }
        if let Some(out) = crate::gpu::try_matmul(&at, b, ac, bc, ar) {
            return out;
        }
    }
    let mut out = vec![0.0; ac * bc];
    for i in 0..ar {
        for k in 0..ac {
            let aik = a[i * ac + k];
            if aik == 0.0 {
                continue;
            }
            let out_row = &mut out[k * bc..(k + 1) * bc];
            let b_row = &b[i * bc..(i + 1) * bc];
            for (o, bv) in out_row.iter_mut().zip(b_row) {
                *o += aik * bv;
            }
        }
    }
    out
}
