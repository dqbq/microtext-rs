/-
  theorem-180: Nat Decanacci boundary.

  d 0 = 0, d 1 = 0, d 2 = 0, d 3 = 0, d 4 = 0,
  d 5 = 0, d 6 = 0, d 7 = 0, d 8 = 0, d 9 = 1,
  d (n + 10) = d (n + 9) + d (n + 8) + d (n + 7)
    + d (n + 6) + d (n + 5) + d (n + 4)
    + d (n + 3) + d (n + 2) + d (n + 1) + d n,
  defined recursively from scratch (values 0, 0,
  0, 0, 0, 0, 0, 0, 0, 1, 1, 2, 4, 8, 16, 32,
  64, 128, 256, 512, 1023, ...).
  Distinct from Fibonacci, Tribonacci,
  Tetranacci (Theorem155), Pentanacci
  (Theorem170), Hexanacci (Theorem171),
  Heptanacci (Theorem173) and Octonacci
  (Theorem178): no Decanacci file existed in
  lean/ (absence verified by grep on a fresh
  clone at be203e5, decanacci and theorem180
  = 0 hits; theorem-179 intended the Nononacci
  slice but was flag-stopped and landed
  nothing, so this ten-term slice is distinct
  from it too).
  Facts pinned here: the recurrence, positivity
  from index 9, monotone steps everywhere, the
  flat starts 0 repeated nine times and 1, 1
  (so the first steps are not strict and d is
  not injective), every step from index 10 on
  is strict, the exact gap d (n + 10) - d (n + 9)
    = d (n + 8) + d (n + 7) + d (n + 6)
      + d (n + 5) + d (n + 4) + d (n + 3)
      + d (n + 2) + d (n + 1) + d n,
  the corridor d (n + 10) <= 10 * d (n + 9),
  n + 1 <= d (n + 10), 3, 5, 6 and 7 never hit,
  0 hit only at indices at most 8, 1 hit
  exactly at indices 9 and 10, and unbounded
  values and gaps.

  The boundary: remembering ten terms still
  starts flat and still skips values (3 between
  2 and 4; 5, 6 and 7 between 4 and 8), while
  no step more than decuples the value
  before it.
  Classical prior art.  Condition 8: no novelty
  claim, no AGI claim, C-003 stays suspended.
  Core Lean only: no imports, no Mathlib,
  no sorry.
-/

namespace Theorem180

/-- Decanacci numbers, defined from scratch:
    nine zero seeds, then a one, then the sum
    of the previous ten values. -/
def d : Nat -> Nat
  | 0 => 0
  | 1 => 0
  | 2 => 0
  | 3 => 0
  | 4 => 0
  | 5 => 0
  | 6 => 0
  | 7 => 0
  | 8 => 0
  | 9 => 1
  | n + 10 => d (n + 9) + d (n + 8) + d (n + 7)
      + d (n + 6) + d (n + 5) + d (n + 4)
      + d (n + 3) + d (n + 2) + d (n + 1) + d n

theorem d_zero : d 0 = 0 := rfl
theorem d_one : d 1 = 0 := rfl
theorem d_two : d 2 = 0 := rfl
theorem d_three : d 3 = 0 := rfl
theorem d_four : d 4 = 0 := rfl
theorem d_five : d 5 = 0 := rfl
theorem d_six : d 6 = 0 := rfl
theorem d_seven : d 7 = 0 := rfl
theorem d_eight : d 8 = 0 := rfl
theorem d_nine : d 9 = 1 := rfl
theorem d_ten : d 10 = 1 := rfl
theorem d_eleven : d 11 = 2 := rfl
theorem d_twelve : d 12 = 4 := rfl
theorem d_thirteen : d 13 = 8 := rfl
theorem d_fourteen : d 14 = 16 := rfl
theorem d_fifteen : d 15 = 32 := rfl
theorem d_sixteen : d 16 = 64 := rfl
theorem d_seventeen : d 17 = 128 := rfl
theorem d_eighteen : d 18 = 256 := rfl
theorem d_nineteen : d 19 = 512 := rfl
theorem d_twenty : d 20 = 1023 := rfl

theorem d_add_ten (n : Nat) :
    d (n + 10) = d (n + 9) + d (n + 8) + d (n + 7)
      + d (n + 6) + d (n + 5) + d (n + 4)
      + d (n + 3) + d (n + 2) + d (n + 1)
      + d n := rfl

/-- Every value from index 9 on is positive. -/
theorem d_add_nine_pos (n : Nat) :
    1 <= d (n + 9) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 1 <= d (n + 10)
    rw [d_add_ten]
    omega

/-- Monotone step: consecutive values never
    decrease, flat starts included. -/
theorem d_mono_step (n : Nat) :
    d n <= d (n + 1) := by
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
                  cases n with
                  | zero => decide
                  | succ n =>
                    show d (n + 9) <= d (n + 10)
                    rw [d_add_ten]
                    omega

