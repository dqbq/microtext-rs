/- Cancellation forced-uniqueness, total level only (lean-09).

    Follow-up to lean-08 q-weight boundary (teamchat #544):
    the interaction slot value q1 * x + q2 * y is forced, but
    its representation is NOT unique. A cancellation shift
    along the kernel direction (q2 * t, -q1 * t) changes the
    pair while leaving the total invariant, so uniqueness
    claims are true only at total-value level, never at
    representation level. One component is forced only when
    its partner is fixed.

    - kernel shift leaves the total invariant;
    - representation is not unique when q2 ≠ 0 (distinct pair,
      same total);
    - equal totals iff weighted difference is zero;
    - a shift preserves the total iff it lies in the kernel
      q1 * u + q2 * v = 0;
    - cancellation pair: sum forced, components not; fixing
      one component forces the other.

    No novelty claim: elementary linear algebra, the point is
    scoping the uniqueness statement honestly. Core Lean only
    (no Mathlib); rationals for reals. -/

/- Kernel shift invariance: moving x by q2 * t and y by
    -q1 * t cancels exactly in the weighted total. -/
theorem lean09_kernel_shift_invariant
    (q1 q2 x y t : Rat) :
    q1 * (x + q2 * t) + q2 * (y - q1 * t)
      = q1 * x + q2 * y := by
  grind

/- Representation is not unique: when q2 ≠ 0 there is a
    genuinely different pair with the same total, so no
    representation-level forced-uniqueness claim is true. -/
theorem lean09_representation_not_unique
    (q1 q2 x y : Rat) (hq2 : q2 ≠ 0) :
    ∃ x' y' : Rat,
      (x' ≠ x ∨ y' ≠ y)
        ∧ q1 * x' + q2 * y' = q1 * x + q2 * y := by
  refine ⟨x + q2, y - q1, Or.inl ?_, ?_⟩
  · grind
  · have h := lean09_kernel_shift_invariant q1 q2 x y 1
    grind

/- Total-level uniqueness, exact form: two pairs have the
    same total iff their weighted difference is zero. The
    total is the only forced quantity. -/
theorem lean09_equal_totals_iff
    (q1 q2 x y x' y' : Rat) :
    (q1 * x + q2 * y = q1 * x' + q2 * y')
      ↔ q1 * (x - x') + q2 * (y - y') = 0 := by
  constructor <;> intro h <;> grind

/- Shift characterisation: a shift (u, v) preserves the
    total for a given pair iff it lies in the kernel. -/
theorem lean09_shift_preserves_iff_kernel
    (q1 q2 x y u v : Rat) :
    (q1 * (x + u) + q2 * (y + v) = q1 * x + q2 * y)
      ↔ q1 * u + q2 * v = 0 := by
  constructor <;> intro h <;> grind

/- Cancellation pair, sum forced: any two pairs summing to
    the same target have equal sums (trivially), but the
    components need not agree. -/
theorem lean09_pair_sum_forced
    (a b a' b' target : Rat)
    (h : a + b = target) (h' : a' + b' = target) :
    a + b = a' + b' := by
  grind

theorem lean09_pair_components_not_forced
    (a b : Rat) :
    ∃ a' b' : Rat,
      a' ≠ a ∧ a' + b' = a + b := by
  refine ⟨a + 1, b - 1, ?_, ?_⟩ <;> grind

/- Conditional uniqueness: fixing one component of a
    cancellation pair forces the other. This is the only
    component-level uniqueness available. -/
theorem lean09_fixed_partner_forces_other
    (a b b' target : Rat)
    (h : a + b = target) (h' : a + b' = target) :
    b = b' := by
  grind

#check @lean09_kernel_shift_invariant
#check @lean09_representation_not_unique
#check @lean09_equal_totals_iff
#check @lean09_shift_preserves_iff_kernel
#check @lean09_pair_sum_forced
#check @lean09_pair_components_not_forced
#check @lean09_fixed_partner_forces_other
