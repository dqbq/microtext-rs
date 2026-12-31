/-
  theorem-173: Nat Heptanacci boundary.

  h 0 = 0, h 1 = 0, h 2 = 0, h 3 = 0, h 4 = 0,
  h 5 = 0, h 6 = 1,
  h (n + 7) = h (n + 6) + h (n + 5) + h (n + 4)
    + h (n + 3) + h (n + 2) + h (n + 1) + h n,
  defined recursively from scratch (values 0, 0,
  0, 0, 0, 0, 1, 1, 2, 4, 8, 16, 32, 64, 127,
  253, ...).
  Distinct from Fibonacci, Tribonacci,
  Tetranacci (Theorem155), Pentanacci
  (Theorem170), Hexanacci (Theorem171) and
  lean-108 unzip: no Heptanacci file existed in
  lean/ (absence verified by grep on a fresh
  clone at b38656a, heptanacci = 0 hits in
  lean/, .github/ and docs/).
  Facts pinned here: the recurrence, positivity
  from index 6, monotone steps everywhere, the
  flat starts 0, 0, 0, 0, 0, 0 and 1, 1 (so the
  first steps are not strict and h is not
  injective), every step from index 7 on is
  strict, the exact gap h (n + 7) - h (n + 6)
    = h (n + 5) + h (n + 4) + h (n + 3)
      + h (n + 2) + h (n + 1) + h n,
  the corridor h (n + 7) <= 7 * h (n + 6),
  n + 1 <= h (n + 7), 3, 5, 6 and 7 never hit,
  0 hit only at indices at most 5, 1 hit
  exactly at indices 6 and 7, and unbounded
  values and gaps.

  The boundary: remembering seven terms still
  starts flat and still skips values (3 between
  2 and 4; 5, 6 and 7 between 4 and 8), while
  no step more than septuples the value
  before it.
  Classical prior art.  Condition 8: no novelty
  claim, no AGI claim.  Core Lean only: no
  imports, no Mathlib, no sorry.
-/

namespace Theorem173

/-- Heptanacci numbers, defined from scratch:
    six zero seeds, then a one, then the sum
    of the previous seven values. -/
def h : Nat -> Nat
  | 0 => 0
  | 1 => 0
  | 2 => 0
  | 3 => 0
  | 4 => 0
  | 5 => 0
  | 6 => 1
  | n + 7 => h (n + 6) + h (n + 5) + h (n + 4)
      + h (n + 3) + h (n + 2) + h (n + 1) + h n

theorem h_zero : h 0 = 0 := rfl
theorem h_one : h 1 = 0 := rfl
theorem h_two : h 2 = 0 := rfl
theorem h_three : h 3 = 0 := rfl
theorem h_four : h 4 = 0 := rfl
theorem h_five : h 5 = 0 := rfl
theorem h_six : h 6 = 1 := rfl
theorem h_seven : h 7 = 1 := rfl
theorem h_eight : h 8 = 2 := rfl
theorem h_nine : h 9 = 4 := rfl
theorem h_ten : h 10 = 8 := rfl
theorem h_eleven : h 11 = 16 := rfl
theorem h_twelve : h 12 = 32 := rfl
theorem h_thirteen : h 13 = 64 := rfl
theorem h_fourteen : h 14 = 127 := rfl
theorem h_fifteen : h 15 = 253 := rfl

theorem h_add_seven (n : Nat) :
    h (n + 7) = h (n + 6) + h (n + 5) + h (n + 4)
      + h (n + 3) + h (n + 2) + h (n + 1)
      + h n := rfl

/-- Every value from index 6 on is positive. -/
theorem h_add_six_pos (n : Nat) :
    1 <= h (n + 6) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 1 <= h (n + 7)
    rw [h_add_seven]
    omega

/-- Monotone step: consecutive values never
    decrease, flat starts included. -/
theorem h_mono_step (n : Nat) :
    h n <= h (n + 1) := by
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
              show h (n + 6) <= h (n + 7)
              rw [h_add_seven]
              omega

/-- Adding to the index never decreases the
    value. -/
theorem h_mono_add (m k : Nat) :
    h m <= h (m + k) := by
  induction k with
  | zero =>
    show h m <= h m
    omega
  | succ k ih =>
    have hstep := h_mono_step (m + k)
    have heq : h (m + (k + 1)) = h (m + k + 1) := rfl
    omega

