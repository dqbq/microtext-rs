/-
  theorem-44: Nat power-of-two boundary.

  pow2 0 = 1, pow2 (n + 1) = 2 * pow2 n, defined
  recursively from scratch.  Distinct from theorem-31
  (abstract doubling step), theorem-30 (exponential
  Cauchy), theorem-40 (factorial), theorem-41
  (triangular), theorem-42 (square) and theorem-43
  (Fibonacci): no power-of-two file existed in lean/.
  Facts pinned here: positivity (never 0), the strict
  step with gap exactly pow2 n itself, monotonicity,
  n < pow2 n, exponent addition
  pow2 (m + n) = pow2 m * pow2 n, and unbounded gaps.

  The boundary: the step gap equals the current value,
  so the sequence outruns every linear bound (n itself
  is always below pow2 n) yet it is not additive
  (pow2 (2 + 2) = 16, but pow2 2 + pow2 2 = 8):
  exponents compose by multiplication, not addition.
  Values skip the odd numbers 3 and 5 outright, and
  jump from pow2 2 = 4 to pow2 3 = 8.  Classical prior
  art.  Condition 8: no novelty claim.  Core Lean
  only: no Mathlib, no sorry.
-/

namespace Theorem44

/-- Powers of two, defined from scratch. -/
def pow2 : Nat -> Nat
  | 0 => 1
  | n + 1 => 2 * pow2 n

theorem pow2_zero : pow2 0 = 1 := rfl

theorem pow2_one : pow2 1 = 2 := rfl

theorem pow2_two : pow2 2 = 4 := rfl

theorem pow2_three : pow2 3 = 8 := rfl

theorem pow2_succ (n : Nat) : pow2 (n + 1) = 2 * pow2 n := rfl

/-- Doubling is adding the value to itself. -/
theorem pow2_succ_eq_add_self (n : Nat) :
    pow2 (n + 1) = pow2 n + pow2 n := by
  rw [pow2_succ]; omega

/-- Every power of two is positive. -/
theorem pow2_pos (n : Nat) : 0 < pow2 n := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 0 < pow2 (n + 1)
    rw [pow2_succ]; omega

/-- Zero is never hit. -/
theorem pow2_ne_zero (n : Nat) : pow2 n ≠ 0 := by
  have h := pow2_pos n; omega

/-- Every step is strict. -/
theorem pow2_strict_step (n : Nat) : pow2 n < pow2 (n + 1) := by
  rw [pow2_succ]
  have h := pow2_pos n; omega

/-- The step gap is exactly the current value. -/
theorem pow2_gap (n : Nat) : pow2 (n + 1) - pow2 n = pow2 n := by
  rw [pow2_succ]; omega

/-- Monotone step: consecutive values never decrease. -/
theorem pow2_mono_step (n : Nat) : pow2 n <= pow2 (n + 1) := by
  have h := pow2_strict_step n; omega

/-- Adding to the exponent never decreases the value. -/
theorem pow2_mono_add (m k : Nat) : pow2 m <= pow2 (m + k) := by
  induction k with
  | zero =>
    rw [Nat.add_zero]
    exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := pow2_mono_step (m + k); omega

/-- Monotonicity in the exponent. -/
theorem pow2_mono {m n : Nat} (h : m <= n) : pow2 m <= pow2 n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact pow2_mono_add m k

/-- The exponent is always below its power of two. -/
theorem lt_pow2 (n : Nat) : n < pow2 n := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 1 < pow2 (n + 1)
    rw [pow2_succ]
    have h := pow2_pos n; omega

/-- Exponents add by multiplying values. -/
theorem pow2_add (m n : Nat) :
    pow2 (m + n) = pow2 m * pow2 n := by
  induction n with
  | zero => rw [Nat.add_zero, pow2_zero, Nat.mul_one]
  | succ n ih =>
    rw [show m + (n + 1) = (m + n) + 1 from by omega,
      pow2_succ, ih, pow2_succ,
      ← Nat.mul_assoc (pow2 m) 2 (pow2 n),
      Nat.mul_comm (pow2 m) 2,
      Nat.mul_assoc 2 (pow2 m) (pow2 n)]

/-- Every value past the first is even. -/
theorem pow2_succ_even (n : Nat) :
    ∃ k, pow2 (n + 1) = 2 * k :=
  ⟨pow2 n, pow2_succ n⟩

/-- The odd number 3 is skipped. -/
theorem pow2_ne_three (n : Nat) : pow2 n ≠ 3 := by
  cases n with
  | zero => decide
  | succ n => show pow2 (n + 1) ≠ 3; rw [pow2_succ]; omega

/-- The odd number 5 is skipped. -/
theorem pow2_ne_five (n : Nat) : pow2 n ≠ 5 := by
  cases n with
  | zero => decide
  | succ n => show pow2 (n + 1) ≠ 5; rw [pow2_succ]; omega

/-- Boundary: not additive.  Exponents compose by
    multiplication (pow2_add), not by adding values. -/
theorem pow2_not_additive :
    pow2 (2 + 2) ≠ pow2 2 + pow2 2 := by decide

/-- The step gaps grow without bound. -/
theorem pow2_gaps_unbounded (b : Nat) :
    ∃ n, b < pow2 (n + 1) - pow2 n := by
  refine ⟨b, ?_⟩
  rw [pow2_gap]
  exact lt_pow2 b

end Theorem44
