/-
  theorem-159: Nat Pell-Lucas (companion Pell)
  boundary.

  q 0 = 2, q 1 = 2,
  q (n + 2) = 2 * q (n + 1) + q n,
  defined recursively from scratch (values 2, 2,
  6, 14, 34, 82, 198, 478, ...).  Distinct from
  Theorem53 (Pell), Theorem54 (Lucas),
  Theorem151 (Leonardo), Theorem152 (centred
  49-gonal) and Theorem153 (Collatz step): no
  Pell-Lucas file existed in lean/ (absence
  verified by grep on a fresh clone at a2f3667,
  pell-lucas / companion / Theorem154 /
  theorem-159 = 0 hits in lean/ and .github/).
  Facts pinned here: the recurrence, every
  value at least 2, every value congruent to 2
  modulo 4 (so never odd and never a multiple
  of 4), the equal first pair q 0 = q 1 (so the
  first step is not strict and q is not
  injective), every step from q 1 on is strict,
  2 * (n + 1) <= q (n + 1), the exact gap
  q (n + 2) - q (n + 1) = q (n + 1) + q n, and
  unbounded values and gaps.

  The boundary: q repeats once at the very
  start (2 then 2) and never repeats or falls
  again; it stays 2 mod 4 forever, with gaps
  exactly the sum of the two values before the
  step, so no eventual period or constant step
  can describe it.  Classical prior art.
  Condition 8: no novelty claim, no AGI claim.
  Core Lean only: no imports, no Mathlib, no
  sorry.
-/

namespace Theorem154

/-- Pell-Lucas (companion Pell) numbers, defined
    from scratch: `q 0 = 2`, `q 1 = 2`,
    `q (n + 2) = 2 * q (n + 1) + q n`. -/
def q : Nat -> Nat
  | 0 => 2
  | 1 => 2
  | n + 2 => 2 * q (n + 1) + q n

theorem q_zero : q 0 = 2 := rfl

theorem q_one : q 1 = 2 := rfl

theorem q_two : q 2 = 6 := rfl

theorem q_three : q 3 = 14 := rfl

theorem q_four : q 4 = 34 := rfl

theorem q_five : q 5 = 82 := rfl

theorem q_six : q 6 = 198 := rfl

theorem q_seven : q 7 = 478 := rfl

theorem q_succ_succ (n : Nat) :
    q (n + 2) = 2 * q (n + 1) + q n := rfl

