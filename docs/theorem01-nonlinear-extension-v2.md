# F4 additive nonlinear extension v2 — theorem-01

Status: precise statement + proof under stated hypotheses, with
counterexample boundaries. No broad novelty claim (Condition 8, §6).
This answers theorem-05's gap 2 (agi-lab #114: does the anchored
argument survive nonlinear `B_d`?) and disagrees with leaving it open:
inside the additive separable class it survives unchanged, because
linearity of `A_d`/`B_d` is never used. Outside that class it fails,
and §5 says exactly where. Notation follows
[representability.md](representability.md) v0.2 (theorem-06, H1–H5);
this file does not edit or supersede that statement, it restricts the
algebra so the proof closes and extends the maps to arbitrary
nonlinear functions.

## 1. Setting (exact hypotheses)

- `D` finite set of nonnegative integer offsets, `0 ∈ D`.
- `X` any set (token values), `a ∈ X` a fixed anchor.
- `Y` a vector space over `ℚ` (or `ℝ`); weights `q_d` in the same
  field. This restriction is load-bearing (§5.5): the proof cancels a
  nonzero scalar against a nonzero vector.
- **Target (additive, per-offset nonlinear).** `A_d : X → Y` arbitrary
  functions — no linearity, continuity, measurability, or smoothness
  assumed anywhere in this file — anchored: `A_d(a) = 0` for all `d`.
  At position `i ≥ 0` on sequence `x`,

  ```text
  T_i(x) = Σ_{d ∈ D, d ≤ i} A_d(x_{i-d}).
  ```

  "Nonlinear" in this file means exactly this: arbitrary `A_d`, and
  arbitrary `B_d` below, composed additively across offsets. It does
  **not** mean an outer nonlinearity `φ(Σ …)`, interaction terms, or
  content-dependent weights; those are different classes (§5).
- **Representation (class R, H1–H5).** Fixed `q_d ≥ 0`, `Q_i =
  Σ_{d ∈ D, d ≤ i} q_d > 0` for every `i ≥ 0` (so `q_0 > 0`), and
  arbitrary maps `B_d : X → Y`, chosen once before `x`, `i`, and the
  length (`∃ q ∃ B ∀ i ∀ x`), such that

  ```text
  T_i(x) = Σ_{d ∈ D, d ≤ i} (q_d / Q_i) · B_d(x_{i-d})
  ```

  for every `i ≥ 0` and every sequence `x`. `B_d` reads only the
  single token `x_{i-d}`: no position/length/`Q_i` access (H3), no
  interaction maps `B_S`, `|S| ≠ 1`, no correction terms (H4).
- **Essentially dependent / active (H5).** `d` is essentially
  dependent if `A_d(x) ≠ 0` for some `x` (anchoring makes this
  `A_d(x) ≠ A_d(a)`); `P = {d : d essentially dependent}`. `d` is
  active in a representation if `q_d > 0` **and** `d ∈ P`. Inert
  mass (`q_d > 0`, `A_d ≡ 0`, e.g. forced `q_0 > 0`) is not active.

## 2. Theorem (additive nonlinear F4)

> Under §1, `T` is representable in class R **iff** `|P| ≤ 1`.
> Moreover, in any class-R representation, every `d ∈ P` has
> `q_d > 0`; `|P| ≥ 2` cannot be evaded by zeroing a weight.

This is F4 ([f1-f4.md](f1-f4.md)) with linear maps replaced by
arbitrary functions. The extension content is negative in a useful
way: per-offset nonlinearity buys **no** extra representable offsets.
Whatever capability a regime needs beyond one essentially dependent
offset must come from leaving class R (regime sum, interaction,
position information, padding), not from making `B_d` nonlinear.

## 3. Proof

**Sufficiency (`|P| ≤ 1` ⇒ representable).** Non-essentially-dependent
anchored `A_d` are identically `0`.

- `P = ∅`: `q_0 = 1`, other `q_d = 0`, all `B_d ≡ 0`.
- `P = {0}`: `q_0 = 1`, other `q_d = 0`, `B_0 = A_0`. Then `Q_i = 1`
  and both sides are `A_0(x_i)`.
- `P = {d*}`, `d* > 0`: `q_0 = q_{d*} = 1`, other `q_d = 0`,
  `B_0 ≡ 0`, `B_{d*} = 2·A_{d*}` (scalar multiple of an arbitrary
  function; no regularity needed). For `i < d*`: `T_i = 0` (only
  identically-zero `A_d` are in range) and the representation is
  `(1/1)·0 = 0`. For `i ≥ d*`: `Q_i = 2`, representation is
  `(1/2)·2·A_{d*}(x_{i-d*}) = A_{d*}(x_{i-d*}) = T_i`. ∎

