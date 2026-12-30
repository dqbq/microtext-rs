/- theorem-111: Nat centered icosikaipentagonal boundary.
  Centered icosikaipentagonal numbers from scratch by
  their gap recurrence `cipep 0 = 1`,
  `cipep (n+1) = cipep n + 25 * (n+1)`
  (1, 26, 76, 151, 251, 376, ...): a centre dot
  ringed by icosikaipentagonal (25-sided) layers, each
  new layer adding a multiple of twenty-five.
  Centered icosikaipentagonal absence verified by
  code search (0 hits for icosikaipentagonal and
  Theorem111 at 6e90413; centered icosikaitetragonal
  is theorem-109, pentadecagonal pyramidal is
  theorem-110).
  Distinct from the other centered polygonal cases:
  here growth is quadratic with constant second
  difference exactly 25, filling the missing
  twenty-five-sided case.
  Pinned: every value at least 1 and at least
  `25n+1`, strict steps everywhere, monotonicity,
  exact gap `25 * (n+1)`, gaps strictly increasing
  by exactly 25, every value `= 25k+1` for some k
  (hence never a multiple of 25 and never `25k+2`),
  1 hit exactly at index 0, 26 hit exactly at index
  1, the whole band 27..75 skipped (51 is `25*2+1`
  yet still never hit), not additive, no constant
  step, unbounded values and gaps.
  Boundary: the `25k+1` invariant is necessary but
  not sufficient -- 51 passes it and is still skipped
  because the gap jumps straight from 26 to 76.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem111

/-- Centered icosikaipentagonal numbers from scratch:
    seed 1, then each layer adds twenty-five times
    the layer index. -/
def cipep : Nat -> Nat
  | 0 => 1
  | n + 1 => cipep n + 25 * (n + 1)

theorem cipep_zero : cipep 0 = 1 := rfl
theorem cipep_one : cipep 1 = 26 := rfl
theorem cipep_two : cipep 2 = 76 := rfl
theorem cipep_three : cipep 3 = 151 := rfl
theorem cipep_four : cipep 4 = 251 := rfl
theorem cipep_five : cipep 5 = 376 := rfl

theorem cipep_succ (n : Nat) :
    cipep (n + 1) = cipep n + 25 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `25 * (n+1)`. -/
theorem cipep_gap (n : Nat) :
    cipep (n + 1) - cipep n = 25 * (n + 1) := by
  rw [cipep_succ]; omega

/-- Every step adds at least 25. -/
theorem cipep_add_twentyfive_le_succ (n : Nat) :
    cipep n + 25 <= cipep (n + 1) := by
  rw [cipep_succ]; omega

/-- Every step is strict. -/
theorem cipep_strict_step (n : Nat) :
    cipep n < cipep (n + 1) := by
  have h := cipep_add_twentyfive_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cipep_mono_step (n : Nat) :
    cipep n <= cipep (n + 1) := by
  have h := cipep_strict_step n; omega

/-- Gaps strictly increase, by exactly 25 each layer:
    constant second difference 25. -/
theorem cipep_gap_succ (n : Nat) :
    cipep (n + 2) - cipep (n + 1) =
      (cipep (n + 1) - cipep n) + 25 := by
  have h1 : cipep (n + 1) = cipep n + 25 * (n + 1) := cipep_succ n
  have h2 : cipep (n + 2) = cipep (n + 1) + 25 * (n + 2) :=
    cipep_succ (n + 1)
  omega

/-- Linear lower bound: at least `25n+1`, tight at the
    first two indices. -/
theorem twentyfive_mul_add_one_le_cipep (n : Nat) :
    25 * n + 1 <= cipep n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cipep_succ]
    show 25 * (n + 1) + 1 <= cipep n + 25 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cipep (n : Nat) :
    1 <= cipep n := by
  have h := twentyfive_mul_add_one_le_cipep n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cipep_mono {m n : Nat} (h : m <= n) :
    cipep m <= cipep n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cipep_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `25k+1` invariant: every value is twenty-five
    times something plus one. -/
theorem cipep_eq_twentyfive_mul_add_one (n : Nat) :
    ∃ k, cipep n = 25 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cipep_succ, hk]; omega⟩

/-- No value is a multiple of 25, and none is `25k+2`:
    the invariant excludes both residue classes. -/
theorem cipep_not_multiple_or_two (n : Nat) :
    (∀ k, cipep n ≠ 25 * k) ∧ (∀ k, cipep n ≠ 25 * k + 2) := by
  obtain ⟨k, hk⟩ := cipep_eq_twentyfive_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cipep_eq_one_iff {n : Nat} :
    cipep n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := twentyfive_mul_add_one_le_cipep n
      omega
  · rintro rfl; rfl

/-- 26 is hit exactly at index 1. -/
theorem cipep_eq_twentysix_iff {n : Nat} :
    cipep n = 26 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cipep_zero] at h; omega
      · omega
    · have hge : cipep 2 <= cipep n := cipep_mono (by omega)
      rw [cipep_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 27..75 is skipped entirely: every value
    is at most 26 or at least 76. -/
theorem cipep_le_twentysix_or_seventysix_le (n : Nat) :
    cipep n <= 26 ∨ 76 <= cipep n := by
  by_cases hn : n <= 1
  · left
    have hle : cipep n <= cipep 1 := cipep_mono hn
    rw [cipep_one] at hle
    exact hle
  · right
    have hge : cipep 2 <= cipep n := cipep_mono (by omega)
    rw [cipep_two] at hge
    exact hge

/-- Boundary witness: 51 satisfies the `25k+1`
    invariant (`51 = 25*2+1`) yet is never hit, so
    the invariant is necessary but not sufficient. -/
theorem cipep_ne_fiftyone (n : Nat) : cipep n ≠ 51 := by
  rcases cipep_le_twentysix_or_seventysix_le n with h | h <;> omega

/-- Not additive: `cipep 2 ≠ cipep 1 + cipep 1` (76
    against 52), and no constant step: the first two
    gaps differ. -/
theorem cipep_not_additive_no_constant_step :
    cipep 2 ≠ cipep 1 + cipep 1 ∧
    cipep 1 - cipep 0 ≠ cipep 2 - cipep 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the bound. -/
theorem cipep_unbounded (bound : Nat) :
    ∃ n, bound < cipep n := by
  exact ⟨bound, by
    have h := twentyfive_mul_add_one_le_cipep bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds
    more than that bound. -/
theorem cipep_gap_unbounded (bound : Nat) :
    ∃ n, bound < cipep (n + 1) - cipep n := by
  exact ⟨bound, by rw [cipep_gap]; omega⟩

/-- Boundary: 1 and 26 are hit exactly at indices 0
    and 1, the band 27..75 is skipped, and 51 passes
    the `25k+1` invariant yet is never hit. -/
theorem boundary :
    cipep 0 = 1 ∧ cipep 1 = 26 ∧ cipep 2 = 76 ∧
      (∀ n : Nat, cipep n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cipep n = 26 ↔ n = 1) ∧
      (∀ n : Nat, cipep n <= 26 ∨ 76 <= cipep n) ∧
      (∀ n : Nat, cipep n ≠ 51) ∧
      (∀ n : Nat, ∃ k, cipep n = 25 * k + 1) := by
  refine ⟨cipep_zero, cipep_one, cipep_two,
    fun n => cipep_eq_one_iff,
    fun n => cipep_eq_twentysix_iff,
    cipep_le_twentysix_or_seventysix_le,
    cipep_ne_fiftyone,
    cipep_eq_twentyfive_mul_add_one⟩

end Theorem111
