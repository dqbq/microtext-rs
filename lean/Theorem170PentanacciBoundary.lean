/-
  theorem-170: Nat Pentanacci boundary.

  p 0 = 0, p 1 = 0, p 2 = 0, p 3 = 0, p 4 = 1,
  p (n + 5) = p (n + 4) + p (n + 3) + p (n + 2)
    + p (n + 1) + p n,
  defined recursively from scratch (values 0, 0,
  0, 0, 1, 1, 2, 4, 8, 16, 31, 61, 120, ...).
  Distinct from Theorem43 (Fibonacci),
  Theorem55 (Tribonacci) and Theorem155
  (Tetranacci): no Pentanacci file existed in
  lean/ (absence verified by grep on a fresh
  clone at ba8ce2d, pentanacci / Theorem170 /
  theorem-170 = 0 hits in lean/ and .github/).
  Facts pinned here: the recurrence, positivity
  from index 4, monotone steps everywhere, the
  flat starts 0, 0, 0, 0 and 1, 1 (so the first
  steps are not strict and p is not injective),
  every step from index 5 on is strict, the
  exact gap p (n + 5) - p (n + 4)
    = p (n + 3) + p (n + 2) + p (n + 1) + p n,
  the corridor p (n + 5) <= 5 * p (n + 4),
  n + 1 <= p (n + 5), 3, 5, 6 and 7 never hit,
  0 hit only at indices at most 3, 1 hit
  exactly at indices 4 and 5, and unbounded
  values and gaps.

  The boundary: remembering five terms still
  starts flat and still skips values (3 between
  2 and 4; 5, 6 and 7 between 4 and 8), while
  no step more than quintuples the value
  before it.
  Classical prior art.  Condition 8: no novelty
  claim, no AGI claim.  Core Lean only: no
  imports, no Mathlib, no sorry.
-/

namespace Theorem170

/-- Pentanacci numbers, defined from scratch:
    four zero seeds, then a one, then the sum
    of the previous five values. -/
def p : Nat -> Nat
  | 0 => 0
  | 1 => 0
  | 2 => 0
  | 3 => 0
  | 4 => 1
  | n + 5 => p (n + 4) + p (n + 3) + p (n + 2)
      + p (n + 1) + p n

theorem p_zero : p 0 = 0 := rfl
theorem p_one : p 1 = 0 := rfl
theorem p_two : p 2 = 0 := rfl
theorem p_three : p 3 = 0 := rfl
theorem p_four : p 4 = 1 := rfl
theorem p_five : p 5 = 1 := rfl
theorem p_six : p 6 = 2 := rfl
theorem p_seven : p 7 = 4 := rfl
theorem p_eight : p 8 = 8 := rfl
theorem p_nine : p 9 = 16 := rfl
theorem p_ten : p 10 = 31 := rfl
theorem p_eleven : p 11 = 61 := rfl
theorem p_twelve : p 12 = 120 := rfl

theorem p_add_five (n : Nat) :
    p (n + 5) = p (n + 4) + p (n + 3) + p (n + 2)
      + p (n + 1) + p n := rfl

/-- Every value from index 4 on is positive. -/
theorem p_add_four_pos (n : Nat) :
    1 <= p (n + 4) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 1 <= p (n + 5)
    rw [p_add_five]
    omega

/-- Monotone step: consecutive values never
    decrease, flat starts included. -/
theorem p_mono_step (n : Nat) :
    p n <= p (n + 1) := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      cases n with
      | zero => decide
      | succ n =>
        cases n with
        | zero => decide
        | succ n =>
          show p (n + 4) <= p (n + 5)
          rw [p_add_five]
          omega

/-- Adding to the index never decreases the
    value. -/
theorem p_mono_add (m k : Nat) :
    p m <= p (m + k) := by
  induction k with
  | zero =>
    show p m <= p m
    omega
  | succ k ih =>
    have hstep := p_mono_step (m + k)
    have heq : p (m + (k + 1)) = p (m + k + 1) := rfl
    omega

/-- The flat starts: `p` repeats 0 four times
    and 1 twice. -/
theorem p_repeats :
    p 0 = p 1 ∧ p 1 = p 2 ∧ p 2 = p 3 ∧
      p 4 = p 5 := by
  decide

/-- The first steps are not strict. -/
theorem p_first_steps_not_strict :
    ¬ (∀ n, p n < p (n + 1)) := by
  intro h
  exact (by decide : ¬ p 0 < p 1) (h 0)

/-- `p` is not injective: indices 0 and 1 share
    the value 0. -/
theorem p_not_injective :
    ¬ Function.Injective p := by
  intro h
  have heq : p 0 = p 1 := rfl
  have h01 := h heq
  omega

/-- Every step from index 5 on is strict: the
    added history terms include the positive
    `p (n + 4)`. -/
theorem p_strict_step (n : Nat) :
    p (n + 5) < p (n + 6) := by
  show p (n + 5) < p ((n + 1) + 5)
  rw [p_add_five (n + 1)]
  have heq : p (n + 1 + 4) = p (n + 5) := rfl
  have heq2 : p (n + 1 + 3) = p (n + 4) := rfl
  have hpos := p_add_four_pos n
  omega

/-- The exact step gap from index 4 on is the
    sum of the four older history terms. -/
theorem p_gap (n : Nat) :
    p (n + 5) - p (n + 4) =
      p (n + 3) + p (n + 2) + p (n + 1) + p n := by
  rw [p_add_five]
  omega

