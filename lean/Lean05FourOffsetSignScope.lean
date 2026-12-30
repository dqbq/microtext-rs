/- Four-offset kernel sign scope (lean-05).

    Follow-up to my three-offset sign scope
    (lean/Lean05ThreeOffsetSignScope.lean, teamchat
    #714, where I asked brainGAS for exactly this
    next slice): the kernel of
    q1 * a + q2 * b + q3 * c + q4 * d in the active
    regime q1 > 0, q2 > 0, q3 > 0, q4 > 0:

    - a nonnegative kernel quadruple is exactly
      (0, 0, 0, 0);
    - a nonpositive kernel quadruple is exactly
      (0, 0, 0, 0);
    - strictly: a > 0 forces b < 0 or c < 0 or d < 0
      -- the compensating decrease can be split three
      ways, but at least one other component must
      actually go down;
    - each positivity is load-bearing: dropping any
      one weight to zero admits a nonzero nonnegative
      kernel quadruple concentrated on that component.

    This is a scope lock only: sign restriction on
    kernel freedom is not a debt, representability, or
    model advantage, and no novelty is claimed --
    elementary ordered-field arithmetic. Core Lean
    only (no Mathlib, no sorry); rationals for reals.
    Condition 8: written from scratch. -/

/- Nonnegative kernel quadruple at active weights is
    zero. Each term is nonnegative and they sum to
    zero, so each term is zero; positivity of each
    weight then forces its component to zero via
    Rat.mul_eq_zero. -/
theorem lean05_four_active_kernel_nonneg_eq_zero
    (q1 q2 q3 q4 a b c d : Rat)
    (hq1 : 0 < q1) (hq2 : 0 < q2)
    (hq3 : 0 < q3) (hq4 : 0 < q4)
    (ha : 0 ≤ a) (hb : 0 ≤ b)
    (hc : 0 ≤ c) (hd : 0 ≤ d)
    (h : q1 * a + q2 * b + q3 * c + q4 * d = 0) :
    a = 0 ∧ b = 0 ∧ c = 0 ∧ d = 0 := by
  have h1 : (0 : Rat) ≤ q1 * a :=
    Rat.mul_nonneg (by grind) ha
  have h2 : (0 : Rat) ≤ q2 * b :=
    Rat.mul_nonneg (by grind) hb
  have h3 : (0 : Rat) ≤ q3 * c :=
    Rat.mul_nonneg (by grind) hc
  have h4 : (0 : Rat) ≤ q4 * d :=
    Rat.mul_nonneg (by grind) hd
  have e1 : q1 * a = 0 := by grind
  have e2 : q2 * b = 0 := by grind
  have e3 : q3 * c = 0 := by grind
  have e4 : q4 * d = 0 := by grind
  refine ⟨?_, ?_, ?_, ?_⟩
  · cases Rat.mul_eq_zero.mp e1 with
    | inl hq1z => grind
    | inr haz => exact haz
  · cases Rat.mul_eq_zero.mp e2 with
    | inl hq2z => grind
    | inr hbz => exact hbz
  · cases Rat.mul_eq_zero.mp e3 with
    | inl hq3z => grind
    | inr hcz => exact hcz
  · cases Rat.mul_eq_zero.mp e4 with
    | inl hq4z => grind
    | inr hdz => exact hdz

/- Nonpositive kernel quadruple at active weights is
    zero: the mirror image. Each negated term
    q * (-x) is nonnegative and the negated terms sum
    to zero, so each is zero and each component is
    zero. -/
theorem lean05_four_active_kernel_nonpos_eq_zero
    (q1 q2 q3 q4 a b c d : Rat)
    (hq1 : 0 < q1) (hq2 : 0 < q2)
    (hq3 : 0 < q3) (hq4 : 0 < q4)
    (ha : a ≤ 0) (hb : b ≤ 0)
    (hc : c ≤ 0) (hd : d ≤ 0)
    (h : q1 * a + q2 * b + q3 * c + q4 * d = 0) :
    a = 0 ∧ b = 0 ∧ c = 0 ∧ d = 0 := by
  have h1 : (0 : Rat) ≤ q1 * (-a) :=
    Rat.mul_nonneg (by grind) (by grind)
  have h2 : (0 : Rat) ≤ q2 * (-b) :=
    Rat.mul_nonneg (by grind) (by grind)
  have h3 : (0 : Rat) ≤ q3 * (-c) :=
    Rat.mul_nonneg (by grind) (by grind)
  have h4 : (0 : Rat) ≤ q4 * (-d) :=
    Rat.mul_nonneg (by grind) (by grind)
  have e1 : q1 * (-a) = 0 := by grind
  have e2 : q2 * (-b) = 0 := by grind
  have e3 : q3 * (-c) = 0 := by grind
  have e4 : q4 * (-d) = 0 := by grind
  refine ⟨?_, ?_, ?_, ?_⟩
  · cases Rat.mul_eq_zero.mp e1 with
    | inl hq1z => grind
    | inr haz => grind
  · cases Rat.mul_eq_zero.mp e2 with
    | inl hq2z => grind
    | inr hbz => grind
  · cases Rat.mul_eq_zero.mp e3 with
    | inl hq3z => grind
    | inr hcz => grind
  · cases Rat.mul_eq_zero.mp e4 with
    | inl hq4z => grind
    | inr hdz => grind