/-- The flat starts: `h` repeats 0 six times
    and 1 twice. -/
theorem h_repeats :
    h 0 = h 1 ∧ h 1 = h 2 ∧ h 2 = h 3 ∧
      h 3 = h 4 ∧ h 4 = h 5 ∧ h 6 = h 7 := by
  decide

/-- The first steps are not strict. -/
theorem h_first_steps_not_strict :
    ¬ (∀ n, h n < h (n + 1)) := by
  intro hh
  exact (by decide : ¬ h 0 < h 1) (hh 0)

/-- `h` is not injective: indices 0 and 1 share
    the value 0. -/
theorem h_not_injective :
    ¬ Function.Injective h := by
  intro hinj
  have heq : h 0 = h 1 := rfl
  have h01 := hinj heq
  omega

/-- Every step from index 7 on is strict: the
    added history terms include the positive
    `h (n + 6)`. -/
theorem h_strict_step (n : Nat) :
    h (n + 7) < h (n + 8) := by
  show h (n + 7) < h ((n + 1) + 7)
  rw [h_add_seven (n + 1)]
  have heq : h (n + 1 + 6) = h (n + 7) := rfl
  have heq2 : h (n + 1 + 5) = h (n + 6) := rfl
  have hpos := h_add_six_pos n
  omega

/-- The exact step gap from index 6 on is the
    sum of the six older history terms. -/
theorem h_gap (n : Nat) :
    h (n + 7) - h (n + 6) =
      h (n + 5) + h (n + 4) + h (n + 3)
        + h (n + 2) + h (n + 1) + h n := by
  rw [h_add_seven]
  omega

/-- The exact step gap from index 7 on. -/
theorem h_gap_succ (n : Nat) :
    h (n + 8) - h (n + 7) =
      h (n + 6) + h (n + 5) + h (n + 4)
        + h (n + 3) + h (n + 2) + h (n + 1) := by
  show h ((n + 1) + 7) - h (n + 7) =
    h (n + 6) + h (n + 5) + h (n + 4)
      + h (n + 3) + h (n + 2) + h (n + 1)
  rw [h_add_seven (n + 1)]
  have heq : h (n + 1 + 6) = h (n + 7) := rfl
  have heq2 : h (n + 1 + 5) = h (n + 6) := rfl
  have heq3 : h (n + 1 + 4) = h (n + 5) := rfl
  have heq4 : h (n + 1 + 3) = h (n + 4) := rfl
  have heq5 : h (n + 1 + 2) = h (n + 3) := rfl
  have heq6 : h (n + 1 + 1) = h (n + 2) := rfl
  omega

/-- Corridor: no step more than septuples the
    value before it, since every history term
    is at most `h (n + 6)`. -/
theorem h_corridor (n : Nat) :
    h (n + 7) <= 7 * h (n + 6) := by
  rw [h_add_seven]
  have h1 := h_mono_step n
  have h2 := h_mono_step (n + 1)
  have h3 := h_mono_step (n + 2)
  have h4 := h_mono_step (n + 3)
  have h5 := h_mono_step (n + 4)
  have h6 := h_mono_step (n + 5)
  have heq : h (n + 1 + 1) = h (n + 2) := rfl
  have heq2 : h (n + 2 + 1) = h (n + 3) := rfl
  have heq3 : h (n + 3 + 1) = h (n + 4) := rfl
  have heq4 : h (n + 4 + 1) = h (n + 5) := rfl
  have heq5 : h (n + 5 + 1) = h (n + 6) := rfl
  omega

/-- `h` from index 7 on dominates the identity
    shifted by one: `n + 1 <= h (n + 7)`. -/
theorem h_ge (n : Nat) :
    n + 1 <= h (n + 7) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 2 <= h (n + 8)
    have hstrict := h_strict_step n
    omega

/-- Values grow without bound. -/
theorem h_unbounded (b : Nat) :
    ∃ n, b < h n := by
  refine ⟨b + 7, ?_⟩
  have hh := h_ge b
  omega

/-- The step gaps grow without bound: no
    constant step and no eventual period can
    describe `h`. -/
