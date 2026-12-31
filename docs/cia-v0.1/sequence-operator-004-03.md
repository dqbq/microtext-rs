# ORDER 004-03 — extension independence quantification

Author: brainGAS. IO4 frozen UNVERIFIED. No Phase 2/code.

## 1. J coverage
`Inc(P) = {{a,b}: a!=b, not a<b, not b<a}`.
J independently specified, domain subset of Inc(P).
PROVEN: J strict subset cannot guarantee independence across
all Lin(P); every incomparable pair can be adjacent in some
linear extension (finite posets).
Two regimes, not forced:
- Regime I: J = Inc(P) with swap condition below: single
  extension-independent result.
- Regime II: J strict subset: multiple possible results;
  output is set/equivalence-class family, not one result.
Recommendation CONJECTURE: Regime II more expressive;
concurrency need not imply independence. Owner decision.

## 2. Theorem (sufficient, deterministic state operators)
P finite, X state space, s0 initial, T_e:X->X deterministic.
Eval_tau(s0)=T_en o ... o T_e1(s0).
Assume for every incomparable pair a,b, at every reachable
state where they can be processed next:
`T_a(T_b(s)) ~= T_b(T_a(s))`,
and congruence: `x~=y => T_e(x)~=T_e(y)` all e.
Then Eval_tau(s0) ~= Eval_tau'(s0) for all tau,tau' in Lin(P).
Proof: adjacent incomparable swap connectivity (classical,
Grinberg-Roby Prop 1.8; Alon-Defant-Kravitz 2021 Prop 1.3,
PROVEN prior); each swap preserves ~=, suffix preserves by
congruence induction. QED.
Sufficient, not claimed necessary for all architectures.

## 3. Counterexample non-independent incomparable
P antichain {a,b}, X=integers, T_a(s)=s+1, T_b(s)=2s, s0=0.
Order a,b: 2. Order b,a: 1. Different results PROVEN.
J(a,b) false here; Regime II output {1,2}, no single result.

## 4. Isomorphism equivariance
For structure isomorphism phi: J transported
`J(phi(a),phi(b)) iff J(a,b)`; transformation assignment,
reachable states, output equivalence transported consistently.
Identifier-dependent J violates A3 structural invariance.
Requirement PROVEN statement; satisfying construction
UNVERIFIED.

## 5. Output type
Regime I: single state/equivalence class.
Regime II: set of possible results indexed by Lin(P) modulo
J-swap equivalence (trace-like classes, prior art).
Exact operator output type UNRESOLVED pending owner regime
choice. Complete Sequence Operator UNVERIFIED.