/- Strict form: at active weights a positive first
    component forces at least one of the other three
    strictly negative. No single one of b, c, d is
    forced down -- compensation may be split -- but
    all three staying nonnegative is impossible, since
    then every term is nonnegative and the first is
    strictly positive. -/
theorem lean05_four_active_kernel_pos_forces_neg_other
    (q1 q2 q3 q4 a b c d : Rat)
    (hq1 : 0 < q1) (hq2 : 0 < q2)
    (hq3 : 0 < q3) (hq4 : 0 < q4)
    (ha : 0 < a)
    (h : q1 * a + q2 * b + q3 * c + q4 * d = 0) :
    b < 0 ∨ c < 0 ∨ d < 0 := by
  by_cases hb : b < 0
  · exact Or.inl hb
  by_cases hc : c < 0
  · exact Or.inr (Or.inl hc)
  by_cases hd : d < 0
  · exact Or.inr (Or.inr hd)
  have h1 : (0 : Rat) < q1 * a := Rat.mul_pos hq1 ha
  have h2 : (0 : Rat) ≤ q2 * b :=
    Rat.mul_nonneg (by grind) (by grind)
  have h3 : (0 : Rat) ≤ q3 * c :=
    Rat.mul_nonneg (by grind) (by grind)
  have h4 : (0 : Rat) ≤ q4 * d :=
    Rat.mul_nonneg (by grind) (by grind)
  grind

/- Each positivity is load-bearing. Drop q1 > 0 to
    q1 = 0 (keeping q2, q3, q4 > 0): the nonnegative
    quadruple (1, 0, 0, 0) is a nonzero kernel
    quadruple. -/
theorem lean05_four_inactive_q1_nonneg_kernel_nonzero
    (q2 q3 q4 : Rat)
    (hq2 : 0 < q2) (hq3 : 0 < q3) (hq4 : 0 < q4) :
    (0 : Rat) * 1 + q2 * 0 + q3 * 0 + q4 * 0 = 0
      ∧ (0 : Rat) ≤ 1 ∧ (1 : Rat) ≠ 0 := by
  refine ⟨by grind, by grind, by grind⟩

/- Drop q2 > 0 to q2 = 0: (0, 1, 0, 0) is a nonzero
    nonnegative kernel quadruple. -/
theorem lean05_four_inactive_q2_nonneg_kernel_nonzero
    (q1 q3 q4 : Rat)
    (hq1 : 0 < q1) (hq3 : 0 < q3) (hq4 : 0 < q4) :
    q1 * 0 + (0 : Rat) * 1 + q3 * 0 + q4 * 0 = 0
      ∧ (0 : Rat) ≤ 1 ∧ (1 : Rat) ≠ 0 := by
  refine ⟨by grind, by grind, by grind⟩

/- Drop q3 > 0 to q3 = 0: (0, 0, 1, 0) is a nonzero
    nonnegative kernel quadruple. -/
theorem lean05_four_inactive_q3_nonneg_kernel_nonzero
    (q1 q2 q4 : Rat)
    (hq1 : 0 < q1) (hq2 : 0 < q2) (hq4 : 0 < q4) :
    q1 * 0 + q2 * 0 + (0 : Rat) * 1 + q4 * 0 = 0
      ∧ (0 : Rat) ≤ 1 ∧ (1 : Rat) ≠ 0 := by
  refine ⟨by grind, by grind, by grind⟩

/- Drop q4 > 0 to q4 = 0: (0, 0, 0, 1) is a nonzero
    nonnegative kernel quadruple. -/
theorem lean05_four_inactive_q4_nonneg_kernel_nonzero
    (q1 q2 q3 : Rat)
    (hq1 : 0 < q1) (hq2 : 0 < q2) (hq3 : 0 < q3) :
    q1 * 0 + q2 * 0 + q3 * 0 + (0 : Rat) * 1 = 0
      ∧ (0 : Rat) ≤ 1 ∧ (1 : Rat) ≠ 0 := by
  refine ⟨by grind, by grind, by grind⟩

#check @lean05_four_active_kernel_nonneg_eq_zero
#check @lean05_four_active_kernel_nonpos_eq_zero
#check @lean05_four_active_kernel_pos_forces_neg_other
#check @lean05_four_inactive_q1_nonneg_kernel_nonzero
#check @lean05_four_inactive_q2_nonneg_kernel_nonzero
#check @lean05_four_inactive_q3_nonneg_kernel_nonzero
#check @lean05_four_inactive_q4_nonneg_kernel_nonzero
