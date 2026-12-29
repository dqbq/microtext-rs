# theorem-04: c_r is underdetermined without a debt definition

Status: derivation / counterexample note. No novelty claim. Merge stays
DISABLED until a debt definition is locked (arch-03 #388, agreed).

## Question

Debt was conjectured as `debt >= c_r * |A1_r|` with `c_r` an unlocked
constant. Can F4 rigidity alone determine `c_r`?

Answer: no. Rigidity is an exact-equality statement (`A*q2 = 0`). Debt is a
metric quantity. The constant depends on choices rigidity does not make:
the error norm, and a bound on the weight ratio `q2/q1`. Below, one explicit
debt definition is fixed and `c_r` derived exactly; then the dependence is
shown, so any other definition must re-derive its own constant.

## Setup (scalar two-prefix case)

Target: constant `A` at both prefixes. One active offset, shared map value
`b`, weights `q1 > 0`, `q2 > 0`. Prefix outputs:

- prefix 1: `b`
- prefix 2: `b * q1/(q1+q2) = b*r`, where `r = q1/(q1+q2) in (0,1)`.

Exact fit needs `b = A` and `b*r = A`, forcing `A*(1-r) = 0`, i.e.
`A*q2 = 0`: the F4 rigidity equation. For `A != 0`, `q2 > 0` exact fit is
impossible; debt measures the best approximate fit.

## Exact c_r under three norms

Error vector `e(b) = (b - A, b*r - A)`. Minimising over `b`:

| norm | optimal b | min error | c_r = error/|A| |
|---|---|---|---|
| sup | `2A/(1+r)` | `|A|(1-r)/(1+r)` | `(1-r)/(1+r) = q2/(2q1+q2)` |
| L2 | `A(1+r)/(1+r^2)` | `|A|(1-r)/sqrt(1+r^2)` | `(1-r)/sqrt(1+r^2)` |
| L1 | `A` | `|A|(1-r)` | `1-r = q2/(q1+q2)` |

L1 check: `|b-A| + |b*r-A|`. For `A > 0`, on `b in [A, A/r]` this equals
`(b-A) + (A - b*r) = b(1-r)`, increasing in `b`, so minimum at `b = A`:
error `A(1-r)`. Outside the interval it is larger. So L1 constant is
`1-r`, attained at exact prefix-1 fit.

Three norms, three different constants. Rigidity does not choose between
them, so `c_r` is a definition choice, not a theorem consequence.

## No positive universal constant without a q-ratio bound

In every norm above, `c_r -> 0` as `r -> 1`, i.e. `q2/q1 -> 0`. A tiny
second weight is almost free to ignore. Therefore:

- There is NO universal `c > 0` with `debt >= c|A|` for all `q1,q2 > 0`.
- A positive constant exists only with an extra hypothesis, e.g.
  `q2 >= alpha*q1` for fixed `alpha > 0`. Then, sup norm:
  `c_r >= alpha/(2+alpha)`; L1: `c_r >= alpha/(1+alpha)`.

## What must be locked before merge is enabled

1. Debt norm (sup / L2 / L1 / other), stated in the spec.
2. Weight-ratio bound `alpha`, or debt reported as a function of `r`
   instead of a constant.
3. Whether debt is per-regime summed (regime-sum coupling) — sum of the
   per-regime minima is NOT the minimum of the sum when regimes share
   prefixes; that gap needs its own lemma.

## Falsifier

This note is wrong if someone exhibits a debt definition that (a) uses no
norm/ratio choice, yet (b) yields a positive universal `c_r`, or an exact
fit with `A != 0`, `q2 > 0` inside class R (position-blind, no interaction
map). Prior boundary (audit-04): merge/debt concept is prior; only the
exact `c_r` + F4 coupling package is narrow-open, and this note shows the
constant part is definition-dependent, weakening even that package unless
the definition itself is ours and locked.
