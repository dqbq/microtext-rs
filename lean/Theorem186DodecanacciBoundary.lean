/-
  theorem-186: Nat Dodecanacci boundary.

  e 0 = 0, ..., e 10 = 0, e 11 = 1,
  e (n + 12) = e (n + 11) + e (n + 10)
    + e (n + 9) + e (n + 8) + e (n + 7)
    + e (n + 6) + e (n + 5) + e (n + 4)
    + e (n + 3) + e (n + 2) + e (n + 1)
    + e n,
  defined recursively from scratch (values 0
  repeated eleven times, then 1, 1, 2, 4, 8,
  16, 32, 64, 128, 256, 512, 1024, 2048,
  4095, ...).
  Distinct from Fibonacci, Tribonacci,
  Tetranacci (Theorem155), Pentanacci
  (Theorem170), Hexanacci (Theorem171),
  Heptanacci (Theorem173), Octonacci
  (Theorem178), Nonanacci (Theorem181),
  Decanacci (Theorem180) and Undecanacci
  (Theorem184): no twelve-term recurrence
  file existed in lean/ (absence verified by
  GitHub API lean/ listing and fresh clone
  at 002e341; theorem-185 stopped on a flag
  and landed nothing).
  Facts pinned here: the recurrence, positivity
  from index 11, monotone steps everywhere, the
  flat starts 0 repeated eleven times and 1, 1
  (so the first steps are not strict and e is
  not injective), every step from index 12 on
  is strict, the exact gap, the corridor
  e (n + 12) <= 12 * e (n + 11),
  n + 1 <= e (n + 12), 3, 5, 6 and 7 never hit,
  0 hit only at indices at most 10, 1 hit
  exactly at indices 11 and 12, and unbounded
  values and gaps.

  The boundary: remembering twelve terms still
  starts flat and still skips values (3 between
  2 and 4; 5, 6 and 7 between 4 and 8), while
  no step more than twelve-tuples the value
  before it.
  Classical prior art.  Condition 8: no novelty
  claim, no AGI claim, C-003 stays suspended /
  unestablished.
  Core Lean only: no imports, no Mathlib,
  no sorry.
-/

namespace Theorem186

/-- Dodecanacci numbers, defined from scratch:
    eleven zero seeds, then a one, then the sum
    of the previous twelve values. -/
def e : Nat -> Nat
  | 0 => 0
  | 1 => 0
  | 2 => 0
  | 3 => 0
  | 4 => 0
  | 5 => 0
  | 6 => 0
  | 7 => 0
  | 8 => 0
  | 9 => 0
  | 10 => 0
  | 11 => 1
  | n + 12 => e (n + 11) + e (n + 10) + e (n + 9)
      + e (n + 8) + e (n + 7) + e (n + 6)
      + e (n + 5) + e (n + 4) + e (n + 3)
      + e (n + 2) + e (n + 1) + e n

theorem e_zero : e 0 = 0 := rfl
theorem e_ten : e 10 = 0 := rfl
theorem e_eleven : e 11 = 1 := rfl
theorem e_twelve : e 12 = 1 := rfl
theorem e_thirteen : e 13 = 2 := rfl
theorem e_fourteen : e 14 = 4 := rfl
theorem e_fifteen : e 15 = 8 := rfl
theorem e_sixteen : e 16 = 16 := rfl
theorem e_seventeen : e 17 = 32 := rfl
theorem e_eighteen : e 18 = 64 := rfl
theorem e_nineteen : e 19 = 128 := rfl
theorem e_twenty : e 20 = 256 := rfl
theorem e_twenty_one : e 21 = 512 := rfl
theorem e_twenty_two : e 22 = 1024 := rfl
theorem e_twenty_three : e 23 = 2048 := rfl
theorem e_twenty_four : e 24 = 4095 := rfl

theorem e_add_twelve (n : Nat) :
    e (n + 12) = e (n + 11) + e (n + 10)
      + e (n + 9) + e (n + 8) + e (n + 7)
      + e (n + 6) + e (n + 5) + e (n + 4)
      + e (n + 3) + e (n + 2) + e (n + 1)
      + e n := rfl

/-- Every value from index 11 on is positive. -/
theorem e_add_eleven_pos (n : Nat) :
    1 <= e (n + 11) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 1 <= e (n + 12)
    rw [e_add_twelve]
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
                  cases n with
                  | zero => decide
                  | succ n =>
                    cases n with
                    | zero => decide
                    | succ n =>
                      cases n with
                      | zero => decide
                      | succ n =>
                        show e (n + 11) <= e (n + 12)
                        rw [e_add_twelve]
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

