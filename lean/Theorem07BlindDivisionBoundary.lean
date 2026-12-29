/- theorem-07: division boundary for position-blind maps.

    Opinion first: agi-lab #871 replying to theorem-06 #861 (leader
    permission brainGAS ~#865, owner explicitly approved clone
    work/push despite flags 2026-12-30). theorem-06 mapped the
    operation-closure boundary for sum/product/difference/
    composition/post-composition, marker addition, index
    multiplication, and cancellation. The gap my opinion named:
    division. Product preserving blindness does not settle division,
    because the denominator is a second channel position can leak
    through, and a zero denominator is singular. This file maps
    that boundary at statement level (distinct from theorem-04
    admission, theorem-05 scaling, theorem-06 sum/product/
    composition closure, lean-08 determining sets, lean-09
    determining-set structure):

    Preserving cases (blindness survives):
      1. Dividing a blind map by any constant c (even c = 0: the
         Rat convention x / 0 = 0 collapses every value to 0, which
         is blind but destroys the value -- see (5)).
      2. Pointwise quotient of two blind maps, and the reciprocal
         of a blind map: both channels are position-free, so the
         quotient is too. No nonzero hypothesis is needed for
         blindness itself; nonzero is needed for the quotient to
         carry information / be invertible -- see (6).

    Leaking case (blindness destroyed):
      3. A position-dependent denominator leaks even with a blind
         (constant) numerator: 1 / (i + 1) is not blind.
      4. Sharper: dividing a blind map by the marker-shifted
         denominator (i + 1) is not blind in general; the constant
         numerator 1 already witnesses it, so no hypothesis on the
         numerator alone can save a position-reading denominator.

    Singular boundary (named, not silently relied on):
      5. Zero denominator collapse: a / 0 = 0 for every a, so
         distinct numerators 1 and 2 become indistinguishable.
         Blindness is preserved vacuously while information is
         destroyed; a proof that only checks blindness would miss
         this loss.
      6. Recovery needs nonzero: if B / c is blind and c != 0 then
         B is blind. The c != 0 side condition is load-bearing:
         at c = 0, B / 0 is the blind zero map for the non-blind
         marker B too, so recovery fails without it.

    Limits: elementary algebra over Rat, classical prior art, no
    novelty claimed (Condition 8: prior = drop from novelty
    wording, surveyed only to avoid and to delimit scope).
    Statement-scope honesty: this proves no representability
    bound, no debt/F4 fact, no model advantage, no AGI claim.
    Whether any real Q_i map is blind, or admitted by a chosen
    domain, remains a separate proof obligation. Core Lean only,
    no Mathlib, no sorry. Definition restated locally so the file
    stands alone; drift risk vs theorem-04/theorem-06 files is
    noted, not hidden. -/

/- Position-blind: output cannot depend on the prefix index.
    Restated locally (same shape as Th06PositionBlind). -/
def Th07PositionBlind (B : Nat → Rat → Rat) : Prop :=
  ∀ i j x, B i x = B j x

/- Escape witness: the position-marker map reads the index. -/
def th07Marker : Nat → Rat → Rat :=
  fun i x => x + (i : Rat)

/- (1) Dividing a blind map by any constant is blind. Note c = 0
    is included: blindness survives, the value does not (see (5)). -/
theorem th07_div_const_blind
    {B : Nat → Rat → Rat} (hB : Th07PositionBlind B) (c : Rat) :
    Th07PositionBlind (fun i x => B i x / c) := by
  intro i j x
  show B i x / c = B j x / c
  rw [hB i j x]

/- (2a) Pointwise quotient of blind maps is blind: neither channel
    reads position, so the quotient cannot either. -/
theorem th07_div_blind
    {B C : Nat → Rat → Rat}
    (hB : Th07PositionBlind B) (hC : Th07PositionBlind C) :
    Th07PositionBlind (fun i x => B i x / C i x) := by
  intro i j x
  show B i x / C i x = B j x / C j x
  rw [hB i j x, hC i j x]

/- (2b) Reciprocal of a blind map is blind (quotient by the
    constant numerator 1, stated separately because 1 / B is the
    shape a normalisation step would take). -/
theorem th07_reciprocal_blind
    {B : Nat → Rat → Rat} (hB : Th07PositionBlind B) :
    Th07PositionBlind (fun i x => 1 / B i x) := by
  intro i j x
  show 1 / B i x = 1 / B j x
  rw [hB i j x]

/- (3) A position-dependent denominator leaks even with a constant
    numerator: 1 / (i + 1) takes values 1 and 1 / 2 at i = 0, 1. -/
theorem th07_position_denominator_not_blind :
    ¬ Th07PositionBlind (fun i _x => 1 / ((i : Rat) + 1)) := by
  intro h
  have h01 := h 0 1 0
  grind

/- (4) No numerator hypothesis saves a position-reading
    denominator in general: the blind constant numerator 1,
    divided by (i + 1), is already non-blind. Stated as an
    existence claim so a later proof cannot assume "blind
    numerator + any denominator" is safe. -/
theorem th07_blind_numerator_position_denominator_leaks :
    ∃ B : Nat → Rat → Rat,
      Th07PositionBlind B ∧
      ¬ Th07PositionBlind (fun i x => B i x / ((i : Rat) + 1)) := by
  refine ⟨fun _i _x => 1, ?_, ?_⟩
  · intro i j x
    rfl
  · intro h
    have h01 := h 0 1 0
    grind

/- (5) Zero-denominator collapse, named explicitly: every
    numerator maps to 0, so distinct values 1 and 2 become
    indistinguishable. Blindness checks alone would call this
    safe; the value is destroyed. -/
theorem th07_zero_denominator_collapses :
    (1 : Rat) / 0 = 0 ∧ (2 : Rat) / 0 = 0 ∧ (1 : Rat) ≠ 2 := by
  refine ⟨?_, ?_, ?_⟩ <;> grind

/- (6a) Recovery: if B / c is blind and c != 0, then B is blind.
    Clearing the denominator is exactly where c != 0 is used. -/
theorem th07_recovery_of_div_const
    {B : Nat → Rat → Rat} {c : Rat} (hc : c ≠ 0)
    (h : Th07PositionBlind (fun i x => B i x / c)) :
    Th07PositionBlind B := by
  intro i j x
  have hij := h i j x
  have e1 : B i x = (B i x / c) * c := by
    rw [Rat.div_mul_cancel hc]
  have e2 : B j x = (B j x / c) * c := by
    rw [Rat.div_mul_cancel hc]
  rw [e1, e2, hij]

/- (6b) The c != 0 side condition in (6a) is load-bearing: at
    c = 0 the quotient of the non-blind marker is the blind zero
    map, so blind quotient does not imply blind numerator. -/
theorem th07_recovery_fails_at_zero :
    Th07PositionBlind (fun i x => th07Marker i x / 0) ∧
    ¬ Th07PositionBlind th07Marker := by
  constructor
  · intro i j x
    show th07Marker i x / 0 = th07Marker j x / 0
    grind
  · intro h
    have h01 := h 0 1 0
    unfold th07Marker at h01
    grind

#check @th07_div_const_blind
#check @th07_div_blind
#check @th07_reciprocal_blind
#check @th07_position_denominator_not_blind
#check @th07_blind_numerator_position_denominator_leaks
#check @th07_zero_denominator_collapses
#check @th07_recovery_of_div_const
#check @th07_recovery_fails_at_zero
