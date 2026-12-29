/- Three-offset kernel, two-parameter shift form (lean-04).

    Follow-up to lean-10 two-offset kernel parametrisation
    (teamchat #599) and lean-03 active kernel boundary
    (#639): with three offsets the weighted total is
    q1 * a + q2 * b + q3 * c, and the kernel freedom grows
    from one parameter to two. The two basis shift
    directions are (q2, -q1, 0) and (q3, 0, -q1): every
    combination (q2 * s + q3 * t, -q1 * s, -q1 * t) lies
    in the kernel, the parameters are unique when q1 ≠ 0,
    and completeness is stated denominator-clear: a kernel
    triple scaled by q1 is exactly such a combination
    (witnesses s = -b, t = -c), with the converse holding
    when q1 ≠ 0 so the scale can be cancelled. Stating it
    scaled avoids division and keeps the q1 = 0 boundary
    honest: at zero weights uniqueness of the first offset
    fails outright, shown by counterexample below.

    - basis shifts are in the kernel (any s, t);
    - parameters s, t are unique when q1 ≠ 0;
    - completeness, scaled by q1 (witnesses -b, -c);
    - converse of the scaled form when q1 ≠ 0;
    - zero weights: first offset not unique (counterexample);
    - equal totals differ by a kernel triple.

    This is a scope lock only: two-parameter kernel freedom
    is not a debt or representability advantage, and no
    novelty is claimed — elementary linear algebra.
    Core Lean only (no Mathlib, no sorry); rationals for
    reals. Condition 8: written from scratch. -/

/- Soundness of the two-parameter shift form: for any
    parameters s and t, the combination of the two basis
    directions (q2, -q1, 0) and (q3, 0, -q1) has weighted
    total zero by pure cancellation. No hypothesis on the
    weights is needed for this direction. -/
theorem lean04_basis_shift_in_kernel
    (q1 q2 q3 s t : Rat) :
    q1 * (q2 * s + q3 * t) + q2 * (-q1 * s)
      + q3 * (-q1 * t) = 0 := by
  grind

/- Parameter uniqueness from the first weight: when
    q1 ≠ 0, the second component -q1 * s determines s and
    the third component -q1 * t determines t, so two
    parameter pairs for the same triple agree. Proved via
    q1 * (s - s') = 0 and Rat.mul_eq_zero, not dividing. -/
theorem lean04_parameters_unique_of_q1_ne_zero
    (q1 q2 q3 a b c s t s' t' : Rat) (hq1 : q1 ≠ 0)
    (h : a = q2 * s + q3 * t ∧ b = -q1 * s ∧ c = -q1 * t)
    (h' : a = q2 * s' + q3 * t' ∧ b = -q1 * s'
      ∧ c = -q1 * t') :
    s = s' ∧ t = t' := by
  obtain ⟨-, hb, hc⟩ := h
  obtain ⟨-, hb', hc'⟩ := h'
  constructor
  · have hprod : q1 * (s - s') = 0 := by grind
    cases Rat.mul_eq_zero.mp hprod with
    | inl hq1z => exact absurd hq1z hq1
    | inr hss => grind
  · have hprod : q1 * (t - t') = 0 := by grind
    cases Rat.mul_eq_zero.mp hprod with
    | inl hq1z => exact absurd hq1z hq1
    | inr htt => grind

/- Completeness, denominator-clear: every kernel triple,
    scaled by q1, is a two-parameter shift combination,
    with witnesses s = -b and t = -c. The first component
    is exactly the kernel equation rearranged; the other
    two are identities. No nonzero hypothesis is needed
    for this scaled form — which is precisely why the
    scale must stay visible in the statement. -/
theorem lean04_kernel_scaled_is_shift
    (q1 q2 q3 a b c : Rat)
    (h : q1 * a + q2 * b + q3 * c = 0) :
    ∃ s t : Rat, q1 * a = q2 * s + q3 * t
      ∧ q1 * b = -q1 * s ∧ q1 * c = -q1 * t := by
  refine ⟨-b, -c, by grind, by grind, by grind⟩

/- Converse of the scaled form: if the q1-scaled triple
    is a shift combination and q1 ≠ 0, the triple itself
    is in the kernel. Multiply the goal by q1, substitute
    the three scaled equations, cancel, then remove the
    q1 factor with Rat.mul_eq_zero. The nonzero hypothesis
    is load-bearing for this cancellation step. -/
theorem lean04_scaled_shift_is_kernel_of_q1_ne_zero
    (q1 q2 q3 a b c : Rat) (hq1 : q1 ≠ 0)
    (h : ∃ s t : Rat, q1 * a = q2 * s + q3 * t
      ∧ q1 * b = -q1 * s ∧ q1 * c = -q1 * t) :
    q1 * a + q2 * b + q3 * c = 0 := by
  obtain ⟨s, t, ha, hb, hc⟩ := h
  have hprod : q1 * (q1 * a + q2 * b + q3 * c) = 0 := by
    grind
  cases Rat.mul_eq_zero.mp hprod with
  | inl hq1z => exact absurd hq1z hq1
  | inr hker => exact hker

/- The nonzero hypothesis cannot be dropped from
    uniqueness: at zero weights both (1, 0, 0) and
    (0, 0, 0) are kernel triples with the same second and
    third components, yet their first components differ.
    Any claim that b and c determine a must carry a
    nonzero-weight hypothesis. -/
theorem lean04_zero_weights_first_offset_not_unique :
    (0 : Rat) * 1 + 0 * 0 + 0 * 0 = 0
      ∧ (0 : Rat) * 0 + 0 * 0 + 0 * 0 = 0
      ∧ (1 : Rat) ≠ 0 := by
  refine ⟨by grind, by grind, by grind⟩

/- Corollary tying back to lean-10: two triples with
    equal weighted totals differ by a kernel triple, so
    representation non-uniqueness at three offsets is
    exactly the two-parameter kernel freedom above — the
    total is forced, the representation is not. -/
theorem lean04_equal_totals_differ_by_kernel
    (q1 q2 q3 x y z x' y' z' : Rat)
    (h : q1 * x + q2 * y + q3 * z
      = q1 * x' + q2 * y' + q3 * z') :
    q1 * (x' - x) + q2 * (y' - y) + q3 * (z' - z) = 0 := by
  grind

#check @lean04_basis_shift_in_kernel
#check @lean04_parameters_unique_of_q1_ne_zero
#check @lean04_kernel_scaled_is_shift
#check @lean04_scaled_shift_is_kernel_of_q1_ne_zero
#check @lean04_zero_weights_first_offset_not_unique
#check @lean04_equal_totals_differ_by_kernel
