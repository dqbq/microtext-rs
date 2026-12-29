//! Our framework v1: anchored interaction operator + Anchored
//! Residual Projection learning rule. No attention, no softmax,
//! no Adam, no cross-entropy, no learned embedding table.
pub const D: usize = 8;
pub fn code(b: u8) -> [f32; D] {
    let mut s = [0.0; D];
    for r in 0..D {
        s[r] = if (b >> r) & 1 == 1 { -1.0 } else { 1.0 };
    }
    s
}
fn z(b: u8) -> [f32; D] {
    let s = code(b);
    let a = code(0);
    let mut out = [0.0; D];
    for r in 0..D {
        out[r] = (s[r] - a[r]) / 2.0;
    }
    out
}
pub struct Asio {
    pub window: usize,
    pub order: usize,
    pub bias: [f32; D],
    /// W per offset-pattern index, DxD row-major.
    pub w: Vec<[f32; D * D]>,
    patterns: Vec<Vec<usize>>,
}
impl Asio {
    pub fn new(window: usize, order: usize) -> Self {
        let mut patterns = Vec::new();
        for m in 1..=order {
            fn rec(
                start: usize,
                left: usize,
                w: usize,
                cur: &mut Vec<usize>,
                out: &mut Vec<Vec<usize>>,
            ) {
                if left == 0 {
                    out.push(cur.clone());
                    return;
                }
                for d in start..w {
                    cur.push(d);
                    rec(d + 1, left - 1, w, cur, out);
                    cur.pop();
                }
            }
            rec(0, m, window, &mut Vec::new(), &mut patterns);
        }
        let n = patterns.len();
        Self {
            window,
            order,
            bias: [0.0; D],
            w: vec![[0.0; D * D]; n],
            patterns,
        }
    }
    pub fn param_count(&self) -> usize {
        D + self.w.len() * D * D
    }
    fn features(&self, hist: &[u8]) -> Vec<(usize, [f32; D])> {
        let mut out = Vec::new();
        for (idx, pat) in self.patterns.iter().enumerate() {
            if pat.iter().any(|&d| d >= hist.len()) {
                continue;
            }
            let mut phi = [1.0f32; D];
            for &d in pat {
                let zz = z(hist[hist.len() - 1 - d]);
                for r in 0..D {
                    phi[r] *= zz[r];
                }
            }
            if phi.iter().any(|&v| v != 0.0) {
                out.push((idx, phi));
            }
        }
        out
    }
    pub fn predict_vec(&self, hist: &[u8]) -> [f32; D] {
        let mut y = self.bias;
        for (idx, phi) in self.features(hist) {
            let w = &self.w[idx];
            for r in 0..D {
                let mut acc = 0.0;
                for c in 0..D {
                    acc += w[r * D + c] * phi[c];
                }
                y[r] += acc;
            }
        }
        y
    }
    pub fn predict(&self, hist: &[u8]) -> u8 {
        let y = self.predict_vec(hist);
        let mut best = 0u8;
        let mut best_d = f32::MAX;
        for b in 0..=255u8 {
            let c = code(b);
            let d: f32 = (0..D).map(|r| (y[r] - c[r]).powi(2)).sum();
            if d < best_d {
                best_d = d;
                best = b;
            }
        }
        best
    }
    /// One Anchored Residual Projection update. Returns residual norm.
    pub fn learn(&mut self, hist: &[u8], next: u8, alpha: f32) -> f32 {
        let feats = self.features(hist);
        let y = self.predict_vec(hist);
        let target = code(next);
        let mut e = [0.0; D];
        for r in 0..D {
            e[r] = target[r] - y[r];
        }
        let q: f32 = 1.0
            + feats
                .iter()
                .map(|(_, p)| p.iter().map(|v| v * v).sum::<f32>())
                .sum::<f32>();
        for r in 0..D {
            self.bias[r] += alpha * e[r] / q;
        }
        for (idx, phi) in feats {
            let w = &mut self.w[idx];
            for r in 0..D {
                for c in 0..D {
                    w[r * D + c] += alpha * e[r] * phi[c] / q;
                }
            }
        }
        e.iter().map(|v| v * v).sum::<f32>().sqrt()
    }
    pub fn accuracy(&self, data: &[u8]) -> f32 {
        if data.len() < 2 {
            return 0.0;
        }
        let mut ok = 0usize;
        for i in 1..data.len() {
            let start = i.saturating_sub(self.window);
            if self.predict(&data[start..i]) == data[i] {
                ok += 1;
            }
        }
        ok as f32 / (data.len() - 1) as f32
    }
}
#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn learns_copy_neighbour() {
        // next byte = byte 2 back (intrinsic order 1, structural 2)
        let seq: Vec<u8> = (0..200).map(|i| (i * 37 % 251) as u8).collect();
        let mut data = Vec::new();
        for i in 0..seq.len() - 2 {
            data.extend_from_slice(&[seq[i], seq[i + 1], seq[i]]);
        }
        let mut m = Asio::new(4, 2);
        for _ in 0..60 {
            for i in 2..data.len() {
                if i % 3 == 2 {
                    m.learn(&data[i - 2..i], data[i], 1.0);
                }
            }
        }
        let mut ok = 0;
        let mut n = 0;
        for i in (2..data.len()).step_by(3) {
            n += 1;
            if m.predict(&data[i - 2..i]) == data[i] {
                ok += 1;
            }
        }
        assert!(ok as f32 / n as f32 > 0.9, "copy accuracy {ok}/{n}");
    }
}
