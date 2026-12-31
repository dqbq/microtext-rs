/-
  theorem-161: Nat Tetranacci boundary.

  t 0 = 0, t 1 = 0, t 2 = 0, t 3 = 1,
  t (n + 4) = t (n + 3) + t (n + 2) + t (n + 1)
    + t n,
  defined recursively from scratch (values 0, 0,
  0, 1, 1, 2, 4, 8, 15, 29, 56, 108, ...).
  Distinct from Theorem43 (Fibonacci),
  Theorem55 (Tribonacci), Theorem56 (Padovan),
  Theorem84 (Perrin), Theorem151 (Leonardo) and
  Theorem154 (Pell-Lucas): no Tetranacci file
  existed in lean/ (absence verified by grep on
  a fresh clone at 102f2f5, tetranacci /
  Theorem155 / theorem-161 = 0 hits in lean/
  and .github/).  Facts pinned here: the
  recurrence, positivity from index 3, monotone
  steps everywhere, the flat starts 0, 0, 0 and
  1, 1 (so the first steps are not strict and t
  is not injective), every step from index 4 on
  is strict, the exact gap
  t (n + 4) - t (n + 3)
    = t (n + 2) + t (n + 1) + t n,
  the corridor t (n + 4) <= 4 * t (n + 3),
  n + 1 <= t (n + 4), 3, 5, 6 and 7 never hit,
  0 hit exactly at indices 0, 1 and 2, 1 hit
  exactly at indices 3 and 4, and unbounded
  values and gaps.

  The boundary: remembering four terms instead
  of two or three still starts flat twice and
  still skips values (3 between 2 and 4; 5, 6
  and 7 between 4 and 8), while no step more
  than quadruples the value before it.
  Classical prior art.  Condition 8: no novelty
  claim, no AGI claim.  Core Lean only: no
  imports, no Mathlib, no sorry.
-/

namespace Theorem155

/-- Tetranacci numbers, defined from scratch:
    `t 0 = 0`, `t 1 = 0`, `t 2 = 0`, `t 3 = 1`,
    then the sum of the previous four. -/
def t : Nat -> Nat
  | 0 => 0
  | 1 => 0
  | 2 => 0
  | 3 => 1
  | n + 4 => t (n + 3) + t (n + 2) + t (n + 1) + t n

theorem t_zero : t 0 = 0 := rfl

theorem t_one : t 1 = 0 := rfl

theorem t_two : t 2 = 0 := rfl

theorem t_three : t 3 = 1 := rfl

theorem t_four : t 4 = 1 := rfl

theorem t_five : t 5 = 2 := rfl

theorem t_six : t 6 = 4 := rfl

theorem t_seven : t 7 = 8 := rfl

theorem t_eight : t 8 = 15 := rfl

theorem t_nine : t 9 = 29 := rfl

theorem t_ten : t 10 = 56 := rfl

theorem t_eleven : t 11 = 108 := rfl

theorem t_add_four (n : Nat) :
    t (n + 4) =
      t (n + 3) + t (n + 2) + t (n + 1) + t n := rfl

/-- Every value from index 3 on is positive. -/
theorem t_add_three_pos (n : Nat) :
    1 <= t (n + 3) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 1 <= t (n + 4)
    rw [t_add_four]
    omega

/-- Monotone step: consecutive values never
    decrease, flat starts included. -/
theorem t_mono_step (n : Nat) :
    t n <= t (n + 1) := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      cases n with
      | zero => decide
      | succ n =>
        show t (n + 3) <= t (n + 4)
        rw [t_add_four]
        omega

/-- Adding to the index never decreases the
    value. -/
theorem t_mono_add (m k : Nat) :
    t m <= t (m + k) := by
  induction k with
  | zero =>
    show t m <= t m
    omega
  | succ k ih =>
    have hstep := t_mono_step (m + k)
    have heq : t (m + (k + 1)) = t (m + k + 1) := rfl
    omega

/-- The flat starts: `t` repeats 0 three times
    and 1 twice. -/
theorem t_repeats : t 0 = t 1 ∧ t 1 = t 2 ∧
    t 3 = t 4 := by
  decide

/-- The first steps are not strict. -/
theorem t_first_steps_not_strict :
    ¬ (∀ n, t n < t (n + 1)) := by
  intro h
  exact (by decide : ¬ t 0 < t 1) (h 0)

/-- `t` is not injective: indices 0 and 1 share
    the value 0. -/
theorem t_not_injective :
    ¬ Function.Injective t := by
  intro h
  have heq : t 0 = t 1 := rfl
  have h01 := h heq
  omega

/-- Every step from index 4 on is strict: the
    added history terms include the positive
    `t (n + 3)`. -/
theorem t_strict_step (n : Nat) :
    t (n + 4) < t (n + 5) := by
  show t (n + 4) < t ((n + 1) + 4)
  rw [t_add_four (n + 1)]
  have heq : t (n + 1 + 3) = t (n + 4) := rfl
  have heq2 : t (n + 1 + 2) = t (n + 3) := rfl
  have hpos := t_add_three_pos n
  omega

/-- The exact step gap from index 3 on is the
    sum of the three older history terms. -/
