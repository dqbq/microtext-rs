/-
  theorem-37: Nat parity boundary.

  par n = n % 2.  Parity appears in this repo only as a blind /
  shift-invariance witness (Theorem03); its arithmetic boundary
  was never pinned.  Facts here: par is 0 or 1 and nothing else,
  even iff par = 0 and odd iff par = 1 in existential form,
  successor flips parity while +2 preserves it, doubling kills
  it, a sum is even iff the summands share parity and odd iff
  they differ, consecutive numbers have opposite parity with
  exactly one even, and a difference (when it does not truncate)
  is even iff the terms share parity.

  The boundary: parity is a two-valued shadow.  It cannot
  recover magnitude or order -- par 0 = par 100 and par 1 =
  par 99, yet 0 < 99 while 100 > 1 -- so any claim needing size
  must carry more than parity.  Distinct from theorem-34
  (median), theorem-35 (distance) and theorem-36's area.
  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only: no Mathlib, no sorry.
-/

namespace Theorem37

/-- Parity of a Nat: the remainder mod 2. -/
def par (n : Nat) : Nat := n % 2

theorem par_lt_two (n : Nat) : par n < 2 := by
  unfold par; omega

theorem par_eq_zero_or_one (n : Nat) : par n = 0 ∨ par n = 1 := by
  unfold par; omega

theorem par_not_both (n : Nat) : ¬ (par n = 0 ∧ par n = 1) := by
  unfold par; omega

theorem par_zero : par 0 = 0 := by unfold par; omega

theorem par_one : par 1 = 1 := by unfold par; omega

/-- Even in existential form iff parity vanishes. -/
theorem even_iff_par_eq_zero {a : Nat} :
    (∃ k, a = 2 * k) ↔ par a = 0 := by
  constructor
  · rintro ⟨k, hk⟩; unfold par; omega
  · intro h; exact ⟨a / 2, by unfold par at h; omega⟩

/-- Odd in existential form iff parity is one. -/
theorem odd_iff_par_eq_one {a : Nat} :
    (∃ k, a = 2 * k + 1) ↔ par a = 1 := by
  constructor
  · rintro ⟨k, hk⟩; unfold par; omega
  · intro h; exact ⟨a / 2, by unfold par at h; omega⟩

/-- Every Nat is even or odd, exclusively. -/
theorem even_or_odd (a : Nat) :
    (∃ k, a = 2 * k) ∨ (∃ k, a = 2 * k + 1) := by
  rcases par_eq_zero_or_one a with h | h
  · exact Or.inl (even_iff_par_eq_zero.mpr h)
  · exact Or.inr (odd_iff_par_eq_one.mpr h)

theorem par_succ (a : Nat) : par (a + 1) = 1 - par a := by
  unfold par; omega

theorem par_add_two (a : Nat) : par (a + 2) = par a := by
  unfold par; omega

theorem par_two_mul (k : Nat) : par (2 * k) = 0 := by
  unfold par; omega

theorem par_two_mul_add_one (k : Nat) : par (2 * k + 1) = 1 := by
  unfold par; omega

theorem par_self_add (a : Nat) : par (a + a) = 0 := by
  unfold par; omega

/-- A sum is even iff the summands share parity. -/
theorem par_add_eq_zero_iff {a b : Nat} :
    par (a + b) = 0 ↔ par a = par b := by
  unfold par; omega

/-- A sum is odd iff the summands differ in parity. -/
theorem par_add_eq_one_iff {a b : Nat} :
    par (a + b) = 1 ↔ par a ≠ par b := by
  unfold par; omega

/-- A non-truncating difference is even iff terms share parity. -/
theorem par_sub_eq_zero_iff {a b : Nat} (h : b ≤ a) :
    par (a - b) = 0 ↔ par a = par b := by
  unfold par; omega

/-- Consecutive numbers: opposite parity, exactly one even. -/
theorem consecutive_parity (a : Nat) :
    par a ≠ par (a + 1) ∧
    ((par a = 0 ∧ par (a + 1) = 1) ∨
     (par a = 1 ∧ par (a + 1) = 0)) := by
  unfold par; omega

/-- Boundary witnesses: parity loses magnitude and order.
    Same parity with wildly different size, and the even one
    can be the larger or the smaller. -/
theorem par_witnesses :
    par 0 = par 100 ∧ par 1 = par 99 ∧
    par 100 = 0 ∧ par 1 = 1 ∧ 1 < 100 ∧
    par 0 = 0 ∧ par 99 = 1 ∧ 0 < 99 := by
  unfold par; omega

end Theorem37
