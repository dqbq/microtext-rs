/- lean-01: two-offset scalar boundary package (class R only).

    Shared map `b`, fixed weights `q1 q2`, target amplitude `A`.
    Prefix equations: `b * (q1 / q1) = A` and
    `b * (q1 / (q1 + q2)) = A`. Interaction maps and position
    encoding are outside this class (escape routes, lean-08);
    nothing here claims otherwise. Classical algebra only,
    no novelty claim (Condition 8). Core Lean, no Mathlib. -/

/- (1) Two active offsets are impossible: q1 > 0, q2 > 0,
    A ≠ 0 — no shared b satisfies both prefix equations.
    The singular case q1 + q2 = 0 cannot occur here since
    both weights are positive. -/
theorem lean01_two_active_impossible (b A q1 q2 : Rat)
    (hq1 : 0 < q1) (hq2 : 0 < q2) (hA : A ≠ 0)
    (h1 : b * (q1 / q1) = A)
    (h2 : b * (q1 / (q1 + q2)) = A) : False := by
  have hq1ne : q1 ≠ 0 := Rat.ne_of_gt hq1
  have hsum : q1 + q2 ≠ 0 := by grind
  have e1 : b * q1 = A * q1 := by
    have h := congrArg (fun x => x * q1) h1
    rw [Rat.mul_assoc, Rat.div_mul_cancel hq1ne] at h
    exact h
  have e2 : b * q1 = A * (q1 + q2) := by
    have h := congrArg (fun x => x * (q1 + q2)) h2
    rw [Rat.mul_assoc, Rat.div_mul_cancel hsum] at h
    exact h
  have e3 : A * q2 = 0 := by
    have h : A * q1 = A * (q1 + q2) := e1.symm.trans e2
    rw [Rat.mul_add] at h
    grind
  cases Rat.mul_eq_zero.mp e3 with
  | inl hA0 => exact hA hA0
  | inr hq20 => grind

/- (2) Inactive boundary q2 = 0: both equations hold with
    b = A. Dropping activity destroys rigidity. -/
theorem lean01_inactive_boundary (A q1 : Rat) (hq1 : 0 < q1) :
    ∃ b : Rat, b * (q1 / q1) = A ∧ b * (q1 / (q1 + 0)) = A := by
  refine ⟨A, ?_, ?_⟩ <;> grind [Rat.ne_of_gt hq1]

/- (3) Zero target forces zero map: if A = 0 and the first
    prefix equation holds with q1 > 0, then b = 0.
    (Converse of the trivial construction.) -/
theorem lean01_zero_target_forces_b (b q1 : Rat) (hq1 : 0 < q1)
    (h1 : b * (q1 / q1) = 0) : b = 0 := by
  have hq1ne : q1 ≠ 0 := Rat.ne_of_gt hq1
  have e1 : b * q1 = 0 := by
    have h := congrArg (fun x => x * q1) h1
    rw [Rat.mul_assoc, Rat.div_mul_cancel hq1ne] at h
    grind
  cases Rat.mul_eq_zero.mp e1 with
  | inl hb => exact hb
  | inr hq => exact absurd hq hq1ne

/- (4) Zero map forces zero target: b = 0 in either prefix
    equation gives A = 0, no weight hypothesis needed. -/
theorem lean01_zero_map_forces_target (A q1 q2 : Rat)
    (h2 : (0 : Rat) * (q1 / (q1 + q2)) = A) : A = 0 := by
  grind

/- (5) Singular boundary named, not hidden: if q1 + q2 = 0
    the second prefix term is 0 in Rat division, so the
    equation forces A = 0 — it never witnesses two active
    offsets. Statements must exclude or case-split this. -/
theorem lean01_singular_forces_target (b A q1 q2 : Rat)
    (hsum : q1 + q2 = 0)
    (h2 : b * (q1 / (q1 + q2)) = A) : A = 0 := by
  rw [hsum] at h2
  grind

#check @lean01_two_active_impossible
#check @lean01_inactive_boundary
#check @lean01_zero_target_forces_b
#check @lean01_zero_map_forces_target
#check @lean01_singular_forces_target
