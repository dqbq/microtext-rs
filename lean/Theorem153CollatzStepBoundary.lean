/-
  theorem-153 (lean-89): Nat Collatz step boundary.

  cstep n = n / 2 if n is even, else 3 * n + 1,
  defined from scratch (1 -> 4 -> 2 -> 1, 3 -> 10,
  5 -> 16, 6 -> 3, 7 -> 22, 8 -> 4, 9 -> 28,
  10 -> 5).  Distinct from theorem-152 (centred
  49-gonal, claimed in-room), Theorem151
  (Leonardo) and Theorem150 (Jacobsthal-Lucas):
  no Collatz file existed in lean/ (absence
  verified by grep on a fresh clone at f24a603,
  collatz / Theorem153 / theorem-153 = 0 hits in
  lean/ and .github/).  Jacobsthal already existed
  as Theorem52, so that first topic was withdrawn
  in favour of this one.  Facts pinned here: the
  even/odd branches, exact halving on 2 * k and
  the 6 * k + 4 form on 2 * k + 1, positivity
  preserved, 0 the unique fixed point and the
  unique input mapping to 0, an even positive
  step strictly decreases while an odd step
  strictly increases and lands even, the upper
  bound cstep n <= 3 * n + 1, surjectivity
  (2 * k maps to k) without injectivity
  (1 and 8 both map to 4), neither monotone nor
  antitone, and the 1 -> 4 -> 2 -> 1 cycle.

  The boundary: one step is completely pinned by
  parity, yet the step alone neither grows nor
  shrinks uniformly, repeats outputs, and cycles
  at 1.  This file makes NO termination claim:
  whether every positive orbit reaches 1 is the
  open Collatz problem and is not touched here.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only: no imports, no Mathlib,
  no sorry.
-/

namespace Theorem153

/-- The Collatz step, defined from scratch:
    halve when even, else `3 * n + 1`. -/
def cstep (n : Nat) : Nat :=
  if n % 2 = 0 then n / 2 else 3 * n + 1

theorem cstep_zero : cstep 0 = 0 := by decide

theorem cstep_one : cstep 1 = 4 := by decide

theorem cstep_two : cstep 2 = 1 := by decide

theorem cstep_three : cstep 3 = 10 := by decide

theorem cstep_four : cstep 4 = 2 := by decide

theorem cstep_five : cstep 5 = 16 := by decide

theorem cstep_six : cstep 6 = 3 := by decide

theorem cstep_seven : cstep 7 = 22 := by decide

theorem cstep_eight : cstep 8 = 4 := by decide

theorem cstep_nine : cstep 9 = 28 := by decide

theorem cstep_ten : cstep 10 = 5 := by decide

/-- Parity dichotomy: every input is even or odd. -/
theorem parity (n : Nat) : n % 2 = 0 ∨ n % 2 = 1 := by
  omega

/-- Even branch: an even input is halved. -/
theorem cstep_even (n : Nat) (h : n % 2 = 0) :
    cstep n = n / 2 :=
  if_pos h

/-- Odd branch: an odd input maps to `3 * n + 1`. -/
theorem cstep_odd (n : Nat) (h : n % 2 = 1) :
    cstep n = 3 * n + 1 :=
  if_neg (by omega)

/-- Exact halving: `2 * k` maps to `k`. -/
theorem cstep_two_mul (k : Nat) : cstep (2 * k) = k := by
  rw [cstep_even (2 * k) (by omega)]
  omega

/-- Odd closed form: `2 * k + 1` maps to `6 * k + 4`. -/
theorem cstep_two_mul_add_one (k : Nat) :
    cstep (2 * k + 1) = 6 * k + 4 := by
  rw [cstep_odd (2 * k + 1) (by omega)]
  omega

/-- Two halvings: `4 * k` maps to `2 * k`, then to `k`. -/
theorem cstep_four_mul (k : Nat) : cstep (4 * k) = 2 * k := by
  rw [show 4 * k = 2 * (2 * k) from by omega, cstep_two_mul]