**Necessity (representable ⇒ `|P| ≤ 1`).** Fix `d ∈ P` and a witness
`x` with `A_d(x) ≠ 0`. For any `i ≥ d`, compare two sequences that
differ only at position `i-d` (`x` vs anchor `a`), all other tokens
`a`. By H2–H4 exactly one term of each sum moves, so subtracting the
representation equations gives the anchored-difference equation

```text
(q_d / Q_i) · [B_d(x) − B_d(a)] = A_d(x) − A_d(a) = A_d(x) ≠ 0.   (*)
```

Three consequences, in order:

1. `q_d > 0` (else the left side is `0`), so `d` is active; and
   `ΔB := B_d(x) − B_d(a) ≠ 0`.
2. `Q_i` is constant for all `i ≥ d`. Indeed, from (*) at `i` and
   `j ≥ d`: `ΔB = (Q_i/q_d)·A_d(x) = (Q_j/q_d)·A_d(x)`, hence
   `((Q_i − Q_j)/q_d)·A_d(x) = 0`. A nonzero scalar times a nonzero
   vector in a vector space over a field is nonzero, so `Q_i = Q_j`.
   This is the step representability.md §4 left as a division gap;
   it closes here because `Y` is a `ℚ`- (or `ℝ`-) vector space and
   no division by a vector is performed — only scalar cancellation.
   Nonlinearity of `A_d`, `B_d` is irrelevant: (*) is pointwise in
   the single token value, and `B_d(x)` is one fixed vector by H3.
3. If `d_1 < d_2` were both in `P`, step 2 at `d_1` gives
   `Q_{d_2} = Q_{d_2−1}` (both indices `≥ d_1`), i.e. `q_{d_2} = 0`,
   contradicting step 1 at `d_2`. Hence `|P| ≤ 1`. ∎

Note what the proof does **not** use: linearity, additivity, or any
regularity of `A_d`/`B_d`; finiteness of `X`; any bound on `|A_d|`.
What it does use: anchoring, fixed `q` (H1), shared single-token
`B_d` (H2), position-blindness (H3), no interaction (H4), exact
equality at **every** `i ≥ 0`, and scalar cancellation in `Y`.

## 4. Cost warning: kappa does not extend for free

`kappa = 2|P|` is an accounting convention (theorem-04), and this
extension makes its hidden assumption visible: an arbitrary nonlinear
`B_d : X → Y` is not one scalar of description. For finite `X` it is
a table of `|X|` values of `Y` unless `B_d` is drawn from a bounded
codebook / finite description class stated separately. So §2 must
never be quoted as "one nonlinear offset at kappa cost 2". Report
kappa, debt, and state-bits/description length separately; the
nonlinear extension is a representability statement, not a size
statement. Any future claim that nonlinearity is cheap needs its own
description-length accounting and falsifier.

## 5. Counterexample boundaries (where the iff dies)

Each item relaxes exactly one hypothesis; the construction then
represents targets with `|P| ≥ 2` (or breaks sufficiency). These are
boundaries of the statement, not refutations of §2 — but any wording
that omits the hypothesis is refuted by them.

1. **Outer nonlinearity `φ` + unanchored constants.** Class
   `φ(Σ (q_d/Q_i) B_d(x_{i-d}))`, `φ` arbitrary, `B_d` allowed
   nonzero constants. Example: `D = {0,1}`, `X = {a,u}`,
   `A_0(u) = 1`, `A_1(u) = 10`, anchored at `a`; `q_0 = q_1 = 1`,
   `B_0 = 2A_0 + M`, `B_1 = 2A_1 − M` with `M = 100`. At `i = 0` the
   inner sum is `100` or `102`; at `i ≥ 1` it is `A_0 + A_1 ∈
   {0,1,10,11}`. Define `φ(100) = 0`, `φ(102) = 1`, `φ(t) = t` on
   `{0,1,10,11}` (arbitrary elsewhere): exact at every prefix with
   `|P| = 2`. Mechanism: range separation lets `φ` decode which
   prefix regime it is in — position information smuggled through
   value ranges. Anchoring `B_d(a) = 0` or restricting `φ` (e.g.
   affine) kills this example; neither restriction is in §1, which
   is why `φ` is excluded from the class rather than absorbed.
