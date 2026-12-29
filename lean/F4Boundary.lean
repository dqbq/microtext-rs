/-- F4 boundary cases (lean-05).

    The scalar rigidity theorem needs both hypotheses:
    the second offset active (`q2 > 0`) and the target
    essentially dependent (`A ≠ 0`). Dropping either one
    admits a construction, so "active" in the general
    statement must mean `q_d > 0` AND essentially dependent.
    Core Lean only (no Mathlib); rationals for reals. -/

/-- Boundary 1: `q2 = 0` (second offset inactive).
    No rigidity: the shared map `b = A` serves both prefixes. -/
theorem f4_boundary_inactive (A q1 : Rat) (hq1 : 0 < q1) :
    ∃ b : Rat, b * (q1 / q1) = A ∧ b * (q1 / (q1 + 0)) = A := by
  refine ⟨A, ?_, ?_⟩ <;> grind [Rat.ne_of_gt hq1]

/-- Boundary 2: `A = 0` (not essentially dependent).
    No rigidity: the zero map serves both prefixes. -/
theorem f4_boundary_zero_target (q1 q2 : Rat) :
    ∃ b : Rat, b * (q1 / q1) = 0 ∧ b * (q1 / (q1 + q2)) = 0 := by
  exact ⟨0, by grind, by grind⟩

/-- Boundary 3 (packaged): if one shared map serves both
    prefixes with `q1 > 0`, then necessarily `q2 = 0` or
    `A = 0`. Contrapositive is scalar rigidity: active
    second offset plus nonzero target is impossible. -/
theorem f4_boundary_or_zero (b A q1 q2 : Rat) (hq1 : 0 < q1)
    (h1 : b * (q1 / q1) = A)
    (h2 : b * (q1 / (q1 + q2)) = A) :
    q2 = 0 ∨ A = 0 := by
  have hq1ne : q1 ≠ 0 := Rat.ne_of_gt hq1
  have e1 : b * q1 = A * q1 := by
    have h := congrArg (fun x => x * q1) h1
    rw [Rat.mul_assoc, Rat.div_mul_cancel hq1ne] at h
    exact h
  by_cases hsum : q1 + q2 = 0
  · -- Denominator vanishes: second equation forces A = 0.
    right
    rw [hsum] at h2
    grind
  · have e2 : b * q1 = A * (q1 + q2) := by
      have h := congrArg (fun x => x * (q1 + q2)) h2
      rw [Rat.mul_assoc, Rat.div_mul_cancel hsum] at h
      exact h
    have e3 : A * q2 = 0 := by
      have h : A * q1 = A * (q1 + q2) := e1.symm.trans e2
      rw [Rat.mul_add] at h
      grind
    cases Rat.mul_eq_zero.mp e3 with
    | inl hA => exact Or.inr hA
    | inr hq2 => exact Or.inl hq2

#check @f4_boundary_inactive
#check @f4_boundary_zero_target
#check @f4_boundary_or_zero
