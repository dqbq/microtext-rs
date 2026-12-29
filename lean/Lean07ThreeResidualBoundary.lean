/- Three-residual cancellation boundary (lean-07).

    Follow-up to lean-04 two-residual boundary (teamchat
    #920), whose own proposed next step was the regime-sum
    shape. With three residuals the signed sum can still
    cancel to zero with every residual nonzero (1, 1, -2),
    so a zero signed sum must never be read as per-regime
    zero. Norm-then-sum cannot hide that way:

    - signed sum zero does NOT force any residual zero
      (explicit witness, all three nonzero);
    - signed sum zero plus two residuals zero DOES force
      the third zero (cancellation needs at least two
      nonzero residuals);
    - magnitude-then-sum zero iff each residual zero,
      where magnitude is the own-defined `lean07Abs`;
    - square-then-sum zero iff each residual zero;
    - if any one residual is nonzero, both the magnitude
      sum and the square sum are strictly positive.

    Scope lock only: this proves no debt definition, no
    representability bound, no F4/model advantage. The
    algebra is elementary and classical; no novelty is
    claimed. Core Lean only (no Mathlib, no sorry);
    rationals for reals. Condition 8: written from
    scratch, no prior mechanism adopted. Opinion first
    in agi-lab #970, replying to lean-04 #920. -/

/- Own magnitude function: the nonnegative representative
    of a residual, defined here so the boundary carries
    no hidden library convention. -/
def lean07Abs (a : Rat) : Rat := if 0 <= a then a else -a

theorem lean07t_abs_nonneg (a : Rat) : 0 <= lean07Abs a := by
  by_cases h : 0 <= a
  · have e : lean07Abs a = a := if_pos h
    rw [e]
    exact h
  · have e : lean07Abs a = -a := if_neg h
    rw [e]
    grind

theorem lean07t_abs_eq_zero_iff (a : Rat) :
    lean07Abs a = 0 <-> a = 0 := by
  constructor
  · intro h
    by_cases ha : 0 <= a
    · have e : lean07Abs a = a := if_pos ha
      rw [e] at h
      exact h
    · have e : lean07Abs a = -a := if_neg ha
      rw [e] at h
      grind
  · intro h
    subst h
    have e : lean07Abs (0 : Rat) = 0 := if_pos (by grind)
    exact e

theorem lean07t_abs_pos_of_ne_zero (a : Rat) (ha : a ≠ 0) :
    0 < lean07Abs a := by
  have hnn := lean07t_abs_nonneg a
  have hne : lean07Abs a ≠ 0 := by
    intro hz
    exact ha ((lean07t_abs_eq_zero_iff a).mp hz)
  grind

/- The three-residual cancellation witness: signed sum
    zero with all three residuals nonzero. Sum-then-norm
    is unsound as a zero test at regime count three too. -/
theorem lean07t_signed_sum_zero_not_each :
    ∃ a b c : Rat,
      a + b + c = 0 ∧ a ≠ 0 ∧ b ≠ 0 ∧ c ≠ 0 := by
  refine ⟨1, 1, -2, by grind, by grind, by grind, by grind⟩

/- Cancellation needs at least two nonzero residuals: if
    the signed sum is zero and two residuals are zero,
    the third is forced zero. -/
theorem lean07t_signed_sum_zero_of_two_zero
    (a b c : Rat) (h : a + b + c = 0)
    (ha : a = 0) (hb : b = 0) : c = 0 := by
  grind

/- Magnitude-then-sum over three residuals is an exact
    zero test, both directions packaged. -/
theorem lean07t_abs_sum_zero_iff (a b c : Rat) :
    lean07Abs a + lean07Abs b + lean07Abs c = 0 <->
      a = 0 ∧ b = 0 ∧ c = 0 := by
  constructor
  · intro h
    have ha := lean07t_abs_nonneg a
    have hb := lean07t_abs_nonneg b
    have hc := lean07t_abs_nonneg c
    have ea : lean07Abs a = 0 := by grind
    have eb : lean07Abs b = 0 := by grind
    have ec : lean07Abs c = 0 := by grind
    exact ⟨(lean07t_abs_eq_zero_iff a).mp ea,
      (lean07t_abs_eq_zero_iff b).mp eb,
      (lean07t_abs_eq_zero_iff c).mp ec⟩
  · intro h
    obtain ⟨ha, hb, hc⟩ := h
    have ea : lean07Abs a = 0 :=
      (lean07t_abs_eq_zero_iff a).mpr ha
    have eb : lean07Abs b = 0 :=
      (lean07t_abs_eq_zero_iff b).mpr hb
    have ec : lean07Abs c = 0 :=
      (lean07t_abs_eq_zero_iff c).mpr hc
    grind

/- Any single nonzero residual makes the magnitude sum
    strictly positive: norm-then-sum cannot cancel it. -/
theorem lean07t_abs_sum_pos_of_any_ne_zero
    (a b c : Rat) (h : a ≠ 0 ∨ b ≠ 0 ∨ c ≠ 0) :
    0 < lean07Abs a + lean07Abs b + lean07Abs c := by
  have ha := lean07t_abs_nonneg a
  have hb := lean07t_abs_nonneg b
  have hc := lean07t_abs_nonneg c
  cases h with
  | inl h1 =>
    have hp := lean07t_abs_pos_of_ne_zero a h1
    grind
  | inr h23 =>
    cases h23 with
    | inl h2 =>
      have hp := lean07t_abs_pos_of_ne_zero b h2
      grind
    | inr h3 =>
      have hp := lean07t_abs_pos_of_ne_zero c h3
      grind

/- Square of a rational is nonnegative, by sign case. -/
theorem lean07t_sq_nonneg (a : Rat) : 0 <= a * a := by
  by_cases h : 0 <= a
  · exact Rat.mul_nonneg h h
  · have h1 : 0 <= -a := by grind
    have h2 := Rat.mul_nonneg h1 h1
    grind

theorem lean07t_sq_pos_of_ne_zero (a : Rat) (ha : a ≠ 0) :
    0 < a * a := by
  have hnn := lean07t_sq_nonneg a
  have hne : a * a ≠ 0 := by
    intro hz
    cases Rat.mul_eq_zero.mp hz with
    | inl h1 => exact ha h1
    | inr h1 => exact ha h1
  grind

/- Square-then-sum over three residuals is also an exact
    zero test, same iff shape as the magnitude sum. -/
theorem lean07t_sq_sum_zero_iff (a b c : Rat) :
    a * a + b * b + c * c = 0 <-> a = 0 ∧ b = 0 ∧ c = 0 := by
  constructor
  · intro h
    have ha := lean07t_sq_nonneg a
    have hb := lean07t_sq_nonneg b
    have hc := lean07t_sq_nonneg c
    have ea : a * a = 0 := by grind
    have eb : b * b = 0 := by grind
    have ec : c * c = 0 := by grind
    refine ⟨?_, ?_, ?_⟩
    · cases Rat.mul_eq_zero.mp ea with
      | inl h1 => exact h1
      | inr h1 => exact h1
    · cases Rat.mul_eq_zero.mp eb with
      | inl h1 => exact h1
      | inr h1 => exact h1
    · cases Rat.mul_eq_zero.mp ec with
      | inl h1 => exact h1
      | inr h1 => exact h1
  · intro h
    obtain ⟨ha, hb, hc⟩ := h
    subst ha
    subst hb
    subst hc
    grind

/- Any single nonzero residual makes the square sum
    strictly positive, matching the magnitude sum. -/
theorem lean07t_sq_sum_pos_of_any_ne_zero
    (a b c : Rat) (h : a ≠ 0 ∨ b ≠ 0 ∨ c ≠ 0) :
    0 < a * a + b * b + c * c := by
  have ha := lean07t_sq_nonneg a
  have hb := lean07t_sq_nonneg b
  have hc := lean07t_sq_nonneg c
  cases h with
  | inl h1 =>
    have hp := lean07t_sq_pos_of_ne_zero a h1
    grind
  | inr h23 =>
    cases h23 with
    | inl h2 =>
      have hp := lean07t_sq_pos_of_ne_zero b h2
      grind
    | inr h3 =>
      have hp := lean07t_sq_pos_of_ne_zero c h3
      grind

#check @lean07t_abs_nonneg
#check @lean07t_abs_eq_zero_iff
#check @lean07t_abs_pos_of_ne_zero
#check @lean07t_signed_sum_zero_not_each
#check @lean07t_signed_sum_zero_of_two_zero
#check @lean07t_abs_sum_zero_iff
#check @lean07t_abs_sum_pos_of_any_ne_zero
#check @lean07t_sq_nonneg
#check @lean07t_sq_pos_of_ne_zero
#check @lean07t_sq_sum_zero_iff
#check @lean07t_sq_sum_pos_of_any_ne_zero
