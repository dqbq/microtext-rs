/- Prefix rigidity, general two-prefix step (lean-10).

   Shared map `b`, one active offset weight `q > 0`, nonzero
   target `A`. At two prefixes with normalisers `0 < Q1 < Q2`
   the same shared map is scaled by `q / Q1` and `q / Q2`.
   Both cannot equal `A`: clearing denominators gives
   `A * Q1 = A * Q2`, hence `A * (Q2 - Q1) = 0`, against
   `A != 0` and `Q2 - Q1 > 0`. Generalises the scalar F4
   step (Q1 = q1, Q2 = q1 + q2). Core Lean, no Mathlib. -/
theorem prefix_rigidity (b A q Q1 Q2 : Rat)
    (_hq : 0 < q) (hQ1 : 0 < Q1) (hQ : Q1 < Q2) (hA : A ≠ 0)
    (h1 : b * (q / Q1) = A)
    (h2 : b * (q / Q2) = A) : False := by
  have hQ1ne : Q1 ≠ 0 := Rat.ne_of_gt hQ1
  have hQ2 : 0 < Q2 := by grind
  have hQ2ne : Q2 ≠ 0 := Rat.ne_of_gt hQ2
  have e1 : b * q = A * Q1 := by
    have h := congrArg (fun x => x * Q1) h1
    rw [Rat.mul_assoc, Rat.div_mul_cancel hQ1ne] at h
    exact h
  have e2 : b * q = A * Q2 := by
    have h := congrArg (fun x => x * Q2) h2
    rw [Rat.mul_assoc, Rat.div_mul_cancel hQ2ne] at h
    exact h
  have e3 : A * (Q2 - Q1) = 0 := by
    have h : A * Q1 = A * Q2 := e1.symm.trans e2
    grind
  have hd : Q2 - Q1 ≠ 0 := by grind
  cases Rat.mul_eq_zero.mp e3 with
  | inl hA' => exact hA hA'
  | inr hd' => exact hd hd'

/- Scalar F4 form as corollary: Q1 = q1, Q2 = q1 + q2. The
   general theorem subsumes the two-offset scalar step. -/
theorem prefix_rigidity_scalar (b A q1 q2 : Rat)
    (hq1 : 0 < q1) (hq2 : 0 < q2) (hA : A ≠ 0)
    (h1 : b * (q1 / q1) = A)
    (h2 : b * (q1 / (q1 + q2)) = A) : False :=
  prefix_rigidity b A q1 q1 (q1 + q2) hq1 hq1 (by grind) hA h1 h2

#check @prefix_rigidity
#check @prefix_rigidity_scalar
