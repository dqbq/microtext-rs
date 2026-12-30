/-
  theorem-41: Nat triangular-number boundary.

  tri n = 0 + 1 + ... + n, defined recursively from scratch.
  Distinct from theorem-40 (factorial), theorem-38 (signum),
  theorem-39 (clamp), theorem-36 (halving), theorem-37
  (parity) and Lean21 (sum over a list): no triangular file
  existed in lean/.  Facts pinned here: the step difference
  is exactly n + 1, every step is strict, n <= tri n, the
  exact doubling identity 2 * tri n = n * (n + 1),
  tri n = 0 iff n = 0, and tri is superadditive,
  tri m + tri n <= tri (m + n).

  The boundary: tri is not additive.  Summing the parts
  separately loses the cross term (tri 4 = 10, but
  tri 2 + tri 2 = 6), so a total cannot be composed from
  subtotals alone.  The gaps also grow without bound --
  the step from tri n to tri (n + 1) is n + 1 -- so tri is
  neither constant-step nor eventually periodic, and
  recovering n from tri n needs the quadratic identity,
  not a linear reading.  Classical prior art.  Condition 8:
  no novelty claim.  Core Lean only: no Mathlib, no sorry.
-/

namespace Theorem41

/-- Triangular numbers: `tri n = 0 + 1 + ... + n`. -/
def tri : Nat -> Nat
  | 0 => 0
  | n + 1 => tri n + (n + 1)

theorem tri_zero : tri 0 = 0 := rfl

theorem tri_succ (n : Nat) : tri (n + 1) = tri n + (n + 1) := rfl

/-- The step difference is exactly `n + 1`. -/
theorem tri_step_diff (n : Nat) : tri (n + 1) - tri n = n + 1 := by
  rw [tri_succ]; omega

/-- Every step is strict: consecutive values are never
    identified. -/
theorem tri_strict_step (n : Nat) : tri n < tri (n + 1) := by
  rw [tri_succ]; omega

theorem tri_ne_succ (n : Nat) : tri (n + 1) ≠ tri n := by
  have h := tri_strict_step n; omega

theorem tri_mono_step (n : Nat) : tri n <= tri (n + 1) := by
  have h := tri_strict_step n; omega

/-- `tri` dominates the identity. -/
theorem tri_ge_self (n : Nat) : n <= tri n := by
  induction n with
  | zero => decide
  | succ n ih => rw [tri_succ]; omega

theorem tri_pos_of_pos {n : Nat} (h : 0 < n) : 0 < tri n := by
  have h2 := tri_ge_self n; omega

/-- Zero is hit only at zero. -/
theorem tri_eq_zero_iff {n : Nat} : tri n = 0 ↔ n = 0 := by
  constructor
  · intro h
    have h2 := tri_ge_self n; omega
  · intro h; subst h; rfl

/-- Exact doubling identity: twice the triangular number is
    the product of consecutive integers. -/
theorem two_mul_tri (n : Nat) : 2 * tri n = n * (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [tri_succ]
    have e1 : (n + 1) * (n + 1 + 1) = n * (n + 1) + 2 * (n + 1) := by
      simp only [Nat.succ_mul, Nat.mul_succ]; omega
    omega

/-- Superadditive: the whole is at least the sum of the
    parts, because later steps are larger. -/
theorem tri_superadditive (m n : Nat) :
    tri m + tri n <= tri (m + n) := by
  induction n with
  | zero =>
    have h0 : tri 0 = 0 := rfl
    simp only [Nat.add_zero]; omega
  | succ n ih =>
    have h : m + (n + 1) = (m + n) + 1 := by omega
    rw [h, tri_succ, tri_succ]; omega

/-- The gaps grow without bound: no constant step and no
    eventual period can describe `tri`. -/
theorem tri_gap_unbounded (k : Nat) :
    ∃ n, k < tri (n + 1) - tri n := by
  refine ⟨k, ?_⟩
  rw [tri_step_diff]; omega

/-- Boundary witnesses: not additive (the cross term is lost
    when parts are summed separately), and small values. -/
theorem tri_witnesses :
    tri 4 = 10 ∧ tri 2 + tri 2 = 6 ∧ tri 4 ≠ tri 2 + tri 2 ∧
    tri 1 = 1 ∧ tri 3 = 6 ∧ tri 5 = 15 ∧ tri 10 = 55 := by
  decide

end Theorem41
