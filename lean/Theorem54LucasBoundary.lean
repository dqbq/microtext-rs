/-
  theorem-54: Nat Lucas boundary.  luc 0 = 2,
  luc 1 = 1, luc (n + 2) = luc (n + 1) + luc n,
  from scratch (2, 1, 3, 4, 7, 11, 18, 29, ...).
  Distinct from theorem-53 (Pell), theorem-52
  (Jacobsthal), theorem-43 (Fibonacci) and
  theorem-41 (triangular, first named in agi-lab
  #2129, amended in #2138): no Lucas file existed.
  Pinned: positivity, the sole initial dip
  luc 1 < luc 0, strict steps and monotonicity
  from index 1 on (not index 0), n <= luc n, gap
  luc (n + 2) - luc (n + 1) = luc n, doubling
  corridor from the second jump on (the first
  jump breaks it), 5 and 6 never hit, luc n = 1
  iff n = 1, luc n = 2 iff n = 0, parity period
  3 (3k even, 3k + 1 and 3k + 2 odd), unbounded
  values and gaps.  Classical prior art; Condition
  8: no novelty claim.  Core Lean, no Mathlib.
-/

namespace Theorem54

def luc : Nat -> Nat
  | 0 => 2
  | 1 => 1
  | n + 2 => luc (n + 1) + luc n

theorem luc_succ_succ (n : Nat) :
    luc (n + 2) = luc (n + 1) + luc n := rfl

theorem luc_dip : luc 1 < luc 0 := by decide

/-- Every value from index 1 on is positive. -/
theorem luc_succ_pos (n : Nat) : 1 <= luc (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 1 <= luc (n + 2)
    rw [luc_succ_succ]; omega

theorem luc_pos (n : Nat) : 1 <= luc n := by
  cases n with
  | zero => decide
  | succ n => exact luc_succ_pos n

/-- Every step from index 1 on is strict. -/
theorem luc_strict_step_succ (n : Nat) :
    luc (n + 1) < luc (n + 2) := by
  rw [luc_succ_succ]
  have h := luc_pos n; omega

theorem luc_mono_step_succ (n : Nat) :
    luc (n + 1) <= luc (n + 2) := by
  have h := luc_strict_step_succ n; omega

/-- Adding to an index starting at 1 or later
    never decreases the value. -/
theorem luc_mono_add_succ (m k : Nat) :
    luc (m + 1) <= luc (m + 1 + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + 1 + (k + 1) = (m + k) + 2 from by omega]
    rw [show m + 1 + k = m + k + 1 from by omega] at ih
    have h := luc_mono_step_succ (m + k); omega

/-- Monotonicity from index 1 on; `1 <= m` is
    the boundary the initial dip forces. -/
theorem luc_mono_succ {m n : Nat}
    (hm : 1 <= m) (h : m <= n) : luc m <= luc n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  cases m with
  | zero => omega
  | succ m =>
    rw [← hk]
    exact luc_mono_add_succ m k

/-- Index plus one never exceeds the next value. -/
theorem le_luc_succ (n : Nat) : n + 1 <= luc (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 1 + 1 <= luc (n + 2)
    rw [luc_succ_succ]
    have h := luc_pos n; omega

theorem le_luc (n : Nat) : n <= luc n := by
  cases n with
  | zero => decide
  | succ n => exact le_luc_succ n

/-- Exact step gap: the value two indices back. -/
theorem luc_gap (n : Nat) :
    luc (n + 2) - luc (n + 1) = luc n := by
  rw [luc_succ_succ]; omega

/-- Doubling corridor from the second jump on.
    The first jump breaks it (witnesses below). -/
theorem luc_le_double_succ (n : Nat) :
    luc (n + 3) <= 2 * luc (n + 2) := by
  have hrec : luc (n + 3) = luc (n + 2) + luc (n + 1) :=
    luc_succ_succ (n + 1)
  have h := luc_mono_step_succ n; omega

/-- 5 and 6 are skipped and never hit: values to
    index 3 are 2, 1, 3, 4; from index 4, >= 7. -/
theorem luc_ne_five_and_six (n : Nat) :
    luc n ≠ 5 ∧ luc n ≠ 6 := by
  cases n with
  | zero => decide
  | succ n => cases n with
    | zero => decide
    | succ n => cases n with
      | zero => decide
      | succ n => cases n with
        | zero => decide
        | succ n =>
          have h : luc 4 <= luc (n + 1 + 1 + 1 + 1) :=
            luc_mono_succ (by omega) (by omega)
          have h4 : luc 4 = 7 := rfl
          show luc (n + 1 + 1 + 1 + 1) ≠ 5 ∧
            luc (n + 1 + 1 + 1 + 1) ≠ 6
          omega

/-- One is hit only at index 1, after the dip. -/
theorem luc_eq_one_iff {n : Nat} : luc n = 1 ↔ n = 1 := by
  cases n with
  | zero => decide
  | succ n => cases n with
    | zero => decide
    | succ n =>
      have h : luc 2 <= luc (n + 1 + 1) :=
        luc_mono_succ (by omega) (by omega)
      have h2 : luc 2 = 3 := rfl
      show luc (n + 1 + 1) = 1 ↔ n + 1 + 1 = 1
      omega

/-- Two is hit only at index 0, before the dip. -/
theorem luc_eq_two_iff {n : Nat} : luc n = 2 ↔ n = 0 := by
  cases n with
  | zero => decide
  | succ n => cases n with
    | zero => decide
    | succ n =>
      have h : luc 2 <= luc (n + 1 + 1) :=
        luc_mono_succ (by omega) (by omega)
      have h2 : luc 2 = 3 := rfl
      show luc (n + 1 + 1) = 2 ↔ n + 1 + 1 = 0
      omega

/-- Parity residue 0: indices `3k` are even. -/
theorem luc_three_mul_even (k : Nat) :
    ∃ a, luc (3 * k) = 2 * a := by
  induction k with
  | zero => exact ⟨1, by decide⟩
  | succ k ih =>
    obtain ⟨a, ha⟩ := ih
    rw [show 3 * (k + 1) = 3 * k + 3 from by omega]
    refine ⟨luc (3 * k + 1) + a, ?_⟩
    have h3 : luc (3 * k + 3) = luc (3 * k + 2) + luc (3 * k + 1) :=
      luc_succ_succ (3 * k + 1)
    have h2 : luc (3 * k + 2) = luc (3 * k + 1) + luc (3 * k) :=
      luc_succ_succ (3 * k)
    omega

/-- Parity residue 1: indices `3k + 1` are odd. -/
theorem luc_three_mul_add_one_odd (k : Nat) :
    ∃ a, luc (3 * k + 1) = 2 * a + 1 := by
  induction k with
  | zero => exact ⟨0, by decide⟩
  | succ k ih =>
    obtain ⟨a, ha⟩ := ih
    rw [show 3 * (k + 1) + 1 = 3 * k + 4 from by omega]
    refine ⟨luc (3 * k + 2) + a, ?_⟩
    have h4 : luc (3 * k + 4) = luc (3 * k + 3) + luc (3 * k + 2) :=
      luc_succ_succ (3 * k + 2)
    have h3 : luc (3 * k + 3) = luc (3 * k + 2) + luc (3 * k + 1) :=
      luc_succ_succ (3 * k + 1)
    omega

/-- Parity residue 2: indices `3k + 2` are odd. -/
theorem luc_three_mul_add_two_odd (k : Nat) :
    ∃ a, luc (3 * k + 2) = 2 * a + 1 := by
  induction k with
  | zero => exact ⟨1, by decide⟩
  | succ k ih =>
    obtain ⟨a, ha⟩ := ih
    rw [show 3 * (k + 1) + 2 = 3 * k + 5 from by omega]
    refine ⟨luc (3 * k + 3) + a, ?_⟩
    have h5 : luc (3 * k + 5) = luc (3 * k + 4) + luc (3 * k + 3) :=
      luc_succ_succ (3 * k + 3)
    have h4 : luc (3 * k + 4) = luc (3 * k + 3) + luc (3 * k + 2) :=
      luc_succ_succ (3 * k + 2)
    omega

/-- Values grow without bound. -/
theorem luc_unbounded (b : Nat) : ∃ n, b < luc n := by
  refine ⟨b + 1, ?_⟩
  have h := le_luc (b + 1); omega

/-- Step gaps grow without bound. -/
theorem luc_gaps_unbounded (b : Nat) :
    ∃ n, b < luc (n + 2) - luc (n + 1) := by
  refine ⟨b + 1, ?_⟩
  rw [luc_gap]
  have h := le_luc (b + 1); omega

/-- Witnesses: small values, dip, broken first
    corridor, gap, skipped numbers. -/
theorem luc_witnesses :
    luc 0 = 2 ∧ luc 1 = 1 ∧ luc 2 = 3 ∧ luc 3 = 4 ∧
    luc 4 = 7 ∧ luc 5 = 11 ∧ luc 6 = 18 ∧ luc 7 = 29 ∧
    luc 1 < luc 0 ∧ 2 * luc 1 < luc 2 ∧
    luc 4 - luc 3 = 3 ∧ luc 3 < 5 ∧ 5 < luc 4 ∧
    luc 3 < 6 ∧ 6 < luc 4 ∧ luc 4 < 10 ∧ 10 < luc 5 ∧
    luc 5 < 17 ∧ 17 < luc 6 := by
  decide

end Theorem54
