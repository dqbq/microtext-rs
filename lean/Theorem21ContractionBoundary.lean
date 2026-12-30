/- theorem-21: strict-contraction boundary on Nat, core Lean only.

    Opinion first: agi-lab #1398, corrected #1405 after the fresh
    clone (head 868bdd9) showed diagonal already covered by
    theorem-14; leader permission brainGAS #1388, owner approved
    whole team / everyone pushes and clone/push despite flags
    2026-12-30. Individual, batch forbidden. No local build/test,
    CI is the judge.

    Distinct from theorem-18 antitone, theorem-19 involution,
    lean-14 map, theorem-16 idempotent (a conclusion here, not
    the hypothesis), theorem-15 monotone growth and theorem-14
    diagonal: this slice is about METRIC shrinking. On Nat the
    distance between neighbours is already the smallest positive
    distance, so strict shrinking has no room to be nontrivial.

    Results, for f : Nat -> Nat with dist a b = |a - b|:
      1. Strict contraction (a ≠ b implies
         dist (f a) (f b) < dist a b) forces f (n+1) = f n for
         every n, hence f n = f 0 for every n: f is constant.
      2. Characterisation: strict contraction holds iff every
         adjacent pair collapses, f (n+1) = f n.
      3. Consequences: f is blind, bounded, idempotent under
         iteration (f (f n) = f n), has exactly one fixed point
         (f 0), and is neither injective nor surjective.
      4. Sharpness: weakening < to ≤ (non-expansive) breaks the
         collapse -- the identity is non-expansive, not strict,
         and not constant. Expansion also breaks non-expansiveness:
         doubling is not non-expansive.

    Limits: contraction / Banach fixed-point ideas and the
    discrete metric are classical prior art; no novelty claimed
    (Condition 8: prior mechanisms are dropped from novelty
    wording, surveyed only to delimit scope). This says nothing
    about contractions on richer spaces (reals, sequences with a
    genuine metric), where nontrivial strict contractions exist;
    Nat with unit neighbour distance is exactly where they do
    not. No representability, model-advantage or AGI claim.
    Core Lean only, no Mathlib, no sorry. Definitions restated
    locally so the file stands alone. -/

namespace Th21Contraction

/-- Discrete distance on Nat: absolute difference. -/
def dist (a b : Nat) : Nat :=
  if a ≤ b then b - a else a - b

/-- Strict contraction: distinct inputs move strictly closer. -/
def StrictContractive (f : Nat -> Nat) : Prop :=
  ∀ a b : Nat, a ≠ b -> dist (f a) (f b) < dist a b

/-- Non-expansive: inputs never move apart. -/
def NonExpansive (f : Nat -> Nat) : Prop :=
  ∀ a b : Nat, dist (f a) (f b) ≤ dist a b

/-- Position-blind plain map: output does not read the index. -/
def Blind (f : Nat -> Nat) : Prop :=
  ∀ i j : Nat, f i = f j

/-- Finite range, as an explicit strict bound. -/
def Bounded (f : Nat -> Nat) : Prop :=
  ∃ B : Nat, ∀ i : Nat, f i < B

theorem dist_self (a : Nat) : dist a a = 0 := by
  unfold dist
  rw [if_pos (Nat.le_refl a)]
  exact Nat.sub_self a

theorem dist_eq_zero {a b : Nat} (h : dist a b = 0) : a = b := by
  unfold dist at h
  by_cases hab : a ≤ b
  · rw [if_pos hab] at h
    omega
  · rw [if_neg hab] at h
    omega

theorem dist_pos_of_ne {a b : Nat} (h : a ≠ b) : 0 < dist a b := by
  unfold dist
  by_cases hab : a ≤ b
  · rw [if_pos hab]
    omega
  · rw [if_neg hab]
    omega

theorem dist_succ_self (n : Nat) : dist n (n + 1) = 1 := by
  unfold dist
  rw [if_pos (Nat.le_succ n)]
  omega

/-- Neighbours already sit at the smallest positive distance,
    so strict shrinking collapses every adjacent pair. -/
theorem strict_adjacent {f : Nat -> Nat}
    (hf : StrictContractive f) (n : Nat) : f (n + 1) = f n := by
  have h := hf n (n + 1) (by omega)
  rw [dist_succ_self] at h
  have h0 : dist (f n) (f (n + 1)) = 0 := by omega
  exact (dist_eq_zero h0).symm

