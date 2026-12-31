/-
  theorem-178: Nat Octonacci boundary.

  o 0 = 0, o 1 = 0, o 2 = 0, o 3 = 0, o 4 = 0,
  o 5 = 0, o 6 = 0, o 7 = 1,
  o (n + 8) = o (n + 7) + o (n + 6) + o (n + 5)
    + o (n + 4) + o (n + 3) + o (n + 2)
    + o (n + 1) + o n,
  defined recursively from scratch (values 0, 0,
  0, 0, 0, 0, 0, 1, 1, 2, 4, 8, 16, 32, 64,
  128, 255, 509, ...).
  Distinct from Fibonacci, Tribonacci,
  Tetranacci (Theorem155), Pentanacci
  (Theorem170), Hexanacci (Theorem171) and
  Heptanacci (Theorem173): no Octonacci file
  existed in lean/ (absence verified by grep
  on a fresh clone at ca59295, octonacci and
  theorem178 = 0 hits in lean/, .github/ and
  docs/; theorem-174 intended this slice but
  was flag-stopped and landed nothing).
  Facts pinned here: the recurrence, positivity
  from index 7, monotone steps everywhere, the
  flat starts 0, 0, 0, 0, 0, 0, 0 and 1, 1 (so
  the first steps are not strict and o is not
  injective), every step from index 8 on is
  strict, the exact gap o (n + 8) - o (n + 7)
    = o (n + 6) + o (n + 5) + o (n + 4)
      + o (n + 3) + o (n + 2) + o (n + 1) + o n,
  the corridor o (n + 8) <= 8 * o (n + 7),
  n + 1 <= o (n + 8), 3, 5, 6 and 7 never hit,
  0 hit only at indices at most 6, 1 hit
  exactly at indices 7 and 8, and unbounded
  values and gaps.

  The boundary: remembering eight terms still
  starts flat and still skips values (3 between
  2 and 4; 5, 6 and 7 between 4 and 8), while
  no step more than octuples the value
  before it.
  Classical prior art.  Condition 8: no novelty
  claim, no AGI claim, C-003 stays suspended.
  Core Lean only: no imports, no Mathlib,
  no sorry.
-/

namespace Theorem178

/-- Octonacci numbers, defined from scratch:
    seven zero seeds, then a one, then the sum
    of the previous eight values. -/
def o : Nat -> Nat
  | 0 => 0
  | 1 => 0
  | 2 => 0
  | 3 => 0
  | 4 => 0
  | 5 => 0
  | 6 => 0
  | 7 => 1
  | n + 8 => o (n + 7) + o (n + 6) + o (n + 5)
      + o (n + 4) + o (n + 3) + o (n + 2)
      + o (n + 1) + o n

theorem o_zero : o 0 = 0 := rfl
theorem o_one : o 1 = 0 := rfl
theorem o_two : o 2 = 0 := rfl
theorem o_three : o 3 = 0 := rfl
theorem o_four : o 4 = 0 := rfl
theorem o_five : o 5 = 0 := rfl
theorem o_six : o 6 = 0 := rfl
theorem o_seven : o 7 = 1 := rfl
theorem o_eight : o 8 = 1 := rfl
theorem o_nine : o 9 = 2 := rfl
theorem o_ten : o 10 = 4 := rfl
theorem o_eleven : o 11 = 8 := rfl
theorem o_twelve : o 12 = 16 := rfl
theorem o_thirteen : o 13 = 32 := rfl
theorem o_fourteen : o 14 = 64 := rfl
theorem o_fifteen : o 15 = 128 := rfl
theorem o_sixteen : o 16 = 255 := rfl
theorem o_seventeen : o 17 = 509 := rfl

theorem o_add_eight (n : Nat) :
    o (n + 8) = o (n + 7) + o (n + 6) + o (n + 5)
      + o (n + 4) + o (n + 3) + o (n + 2)
      + o (n + 1) + o n := rfl

/-- Every value from index 7 on is positive. -/
theorem o_add_seven_pos (n : Nat) :
    1 <= o (n + 7) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 1 <= o (n + 8)
    rw [o_add_eight]
    omega

/-- Monotone step: consecutive values never
    decrease, flat starts included. -/
theorem o_mono_step (n : Nat) :
    o n <= o (n + 1) := by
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
                show o (n + 7) <= o (n + 8)
                rw [o_add_eight]
                omega

/-- Adding to the index never decreases the
    value. -/
