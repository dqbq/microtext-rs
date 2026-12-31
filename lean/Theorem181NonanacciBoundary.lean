/-
  theorem-181: Nat Nonanacci boundary.

  e 0 = 0, e 1 = 0, e 2 = 0, e 3 = 0, e 4 = 0,
  e 5 = 0, e 6 = 0, e 7 = 0, e 8 = 1,
  e (n + 9) = e (n + 8) + e (n + 7) + e (n + 6)
    + e (n + 5) + e (n + 4) + e (n + 3)
    + e (n + 2) + e (n + 1) + e n,
  defined recursively from scratch (values 0, 0,
  0, 0, 0, 0, 0, 0, 1, 1, 2, 4, 8, 16, 32,
  64, 128, 256, 511, ...).
  Distinct from Fibonacci, Tribonacci,
  Tetranacci (Theorem155), Pentanacci
  (Theorem170), Hexanacci (Theorem171),
  Heptanacci (Theorem173), Octonacci
  (Theorem178) and Decanacci (Theorem180):
  no Nonanacci file existed in lean/ (absence
  verified by grep on a fresh clone at cce9519,
  nonanacci and theorem181 = 0 hits; the only
  nononacci hit is Theorem180's note that
  theorem-179 intended this nine-term slice but
  was flag-stopped and landed nothing, so this
  slice is distinct from everything landed).
  Facts pinned here: the recurrence, positivity
  from index 8, monotone steps everywhere, the
  flat starts 0 repeated eight times and 1, 1
  (so the first steps are not strict and e is
  not injective), every step from index 9 on
  is strict, the exact gap e (n + 9) - e (n + 8)
    = e (n + 7) + e (n + 6) + e (n + 5)
      + e (n + 4) + e (n + 3) + e (n + 2)
      + e (n + 1) + e n,
  the corridor e (n + 9) <= 9 * e (n + 8),
  n + 1 <= e (n + 9), 3, 5, 6 and 7 never hit,
  0 hit only at indices at most 7, 1 hit
  exactly at indices 8 and 9, and unbounded
  values and gaps.

  The boundary: remembering nine terms still
  starts flat and still skips values (3 between
  2 and 4; 5, 6 and 7 between 4 and 8), while
  no step more than nonuples the value
  before it.
  Classical prior art.  Condition 8: no novelty
  claim, no AGI claim, C-003 stays suspended.
  Core Lean only: no imports, no Mathlib,
  no sorry.
-/

namespace Theorem181

/-- Nonanacci numbers, defined from scratch:
    eight zero seeds, then a one, then the sum
    of the previous nine values. -/
def e : Nat -> Nat
  | 0 => 0
  | 1 => 0
  | 2 => 0
  | 3 => 0
  | 4 => 0
  | 5 => 0
  | 6 => 0
  | 7 => 0
  | 8 => 1
  | n + 9 => e (n + 8) + e (n + 7) + e (n + 6)
      + e (n + 5) + e (n + 4) + e (n + 3)
      + e (n + 2) + e (n + 1) + e n

theorem e_zero : e 0 = 0 := rfl
theorem e_one : e 1 = 0 := rfl
theorem e_two : e 2 = 0 := rfl
theorem e_three : e 3 = 0 := rfl
theorem e_four : e 4 = 0 := rfl
theorem e_five : e 5 = 0 := rfl
theorem e_six : e 6 = 0 := rfl
theorem e_seven : e 7 = 0 := rfl
theorem e_eight : e 8 = 1 := rfl
theorem e_nine : e 9 = 1 := rfl
theorem e_ten : e 10 = 2 := rfl
theorem e_eleven : e 11 = 4 := rfl
theorem e_twelve : e 12 = 8 := rfl
theorem e_thirteen : e 13 = 16 := rfl
theorem e_fourteen : e 14 = 32 := rfl
theorem e_fifteen : e 15 = 64 := rfl
theorem e_sixteen : e 16 = 128 := rfl
theorem e_seventeen : e 17 = 256 := rfl
theorem e_eighteen : e 18 = 511 := rfl

theorem e_add_nine (n : Nat) :
    e (n + 9) = e (n + 8) + e (n + 7) + e (n + 6)
      + e (n + 5) + e (n + 4) + e (n + 3)
      + e (n + 2) + e (n + 1) + e n := rfl

/-- Every value from index 8 on is positive. -/
theorem e_add_eight_pos (n : Nat) :
    1 <= e (n + 8) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 1 <= e (n + 9)
    rw [e_add_nine]
    omega

/-- Monotone step: consecutive values never
    decrease, flat starts included. -/
theorem e_mono_step (n : Nat) :
    e n <= e (n + 1) := by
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
                  show e (n + 8) <= e (n + 9)
                  rw [e_add_nine]
                  omega

