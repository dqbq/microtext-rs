/-
  theorem-50: Nat cube boundary.

  cu n = n * n * n, defined from scratch (values
  0, 1, 8, 27, 64, ...).  Distinct from theorem-49
  (pronic), theorem-48 (repunit), theorem-47
  (Mersenne), theorem-44 (pow2), theorem-43
  (Fibonacci), theorem-42 (square), theorem-41
  (triangular) and theorem-40 (factorial): no cube
  file existed in lean/.  Facts pinned here: the
  step gap is exactly 3 * (n * n) + 3 * n + 1,
  every step is strict, monotonicity in the index,
  n <= cu n, cu n = 0 iff n = 0, the values 2 and
  7 are skipped, no cube lies strictly between
  consecutive cubes, and unbounded values and gaps.

  The boundary: the gap itself is one more than a
  multiple of three in the square term and grows
  past every bound, so cu jumps over ever longer
  runs of integers (1 to 8 skips 2..7; 8 to 27
  skips 9..26) while landing only on cubes.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only: no Mathlib, no sorry.
-/

namespace Theorem50

/-- Cubes, defined from scratch: `cu n = n * n * n`. -/
def cu (n : Nat) : Nat := n * n * n

theorem cu_zero : cu 0 = 0 := rfl

theorem cu_one : cu 1 = 1 := rfl

theorem cu_two : cu 2 = 8 := rfl

theorem cu_three : cu 3 = 27 := rfl

/-- The step gap is exactly `3 * (n * n) + 3 * n + 1`. -/
theorem cu_succ (n : Nat) :
    cu (n + 1) = cu n + (3 * (n * n) + 3 * n + 1) := by
  have hsq : (n + 1) * (n + 1) = n * n + 2 * n + 1 := by
    rw [Nat.mul_succ, Nat.succ_mul]; omega
  unfold cu
  have h1 : (n + 1) * (n + 1) * (n + 1) =
      ((n + 1) * (n + 1)) * n + (n + 1) * (n + 1) :=
    Nat.mul_succ _ _
  rw [h1, hsq]
  have h2 : (n * n + 2 * n + 1) * n =
      (n * n) * n + (2 * n) * n + 1 * n := by
    rw [Nat.add_mul, Nat.add_mul]
  rw [h2]
  have h3 : (2 * n) * n = 2 * (n * n) :=
    Nat.mul_assoc 2 n n
  have h4 : 1 * n = n := Nat.one_mul n
  rw [h3, h4]; omega

/-- The step gap, as a difference. -/
theorem cu_gap (n : Nat) :
    cu (n + 1) - cu n = 3 * (n * n) + 3 * n + 1 := by
  rw [cu_succ]; omega

/-- Every step is strict. -/
theorem cu_strict_step (n : Nat) :
    cu n < cu (n + 1) := by
  rw [cu_succ]; omega

/-- Monotone step: consecutive values never
    decrease. -/
theorem cu_mono_step (n : Nat) :
    cu n <= cu (n + 1) := by
  have h := cu_strict_step n; omega

/-- Adding to the index never decreases the
    value. -/
theorem cu_mono_add (m k : Nat) :
    cu m <= cu (m + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := cu_mono_step (m + k); omega

/-- Monotonicity in the index. -/
theorem cu_mono {m n : Nat} (h : m <= n) :
    cu m <= cu n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact cu_mono_add m k

/-- The index never exceeds its cube. -/
theorem le_cu (n : Nat) : n <= cu n := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 1 <= cu (n + 1)
    rw [cu_succ]; omega

theorem cu_pos_of_pos {n : Nat} (h : 0 < n) :
    0 < cu n := by
  have h2 := le_cu n; omega

/-- Zero is hit only at the start. -/
theorem cu_eq_zero_iff {n : Nat} :
    cu n = 0 ↔ n = 0 := by
  cases n with
  | zero => exact Iff.rfl
  | succ n =>
    show cu (n + 1) = 0 ↔ n + 1 = 0
    rw [cu_succ]; omega

/-- Boundary: 2 is skipped, since cu jumps from
    cu 1 = 1 to cu 2 = 8 and never decreases. -/
theorem cu_ne_two (n : Nat) : cu n ≠ 2 := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      have h : cu 2 <= cu (n + 1 + 1) :=
        cu_mono (by omega)
      rw [cu_two] at h
      show cu (n + 1 + 1) ≠ 2; omega

/-- Boundary: 7 is skipped for the same reason. -/
theorem cu_ne_seven (n : Nat) : cu n ≠ 7 := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      have h : cu 2 <= cu (n + 1 + 1) :=
        cu_mono (by omega)
      rw [cu_two] at h
      show cu (n + 1 + 1) ≠ 7; omega

/-- No cube lies strictly between consecutive
    cubes. -/
theorem no_cu_between {n m : Nat} :
    ¬ (cu n < cu m ∧ cu m < cu (n + 1)) := by
  intro h
  by_cases hmn : m <= n
  · have hle := cu_mono hmn; omega
  · by_cases h2 : n + 1 <= m
    · have hle := cu_mono h2; omega
    · omega

/-- Values grow without bound. -/
theorem cu_unbounded (b : Nat) :
    ∃ n, b < cu n := by
  refine ⟨b + 1, ?_⟩
  have h := le_cu (b + 1); omega

/-- The step gaps grow without bound. -/
theorem cu_gaps_unbounded (b : Nat) :
    ∃ n, b < cu (n + 1) - cu n := by
  refine ⟨b, ?_⟩
  rw [cu_gap]; omega

/-- Boundary witnesses: exact small values, the
    gap at 2, and skipped numbers between
    consecutive values. -/
theorem cu_witnesses :
    cu 0 = 0 ∧ cu 1 = 1 ∧ cu 2 = 8 ∧
    cu 3 = 27 ∧ cu 4 = 64 ∧
    cu 3 - cu 2 = 19 ∧
    cu 1 < 2 ∧ 2 < cu 2 ∧
    cu 1 < 7 ∧ 7 < cu 2 ∧
    cu 2 < 9 ∧ 9 < cu 3 ∧
    cu 2 < 26 ∧ 26 < cu 3 := by
  decide

end Theorem50
