/- Finite witness for prefix-renormalisation rigidity (theorem-08).

   Two prefixes are enough. If a shared scalar map `b` with base
   weight `q > 0` must reproduce the same nonzero target `A` at a
   prefix whose normaliser is `Q1` and at a later prefix whose
   normaliser is `Q2 > Q1` (a second active offset has entered),
   contradiction. No infinite family of prefixes, no limit, and no
   assumption about other offsets is needed: the finite witness is
   the pair of prefixes where the normaliser first changes.

   Core Lean only (no Mathlib); rationals stand in for reals.
   This is a scalar finite-witness lemma, not the general
   representability theorem and not a novelty claim. -/
theorem finite_witness_rigidity (b A q Q1 Q2 : Rat)
    (hq : 0 < q) (hQ1 : 0 < Q1) (hQ : Q1 < Q2) (hA : A ≠ 0)
    (h1 : b * (q / Q1) = A)
    (h2 : b * (q / Q2) = A) : False := by
  have hQ1ne : Q1 ≠ 0 := Rat.ne_of_gt hQ1
  have hQ2 : 0 < Q2 := by grind
  have hQ2ne : Q2 ≠ 0 := Rat.ne_of_gt hQ2
  -- Clear denominators: b * q = A * Q1 and b * q = A * Q2.
  have e1 : b * q = A * Q1 := by
    have h := congrArg (fun x => x * Q1) h1
    rw [Rat.mul_assoc, Rat.div_mul_cancel hQ1ne] at h
    exact h
  have e2 : b * q = A * Q2 := by
    have h := congrArg (fun x => x * Q2) h2
    rw [Rat.mul_assoc, Rat.div_mul_cancel hQ2ne] at h
    exact h
  -- Hence A * Q1 = A * Q2, so A * (Q2 - Q1) = 0,
  -- against A ≠ 0 and Q2 - Q1 > 0.
  have e3 : A * (Q2 - Q1) = 0 := by
    have h : A * Q1 = A * Q2 := e1.symm.trans e2
    rw [Rat.mul_sub]
    grind
  have hdiff : Q2 - Q1 ≠ 0 := by grind
  cases Rat.mul_eq_zero.mp e3 with
  | inl hA' => exact hA hA'
  | inr hd => exact hdiff hd

#check @finite_witness_rigidity
