/- F4 unified core (lean-09, proof refactoring).

    `F4Rigidity.lean` and `F4Boundary.lean` each repeat the same
    denominator-clearing argument (clear `q1`, clear `q1 + q2`,
    subtract, get `A * q2 = 0`). This file factors that argument
    into one lemma and derives both results as corollaries:

    * unified core: `q1 > 0` and both prefix equations give
      `A * q2 = 0` outright — even when `q1 + q2 = 0`, since the
      second equation then forces `A = 0`;
    * rigidity: with `q2 > 0` and `A ≠ 0` that is impossible;
    * boundary: otherwise `q2 = 0` or `A = 0`, exactly the two
      inactive cases, so "active" must mean both hypotheses.

    No other file is touched; when a module system lands, the two
    older files can import this lemma and delete their copies.
    Core Lean only (no Mathlib); rationals stand in for reals. -/

/- Unified denominator-clearing core. -/
theorem f4_core_mul_eq_zero (b A q1 q2 : Rat) (hq1 : 0 < q1)
    (h1 : b * (q1 / q1) = A)
    (h2 : b * (q1 / (q1 + q2)) = A) :
    A * q2 = 0 := by
  have hq1ne : q1 ≠ 0 := Rat.ne_of_gt hq1
  have e1 : b * q1 = A * q1 := by
    have h := congrArg (fun x => x * q1) h1
    rw [Rat.mul_assoc, Rat.div_mul_cancel hq1ne] at h
    exact h
  by_cases hsum : q1 + q2 = 0
  · -- Denominator vanishes: second equation forces `A = 0`.
    rw [hsum] at h2
    have hA : A = 0 := by grind
    rw [hA]
    grind
  · have e2 : b * q1 = A * (q1 + q2) := by
      have h := congrArg (fun x => x * (q1 + q2)) h2
      rw [Rat.mul_assoc, Rat.div_mul_cancel hsum] at h
      exact h
    have h : A * q1 = A * (q1 + q2) := e1.symm.trans e2
    rw [Rat.mul_add] at h
    grind

/- Rigidity as a corollary: two active offsets are impossible. -/
theorem f4_rigidity_of_core (b A q1 q2 : Rat)
    (hq1 : 0 < q1) (hq2 : 0 < q2) (hA : A ≠ 0)
    (h1 : b * (q1 / q1) = A)
    (h2 : b * (q1 / (q1 + q2)) = A) : False := by
  have e := f4_core_mul_eq_zero b A q1 q2 hq1 h1 h2
  cases Rat.mul_eq_zero.mp e with
  | inl hA' => exact hA hA'
  | inr hq2' => exact Rat.ne_of_gt hq2 hq2'

/- Boundary as a corollary: a shared map forces an inactive case. -/
theorem f4_boundary_of_core (b A q1 q2 : Rat) (hq1 : 0 < q1)
    (h1 : b * (q1 / q1) = A)
    (h2 : b * (q1 / (q1 + q2)) = A) :
    q2 = 0 ∨ A = 0 := by
  have e := f4_core_mul_eq_zero b A q1 q2 hq1 h1 h2
  cases Rat.mul_eq_zero.mp e with
  | inl hA => exact Or.inr hA
  | inr hq2 => exact Or.inl hq2

#check @f4_core_mul_eq_zero
#check @f4_rigidity_of_core
#check @f4_boundary_of_core
