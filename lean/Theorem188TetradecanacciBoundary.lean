/-
  theorem-188: Nat Tetradecanacci boundary.

  e 0 = 0, ..., e 12 = 0, e 13 = 1,
  e (n + 14) = e (n + 13) + e (n + 12)
    + e (n + 11) + e (n + 10) + e (n + 9)
    + e (n + 8) + e (n + 7) + e (n + 6)
    + e (n + 5) + e (n + 4) + e (n + 3)
    + e (n + 2) + e (n + 1) + e n,
  defined recursively from scratch (values 0
  repeated thirteen times, then 1, 1, 2, 4, 8,
  16, 32, 64, 128, 256, 512, 1024, 2048,
  4096, ...).
  Distinct from Fibonacci, Tribonacci,
  Tetranacci (Theorem155), Pentanacci
  (Theorem170), Hexanacci (Theorem171),
  Heptanacci (Theorem173), Octonacci
  (Theorem178), Nonanacci (Theorem181),
  Decanacci (Theorem180), Undecanacci
  (Theorem184), Dodecanacci (Theorem186) and
  Tridecanacci (Theorem187): no fourteen-term
  recurrence file existed in lean/ (absence
  verified by grep for
  tetradecanacci/quattuordecanacci/theorem188
  in lean/ and .github/ on a fresh clone at
  f5bd784).
  Facts pinned here: the recurrence, positivity
  from index 13, monotone steps everywhere, the
  flat starts 0 repeated thirteen times and 1, 1
  (so the first steps are not strict and e is
  not injective), every step from index 14 on
  is strict, the exact gap, the corridor
  e (n + 14) <= 14 * e (n + 13),
  n + 1 <= e (n + 14), 3, 5, 6 and 7 never hit,
  0 hit only at indices at most 12, 1 hit
  exactly at indices 13 and 14, and unbounded
  values and gaps.

  The boundary: remembering fourteen terms still
  starts flat and still skips values (3 between
  2 and 4; 5, 6 and 7 between 4 and 8), while
  no step more than fourteen-tuples the value
  before it.
  Classical prior art.  Condition 8: no novelty
  claim, no AGI claim, C-003 stays suspended /
  unestablished.
  Core Lean only: no imports, no Mathlib,
  no sorry.
-/

namespace Theorem188

/-- Tetradecanacci numbers, defined from scratch:
    thirteen zero seeds, then a one, then the sum
    of the previous fourteen values. -/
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
  | 11 => 0
  | 12 => 0
  | 13 => 1
  | n + 14 => e (n + 13) + e (n + 12) + e (n + 11)
      + e (n + 10) + e (n + 9) + e (n + 8)
      + e (n + 7) + e (n + 6) + e (n + 5)
      + e (n + 4) + e (n + 3) + e (n + 2)
      + e (n + 1) + e n

theorem e_zero : e 0 = 0 := rfl
theorem e_twelve : e 12 = 0 := rfl
theorem e_thirteen : e 13 = 1 := rfl
theorem e_fourteen : e 14 = 1 := rfl
theorem e_fifteen : e 15 = 2 := rfl
theorem e_sixteen : e 16 = 4 := rfl
theorem e_seventeen : e 17 = 8 := rfl
theorem e_eighteen : e 18 = 16 := rfl
theorem e_nineteen : e 19 = 32 := rfl
theorem e_twenty : e 20 = 64 := rfl
theorem e_twenty_one : e 21 = 128 := rfl
theorem e_twenty_two : e 22 = 256 := rfl
theorem e_twenty_three : e 23 = 512 := rfl
theorem e_twenty_four : e 24 = 1024 := rfl
theorem e_twenty_five : e 25 = 2048 := rfl

theorem e_add_fourteen (n : Nat) :
    e (n + 14) = e (n + 13) + e (n + 12)
      + e (n + 11) + e (n + 10) + e (n + 9)
      + e (n + 8) + e (n + 7) + e (n + 6)
      + e (n + 5) + e (n + 4) + e (n + 3)
      + e (n + 2) + e (n + 1) + e n := rfl

