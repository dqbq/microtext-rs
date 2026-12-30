/-
  theorem-47: Nat Mersenne-number boundary.

  mer 0 = 0, mer (n + 1) = 2 * mer n + 1, defined
  recursively from scratch (values 0, 1, 3, 7, 15,
  ...).  Distinct from theorem-44 (pow2),
  theorem-45 (countdown), theorem-43 (Fibonacci),
  theorem-42 (square), theorem-41 (triangular) and
  theorem-40 (factorial): no Mersenne file existed
  in lean/.  Facts pinned here: the shifted value
  mer n + 1 exactly doubles each step, n <= mer n,
  every step is strict with gap exactly mer n + 1,
  monotonicity in the index, every value past the
  first is odd (so no positive even number is ever
  hit), mer n = 0 iff n = 0, and unbounded values
  and gaps.

  The boundary: mer n + 1 doubles, so mer itself
  almost doubles but always falls one short of
  doubling the shifted value, and the step gap
  mer n + 1 grows past every bound while every
  even number from 2 on is skipped outright
  (mer jumps 1 to 3 to 7, never landing on 2, 4
  or 6).  Classical prior art.  Condition 8: no
  novelty claim.  Core Lean only: no Mathlib, no
  sorry.
-/

namespace Theorem47

/-- Mersenne numbers, defined from scratch:
    `mer 0 = 0`, `mer (n + 1) = 2 * mer n + 1`. -/
def mer : Nat -> Nat
  | 0 => 0
  | n + 1 => 2 * mer n + 1

theorem mer_zero : mer 0 = 0 := rfl

theorem mer_one : mer 1 = 1 := rfl

theorem mer_two : mer 2 = 3 := rfl

theorem mer_three : mer 3 = 7 := rfl

theorem mer_succ (n : Nat) :
    mer (n + 1) = 2 * mer n + 1 := rfl

/-- Each step adds the current value plus one. -/
theorem mer_succ_eq_add (n : Nat) :
    mer (n + 1) = mer n + (mer n + 1) := by
  rw [mer_succ]; omega

/-- The shifted value `mer n + 1` exactly doubles
    at every step. -/
theorem mer_add_one_succ (n : Nat) :
    mer (n + 1) + 1 = 2 * (mer n + 1) := by
  rw [mer_succ]; omega

/-- The index never exceeds its Mersenne number. -/
theorem le_mer (n : Nat) : n <= mer n := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 1 <= mer (n + 1)
    rw [mer_succ]; omega

/-- Every step is strict. -/
theorem mer_strict_step (n : Nat) :
    mer n < mer (n + 1) := by
  rw [mer_succ]; omega

/-- The step gap is exactly `mer n + 1`. -/
theorem mer_gap (n : Nat) :
    mer (n + 1) - mer n = mer n + 1 := by
  rw [mer_succ]; omega

/-- Monotone step: consecutive values never
    decrease. -/
theorem mer_mono_step (n : Nat) :
    mer n <= mer (n + 1) := by
  have h := mer_strict_step n; omega

/-- Adding to the index never decreases the
    value. -/
theorem mer_mono_add (m k : Nat) :
    mer m <= mer (m + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := mer_mono_step (m + k); omega

/-- Monotonicity in the index. -/
theorem mer_mono {m n : Nat} (h : m <= n) :
    mer m <= mer n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact mer_mono_add m k

/-- Every value past the first is odd. -/
theorem mer_succ_odd (n : Nat) :
    ∃ k, mer (n + 1) = 2 * k + 1 :=
  ⟨mer n, mer_succ n⟩

/-- Boundary: no value past the first is even, so
    every positive even number is skipped. -/
theorem mer_succ_ne_even (n k : Nat) :
    mer (n + 1) ≠ 2 * k := by
  rw [mer_succ]; omega

/-- The even numbers 2, 4 and 6 are skipped. -/
theorem mer_ne_two (n : Nat) : mer n ≠ 2 := by
  cases n with
  | zero => decide
  | succ n =>
    show mer (n + 1) ≠ 2; rw [mer_succ]; omega

theorem mer_ne_four (n : Nat) : mer n ≠ 4 := by
  cases n with
  | zero => decide
  | succ n =>
    show mer (n + 1) ≠ 4; rw [mer_succ]; omega

theorem mer_ne_six (n : Nat) : mer n ≠ 6 := by
  cases n with
  | zero => decide
  | succ n =>
    show mer (n + 1) ≠ 6; rw [mer_succ]; omega

/-- Zero is hit only at the start. -/
theorem mer_eq_zero_iff {n : Nat} :
    mer n = 0 ↔ n = 0 := by
  cases n with
  | zero => exact Iff.rfl
  | succ n =>
    show mer (n + 1) = 0 ↔ n + 1 = 0
    rw [mer_succ]; omega

/-- Values grow without bound. -/
theorem mer_unbounded (b : Nat) :
    ∃ n, b < mer n := by
  refine ⟨b + 1, ?_⟩
  have h := le_mer (b + 1); omega

/-- The step gaps grow without bound. -/
theorem mer_gaps_unbounded (b : Nat) :
    ∃ n, b < mer (n + 1) - mer n := by
  refine ⟨b, ?_⟩
  rw [mer_gap]
  have h := le_mer b; omega

/-- Boundary witnesses: exact small values, the
    doubling of the shifted value, and the skipped
    evens between consecutive values. -/
theorem mer_witnesses :
    mer 0 = 0 ∧ mer 1 = 1 ∧ mer 2 = 3 ∧
    mer 3 = 7 ∧ mer 4 = 15 ∧ mer 5 = 31 ∧
    mer 4 + 1 = 2 * (mer 3 + 1) ∧
    mer 2 < 4 ∧ 4 < mer 3 ∧
    mer 3 < 14 ∧ 14 < mer 4 := by
  decide

end Theorem47