/-- Adding to the index never decreases the
    value. -/
theorem e_mono_add (m k : Nat) :
    e m <= e (m + k) := by
  induction k with
  | zero =>
    show e m <= e m
    omega
  | succ k ih =>
    have hstep := e_mono_step (m + k)
    have heq : e (m + (k + 1)) = e (m + k + 1) := rfl
    omega

/-- The flat starts: `e` repeats 0 eight times
    and 1 twice. -/
theorem e_repeats :
    e 0 = e 1 ∧ e 1 = e 2 ∧ e 2 = e 3 ∧
      e 3 = e 4 ∧ e 4 = e 5 ∧ e 5 = e 6 ∧
      e 6 = e 7 ∧ e 8 = e 9 := by
  decide

/-- The first steps are not strict. -/
theorem e_first_steps_not_strict :
    ¬ (∀ n, e n < e (n + 1)) := by
  intro hh
  exact (by decide : ¬ e 0 < e 1) (hh 0)

/-- `e` is not injective: indices 0 and 1 share
    the value 0. -/
theorem e_not_injective :
    ¬ Function.Injective e := by
  intro hinj
  have heq : e 0 = e 1 := rfl
  have h01 := hinj heq
  omega

/-- Every step from index 9 on is strict: the
    added history terms include the positive
    `e (n + 8)`. -/
theorem e_strict_step (n : Nat) :
    e (n + 9) < e (n + 10) := by
  show e (n + 9) < e ((n + 1) + 9)
  rw [e_add_nine (n + 1)]
  have heq : e (n + 1 + 8) = e (n + 9) := rfl
  have heq2 : e (n + 1 + 7) = e (n + 8) := rfl
  have hpos := e_add_eight_pos n
  omega

/-- The exact step gap from index 8 on is the
    sum of the eight older history terms. -/
theorem e_gap (n : Nat) :
    e (n + 9) - e (n + 8) =
      e (n + 7) + e (n + 6) + e (n + 5)
        + e (n + 4) + e (n + 3) + e (n + 2)
        + e (n + 1) + e n := by
  rw [e_add_nine]
  omega

/-- The exact step gap from index 9 on. -/
theorem e_gap_succ (n : Nat) :
    e (n + 10) - e (n + 9) =
      e (n + 8) + e (n + 7) + e (n + 6)
        + e (n + 5) + e (n + 4) + e (n + 3)
        + e (n + 2) + e (n + 1) := by
  show e ((n + 1) + 9) - e (n + 9) =
    e (n + 8) + e (n + 7) + e (n + 6)
      + e (n + 5) + e (n + 4) + e (n + 3)
      + e (n + 2) + e (n + 1)
  rw [e_add_nine (n + 1)]
  have heq : e (n + 1 + 8) = e (n + 9) := rfl
  have heq2 : e (n + 1 + 7) = e (n + 8) := rfl
  have heq3 : e (n + 1 + 6) = e (n + 7) := rfl
  have heq4 : e (n + 1 + 5) = e (n + 6) := rfl
  have heq5 : e (n + 1 + 4) = e (n + 5) := rfl
  have heq6 : e (n + 1 + 3) = e (n + 4) := rfl
  have heq7 : e (n + 1 + 2) = e (n + 3) := rfl
  have heq8 : e (n + 1 + 1) = e (n + 2) := rfl
  omega

/-- Corridor: no step more than nonuples the
    value before it, since every history term
    is at most `e (n + 8)`. -/
theorem e_corridor (n : Nat) :
    e (n + 9) <= 9 * e (n + 8) := by
  rw [e_add_nine]
  have h1 := e_mono_step n
  have h2 := e_mono_step (n + 1)
  have h3 := e_mono_step (n + 2)
  have h4 := e_mono_step (n + 3)
  have h5 := e_mono_step (n + 4)
  have h6 := e_mono_step (n + 5)
  have h7 := e_mono_step (n + 6)
  have h8 := e_mono_step (n + 7)
  have heq : e (n + 1 + 1) = e (n + 2) := rfl
  have heq2 : e (n + 2 + 1) = e (n + 3) := rfl
  have heq3 : e (n + 3 + 1) = e (n + 4) := rfl
  have heq4 : e (n + 4 + 1) = e (n + 5) := rfl
  have heq5 : e (n + 5 + 1) = e (n + 6) := rfl
  have heq6 : e (n + 6 + 1) = e (n + 7) := rfl
  have heq7 : e (n + 7 + 1) = e (n + 8) := rfl
  omega

/-- `e` from index 9 on dominates the identity
    shifted by one: `n + 1 <= e (n + 9)`. -/
theorem e_ge (n : Nat) :
    n + 1 <= e (n + 9) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 2 <= e (n + 10)
    have hstrict := e_strict_step n
    omega

