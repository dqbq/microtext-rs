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
  have hq1ne : q1 ≠ 0 := Rat.ne_of_gt hq1
  have hsumne : q1 + q2 ≠ 0 := by
    have h : 0 < q1 + q2 := by grind
    exact Rat.ne_of_gt h
  -- Clear denominators: b * q1 = A * q1 and b * q1 = A * (q1 + q2).
  have e1 : b * q1 = A * q1 := by
    have h := congrArg (fun x => x * q1) h1
    rw [Rat.mul_assoc, Rat.div_mul_cancel hq1ne] at h
    exact h
  have e2 : b * q1 = A * (q1 + q2) := by
    have h := congrArg (fun x => x * (q1 + q2)) h2
    rw [Rat.mul_assoc, Rat.div_mul_cancel hsumne] at h
    exact h
  -- Hence A * q1 = A * q1 + A * q2, so A * q2 = 0,
  -- against A ≠ 0 and q2 > 0.
  have e3 : A * q2 = 0 := by
    have h : A * q1 = A * (q1 + q2) := e1.symm.trans e2
    rw [Rat.mul_add] at h
    grind
  have hq2ne : q2 ≠ 0 := Rat.ne_of_gt hq2
  cases Rat.mul_eq_zero.mp e3 with
  | inl hA' => exact hA hA'
  | inr hq2' => exact hq2ne hq2'

#check @f4_rigidity_scalar