theorem cstep_cstep_four_mul (k : Nat) :
    cstep (cstep (4 * k)) = k := by
  rw [cstep_four_mul, cstep_two_mul]

/-- Positivity is preserved: a positive input never
    maps to 0. -/
theorem cstep_pos {n : Nat} (h : 0 < n) : 0 < cstep n := by
  by_cases he : n % 2 = 0
  · rw [cstep_even n he]
    omega
  · rw [cstep_odd n (by omega)]
    omega

/-- Only 0 maps to 0. -/
theorem cstep_eq_zero {n : Nat} (h : cstep n = 0) : n = 0 := by
  by_cases he : n % 2 = 0
  · rw [cstep_even n he] at h
    omega
  · rw [cstep_odd n (by omega)] at h
    omega

/-- 0 is the unique fixed point of one step. -/
theorem cstep_eq_self {n : Nat} (h : cstep n = n) : n = 0 := by
  by_cases he : n % 2 = 0
  · rw [cstep_even n he] at h
    omega
  · rw [cstep_odd n (by omega)] at h
    omega

/-- No positive input is fixed by one step. -/
theorem cstep_ne_self_of_pos {n : Nat} (h : 0 < n) :
    cstep n ≠ n := by
  intro hfix
  have h0 := cstep_eq_self hfix
  omega

/-- An even positive step strictly decreases. -/
theorem cstep_lt_of_even_pos {n : Nat} (hpos : 0 < n)
    (he : n % 2 = 0) : cstep n < n := by
  rw [cstep_even n he]
  omega

/-- An odd step strictly increases. -/
theorem lt_cstep_of_odd {n : Nat} (ho : n % 2 = 1) :
    n < cstep n := by
  rw [cstep_odd n ho]
  omega

/-- An odd step always lands on an even number, so the
    next step is a halving. -/
theorem cstep_odd_output_even {n : Nat} (ho : n % 2 = 1) :
    cstep n % 2 = 0 := by
  rw [cstep_odd n ho]
  omega

/-- One step never exceeds `3 * n + 1`. -/
theorem cstep_le (n : Nat) : cstep n ≤ 3 * n + 1 := by
  by_cases he : n % 2 = 0
  · rw [cstep_even n he]
    omega
  · rw [cstep_odd n (by omega)]
    omega

/-- Surjective: every `k` is the image of `2 * k`. -/
theorem cstep_surjective (k : Nat) :
    ∃ n : Nat, cstep n = k :=
  ⟨2 * k, cstep_two_mul k⟩

/-- Not injective: 1 and 8 both map to 4. -/
theorem cstep_not_injective :
    cstep 1 = cstep 8 ∧ (1 : Nat) ≠ 8 := by
  decide

/-- Not monotone: 1 ≤ 2 but `cstep 1 = 4 > 1 = cstep 2`. -/
theorem cstep_not_monotone :
    ¬ ∀ a b : Nat, a ≤ b → cstep a ≤ cstep b := by
  intro h
  have h12 := h 1 2 (by decide)
  rw [cstep_one, cstep_two] at h12
  omega

/-- Not antitone: 2 ≤ 3 but `cstep 3 = 10 > 1 = cstep 2`. -/
theorem cstep_not_antitone :
    ¬ ∀ a b : Nat, a ≤ b → cstep b ≤ cstep a := by
  intro h
  have h23 := h 2 3 (by decide)
  rw [cstep_three, cstep_two] at h23
  omega

/-- The short cycle: 1 -> 4 -> 2 -> 1 in three steps. -/
theorem cstep_cycle_one :
    cstep (cstep (cstep 1)) = 1 := by
  decide

/-- The cycle members are exactly the pinned values
    1, 4, 2 in order. -/
theorem cstep_cycle_steps :
    cstep 1 = 4 ∧ cstep 4 = 2 ∧ cstep 2 = 1 :=
  ⟨cstep_one, cstep_four, cstep_two⟩

end Theorem153