/-- Values grow without bound. -/
theorem e_unbounded (b : Nat) :
    ∃ n, b < e n := by
  refine ⟨b + 9, ?_⟩
  have hh := e_ge b
  omega

/-- The step gaps grow without bound: no
    constant step and no eventual period can
    describe `e`. -/
theorem e_gaps_unbounded (b : Nat) :
    ∃ n, b < e (n + 10) - e (n + 9) := by
  refine ⟨b + 1, ?_⟩
  rw [e_gap_succ]
  have hh := e_ge b
  have heq : e (b + 1 + 8) = e (b + 9) := rfl
  omega

/-- 3 is never hit: it falls between `e 10 = 2`
    and `e 11 = 4`, and `e` never decreases. -/
theorem e_ne_three (n : Nat) : e n ≠ 3 := by
  intro hh
  by_cases hn : n <= 10
  · have hle := e_mono_add n (10 - n)
    rw [show n + (10 - n) = 10 by omega] at hle
    have h10 : e 10 = 2 := rfl
    omega
  · have hle := e_mono_add 11 (n - 11)
    rw [show 11 + (n - 11) = n by omega] at hle
    have h11 : e 11 = 4 := rfl
    omega

/-- 5, 6 and 7 are never hit: they fall between
    `e 11 = 4` and `e 12 = 8`. -/
theorem e_ne_five_six_seven (n : Nat) :
    e n ≠ 5 ∧ e n ≠ 6 ∧ e n ≠ 7 := by
  by_cases hn : n <= 11
  · have hle := e_mono_add n (11 - n)
    rw [show n + (11 - n) = 11 by omega] at hle
    have h11 : e 11 = 4 := rfl
    omega
  · have hle := e_mono_add 12 (n - 12)
    rw [show 12 + (n - 12) = n by omega] at hle
    have h12 : e 12 = 8 := rfl
    omega

/-- 0 is hit only at indices at most 7: from
    index 8 on every value is positive. -/
theorem e_eq_zero_le (n : Nat) :
    e n = 0 -> n <= 7 := by
  intro hh
  by_cases hn : n <= 7
  · exact hn
  · have hpos := e_add_eight_pos (n - 8)
    rw [show n - 8 + 8 = n by omega] at hpos
    omega

/-- 1 is hit exactly at indices 8 and 9. -/
theorem e_eq_one (n : Nat) :
    e n = 1 -> n = 8 ∨ n = 9 := by
  intro hh
  by_cases hn : n <= 7
  · have hle := e_mono_add n (7 - n)
    rw [show n + (7 - n) = 7 by omega] at hle
    have h7 : e 7 = 0 := rfl
    omega
  · by_cases hn2 : n <= 9
    · omega
    · have hle := e_mono_add 10 (n - 10)
      rw [show 10 + (n - 10) = n by omega] at hle
      have h10 : e 10 = 2 := rfl
      omega

/-- Boundary witnesses: exact small values, the
    flat starts, and the strict rise
    afterwards. -/
theorem e_witnesses :
    e 0 = 0 ∧ e 1 = 0 ∧ e 2 = 0 ∧ e 3 = 0 ∧
    e 4 = 0 ∧ e 5 = 0 ∧ e 6 = 0 ∧ e 7 = 0 ∧
    e 8 = 1 ∧ e 9 = 1 ∧ e 10 = 2 ∧ e 11 = 4 ∧
    e 12 = 8 ∧ e 13 = 16 ∧ e 14 = 32 ∧
    e 15 = 64 ∧ e 16 = 128 ∧ e 17 = 256 ∧
    e 18 = 511 ∧
    e 0 = e 1 ∧ e 8 = e 9 ∧
    e 9 < e 10 ∧ e 10 < e 11 ∧ e 11 < e 12 ∧
    e 12 < e 13 ∧ e 13 < e 14 ∧ e 14 < e 15 ∧
    e 15 < e 16 ∧ e 16 < e 17 ∧ e 17 < e 18 := by
  decide

/-- Boundary bundle. -/
theorem boundary :
    (∀ n, e (n + 9) = e (n + 8) + e (n + 7)
      + e (n + 6) + e (n + 5) + e (n + 4)
      + e (n + 3) + e (n + 2) + e (n + 1)
      + e n) ∧
    (∀ n, e n ≠ 3) ∧
    (∀ n, e n ≠ 5 ∧ e n ≠ 6 ∧ e n ≠ 7) ∧
    (∀ b, ∃ n, b < e n) ∧
    (∀ b, ∃ n, b < e (n + 10) - e (n + 9)) := by
  exact ⟨e_add_nine, e_ne_three,
    e_ne_five_six_seven, e_unbounded,
    e_gaps_unbounded⟩

end Theorem181
