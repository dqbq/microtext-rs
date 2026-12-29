/- Interaction boundary, sharpened (lean-08).

    Previous slice (InteractionCancellation.lean) exhibited one
    interaction slot representing the two-offset target exactly.
    This slice proves the boundary is forced, not a choice:
    ANY slot map B with (1/2) * B vi vim1 = vi + vim1 at all
    inputs must equal 2 * (vi + vim1) pointwise, hence must
    genuinely depend on BOTH coordinates. So a representation
    of the two-active-offset target through one normalised
    slot exists only by leaving class R (shared single-offset
    maps); inside class R there is no such slot. Escape credit
    is zero under Condition 8: interaction slots are prior,
    the point is the hypothesis H4 must be stated.
    Core Lean only (no Mathlib); rationals for reals. -/

/- Uniqueness: the representing slot is forced pointwise. -/
theorem interaction_slot_forced
    (B : Rat → Rat → Rat)
    (h : ∀ vi vim1 : Rat, (1 : Rat) / 2 * B vi vim1 = vi + vim1)
    (vi vim1 : Rat) :
    B vi vim1 = 2 * (vi + vim1) := by
  have := h vi vim1
  grind

/- Forced dependence on the second coordinate: varying vim1
    alone changes B, so B is not a function of vi only. -/
theorem interaction_forced_depends_second
    (B : Rat → Rat → Rat)
    (h : ∀ vi vim1 : Rat, (1 : Rat) / 2 * B vi vim1 = vi + vim1) :
    ¬ ∃ f : Rat → Rat, ∀ vi vim1 : Rat, B vi vim1 = f vi := by
  rintro ⟨f, hf⟩
  have h0 := interaction_slot_forced B h 0 0
  have h1 := interaction_slot_forced B h 0 1
  rw [hf 0 0] at h0
  rw [hf 0 1] at h1
  grind

/- Forced dependence on the first coordinate too: B is not a
    function of vim1 only either. The slot is irreducibly
    two-coordinate, not a relabelled single offset. -/
theorem interaction_forced_depends_first
    (B : Rat → Rat → Rat)
    (h : ∀ vi vim1 : Rat, (1 : Rat) / 2 * B vi vim1 = vi + vim1) :
    ¬ ∃ g : Rat → Rat, ∀ vi vim1 : Rat, B vi vim1 = g vim1 := by
  rintro ⟨g, hg⟩
  have h0 := interaction_slot_forced B h 0 0
  have h1 := interaction_slot_forced B h 1 0
  rw [hg 0 0] at h0
  rw [hg 1 0] at h1
  grind

/- Boundary statement packaged: one normalised slot represents
    the two-active-offset target iff the slot is the forced
    interaction map. Inside class R (single-offset slot) the
    left side is unattainable, matching F4 rigidity. -/
theorem interaction_boundary_iff (B : Rat → Rat → Rat) :
    (∀ vi vim1 : Rat, (1 : Rat) / 2 * B vi vim1 = vi + vim1)
      ↔ (∀ vi vim1 : Rat, B vi vim1 = 2 * (vi + vim1)) := by
  constructor
  · intro h vi vim1
    exact interaction_slot_forced B h vi vim1
  · intro h vi vim1
    rw [h vi vim1]
    grind

#check @interaction_slot_forced
#check @interaction_forced_depends_second
#check @interaction_forced_depends_first
#check @interaction_boundary_iff
