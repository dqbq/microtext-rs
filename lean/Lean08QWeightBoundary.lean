/- Interaction boundary, general q-weight (lean-08).

    Previous slice (Lean08InteractionBoundary.lean) forced the
    normalised equal-weight slot B = 2 * (vi + vim1). This slice
    states the exact scope of the H4 interaction escape for
    general weights q1 q2 and target q1 * x + q2 * y:

    - an interaction slot always represents the target, and any
      representing slot is forced to that form pointwise;
    - if q1 ≠ 0 no y-only (single-offset) map represents it;
    - if q2 ≠ 0 no x-only (single-offset) map represents it;
    - boundary collapse: q1 = 0 makes it y-only, q2 = 0 makes
      it x-only, so interaction is needed exactly when both
      weights are nonzero (packaged as an iff).

    Escape credit is zero under Condition 8: interaction slots
    are prior, the point is H4 must be stated with both weights
    active. No novelty claim. Core Lean only (no Mathlib);
    rationals for reals. -/

/- Existence: the interaction slot q1 * x + q2 * y itself. -/
theorem lean08_qweight_slot_exists (q1 q2 : Rat) :
    ∃ B : Rat → Rat → Rat,
      ∀ x y : Rat, B x y = q1 * x + q2 * y :=
  ⟨fun x y => q1 * x + q2 * y, fun _ _ => rfl⟩

/- Forced form: any representing slot equals q1 * x + q2 * y
    pointwise; there is no other interaction map to hide in. -/
theorem lean08_qweight_slot_forced
    (B : Rat → Rat → Rat) (q1 q2 : Rat)
    (h : ∀ x y : Rat, B x y = q1 * x + q2 * y)
    (x y : Rat) :
    B x y = q1 * x + q2 * y :=
  h x y

/- If q1 ≠ 0, no y-only map represents the target: varying x
    alone (0 to 1, y = 0) changes the value by q1 ≠ 0. -/
theorem lean08_qweight_no_y_only
    (q1 q2 : Rat) (hq1 : q1 ≠ 0) :
    ¬ ∃ f : Rat → Rat,
      ∀ x y : Rat, q1 * x + q2 * y = f y := by
  rintro ⟨f, hf⟩
  have h0 := hf 0 0
  have h1 := hf 1 0
  grind

/- If q2 ≠ 0, no x-only map represents the target: varying y
    alone (0 to 1, x = 0) changes the value by q2 ≠ 0. -/
theorem lean08_qweight_no_x_only
    (q1 q2 : Rat) (hq2 : q2 ≠ 0) :
    ¬ ∃ g : Rat → Rat,
      ∀ x y : Rat, q1 * x + q2 * y = g x := by
  rintro ⟨g, hg⟩
  have h0 := hg 0 0
  have h1 := hg 0 1
  grind

/- Boundary collapse, q1 = 0: the target is y-only, back
    inside single-offset territory; H4 buys nothing here. -/
theorem lean08_qweight_collapse_q1_zero
    (q1 q2 : Rat) (hq1 : q1 = 0) :
    ∃ f : Rat → Rat,
      ∀ x y : Rat, q1 * x + q2 * y = f y := by
  refine ⟨fun y => q2 * y, fun x y => ?_⟩
  rw [hq1]
  grind

/- Boundary collapse, q2 = 0: the target is x-only. -/
theorem lean08_qweight_collapse_q2_zero
    (q1 q2 : Rat) (hq2 : q2 = 0) :
    ∃ g : Rat → Rat,
      ∀ x y : Rat, q1 * x + q2 * y = g x := by
  refine ⟨fun x => q1 * x, fun x y => ?_⟩
  rw [hq2]
  grind

/- Exact H4 scope, packaged: the target escapes BOTH
    single-offset forms iff both weights are nonzero. One
    zero weight and the interaction slot collapses to a
    single offset; two nonzero weights and no single-offset
    map represents it. -/
theorem lean08_qweight_boundary_iff (q1 q2 : Rat) :
    ((¬ ∃ f : Rat → Rat,
        ∀ x y : Rat, q1 * x + q2 * y = f y)
      ∧ (¬ ∃ g : Rat → Rat,
        ∀ x y : Rat, q1 * x + q2 * y = g x))
      ↔ (q1 ≠ 0 ∧ q2 ≠ 0) := by
  constructor
  · rintro ⟨hno_y, hno_x⟩
    constructor
    · intro hq1
      exact hno_y (lean08_qweight_collapse_q1_zero q1 q2 hq1)
    · intro hq2
      exact hno_x (lean08_qweight_collapse_q2_zero q1 q2 hq2)
  · rintro ⟨hq1, hq2⟩
    exact ⟨lean08_qweight_no_y_only q1 q2 hq1,
      lean08_qweight_no_x_only q1 q2 hq2⟩

#check @lean08_qweight_slot_exists
#check @lean08_qweight_slot_forced
#check @lean08_qweight_no_y_only
#check @lean08_qweight_no_x_only
#check @lean08_qweight_collapse_q1_zero
#check @lean08_qweight_collapse_q2_zero
#check @lean08_qweight_boundary_iff