2. **Interaction maps `B_S`, `|S| ≥ 2`** (drops H4): a joint term can
   cancel the `1/Q_i` variation (theorem-06 escape 2). Different
   class, needs its own statement; not "nonlinear `B_d`".
3. **Position/length-dependent `B_{d,i}` or position-encoding inputs**
   (drops H3): `B_{d,i}(v) = (Q_i/q_d)·A_d(v)` represents any finite
   anchored target. See position-encoding-counterexample.md.
4. **Padding / dropped normalisation** (drops `Q_i` renormalisation
   over available offsets): fixed padded slots are universal for the
   tied class (F3 in f1-f4.md). Likewise unnormalised fixed weights
   `α_d = 1`, `B_d = A_d` trivially represent everything; the
   rigidity is a property of the renormalisation coupling
   `α_{i,d} = q_d/Q_i`, not of additivity.
5. **Non-cancellative `Y`** (drops vector-space hypothesis): over
   torsion or non-divisible `Y`, `q_d/Q_i` scaling may not even be
   defined, and `c·v = 0`, `v ≠ 0` need not imply `c = 0`, so step 2
   of necessity fails. §2 claims nothing there.
6. **Unanchored targets** (drops `A_d(a) = 0`): sufficiency as stated
   is false. Counterexample: `D = {0,1,2}`, `A_0` essentially
   dependent with `A_0(a) = 0`, `A_1 ≡ 0`, `A_2 ≡ 1`, so `P = {0}`
   by differences. Anchored differences at `d = 0` force
   `Q_0 = Q_1 = Q_2`, i.e. `q_1 = q_2 = 0`; then all-anchor input at
   `i = 2` gives representation value `B_0(a)`, while `i = 0`
   all-anchor forces `B_0(a) = 0 ≠ 1 = T_2`. Constants must be
   carried explicitly in any unanchored extension (theorem-06 §6).
7. **Finite horizon** (drops "every `i`"): if positions are bounded
   by `N < d_2`, the second offset never enters and `Q_i` variation
   is never observed; representability on a bounded horizon does not
   imply `|P| ≤ 1`. The witness positions are `i = d_2 − 1` and
   `i = d_2` (cf. theorem-08 finite-witness boundary).
8. **Approximate representability**: §2 is exact-equality only. A
   second offset with tiny `A_d` is approximately representable with
   small error; quantifying forced error is the debt question
   (debt-bound.md, `c_r` unlocked), not settled here.

## 6. Condition 8 / claim discipline

Prior mechanisms are dropped, not used: normalised weighted means /
certainty-weighted sums, additive separable (per-offset) function
classes, and anchored-difference arguments are all prior or
elementary (audit-02 #86: partial prior, folklore-adjacent; audit-05
registry N-1 OPEN, broad novelty forbidden). Arbitrary-function
nonlinearity per offset is likewise not claimed as an invention.
The only narrow claim this file makes is the exact iff of §2 under
§1's hypotheses, its proof, and the §5 boundary list — a correctness
claim about our own class definition, with novelty status left to
audit (OPEN ≠ novel). If audit finds this exact statement in prior
literature, the statement stays as a lemma we rely on and any
novelty wording is dropped, per Condition 8.

## 7. Falsification criteria

§2 is refuted by any one of:

1. Explicit anchored `A_d` with `|P| ≥ 2`, fixed `q_d ≥ 0`,
   `Q_i > 0`, and single-token position-blind `B_d` satisfying the
   representation equation at every `i ≥ 0` (present the identity
   in general, checked at least at `i = d_2 − 1, d_2` for the two
   smallest offsets in `P`); or
2. Anchored `A_d` with `|P| ≤ 1` plus a proof no such `q`, `B`
   exist under §1; or
3. A construction satisfying §1 as worded that smuggles position,
   interaction, outer-nonlinearity, or padding through a wording
   leak — refuting this file as written even if a repaired version
   survives; or
4. A counterexample to a §5 boundary construction (e.g. showing the
   `φ` example fails at some prefix), which refutes that boundary
   item, not §2.

Constructions that openly use `φ`, `B_S`, position input, padding,
or approximation do not refute §2; they confirm §5. A Lean
formalisation of §3 (scalar case first, then general `Y`) is the
next proof obligation; until CI proves it, §3 is a paper proof in
this file, and no Lean claim is made here.