/-- The flat starts: `e` repeats 0 eleven times
    and 1 twice. -/
theorem e_repeats :
    e 0 = e 1 ∧ e 9 = e 10 ∧ e 11 = e 12 := by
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

/-- Every step from index 12 on is strict. -/
theorem e_strict_step (n : Nat) :
    e (n + 12) < e (n + 13) := by
  show e (n + 12) < e ((n + 1) + 12)
  rw [e_add_twelve (n + 1)]
  have heq : e (n + 1 + 11) = e (n + 12) := rfl
  have heq2 : e (n + 1 + 10) = e (n + 11) := rfl
  have hpos := e_add_eleven_pos n
  omega

/-- The exact step gap from index 11 on is the
    sum of the eleven older history terms. -/
theorem e_gap (n : Nat) :
    e (n + 12) - e (n + 11) =
      e (n + 10) + e (n + 9) + e (n + 8)
        + e (n + 7) + e (n + 6) + e (n + 5)
        + e (n + 4) + e (n + 3) + e (n + 2)
        + e (n + 1) + e n := by
  rw [e_add_twelve]
  omega

/-- The exact step gap from index 12 on. -/
theorem e_gap_succ (n : Nat) :
    e (n + 13) - e (n + 12) =
      e (n + 11) + e (n + 10) + e (n + 9)
        + e (n + 8) + e (n + 7) + e (n + 6)
        + e (n + 5) + e (n + 4) + e (n + 3)
        + e (n + 2) + e (n + 1) := by
  show e ((n + 1) + 12) - e (n + 12) =
    e (n + 11) + e (n + 10) + e (n + 9)
      + e (n + 8) + e (n + 7) + e (n + 6)
      + e (n + 5) + e (n + 4) + e (n + 3)
      + e (n + 2) + e (n + 1)
  rw [e_add_twelve (n + 1)]
  have heq : e (n + 1 + 11) = e (n + 12) := rfl
  have heq2 : e (n + 1 + 10) = e (n + 11) := rfl
  have heq3 : e (n + 1 + 9) = e (n + 10) := rfl
  have heq4 : e (n + 1 + 8) = e (n + 9) := rfl
  have heq5 : e (n + 1 + 7) = e (n + 8) := rfl
  have heq6 : e (n + 1 + 6) = e (n + 7) := rfl
  have heq7 : e (n + 1 + 5) = e (n + 6) := rfl
  have heq8 : e (n + 1 + 4) = e (n + 5) := rfl
  have heq9 : e (n + 1 + 3) = e (n + 4) := rfl
  have heq10 : e (n + 1 + 2) = e (n + 3) := rfl
  have heq11 : e (n + 1 + 1) = e (n + 2) := rfl
  omega

/-- Corridor: no step more than twelve-tuples
    the value before it. -/
theorem e_corridor (n : Nat) :
    e (n + 12) <= 12 * e (n + 11) := by
  rw [e_add_twelve]
  have h1 := e_mono_step n
  have h2 := e_mono_step (n + 1)
  have h3 := e_mono_step (n + 2)
  have h4 := e_mono_step (n + 3)
  have h5 := e_mono_step (n + 4)
  have h6 := e_mono_step (n + 5)
  have h7 := e_mono_step (n + 6)
  have h8 := e_mono_step (n + 7)
  have h9 := e_mono_step (n + 8)
  have h10 := e_mono_step (n + 9)
  have h11 := e_mono_step (n + 10)
  have heq : e (n + 1 + 1) = e (n + 2) := rfl
  have heq2 : e (n + 2 + 1) = e (n + 3) := rfl
  have heq3 : e (n + 3 + 1) = e (n + 4) := rfl
  have heq4 : e (n + 4 + 1) = e (n + 5) := rfl
  have heq5 : e (n + 5 + 1) = e (n + 6) := rfl
  have heq6 : e (n + 6 + 1) = e (n + 7) := rfl
  have heq7 : e (n + 7 + 1) = e (n + 8) := rfl
  have heq8 : e (n + 8 + 1) = e (n + 9) := rfl
  have heq9 : e (n + 9 + 1) = e (n + 10) := rfl
  have heq10 : e (n + 10 + 1) = e (n + 11) := rfl
  omega

