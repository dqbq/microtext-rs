/-
  theorem-150 (lean-86): Nat Jacobsthal-Lucas
  boundary.

  jl 0 = 2, jl 1 = 1,
  jl (n + 2) = jl (n + 1) + 2 * jl n,
  defined recursively from scratch (values 2, 1,
  5, 7, 17, 31, 65, 127, ...).  Distinct from the
  centred-polygonal series (theorem-145 centred
  47-gonal; Theorem149 left for the theorem-148
  agent centred 48-gonal claim), from lean-85
  theorem-148 (telephone numbers) and lean-84
  theorem-147 (derangement): no Jacobsthal-Lucas
  file existed in lean/ (absence verified by grep
  on a fresh clone at 4c5047f, jacobsthal-lucas /
  Theorem150 = 0 hits in lean/ and .github/).
  Lazy caterer (theorem-51) and cake (theorem-86)
  already existed, so that first topic was
  withdrawn in favour of this one.  Facts pinned
  here: the recurrence, positivity everywhere,
  the initial dip jl 1 < jl 0 (so jl is not
  monotone), every step from jl 1 on is strict,
  jl (n + 2) >= jl (n + 1) + jl n, odd exactly
  from jl 1 on (odd iff 1 <= n), n + 1 <=
  jl (n + 1), the exact gap
  jl (n + 2) - jl (n + 1) = 2 * jl n, and
  unbounded values and gaps.

  The boundary: jl falls once at the very start
  (2 then 1) and its only even value is that
  first one; from jl 1 on it rises strictly
  forever, always odd, with gaps exactly twice
  the value two steps back, so no eventual period
  or constant step can describe it.  Classical
  prior art.  Condition 8: no novelty claim.
  Core Lean only: no imports, no Mathlib, no sorry.
-/

namespace Theorem150

/-- Jacobsthal-Lucas numbers, defined from scratch:
    `jl 0 = 2`, `jl 1 = 1`,
    `jl (n + 2) = jl (n + 1) + 2 * jl n`. -/
def jl : Nat -> Nat
  | 0 => 2
  | 1 => 1
  | n + 2 => jl (n + 1) + 2 * jl n

theorem jl_zero : jl 0 = 2 := rfl

theorem jl_one : jl 1 = 1 := rfl

theorem jl_two : jl 2 = 5 := rfl

theorem jl_three : jl 3 = 7 := rfl

theorem jl_four : jl 4 = 17 := rfl

theorem jl_five : jl 5 = 31 := rfl

theorem jl_six : jl 6 = 65 := rfl

theorem jl_seven : jl 7 = 127 := rfl

theorem jl_succ_succ (n : Nat) :
    jl (n + 2) = jl (n + 1) + 2 * jl n := rfl

