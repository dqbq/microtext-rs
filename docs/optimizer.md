# DAM — Damped Adaptive Momentum (candidate, not "ultimate" yet)

Target: small file, ultimate intelligence. Better optimizer = more
intelligence per parameter; int4 quantization = 8x smaller file.

## Formula
rho_t = <g_t, m_{t-1}> / (||g_t|| ||m_{t-1}|| + eps)   (alignment)
d_t   = 1 / (1 + lambda * max(0, -rho_t)),  lambda = 4  (damper)
theta -= eta * d_t * m_hat / (sqrt(v_hat) + eps)        (Adam core)
d_t in [0.2, 1]: only shrinks steps when gradient reverses against
momentum (overshoot signature), never amplifies or flips.

## Proof status
Deterministic L-smooth: clipped preconditioner p_min I <= P <= p_max I
plus bounded damper gives Lyapunov descent, min ||g_t|| = O(1/sqrt T)
for eta <= 3*kappa_min*p_min/(8 L p_max^2). Stochastic case NOT proven.
Counterexamples audited: sign-cycle, damping != local stability
(eta L < 2 still needed), momentum boundary eta L < 2(1+mu),
bias-correction necessity, clipping stall, weight-decay bias.
Safeguard conditions: descent alignment, bounded preconditioner ratio,
update vanishes at stationarity, decaying eta under persistent noise.

## Experiment (C11 + shell, CI 52568867132 green)
quadratic:       DAM 152 steps vs Adam 212, SGD 359
rosenbrock:      DAM final 1.77e-7 vs Adam 2.62e-2 (SGD diverged)
noisy_quadratic: DAM min 3.26e-4 vs Adam 6.54e-4
Pre-registered criteria met on all three. One seed, toy problems:
promising candidate, superiority on real training unproven.

## Small file
quantize --bits 4: per-tensor symmetric int4 packed, ~8x smaller
(10M model ~40MB -> ~5MB); --bits 8: ~4x. Load/generate/eval read
quantized files directly; intelligence loss measured by eval val_loss
before/after, never assumed.