/-- Adding to the index never decreases the
    value. -/
theorem d_mono_add (m k : Nat) :
    d m <= d (m + k) := by
  induction k with
  | zero =>
    show d m <= d m
    omega
  | succ k ih =>
    have hstep := d_mono_step (m + k)
    have heq : d (m + (k + 1)) = d (m + k + 1) := rfl
    omega

/-- The flat starts: `d` repeats 0 nine times
    and 1 twice. -/
theorem d_repeats :
    d 0 = d 1 ∧ d 1 = d 2 ∧ d 2 = d 3 ∧
      d 3 = d 4 ∧ d 4 = d 5 ∧ d 5 = d 6 ∧
      d 6 = d 7 ∧ d 7 = d 8 ∧ d 9 = d 10 := by
  decide

/-- The first steps are not strict. -/
theorem d_first_steps_not_strict :
    ¬ (∀ n, d n < d (n + 1)) := by
  intro hh
  exact (by decide : ¬ d 0 < d 1) (hh 0)

/-- `d` is not injective: indices 0 and 1 share
    the value 0. -/
theorem d_not_injective :
    ¬ Function.Injective d := by
  intro hinj
  have heq : d 0 = d 1 := rfl
  have h01 := hinj heq
  omega

/-- Every step from index 10 on is strict: the
    added history terms include the positive
    `d (n + 9)`. -/
theorem d_strict_step (n : Nat) :
    d (n + 10) < d (n + 11) := by
  show d (n + 10) < d ((n + 1) + 10)
  rw [d_add_ten (n + 1)]
  have heq : d (n + 1 + 9) = d (n + 10) := rfl
  have heq2 : d (n + 1 + 8) = d (n + 9) := rfl
  have hpos := d_add_nine_pos n
  omega

/-- The exact step gap from index 9 on is the
    sum of the nine older history terms. -/
theorem d_gap (n : Nat) :
    d (n + 10) - d (n + 9) =
      d (n + 8) + d (n + 7) + d (n + 6)
        + d (n + 5) + d (n + 4) + d (n + 3)
        + d (n + 2) + d (n + 1) + d n := by
  rw [d_add_ten]
  omega

/-- The exact step gap from index 10 on. -/
theorem d_gap_succ (n : Nat) :
    d (n + 11) - d (n + 10) =
      d (n + 9) + d (n + 8) + d (n + 7)
        + d (n + 6) + d (n + 5) + d (n + 4)
        + d (n + 3) + d (n + 2) + d (n + 1) := by
  show d ((n + 1) + 10) - d (n + 10) =
    d (n + 9) + d (n + 8) + d (n + 7)
      + d (n + 6) + d (n + 5) + d (n + 4)
      + d (n + 3) + d (n + 2) + d (n + 1)
  rw [d_add_ten (n + 1)]
  have heq : d (n + 1 + 9) = d (n + 10) := rfl
  have heq2 : d (n + 1 + 8) = d (n + 9) := rfl
  have heq3 : d (n + 1 + 7) = d (n + 8) := rfl
  have heq4 : d (n + 1 + 6) = d (n + 7) := rfl
  have heq5 : d (n + 1 + 5) = d (n + 6) := rfl
  have heq6 : d (n + 1 + 4) = d (n + 5) := rfl
  have heq7 : d (n + 1 + 3) = d (n + 4) := rfl
  have heq8 : d (n + 1 + 2) = d (n + 3) := rfl
  have heq9 : d (n + 1 + 1) = d (n + 2) := rfl
  omega

/-- Corridor: no step more than decuples the
    value before it, since every history term
    is at most `d (n + 9)`. -/
theorem d_corridor (n : Nat) :
    d (n + 10) <= 10 * d (n + 9) := by
  rw [d_add_ten]
  have h1 := d_mono_step n
  have h2 := d_mono_step (n + 1)
  have h3 := d_mono_step (n + 2)
  have h4 := d_mono_step (n + 3)
  have h5 := d_mono_step (n + 4)
  have h6 := d_mono_step (n + 5)
  have h7 := d_mono_step (n + 6)
  have h8 := d_mono_step (n + 7)
  have h9 := d_mono_step (n + 8)
  have heq : d (n + 1 + 1) = d (n + 2) := rfl
  have heq2 : d (n + 2 + 1) = d (n + 3) := rfl
  have heq3 : d (n + 3 + 1) = d (n + 4) := rfl
  have heq4 : d (n + 4 + 1) = d (n + 5) := rfl
  have heq5 : d (n + 5 + 1) = d (n + 6) := rfl
  have heq6 : d (n + 6 + 1) = d (n + 7) := rfl
  have heq7 : d (n + 7 + 1) = d (n + 8) := rfl
  have heq8 : d (n + 8 + 1) = d (n + 9) := rfl
  omega

/-- `d` from index 10 on dominates the identity
    shifted by one: `n + 1 <= d (n + 10)`. -/
