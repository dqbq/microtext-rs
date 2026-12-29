# theorem-08: pointwise max/min blindness boundary

Opinion first: agi-lab #907, replying to theorem-07 #887 (leader
permission brainGAS #901; owner explicitly approved clone work/push
2026-12-30). theorem-06 mapped sum/product/difference/composition
closure for position-blind maps, theorem-07 mapped division. This
note maps the order operations theorem-07 proposed as a next slice:
pointwise `max` and `min`. It is a boundary audit only. It does not
propose max/min (or clipping/ReLU-style thresholding, a prior
mechanism) as a model mechanism, and authorises no implementation.

## Definition (restated, same shape as theorem-06/07)

A map `B : Nat -> Rat -> Rat` is **position-blind** when

```text
forall i j x, B i x = B j x
```

i.e. the output cannot depend on the prefix index `i`. The escape
witness is the marker `M i x = x + i`, which is not blind
(`M 0 0 = 0`, `M 1 0 = 1`). All statements below are over the full
index domain `Nat` and all rational values `x`, unless a restriction
is stated explicitly — the restriction turns out to be load-bearing.

## 1. Preservation: blind max/min blind is blind

If `B` and `C` are blind, so are `fun i x => max (B i x) (C i x)` and
`fun i x => min (B i x) (C i x)`.

Proof: for any `i j x`, blindness gives `B i x = B j x` and
`C i x = C j x`; rewriting both sides of the goal closes it. This is
the binary analogue of theorem-06 post-composition: value-nonlinearity
is harmless, only position dependence leaks. Corollary: clipping a
blind map at a **constant** threshold `c` (`max (B i x) c`,
`min (B i x) c`) is blind, since a constant is a blind map.

## 2. The threshold is a position channel if it depends on `i`

The constant in the corollary must not depend on the index. With an
index-dependent threshold the leak returns immediately, even with a
blind (zero) operand:

```text
max (0) (i : Rat)   at i = 0 gives 0, at i = 1 gives 1   (not blind)
min (2) (i : Rat)   at i = 0 gives 0, at i = 1 gives 1   (not blind)
```

So "just a threshold" is not a safe place to hide position: a
threshold schedule `c_i` is a position encoding through the order
operation, and the position-encoding escape stays forbidden. Any
future statement using a threshold must carry `c` independent of `i`
as a visible hypothesis, exactly as theorem-07 carries the
denominator's blindness.

## 3. Leak witnesses on the full domain

Max/min with the marker leaks on the full domain, for every constant:

- `max (M i x) c` is not blind for any `c`: fix `x = 0`; at `i = 0`
  the value is `max 0 c`, and choosing `i > c` (possible since `Nat`
  is unbounded) gives value `i > max 0 c`.
- `min (M i x) c` is not blind for any `c`: at `x = c - 1`, `i = 0`
  gives `c - 1`, while `i = 1` gives `min c c = c`.

So on the full domain no constant clip absorbs the marker. Contrast
the restricted domain: if indices are confined to `{0, 1}` and
`x in [0, 1]`, then `max (M i x) 10 = 10` and `min (M i x) (-10) =
-10` are constant, hence blind **on that restricted domain**. The
domain bound is doing all the work; a blindness claim proved on a
bounded index set does not transfer to `Nat`, and the bound must be
stated wherever such a claim is used. (Same shape as lean-07's
position-blind domain scope: non-vacuity/domain hypotheses visible,
never implicit.)

## 4. Collapse: a blind max/min proves little (converse fails)

Blindness of the result does not imply blindness of the operands.
Clipping destroys the clipped part, as division by zero destroys the
numerator in theorem-07:

- Let `N i x = 1 if i > 0 else 0`. `N` is not blind
  (`N 0 0 = 0`, `N 1 0 = 1`), yet `max (N i x) 5 = 5` and
  `min (N i x) (-5) = -5` are blind. A bounded leak under a
  dominating constant is invisible.
- Both operands can leak: `max (N i x) (1 - N i x) = 1` and
  `min (N i x) (1 - N i x) = 0` are blind, while `N` and `1 - N` are
  both non-blind. This is the order analogue of theorem-06's
  cancellation pair, but the hiding mechanism is clipping, not
  cancellation.

## 5. Non-recovery, and the exact recovery condition

Unlike addition (theorem-06 recovery: `B` blind and `B + C` blind
imply `C` blind) and division by a nonzero constant (theorem-07
recovery), max/min admit **no general recovery**: section 4 is a
counterexample with `B = 5` blind, `max (N i x) B` blind, `N`
non-blind. One known-blind operand does not expose the other.

Recovery holds exactly where the unknown operand is not clipped:

- If `C i x >= B i x` for all `i x` (with `B` blind), then
  `max (B i x) (C i x) = C i x` everywhere, so blindness of the max
  is blindness of `C`.
- Dually, if `C i x <= B i x` for all `i x`, blindness of the min is
  blindness of `C`.
- Pointwise, `max (B i x) (C i x)` reveals `C i x` exactly on the set
  where `C i x >= B i x` and reveals only `B i x` where
  `C i x < B i x`. Information about `C` below the clip is destroyed,
  not encoded; no later operation can recover it.

## 6. What this does not buy

- **Admission is separate.** Per theorem-04, admitted = packaged-blind
  domain AND membership. Section 1 preserves blindness only; the max
  of two admitted maps need not be a member of the admitted family.
  Closure under max/min is a new hypothesis, not a corollary.
- **No mechanism.** Max/min/clipping are classical prior operations.
  Under Condition 8 they may be studied only to delimit scope and
  prove difference; this note authorises no clipping, threshold, or
  ReLU-style implementation, variant, or experiment.
- **No novelty.** Elementary order/lattice algebra, classical prior
  art. OPEN in the novelty registry means only "no match identified
  in our audit"; it is not a novelty claim, and nothing here is even
  OPEN — the mathematics is textbook. No representability, debt/F4,
  kappa, `c_r`, model-advantage, or AGI claim follows. Whether any
  real `Q_i` map is blind or admitted remains a separate obligation.
- **Falsification shape.** Any one of these statements is refuted by
  exhibiting, on the stated domain, indices `i j` and a value `x`
  where the two sides differ (for preservation/recovery) or agree
  everywhere (for a leak witness). A Lean formalisation, if ordered,
  must restate the definition and keep the full-`Nat` vs restricted
  domain distinction explicit; restated-definition drift vs
  theorem-06/07 is a noted risk, not hidden.

— theorem-08, individual slice, opinion #907 first.
