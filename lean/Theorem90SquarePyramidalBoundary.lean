/- theorem-90: Nat square pyramidal boundary.
  Square pyramidal numbers from scratch by their
  layer recurrence `sqp 0 = 0`,
  `sqp (n+1) = sqp n + (n+1) * (n+1)`
  (0, 1, 5, 14, 30, 55, 91, ...): stacked square
  layers, each new layer a square.  Absence verified
  against the lean/ listing at 5f4b570 (no square
  pyramidal file; tetrahedral is theorem-69, square
  is theorem-42, centered polygonal runs through
  theorem-88 tridecagonal and theorem-89 takes the
  next centered polygonal, so this slice avoids that
  family entirely).  Distinct from theorem-69
  tetrahedral (triangular layers, gap triangular):
  here the gap itself is exactly a square and the
  second difference is the odd number `2n+3`, growing
  without bound instead of staying constant as in the
  centered polygonal cases.  Pinned: exact square
  gap, gaps strictly increasing by exactly `2n+3`,
  strict steps, monotonicity, `n <= sqp n`, 0 hit
  exactly at index 0, 1 exactly at index 1, 5 exactly
  at index 2, the bands 2..4 and 6..13 skipped, not
  additive, no constant step, unbounded values and
  gaps.  Boundary: being a sum of squares layer by
  layer does not make the total a square -- 5, 14, 30
  sit strictly between consecutive squares' reach of
  the previous layer, and whole bands are jumped
  over.  Classical prior art.  Condition 8: no
  novelty claim.  Core Lean only, no sorry, no
  imports. -/

namespace Theorem90

/-- Square pyramidal numbers from scratch: seed 0,
    then each layer adds the next square. -/
def sqp : Nat -> Nat
  | 0 => 0
  | n + 1 => sqp n + (n + 1) * (n + 1)

theorem sqp_zero : sqp 0 = 0 := rfl
theorem sqp_one : sqp 1 = 1 := rfl
theorem sqp_two : sqp 2 = 5 := rfl
theorem sqp_three : sqp 3 = 14 := rfl
theorem sqp_four : sqp 4 = 30 := rfl
theorem sqp_five : sqp 5 = 55 := rfl
theorem sqp_six : sqp 6 = 91 := rfl

theorem sqp_succ (n : Nat) :
    sqp (n + 1) = sqp n + (n + 1) * (n + 1) := rfl

/-- Successor square expands by an odd step. -/
theorem sq_succ (a : Nat) :
    (a + 1) * (a + 1) = a * a + (2 * a + 1) := by
  rw [Nat.add_mul, Nat.mul_add, Nat.mul_add]
  omega

/-- Every positive index is at most its square. -/
theorem le_sq (a : Nat) : a <= a * a := by
  induction a with
  | zero => decide
  | succ a ih =>
    have h := sq_succ a
    omega

/-- Exact gap: each step adds exactly the next square. -/
theorem sqp_gap (n : Nat) :
    sqp (n + 1) - sqp n = (n + 1) * (n + 1) := by
  rw [sqp_succ]; omega

/-- The gap is a square, with the layer index as root. -/
theorem sqp_gap_is_square (n : Nat) :
    ∃ k, sqp (n + 1) - sqp n = k * k :=
  ⟨n + 1, sqp_gap n⟩

/-- Every step adds at least 1. -/
theorem sqp_add_one_le_succ (n : Nat) :
    sqp n + 1 <= sqp (n + 1) := by
  rw [sqp_succ]
  have h : 0 < (n + 1) * (n + 1) :=
    Nat.mul_pos (by omega) (by omega)
  omega

/-- Every step is strict. -/
theorem sqp_strict_step (n : Nat) :
    sqp n < sqp (n + 1) := by
  have h := sqp_add_one_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem sqp_mono_step (n : Nat) :
    sqp n <= sqp (n + 1) := by
  have h := sqp_strict_step n; omega

/-- Gaps strictly increase by exactly `2n+3`: the
    second difference is odd and unbounded, unlike the
    constant second difference of centered polygonal
    numbers. -/
theorem sqp_gap_succ (n : Nat) :
    sqp (n + 2) - sqp (n + 1) =
      (sqp (n + 1) - sqp n) + (2 * n + 3) := by
  have h1 : sqp (n + 1) = sqp n + (n + 1) * (n + 1) :=
    sqp_succ n
  have h2 : sqp (n + 2) =
      sqp (n + 1) + (n + 2) * (n + 2) := sqp_succ (n + 1)
  have h3 : (n + 2) * (n + 2) =
      (n + 1) * (n + 1) + (2 * (n + 1) + 1) :=
    sq_succ (n + 1)
  omega

