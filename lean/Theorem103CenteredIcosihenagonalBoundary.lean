/- theorem-103: Nat centered icosihenagonal boundary.
  Centered icosihenagonal numbers from scratch by
  their gap recurrence `cih 0 = 1`,
  `cih (n+1) = cih n + 21 * (n+1)`
  (1, 22, 64, 127, 211, 316, ...): a centre dot
  ringed by icosihenagonal (21-sided) layers, each
  new layer adding a multiple of twenty-one.
  Centered icosihenagonal absence verified by grep
  over the whole tree (0 hits for icosihenagonal
  and Theorem103 at head 29a4239; centered
  icosagonal is theorem-101, hendecagonal pyramidal
  is theorem-102).
  Distinct from the other centered polygonal cases:
  here growth is quadratic with constant second
  difference exactly 21, filling the missing
  twenty-one-sided case.
  Pinned: every value at least 1 and at least
  `21n+1`, strict steps everywhere, monotonicity,
  exact gap `21 * (n+1)`, gaps strictly increasing
  by exactly 21, every value `= 21k+1` for some k
  (hence never a multiple of 21 and never `21k+2`),
  1 hit exactly at index 0, 22 hit exactly at index
  1, the whole band 23..63 skipped (43 is `21*2+1`
  yet still never hit), not additive, no constant
  step, unbounded values and gaps.
  Boundary: the `21k+1` invariant is necessary but
  not sufficient -- 43 passes it and is still skipped
  because the gap jumps straight from 22 to 64.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem103

/-- Centered icosihenagonal numbers from scratch:
    seed 1, then each layer adds twenty-one times
    the layer index. -/
def cih : Nat -> Nat
  | 0 => 1
  | n + 1 => cih n + 21 * (n + 1)

theorem cih_zero : cih 0 = 1 := rfl
theorem cih_one : cih 1 = 22 := rfl
theorem cih_two : cih 2 = 64 := rfl
theorem cih_three : cih 3 = 127 := rfl
theorem cih_four : cih 4 = 211 := rfl
theorem cih_five : cih 5 = 316 := rfl

theorem cih_succ (n : Nat) :
    cih (n + 1) = cih n + 21 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `21 * (n+1)`. -/
theorem cih_gap (n : Nat) :
    cih (n + 1) - cih n = 21 * (n + 1) := by
  rw [cih_succ]; omega

/-- Every step adds at least 21. -/
theorem cih_add_twentyone_le_succ (n : Nat) :
    cih n + 21 <= cih (n + 1) := by
  rw [cih_succ]; omega

/-- Every step is strict. -/
theorem cih_strict_step (n : Nat) :
    cih n < cih (n + 1) := by
  have h := cih_add_twentyone_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cih_mono_step (n : Nat) :
    cih n <= cih (n + 1) := by
  have h := cih_strict_step n; omega

/-- Gaps strictly increase, by exactly 21 each layer:
    constant second difference 21. -/
theorem cih_gap_succ (n : Nat) :
    cih (n + 2) - cih (n + 1) =
      (cih (n + 1) - cih n) + 21 := by
  have h1 : cih (n + 1) = cih n + 21 * (n + 1) := cih_succ n
  have h2 : cih (n + 2) = cih (n + 1) + 21 * (n + 2) :=
    cih_succ (n + 1)
  omega

/-- Linear lower bound: at least `21n+1`, tight at the
    first two indices. -/
theorem twentyone_mul_add_one_le_cih (n : Nat) :
    21 * n + 1 <= cih n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cih_succ]
    show 21 * (n + 1) + 1 <= cih n + 21 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cih (n : Nat) :
    1 <= cih n := by
  have h := twentyone_mul_add_one_le_cih n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cih_mono {m n : Nat} (h : m <= n) :
    cih m <= cih n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cih_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `21k+1` invariant: every value is twenty-one
    times something plus one. -/
theorem cih_eq_twentyone_mul_add_one (n : Nat) :
    ∃ k, cih n = 21 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cih_succ, hk]; omega⟩

/-- No value is a multiple of 21, and none is `21k+2`:
    the invariant excludes both residue classes. -/
theorem cih_not_multiple_or_two (n : Nat) :
    (∀ k, cih n ≠ 21 * k) ∧ (∀ k, cih n ≠ 21 * k + 2) := by
  obtain ⟨k, hk⟩ := cih_eq_twentyone_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cih_eq_one_iff {n : Nat} :
    cih n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := twentyone_mul_add_one_le_cih n
      omega
  · rintro rfl; rfl

/-- 22 is hit exactly at index 1. -/
theorem cih_eq_twentytwo_iff {n : Nat} :
    cih n = 22 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cih_zero] at h; omega
      · omega
    · have hge : cih 2 <= cih n := cih_mono (by omega)
      rw [cih_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 23..63 is skipped entirely: every value
    is at most 22 or at least 64. -/
theorem cih_le_twentytwo_or_sixtyfour_le (n : Nat) :
    cih n <= 22 ∨ 64 <= cih n := by
  by_cases hn : n <= 1
  · left
    have hle : cih n <= cih 1 := cih_mono hn
    rw [cih_one] at hle
    exact hle
  · right
    have hge : cih 2 <= cih n := cih_mono (by omega)
    rw [cih_two] at hge
    exact hge

/-- Boundary witness: 43 satisfies the `21k+1`
    invariant (`43 = 21*2+1`) yet is never hit, so
    the invariant is necessary but not sufficient. -/
theorem cih_ne_fortythree (n : Nat) : cih n ≠ 43 := by
  rcases cih_le_twentytwo_or_sixtyfour_le n with h | h <;> omega

/-- Not additive: `cih 2 ≠ cih 1 + cih 1` (64 against
    44), and no constant step: the first two gaps
    differ. -/
theorem cih_not_additive_no_constant_step :
    cih 2 ≠ cih 1 + cih 1 ∧
    cih 1 - cih 0 ≠ cih 2 - cih 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the bound. -/
theorem cih_unbounded (bound : Nat) :
    ∃ n, bound < cih n := by
  exact ⟨bound, by
    have h := twentyone_mul_add_one_le_cih bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds
    more than that bound. -/
theorem cih_gap_unbounded (bound : Nat) :
    ∃ n, bound < cih (n + 1) - cih n := by
  exact ⟨bound, by rw [cih_gap]; omega⟩

/-- Boundary: 1 and 22 are hit exactly at indices 0
    and 1, the band 23..63 is skipped, and 43 passes
    the `21k+1` invariant yet is never hit. -/
theorem boundary :
    cih 0 = 1 ∧ cih 1 = 22 ∧ cih 2 = 64 ∧
      (∀ n : Nat, cih n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cih n = 22 ↔ n = 1) ∧
      (∀ n : Nat, cih n <= 22 ∨ 64 <= cih n) ∧
      (∀ n : Nat, cih n ≠ 43) ∧
      (∀ n : Nat, ∃ k, cih n = 21 * k + 1) := by
  refine ⟨cih_zero, cih_one, cih_two,
    fun n => cih_eq_one_iff,
    fun n => cih_eq_twentytwo_iff,
    cih_le_twentytwo_or_sixtyfour_le,
    cih_ne_fortythree,
    cih_eq_twentyone_mul_add_one⟩

end Theorem103