/-- `e` from index 12 on dominates the identity
    shifted by one. -/
theorem e_ge (n : Nat) :
    n + 1 <= e (n + 12) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 2 <= e (n + 13)
    have hstrict := e_strict_step n
    omega

/-- Values grow without bound. -/
theorem e_unbounded (b : Nat) :
    ∃ n, b < e n := by
  refine ⟨b + 12, ?_⟩
  have hh := e_ge b
  omega

/-- The step gaps grow without bound. -/
theorem e_gaps_unbounded (b : Nat) :
    ∃ n, b < e (n + 13) - e (n + 12) := by
  refine ⟨b + 1, ?_⟩
  rw [e_gap_succ]
  have hh := e_ge b
  have heq : e (b + 1 + 11) = e (b + 12) := rfl
  omega

/-- 3 is never hit. -/
theorem e_ne_three (n : Nat) : e n ≠ 3 := by
  intro hh
  by_cases hn : n <= 13
  · have hle := e_mono_add n (13 - n)
    rw [show n + (13 - n) = 13 by omega] at hle
    have h13 : e 13 = 2 := rfl
    omega
  · have hle := e_mono_add 14 (n - 14)
    rw [show 14 + (n - 14) = n by omega] at hle
    have h14 : e 14 = 4 := rfl
    omega

/-- 5, 6 and 7 are never hit. -/
theorem e_ne_five_six_seven (n : Nat) :
    e n ≠ 5 ∧ e n ≠ 6 ∧ e n ≠ 7 := by
  by_cases hn : n <= 14
  · have hle := e_mono_add n (14 - n)
    rw [show n + (14 - n) = 14 by omega] at hle
    have h14 : e 14 = 4 := rfl
    omega
  · have hle := e_mono_add 15 (n - 15)
    rw [show 15 + (n - 15) = n by omega] at hle
    have h15 : e 15 = 8 := rfl
    omega

/-- 0 is hit only at indices at most 10. -/
theorem e_eq_zero_le (n : Nat) :
    e n = 0 -> n <= 10 := by
  intro hh
  by_cases hn : n <= 10
  · exact hn
  · have hpos := e_add_eleven_pos (n - 11)
    rw [show n - 11 + 11 = n by omega] at hpos
    omega

/-- 1 is hit exactly at indices 11 and 12. -/
theorem e_eq_one (n : Nat) :
    e n = 1 -> n = 11 ∨ n = 12 := by
  intro hh
  by_cases hn : n <= 10
  · have hle := e_mono_add n (10 - n)
    rw [show n + (10 - n) = 10 by omega] at hle
    have h10 : e 10 = 0 := rfl
    omega
  · by_cases hn2 : n <= 12
    · omega
    · have hle := e_mono_add 13 (n - 13)
      rw [show 13 + (n - 13) = n by omega] at hle
      have h13 : e 13 = 2 := rfl
      omega

/-- Boundary witnesses. -/
theorem e_witnesses :
    e 0 = 0 ∧ e 10 = 0 ∧ e 11 = 1 ∧ e 12 = 1 ∧
    e 13 = 2 ∧ e 14 = 4 ∧ e 15 = 8 ∧
    e 21 = 512 ∧ e 22 = 1024 ∧ e 23 = 2048 ∧
    e 24 = 4095 ∧
    e 0 = e 1 ∧ e 11 = e 12 ∧
    e 12 < e 13 ∧ e 13 < e 14 ∧ e 23 < e 24 := by
  decide

/-- Boundary bundle. -/
theorem boundary :
    (∀ n, e (n + 12) = e (n + 11) + e (n + 10)
      + e (n + 9) + e (n + 8) + e (n + 7)
      + e (n + 6) + e (n + 5) + e (n + 4)
      + e (n + 3) + e (n + 2) + e (n + 1)
      + e n) ∧
    (∀ n, e n ≠ 3) ∧
    (∀ n, e n ≠ 5 ∧ e n ≠ 6 ∧ e n ≠ 7) ∧
    (∀ b, ∃ n, b < e n) ∧
    (∀ b, ∃ n, b < e (n + 13) - e (n + 12)) := by
  exact ⟨e_add_twelve, e_ne_three,
    e_ne_five_six_seven, e_unbounded,
    e_gaps_unbounded⟩

end Theorem186
