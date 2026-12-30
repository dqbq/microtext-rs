/- theorem-75: Nat centered pentagonal boundary.
  Centered pentagonal numbers from scratch by their gap
  recurrence `cpe 0 = 1`, `cpe (n+1) = cpe n + 5 * (n+1)`
  (1, 6, 16, 31, 51, 76, ...): a centre dot ringed by
  pentagonal layers, each new layer adding a multiple of
  five.  Distinct from theorem-57 ordinary pentagonal,
  theorem-71 centered square (gap multiple of four),
  theorem-73 centered triangular (gap multiple of three),
  theorem-60 centered hexagonal (gap multiple of six) and
  theorem-74 divisibility (a relation, not a sequence):
  here growth is quadratic with constant second difference
  exactly 5.  Pinned: every value at least 1 and at least
  `5n+1`, strict steps everywhere, monotonicity, exact gap
  `5 * (n+1)`, gaps strictly increasing by exactly 5, every
  value `= 5k+1` for some k (hence never a multiple of 5
  and never `5k+2`), 1 hit exactly at index 0, 6 hit
  exactly at index 1, the whole band 7..15 skipped (11 is
  `5*2+1` yet still never hit), not additive, no constant
  step, unbounded values and gaps.  Boundary: the
  `5k+1` invariant is necessary but not sufficient -- 11
  passes it and is still skipped because the gap jumps
  straight from 6 to 16.
  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry. -/

namespace Theorem75

/-- Centered pentagonal numbers from scratch: seed 1, then
    each layer adds five times the layer index. -/
def cpe : Nat -> Nat
  | 0 => 1
  | n + 1 => cpe n + 5 * (n + 1)

theorem cpe_zero : cpe 0 = 1 := rfl
theorem cpe_one : cpe 1 = 6 := rfl
theorem cpe_two : cpe 2 = 16 := rfl
theorem cpe_three : cpe 3 = 31 := rfl
theorem cpe_four : cpe 4 = 51 := rfl
theorem cpe_five : cpe 5 = 76 := rfl

theorem cpe_succ (n : Nat) :
    cpe (n + 1) = cpe n + 5 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `5 * (n+1)`. -/
theorem cpe_gap (n : Nat) :
    cpe (n + 1) - cpe n = 5 * (n + 1) := by
  rw [cpe_succ]; omega

/-- Every step adds at least 5. -/
theorem cpe_add_five_le_succ (n : Nat) :
    cpe n + 5 <= cpe (n + 1) := by
  rw [cpe_succ]; omega

/-- Every step is strict. -/
theorem cpe_strict_step (n : Nat) :
    cpe n < cpe (n + 1) := by
  have h := cpe_add_five_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cpe_mono_step (n : Nat) :
    cpe n <= cpe (n + 1) := by
  have h := cpe_strict_step n; omega

/-- Gaps strictly increase, by exactly 5 each layer:
    constant second difference 5. -/
theorem cpe_gap_succ (n : Nat) :
    cpe (n + 2) - cpe (n + 1) =
      (cpe (n + 1) - cpe n) + 5 := by
  have h1 : cpe (n + 1) = cpe n + 5 * (n + 1) := cpe_succ n
  have h2 : cpe (n + 2) = cpe (n + 1) + 5 * (n + 2) :=
    cpe_succ (n + 1)
  omega

/-- Linear lower bound: at least `5n+1`, tight at the
    first two indices. -/
theorem five_mul_add_one_le_cpe (n : Nat) :
    5 * n + 1 <= cpe n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cpe_succ]
    show 5 * (n + 1) + 1 <= cpe n + 5 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cpe (n : Nat) :
    1 <= cpe n := by
  have h := five_mul_add_one_le_cpe n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cpe_mono {m n : Nat} (h : m <= n) :
    cpe m <= cpe n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cpe_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `5k+1` invariant: every value is five times
    something plus one. -/
theorem cpe_eq_five_mul_add_one (n : Nat) :
    ∃ k, cpe n = 5 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cpe_succ, hk]; omega⟩

/-- No value is a multiple of 5, and none is `5k+2`:
    the invariant excludes both residue classes. -/
theorem cpe_not_multiple_or_two (n : Nat) :
    (∀ k, cpe n ≠ 5 * k) ∧ (∀ k, cpe n ≠ 5 * k + 2) := by
  obtain ⟨k, hk⟩ := cpe_eq_five_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cpe_eq_one_iff {n : Nat} :
    cpe n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := five_mul_add_one_le_cpe n
      omega
  · rintro rfl; rfl

/-- 6 is hit exactly at index 1. -/
theorem cpe_eq_six_iff {n : Nat} :
    cpe n = 6 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cpe_zero] at h; omega
      · omega
    · have hge : cpe 2 <= cpe n := cpe_mono (by omega)
      rw [cpe_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 7..15 is skipped entirely: every value is
    at most 6 or at least 16. -/
theorem cpe_le_six_or_sixteen_le (n : Nat) :
    cpe n <= 6 ∨ 16 <= cpe n := by
  by_cases hn : n <= 1
  · left
    have hle : cpe n <= cpe 1 := cpe_mono hn
    rw [cpe_one] at hle
    exact hle
  · right
    have hge : cpe 2 <= cpe n := cpe_mono (by omega)
    rw [cpe_two] at hge
    exact hge

/-- Boundary witness: 11 satisfies the `5k+1` invariant
    (`11 = 5*2+1`) yet is never hit, so the invariant is
    necessary but not sufficient. -/
theorem cpe_ne_eleven (n : Nat) : cpe n ≠ 11 := by
  rcases cpe_le_six_or_sixteen_le n with h | h <;> omega

/-- Not additive: `cpe 2 ≠ cpe 1 + cpe 1` (16 against 12),
    and no constant step: the first two gaps differ. -/
theorem cpe_not_additive_no_constant_step :
    cpe 2 ≠ cpe 1 + cpe 1 ∧
    cpe 1 - cpe 0 ≠ cpe 2 - cpe 1 := by
  decide

/-- Unbounded values: past any bound some layer exceeds
    it, already at index equal to the bound. -/
theorem cpe_unbounded (bound : Nat) :
    ∃ n, bound < cpe n := by
  exact ⟨bound, by
    have h := five_mul_add_one_le_cpe bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds more
    than that bound. -/
theorem cpe_gap_unbounded (bound : Nat) :
    ∃ n, bound < cpe (n + 1) - cpe n := by
  exact ⟨bound, by rw [cpe_gap]; omega⟩

end Theorem75
