/- theorem-115: Nat centered icosikaiheptagonal boundary.
  Centered icosikaiheptagonal numbers from scratch by
  their gap recurrence `cihept 0 = 1`,
  `cihept (n+1) = cihept n + 27 * (n+1)`
  (1, 28, 82, 163, 271, 406, ...): a centre dot
  ringed by icosikaiheptagonal (27-sided) layers, each
  new layer adding a multiple of twenty-seven.
  Absence: no Theorem115 or icosikaiheptagonal file in
  the main tree at ab45dfe (centered icosikaihexagonal
  is theorem-113, heptadecagonal pyramidal is
  theorem-114).
  Distinct from the other centered polygonal cases:
  here growth is quadratic with constant second
  difference exactly 27, filling the missing
  twenty-seven-sided case.
  Pinned: every value at least 1 and at least
  `27n+1`, strict steps everywhere, monotonicity,
  exact gap `27 * (n+1)`, gaps strictly increasing
  by exactly 27, every value `= 27k+1` for some k
  (hence never a multiple of 27 and never `27k+2`),
  1 hit exactly at index 0, 28 hit exactly at index
  1, the whole band 29..81 skipped (55 is `27*2+1`
  yet still never hit), not additive, no constant
  step, unbounded values and gaps.
  Boundary: the `27k+1` invariant is necessary but
  not sufficient -- 55 passes it and is still skipped
  because the gap jumps straight from 28 to 82.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem115

/-- Centered icosikaiheptagonal numbers from scratch:
    seed 1, then each layer adds twenty-seven times
    the layer index. -/
def cihept : Nat -> Nat
  | 0 => 1
  | n + 1 => cihept n + 27 * (n + 1)

theorem cihept_zero : cihept 0 = 1 := rfl
theorem cihept_one : cihept 1 = 28 := rfl
theorem cihept_two : cihept 2 = 82 := rfl
theorem cihept_three : cihept 3 = 163 := rfl
theorem cihept_four : cihept 4 = 271 := rfl
theorem cihept_five : cihept 5 = 406 := rfl

theorem cihept_succ (n : Nat) :
    cihept (n + 1) = cihept n + 27 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `27 * (n+1)`. -/
theorem cihept_gap (n : Nat) :
    cihept (n + 1) - cihept n = 27 * (n + 1) := by
  rw [cihept_succ]; omega

/-- Every step adds at least 27. -/
theorem cihept_add_twentyseven_le_succ (n : Nat) :
    cihept n + 27 <= cihept (n + 1) := by
  rw [cihept_succ]; omega

/-- Every step is strict. -/
theorem cihept_strict_step (n : Nat) :
    cihept n < cihept (n + 1) := by
  have h := cihept_add_twentyseven_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cihept_mono_step (n : Nat) :
    cihept n <= cihept (n + 1) := by
  have h := cihept_strict_step n; omega

/-- Gaps strictly increase, by exactly 27 each layer:
    constant second difference 27. -/
theorem cihept_gap_succ (n : Nat) :
    cihept (n + 2) - cihept (n + 1) =
      (cihept (n + 1) - cihept n) + 27 := by
  have h1 : cihept (n + 1) = cihept n + 27 * (n + 1) := cihept_succ n
  have h2 : cihept (n + 2) = cihept (n + 1) + 27 * (n + 2) :=
    cihept_succ (n + 1)
  omega

/-- Linear lower bound: at least `27n+1`, tight at the
    first two indices. -/
theorem twentyseven_mul_add_one_le_cihept (n : Nat) :
    27 * n + 1 <= cihept n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cihept_succ]
    show 27 * (n + 1) + 1 <= cihept n + 27 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cihept (n : Nat) :
    1 <= cihept n := by
  have h := twentyseven_mul_add_one_le_cihept n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cihept_mono {m n : Nat} (h : m <= n) :
    cihept m <= cihept n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cihept_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `27k+1` invariant: every value is twenty-seven
    times something plus one. -/
theorem cihept_eq_twentyseven_mul_add_one (n : Nat) :
    ∃ k, cihept n = 27 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cihept_succ, hk]; omega⟩

/-- No value is a multiple of 27, and none is `27k+2`:
    the invariant excludes both residue classes. -/
theorem cihept_not_multiple_or_two (n : Nat) :
    (∀ k, cihept n ≠ 27 * k) ∧ (∀ k, cihept n ≠ 27 * k + 2) := by
  obtain ⟨k, hk⟩ := cihept_eq_twentyseven_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cihept_eq_one_iff {n : Nat} :
    cihept n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := twentyseven_mul_add_one_le_cihept n
      omega
  · rintro rfl; rfl

/-- 28 is hit exactly at index 1. -/
theorem cihept_eq_twentyeight_iff {n : Nat} :
    cihept n = 28 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cihept_zero] at h; omega
      · omega
    · have hge : cihept 2 <= cihept n := cihept_mono (by omega)
      rw [cihept_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 29..81 is skipped entirely: every value
    is at most 28 or at least 82. -/
theorem cihept_le_twentyeight_or_eightytwo_le (n : Nat) :
    cihept n <= 28 ∨ 82 <= cihept n := by
  by_cases hn : n <= 1
  · left
    have hle : cihept n <= cihept 1 := cihept_mono hn
    rw [cihept_one] at hle
    exact hle
  · right
    have hge : cihept 2 <= cihept n := cihept_mono (by omega)
    rw [cihept_two] at hge
    exact hge

/-- Boundary witness: 55 satisfies the `27k+1`
    invariant (`55 = 27*2+1`) yet is never hit, so
    the invariant is necessary but not sufficient. -/
theorem cihept_ne_fiftyfive (n : Nat) : cihept n ≠ 55 := by
  rcases cihept_le_twentyeight_or_eightytwo_le n with h | h <;> omega

/-- Not additive: `cihept 2 ≠ cihept 1 + cihept 1` (82
    against 56), and no constant step: the first two
    gaps differ. -/
theorem cihept_not_additive_no_constant_step :
    cihept 2 ≠ cihept 1 + cihept 1 ∧
    cihept 1 - cihept 0 ≠ cihept 2 - cihept 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the bound. -/
theorem cihept_unbounded (bound : Nat) :
    ∃ n, bound < cihept n := by
  exact ⟨bound, by
    have h := twentyseven_mul_add_one_le_cihept bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds
    more than that bound. -/
theorem cihept_gap_unbounded (bound : Nat) :
    ∃ n, bound < cihept (n + 1) - cihept n := by
  exact ⟨bound, by rw [cihept_gap]; omega⟩

/-- Boundary: 1 and 28 are hit exactly at indices 0
    and 1, the band 29..81 is skipped, and 55 passes
    the `27k+1` invariant yet is never hit. -/
theorem boundary :
    cihept 0 = 1 ∧ cihept 1 = 28 ∧ cihept 2 = 82 ∧
      (∀ n : Nat, cihept n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cihept n = 28 ↔ n = 1) ∧
      (∀ n : Nat, cihept n <= 28 ∨ 82 <= cihept n) ∧
      (∀ n : Nat, cihept n ≠ 55) ∧
      (∀ n : Nat, ∃ k, cihept n = 27 * k + 1) := by
  refine ⟨cihept_zero, cihept_one, cihept_two,
    fun n => cihept_eq_one_iff,
    fun n => cihept_eq_twentyeight_iff,
    cihept_le_twentyeight_or_eightytwo_le,
    cihept_ne_fiftyfive,
    cihept_eq_twentyseven_mul_add_one⟩

end Theorem115
