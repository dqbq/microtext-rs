/-
  theorem-38: Nat signum boundary.

  sgn n = if n = 0 then 0 else 1: the positivity indicator.
  Distinct from theorem-36 (halving keeps magnitude, loses
  parity) and theorem-37 (parity keeps n % 2, loses magnitude):
  signum keeps only zero-vs-positive and loses both, since
  sgn 2 = sgn 3 = sgn 100.  Facts pinned here: the range is
  exactly {0, 1}, sgn n = 0 iff n = 0 and sgn n = 1 iff 0 < n,
  sgn is monotone and idempotent, its fixed points are exactly
  n <= 1, sgn (n + 1) = 1, a sum is positive iff some summand
  is, and a product is positive iff both factors are.

  The boundary: signum cannot recover magnitude, order among
  positives, or parity, so any claim needing size must carry
  more than the indicator.  Classical prior art.  Condition 8:
  no novelty claim.  Core Lean only: no Mathlib, no sorry.
-/

namespace Theorem38

/-- Positivity indicator on Nat: 0 at zero, 1 elsewhere. -/
def sgn (n : Nat) : Nat := if n = 0 then 0 else 1

theorem sgn_le_one (n : Nat) : sgn n ≤ 1 := by
  unfold sgn; split <;> omega

theorem sgn_eq_zero_or_one (n : Nat) : sgn n = 0 ∨ sgn n = 1 := by
  unfold sgn; split <;> omega

theorem sgn_not_both (n : Nat) : ¬ (sgn n = 0 ∧ sgn n = 1) := by
  unfold sgn; split <;> omega

theorem sgn_zero : sgn 0 = 0 := rfl

theorem sgn_one : sgn 1 = 1 := rfl

theorem sgn_eq_zero_iff {n : Nat} : sgn n = 0 ↔ n = 0 := by
  unfold sgn; split <;> omega

theorem sgn_eq_one_iff {n : Nat} : sgn n = 1 ↔ 0 < n := by
  unfold sgn; split <;> omega

theorem sgn_succ (n : Nat) : sgn (n + 1) = 1 := by
  unfold sgn; split <;> omega

theorem sgn_le_self (n : Nat) : sgn n ≤ n := by
  unfold sgn; split <;> omega

/-- Fixed points of signum are exactly 0 and 1. -/
theorem sgn_eq_self_iff {n : Nat} : sgn n = n ↔ n ≤ 1 := by
  unfold sgn; split <;> omega

theorem sgn_mono {a b : Nat} (h : a ≤ b) : sgn a ≤ sgn b := by
  by_cases hb : b = 0
  · subst hb
    have ha : a = 0 := by omega
    subst ha
    exact Nat.le_refl _
  · by_cases ha : a = 0 <;> simp [sgn, ha, hb]

/-- Signum is idempotent: indicating an indicator changes nothing. -/
theorem sgn_sgn (n : Nat) : sgn (sgn n) = sgn n := by
  rcases sgn_eq_zero_or_one n with h | h
  · rw [h]; exact sgn_zero
  · rw [h]; exact sgn_one

/-- A sum is zero iff both summands are. -/
theorem sgn_add_eq_zero_iff {a b : Nat} :
    sgn (a + b) = 0 ↔ a = 0 ∧ b = 0 := by
  unfold sgn; split <;> omega

/-- A sum is positive iff some summand is. -/
theorem sgn_add_eq_one_iff {a b : Nat} :
    sgn (a + b) = 1 ↔ 0 < a ∨ 0 < b := by
  unfold sgn; split <;> omega

/-- A product is positive iff both factors are. -/
theorem sgn_mul_eq_one_iff {a b : Nat} :
    sgn (a * b) = 1 ↔ 0 < a ∧ 0 < b := by
  constructor
  · intro h
    by_cases ha : a = 0
    · subst ha; simp [sgn] at h
    · by_cases hb : b = 0
      · subst hb; simp [sgn] at h
      · exact ⟨Nat.pos_of_ne_zero ha, Nat.pos_of_ne_zero hb⟩
  · rintro ⟨ha, hb⟩
    have hpos : 0 < a * b := Nat.mul_pos ha hb
    unfold sgn; split <;> omega

/-- Boundary witnesses: signum loses magnitude, order among
    positives, and parity; it is not injective. -/
theorem sgn_witnesses :
    sgn 2 = sgn 3 ∧ sgn 3 = sgn 100 ∧ sgn 2 = 1 ∧
    2 < 3 ∧ 3 < 100 ∧ sgn 0 = 0 ∧ sgn 1 = 1 := by
  decide

end Theorem38
