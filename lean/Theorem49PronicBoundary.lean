/-
  theorem-49: Nat pronic-number boundary.

  pro 0 = 0, pro (n + 1) = pro n + 2 * (n + 1),
  defined recursively from scratch (values 0, 2, 6,
  12, 20, 30, ...).  Distinct from theorem-47
  (Mersenne), theorem-46 (midpoint), theorem-44
  (pow2), theorem-43 (Fibonacci), theorem-42
  (square), theorem-41 (triangular) and theorem-40
  (factorial): no pronic file existed in lean/.
  Facts pinned here: the closed form
  pro n = n * (n + 1), every value is even (so no
  odd number is ever hit), n <= pro n, every step
  is strict with gap exactly 2 * (n + 1),
  monotonicity in the index, pro n = 0 iff n = 0,
  and unbounded values and gaps.

  The boundary: the gap 2 * (n + 1) is itself even
  and grows past every bound, so pro jumps over
  ever longer runs of integers while landing only
  on evens (2 to 6 skips 3, 4, 5; 6 to 12 skips
  7..11) -- every odd number is skipped outright,
  and so are most evens.  Classical prior art.
  Condition 8: no novelty claim.  Core Lean only:
  no Mathlib, no sorry.
-/

namespace Theorem49

/-- Pronic numbers, defined from scratch:
    `pro 0 = 0`, `pro (n + 1) = pro n + 2 * (n + 1)`. -/
def pro : Nat -> Nat
  | 0 => 0
  | n + 1 => pro n + 2 * (n + 1)

theorem pro_zero : pro 0 = 0 := rfl

theorem pro_one : pro 1 = 2 := rfl

theorem pro_two : pro 2 = 6 := rfl

theorem pro_three : pro 3 = 12 := rfl

theorem pro_succ (n : Nat) :
    pro (n + 1) = pro n + 2 * (n + 1) := rfl

/-- Closed form: `pro n = n * (n + 1)`, the product
    of two consecutive naturals. -/
theorem pro_eq_mul (n : Nat) :
    pro n = n * (n + 1) := by
  induction n with
  | zero => rfl
  | succ n ih =>
    show pro (n + 1) = (n + 1) * ((n + 1) + 1)
    rw [pro_succ, ih]
    have h1 : (n + 1) * ((n + 1) + 1) =
        (n + 1) * (n + 1) + (n + 1) :=
      Nat.mul_succ _ _
    have h2 : (n + 1) * (n + 1) =
        (n + 1) * n + (n + 1) :=
      Nat.mul_succ _ _
    have h3 : (n + 1) * n = n * (n + 1) :=
      Nat.mul_comm _ _
    rw [h1, h2, h3]; omega

/-- Every pronic value is even. -/
theorem pro_even (n : Nat) :
    ∃ k, pro n = 2 * k := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    refine ⟨k + (n + 1), ?_⟩
    show pro (n + 1) = 2 * (k + (n + 1))
    rw [pro_succ, hk]; omega

/-- Boundary: no value is odd, so every odd number
    is skipped. -/
theorem pro_ne_odd (n k : Nat) :
    pro n ≠ 2 * k + 1 := by
  obtain ⟨j, hj⟩ := pro_even n
  omega

/-- The odd numbers 1, 3 and 5 are skipped. -/
theorem pro_ne_one (n : Nat) : pro n ≠ 1 := by
  have h := pro_ne_odd n 0; omega

theorem pro_ne_three (n : Nat) : pro n ≠ 3 := by
  have h := pro_ne_odd n 1; omega

theorem pro_ne_five (n : Nat) : pro n ≠ 5 := by
  have h := pro_ne_odd n 2; omega

/-- The index never exceeds its pronic number. -/
theorem le_pro (n : Nat) : n <= pro n := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 1 <= pro (n + 1)
    rw [pro_succ]; omega

/-- Every step is strict. -/
theorem pro_strict_step (n : Nat) :
    pro n < pro (n + 1) := by
  rw [pro_succ]; omega

/-- The step gap is exactly `2 * (n + 1)`. -/
theorem pro_gap (n : Nat) :
    pro (n + 1) - pro n = 2 * (n + 1) := by
  rw [pro_succ]; omega

/-- Monotone step: consecutive values never
    decrease. -/
theorem pro_mono_step (n : Nat) :
    pro n <= pro (n + 1) := by
  have h := pro_strict_step n; omega

/-- Adding to the index never decreases the
    value. -/
theorem pro_mono_add (m k : Nat) :
    pro m <= pro (m + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := pro_mono_step (m + k); omega

/-- Monotonicity in the index. -/
theorem pro_mono {m n : Nat} (h : m <= n) :
    pro m <= pro n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact pro_mono_add m k

/-- Zero is hit only at the start. -/
theorem pro_eq_zero_iff {n : Nat} :
    pro n = 0 ↔ n = 0 := by
  cases n with
  | zero => exact Iff.rfl
  | succ n =>
    show pro (n + 1) = 0 ↔ n + 1 = 0
    rw [pro_succ]; omega

/-- Values grow without bound. -/
theorem pro_unbounded (b : Nat) :
    ∃ n, b < pro n := by
  refine ⟨b + 1, ?_⟩
  have h := le_pro (b + 1)
  have h2 := pro_strict_step b; omega

/-- The step gaps grow without bound. -/
theorem pro_gaps_unbounded (b : Nat) :
    ∃ n, b < pro (n + 1) - pro n := by
  refine ⟨b, ?_⟩
  rw [pro_gap]; omega

/-- Boundary witnesses: exact small values, the
    closed form at 4, and skipped odds between
    consecutive values. -/
theorem pro_witnesses :
    pro 0 = 0 ∧ pro 1 = 2 ∧ pro 2 = 6 ∧
    pro 3 = 12 ∧ pro 4 = 20 ∧ pro 5 = 30 ∧
    pro 4 = 4 * 5 ∧
    pro 1 < 3 ∧ 3 < pro 2 ∧
    pro 2 < 9 ∧ 9 < pro 3 ∧
    pro 3 < 15 ∧ 15 < pro 4 := by
  decide

end Theorem49
