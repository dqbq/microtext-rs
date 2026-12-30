/-
  theorem-42: Nat square boundary.

  sq n = n * n, defined from scratch.  Distinct from
  theorem-41 (triangular), theorem-40 (factorial),
  theorem-39 (clamp), theorem-38 (signum), theorem-37
  (parity) and theorem-36 (halving): no square file
  existed in lean/.  Facts pinned here: the step gap is
  exactly the odd number 2 * n + 1, every step is strict,
  sq is monotone, n <= sq n, sq n = 0 iff n = 0, the
  cross-term identity sq (m + n) = sq m + sq n + 2 * (m * n),
  quadratic scaling sq (2 * n) = 4 * sq n, and no square
  lies strictly between consecutive squares.

  The boundary: sq is not additive.  Squaring a sum keeps
  a cross term 2 * (m * n) that the parts alone lose
  (sq 4 = 16, but sq 2 + sq 2 = 8), doubling the input
  quadruples the output rather than doubling it, and the
  gaps grow without bound, so sq is neither constant-step
  nor eventually periodic.  Classical prior art.
  Condition 8: no novelty claim.  Core Lean only: no
  Mathlib, no sorry.
-/

namespace Theorem42

/-- Squares: `sq n = n * n`. -/
def sq (n : Nat) : Nat := n * n

theorem sq_zero : sq 0 = 0 := rfl

theorem sq_one : sq 1 = 1 := rfl

/-- The step gap is exactly the odd number `2 * n + 1`. -/
theorem sq_succ (n : Nat) : sq (n + 1) = sq n + (2 * n + 1) := by
  unfold sq
  rw [Nat.mul_succ, Nat.succ_mul]
  omega

theorem sq_step_diff (n : Nat) : sq (n + 1) - sq n = 2 * n + 1 := by
  rw [sq_succ]; omega

/-- Every gap is odd. -/
theorem sq_gap_odd (n : Nat) :
    ∃ k, sq (n + 1) - sq n = 2 * k + 1 := by
  refine ⟨n, ?_⟩
  rw [sq_step_diff]

/-- Every step is strict: consecutive values are never
    identified. -/
theorem sq_strict_step (n : Nat) : sq n < sq (n + 1) := by
  rw [sq_succ]; omega

theorem sq_ne_succ (n : Nat) : sq (n + 1) ≠ sq n := by
  have h := sq_strict_step n; omega

/-- `sq` is monotone. -/
theorem sq_mono {a b : Nat} (h : a <= b) : sq a <= sq b := by
  unfold sq
  exact Nat.mul_le_mul h h

/-- `sq` dominates the identity. -/
theorem sq_ge_self (n : Nat) : n <= sq n := by
  cases n with
  | zero => decide
  | succ n =>
    rw [sq_succ]
    have h : sq n >= 0 := Nat.zero_le _
    omega

theorem sq_pos_of_pos {n : Nat} (h : 0 < n) : 0 < sq n := by
  have h2 := sq_ge_self n; omega

/-- Zero is hit only at zero. -/
theorem sq_eq_zero_iff {n : Nat} : sq n = 0 ↔ n = 0 := by
  constructor
  · intro h
    have h2 := sq_ge_self n; omega
  · intro h; subst h; rfl

/-- Cross-term identity: squaring a sum keeps `2 * (m * n)`
    on top of the squares of the parts. -/
theorem sq_add (m n : Nat) :
    sq (m + n) = sq m + sq n + 2 * (m * n) := by
  unfold sq
  rw [Nat.add_mul, Nat.mul_add, Nat.mul_add]
  have hcomm : n * m = m * n := Nat.mul_comm n m
  omega

/-- Quadratic scaling: doubling the input quadruples the
    output, it does not double it. -/
theorem sq_double (n : Nat) : sq (2 * n) = 4 * sq n := by
  have h2 : 2 * n = n + n := by omega
  rw [h2, sq_add]
  unfold sq
  omega

/-- No square lies strictly between consecutive squares. -/
theorem no_sq_between {n m : Nat} :
    ¬ (sq n < sq m ∧ sq m < sq (n + 1)) := by
  intro h
  by_cases hmn : m <= n
  · have hle := sq_mono hmn; omega
  · by_cases h2 : n + 1 <= m
    · have hle := sq_mono h2; omega
    · omega

/-- The gaps grow without bound: no constant step and no
    eventual period can describe `sq`. -/
theorem sq_gap_unbounded (k : Nat) :
    ∃ n, k < sq (n + 1) - sq n := by
  refine ⟨k, ?_⟩
  rw [sq_step_diff]; omega

/-- Boundary witnesses: not additive (the cross term is
    lost when parts are squared separately), scaling is
    quadratic, and small values. -/
theorem sq_witnesses :
    sq 4 = 16 ∧ sq 2 + sq 2 = 8 ∧ sq 4 ≠ sq 2 + sq 2 ∧
    sq (2 * 3) = 36 ∧ 2 * sq 3 = 18 ∧ sq (2 * 3) ≠ 2 * sq 3 ∧
    sq 3 = 9 ∧ sq 5 = 25 ∧ sq 10 = 100 := by
  decide

end Theorem42