/-- Every value from index 13 on is positive. -/
theorem e_add_thirteen_pos (n : Nat) :
    1 <= e (n + 13) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 1 <= e (n + 14)
    rw [e_add_fourteen]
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
                        cases n with
                        | zero => decide
                        | succ n =>
                          cases n with
                          | zero => decide
                          | succ n =>
                            show e (n + 13) <= e (n + 14)
                            rw [e_add_fourteen]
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

/-- The flat starts: `e` repeats 0 thirteen times
    and 1 twice. -/
theorem e_repeats :
    e 0 = e 1 ∧ e 11 = e 12 ∧ e 13 = e 14 := by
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

/-- Every step from index 14 on is strict. -/
theorem e_strict_step (n : Nat) :
    e (n + 14) < e (n + 15) := by
  show e (n + 14) < e ((n + 1) + 14)
  rw [e_add_fourteen (n + 1)]
  have heq : e (n + 1 + 13) = e (n + 14) := rfl
  have heq2 : e (n + 1 + 12) = e (n + 13) := rfl
  have hpos := e_add_thirteen_pos n
  omega

/-- The exact step gap from index 13 on is the
    sum of the thirteen older history terms. -/
theorem e_gap (n : Nat) :
    e (n + 14) - e (n + 13) =
      e (n + 12) + e (n + 11) + e (n + 10)
        + e (n + 9) + e (n + 8) + e (n + 7)
        + e (n + 6) + e (n + 5) + e (n + 4)
        + e (n + 3) + e (n + 2) + e (n + 1)
        + e n := by
  rw [e_add_fourteen]
  omega

/-- The exact step gap from index 14 on. -/
theorem e_gap_succ (n : Nat) :
    e (n + 15) - e (n + 14) =
      e (n + 13) + e (n + 12) + e (n + 11)
        + e (n + 10) + e (n + 9) + e (n + 8)
        + e (n + 7) + e (n + 6) + e (n + 5)
        + e (n + 4) + e (n + 3) + e (n + 2)
        + e (n + 1) := by
  show e ((n + 1) + 14) - e (n + 14) =
    e (n + 13) + e (n + 12) + e (n + 11)
      + e (n + 10) + e (n + 9) + e (n + 8)
      + e (n + 7) + e (n + 6) + e (n + 5)
      + e (n + 4) + e (n + 3) + e (n + 2)
      + e (n + 1)
  rw [e_add_fourteen (n + 1)]
  have heq : e (n + 1 + 13) = e (n + 14) := rfl
  have heq2 : e (n + 1 + 12) = e (n + 13) := rfl
  have heq3 : e (n + 1 + 11) = e (n + 12) := rfl
  have heq4 : e (n + 1 + 10) = e (n + 11) := rfl
  have heq5 : e (n + 1 + 9) = e (n + 10) := rfl
  have heq6 : e (n + 1 + 8) = e (n + 9) := rfl
  have heq7 : e (n + 1 + 7) = e (n + 8) := rfl
  have heq8 : e (n + 1 + 6) = e (n + 7) := rfl
  have heq9 : e (n + 1 + 5) = e (n + 6) := rfl
  have heq10 : e (n + 1 + 4) = e (n + 5) := rfl
  have heq11 : e (n + 1 + 3) = e (n + 4) := rfl
  have heq12 : e (n + 1 + 2) = e (n + 3) := rfl
  have heq13 : e (n + 1 + 1) = e (n + 2) := rfl
  omega

/-- Corridor: no step more than fourteen-tuples
    the value before it. -/
theorem e_corridor (n : Nat) :
    e (n + 14) <= 14 * e (n + 13) := by
  rw [e_add_fourteen]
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
  have h12 := e_mono_step (n + 11)
  have h13 := e_mono_step (n + 12)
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
  have heq11 : e (n + 11 + 1) = e (n + 12) := rfl
  have heq12 : e (n + 12 + 1) = e (n + 13) := rfl
  omega

/-- `e` from index 14 on dominates the identity
    shifted by one. -/
theorem e_ge (n : Nat) :
    n + 1 <= e (n + 14) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 2 <= e (n + 15)
    have hstrict := e_strict_step n
    omega

