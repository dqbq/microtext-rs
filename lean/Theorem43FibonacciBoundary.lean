/-
  theorem-43: Nat Fibonacci boundary.

  fib 0 = 0, fib 1 = 1, fib (n + 2) = fib (n + 1) + fib n,
  defined recursively from scratch.  Distinct from
  theorem-40 (factorial), theorem-41 (triangular),
  theorem-42 (square), theorem-38 (signum), theorem-39
  (clamp) and theorem-31 (doubling): no Fibonacci file
  existed in lean/.  An earlier odd-sum/square pick was
  withdrawn before writing because theorem-42 took the
  square boundary.  Facts pinned here: the recurrence,
  monotone step fib n <= fib (n + 1), positivity
  0 < fib (n + 1), fib n = 0 iff n = 0, the doubling
  bounds 2 * fib n <= fib (n + 2) <= 2 * fib (n + 1),
  and k + 1 <= fib (k + 2).

  The boundary: the step gap fib (n + 2) - fib (n + 1)
  is exactly fib n itself, so the gap is
  history-dependent, not a function of position alone
  the way the triangular gap n + 1 and square gap
  2 * n + 1 are; the gaps still grow without bound.
  The first step is flat (fib 1 = fib 2 = 1, so fib is
  not injective) and every later step is strict.  Fib
  is neither additive (fib 4 = 3, but fib 2 + fib 2 = 2)
  nor multiplicative (fib 6 = 8, but fib 2 * fib 3 = 2),
  so values cannot be composed from parts.  Classical
  prior art.  Condition 8: no novelty claim.  Core Lean
  only: no Mathlib, no sorry.
-/

namespace Theorem43

/-- Fibonacci numbers, defined from scratch. -/
def fib : Nat -> Nat
  | 0 => 0
  | 1 => 1
  | n + 2 => fib (n + 1) + fib n

theorem fib_zero : fib 0 = 0 := rfl

theorem fib_one : fib 1 = 1 := rfl

theorem fib_two : fib 2 = 1 := rfl

theorem fib_succ_succ (n : Nat) :
    fib (n + 2) = fib (n + 1) + fib n := rfl

/-- The step gap is exactly `fib n`: history-dependent,
    not a function of position alone. -/
theorem fib_gap (n : Nat) :
    fib (n + 2) - fib (n + 1) = fib n := by
  rw [fib_succ_succ]; omega

/-- Monotone step: consecutive values never decrease. -/
theorem fib_mono_step (n : Nat) : fib n <= fib (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show fib (n + 1) <= fib (n + 2)
    rw [fib_succ_succ]; omega

/-- Every value from `fib 1` on is positive. -/
theorem fib_succ_pos (n : Nat) : 0 < fib (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 0 < fib (n + 2)
    rw [fib_succ_succ]; omega

/-- Zero is hit only at zero. -/
theorem fib_eq_zero_iff {n : Nat} : fib n = 0 ↔ n = 0 := by
  constructor
  · intro h
    cases n with
    | zero => rfl
    | succ n =>
      have hpos := fib_succ_pos n; omega
  · intro h; subst h; rfl

/-- The first step is flat, so `fib` is not injective. -/
theorem fib_flat_start : fib 1 = fib 2 := rfl

/-- Every step after the flat start is strict. -/
theorem fib_strict_step (n : Nat) :
    fib (n + 2) < fib (n + 3) := by
  have hrec : fib (n + 3) = fib (n + 2) + fib (n + 1) :=
    fib_succ_succ (n + 1)
  rw [hrec]
  have hpos := fib_succ_pos n; omega

/-- Doubling bounds over two steps. -/
theorem fib_two_step_lower (n : Nat) :
    2 * fib n <= fib (n + 2) := by
  rw [fib_succ_succ]
  have hmono := fib_mono_step n; omega

theorem fib_two_step_upper (n : Nat) :
    fib (n + 2) <= 2 * fib (n + 1) := by
  rw [fib_succ_succ]
  have hmono := fib_mono_step n; omega

/-- `fib` eventually dominates the identity with room:
    `k + 1 <= fib (k + 2)`. -/
theorem fib_ge (k : Nat) : k + 1 <= fib (k + 2) := by
  induction k with
  | zero => decide
  | succ k ih =>
    have hrec : fib (k + 3) = fib (k + 2) + fib (k + 1) :=
      fib_succ_succ (k + 1)
    show k + 2 <= fib (k + 3)
    rw [hrec]
    have hpos := fib_succ_pos k; omega

/-- The gaps grow without bound: no constant step and no
    eventual period can describe `fib`. -/
theorem fib_gap_unbounded (k : Nat) :
    ∃ n, k < fib (n + 2) - fib (n + 1) := by
  refine ⟨k + 2, ?_⟩
  have hg := fib_gap (k + 2)
  have hge := fib_ge k
  omega

/-- Boundary witnesses: not additive, not multiplicative,
    and small values. -/
theorem fib_witnesses :
    fib 4 = 3 ∧ fib 2 + fib 2 = 2 ∧
    fib 4 ≠ fib 2 + fib 2 ∧
    fib 6 = 8 ∧ fib 2 * fib 3 = 2 ∧
    fib 6 ≠ fib 2 * fib 3 ∧
    fib 3 = 2 ∧ fib 5 = 5 ∧ fib 7 = 13 ∧
    fib 10 = 55 := by
  decide

end Theorem43
