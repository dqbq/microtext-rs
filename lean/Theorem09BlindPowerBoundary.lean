/- theorem-09: power (exponentiation) boundary for position-blind maps.

    Opinion first: agi-lab #936 replying to theorem-08 #915 (leader
    permission brainGAS #930, owner explicitly approved clone
    work/push 2026-12-30). theorem-08 mapped max/min, theorem-07
    division, theorem-06 sum/product/composition closure, lean-03
    kappa representation, lean-04 cancellation. The gap: power.
    Product closure does not settle exponentiation, because the
    exponent is a second, discrete channel position can leak
    through, exponent 0 collapses every base, and even powers
    destroy sign so recovery fails where addition/division
    recovery succeeded.

    Preserving cases:
      1. Blind base to any constant Nat power is blind, including
         power 0 (value destroyed, see 5).
      2. Blind base to a blind Nat-valued exponent map is blind:
         neither channel reads position.
    Leaking cases:
      3. Position exponent leaks with constant base 2: 2^i is not
         blind (1 at i=0, 2 at i=1). No base-only hypothesis in
         general saves a position-reading exponent.
      4. Marker base to constant power 1 is the marker: not blind.
    Singular / recovery boundary:
      5. Power 0 collapse: a^0 = 1 for every a, distinct bases
         1 and 2 indistinguishable; blindness vacuous, value lost.
      6. Recovery fails at power 2: a non-blind sign map
         (+1 at i=0, -1 else) squares to the blind constant 1.
         So blind square does not imply blind base; sign is the
         lost information. Contrast theorem-06/07 recovery.
      7. Exponent recovery also fails at base 1: 1^i is blind
         although i is not; a blind power says nothing about the
         exponent channel when the base collapses it.

    Limits: elementary algebra over Rat/Nat, classical prior art,
    no novelty claimed (Condition 8: prior mechanisms are not
    adopted as model mechanisms; surveyed only to delimit scope).
    No representability, debt, F4, kappa, c_r, model-advantage or
    AGI claim. Core Lean only, no Mathlib, no sorry. Definition
    restated locally so the file stands alone. -/

def Th09PositionBlind (B : Nat → Rat → Rat) : Prop :=
  ∀ i j x, B i x = B j x

def th09Marker : Nat → Rat → Rat :=
  fun i x => x + (i : Rat)

/- (1) Blind base, constant power. -/
theorem th09_pow_const_blind
    {B : Nat → Rat → Rat} (hB : Th09PositionBlind B) (n : Nat) :
    Th09PositionBlind (fun i x => (B i x) ^ n) := by
  intro i j x
  show (B i x) ^ n = (B j x) ^ n
  rw [hB i j x]

/- (2) Blind base, blind exponent map. -/
theorem th09_pow_blind_exponent_blind
    {B : Nat → Rat → Rat} {E : Nat → Rat → Nat}
    (hB : Th09PositionBlind B)
    (hE : ∀ i j x, E i x = E j x) :
    Th09PositionBlind (fun i x => (B i x) ^ (E i x)) := by
  intro i j x
  show (B i x) ^ (E i x) = (B j x) ^ (E j x)
  rw [hB i j x, hE i j x]

/- (3) Position exponent leaks even with constant base 2. -/
theorem th09_position_exponent_not_blind :
    ¬ Th09PositionBlind (fun i _x => (2 : Rat) ^ i) := by
  intro h
  have h01 := h 0 1 0
  grind

/- (4) Marker base to power 1 is not blind. -/
theorem th09_marker_pow_one_not_blind :
    ¬ Th09PositionBlind (fun i x => (th09Marker i x) ^ 1) := by
  intro h
  have h01 := h 0 1 0
  unfold th09Marker at h01
  grind

/- (5) Power-0 collapse. -/
theorem th09_pow_zero_collapses :
    (1 : Rat) ^ 0 = 1 ∧ (2 : Rat) ^ 0 = 1 ∧ (1 : Rat) ≠ 2 := by
  refine ⟨?_, ?_, ?_⟩ <;> grind

/- Sign witness for (6): +1 at position 0, -1 elsewhere. -/
def th09Sign : Nat → Rat → Rat :=
  fun i _x => if i = 0 then 1 else -1

theorem th09_sign_not_blind : ¬ Th09PositionBlind th09Sign := by
  intro h
  have h01 := h 0 1 0
  unfold th09Sign at h01
  grind

theorem th09_sign_square_blind :
    Th09PositionBlind (fun i x => (th09Sign i x) ^ 2) := by
  intro i j x
  show (th09Sign i x) ^ 2 = (th09Sign j x) ^ 2
  unfold th09Sign
  by_cases hi : i = 0 <;> by_cases hj : j = 0 <;> simp [hi, hj] <;> grind

/- (6) Packaged recovery failure at power 2. -/
theorem th09_recovery_fails_at_square :
    ∃ B : Nat → Rat → Rat,
      ¬ Th09PositionBlind B ∧
      Th09PositionBlind (fun i x => (B i x) ^ 2) :=
  ⟨th09Sign, th09_sign_not_blind, th09_sign_square_blind⟩

/- (7) Base 1 collapses the exponent channel: 1^i blind. -/
theorem th09_one_pow_eq_one : ∀ n : Nat, (1 : Rat) ^ n = 1 := by
  intro n
  induction n with
  | zero => rfl
  | succ k ih => rw [pow_succ, ih, mul_one]

theorem th09_one_pow_position_blind :
    Th09PositionBlind (fun i _x => (1 : Rat) ^ i) := by
  intro i j x
  show (1 : Rat) ^ i = (1 : Rat) ^ j
  rw [th09_one_pow_eq_one i, th09_one_pow_eq_one j]

#check @th09_pow_const_blind
#check @th09_pow_blind_exponent_blind
#check @th09_position_exponent_not_blind
#check @th09_marker_pow_one_not_blind
#check @th09_pow_zero_collapses
#check @th09_sign_not_blind
#check @th09_sign_square_blind
#check @th09_recovery_fails_at_square
#check @th09_one_pow_position_blind
