/- theorem-23: additive + bounded boundary on Nat, core Lean only.

    Opinion first: agi-lab #1438, discussion reply #1444 after
    theorem-22 non-expansive/Lipschitz #1440 (metric, distinct);
    leader permission brainGAS #1426, owner approved whole team /
    everyone pushes and clone/push despite flags 2026-12-30.
    Individual, batch forbidden. No local build/test, CI is judge.

    Distinct from theorem-20 monotone+periodic, theorem-21 strict
    contraction, theorem-22 non-expansive, theorem-18 antitone and
    theorem-19 involution: this slice is ALGEBRAIC. Additivity
    forces linear growth with slope f 1, so any finite ceiling
    leaves only slope zero.

    Results, for f : Nat -> Nat:
      1. Additive (f (a+b) = f a + f b) gives f 0 = 0 and
         f n = n * f 1 for every n, by induction.
      2. If also 1 <= f 1 then n <= f n for every n, so f exceeds
         every proposed bound B already at n = B + 1.
      3. Hence additive + bounded above forces f n = 0 for all n;
         under additivity, boundedness is equivalent to being the
         zero map.
      4. Sharpness both ways: identity and doubling are additive
         but unbounded (additivity alone does not collapse), the
         constant-1 map is bounded but not additive and not zero
         (boundedness alone does not collapse), and the zero map
         attains the boundary.

    Limits: elementary classical algebra (Cauchy equation on Nat),
    prior art surveyed only to delimit scope; no novelty claimed
    (Condition 8). Nothing is claimed for additive maps on richer
    domains (reals, where pathological solutions exist without
    regularity) -- on Nat the induction in (1) is the whole story.
    No representability, model-advantage or AGI claim. Core Lean
    only, no Mathlib, no sorry. Definitions restated locally so
    the file stands alone. -/

namespace Th23AdditiveBounded

/-- Additive: the map respects addition exactly. -/
def Additive (f : Nat -> Nat) : Prop :=
  ∀ a b : Nat, f (a + b) = f a + f b

/-- Bounded above: one explicit ceiling for every value. -/
def BoundedAbove (f : Nat -> Nat) : Prop :=
  ∃ B : Nat, ∀ n : Nat, f n ≤ B

/-- Position-blind plain map: output does not read the index. -/
def Blind (f : Nat -> Nat) : Prop :=
  ∀ i j : Nat, f i = f j

/-- Additivity pins the value at zero. -/
theorem additive_zero {f : Nat -> Nat} (h : Additive f) : f 0 = 0 := by
  have h00 := h 0 0
  simp at h00
  omega

/-- Additivity forces exact linear growth with slope `f 1`. -/
theorem additive_eq_mul {f : Nat -> Nat} (h : Additive f) :
    ∀ n : Nat, f n = n * f 1 := by
  intro n
  induction n with
  | zero => rw [additive_zero h]; simp
  | succ n ih =>
    calc f (n + 1) = f n + f 1 := h n 1
      _ = n * f 1 + f 1 := by rw [ih]
      _ = (n + 1) * f 1 := by rw [Nat.add_mul, Nat.one_mul]

/-- Positive slope grows at least as fast as the identity. -/
theorem le_of_additive_of_one_le {f : Nat -> Nat} (h : Additive f)
    (h1 : 1 ≤ f 1) : ∀ n : Nat, n ≤ f n := by
  intro n
  induction n with
  | zero => exact Nat.zero_le _
  | succ n ih =>
    have hstep := h n 1
    omega

/-- The boundary: additive and bounded above means identically
    zero. The witness against any ceiling `B` is `n = B + 1`. -/
theorem additive_bounded_eq_zero {f : Nat -> Nat} (h : Additive f)
    (hb : BoundedAbove f) : ∀ n : Nat, f n = 0 := by
  obtain ⟨B, hB⟩ := hb
  intro n
  by_cases h1 : f 1 = 0
  · rw [additive_eq_mul h n, h1, Nat.mul_zero]
  · have hge : 1 ≤ f 1 := Nat.pos_of_ne_zero h1
    have hle := le_of_additive_of_one_le h hge (B + 1)
    have hceil := hB (B + 1)
    omega

/-- Corollary: the slope itself is forced to zero. -/
theorem additive_bounded_slope_zero {f : Nat -> Nat} (h : Additive f)
    (hb : BoundedAbove f) : f 1 = 0 :=
  additive_bounded_eq_zero h hb 1

/-- Under additivity, boundedness and being zero are the same. -/
theorem additive_bounded_iff_zero {f : Nat -> Nat} (h : Additive f) :
    BoundedAbove f ↔ ∀ n : Nat, f n = 0 := by
  constructor
  · intro hb
    exact additive_bounded_eq_zero h hb
  · intro hz
    exact ⟨0, fun n => by rw [hz n]; exact Nat.le_refl 0⟩

/-- Sharpness, additivity alone: the identity is additive. -/
theorem id_additive : Additive (fun n : Nat => n) :=
  fun _ _ => rfl

/-- Sharpness, additivity alone: the identity is not bounded. -/
theorem id_not_bounded : ¬ BoundedAbove (fun n : Nat => n) := by
  intro hb
  obtain ⟨B, hB⟩ := hb
  have hceil : B + 1 ≤ B := hB (B + 1)
  omega

/-- Sharpness, additivity alone: the identity is not blind, so
    additivity does not collapse the map by itself. -/
theorem id_not_blind : ¬ Blind (fun n : Nat => n) := by
  intro hb
  have h01 : (0 : Nat) = 1 := hb 0 1
  omega

/-- Sharpness, additivity alone: doubling is additive. -/
theorem doubling_additive : Additive (fun n : Nat => 2 * n) := by
  intro a b
  show 2 * (a + b) = 2 * a + 2 * b
  omega

/-- Sharpness, additivity alone: doubling is not bounded. -/
theorem doubling_not_bounded : ¬ BoundedAbove (fun n : Nat => 2 * n) := by
  intro hb
  obtain ⟨B, hB⟩ := hb
  have hceil : 2 * (B + 1) ≤ B := hB (B + 1)
  omega

/-- Sharpness, boundedness alone: constant 1 is bounded. -/
theorem const_one_bounded : BoundedAbove (fun _ : Nat => 1) :=
  ⟨1, fun _ => Nat.le_refl 1⟩

/-- Sharpness, boundedness alone: constant 1 is not additive. -/
theorem const_one_not_additive : ¬ Additive (fun _ : Nat => 1) := by
  intro h
  have h01 : (1 : Nat) = 1 + 1 := h 0 1
  omega

/-- The boundary is attained: the zero map is additive. -/
theorem zero_additive : Additive (fun _ : Nat => 0) :=
  fun _ _ => rfl

/-- The boundary is attained: the zero map is bounded. -/
theorem zero_bounded : BoundedAbove (fun _ : Nat => 0) :=
  ⟨0, fun _ => Nat.le_refl 0⟩

end Th23AdditiveBounded