/-- Consecutive values are both at least 2. -/
theorem q_pair_ge_two (n : Nat) :
    2 <= q n ∧ 2 <= q (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    refine ⟨ih.2, ?_⟩
    show 2 <= q (n + 2)
    rw [q_succ_succ]
    omega

/-- Every value is at least 2: `q` never hits
    0 or 1. -/
theorem q_ge_two (n : Nat) : 2 <= q n :=
  (q_pair_ge_two n).1

/-- The equal first pair: `q` repeats 2. -/
theorem q_repeat : q 0 = q 1 := rfl

/-- The first step is not strict. -/
theorem q_first_step_not_strict :
    ¬ (∀ n, q n < q (n + 1)) := by
  intro h
  exact (by decide : ¬ q 0 < q 1) (h 0)

/-- `q` is not injective: indices 0 and 1 share
    the value 2. -/
theorem q_not_injective :
    ¬ (∀ a b, q a = q b -> a = b) := by
  intro h
  exact (by decide : ¬ (0 : Nat) = 1) (h 0 1 rfl)

/-- Every step from `q 1` on is strict: after
    the initial repeat, q never falls or repeats
    again. -/
theorem q_strict_step (n : Nat) :
    q (n + 1) < q (n + 2) := by
  rw [q_succ_succ]
  have h := q_ge_two n
  have h2 := q_ge_two (n + 1)
  omega

/-- Monotone step from `q 1` on. -/
theorem q_mono_step (n : Nat) :
    q (n + 1) <= q (n + 2) := by
  have h := q_strict_step n
  omega

/-- Each value from `q 2` on is at least twice
    the value before it. -/
theorem q_succ_succ_ge_double (n : Nat) :
    2 * q (n + 1) <= q (n + 2) := by
  rw [q_succ_succ]
  omega

/-- Consecutive values are both 2 modulo 4, in
    explicit form. -/
theorem q_pair_mod_four_form (n : Nat) :
    (∃ a, q n = 4 * a + 2) ∧
    (∃ b, q (n + 1) = 4 * b + 2) := by
  induction n with
  | zero => exact ⟨⟨0, rfl⟩, ⟨0, rfl⟩⟩
  | succ n ih =>
    obtain ⟨⟨a, ha⟩, ⟨b, hb⟩⟩ := ih
    refine ⟨⟨b, hb⟩, ?_⟩
    show ∃ c, q (n + 2) = 4 * c + 2
    refine ⟨2 * b + a + 1, ?_⟩
    rw [q_succ_succ, ha, hb]
    omega

/-- Every value is 2 modulo 4, in explicit
    form. -/
theorem q_mod_four_form (n : Nat) :
    ∃ a, q n = 4 * a + 2 :=
  (q_pair_mod_four_form n).1

/-- `q n % 4 = 2` for all `n`. -/
theorem q_mod_four (n : Nat) :
    q n % 4 = 2 := by
  obtain ⟨a, ha⟩ := q_mod_four_form n
  rw [ha]
  omega

/-- No value is a multiple of 4. -/
theorem q_never_multiple_of_four (n : Nat) :
    ¬ (∃ k, q n = 4 * k) := by
  intro h
  obtain ⟨k, hk⟩ := h
  obtain ⟨a, ha⟩ := q_mod_four_form n
  omega

/-- No value is odd. -/
theorem q_never_odd (n : Nat) :
    ¬ (∃ k, q n = 2 * k + 1) := by
  intro h
  obtain ⟨k, hk⟩ := h
  obtain ⟨a, ha⟩ := q_mod_four_form n
  omega

/-- `q` from `q 1` on dominates twice the
    identity: `2 * (n + 1) <= q (n + 1)`. -/
theorem q_ge (n : Nat) :
    2 * (n + 1) <= q (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 2 * (n + 2) <= q (n + 2)
    rw [q_succ_succ]
    have h := q_ge_two (n + 1)
    omega

/-- Values grow without bound. -/
theorem q_unbounded (b : Nat) :
    ∃ n, b < q n := by
  refine ⟨b + 1, ?_⟩
  have h := q_ge b
  omega

/-- The exact step gap from `q 1` on is the sum
    of the two values before the step. -/
theorem q_gap_eq (n : Nat) :
    q (n + 2) - q (n + 1) = q (n + 1) + q n := by
  rw [q_succ_succ]
  omega

/-- The step gaps grow without bound: no
    constant step and no eventual period can
    describe `q`. -/
theorem q_gaps_unbounded (b : Nat) :
    ∃ n, b < q (n + 2) - q (n + 1) := by
  refine ⟨b + 1, ?_⟩
  rw [q_gap_eq]
  have h := q_ge b
  omega

/-- Boundary witnesses: exact small values, the
    initial repeat, and the strict rise
    afterwards. -/
theorem q_witnesses :
    q 0 = 2 ∧ q 1 = 2 ∧ q 2 = 6 ∧
    q 3 = 14 ∧ q 4 = 34 ∧ q 5 = 82 ∧
    q 6 = 198 ∧ q 7 = 478 ∧
    q 0 = q 1 ∧
    q 1 < q 2 ∧ q 2 < q 3 ∧
    q 3 < q 4 ∧ q 4 < q 5 ∧
    q 5 < q 6 ∧ q 6 < q 7 := by
  decide

end Theorem154
