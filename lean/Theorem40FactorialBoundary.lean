/-
  theorem-40: Nat factorial boundary.

  Own recursive factorial: fact 0 = 1, fact (n+1) = (n+1) * fact n.
  Distinct from theorem-38 (signum collapses all positives to 1),
  theorem-39 (clamp saturates outside an interval) and theorem-36
  (halving loses parity): factorial instead explodes, yet still
  loses information at the base and skips most values.  Facts
  pinned here: fact n >= 1 always (never 0), fact n >= n with
  equality exactly at n = 1 and n = 2, fact is monotone, each
  step at least doubles from n >= 1 so it strictly grows there,
  but fact 0 = fact 1 = 1 so it is not injective and the step
  fact (n+1) = fact n holds exactly at n = 0.  No n has
  fact n = 3 or fact n = 5: values jump from fact 2 = 2 to
  fact 3 = 6 and monotonicity leaves no room between.

  The boundary: factorial cannot be inverted at the base, its
  range misses values (3, 5, ...), and its growth outruns any
  linear reading, so size claims must carry the index, not just
  a value.  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only: no Mathlib, no sorry.
-/

namespace Theorem40

/-- Factorial on Nat, defined from scratch by recursion. -/
def fact : Nat → Nat
  | 0 => 1
  | n + 1 => (n + 1) * fact n

theorem fact_zero : fact 0 = 1 := rfl

theorem fact_one : fact 1 = 1 := rfl

theorem fact_two : fact 2 = 2 := rfl

theorem fact_three : fact 3 = 6 := rfl

theorem fact_succ (n : Nat) : fact (n + 1) = (n + 1) * fact n := rfl

theorem fact_pos (n : Nat) : 0 < fact n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [fact_succ]
    exact Nat.mul_pos (Nat.succ_pos n) ih

theorem fact_ne_zero (n : Nat) : fact n ≠ 0 :=
  Nat.pos_iff_ne_zero.mp (fact_pos n)

theorem fact_ge_one (n : Nat) : 1 ≤ fact n := fact_pos n

/-- Factorial dominates the identity. -/
theorem fact_ge_self (n : Nat) : n ≤ fact n := by
  cases n with
  | zero => decide
  | succ n =>
    rw [fact_succ]
    have h : (n + 1) * 1 ≤ (n + 1) * fact n :=
      Nat.mul_le_mul (Nat.le_refl _) (fact_pos n)
    omega

/-- Each step at least keeps the value. -/
theorem fact_step_ge (n : Nat) : fact n ≤ fact (n + 1) := by
  rw [fact_succ]
  have h : 1 * fact n ≤ (n + 1) * fact n :=
    Nat.mul_le_mul (by omega) (Nat.le_refl _)
  omega

/-- From n ≥ 1 each step at least doubles. -/
theorem fact_step_ge_two_mul {n : Nat} (hn : 1 ≤ n) :
    2 * fact n ≤ fact (n + 1) := by
  rw [fact_succ]
  exact Nat.mul_le_mul (by omega) (Nat.le_refl _)

/-- From n ≥ 1 each step strictly grows. -/
theorem fact_step_gt {n : Nat} (hn : 1 ≤ n) :
    fact n < fact (n + 1) := by
  have h := fact_step_ge_two_mul hn
  have hp := fact_pos n
  omega

/-- The flat step is exactly the base collision fact 1 = fact 0. -/
theorem fact_step_eq_iff {n : Nat} :
    fact (n + 1) = fact n ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hgt := fact_step_gt (Nat.pos_of_ne_zero hn)
      omega
  · intro h
    subst h
    decide

/-- Factorial is monotone. -/
theorem fact_mono {a b : Nat} (h : a ≤ b) : fact a ≤ fact b := by
  obtain ⟨k, rfl⟩ := Nat.le.dest h
  induction k with
  | zero => simp
  | succ k ih =>
    show fact a ≤ fact (a + k + 1)
    exact Nat.le_trans (ih (by omega)) (fact_step_ge (a + k))

/-- Beyond 2, factorial strictly exceeds the identity. -/
theorem fact_gt_self_of_ge_three (k : Nat) :
    3 + k < fact (3 + k) := by
  induction k with
  | zero => decide
  | succ k ih =>
    have h := fact_step_ge_two_mul (n := 3 + k) (by omega)
    have hp := fact_pos (3 + k)
    show 3 + (k + 1) < fact (3 + k + 1)
    omega

/-- Fixed points of factorial are exactly 1 and 2. -/
theorem fact_eq_self_iff {n : Nat} :
    fact n = n ↔ n = 1 ∨ n = 2 := by
  constructor
  · intro h
    by_cases hn : 3 ≤ n
    · obtain ⟨k, hk⟩ := Nat.le.dest hn
      rw [← hk] at h
      have hgt := fact_gt_self_of_ge_three k
      omega
    · have hcases : n = 0 ∨ n = 1 ∨ n = 2 := by omega
      rcases hcases with rfl | rfl | rfl
      · exact absurd h (by decide)
      · exact Or.inl rfl
      · exact Or.inr rfl
  · rintro (rfl | rfl) <;> decide

/-- The successor factor divides the next factorial. -/
theorem succ_dvd_fact_succ (n : Nat) : n + 1 ∣ fact (n + 1) :=
  ⟨fact n, fact_succ n⟩

/-- Each factorial divides the next. -/
theorem fact_dvd_fact_succ (n : Nat) : fact n ∣ fact (n + 1) :=
  ⟨n + 1, by rw [fact_succ, Nat.mul_comm]⟩

/-- Boundary: 3 is skipped, jumping from fact 2 = 2 to fact 3 = 6. -/
theorem fact_ne_three (n : Nat) : fact n ≠ 3 := by
  intro h
  by_cases hn : n ≤ 2
  · have hle := fact_mono hn
    rw [fact_two] at hle
    omega
  · have hle := fact_mono (a := 3) (b := n) (by omega)
    rw [fact_three] at hle
    omega

/-- Boundary: 5 is skipped by the same jump. -/
theorem fact_ne_five (n : Nat) : fact n ≠ 5 := by
  intro h
  by_cases hn : n ≤ 2
  · have hle := fact_mono hn
    rw [fact_two] at hle
    omega
  · have hle := fact_mono (a := 3) (b := n) (by omega)
    rw [fact_three] at hle
    omega

/-- Boundary witnesses: base collision (not injective), then
    explosive growth fact 4 = 24, fact 5 = 120. -/
theorem fact_witnesses :
    fact 0 = fact 1 ∧ 0 ≠ 1 ∧ fact 2 = 2 ∧ fact 3 = 6 ∧
    fact 4 = 24 ∧ fact 5 = 120 ∧ fact 3 < fact 4 := by
  decide

end Theorem40
