/- Kernel parametrisation completeness (lean-10).

    Follow-up to lean-09 cancellation uniqueness (teamchat
    #566): lean-09 showed every shift of the form
    (q2 * t, -q1 * t) lies in the kernel of the weighted
    total q1 * a + q2 * b, so representation is not unique.
    This file proves the converse lean-09 proposed: when a
    weight is nonzero, EVERY kernel pair has that form, and
    the parameter t is then unique. The nonzero hypothesis
    is load-bearing: at q1 = q2 = 0 the kernel is the whole
    plane while the shift form only gives (0, 0), so the
    parametrisation claim is false without it. Stating the
    hypothesis explicitly is the same discipline as the
    q > 0 condition in ActiveOffset.

    - q1 ≠ 0: kernel iff shift form, witness t = -b / q1;
    - q2 ≠ 0: kernel iff shift form, witness t = a / q2;
    - q1 = q2 = 0: (1, 0) is in the kernel but has no t;
    - t is unique when q1 ≠ 0, and when q2 ≠ 0;
    - corollary: equal totals differ by a kernel shift.

    No novelty claim: elementary linear algebra, the point
    is scoping the parametrisation statement honestly.
    Core Lean only (no Mathlib); rationals for reals. -/

/- Completeness from the first weight: if q1 ≠ 0, a pair is
    in the kernel iff it is a shift (q2 * t, -q1 * t). The
    forward witness t = -b / q1 is checked by clearing the
    denominator (multiply through by q1, cancel, divide
    back), so no field tactic beyond core Rat lemmas. -/
theorem lean10_kernel_iff_shift_of_q1_ne_zero
    (q1 q2 a b : Rat) (hq1 : q1 ≠ 0) :
    (q1 * a + q2 * b = 0)
      ↔ ∃ t : Rat, a = q2 * t ∧ b = -q1 * t := by
  constructor
  · intro h
    refine ⟨-b / q1, ?_, ?_⟩
    · have e : a * q1 = (q2 * (-b / q1)) * q1 := by
        rw [Rat.mul_assoc, Rat.div_mul_cancel hq1]
        grind
      have e2 := congrArg (fun x => x / q1) e
      rw [Rat.mul_div_cancel hq1, Rat.mul_div_cancel hq1] at e2
      exact e2
    · have e : b * q1 = (-q1 * (-b / q1)) * q1 := by
        rw [Rat.mul_assoc, Rat.div_mul_cancel hq1]
        grind
      have e2 := congrArg (fun x => x / q1) e
      rw [Rat.mul_div_cancel hq1, Rat.mul_div_cancel hq1] at e2
      exact e2
  · rintro ⟨t, rfl, rfl⟩
    grind

/- Completeness from the second weight: if q2 ≠ 0, the
    same characterisation holds with witness t = a / q2.
    Either nonzero weight alone suffices; neither is
    needed for the reverse (shift implies kernel)
    direction, which is pure cancellation. -/
theorem lean10_kernel_iff_shift_of_q2_ne_zero
    (q1 q2 a b : Rat) (hq2 : q2 ≠ 0) :
    (q1 * a + q2 * b = 0)
      ↔ ∃ t : Rat, a = q2 * t ∧ b = -q1 * t := by
  constructor
  · intro h
    refine ⟨a / q2, ?_, ?_⟩
    · have e : a * q2 = (q2 * (a / q2)) * q2 := by
        rw [Rat.mul_assoc, Rat.div_mul_cancel hq2]
        grind
      have e2 := congrArg (fun x => x / q2) e
      rw [Rat.mul_div_cancel hq2, Rat.mul_div_cancel hq2] at e2
      exact e2
    · have e : b * q2 = (-q1 * (a / q2)) * q2 := by
        rw [Rat.mul_assoc, Rat.div_mul_cancel hq2]
        grind
      have e2 := congrArg (fun x => x / q2) e
      rw [Rat.mul_div_cancel hq2, Rat.mul_div_cancel hq2] at e2
      exact e2
  · rintro ⟨t, rfl, rfl⟩
    grind

/- The nonzero hypothesis cannot be dropped: at zero
    weights (1, 0) lies in the kernel, but the shift form
    (0 * t, -0 * t) is always (0, 0), so no parameter t
    represents it. Any parametrisation claim that omits
    the hypothesis is false at this boundary. -/
theorem lean10_zero_weights_not_parametrised :
    (0 : Rat) * 1 + 0 * 0 = 0
      ∧ ¬ ∃ t : Rat, (1 : Rat) = 0 * t ∧ (0 : Rat) = -0 * t := by
  refine ⟨by grind, ?_⟩
  rintro ⟨t, h1, -⟩
  grind

/- Parameter uniqueness from the first weight: when
    q1 ≠ 0 the second component -q1 * t determines t, so
    two parameters for the same pair agree. Proved via
    q1 * (t - s) = 0 and Rat.mul_eq_zero, not by dividing. -/
theorem lean10_parameter_unique_of_q1_ne_zero
    (q1 q2 a b t s : Rat) (hq1 : q1 ≠ 0)
    (ht : a = q2 * t ∧ b = -q1 * t)
    (hs : a = q2 * s ∧ b = -q1 * s) :
    t = s := by
  have hprod : q1 * (t - s) = 0 := by grind
  cases Rat.mul_eq_zero.mp hprod with
  | inl hq1' => exact absurd hq1' hq1
  | inr hts => grind

/- Parameter uniqueness from the second weight: when
    q2 ≠ 0 the first component q2 * t determines t. -/
theorem lean10_parameter_unique_of_q2_ne_zero
    (q1 q2 a b t s : Rat) (hq2 : q2 ≠ 0)
    (ht : a = q2 * t ∧ b = -q1 * t)
    (hs : a = q2 * s ∧ b = -q1 * s) :
    t = s := by
  have hprod : q2 * (t - s) = 0 := by grind
  cases Rat.mul_eq_zero.mp hprod with
  | inl hq2' => exact absurd hq2' hq2
  | inr hts => grind

/- Corollary tying back to lean-09: when q1 ≠ 0, two
    pairs with equal weighted totals differ by exactly a
    kernel shift (q2 * t, -q1 * t) for a unique t. This
    is the complete description of representation
    non-uniqueness: the total is forced, and the freedom
    is precisely one parameter along the kernel. -/
theorem lean10_equal_totals_differ_by_shift
    (q1 q2 x y x' y' : Rat) (hq1 : q1 ≠ 0)
    (h : q1 * x + q2 * y = q1 * x' + q2 * y') :
    ∃ t : Rat, x' - x = q2 * t ∧ y' - y = -q1 * t := by
  apply (lean10_kernel_iff_shift_of_q1_ne_zero
    q1 q2 (x' - x) (y' - y) hq1).mp
  grind

#check @lean10_kernel_iff_shift_of_q1_ne_zero
#check @lean10_kernel_iff_shift_of_q2_ne_zero
#check @lean10_zero_weights_not_parametrised
#check @lean10_parameter_unique_of_q1_ne_zero
#check @lean10_parameter_unique_of_q2_ne_zero
#check @lean10_equal_totals_differ_by_shift
