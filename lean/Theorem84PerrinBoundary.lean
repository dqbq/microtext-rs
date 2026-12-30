/- theorem-84: Nat Perrin boundary.  The Perrin sequence
  from scratch: `perrin 0 = 3`, `perrin 1 = 0`,
  `perrin 2 = 2`, and `perrin (n + 3) = perrin (n + 1) +
  perrin n`, giving 3, 0, 2, 3, 2, 5, 5, 7, 10, 12, 17,
  22, 29, 39, 51, 68, ...  It is built by iterating a
  triple state `(perrin n, perrin (n + 1), perrin (n + 2))`,
  so the recurrence is exact with no well-founded
  recursion.  Distinct from theorem-82 abundant/deficient
  (proper-divisor sums), theorem-81 centered
  hendecagonal and theorem-80 common multiples: here the
  object is a three-term linear recurrence whose middle
  seed is 0.
  Pinned: the recurrence, the first sixteen values, the
  pair invariant `2 <= a + b` and `2 <= b + c` on every
  state, zero hit exactly at index 1, `perrin n >= 2`
  from index 2 on, positivity at every index other than
  1, step-three growth `perrin (n + 1) + 2 <=
  perrin (n + 4)`, unboundedness along indices
  `3 * (k + 1)`, failure of monotonicity in both
  directions (`perrin 4 < perrin 3` yet
  `perrin 4 < perrin 5`), and concrete divisibility
  witnesses `5 | perrin 5`, `7 | perrin 7`,
  `11 | perrin 11`, `13 | perrin 13`.
  Boundary: the zero seed is the sole zero and the sole
  index below 2 past index 0 -- index 1 sits exactly on
  the boundary between the exceptional seed and the
  `>= 2` regime; divisibility `n | perrin n` at those
  prime witnesses does not extend to composites, since
  `4` does not divide `perrin 4 = 2` and `9` does not
  divide `perrin 9 = 12` (no converse is claimed).
  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry. -/

namespace Theorem84

/-- One step of the Perrin triple state:
    `(P n, P (n + 1), P (n + 2))` maps to
    `(P (n + 1), P (n + 2), P (n + 1) + P n)`, using
    `P (n + 3) = P (n + 1) + P n`. -/
def step (s : Nat × Nat × Nat) : Nat × Nat × Nat :=
  (s.2.1, s.2.2, s.1 + s.2.1)

/-- The Perrin state after `n` steps, seeded with
    `(3, 0, 2)`. -/
def state : Nat -> Nat × Nat × Nat
  | 0 => (3, 0, 2)
  | n + 1 => step (state n)

/-- The Perrin sequence:
    3, 0, 2, 3, 2, 5, 5, 7, 10, 12, 17, 22, ... -/
def perrin (n : Nat) : Nat := (state n).1

theorem perrin_zero : perrin 0 = 3 := by decide
theorem perrin_one : perrin 1 = 0 := by decide
theorem perrin_two : perrin 2 = 2 := by decide
theorem perrin_three : perrin 3 = 3 := by decide
theorem perrin_four : perrin 4 = 2 := by decide
theorem perrin_five : perrin 5 = 5 := by decide
theorem perrin_six : perrin 6 = 5 := by decide
theorem perrin_seven : perrin 7 = 7 := by decide
theorem perrin_eight : perrin 8 = 10 := by decide
theorem perrin_nine : perrin 9 = 12 := by decide
theorem perrin_ten : perrin 10 = 17 := by decide
theorem perrin_eleven : perrin 11 = 22 := by decide
theorem perrin_twelve : perrin 12 = 29 := by decide
theorem perrin_thirteen : perrin 13 = 39 := by decide
theorem perrin_fourteen : perrin 14 = 51 := by decide
theorem perrin_fifteen : perrin 15 = 68 := by decide

/-- The defining recurrence, exact: three steps of the
    state put `perrin n + perrin (n + 1)` in the first
    component. -/
theorem perrin_add_three (n : Nat) :
    perrin (n + 3) = perrin (n + 1) + perrin n := by
  show (state n).1 + (state n).2.1 =
    (state n).2.1 + (state n).1
  omega

/-- Pair invariant on every state: consecutive
    components always sum to at least 2, even though the
    middle seed itself is 0. -/
theorem state_pair (n : Nat) :
    2 <= (state n).1 + (state n).2.1 ∧
      2 <= (state n).2.1 + (state n).2.2 := by
  induction n with
  | zero => decide
  | succ n ih =>
      obtain ⟨h1, h2⟩ := ih
      show 2 <= (state n).2.1 + (state n).2.2 ∧
        2 <= (state n).2.2 + ((state n).1 + (state n).2.1)
      exact ⟨h2, by omega⟩

