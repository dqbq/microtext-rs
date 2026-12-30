/-
  theorem-45: Nat countdown / iterated-predecessor
  saturation boundary.

  down 0 n = n, down (k + 1) n = (down k n) - 1,
  defined recursively from scratch.  Distinct from
  theorem-44 (pow2), theorem-43 (Fibonacci),
  theorem-39 (clamp), theorem-38 (signum) and
  theorem-36 (halving): no countdown file existed in
  lean/.  Facts pinned here: down k n = n - k,
  down k n <= n, monotone in n, antitone step in k,
  composition down (a + b) n = down b (down a n),
  zero absorbing, saturation down k n = 0 iff n <= k,
  and exact recovery down k (n + k) = n above
  saturation.

  The boundary: once the countdown saturates at 0,
  information is destroyed in both arguments -- extra
  steps are forgotten (down 1 0 = down 2 0) and the
  starting value below the step count is unrecoverable
  (down 5 3 = down 5 4 = 0).  Above saturation nothing
  is lost: down k (n + k) = n exactly, so the starting
  value is recoverable by adding k back.  Classical
  prior art.  Condition 8: no novelty claim.  Core
  Lean only: no Mathlib, no sorry.
-/

namespace Theorem45

/-- Countdown: apply predecessor `k` times to `n`,
    saturating at 0.  Defined from scratch. -/
def down : Nat -> Nat -> Nat
  | 0, n => n
  | k + 1, n => (down k n) - 1

theorem down_zero (n : Nat) : down 0 n = n := rfl

theorem down_succ (k n : Nat) :
    down (k + 1) n = (down k n) - 1 := rfl

/-- The countdown is exactly truncated subtraction. -/
theorem down_eq_sub (k n : Nat) : down k n = n - k := by
  induction k with
  | zero => rfl
  | succ k ih => rw [down_succ, ih]; omega

/-- A countdown never rises above its start. -/
theorem down_le (k n : Nat) : down k n <= n := by
  rw [down_eq_sub]; omega

/-- Monotone in the starting value. -/
theorem down_mono_n {k a b : Nat} (h : a <= b) :
    down k a <= down k b := by
  rw [down_eq_sub, down_eq_sub]; omega

/-- One more step never raises the result. -/
theorem down_step_le (k n : Nat) :
    down (k + 1) n <= down k n := by
  rw [down_succ]; omega

/-- Countdowns compose: `a + b` steps is `a` steps
    then `b` steps. -/
theorem down_add (a b n : Nat) :
    down (a + b) n = down b (down a n) := by
  rw [down_eq_sub, down_eq_sub, down_eq_sub]; omega

/-- Zero is absorbing: counting down from 0 stays 0
    however many steps are taken. -/
theorem down_zero_right (k : Nat) : down k 0 = 0 := by
  rw [down_eq_sub]; omega

/-- Saturation is exact: the result is 0 iff the step
    count reaches the starting value. -/
theorem down_eq_zero_iff {k n : Nat} :
    down k n = 0 ↔ n <= k := by
  rw [down_eq_sub]; omega

/-- Counting down by exactly the starting value, or
    one step more, both land on 0. -/
theorem down_self (n : Nat) : down n n = 0 := by
  rw [down_eq_sub]; omega

theorem down_succ_self (n : Nat) : down (n + 1) n = 0 := by
  rw [down_eq_sub]; omega

/-- Above saturation nothing is lost: starting `k`
    above `n` and counting down `k` returns `n`. -/
theorem down_recover (k n : Nat) : down k (n + k) = n := by
  rw [down_eq_sub]; omega

/-- Equivalently, when `k <= n` the start is recovered
    by adding the steps back. -/
theorem down_add_back {k n : Nat} (h : k <= n) :
    down k n + k = n := by
  rw [down_eq_sub]; omega

/-- Boundary witnesses: saturated countdowns identify
    different step counts and different starts, while
    unsaturated ones stay exact. -/
theorem down_witnesses :
    down 1 0 = down 2 0 ∧
    down 5 3 = 0 ∧ down 5 4 = 0 ∧
    down 5 3 = down 5 4 ∧
    down 3 10 = 7 ∧ down 3 3 = 0 ∧
    down 0 7 = 7 ∧ down 4 9 = 5 := by
  decide

end Theorem45