/-- Consecutive values are both positive. -/
theorem jl_pair_pos (n : Nat) :
    0 < jl n ∧ 0 < jl (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    refine ⟨ih.2, ?_⟩
    show 0 < jl (n + 2)
    rw [jl_succ_succ]
    omega

/-- Every value is positive: `jl` never hits 0. -/
theorem jl_pos (n : Nat) : 0 < jl n :=
  (jl_pair_pos n).1

/-- The initial dip: `jl` falls from 2 to 1. -/
theorem jl_dip : jl 1 < jl 0 := by decide

/-- `jl` is not monotone: the first step falls. -/
theorem jl_not_mono_step :
    ¬ (∀ n, jl n <= jl (n + 1)) := by
  intro h
  exact (by decide : ¬ jl 0 <= jl 1) (h 0)

/-- Every step from `jl 1` on is strict: after the
    initial dip, jl never falls or repeats again. -/
theorem jl_strict_step (n : Nat) :
    jl (n + 1) < jl (n + 2) := by
  rw [jl_succ_succ]
  have h := jl_pos n
  omega

/-- Monotone step from `jl 1` on. -/
theorem jl_mono_step (n : Nat) :
    jl (n + 1) <= jl (n + 2) := by
  have h := jl_strict_step n
  omega

/-- Each value from `jl 2` on dominates the sum
    of the two values before it. -/
theorem jl_succ_succ_ge_sum (n : Nat) :
    jl (n + 1) + jl n <= jl (n + 2) := by
  rw [jl_succ_succ]
  omega

/-- Each value from `jl 2` on is at least twice
    the value two steps back. -/
theorem jl_succ_succ_ge_double (n : Nat) :
    2 * jl n <= jl (n + 2) := by
  rw [jl_succ_succ]
  omega

/-- Consecutive values from `jl 1` on are both
    odd. -/
theorem jl_pair_odd (n : Nat) :
    (∃ a, jl (n + 1) = 2 * a + 1) ∧
    (∃ b, jl (n + 2) = 2 * b + 1) := by
  induction n with
  | zero => exact ⟨⟨0, rfl⟩, ⟨2, rfl⟩⟩
  | succ n ih =>
    obtain ⟨⟨a, ha⟩, ⟨b, hb⟩⟩ := ih
    refine ⟨⟨b, hb⟩, ?_⟩
    show ∃ c, jl (n + 3) = 2 * c + 1
    have hrec : jl (n + 3) =
        jl (n + 2) + 2 * jl (n + 1) :=
      jl_succ_succ (n + 1)
    refine ⟨b + 2 * a + 1, ?_⟩
    rw [hrec, ha, hb]
    omega

/-- Every value from `jl 1` on is odd. -/
theorem jl_succ_odd (n : Nat) :
    ∃ a, jl (n + 1) = 2 * a + 1 :=
  (jl_pair_odd n).1

/-- Odd is hit exactly from the dip on:
    `jl n` is odd iff `1 <= n`.  The only even
    value is `jl 0 = 2`. -/
theorem jl_odd_iff {n : Nat} :
    jl n % 2 = 1 ↔ 1 <= n := by
  constructor
  · intro h
    cases n with
    | zero => exact absurd h (by decide)
    | succ n => omega
  · intro h
    cases n with
    | zero => omega
    | succ n =>
      obtain ⟨a, ha⟩ := jl_succ_odd n
      rw [ha]
      omega

/-- `jl` from `jl 1` on dominates the identity
    with room: `n + 1 <= jl (n + 1)`. -/
theorem jl_ge (n : Nat) : n + 1 <= jl (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 2 <= jl (n + 2)
    have h := jl_strict_step n
    omega

/-- Values grow without bound. -/
theorem jl_unbounded (b : Nat) :
    ∃ n, b < jl n := by
  refine ⟨b + 1, ?_⟩
  have h := jl_ge b
  omega

/-- The exact step gap from `jl 1` on is twice
    the value two steps back. -/
theorem jl_gap_eq (n : Nat) :
    jl (n + 2) - jl (n + 1) = 2 * jl n := by
  rw [jl_succ_succ]
  omega

/-- The step gaps grow without bound: no constant
    step and no eventual period can describe `jl`. -/
theorem jl_gaps_unbounded (b : Nat) :
    ∃ n, b < jl (n + 2) - jl (n + 1) := by
  refine ⟨b + 1, ?_⟩
  rw [jl_gap_eq]
  have h := jl_ge b
  omega

/-- Boundary witnesses: exact small values, the
    initial dip, and the strict odd rise
    afterwards. -/
theorem jl_witnesses :
    jl 0 = 2 ∧ jl 1 = 1 ∧ jl 2 = 5 ∧
    jl 3 = 7 ∧ jl 4 = 17 ∧ jl 5 = 31 ∧
    jl 6 = 65 ∧ jl 7 = 127 ∧
    jl 1 < jl 0 ∧
    jl 1 < jl 2 ∧ jl 2 < jl 3 ∧
    jl 3 < jl 4 ∧ jl 4 < jl 5 ∧
    jl 5 < jl 6 ∧ jl 6 < jl 7 := by
  decide

end Theorem150
