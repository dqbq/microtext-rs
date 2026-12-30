/-
  theorem-35: Nat distance (absolute difference) boundary.

  dist a b = (a - b) + (b - a) with truncated subtraction.  Exactly
  one summand is nonzero unless a = b, when both vanish.  The
  boundary facts pinned here: dist is zero iff the points agree,
  positive iff they differ, symmetric, translation invariant,
  bounded by a + b with equality iff a = 0 or b = 0, and it obeys
  the triangle inequality with equality iff the middle point lies
  between the other two (inclusive) -- outside that interval the
  detour is strict.  Also dist a b <= k iff each point lies within
  k of the other.

  Distinct from theorem-32 (max/min preservation), theorem-33
  (capped-addition cancellation) and theorem-34's list/order area.
  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only: no Mathlib, no sorry.
-/

namespace Theorem35

/-- Absolute difference on Nat, from truncated subtraction. -/
def dist (a b : Nat) : Nat := (a - b) + (b - a)

theorem dist_self (a : Nat) : dist a a = 0 := by
  unfold dist; omega

theorem dist_eq_zero_iff {a b : Nat} : dist a b = 0 ↔ a = b := by
  unfold dist; omega

theorem dist_pos_iff {a b : Nat} : 0 < dist a b ↔ a ≠ b := by
  unfold dist; omega

theorem dist_comm (a b : Nat) : dist a b = dist b a := by
  unfold dist; omega

theorem dist_zero_left (b : Nat) : dist 0 b = b := by
  unfold dist; omega

theorem dist_zero_right (a : Nat) : dist a 0 = a := by
  unfold dist; omega

theorem dist_of_le {a b : Nat} (h : a ≤ b) : dist a b = b - a := by
  unfold dist; omega

theorem dist_of_ge {a b : Nat} (h : b ≤ a) : dist a b = a - b := by
  unfold dist; omega

theorem dist_add_cancel (a b c : Nat) :
    dist (a + c) (b + c) = dist a b := by
  unfold dist; omega

theorem dist_succ_succ (a b : Nat) :
    dist (a + 1) (b + 1) = dist a b := by
  unfold dist; omega

theorem dist_le_add (a b : Nat) : dist a b ≤ a + b := by
  unfold dist; omega

theorem dist_eq_add_iff {a b : Nat} :
    dist a b = a + b ↔ a = 0 ∨ b = 0 := by
  unfold dist; omega

theorem dist_le_iff {a b k : Nat} :
    dist a b ≤ k ↔ a ≤ b + k ∧ b ≤ a + k := by
  unfold dist; omega

theorem dist_triangle (a b c : Nat) :
    dist a c ≤ dist a b + dist b c := by
  unfold dist; omega

theorem dist_triangle_eq_iff {a b c : Nat} :
    dist a c = dist a b + dist b c ↔
      (a ≤ b ∧ b ≤ c) ∨ (c ≤ b ∧ b ≤ a) := by
  unfold dist; omega

/-- Detour strictly past the far endpoint is strict. -/
theorem dist_triangle_strict_of_gt {a b c : Nat}
    (hac : a ≤ c) (hcb : c < b) :
    dist a c < dist a b + dist b c := by
  unfold dist; omega

/-- Sharpness witnesses: distance is not capped by the smaller
    point, and the triangle bound is attained between points. -/
theorem dist_witnesses :
    dist 0 2 = 2 ∧ dist 3 10 = 7 ∧ dist 10 3 = 7 ∧
    dist 0 5 = dist 0 2 + dist 2 5 ∧
    dist 0 1 < dist 0 10 + dist 10 1 := by
  unfold dist; omega

end Theorem35