/-- From index 2 on, every Perrin value is at least 2:
    index 2 is the seed 2, and every later value is a
    pair sum covered by the invariant. -/
theorem two_le_perrin_add_two (n : Nat) :
    2 <= perrin (n + 2) := by
  cases n with
  | zero => decide
  | succ n =>
      show 2 <= perrin (n + 3)
      rw [perrin_add_three n]
      have h := (state_pair n).1
      show 2 <= (state n).2.1 + (state n).1
      omega

/-- Zero is hit exactly at index 1, the middle seed. -/
theorem perrin_eq_zero_iff {n : Nat} :
    perrin n = 0 ↔ n = 1 := by
  constructor
  · intro h
    cases n with
    | zero => exact absurd h (by decide)
    | succ n =>
        cases n with
        | zero => rfl
        | succ n =>
            exfalso
            change perrin (n + 2) = 0 at h
            have h2 := two_le_perrin_add_two n
            omega
  · intro h
    subst h
    exact perrin_one

/-- Every index other than 1 has a positive value. -/
theorem perrin_pos_of_ne_one {n : Nat} (hn : n ≠ 1) :
    0 < perrin n := by
  cases n with
  | zero => decide
  | succ n =>
      cases n with
      | zero => exact absurd rfl hn
      | succ n =>
          change 0 < perrin (n + 2)
          have h2 := two_le_perrin_add_two n
          omega

/-- Step-three growth past the zero seed: shifting the
    index by 3 adds at least 2, because the recurrence
    adds a value that is already at least 2. -/
theorem perrin_add_three_growth (n : Nat) :
    perrin (n + 1) + 2 <= perrin (n + 4) := by
  show perrin (n + 1) + 2 <= perrin (n + 1 + 3)
  rw [perrin_add_three (n + 1)]
  have h2 := two_le_perrin_add_two n
  show perrin (n + 1) + 2 <= perrin (n + 2) + perrin (n + 1)
  omega

/-- Unboundedness along indices `3 * (k + 1)`: each
    block of three indices adds at least 2. -/
theorem perrin_unbounded (k : Nat) :
    3 + 2 * k <= perrin (3 * (k + 1)) := by
  induction k with
  | zero => decide
  | succ k ih =>
      have h := perrin_add_three_growth (3 * k + 2)
      rw [show 3 * (k + 1) = (3 * k + 2) + 1 from by
        omega] at ih
      rw [show 3 * (k + 1 + 1) = (3 * k + 2) + 4 from by
        omega]
      omega

/-- Not monotone: the value falls from index 3 to 4. -/
theorem perrin_not_monotone :
    ¬ ∀ a b : Nat, a <= b -> perrin a <= perrin b := by
  intro h
  have hle := h 3 4 (by omega)
  rw [perrin_three, perrin_four] at hle
  omega

/-- Not antitone either: the value rises from index 4
    to 5. -/
theorem perrin_not_antitone :
    ¬ ∀ a b : Nat, a <= b -> perrin b <= perrin a := by
  intro h
  have hle := h 4 5 (by omega)
  rw [perrin_five, perrin_four] at hle
  omega

/-- Concrete divisibility witnesses at prime indices. -/
theorem five_dvd_perrin_five : 5 ∣ perrin 5 := by decide

theorem seven_dvd_perrin_seven : 7 ∣ perrin 7 := by
  decide

theorem eleven_dvd_perrin_eleven : 11 ∣ perrin 11 := by
  decide

theorem thirteen_dvd_perrin_thirteen :
    13 ∣ perrin 13 := by decide

/-- Boundary: index 1 is the sole zero and the sole
    index past 0 below the `>= 2` regime; the sequence
    falls then rises around index 4, so it is monotone
    in neither direction; and divisibility `n | perrin n`
    at the prime witnesses 5, 7, 11, 13 does not extend
    to the composites 4 and 9. -/
theorem boundary :
    perrin 1 = 0 ∧ perrin 0 = 3 ∧ perrin 2 = 2 ∧
      (∀ n : Nat, perrin n = 0 ↔ n = 1) ∧
      (∀ n : Nat, 2 <= perrin (n + 2)) ∧
      perrin 4 < perrin 3 ∧ perrin 4 < perrin 5 ∧
      5 ∣ perrin 5 ∧ 7 ∣ perrin 7 ∧
      ¬ (4 ∣ perrin 4) ∧ ¬ (9 ∣ perrin 9) := by
  refine ⟨perrin_one, perrin_zero, perrin_two,
    fun n => perrin_eq_zero_iff,
    two_le_perrin_add_two, by decide, by decide,
    five_dvd_perrin_five, seven_dvd_perrin_seven,
    by decide, by decide⟩

end Theorem84