theorem o_mono_add (m k : Nat) :
    o m <= o (m + k) := by
  induction k with
  | zero =>
    show o m <= o m
    omega
  | succ k ih =>
    have hstep := o_mono_step (m + k)
    have heq : o (m + (k + 1)) = o (m + k + 1) := rfl
    omega

/-- The flat starts: `o` repeats 0 seven times
    and 1 twice. -/
theorem o_repeats :
    o 0 = o 1 ∧ o 1 = o 2 ∧ o 2 = o 3 ∧
      o 3 = o 4 ∧ o 4 = o 5 ∧ o 5 = o 6 ∧
      o 7 = o 8 := by
  decide

/-- The first steps are not strict. -/
theorem o_first_steps_not_strict :
    ¬ (∀ n, o n < o (n + 1)) := by
  intro hh
  exact (by decide : ¬ o 0 < o 1) (hh 0)

/-- `o` is not injective: indices 0 and 1 share
    the value 0. -/
theorem o_not_injective :
    ¬ Function.Injective o := by
  intro hinj
  have heq : o 0 = o 1 := rfl
  have h01 := hinj heq
  omega

/-- Every step from index 8 on is strict: the
    added history terms include the positive
    `o (n + 7)`. -/
theorem o_strict_step (n : Nat) :
    o (n + 8) < o (n + 9) := by
  show o (n + 8) < o ((n + 1) + 8)
  rw [o_add_eight (n + 1)]
  have heq : o (n + 1 + 7) = o (n + 8) := rfl
  have heq2 : o (n + 1 + 6) = o (n + 7) := rfl
  have hpos := o_add_seven_pos n
  omega

/-- The exact step gap from index 7 on is the
    sum of the seven older history terms. -/
theorem o_gap (n : Nat) :
    o (n + 8) - o (n + 7) =
      o (n + 6) + o (n + 5) + o (n + 4)
        + o (n + 3) + o (n + 2) + o (n + 1)
        + o n := by
  rw [o_add_eight]
  omega

/-- The exact step gap from index 8 on. -/
theorem o_gap_succ (n : Nat) :
    o (n + 9) - o (n + 8) =
      o (n + 7) + o (n + 6) + o (n + 5)
        + o (n + 4) + o (n + 3) + o (n + 2)
        + o (n + 1) := by
  show o ((n + 1) + 8) - o (n + 8) =
    o (n + 7) + o (n + 6) + o (n + 5)
      + o (n + 4) + o (n + 3) + o (n + 2)
      + o (n + 1)
  rw [o_add_eight (n + 1)]
  have heq : o (n + 1 + 7) = o (n + 8) := rfl
  have heq2 : o (n + 1 + 6) = o (n + 7) := rfl
  have heq3 : o (n + 1 + 5) = o (n + 6) := rfl
  have heq4 : o (n + 1 + 4) = o (n + 5) := rfl
  have heq5 : o (n + 1 + 3) = o (n + 4) := rfl
  have heq6 : o (n + 1 + 2) = o (n + 3) := rfl
  have heq7 : o (n + 1 + 1) = o (n + 2) := rfl
  omega

/-- Corridor: no step more than octuples the
    value before it, since every history term
    is at most `o (n + 7)`. -/
theorem o_corridor (n : Nat) :
    o (n + 8) <= 8 * o (n + 7) := by
  rw [o_add_eight]
  have h1 := o_mono_step n
  have h2 := o_mono_step (n + 1)
  have h3 := o_mono_step (n + 2)
  have h4 := o_mono_step (n + 3)
  have h5 := o_mono_step (n + 4)
  have h6 := o_mono_step (n + 5)
  have h7 := o_mono_step (n + 6)
  have heq : o (n + 1 + 1) = o (n + 2) := rfl
  have heq2 : o (n + 2 + 1) = o (n + 3) := rfl
  have heq3 : o (n + 3 + 1) = o (n + 4) := rfl
  have heq4 : o (n + 4 + 1) = o (n + 5) := rfl
  have heq5 : o (n + 5 + 1) = o (n + 6) := rfl
  have heq6 : o (n + 6 + 1) = o (n + 7) := rfl
  omega

/-- `o` from index 8 on dominates the identity
    shifted by one: `n + 1 <= o (n + 8)`. -/
theorem o_ge (n : Nat) :
    n + 1 <= o (n + 8) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 2 <= o (n + 9)
    have hstrict := o_strict_step n
    omega

/-- Values grow without bound. -/
theorem o_unbounded (b : Nat) :
    ∃ n, b < o n := by
  refine ⟨b + 8, ?_⟩
  have hh := o_ge b
  omega