/-- Values grow without bound. -/
theorem e_unbounded (b : Nat) :
    ∃ n, b < e n := by
  refine ⟨b + 14, ?_⟩
  have hh := e_ge b
  omega

/-- The step gaps grow without bound. -/
theorem e_gaps_unbounded (b : Nat) :
    ∃ n, b < e (n + 15) - e (n + 14) := by
  refine ⟨b + 1, ?_⟩
  rw [e_gap_succ]
  have hh := e_ge b
  have heq : e (b + 1 + 13) = e (b + 14) := rfl
  omega

/-- 3 is never hit. -/
theorem e_ne_three (n : Nat) : e n ≠ 3 := by
  intro hh
  by_cases hn : n <= 15
  · have hle := e_mono_add n (15 - n)
    rw [show n + (15 - n) = 15 by omega] at hle
    have h15 : e 15 = 2 := rfl
    omega
  · have hle := e_mono_add 16 (n - 16)
    rw [show 16 + (n - 16) = n by omega] at hle
    have h16 : e 16 = 4 := rfl
    omega

/-- 5, 6 and 7 are never hit. -/
theorem e_ne_five_six_seven (n : Nat) :
    e n ≠ 5 ∧ e n ≠ 6 ∧ e n ≠ 7 := by
  by_cases hn : n <= 16
  · have hle := e_mono_add n (16 - n)
    rw [show n + (16 - n) = 16 by omega] at hle
    have h16 : e 16 = 4 := rfl
    omega
  · have hle := e_mono_add 17 (n - 17)
    rw [show 17 + (n - 17) = n by omega] at hle
    have h17 : e 17 = 8 := rfl
    omega

/-- 0 is hit only at indices at most 12. -/
theorem e_eq_zero_le (n : Nat) :
    e n = 0 -> n <= 12 := by
  intro hh
  by_cases hn : n <= 12
  · exact hn
  · have hpos := e_add_thirteen_pos (n - 13)
    rw [show n - 13 + 13 = n by omega] at hpos
    omega

/-- 1 is hit exactly at indices 13 and 14. -/
theorem e_eq_one (n : Nat) :
    e n = 1 -> n = 13 ∨ n = 14 := by
  intro hh
  by_cases hn : n <= 12
  · have hle := e_mono_add n (12 - n)
    rw [show n + (12 - n) = 12 by omega] at hle
    have h12 : e 12 = 0 := rfl
    omega
  · by_cases hn2 : n <= 14
    · omega
    · have hle := e_mono_add 15 (n - 15)
      rw [show 15 + (n - 15) = n by omega] at hle
      have h15 : e 15 = 2 := rfl
      omega

/-- Boundary witnesses. -/
theorem e_witnesses :
    e 0 = 0 ∧ e 12 = 0 ∧ e 13 = 1 ∧ e 14 = 1 ∧
    e 15 = 2 ∧ e 16 = 4 ∧ e 17 = 8 ∧
    e 23 = 512 ∧ e 24 = 1024 ∧ e 25 = 2048 ∧
    e 0 = e 1 ∧ e 13 = e 14 ∧
    e 14 < e 15 ∧ e 15 < e 16 ∧ e 24 < e 25 := by
  decide

/-- Boundary bundle. -/
theorem boundary :
    (∀ n, e (n + 14) = e (n + 13) + e (n + 12)
      + e (n + 11) + e (n + 10) + e (n + 9)
      + e (n + 8) + e (n + 7) + e (n + 6)
      + e (n + 5) + e (n + 4) + e (n + 3)
      + e (n + 2) + e (n + 1) + e n) ∧
    (∀ n, e n ≠ 3) ∧
    (∀ n, e n ≠ 5 ∧ e n ≠ 6 ∧ e n ≠ 7) ∧
    (∀ b, ∃ n, b < e n) ∧
    (∀ b, ∃ n, b < e (n + 15) - e (n + 14)) := by
  exact ⟨e_add_fourteen, e_ne_three,
    e_ne_five_six_seven, e_unbounded,
    e_gaps_unbounded⟩

end Theorem188
