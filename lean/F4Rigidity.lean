/-- F4 rigidity, scalar step.

    Prefix renormalisation with a shared map `b`: at the first
    position only offset 1 is available, so its weight is
    `q1 / q1 = 1`; once offset 2 also becomes available the same
    shared map is scaled by `q1 / (q1 + q2)`. If both positions
    must reproduce the same nonzero target `A`, contradiction:
    the second scaling is strictly below 1, so no single shared
    map serves two active offsets. This is the scalar core of
    the F4 representability bound `|P| <= 1`.

    Core Lean only (no Mathlib); rationals stand in for reals. -/
theorem f4_rigidity_scalar (b A q1 q2 : Rat)
    (hq1 : 0 < q1) (hq2 : 0 < q2) (hA : A ≠ 0)
    (h1 : b * (q1 / q1) = A)
    (h2 : b * (q1 / (q1 + q2)) = A) : False := by
  have hq1ne : q1 ≠ 0 := by
    intro h; rw [h] at hq1; exact (lt_self_iff_false 0).mp hq1
  have hsumpos : 0 < q1 + q2 := add_pos hq1 hq2
  have hsumne : q1 + q2 ≠ 0 := by
    intro h; rw [h] at hsumpos; exact (lt_self_iff_false 0).mp hsumpos
  -- First position: weight is 1, so the shared map equals A.
  have hself : q1 / q1 = 1 := by simp [hq1ne]
  rw [hself, mul_one] at h1
  subst h1
  -- Second position: A * (q1 / (q1 + q2)) = A, and A ≠ 0,
  -- so the fraction itself must be 1.
  have hfrac : q1 / (q1 + q2) = 1 := by
    have h : A * (q1 / (q1 + q2)) = A * 1 := by
      rw [mul_one]; exact h2
    exact mul_left_cancel₀ hA h
  -- Hence q1 = q1 + q2, forcing q2 = 0, against q2 > 0.
  have heq : q1 = q1 + q2 := by
    have h := congrArg (fun x => x * (q1 + q2)) hfrac
    simp only [div_mul_cancel₀ _ hsumne, one_mul] at h
    exact h
  have : q2 = 0 := by
    have h := congrArg (fun x => x - q1) heq
    simp only [add_sub_cancel_left, sub_self] at h
    exact h.symm
  rw [this] at hq2
  exact (lt_self_iff_false 0).mp hq2

#check @f4_rigidity_scalar
