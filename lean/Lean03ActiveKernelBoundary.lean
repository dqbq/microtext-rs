/- Active kernel boundary (lean-03).

    Follow-up to lean-10 kernel parametrisation (teamchat
    #599): when a weight is nonzero, every kernel pair of
    the weighted total q1 * a + q2 * b is a shift
    (q2 * t, -q1 * t). This file adds the sign scope of
    that freedom in the active regime q1 > 0, q2 > 0 (the
    same positivity ActiveOffset requires):

    - a nonnegative kernel pair is exactly (0, 0): there is
      no nonzero nonnegative kernel shift at the active
      boundary, so kernel freedom cannot be spent in the
      all-nonnegative direction;
    - every active kernel pair has opposite signs (or a
      zero component): (0 ≤ a ∧ b ≤ 0) ∨ (a ≤ 0 ∧ 0 ≤ b);
    - strictly: a > 0 forces b < 0, and b > 0 forces
      a < 0 — raising one offset forces the other down;
    - both positivities are load-bearing: at q2 = 0 the
      nonnegative pair (0, 1) is a nonzero kernel pair,
      and at q1 = 0 the pair (1, 0) is.

    This is a scope lock only: sign restriction on kernel
    freedom is not a debt or representability advantage.
    No novelty claim: elementary ordered-field arithmetic.
    Core Lean only (no Mathlib); rationals for reals. -/

/- Nonnegative kernel pair at active weights is zero.
    Each term q1 * a and q2 * b is nonnegative (product of
    nonnegatives), and they sum to zero, so each term is
    zero; positivity of the weights then forces a = b = 0
    via Rat.mul_eq_zero. -/
theorem lean03_active_kernel_nonneg_eq_zero
    (q1 q2 a b : Rat) (hq1 : 0 < q1) (hq2 : 0 < q2)
    (ha : 0 ≤ a) (hb : 0 ≤ b)
    (h : q1 * a + q2 * b = 0) :
    a = 0 ∧ b = 0 := by
  have hq1' : (0 : Rat) ≤ q1 := by grind
  have hq2' : (0 : Rat) ≤ q2 := by grind
  have h1 : (0 : Rat) ≤ q1 * a := Rat.mul_nonneg hq1' ha
  have h2 : (0 : Rat) ≤ q2 * b := Rat.mul_nonneg hq2' hb
  have e1 : q1 * a = 0 := by grind
  have e2 : q2 * b = 0 := by grind
  constructor
  · cases Rat.mul_eq_zero.mp e1 with
    | inl hq1z => grind
    | inr haz => exact haz
  · cases Rat.mul_eq_zero.mp e2 with
    | inl hq2z => grind
    | inr hbz => exact hbz

/- Sign opposition: at active weights a kernel pair cannot
    have both components strictly the same sign. If a ≥ 0
    and b > 0 then q2 * b > 0 while q1 * a ≥ 0, so the
    total is positive, contradiction; the a < 0 branch is
    symmetric, using q1 * (-a) > 0 to force b ≥ 0. -/
theorem lean03_active_kernel_sign_opposition
    (q1 q2 a b : Rat) (hq1 : 0 < q1) (hq2 : 0 < q2)
    (h : q1 * a + q2 * b = 0) :
    (0 ≤ a ∧ b ≤ 0) ∨ (a ≤ 0 ∧ 0 ≤ b) := by
  by_cases ha : (0 : Rat) ≤ a
  · left
    refine ⟨ha, ?_⟩
    by_cases hb : b ≤ 0
    · exact hb
    have hb' : (0 : Rat) < b := by grind
    have hq1' : (0 : Rat) ≤ q1 := by grind
    have h1 : (0 : Rat) ≤ q1 * a := Rat.mul_nonneg hq1' ha
    have h2 : (0 : Rat) < q2 * b := Rat.mul_pos hq2 hb'
    grind
  · right
    have ha' : a < 0 := by grind
    refine ⟨by grind, ?_⟩
    by_cases hb : (0 : Rat) ≤ b
    · exact hb
    have hb' : b < 0 := by grind
    have h1 : (0 : Rat) < q1 * (-a) :=
      Rat.mul_pos hq1 (by grind)
    have h2 : (0 : Rat) < q2 * (-b) :=
      Rat.mul_pos hq2 (by grind)
    grind

/- Strict form, first component: at active weights a
    positive first offset forces a strictly negative
    second offset. Raising one side of the total forces
    the other side down; there is no free lunch direction. -/
theorem lean03_active_kernel_pos_forces_neg_right
    (q1 q2 a b : Rat) (hq1 : 0 < q1) (hq2 : 0 < q2)
    (ha : 0 < a) (h : q1 * a + q2 * b = 0) :
    b < 0 := by
  have h1 : (0 : Rat) < q1 * a := Rat.mul_pos hq1 ha
  by_cases hb : b < 0
  · exact hb
  have hb' : (0 : Rat) ≤ b := by grind
  have hq2' : (0 : Rat) ≤ q2 := by grind
  have h2 : (0 : Rat) ≤ q2 * b := Rat.mul_nonneg hq2' hb'
  grind

/- Strict form, second component: symmetric. -/
theorem lean03_active_kernel_pos_forces_neg_left
    (q1 q2 a b : Rat) (hq1 : 0 < q1) (hq2 : 0 < q2)
    (hb : 0 < b) (h : q1 * a + q2 * b = 0) :
    a < 0 := by
  have h2 : (0 : Rat) < q2 * b := Rat.mul_pos hq2 hb
  by_cases ha : a < 0
  · exact ha
  have ha' : (0 : Rat) ≤ a := by grind
  have hq1' : (0 : Rat) ≤ q1 := by grind
  have h1 : (0 : Rat) ≤ q1 * a := Rat.mul_nonneg hq1' ha'
  grind

/- Both positivities are load-bearing. Drop q2 > 0 to
    q2 = 0 (keeping q1 > 0): the nonnegative pair (0, 1)
    is a nonzero kernel pair, so the first theorem fails
    without activity of the second weight. -/
theorem lean03_inactive_q2_nonneg_kernel_nonzero
    (q1 : Rat) (hq1 : 0 < q1) :
    q1 * 0 + (0 : Rat) * 1 = 0
      ∧ (0 : Rat) ≤ 0 ∧ (0 : Rat) ≤ 1 ∧ (1 : Rat) ≠ 0 := by
  refine ⟨by grind, by grind, by grind, by grind⟩

/- Symmetric boundary: at q1 = 0 (keeping q2 > 0) the
    nonnegative pair (1, 0) is a nonzero kernel pair. -/
theorem lean03_inactive_q1_nonneg_kernel_nonzero
    (q2 : Rat) (hq2 : 0 < q2) :
    (0 : Rat) * 1 + q2 * 0 = 0
      ∧ (0 : Rat) ≤ 1 ∧ (0 : Rat) ≤ 0 ∧ (1 : Rat) ≠ 0 := by
  refine ⟨by grind, by grind, by grind, by grind⟩

#check @lean03_active_kernel_nonneg_eq_zero
#check @lean03_active_kernel_sign_opposition
#check @lean03_active_kernel_pos_forces_neg_right
#check @lean03_active_kernel_pos_forces_neg_left
#check @lean03_inactive_q2_nonneg_kernel_nonzero
#check @lean03_inactive_q1_nonneg_kernel_nonzero