theorem t_gap (n : Nat) :
    t (n + 4) - t (n + 3) =
      t (n + 2) + t (n + 1) + t n := by
  rw [t_add_four]
  omega

/-- The exact step gap from index 4 on. -/
theorem t_gap_succ (n : Nat) :
    t (n + 5) - t (n + 4) =
      t (n + 3) + t (n + 2) + t (n + 1) := by
  show t ((n + 1) + 4) - t (n + 4) =
    t (n + 3) + t (n + 2) + t (n + 1)
  rw [t_add_four (n + 1)]
  have heq : t (n + 1 + 3) = t (n + 4) := rfl
  have heq2 : t (n + 1 + 2) = t (n + 3) := rfl
  have heq3 : t (n + 1 + 1) = t (n + 2) := rfl
  omega

/-- Corridor: no step more than quadruples the
    value before it, since every history term
    is at most `t (n + 3)`. -/
theorem t_corridor (n : Nat) :
    t (n + 4) <= 4 * t (n + 3) := by
  rw [t_add_four]
  have h1 := t_mono_step n
  have h2 := t_mono_step (n + 1)
  have h3 := t_mono_step (n + 2)
  have heq : t (n + 1 + 1) = t (n + 2) := rfl
  have heq2 : t (n + 2 + 1) = t (n + 3) := rfl
  omega

/-- `t` from index 4 on dominates the identity
    shifted by one: `n + 1 <= t (n + 4)`. -/
theorem t_ge (n : Nat) :
    n + 1 <= t (n + 4) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 2 <= t (n + 5)
    have hstrict := t_strict_step n
    omega

/-- Values grow without bound. -/
theorem t_unbounded (b : Nat) :
    ∃ n, b < t n := by
  refine ⟨b + 4, ?_⟩
  have h := t_ge b
  omega

/-- The step gaps grow without bound: no
    constant step and no eventual period can
    describe `t`. -/
theorem t_gaps_unbounded (b : Nat) :
    ∃ n, b < t (n + 5) - t (n + 4) := by
  refine ⟨b + 1, ?_⟩
  rw [t_gap_succ]
  have h := t_ge b
  have heq : t (b + 1 + 3) = t (b + 4) := rfl
  omega

/-- 3 is never hit: it falls between `t 5 = 2`
    and `t 6 = 4`, and `t` never decreases. -/
theorem t_ne_three (n : Nat) : t n ≠ 3 := by
  intro h
  by_cases hn : n <= 5
  · have hle := t_mono_add n (5 - n)
    rw [show n + (5 - n) = 5 by omega] at hle
    have h5 : t 5 = 2 := rfl
    omega
  · have hle := t_mono_add 6 (n - 6)
    rw [show 6 + (n - 6) = n by omega] at hle
    have h6 : t 6 = 4 := rfl
    omega

/-- 5, 6 and 7 are never hit: they fall between
    `t 6 = 4` and `t 7 = 8`. -/
theorem t_ne_five_six_seven (n : Nat) :
    t n ≠ 5 ∧ t n ≠ 6 ∧ t n ≠ 7 := by
  by_cases hn : n <= 6
  · have hle := t_mono_add n (6 - n)
    rw [show n + (6 - n) = 6 by omega] at hle
    have h6 : t 6 = 4 := rfl
    omega
  · have hle := t_mono_add 7 (n - 7)
    rw [show 7 + (n - 7) = n by omega] at hle
    have h7 : t 7 = 8 := rfl
    omega

/-- 0 is hit exactly at indices 0, 1 and 2:
    from index 3 on every value is positive. -/
theorem t_eq_zero_iff (n : Nat) :
    t n = 0 -> n <= 2 := by
  intro h
  by_cases hn : n <= 2
  · exact hn
  · have hpos := t_add_three_pos (n - 3)
    rw [show n - 3 + 3 = n by omega] at hpos
    omega

/-- 1 is hit exactly at indices 3 and 4. -/
theorem t_eq_one (n : Nat) :
    t n = 1 -> n = 3 ∨ n = 4 := by
  intro h
  by_cases hn : n <= 2
  · have hle := t_mono_add n (2 - n)
    rw [show n + (2 - n) = 2 by omega] at hle
    have h2 : t 2 = 0 := rfl
    omega
  · by_cases hn2 : n <= 4
    · omega
    · have hle := t_mono_add 5 (n - 5)
      rw [show 5 + (n - 5) = n by omega] at hle
      have h5 : t 5 = 2 := rfl
      omega

/-- Boundary witnesses: exact small values, the
    flat starts, and the strict rise
    afterwards. -/
theorem t_witnesses :
    t 0 = 0 ∧ t 1 = 0 ∧ t 2 = 0 ∧
    t 3 = 1 ∧ t 4 = 1 ∧ t 5 = 2 ∧
    t 6 = 4 ∧ t 7 = 8 ∧ t 8 = 15 ∧
    t 9 = 29 ∧ t 10 = 56 ∧ t 11 = 108 ∧
    t 0 = t 1 ∧ t 3 = t 4 ∧
    t 4 < t 5 ∧ t 5 < t 6 ∧
    t 6 < t 7 ∧ t 7 < t 8 ∧
    t 8 < t 9 ∧ t 9 < t 10 ∧
    t 10 < t 11 := by
  decide

end Theorem155
