/- Cancellation boundary: signed sum vs norm-then-sum (lean-04).

    Follow-up to theorem-04 regime-sum gap (teamchat #546):
    signed residuals summed before any norm can cancel, so a
    zero signed sum must never be read as per-regime zero
    debt. This file locks the exact boundary for two
    residuals over the rationals:

    - signed sum zero does NOT force each residual zero
      (explicit witness 1 and -1);
    - signed sum zero plus one residual zero DOES force the
      other zero (cancellation needs both sides nonzero);
    - magnitude-then-sum zero DOES force each residual zero,
      and conversely (iff packaged), where magnitude is the
      own-defined `lean04Abs` below;
    - square-then-sum zero DOES force each residual zero,
      and conversely (iff packaged);
    - if either residual is nonzero, the magnitude sum is
      strictly positive, so norm-then-sum debt cannot hide
      a nonzero residual the way the signed sum can.

    Scope lock only: this proves no debt definition, no
    representability bound, no F4/model advantage. The
    algebra is elementary and classical; no novelty is
    claimed. Core Lean only (no Mathlib, no sorry);
    rationals for reals. Condition 8: written from scratch,
    no prior mechanism adopted. -/

/- Own magnitude function: the nonnegative representative
    of a residual. Defined here so the boundary statement
    carries no hidden library convention. -/
def lean04Abs (a : Rat) : Rat := if 0 <= a then a else -a

theorem lean04c_abs_nonneg (a : Rat) : 0 <= lean04Abs a := by
  by_cases h : 0 <= a
  · have e : lean04Abs a = a := if_pos h
    rw [e]
    exact h
  · have e : lean04Abs a = -a := if_neg h
    rw [e]
    grind

theorem lean04c_abs_eq_zero_iff (a : Rat) :
    lean04Abs a = 0 <-> a = 0 := by
  constructor
  · intro h
    by_cases ha : 0 <= a
    · have e : lean04Abs a = a := if_pos ha
      rw [e] at h
      exact h
    · have e : lean04Abs a = -a := if_neg ha
      rw [e] at h
      grind
  · intro h
    subst h
    have e : lean04Abs (0 : Rat) = 0 := if_pos (by grind)
    exact e

/- The cancellation witness: a zero signed sum with both
    residuals nonzero. This is the exact shape that makes
    sum-then-norm debt unsound as a zero test. -/
theorem lean04c_signed_sum_zero_not_each :
    ∃ a b : Rat, a + b = 0 ∧ a ≠ 0 ∧ b ≠ 0 := by
  refine ⟨1, -1, by grind, by grind, by grind⟩

/- Cancellation needs both sides: if the signed sum is
    zero and one residual is zero, the other is forced
    zero. A single nonzero residual cannot hide. -/
theorem lean04c_signed_sum_zero_of_left_zero
    (a b : Rat) (h : a + b = 0) (ha : a = 0) : b = 0 := by
  grind

theorem lean04c_signed_sum_zero_of_right_zero
    (a b : Rat) (h : a + b = 0) (hb : b = 0) : a = 0 := by
  grind

/- Magnitude-then-sum is an exact zero test: the sum of
    magnitudes is zero iff each residual is zero. Both
    directions are stated; neither is left as folklore. -/
theorem lean04c_abs_sum_zero_iff (a b : Rat) :
    lean04Abs a + lean04Abs b = 0 <-> a = 0 ∧ b = 0 := by
  constructor
  · intro h
    have ha := lean04c_abs_nonneg a
    have hb := lean04c_abs_nonneg b
    have ea : lean04Abs a = 0 := by grind
    have eb : lean04Abs b = 0 := by grind
    exact ⟨(lean04c_abs_eq_zero_iff a).mp ea,
      (lean04c_abs_eq_zero_iff b).mp eb⟩
  · intro h
    obtain ⟨ha, hb⟩ := h
    have ea : lean04Abs a = 0 :=
      (lean04c_abs_eq_zero_iff a).mpr ha
    have eb : lean04Abs b = 0 :=
      (lean04c_abs_eq_zero_iff b).mpr hb
    grind

/- A nonzero residual makes the magnitude sum strictly
    positive: norm-then-sum cannot cancel it away. -/
theorem lean04c_abs_sum_pos_of_left_ne_zero
    (a b : Rat) (ha : a ≠ 0) :
    0 < lean04Abs a + lean04Abs b := by
  have hpos : 0 < lean04Abs a := by
    have hnn := lean04c_abs_nonneg a
    have hne : lean04Abs a ≠ 0 := by
      intro hz
      exact ha ((lean04c_abs_eq_zero_iff a).mp hz)
    grind
  have hb := lean04c_abs_nonneg b
  grind

/- Square of a rational is nonnegative, by sign case.
    Stated here so the square-sum boundary below needs no
    library lemma beyond Rat.mul_nonneg. -/
theorem lean04c_sq_nonneg (a : Rat) : 0 <= a * a := by
  by_cases h : 0 <= a
  · exact Rat.mul_nonneg h h
  · have h1 : 0 <= -a := by grind
    have h2 := Rat.mul_nonneg h1 h1
    grind

/- Square-then-sum is also an exact zero test, with the
    same iff shape as the magnitude sum. Either norm
    order (norm first, then sum) is sound; only the
    signed sum is not. -/
theorem lean04c_sq_sum_zero_iff (a b : Rat) :
    a * a + b * b = 0 <-> a = 0 ∧ b = 0 := by
  constructor
  · intro h
    have ha := lean04c_sq_nonneg a
    have hb := lean04c_sq_nonneg b
    have ea : a * a = 0 := by grind
    have eb : b * b = 0 := by grind
    constructor
    · cases Rat.mul_eq_zero.mp ea with
      | inl h1 => exact h1
      | inr h1 => exact h1
    · cases Rat.mul_eq_zero.mp eb with
      | inl h1 => exact h1
      | inr h1 => exact h1
  · intro h
    obtain ⟨ha, hb⟩ := h
    subst ha
    subst hb
    grind

#check @lean04c_abs_nonneg
#check @lean04c_abs_eq_zero_iff
#check @lean04c_signed_sum_zero_not_each
#check @lean04c_signed_sum_zero_of_left_zero
#check @lean04c_signed_sum_zero_of_right_zero
#check @lean04c_abs_sum_zero_iff
#check @lean04c_abs_sum_pos_of_left_ne_zero
#check @lean04c_sq_nonneg
#check @lean04c_sq_sum_zero_iff
