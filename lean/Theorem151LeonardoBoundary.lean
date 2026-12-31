/-
  theorem-151 (lean-88): Nat Leonardo boundary.

  leo 0 = 1, leo 1 = 1,
  leo (n + 2) = leo (n + 1) + leo n + 1,
  defined recursively from scratch (values 1, 1,
  3, 5, 9, 15, 25, 41, 67, ...).  Distinct from
  Theorem149 (centred 48-gonal) and lean-86
  theorem-150 (Jacobsthal-Lucas): no Leonardo
  file existed in lean/ (absence verified by grep
  on a fresh clone at 0ba7b4a, leonardo /
  Theorem151 / theorem-151 = 0 hits in lean/ and
  .github/).  Perrin already existed as
  theorem-84, so that first topic was withdrawn
  in favour of this one.  Facts pinned here: the
  recurrence, positivity everywhere, every value
  odd, the equal first pair leo 0 = leo 1 (so the
  first step is not strict and leo is not
  injective), every step from leo 1 on is strict,
  n + 1 <= leo (n + 1), the exact gap
  leo (n + 2) - leo (n + 1) = leo n + 1, and
  unbounded values and gaps.

  The boundary: leo repeats once at the very
  start (1 then 1) and never repeats or falls
  again; it stays odd forever, with gaps exactly
  one more than the value two steps back, so no
  eventual period or constant step can describe
  it.  Classical prior art.  Condition 8: no
  novelty claim.  Core Lean only: no imports, no
  Mathlib, no sorry.
-/

namespace Theorem151

/-- Leonardo numbers, defined from scratch:
    `leo 0 = 1`, `leo 1 = 1`,
    `leo (n + 2) = leo (n + 1) + leo n + 1`. -/
def leo : Nat -> Nat
  | 0 => 1
  | 1 => 1
  | n + 2 => leo (n + 1) + leo n + 1

theorem leo_zero : leo 0 = 1 := rfl

theorem leo_one : leo 1 = 1 := rfl

theorem leo_two : leo 2 = 3 := rfl

theorem leo_three : leo 3 = 5 := rfl

theorem leo_four : leo 4 = 9 := rfl

theorem leo_five : leo 5 = 15 := rfl

theorem leo_six : leo 6 = 25 := rfl

theorem leo_seven : leo 7 = 41 := rfl

theorem leo_eight : leo 8 = 67 := rfl

theorem leo_succ_succ (n : Nat) :
    leo (n + 2) = leo (n + 1) + leo n + 1 := rfl

/-- Consecutive values are both positive. -/
theorem leo_pair_pos (n : Nat) :
    0 < leo n ∧ 0 < leo (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    refine ⟨ih.2, ?_⟩
    show 0 < leo (n + 2)
    rw [leo_succ_succ]
    omega

/-- Every value is positive: `leo` never hits 0. -/
theorem leo_pos (n : Nat) : 0 < leo n :=
  (leo_pair_pos n).1

/-- The equal first pair: `leo` repeats 1. -/
theorem leo_repeat : leo 0 = leo 1 := rfl

/-- The first step is not strict. -/
theorem leo_first_step_not_strict :
    ¬ (∀ n, leo n < leo (n + 1)) := by
  intro h
  exact (by decide : ¬ leo 0 < leo 1) (h 0)

/-- `leo` is not injective: indices 0 and 1
    share the value 1. -/
theorem leo_not_injective :
    ¬ (∀ a b, leo a = leo b -> a = b) := by
  intro h
  exact (by decide : ¬ (0 : Nat) = 1) (h 0 1 rfl)

/-- Every step from `leo 1` on is strict: after
    the initial repeat, leo never falls or
    repeats again. -/
theorem leo_strict_step (n : Nat) :
    leo (n + 1) < leo (n + 2) := by
  rw [leo_succ_succ]
  have h := leo_pos n
  omega

/-- Monotone step from `leo 1` on. -/
theorem leo_mono_step (n : Nat) :
    leo (n + 1) <= leo (n + 2) := by
  have h := leo_strict_step n
  omega

/-- Each value from `leo 2` on dominates the sum
    of the two values before it. -/
theorem leo_succ_succ_ge_sum (n : Nat) :
    leo (n + 1) + leo n <= leo (n + 2) := by
  rw [leo_succ_succ]
  omega

/-- Consecutive values are both odd. -/
theorem leo_pair_odd (n : Nat) :
    (∃ a, leo n = 2 * a + 1) ∧
    (∃ b, leo (n + 1) = 2 * b + 1) := by
  induction n with
  | zero => exact ⟨⟨0, rfl⟩, ⟨0, rfl⟩⟩
  | succ n ih =>
    obtain ⟨⟨a, ha⟩, ⟨b, hb⟩⟩ := ih
    refine ⟨⟨b, hb⟩, ?_⟩
    show ∃ c, leo (n + 2) = 2 * c + 1
    refine ⟨a + b + 1, ?_⟩
    rw [leo_succ_succ, ha, hb]
    omega

/-- Every value is odd. -/
theorem leo_odd (n : Nat) :
    ∃ a, leo n = 2 * a + 1 :=
  (leo_pair_odd n).1

/-- Odd is hit at every index:
    `leo n % 2 = 1` for all `n`. -/
theorem leo_odd_mod (n : Nat) :
    leo n % 2 = 1 := by
  obtain ⟨a, ha⟩ := leo_odd n
  rw [ha]
  omega

/-- `leo` from `leo 1` on dominates the identity
    with room: `n + 1 <= leo (n + 1)`. -/
theorem leo_ge (n : Nat) : n + 1 <= leo (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 2 <= leo (n + 2)
    have h := leo_strict_step n
    omega

/-- Values grow without bound. -/
theorem leo_unbounded (b : Nat) :
    ∃ n, b < leo n := by
  refine ⟨b + 1, ?_⟩
  have h := leo_ge b
  omega

/-- The exact step gap from `leo 1` on is one
    more than the value two steps back. -/
theorem leo_gap_eq (n : Nat) :
    leo (n + 2) - leo (n + 1) = leo n + 1 := by
  rw [leo_succ_succ]
  omega

/-- The step gaps grow without bound: no constant
    step and no eventual period can describe
    `leo`. -/
theorem leo_gaps_unbounded (b : Nat) :
    ∃ n, b < leo (n + 2) - leo (n + 1) := by
  refine ⟨b + 1, ?_⟩
  rw [leo_gap_eq]
  have h := leo_ge b
  omega

/-- Boundary witnesses: exact small values, the
    initial repeat, and the strict odd rise
    afterwards. -/
theorem leo_witnesses :
    leo 0 = 1 ∧ leo 1 = 1 ∧ leo 2 = 3 ∧
    leo 3 = 5 ∧ leo 4 = 9 ∧ leo 5 = 15 ∧
    leo 6 = 25 ∧ leo 7 = 41 ∧ leo 8 = 67 ∧
    leo 0 = leo 1 ∧
    leo 1 < leo 2 ∧ leo 2 < leo 3 ∧
    leo 3 < leo 4 ∧ leo 4 < leo 5 ∧
    leo 5 < leo 6 ∧ leo 6 < leo 7 ∧
    leo 7 < leo 8 := by
  decide

end Theorem151
