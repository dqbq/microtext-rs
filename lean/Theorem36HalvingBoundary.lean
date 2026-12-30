/-
  theorem-36: Nat halving boundary.

  half n = n / 2 (floor).  The boundary facts pinned here:
  2 * half n ≤ n < 2 * half n + 2, so the discarded remainder
  n - 2 * half n is 0 or 1 and n is exactly reconstructed as
  2 * half n + n % 2; half (2 * k) = k and half (2 * k + 1) = k,
  hence half (n + 2) = half n + 1; half is monotone, half n ≤ n
  with equality iff n = 0, and half n = 0 iff n ≤ 1.

  What halving loses: parity.  half 2 = half 3, so half is not
  injective, and it is not additive: half (1 + 1) = 1 while
  half 1 + half 1 = 0.  In general half a + half b is either
  half (a + b) or one less, never more.

  Distinct from theorem-32 (max/min), theorem-33 (capped-addition
  cancellation), theorem-34 (median of three) and theorem-35
  (distance).  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only: no Mathlib, no sorry.
-/

namespace Theorem36

/-- Floor halving on Nat. -/
def half (n : Nat) : Nat := n / 2

theorem two_half_le (n : Nat) : 2 * half n ≤ n := by
  unfold half; omega

theorem lt_two_half_add_two (n : Nat) : n < 2 * half n + 2 := by
  unfold half; omega

theorem remainder_le_one (n : Nat) : n - 2 * half n ≤ 1 := by
  unfold half; omega

theorem reconstruct (n : Nat) : n = 2 * half n + n % 2 := by
  unfold half; omega

theorem half_two_mul (k : Nat) : half (2 * k) = k := by
  unfold half; omega

theorem half_two_mul_add_one (k : Nat) : half (2 * k + 1) = k := by
  unfold half; omega

theorem half_add_two (n : Nat) : half (n + 2) = half n + 1 := by
  unfold half; omega

theorem half_mono {a b : Nat} (h : a ≤ b) : half a ≤ half b := by
  unfold half; omega

theorem half_le (n : Nat) : half n ≤ n := by
  unfold half; omega

theorem half_eq_self_iff {n : Nat} : half n = n ↔ n = 0 := by
  unfold half; omega

theorem half_eq_zero_iff {n : Nat} : half n = 0 ↔ n ≤ 1 := by
  unfold half; omega

theorem half_pos_iff {n : Nat} : 0 < half n ↔ 2 ≤ n := by
  unfold half; omega

/-- Additivity fails by at most one, and the gap is attained. -/
theorem half_add_gap (a b : Nat) :
    half a + half b ≤ half (a + b) ∧
    half (a + b) ≤ half a + half b + 1 := by
  unfold half; omega

/-- Sharpness witnesses: parity is lost, halving is neither
    injective nor additive. -/
theorem half_witnesses :
    half 2 = half 3 ∧ half 2 ≠ 2 ∧
    half (1 + 1) = 1 ∧ half 1 + half 1 = 0 ∧
    half 0 = 0 ∧ half 1 = 0 ∧ half 7 = 3 := by
  unfold half; omega

end Theorem36