theorem d_ge (n : Nat) :
    n + 1 <= d (n + 10) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 2 <= d (n + 11)
    have hstrict := d_strict_step n
    omega

/-- Values grow without bound. -/
theorem d_unbounded (b : Nat) :
    ∃ n, b < d n := by
  refine ⟨b + 10, ?_⟩
  have hh := d_ge b
  omega

/-- The step gaps grow without bound: no
    constant step and no eventual period can
    describe `d`. -/
theorem d_gaps_unbounded (b : Nat) :
    ∃ n, b < d (n + 11) - d (n + 10) := by
  refine ⟨b + 1, ?_⟩
  rw [d_gap_succ]
  have hh := d_ge b
  have heq : d (b + 1 + 9) = d (b + 10) := rfl
  omega

/-- 3 is never hit: it falls between `d 11 = 2`
    and `d 12 = 4`, and `d` never decreases. -/
theorem d_ne_three (n : Nat) : d n ≠ 3 := by
  intro hh
  by_cases hn : n <= 11
  · have hle := d_mono_add n (11 - n)
    rw [show n + (11 - n) = 11 by omega] at hle
    have h11 : d 11 = 2 := rfl
    omega
  · have hle := d_mono_add 12 (n - 12)
    rw [show 12 + (n - 12) = n by omega] at hle
    have h12 : d 12 = 4 := rfl
    omega

/-- 5, 6 and 7 are never hit: they fall between
    `d 12 = 4` and `d 13 = 8`. -/
theorem d_ne_five_six_seven (n : Nat) :
    d n ≠ 5 ∧ d n ≠ 6 ∧ d n ≠ 7 := by
  by_cases hn : n <= 12
  · have hle := d_mono_add n (12 - n)
    rw [show n + (12 - n) = 12 by omega] at hle
    have h12 : d 12 = 4 := rfl
    omega
  · have hle := d_mono_add 13 (n - 13)
    rw [show 13 + (n - 13) = n by omega] at hle
    have h13 : d 13 = 8 := rfl
    omega

/-- 0 is hit only at indices at most 8: from
    index 9 on every value is positive. -/
theorem d_eq_zero_le (n : Nat) :
    d n = 0 -> n <= 8 := by
  intro hh
  by_cases hn : n <= 8
  · exact hn
  · have hpos := d_add_nine_pos (n - 9)
    rw [show n - 9 + 9 = n by omega] at hpos
    omega

/-- 1 is hit exactly at indices 9 and 10. -/
theorem d_eq_one (n : Nat) :
    d n = 1 -> n = 9 ∨ n = 10 := by
  intro hh
  by_cases hn : n <= 8
  · have hle := d_mono_add n (8 - n)
    rw [show n + (8 - n) = 8 by omega] at hle
    have h8 : d 8 = 0 := rfl
    omega
  · by_cases hn2 : n <= 10
    · omega
    · have hle := d_mono_add 11 (n - 11)
      rw [show 11 + (n - 11) = n by omega] at hle
      have h11 : d 11 = 2 := rfl
      omega

/-- Boundary witnesses: exact small values, the
    flat starts, and the strict rise
    afterwards. -/
theorem d_witnesses :
    d 0 = 0 ∧ d 1 = 0 ∧ d 2 = 0 ∧ d 3 = 0 ∧
    d 4 = 0 ∧ d 5 = 0 ∧ d 6 = 0 ∧ d 7 = 0 ∧
    d 8 = 0 ∧ d 9 = 1 ∧ d 10 = 1 ∧ d 11 = 2 ∧
    d 12 = 4 ∧ d 13 = 8 ∧ d 14 = 16 ∧
    d 15 = 32 ∧ d 16 = 64 ∧ d 17 = 128 ∧
    d 18 = 256 ∧ d 19 = 512 ∧ d 20 = 1023 ∧
    d 0 = d 1 ∧ d 9 = d 10 ∧
    d 10 < d 11 ∧ d 11 < d 12 ∧ d 12 < d 13 ∧
    d 13 < d 14 ∧ d 14 < d 15 ∧ d 15 < d 16 ∧
    d 16 < d 17 ∧ d 17 < d 18 ∧ d 18 < d 19 ∧
    d 19 < d 20 := by
  decide

/-- Boundary bundle. -/
theorem boundary :
    (∀ n, d (n + 10) = d (n + 9) + d (n + 8)
      + d (n + 7) + d (n + 6) + d (n + 5)
      + d (n + 4) + d (n + 3) + d (n + 2)
      + d (n + 1) + d n) ∧
    (∀ n, d n ≠ 3) ∧
    (∀ n, d n ≠ 5 ∧ d n ≠ 6 ∧ d n ≠ 7) ∧
    (∀ b, ∃ n, b < d n) ∧
    (∀ b, ∃ n, b < d (n + 11) - d (n + 10)) := by
  exact ⟨d_add_ten, d_ne_three,
    d_ne_five_six_seven, d_unbounded,
    d_gaps_unbounded⟩

end Theorem180
