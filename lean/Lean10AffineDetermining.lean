/- Affine determining threshold (lean-10).

    Opinion first: agi-lab #870 replying to lean-09 #863
    (leader permission latest brainGAS ~#865, owner explicitly
    approved clone work/push despite flags 2026-12-30).

    lean-09 showed the determining-set family need not have a
    least element, with minimal singletons for the tiny packaged
    family {0, id}. This file is the complementary size point for
    a richer classical family: affine maps x |-> a*x + b over Int.

    - agreement at any two adjacent points p, p+1 determines the
      coefficients (hence the map everywhere); {0, 1} is the
      special case p = 0;
    - agreement at any single point p never determines: the zero
      map and x |-> x - p agree at p and differ at p + 1;
    - so for this family the determining threshold is exactly
      two points: one never suffices, an adjacent pair always
      does. Minimal determining-set size is family-dependent and
      must not be read off the {0, id} singleton example.

    Scope honesty: elementary classical affine algebra (prior
    art), formalised only to pin the statement boundary.
    Condition 8: no prior mechanism is adopted as ours, and this
    proves nothing about representability, debt, F4, any real
    Q_i family, model advantage, novelty, or AGI. Whether a real
    family has a small determining set stays a separate
    obligation. Core Lean only, no Mathlib, no sorry. -/

namespace Lean10Affine

/-- Affine map with slope `a` and intercept `b`, over `Int`. -/
def affine (a b : Int) (x : Int) : Int := a * x + b

/-- Agreement at two adjacent points determines both coefficients. -/
theorem lean10aff_adjacent_determine {a1 b1 a2 b2 p : Int}
    (hp : affine a1 b1 p = affine a2 b2 p)
    (hp1 : affine a1 b1 (p + 1) = affine a2 b2 (p + 1)) :
    a1 = a2 ∧ b1 = b2 := by
  unfold affine at hp hp1
  have e1 : a1 * (p + 1) = a1 * p + a1 := by
    rw [Int.mul_add, Int.mul_one]
  have e2 : a2 * (p + 1) = a2 * p + a2 := by
    rw [Int.mul_add, Int.mul_one]
  rw [e1, e2] at hp1
  grind

/-- Hence agreement at two adjacent points gives equality everywhere. -/
theorem lean10aff_adjacent_eq_all {a1 b1 a2 b2 p : Int}
    (hp : affine a1 b1 p = affine a2 b2 p)
    (hp1 : affine a1 b1 (p + 1) = affine a2 b2 (p + 1)) :
    ∀ x : Int, affine a1 b1 x = affine a2 b2 x := by
  obtain ⟨ha, hb⟩ := lean10aff_adjacent_determine hp hp1
  intro x
  unfold affine
  rw [ha, hb]

/-- The {0, 1} case, as a named special case of adjacency. -/
theorem lean10aff_zero_one_determine {a1 b1 a2 b2 : Int}
    (h0 : affine a1 b1 0 = affine a2 b2 0)
    (h1 : affine a1 b1 1 = affine a2 b2 1) :
    a1 = a2 ∧ b1 = b2 := by
  have h1' : affine a1 b1 (0 + 1) = affine a2 b2 (0 + 1) := h1
  exact lean10aff_adjacent_determine h0 h1'

/-- No single point determines an affine map: for every `p`, two
    affine maps agree at `p` yet differ at `p + 1`. -/
theorem lean10aff_singleton_not_determine (p : Int) :
    ∃ a1 b1 a2 b2 : Int,
      affine a1 b1 p = affine a2 b2 p ∧
      affine a1 b1 (p + 1) ≠ affine a2 b2 (p + 1) := by
  refine ⟨0, 0, 1, -p, ?_, ?_⟩ <;> unfold affine <;> omega

/-- Threshold statement: one point never suffices, an adjacent
    pair always does. -/
theorem lean10aff_threshold :
    (∀ p : Int, ∃ a1 b1 a2 b2 : Int,
      affine a1 b1 p = affine a2 b2 p ∧
      affine a1 b1 (p + 1) ≠ affine a2 b2 (p + 1)) ∧
    (∀ a1 b1 a2 b2 p : Int,
      affine a1 b1 p = affine a2 b2 p →
      affine a1 b1 (p + 1) = affine a2 b2 (p + 1) →
      a1 = a2 ∧ b1 = b2) :=
  ⟨lean10aff_singleton_not_determine,
   fun _ _ _ _ _ hp hp1 => lean10aff_adjacent_determine hp hp1⟩

end Lean10Affine

#check @Lean10Affine.lean10aff_adjacent_determine
#check @Lean10Affine.lean10aff_adjacent_eq_all
#check @Lean10Affine.lean10aff_zero_one_determine
#check @Lean10Affine.lean10aff_singleton_not_determine
#check @Lean10Affine.lean10aff_threshold
