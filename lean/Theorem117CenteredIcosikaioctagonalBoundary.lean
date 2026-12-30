/- theorem-117: Nat centered icosikaioctagonal boundary.
  Centered icosikaioctagonal numbers from scratch by
  their gap recurrence `cioct 0 = 1`,
  `cioct (n+1) = cioct n + 28 * (n+1)`
  (1, 29, 85, 169, 281, 421, ...): a centre dot
  ringed by icosikaioctagonal (28-sided) layers, each
  new layer adding a multiple of twenty-eight.
  Absence: no Theorem117 or icosikaioctagonal file in
  the main tree at c56a6f8 (centered icosikaiheptagonal
  is theorem-115, octadecagonal pyramidal is
  theorem-116).
  Distinct from the other centered polygonal cases:
  here growth is quadratic with constant second
  difference exactly 28, filling the missing
  twenty-eight-sided case.
  Pinned: every value at least 1 and at least
  `28n+1`, strict steps everywhere, monotonicity,
  exact gap `28 * (n+1)`, gaps strictly increasing
  by exactly 28, every value `= 28k+1` for some k
  (hence never a multiple of 28 and never `28k+2`),
  1 hit exactly at index 0, 29 hit exactly at index
  1, the whole band 30..84 skipped (57 is `28*2+1`
  yet still never hit), not additive, no constant
  step, unbounded values and gaps.
  Boundary: the `28k+1` invariant is necessary but
  not sufficient -- 57 passes it and is still skipped
  because the gap jumps straight from 29 to 85.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem117

/-- Centered icosikaioctagonal numbers from scratch:
    seed 1, then each layer adds twenty-eight times
    the layer index. -/
def cioct : Nat -> Nat
  | 0 => 1
  | n + 1 => cioct n + 28 * (n + 1)

theorem cioct_zero : cioct 0 = 1 := rfl
theorem cioct_one : cioct 1 = 29 := rfl
theorem cioct_two : cioct 2 = 85 := rfl
theorem cioct_three : cioct 3 = 169 := rfl
theorem cioct_four : cioct 4 = 281 := rfl
theorem cioct_five : cioct 5 = 421 := rfl

theorem cioct_succ (n : Nat) :
    cioct (n + 1) = cioct n + 28 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `28 * (n+1)`. -/
theorem cioct_gap (n : Nat) :
    cioct (n + 1) - cioct n = 28 * (n + 1) := by
  rw [cioct_succ]; omega

/-- Every step adds at least 28. -/
theorem cioct_add_twentyeight_le_succ (n : Nat) :
    cioct n + 28 <= cioct (n + 1) := by
  rw [cioct_succ]; omega

/-- Every step is strict. -/
theorem cioct_strict_step (n : Nat) :
    cioct n < cioct (n + 1) := by
  have h := cioct_add_twentyeight_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cioct_mono_step (n : Nat) :
    cioct n <= cioct (n + 1) := by
  have h := cioct_strict_step n; omega

/-- Gaps strictly increase, by exactly 28 each layer:
    constant second difference 28. -/
theorem cioct_gap_succ (n : Nat) :
    cioct (n + 2) - cioct (n + 1) =
      (cioct (n + 1) - cioct n) + 28 := by
  have h1 : cioct (n + 1) = cioct n + 28 * (n + 1) := cioct_succ n
  have h2 : cioct (n + 2) = cioct (n + 1) + 28 * (n + 2) :=
    cioct_succ (n + 1)
  omega

/-- Linear lower bound: at least `28n+1`, tight at the
    first two indices. -/
theorem twentyeight_mul_add_one_le_cioct (n : Nat) :
    28 * n + 1 <= cioct n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cioct_succ]
    show 28 * (n + 1) + 1 <= cioct n + 28 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cioct (n : Nat) :
    1 <= cioct n := by
  have h := twentyeight_mul_add_one_le_cioct n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cioct_mono {m n : Nat} (h : m <= n) :
    cioct m <= cioct n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cioct_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `28k+1` invariant: every value is twenty-eight
    times something plus one. -/
theorem cioct_eq_twentyeight_mul_add_one (n : Nat) :
    ∃ k, cioct n = 28 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cioct_succ, hk]; omega⟩

/-- No value is a multiple of 28, and none is `28k+2`:
    the invariant excludes both residue classes. -/
theorem cioct_not_multiple_or_two (n : Nat) :
    (∀ k, cioct n ≠ 28 * k) ∧ (∀ k, cioct n ≠ 28 * k + 2) := by
  obtain ⟨k, hk⟩ := cioct_eq_twentyeight_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cioct_eq_one_iff {n : Nat} :
    cioct n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := twentyeight_mul_add_one_le_cioct n
      omega
  · rintro rfl; rfl

/-- 29 is hit exactly at index 1. -/
theorem cioct_eq_twentynine_iff {n : Nat} :
    cioct n = 29 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cioct_zero] at h; omega
      · omega
    · have hge : cioct 2 <= cioct n := cioct_mono (by omega)
      rw [cioct_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 30..84 is skipped entirely: every value
    is at most 29 or at least 85. -/
theorem cioct_le_twentynine_or_eightyfive_le (n : Nat) :
    cioct n <= 29 ∨ 85 <= cioct n := by
  by_cases hn : n <= 1
  · left
    have hle : cioct n <= cioct 1 := cioct_mono hn
    rw [cioct_one] at hle
    exact hle
  · right
    have hge : cioct 2 <= cioct n := cioct_mono (by omega)
    rw [cioct_two] at hge
    exact hge

/-- Boundary witness: 57 satisfies the `28k+1`
    invariant (`57 = 28*2+1`) yet is never hit, so
    the invariant is necessary but not sufficient. -/
theorem cioct_ne_fiftyseven (n : Nat) : cioct n ≠ 57 := by
  rcases cioct_le_twentynine_or_eightyfive_le n with h | h <;> omega

/-- Not additive: `cioct 2 ≠ cioct 1 + cioct 1` (85
    against 58), and no constant step: the first two
    gaps differ. -/
theorem cioct_not_additive_no_constant_step :
    cioct 2 ≠ cioct 1 + cioct 1 ∧
    cioct 1 - cioct 0 ≠ cioct 2 - cioct 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the bound. -/
theorem cioct_unbounded (bound : Nat) :
    ∃ n, bound < cioct n := by
  exact ⟨bound, by
    have h := twentyeight_mul_add_one_le_cioct bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds
    more than that bound. -/
theorem cioct_gap_unbounded (bound : Nat) :
    ∃ n, bound < cioct (n + 1) - cioct n := by
  exact ⟨bound, by rw [cioct_gap]; omega⟩

/-- Boundary: 1 and 29 are hit exactly at indices 0
    and 1, the band 30..84 is skipped, and 57 passes
    the `28k+1` invariant yet is never hit. -/
theorem boundary :
    cioct 0 = 1 ∧ cioct 1 = 29 ∧ cioct 2 = 85 ∧
      (∀ n : Nat, cioct n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cioct n = 29 ↔ n = 1) ∧
      (∀ n : Nat, cioct n <= 29 ∨ 85 <= cioct n) ∧
      (∀ n : Nat, cioct n ≠ 57) ∧
      (∀ n : Nat, ∃ k, cioct n = 28 * k + 1) := by
  refine ⟨cioct_zero, cioct_one, cioct_two,
    fun n => cioct_eq_one_iff,
    fun n => cioct_eq_twentynine_iff,
    cioct_le_twentynine_or_eightyfive_le,
    cioct_ne_fiftyseven,
    cioct_eq_twentyeight_mul_add_one⟩

end Theorem117