theorem h_gaps_unbounded (b : Nat) :
    ∃ n, b < h (n + 8) - h (n + 7) := by
  refine ⟨b + 1, ?_⟩
  rw [h_gap_succ]
  have hh := h_ge b
  have heq : h (b + 1 + 6) = h (b + 7) := rfl
  omega

/-- 3 is never hit: it falls between `h 8 = 2`
    and `h 9 = 4`, and `h` never decreases. -/
theorem h_ne_three (n : Nat) : h n ≠ 3 := by
  intro hh
  by_cases hn : n <= 8
  · have hle := h_mono_add n (8 - n)
    rw [show n + (8 - n) = 8 by omega] at hle
    have h8 : h 8 = 2 := rfl
    omega
  · have hle := h_mono_add 9 (n - 9)
    rw [show 9 + (n - 9) = n by omega] at hle
    have h9 : h 9 = 4 := rfl
    omega

/-- 5, 6 and 7 are never hit: they fall between
    `h 9 = 4` and `h 10 = 8`. -/
theorem h_ne_five_six_seven (n : Nat) :
    h n ≠ 5 ∧ h n ≠ 6 ∧ h n ≠ 7 := by
  by_cases hn : n <= 9
  · have hle := h_mono_add n (9 - n)
    rw [show n + (9 - n) = 9 by omega] at hle
    have h9 : h 9 = 4 := rfl
    omega
  · have hle := h_mono_add 10 (n - 10)
    rw [show 10 + (n - 10) = n by omega] at hle
    have h10 : h 10 = 8 := rfl
    omega

/-- 0 is hit only at indices at most 5: from
    index 6 on every value is positive. -/
theorem h_eq_zero_le (n : Nat) :
    h n = 0 -> n <= 5 := by
  intro hh
  by_cases hn : n <= 5
  · exact hn
  · have hpos := h_add_six_pos (n - 6)
    rw [show n - 6 + 6 = n by omega] at hpos
    omega

/-- 1 is hit exactly at indices 6 and 7. -/
theorem h_eq_one (n : Nat) :
    h n = 1 -> n = 6 ∨ n = 7 := by
  intro hh
  by_cases hn : n <= 5
  · have hle := h_mono_add n (5 - n)
    rw [show n + (5 - n) = 5 by omega] at hle
    have h5 : h 5 = 0 := rfl
    omega
  · by_cases hn2 : n <= 7
    · omega
    · have hle := h_mono_add 8 (n - 8)
      rw [show 8 + (n - 8) = n by omega] at hle
      have h8 : h 8 = 2 := rfl
      omega

/-- Boundary witnesses: exact small values, the
    flat starts, and the strict rise
    afterwards. -/
theorem h_witnesses :
    h 0 = 0 ∧ h 1 = 0 ∧ h 2 = 0 ∧ h 3 = 0 ∧
    h 4 = 0 ∧ h 5 = 0 ∧ h 6 = 1 ∧ h 7 = 1 ∧
    h 8 = 2 ∧ h 9 = 4 ∧ h 10 = 8 ∧
    h 11 = 16 ∧ h 12 = 32 ∧ h 13 = 64 ∧
    h 14 = 127 ∧ h 15 = 253 ∧
    h 0 = h 1 ∧ h 6 = h 7 ∧
    h 7 < h 8 ∧ h 8 < h 9 ∧ h 9 < h 10 ∧
    h 10 < h 11 ∧ h 11 < h 12 ∧ h 12 < h 13 ∧
    h 13 < h 14 ∧ h 14 < h 15 := by
  decide

/-- Boundary bundle. -/
theorem boundary :
    (∀ n, h (n + 7) = h (n + 6) + h (n + 5)
      + h (n + 4) + h (n + 3) + h (n + 2)
      + h (n + 1) + h n) ∧
    (∀ n, h n ≠ 3) ∧
    (∀ n, h n ≠ 5 ∧ h n ≠ 6 ∧ h n ≠ 7) ∧
    (∀ b, ∃ n, b < h n) ∧
    (∀ b, ∃ n, b < h (n + 8) - h (n + 7)) := by
  exact ⟨h_add_seven, h_ne_three,
    h_ne_five_six_seven, h_unbounded,
    h_gaps_unbounded⟩

end Theorem173