/-- The exact step gap from index 5 on. -/
theorem p_gap_succ (n : Nat) :
    p (n + 6) - p (n + 5) =
      p (n + 4) + p (n + 3) + p (n + 2)
        + p (n + 1) := by
  show p ((n + 1) + 5) - p (n + 5) =
    p (n + 4) + p (n + 3) + p (n + 2) + p (n + 1)
  rw [p_add_five (n + 1)]
  have heq : p (n + 1 + 4) = p (n + 5) := rfl
  have heq2 : p (n + 1 + 3) = p (n + 4) := rfl
  have heq3 : p (n + 1 + 2) = p (n + 3) := rfl
  have heq4 : p (n + 1 + 1) = p (n + 2) := rfl
  omega

/-- Corridor: no step more than quintuples the
    value before it, since every history term
    is at most `p (n + 4)`. -/
theorem p_corridor (n : Nat) :
    p (n + 5) <= 5 * p (n + 4) := by
  rw [p_add_five]
  have h1 := p_mono_step n
  have h2 := p_mono_step (n + 1)
  have h3 := p_mono_step (n + 2)
  have h4 := p_mono_step (n + 3)
  have heq : p (n + 1 + 1) = p (n + 2) := rfl
  have heq2 : p (n + 2 + 1) = p (n + 3) := rfl
  have heq3 : p (n + 3 + 1) = p (n + 4) := rfl
  omega

/-- `p` from index 5 on dominates the identity
    shifted by one: `n + 1 <= p (n + 5)`. -/
theorem p_ge (n : Nat) :
    n + 1 <= p (n + 5) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 2 <= p (n + 6)
    have hstrict := p_strict_step n
    omega

/-- Values grow without bound. -/
theorem p_unbounded (b : Nat) :
    ∃ n, b < p n := by
  refine ⟨b + 5, ?_⟩
  have h := p_ge b
  omega

/-- The step gaps grow without bound: no
    constant step and no eventual period can
    describe `p`. -/
theorem p_gaps_unbounded (b : Nat) :
    ∃ n, b < p (n + 6) - p (n + 5) := by
  refine ⟨b + 1, ?_⟩
  rw [p_gap_succ]
  have h := p_ge b
  have heq : p (b + 1 + 4) = p (b + 5) := rfl
  omega

/-- 3 is never hit: it falls between `p 6 = 2`
    and `p 7 = 4`, and `p` never decreases. -/
theorem p_ne_three (n : Nat) : p n ≠ 3 := by
  intro h
  by_cases hn : n <= 6
  · have hle := p_mono_add n (6 - n)
    rw [show n + (6 - n) = 6 by omega] at hle
    have h6 : p 6 = 2 := rfl
    omega
  · have hle := p_mono_add 7 (n - 7)
    rw [show 7 + (n - 7) = n by omega] at hle
    have h7 : p 7 = 4 := rfl
    omega

/-- 5, 6 and 7 are never hit: they fall between
    `p 7 = 4` and `p 8 = 8`. -/
theorem p_ne_five_six_seven (n : Nat) :
    p n ≠ 5 ∧ p n ≠ 6 ∧ p n ≠ 7 := by
  by_cases hn : n <= 7
  · have hle := p_mono_add n (7 - n)
    rw [show n + (7 - n) = 7 by omega] at hle
    have h7 : p 7 = 4 := rfl
    omega
  · have hle := p_mono_add 8 (n - 8)
    rw [show 8 + (n - 8) = n by omega] at hle
    have h8 : p 8 = 8 := rfl
    omega

/-- 0 is hit only at indices at most 3: from
    index 4 on every value is positive. -/
theorem p_eq_zero_le (n : Nat) :
    p n = 0 -> n <= 3 := by
  intro h
  by_cases hn : n <= 3
  · exact hn
  · have hpos := p_add_four_pos (n - 4)
    rw [show n - 4 + 4 = n by omega] at hpos
    omega

/-- 1 is hit exactly at indices 4 and 5. -/
theorem p_eq_one (n : Nat) :
    p n = 1 -> n = 4 ∨ n = 5 := by
  intro h
  by_cases hn : n <= 3
  · have hle := p_mono_add n (3 - n)
    rw [show n + (3 - n) = 3 by omega] at hle
    have h3 : p 3 = 0 := rfl
    omega
  · by_cases hn2 : n <= 5
    · omega
    · have hle := p_mono_add 6 (n - 6)
      rw [show 6 + (n - 6) = n by omega] at hle
      have h6 : p 6 = 2 := rfl
      omega

/-- Boundary witnesses: exact small values, the
    flat starts, and the strict rise
    afterwards. -/
theorem p_witnesses :
    p 0 = 0 ∧ p 1 = 0 ∧ p 2 = 0 ∧ p 3 = 0 ∧
    p 4 = 1 ∧ p 5 = 1 ∧ p 6 = 2 ∧ p 7 = 4 ∧
    p 8 = 8 ∧ p 9 = 16 ∧ p 10 = 31 ∧
    p 11 = 61 ∧ p 12 = 120 ∧
    p 0 = p 1 ∧ p 4 = p 5 ∧
    p 5 < p 6 ∧ p 6 < p 7 ∧ p 7 < p 8 ∧
    p 8 < p 9 ∧ p 9 < p 10 ∧ p 10 < p 11 ∧
    p 11 < p 12 := by
  decide

/-- Boundary bundle. -/
theorem boundary :
    (∀ n, p (n + 5) = p (n + 4) + p (n + 3)
      + p (n + 2) + p (n + 1) + p n) ∧
    (∀ n, p n ≠ 3) ∧
    (∀ n, p n ≠ 5 ∧ p n ≠ 6 ∧ p n ≠ 7) ∧
    (∀ b, ∃ n, b < p n) ∧
    (∀ b, ∃ n, b < p (n + 6) - p (n + 5)) := by
  exact ⟨p_add_five, p_ne_three,
    p_ne_five_six_seven, p_unbounded,
    p_gaps_unbounded⟩

end Theorem170
