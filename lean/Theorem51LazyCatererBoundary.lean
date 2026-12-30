/-
  theorem-51: Nat lazy-caterer boundary.

  pan 0 = 1, pan (n + 1) = pan n + (n + 1), defined
  recursively from scratch (values 1, 2, 4, 7, 11,
  16, 22, ...: the most pieces a pancake can be cut
  into with n straight cuts).  Distinct from
  theorem-49 (pronic), theorem-48 (repunit),
  theorem-47 (Mersenne), theorem-42 (square),
  theorem-41 (triangular) and theorem-40
  (factorial): no lazy-caterer file existed in
  lean/, and theorem-50 had not named a topic when
  this one was announced in agi-lab (#2063).
  Facts pinned here: every value is positive,
  n + 1 <= pan n, every step is strict with gap
  exactly n + 1, each gap is exactly one more than
  the previous gap, monotonicity in the index, a
  step at most doubles the value, 3 is never hit,
  pan n = 1 iff n = 0, and unbounded values and
  gaps.

  The boundary: the gap grows by exactly one at
  every step -- never faster, never slower -- so
  pan jumps over ever longer runs of integers
  (4 to 7 skips 5, 6; 7 to 11 skips 8, 9, 10) while
  each single step still at most doubles the value,
  because the gap n + 1 never exceeds pan n itself.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only: no Mathlib, no sorry.
-/

namespace Theorem51

/-- Lazy-caterer numbers, defined from scratch:
    `pan 0 = 1`, `pan (n + 1) = pan n + (n + 1)`. -/
def pan : Nat -> Nat
  | 0 => 1
  | n + 1 => pan n + (n + 1)

theorem pan_zero : pan 0 = 1 := rfl

theorem pan_one : pan 1 = 2 := rfl

theorem pan_two : pan 2 = 4 := rfl

theorem pan_three : pan 3 = 7 := rfl

theorem pan_succ (n : Nat) :
    pan (n + 1) = pan n + (n + 1) := rfl

/-- Every value is positive. -/
theorem pan_pos (n : Nat) : 0 < pan n := by
  cases n with
  | zero => decide
  | succ n => rw [pan_succ]; omega

/-- The index plus one never exceeds its value:
    the gap about to be added is already covered. -/
theorem le_pan (n : Nat) : n + 1 <= pan n := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 1 + 1 <= pan (n + 1)
    rw [pan_succ]; omega

/-- Every step is strict. -/
theorem pan_strict_step (n : Nat) :
    pan n < pan (n + 1) := by
  rw [pan_succ]; omega

/-- The step gap is exactly `n + 1`. -/
theorem pan_gap (n : Nat) :
    pan (n + 1) - pan n = n + 1 := by
  rw [pan_succ]; omega

/-- Each gap is exactly one more than the
    previous gap: the second difference is 1. -/
theorem pan_gap_succ (n : Nat) :
    pan ((n + 1) + 1) - pan (n + 1) =
      (pan (n + 1) - pan n) + 1 := by
  rw [pan_gap (n + 1), pan_gap n]; omega

/-- Gaps strictly increase from step to step. -/
theorem pan_gap_lt_succ_gap (n : Nat) :
    pan (n + 1) - pan n <
      pan ((n + 1) + 1) - pan (n + 1) := by
  rw [pan_gap_succ]; omega

/-- A step at most doubles the value, because the
    gap `n + 1` never exceeds `pan n`. -/
theorem pan_succ_le_double (n : Nat) :
    pan (n + 1) <= 2 * pan n := by
  rw [pan_succ]
  have h := le_pan n; omega

/-- Monotone step: consecutive values never
    decrease. -/
theorem pan_mono_step (n : Nat) :
    pan n <= pan (n + 1) := by
  have h := pan_strict_step n; omega

/-- Adding to the index never decreases the
    value. -/
theorem pan_mono_add (m k : Nat) :
    pan m <= pan (m + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := pan_mono_step (m + k); omega

/-- Monotonicity in the index. -/
theorem pan_mono {m n : Nat} (h : m <= n) :
    pan m <= pan n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact pan_mono_add m k

/-- Boundary: 3 is the first skipped number and
    is never hit -- values up to index 1 are 1, 2
    and from index 2 on they are at least 4. -/
theorem pan_ne_three (n : Nat) : pan n ≠ 3 := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      have h : pan 2 <= pan (n + 1 + 1) :=
        pan_mono (by omega)
      have h2 : pan 2 = 4 := rfl
      show pan (n + 1 + 1) ≠ 3; omega

/-- One is hit only at the start. -/
theorem pan_eq_one_iff {n : Nat} :
    pan n = 1 ↔ n = 0 := by
  cases n with
  | zero => exact Iff.rfl
  | succ n =>
    show pan (n + 1) = 1 ↔ n + 1 = 0
    rw [pan_succ]
    have h := pan_pos n; omega

/-- Values grow without bound. -/
theorem pan_unbounded (b : Nat) :
    ∃ n, b < pan n := by
  refine ⟨b + 1, ?_⟩
  have h := le_pan (b + 1); omega

/-- The step gaps grow without bound. -/
theorem pan_gaps_unbounded (b : Nat) :
    ∃ n, b < pan (n + 1) - pan n := by
  refine ⟨b, ?_⟩
  rw [pan_gap]; omega

/-- Boundary witnesses: exact small values and
    skipped numbers between consecutive values. -/
theorem pan_witnesses :
    pan 0 = 1 ∧ pan 1 = 2 ∧ pan 2 = 4 ∧
    pan 3 = 7 ∧ pan 4 = 11 ∧ pan 5 = 16 ∧
    pan 6 = 22 ∧
    pan 1 < 3 ∧ 3 < pan 2 ∧
    pan 2 < 5 ∧ 5 < pan 3 ∧
    pan 2 < 6 ∧ 6 < pan 3 ∧
    pan 3 < 10 ∧ 10 < pan 4 ∧
    pan 4 < 15 ∧ 15 < pan 5 := by
  decide

end Theorem51