/-- The step gaps grow without bound: no
    constant step and no eventual period can
    describe `o`. -/
theorem o_gaps_unbounded (b : Nat) :
    ∃ n, b < o (n + 9) - o (n + 8) := by
  refine ⟨b + 1, ?_⟩
  rw [o_gap_succ]
  have hh := o_ge b
  have heq : o (b + 1 + 7) = o (b + 8) := rfl
  omega

/-- 3 is never hit: it falls between `o 9 = 2`
    and `o 10 = 4`, and `o` never decreases. -/
theorem o_ne_three (n : Nat) : o n ≠ 3 := by
  intro hh
  by_cases hn : n <= 9
  · have hle := o_mono_add n (9 - n)
    rw [show n + (9 - n) = 9 by omega] at hle
    have h9 : o 9 = 2 := rfl
    omega
  · have hle := o_mono_add 10 (n - 10)
    rw [show 10 + (n - 10) = n by omega] at hle
    have h10 : o 10 = 4 := rfl
    omega

/-- 5, 6 and 7 are never hit: they fall between
    `o 10 = 4` and `o 11 = 8`. -/
theorem o_ne_five_six_seven (n : Nat) :
    o n ≠ 5 ∧ o n ≠ 6 ∧ o n ≠ 7 := by
  by_cases hn : n <= 10
  · have hle := o_mono_add n (10 - n)
    rw [show n + (10 - n) = 10 by omega] at hle
    have h10 : o 10 = 4 := rfl
    omega
  · have hle := o_mono_add 11 (n - 11)
    rw [show 11 + (n - 11) = n by omega] at hle
    have h11 : o 11 = 8 := rfl
    omega

/-- 0 is hit only at indices at most 6: from
    index 7 on every value is positive. -/
theorem o_eq_zero_le (n : Nat) :
    o n = 0 -> n <= 6 := by
  intro hh
  by_cases hn : n <= 6
  · exact hn
  · have hpos := o_add_seven_pos (n - 7)
    rw [show n - 7 + 7 = n by omega] at hpos
    omega

/-- 1 is hit exactly at indices 7 and 8. -/
theorem o_eq_one (n : Nat) :
    o n = 1 -> n = 7 ∨ n = 8 := by
  intro hh
  by_cases hn : n <= 6
  · have hle := o_mono_add n (6 - n)
    rw [show n + (6 - n) = 6 by omega] at hle
    have h6 : o 6 = 0 := rfl
    omega
  · by_cases hn2 : n <= 8
    · omega
    · have hle := o_mono_add 9 (n - 9)
      rw [show 9 + (n - 9) = n by omega] at hle
      have h9 : o 9 = 2 := rfl
      omega

/-- Boundary witnesses: exact small values, the
    flat starts, and the strict rise
    afterwards. -/
theorem o_witnesses :
    o 0 = 0 ∧ o 1 = 0 ∧ o 2 = 0 ∧ o 3 = 0 ∧
    o 4 = 0 ∧ o 5 = 0 ∧ o 6 = 0 ∧ o 7 = 1 ∧
    o 8 = 1 ∧ o 9 = 2 ∧ o 10 = 4 ∧ o 11 = 8 ∧
    o 12 = 16 ∧ o 13 = 32 ∧ o 14 = 64 ∧
    o 15 = 128 ∧ o 16 = 255 ∧ o 17 = 509 ∧
    o 0 = o 1 ∧ o 7 = o 8 ∧
    o 8 < o 9 ∧ o 9 < o 10 ∧ o 10 < o 11 ∧
    o 11 < o 12 ∧ o 12 < o 13 ∧ o 13 < o 14 ∧
    o 14 < o 15 ∧ o 15 < o 16 ∧ o 16 < o 17 := by
  decide

/-- Boundary bundle. -/
theorem boundary :
    (∀ n, o (n + 8) = o (n + 7) + o (n + 6)
      + o (n + 5) + o (n + 4) + o (n + 3)
      + o (n + 2) + o (n + 1) + o n) ∧
    (∀ n, o n ≠ 3) ∧
    (∀ n, o n ≠ 5 ∧ o n ≠ 6 ∧ o n ≠ 7) ∧
    (∀ b, ∃ n, b < o n) ∧
    (∀ b, ∃ n, b < o (n + 9) - o (n + 8)) := by
  exact ⟨o_add_eight, o_ne_three,
    o_ne_five_six_seven, o_unbounded,
    o_gaps_unbounded⟩

end Theorem178
