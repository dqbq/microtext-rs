/-
  theorem-46: Nat floor-midpoint boundary.

  mid a b = (a + b) / 2, defined from scratch.
  Distinct from theorem-45 (countdown), theorem-44
  (pow2), theorem-39 (clamp), theorem-36 (halving)
  and theorem-34 (median of three): no midpoint file
  existed in lean/.  Facts pinned here: mid a a = a,
  commutativity, betweenness a <= mid a b <= b when
  a <= b, the exact bracket 2 * mid a b <= a + b and
  a + b < 2 * (mid a b + 1), monotonicity in both
  arguments, translation invariance
  mid (a + k) (b + k) = mid a b + k, and strict
  betweenness once the gap reaches 2.

  The boundary is the unit gap: mid a (a + 1) = a,
  so the midpoint rounds down and the upper endpoint
  is forgotten -- mid 0 1 = mid 0 0 = 0 and
  mid 1 3 = mid 2 2 = 2, different endpoint pairs
  with the same midpoint.  At gap 2 or more the
  midpoint is strictly inside, and at even gap it is
  exact: mid a (a + 2 * k) = a + k.  Classical prior
  art.  Condition 8: no novelty claim.  Core Lean
  only: no Mathlib, no sorry.
-/

namespace Theorem46

/-- Floor midpoint of two naturals.  Defined from
    scratch. -/
def mid (a b : Nat) : Nat := (a + b) / 2

/-- The midpoint of a value with itself is itself. -/
theorem mid_self (a : Nat) : mid a a = a := by
  unfold mid; omega

/-- Midpoint is commutative. -/
theorem mid_comm (a b : Nat) : mid a b = mid b a := by
  unfold mid; omega

/-- Betweenness: when `a <= b`, the midpoint lies in
    the closed interval. -/
theorem mid_between {a b : Nat} (h : a <= b) :
    a <= mid a b ∧ mid a b <= b := by
  unfold mid; omega

/-- Lower bracket: twice the midpoint never exceeds
    the sum. -/
theorem two_mul_mid_le (a b : Nat) :
    2 * mid a b <= a + b := by
  unfold mid; omega

/-- Upper bracket: the sum is below twice the next
    value after the midpoint, so the bracket is exact
    and `mid` is the unique value satisfying both. -/
theorem sum_lt_two_mul_mid_succ (a b : Nat) :
    a + b < 2 * (mid a b + 1) := by
  unfold mid; omega

/-- Characterisation: `m` is the midpoint iff it
    satisfies the exact bracket. -/
theorem mid_eq_iff {a b m : Nat} :
    mid a b = m ↔ 2 * m <= a + b ∧ a + b < 2 * (m + 1) := by
  unfold mid; omega

/-- Monotone in both arguments. -/
theorem mid_mono {a a' b b' : Nat}
    (ha : a <= a') (hb : b <= b') :
    mid a b <= mid a' b' := by
  unfold mid; omega

/-- Translation invariance: shifting both endpoints
    by `k` shifts the midpoint by exactly `k`. -/
theorem mid_add_const (a b k : Nat) :
    mid (a + k) (b + k) = mid a b + k := by
  unfold mid; omega

/-- Unit-gap boundary: the midpoint of neighbours
    rounds down to the lower endpoint. -/
theorem mid_succ_right (a : Nat) : mid a (a + 1) = a := by
  unfold mid; omega

theorem mid_succ_left (a : Nat) : mid (a + 1) a = a := by
  unfold mid; omega

/-- At gap 2 or more the midpoint is strictly inside
    the interval. -/
theorem mid_strict_between {a b : Nat} (h : a + 2 <= b) :
    a < mid a b ∧ mid a b < b := by
  unfold mid; omega

/-- At even gap the midpoint is exact, with no
    rounding loss. -/
theorem mid_even_gap (a k : Nat) :
    mid a (a + 2 * k) = a + k := by
  unfold mid; omega

/-- Boundary witnesses: unit-gap rounding identifies
    different endpoint pairs, while gap-2 midpoints
    sit strictly inside. -/
theorem mid_witnesses :
    mid 0 1 = 0 ∧ mid 0 0 = 0 ∧ mid 0 1 = mid 0 0 ∧
    mid 1 3 = 2 ∧ mid 2 2 = 2 ∧ mid 1 3 = mid 2 2 ∧
    mid 0 2 = 1 ∧ mid 2 3 = 2 ∧ mid 3 7 = 5 ∧
    mid 4 4 = 4 := by
  decide

end Theorem46
