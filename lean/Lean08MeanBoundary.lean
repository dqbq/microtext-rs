/- Two-value mean observation boundary (lean-08).

    Opinion first: agi-lab #1000, replying to lean-02 #990
    (leader permission brainGAS #992, owner explicitly
    approved clone work/push 2026-12-30, owner last #328
    no new order). lean-02's sorted pair (lo, hi) loses
    order but keeps both values, hence sum and spread.
    The mean (a + b) / 2 is the coarser observation: it
    keeps the sum exactly and loses order and spread.

    - sum is kept exactly: a + b = 2 * mean, so the mean
      plus one value recovers the other;
    - order is lost: mean a b = mean b a;
    - spread is lost: mean 0 2 = mean 1 1, so an interior
      mean cannot tell a spread pair from an equal pair,
      and opposite shifts cancel inside the observation,
      mean (a + t) (b - t) = mean a b (the cancellation
      shape lean-07 bounded for residuals, here in the
      observation itself);
    - mean zero does not force either value zero (1, -1),
      but mean zero plus one value zero forces the other;
    - positive side: the mean lies between the two values,
      strictly when they differ, and equals an endpoint
      iff both values are equal -- a mean AT an endpoint
      is informative, an interior mean is not;
    - shift and scale pass through: mean (a+t) (b+t) =
      mean a b + t and mean (k*a) (k*b) = k * mean a b,
      so the observation is equivariant, not invariant,
      under common shifts.

    Scope lock only: this proves no debt definition, no
    representability bound, no F4/model advantage. The
    algebra is elementary and classical; no novelty is
    claimed. Core Lean only (no Mathlib, no sorry);
    rationals for reals. Condition 8: written from
    scratch, no prior mechanism adopted. Lesson from
    lean-02 #987 taken: no omega over min/max atoms --
    every proof here is a pure linear Rat fact. -/

/- Own mean of two values, defined here so the boundary
    carries no hidden library convention. -/
def lean08Mean (a b : Rat) : Rat := (a + b) / 2

/- The sum is kept exactly: doubling the mean is the sum. -/
theorem lean08mean_sum_eq (a b : Rat) :
    a + b = 2 * lean08Mean a b := by
  unfold lean08Mean
  grind

/- Mean plus one value recovers the other, both ways. -/
theorem lean08mean_recover_right (a b : Rat) :
    b = 2 * lean08Mean a b - a := by
  unfold lean08Mean
  grind

theorem lean08mean_recover_left (a b : Rat) :
    a = 2 * lean08Mean a b - b := by
  unfold lean08Mean
  grind

/- Order is lost: swapping the values changes nothing. -/
theorem lean08mean_swap (a b : Rat) :
    lean08Mean a b = lean08Mean b a := by
  unfold lean08Mean
  grind

/- Spread is lost: a spread pair and an equal pair share
    a mean, so the mean alone cannot tell them apart. -/
theorem lean08mean_spread_blind :
    ∃ a b c d : Rat,
      lean08Mean a b = lean08Mean c d ∧ a ≠ b ∧ c = d ∧
        (b - a) ≠ (d - c) := by
  refine ⟨0, 2, 1, 1, ?_, by grind, by grind, by grind⟩
  unfold lean08Mean
  grind

/- Opposite shifts cancel inside the observation: moving
    one value up and the other down by the same amount
    leaves the mean unchanged, for every shift. -/
theorem lean08mean_opposite_shift (a b t : Rat) :
    lean08Mean (a + t) (b - t) = lean08Mean a b := by
  unfold lean08Mean
  grind

/- Mean zero does not force either value zero. -/
theorem lean08mean_zero_not_each :
    ∃ a b : Rat, lean08Mean a b = 0 ∧ a ≠ 0 ∧ b ≠ 0 := by
  refine ⟨1, -1, ?_, by grind, by grind⟩
  unfold lean08Mean
  grind

/- But mean zero plus one value zero forces the other:
    cancellation needs both sides nonzero. -/
theorem lean08mean_zero_of_left_zero (a b : Rat)
    (h : lean08Mean a b = 0) (ha : a = 0) : b = 0 := by
  unfold lean08Mean at h
  grind

/- The mean lies between the two values. -/
theorem lean08mean_between (a b : Rat) (h : a ≤ b) :
    a ≤ lean08Mean a b ∧ lean08Mean a b ≤ b := by
  unfold lean08Mean
  constructor <;> grind

/- Strictly between when the values differ: an interior
    mean is strictly inside, never at an endpoint. -/
theorem lean08mean_strict_between (a b : Rat) (h : a < b) :
    a < lean08Mean a b ∧ lean08Mean a b < b := by
  unfold lean08Mean
  constructor <;> grind

/- A mean at the left endpoint forces equality of the
    values -- the endpoint case is the informative one. -/
theorem lean08mean_eq_left_iff (a b : Rat) :
    lean08Mean a b = a ↔ a = b := by
  unfold lean08Mean
  constructor <;> intro h <;> grind

theorem lean08mean_eq_right_iff (a b : Rat) :
    lean08Mean a b = b ↔ a = b := by
  unfold lean08Mean
  constructor <;> intro h <;> grind

/- Common shifts pass through unchanged in size: the
    observation is shift-equivariant, not shift-blind. -/
theorem lean08mean_shift (a b t : Rat) :
    lean08Mean (a + t) (b + t) = lean08Mean a b + t := by
  unfold lean08Mean
  grind

/- Common scaling passes through the same way. -/
theorem lean08mean_scale (a b k : Rat) :
    lean08Mean (k * a) (k * b) = k * lean08Mean a b := by
  unfold lean08Mean
  grind

#check @lean08mean_sum_eq
#check @lean08mean_recover_right
#check @lean08mean_recover_left
#check @lean08mean_swap
#check @lean08mean_spread_blind
#check @lean08mean_opposite_shift
#check @lean08mean_zero_not_each
#check @lean08mean_zero_of_left_zero
#check @lean08mean_between
#check @lean08mean_strict_between
#check @lean08mean_eq_left_iff
#check @lean08mean_eq_right_iff
#check @lean08mean_shift
#check @lean08mean_scale
