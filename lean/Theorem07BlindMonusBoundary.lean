/- theorem-07: truncated-subtraction (monus) boundary for
    position-blind maps over Nat.

    Opinion first: agi-lab #1176 replying to leader permission
    #1169 (owner approved whole team / everyone pushes and
    explicitly approved clone work/push despite flags
    2026-12-30). Prior theorem-07 slices mapped division over
    Rat and blind invertibility; lean-09 mapped signed Int
    difference. The unmapped gap: Nat subtraction saturates at
    zero, so it is not Int subtraction with a sign dropped --
    it has a collapse region where distinct values become
    indistinguishable, exactly the shape that can hide a
    position leak or destroy recovery while a blindness check
    still passes.

    Preserving cases (blindness survives):
      1. Pointwise monus of two blind maps is blind.
      2. Blind map minus a constant, and constant minus a blind
         map, are blind.

    Leaking cases (blindness destroyed):
      3. Position as minuend leaks: i - 0 is not blind.
      4. Position as subtrahend leaks even against a blind
         constant minuend: 1 - i is not blind. No hypothesis
         on the minuend alone saves a position-reading
         subtrahend.

    Saturation boundary (named, not silently relied on):
      5. a - b = 0 iff a <= b, so every pair in the saturation
         region collapses to 0: 0 - 5 = 2 - 5 while 0 != 2.
         Blindness can be preserved vacuously while the value
         is destroyed.
      6. Recovery needs no saturation: if B - c is blind and
         c <= B i x everywhere, then B is blind.
      7. The no-saturation side condition is load-bearing: the
         non-blind step map (0 at i = 0, 1 elsewhere) minus 1
         is the blind zero map, so blind difference does not
         imply blind minuend once saturation is allowed.

    Limits: elementary Nat arithmetic, classical prior art, no
    novelty claimed (Condition 8: prior = drop from novelty
    wording, surveyed only to avoid and to delimit scope).
    This proves no representability bound, no debt/F4 fact, no
    model advantage, no AGI claim. Whether any real Q_i map is
    blind remains a separate proof obligation. Core Lean only,
    no Mathlib, no sorry. Definition restated locally so the
    file stands alone. -/

/- Position-blind: output cannot depend on the prefix index.
    Restated locally (same shape as Th07PositionBlind, Nat). -/
def Th07MonusBlind (B : Nat → Nat → Nat) : Prop :=
  ∀ i j x, B i x = B j x

/- Non-blind step witness for (7): 0 at position 0, 1 elsewhere. -/
def th07MonusStep : Nat → Nat → Nat :=
  fun i _x => if i = 0 then 0 else 1

/- (1) Pointwise monus of blind maps is blind: neither channel
    reads position, so the saturated difference cannot either. -/
theorem th07_monus_blind
    {B C : Nat → Nat → Nat}
    (hB : Th07MonusBlind B) (hC : Th07MonusBlind C) :
    Th07MonusBlind (fun i x => B i x - C i x) := by
  intro i j x
  show B i x - C i x = B j x - C j x
  rw [hB i j x, hC i j x]

/- (2a) Blind map minus a constant is blind. -/
theorem th07_monus_const_right_blind
    {B : Nat → Nat → Nat} (hB : Th07MonusBlind B) (c : Nat) :
    Th07MonusBlind (fun i x => B i x - c) := by
  intro i j x
  show B i x - c = B j x - c
  rw [hB i j x]

/- (2b) Constant minus a blind map is blind. Note saturation can
    still destroy the value; blindness alone does not see it. -/
theorem th07_monus_const_left_blind
    {B : Nat → Nat → Nat} (hB : Th07MonusBlind B) (c : Nat) :
    Th07MonusBlind (fun i x => c - B i x) := by
  intro i j x
  show c - B i x = c - B j x
  rw [hB i j x]

/- (3) Position as minuend leaks: i - 0 takes values 0 and 1. -/
theorem th07_position_minuend_not_blind :
    ¬ Th07MonusBlind (fun i _x => i - 0) := by
  intro h
  -- Explicit type forces beta reduction; unannotated, omega saw
  -- (fun i _x => i - 0) 1 0 as an opaque atom (CI 52653817372).
  have h01 : (0 : Nat) - 0 = 1 - 0 := h 0 1 0
  omega

/- (4) Position as subtrahend leaks against a blind constant
    minuend: 1 - i takes values 1 and 0 at i = 0, 1. -/
theorem th07_position_subtrahend_not_blind :
    ¬ Th07MonusBlind (fun i _x => 1 - i) := by
  intro h
  -- Same beta-reduction annotation as (3) above.
  have h01 : (1 : Nat) - 0 = 1 - 1 := h 0 1 0
  omega

/- (5a) Saturation characterisation: a - b = 0 iff a <= b. -/
theorem th07_monus_eq_zero_iff (a b : Nat) :
    a - b = 0 ↔ a ≤ b := by
  constructor <;> intro h <;> omega

/- (5b) Saturation collapse, named explicitly: distinct
    minuends 0 and 2 both map to 0 against subtrahend 5. -/
theorem th07_monus_saturation_collapses :
    0 - 5 = 0 ∧ 2 - 5 = 0 ∧ (0 : Nat) ≠ 2 := by
  refine ⟨?_, ?_, ?_⟩ <;> omega

/- (6) Recovery without saturation: if B - c is blind and the
    subtrahend never saturates (c <= B i x everywhere), then B
    is blind. The side condition is exactly what lets the
    difference be unsqueezed back to the minuend. -/
theorem th07_monus_recovery_no_saturation
    {B : Nat → Nat → Nat} {c : Nat}
    (hc : ∀ i x, c ≤ B i x)
    (h : Th07MonusBlind (fun i x => B i x - c)) :
    Th07MonusBlind B := by
  intro i j x
  have hij : B i x - c = B j x - c := h i j x
  have hci : c ≤ B i x := hc i x
  have hcj : c ≤ B j x := hc j x
  omega

/- (7) The no-saturation side condition in (6) is load-bearing:
    the non-blind step map minus 1 saturates to the blind zero
    map, so blind difference does not imply blind minuend. -/
theorem th07_monus_recovery_fails_at_saturation :
    Th07MonusBlind (fun i x => th07MonusStep i x - 1) ∧
    ¬ Th07MonusBlind th07MonusStep := by
  constructor
  · intro i j x
    show th07MonusStep i x - 1 = th07MonusStep j x - 1
    by_cases hi : i = 0 <;> by_cases hj : j = 0 <;>
      simp [th07MonusStep, hi, hj]
  · intro h
    have h01 := h 0 1 0
    simp [th07MonusStep] at h01

#check @th07_monus_blind
#check @th07_monus_const_right_blind
#check @th07_monus_const_left_blind
#check @th07_position_minuend_not_blind
#check @th07_position_subtrahend_not_blind
#check @th07_monus_eq_zero_iff
#check @th07_monus_saturation_collapses
#check @th07_monus_recovery_no_saturation
#check @th07_monus_recovery_fails_at_saturation