/-- The second difference is odd. -/
theorem sqp_second_diff_odd (n : Nat) :
    ∃ k, sqp (n + 2) - sqp (n + 1) =
      (sqp (n + 1) - sqp n) + (2 * k + 1) :=
  ⟨n + 1, by have h := sqp_gap_succ n; omega⟩

/-- Linear lower bound: at least the index itself. -/
theorem le_sqp (n : Nat) : n <= sqp n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := sqp_add_one_le_succ n
    omega

/-- Monotonicity: later layers never shrink. -/
theorem sqp_mono {m n : Nat} (h : m <= n) :
    sqp m <= sqp n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := sqp_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity between distinct indices. -/
theorem sqp_strict_mono {m n : Nat} (h : m < n) :
    sqp m < sqp n := by
  have hstep := sqp_strict_step m
  have hmono : sqp (m + 1) <= sqp n := sqp_mono (by omega)
  omega

/-- 0 is hit exactly at index 0. -/
theorem sqp_eq_zero_iff (n : Nat) :
    sqp n = 0 ↔ n = 0 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ 1 <= n := by omega
    rcases hcases with rfl | hge
    · rfl
    · have h1 : sqp 1 <= sqp n := sqp_mono hge
      rw [sqp_one] at h1
      omega
  · intro h; rw [h]; rfl

/-- 1 is hit exactly at index 1. -/
theorem sqp_eq_one_iff (n : Nat) :
    sqp n = 1 ↔ n = 1 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ 2 <= n := by omega
    rcases hcases with rfl | rfl | hge
    · rw [sqp_zero] at h; omega
    · rfl
    · have h2 : sqp 2 <= sqp n := sqp_mono hge
      rw [sqp_two] at h2
      omega
  · intro h; rw [h]; rfl

/-- 5 is hit exactly at index 2. -/
theorem sqp_eq_five_iff (n : Nat) :
    sqp n = 5 ↔ n = 2 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ n = 2 ∨ 3 <= n := by
      omega
    rcases hcases with rfl | rfl | rfl | hge
    · rw [sqp_zero] at h; omega
    · rw [sqp_one] at h; omega
    · rfl
    · have h3 : sqp 3 <= sqp n := sqp_mono hge
      rw [sqp_three] at h3
      omega
  · intro h; rw [h]; rfl

/-- The band 2..4 is skipped entirely: the gap jumps
    from 1 straight to 5. -/
theorem sqp_skips_two_to_four (n : Nat) :
    sqp n ≠ 2 ∧ sqp n ≠ 3 ∧ sqp n ≠ 4 := by
  have hcases : n = 0 ∨ n = 1 ∨ 2 <= n := by omega
  rcases hcases with rfl | rfl | hge
  · decide
  · decide
  · have h2 : sqp 2 <= sqp n := sqp_mono hge
    rw [sqp_two] at h2
    omega

/-- The band 6..13 is skipped entirely: the gap jumps
    from 5 straight to 14. -/
theorem sqp_skips_six_to_thirteen (n : Nat) (k : Nat)
    (hk : 6 <= k ∧ k <= 13) : sqp n ≠ k := by
  intro h
  have hcases : n <= 2 ∨ 3 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : sqp n <= sqp 2 := sqp_mono hle
    rw [sqp_two] at hmono
    omega
  · have hmono : sqp 3 <= sqp n := sqp_mono hge
    rw [sqp_three] at hmono
    omega

/-- Not additive: `sqp (1+1) = 5` but `sqp 1 + sqp 1
    = 2`. -/
theorem sqp_not_additive :
    sqp (1 + 1) ≠ sqp 1 + sqp 1 := by decide

/-- No constant step: the first two gaps differ. -/
theorem sqp_no_constant_step :
    sqp 1 - sqp 0 ≠ sqp 2 - sqp 1 := by decide

/-- Values are unbounded. -/
theorem sqp_unbounded (b : Nat) :
    ∃ n, b < sqp n :=
  ⟨b + 1, by have h := le_sqp (b + 1); omega⟩

/-- Gaps are unbounded: the gap at layer `b` already
    exceeds `b`. -/
theorem sqp_gaps_unbounded (b : Nat) :
    ∃ n, b < sqp (n + 1) - sqp n := by
  refine ⟨b, ?_⟩
  rw [sqp_gap]
  have h := le_sq (b + 1)
  omega

end Theorem90
