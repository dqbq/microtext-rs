/- theorem-109: Nat centered icosikaitetragonal boundary.
  Centered icosikaitetragonal numbers from scratch by
  their gap recurrence `citet 0 = 1`,
  `citet (n+1) = citet n + 24 * (n+1)`
  (1, 25, 73, 145, 241, 361, ...): a centre dot
  ringed by icosikaitetragonal (24-sided) layers, each
  new layer adding a multiple of twenty-four.
  Centered icosikaitetragonal absence verified by
  code search (0 hits for icosikaitetragonal and
  Theorem109 at 3ed5b18; centered icosikaitrigonal
  is theorem-107, tetradecagonal pyramidal is
  theorem-108).
  Distinct from the other centered polygonal cases:
  here growth is quadratic with constant second
  difference exactly 24, filling the missing
  twenty-four-sided case.
  Pinned: every value at least 1 and at least
  `24n+1`, strict steps everywhere, monotonicity,
  exact gap `24 * (n+1)`, gaps strictly increasing
  by exactly 24, every value `= 24k+1` for some k
  (hence never a multiple of 24 and never `24k+2`),
  1 hit exactly at index 0, 25 hit exactly at index
  1, the whole band 26..72 skipped (49 is `24*2+1`
  yet still never hit), not additive, no constant
  step, unbounded values and gaps.
  Boundary: the `24k+1` invariant is necessary but
  not sufficient -- 49 passes it and is still skipped
  because the gap jumps straight from 25 to 73.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem109

/-- Centered icosikaitetragonal numbers from scratch:
    seed 1, then each layer adds twenty-four times
    the layer index. -/
def citet : Nat -> Nat
  | 0 => 1
  | n + 1 => citet n + 24 * (n + 1)

theorem citet_zero : citet 0 = 1 := rfl
theorem citet_one : citet 1 = 25 := rfl
theorem citet_two : citet 2 = 73 := rfl
theorem citet_three : citet 3 = 145 := rfl
theorem citet_four : citet 4 = 241 := rfl
theorem citet_five : citet 5 = 361 := rfl

theorem citet_succ (n : Nat) :
    citet (n + 1) = citet n + 24 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `24 * (n+1)`. -/
theorem citet_gap (n : Nat) :
    citet (n + 1) - citet n = 24 * (n + 1) := by
  rw [citet_succ]; omega

/-- Every step adds at least 24. -/
theorem citet_add_twentyfour_le_succ (n : Nat) :
    citet n + 24 <= citet (n + 1) := by
  rw [citet_succ]; omega

/-- Every step is strict. -/
theorem citet_strict_step (n : Nat) :
    citet n < citet (n + 1) := by
  have h := citet_add_twentyfour_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem citet_mono_step (n : Nat) :
    citet n <= citet (n + 1) := by
  have h := citet_strict_step n; omega

/-- Gaps strictly increase, by exactly 24 each layer:
    constant second difference 24. -/
theorem citet_gap_succ (n : Nat) :
    citet (n + 2) - citet (n + 1) =
      (citet (n + 1) - citet n) + 24 := by
  have h1 : citet (n + 1) = citet n + 24 * (n + 1) := citet_succ n
  have h2 : citet (n + 2) = citet (n + 1) + 24 * (n + 2) :=
    citet_succ (n + 1)
  omega

/-- Linear lower bound: at least `24n+1`, tight at the
    first two indices. -/
theorem twentyfour_mul_add_one_le_citet (n : Nat) :
    24 * n + 1 <= citet n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [citet_succ]
    show 24 * (n + 1) + 1 <= citet n + 24 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_citet (n : Nat) :
    1 <= citet n := by
  have h := twentyfour_mul_add_one_le_citet n; omega

/-- Monotonicity: later layers never shrink. -/
theorem citet_mono {m n : Nat} (h : m <= n) :
    citet m <= citet n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := citet_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `24k+1` invariant: every value is twenty-four
    times something plus one. -/
theorem citet_eq_twentyfour_mul_add_one (n : Nat) :
    ∃ k, citet n = 24 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [citet_succ, hk]; omega⟩

/-- No value is a multiple of 24, and none is `24k+2`:
    the invariant excludes both residue classes. -/
theorem citet_not_multiple_or_two (n : Nat) :
    (∀ k, citet n ≠ 24 * k) ∧ (∀ k, citet n ≠ 24 * k + 2) := by
  obtain ⟨k, hk⟩ := citet_eq_twentyfour_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem citet_eq_one_iff {n : Nat} :
    citet n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := twentyfour_mul_add_one_le_citet n
      omega
  · rintro rfl; rfl

/-- 25 is hit exactly at index 1. -/
theorem citet_eq_twentyfive_iff {n : Nat} :
    citet n = 25 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, citet_zero] at h; omega
      · omega
    · have hge : citet 2 <= citet n := citet_mono (by omega)
      rw [citet_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 26..72 is skipped entirely: every value
    is at most 25 or at least 73. -/
theorem citet_le_twentyfive_or_seventythree_le (n : Nat) :
    citet n <= 25 ∨ 73 <= citet n := by
  by_cases hn : n <= 1
  · left
    have hle : citet n <= citet 1 := citet_mono hn
    rw [citet_one] at hle
    exact hle
  · right
    have hge : citet 2 <= citet n := citet_mono (by omega)
    rw [citet_two] at hge
    exact hge

/-- Boundary witness: 49 satisfies the `24k+1`
    invariant (`49 = 24*2+1`) yet is never hit, so
    the invariant is necessary but not sufficient. -/
theorem citet_ne_fortynine (n : Nat) : citet n ≠ 49 := by
  rcases citet_le_twentyfive_or_seventythree_le n with h | h <;> omega

/-- Not additive: `citet 2 ≠ citet 1 + citet 1` (73
    against 50), and no constant step: the first two
    gaps differ. -/
theorem citet_not_additive_no_constant_step :
    citet 2 ≠ citet 1 + citet 1 ∧
    citet 1 - citet 0 ≠ citet 2 - citet 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the bound. -/
theorem citet_unbounded (bound : Nat) :
    ∃ n, bound < citet n := by
  exact ⟨bound, by
    have h := twentyfour_mul_add_one_le_citet bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds
    more than that bound. -/
theorem citet_gap_unbounded (bound : Nat) :
    ∃ n, bound < citet (n + 1) - citet n := by
  exact ⟨bound, by rw [citet_gap]; omega⟩

/-- Boundary: 1 and 25 are hit exactly at indices 0
    and 1, the band 26..72 is skipped, and 49 passes
    the `24k+1` invariant yet is never hit. -/
theorem boundary :
    citet 0 = 1 ∧ citet 1 = 25 ∧ citet 2 = 73 ∧
      (∀ n : Nat, citet n = 1 ↔ n = 0) ∧
      (∀ n : Nat, citet n = 25 ↔ n = 1) ∧
      (∀ n : Nat, citet n <= 25 ∨ 73 <= citet n) ∧
      (∀ n : Nat, citet n ≠ 49) ∧
      (∀ n : Nat, ∃ k, citet n = 24 * k + 1) := by
  refine ⟨citet_zero, citet_one, citet_two,
    fun n => citet_eq_one_iff,
    fun n => citet_eq_twentyfive_iff,
    citet_le_twentyfive_or_seventythree_le,
    citet_ne_fortynine,
    citet_eq_twentyfour_mul_add_one⟩

end Theorem109