/-- Adjacent collapse propagates back to position 0. -/
theorem eq_zero_of_adjacent {f : Nat -> Nat}
    (hadj : ∀ n : Nat, f (n + 1) = f n) (n : Nat) : f n = f 0 := by
  induction n with
  | zero => rfl
  | succ k ih => rw [hadj k]; exact ih

theorem strict_eq_zero {f : Nat -> Nat}
    (hf : StrictContractive f) (n : Nat) : f n = f 0 :=
  eq_zero_of_adjacent (strict_adjacent hf) n

/-- Adjacent collapse is also sufficient for strict contraction:
    every output is f 0, so output distance is 0, below any
    positive input distance. -/
theorem strict_of_adjacent {f : Nat -> Nat}
    (hadj : ∀ n : Nat, f (n + 1) = f n) : StrictContractive f := by
  intro a b hab
  rw [eq_zero_of_adjacent hadj a, eq_zero_of_adjacent hadj b,
    dist_self]
  exact dist_pos_of_ne hab

/-- Characterisation: strict contraction on Nat is exactly
    adjacent collapse -- there is no nontrivial example. -/
theorem strict_iff_adjacent {f : Nat -> Nat} :
    StrictContractive f ↔ ∀ n : Nat, f (n + 1) = f n :=
  ⟨strict_adjacent, strict_of_adjacent⟩

/-- Every constant map is a strict contraction. -/
theorem const_strict (c : Nat) : StrictContractive (fun _ => c) := by
  intro a b hab
  show dist c c < dist a b
  rw [dist_self]
  exact dist_pos_of_ne hab

theorem strict_blind {f : Nat -> Nat}
    (hf : StrictContractive f) : Blind f := by
  intro i j
  rw [strict_eq_zero hf i, strict_eq_zero hf j]

theorem strict_bounded {f : Nat -> Nat}
    (hf : StrictContractive f) : Bounded f :=
  ⟨f 0 + 1, fun i => by rw [strict_eq_zero hf i]; omega⟩

/-- Iteration reaches a fixed value in one step. -/
theorem strict_idempotent {f : Nat -> Nat}
    (hf : StrictContractive f) (n : Nat) : f (f n) = f n := by
  rw [strict_eq_zero hf (f n), strict_eq_zero hf n]

/-- Exactly one fixed point, namely f 0. -/
theorem strict_unique_fixed {f : Nat -> Nat}
    (hf : StrictContractive f) :
    f (f 0) = f 0 ∧ ∀ x : Nat, f x = x -> x = f 0 := by
  constructor
  · exact strict_eq_zero hf (f 0)
  · intro x hx
    have h := strict_eq_zero hf x
    omega

theorem strict_not_injective {f : Nat -> Nat}
    (hf : StrictContractive f) :
    ¬ ∀ a b : Nat, f a = f b -> a = b := by
  intro hinj
  have h := hinj 0 1 (strict_blind hf 0 1)
  omega

theorem strict_not_surjective {f : Nat -> Nat}
    (hf : StrictContractive f) :
    ¬ ∀ y : Nat, ∃ x : Nat, f x = y := by
  intro hsurj
  obtain ⟨x, hx⟩ := hsurj (f 0 + 1)
  rw [strict_eq_zero hf x] at hx
  omega

/-- Sharpness, weakening: the identity is non-expansive ... -/
theorem id_nonexpansive : NonExpansive id := by
  intro a b
  exact Nat.le_refl (dist a b)

/-- ... but not a strict contraction, and not constant: the
    strict inequality in the definition is load-bearing. -/
theorem id_not_strict : ¬ StrictContractive id := by
  intro h
  have h01 := h 0 1 (by decide)
  exact Nat.lt_irrefl (dist 0 1) h01

/-- Sharpness, other side: doubling expands, so it is not even
    non-expansive. -/
theorem double_not_nonexpansive :
    ¬ NonExpansive (fun n : Nat => 2 * n) := by
  intro h
  have h01 := h 0 1
  exact (by decide : ¬ dist (2 * 0) (2 * 1) ≤ dist 0 1) h01

end Th21Contraction
