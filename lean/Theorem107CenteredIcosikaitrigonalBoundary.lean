/- theorem-107: Nat centered icosikaitrigonal boundary.
  Centered icosikaitrigonal numbers from scratch by
  their gap recurrence `cit 0 = 1`,
  `cit (n+1) = cit n + 23 * (n+1)`
  (1, 24, 70, 139, 231, 346, ...): a centre dot
  ringed by icosikaitrigonal (23-sided) layers, each
  new layer adding a multiple of twenty-three.
  Centered icosikaitrigonal absence verified in the
  lean/ listing (no Theorem107 or icosikaitrigonal
  file in the main tree; centered icosikaidigonal
  is theorem-105, tridecagonal pyramidal is
  theorem-106).
  Distinct from the other centered polygonal cases:
  here growth is quadratic with constant second
  difference exactly 23, filling the missing
  twenty-three-sided case.
  Pinned: every value at least 1 and at least
  `23n+1`, strict steps everywhere, monotonicity,
  exact gap `23 * (n+1)`, gaps strictly increasing
  by exactly 23, every value `= 23k+1` for some k
  (hence never a multiple of 23 and never `23k+2`),
  1 hit exactly at index 0, 24 hit exactly at index
  1, the whole band 25..69 skipped (47 is `23*2+1`
  yet still never hit), not additive, no constant
  step, unbounded values and gaps.
  Boundary: the `23k+1` invariant is necessary but
  not sufficient -- 47 passes it and is still skipped
  because the gap jumps straight from 24 to 70.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem107

/-- Centered icosikaitrigonal numbers from scratch:
    seed 1, then each layer adds twenty-three times
    the layer index. -/
def cit : Nat -> Nat
  | 0 => 1
  | n + 1 => cit n + 23 * (n + 1)

theorem cit_zero : cit 0 = 1 := rfl
theorem cit_one : cit 1 = 24 := rfl
theorem cit_two : cit 2 = 70 := rfl
theorem cit_three : cit 3 = 139 := rfl
theorem cit_four : cit 4 = 231 := rfl
theorem cit_five : cit 5 = 346 := rfl

theorem cit_succ (n : Nat) :
    cit (n + 1) = cit n + 23 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `23 * (n+1)`. -/
theorem cit_gap (n : Nat) :
    cit (n + 1) - cit n = 23 * (n + 1) := by
  rw [cit_succ]; omega

/-- Every step adds at least 23. -/
theorem cit_add_twentythree_le_succ (n : Nat) :
    cit n + 23 <= cit (n + 1) := by
  rw [cit_succ]; omega

/-- Every step is strict. -/
theorem cit_strict_step (n : Nat) :
    cit n < cit (n + 1) := by
  have h := cit_add_twentythree_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cit_mono_step (n : Nat) :
    cit n <= cit (n + 1) := by
  have h := cit_strict_step n; omega

/-- Gaps strictly increase, by exactly 23 each layer:
    constant second difference 23. -/
theorem cit_gap_succ (n : Nat) :
    cit (n + 2) - cit (n + 1) =
      (cit (n + 1) - cit n) + 23 := by
  have h1 : cit (n + 1) = cit n + 23 * (n + 1) := cit_succ n
  have h2 : cit (n + 2) = cit (n + 1) + 23 * (n + 2) :=
    cit_succ (n + 1)
  omega

/-- Linear lower bound: at least `23n+1`, tight at the
    first two indices. -/
theorem twentythree_mul_add_one_le_cit (n : Nat) :
    23 * n + 1 <= cit n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cit_succ]
    show 23 * (n + 1) + 1 <= cit n + 23 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cit (n : Nat) :
    1 <= cit n := by
  have h := twentythree_mul_add_one_le_cit n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cit_mono {m n : Nat} (h : m <= n) :
    cit m <= cit n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cit_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `23k+1` invariant: every value is twenty-three
    times something plus one. -/
theorem cit_eq_twentythree_mul_add_one (n : Nat) :
    ∃ k, cit n = 23 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cit_succ, hk]; omega⟩

/-- No value is a multiple of 23, and none is `23k+2`:
    the invariant excludes both residue classes. -/
theorem cit_not_multiple_or_two (n : Nat) :
    (∀ k, cit n ≠ 23 * k) ∧ (∀ k, cit n ≠ 23 * k + 2) := by
  obtain ⟨k, hk⟩ := cit_eq_twentythree_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cit_eq_one_iff {n : Nat} :
    cit n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := twentythree_mul_add_one_le_cit n
      omega
  · rintro rfl; rfl

/-- 24 is hit exactly at index 1. -/
theorem cit_eq_twentyfour_iff {n : Nat} :
    cit n = 24 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cit_zero] at h; omega
      · omega
    · have hge : cit 2 <= cit n := cit_mono (by omega)
      rw [cit_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 25..69 is skipped entirely: every value
    is at most 24 or at least 70. -/
theorem cit_le_twentyfour_or_seventy_le (n : Nat) :
    cit n <= 24 ∨ 70 <= cit n := by
  by_cases hn : n <= 1
  · left
    have hle : cit n <= cit 1 := cit_mono hn
    rw [cit_one] at hle
    exact hle
  · right
    have hge : cit 2 <= cit n := cit_mono (by omega)
    rw [cit_two] at hge
    exact hge

/-- Boundary witness: 47 satisfies the `23k+1`
    invariant (`47 = 23*2+1`) yet is never hit, so
    the invariant is necessary but not sufficient. -/
theorem cit_ne_fortyseven (n : Nat) : cit n ≠ 47 := by
  rcases cit_le_twentyfour_or_seventy_le n with h | h <;> omega

/-- Not additive: `cit 2 ≠ cit 1 + cit 1` (70 against
    48), and no constant step: the first two gaps
    differ. -/
theorem cit_not_additive_no_constant_step :
    cit 2 ≠ cit 1 + cit 1 ∧
    cit 1 - cit 0 ≠ cit 2 - cit 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the bound. -/
theorem cit_unbounded (bound : Nat) :
    ∃ n, bound < cit n := by
  exact ⟨bound, by
    have h := twentythree_mul_add_one_le_cit bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds
    more than that bound. -/
theorem cit_gap_unbounded (bound : Nat) :
    ∃ n, bound < cit (n + 1) - cit n := by
  exact ⟨bound, by rw [cit_gap]; omega⟩

/-- Boundary: 1 and 24 are hit exactly at indices 0
    and 1, the band 25..69 is skipped, and 47 passes
    the `23k+1` invariant yet is never hit. -/
theorem boundary :
    cit 0 = 1 ∧ cit 1 = 24 ∧ cit 2 = 70 ∧
      (∀ n : Nat, cit n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cit n = 24 ↔ n = 1) ∧
      (∀ n : Nat, cit n <= 24 ∨ 70 <= cit n) ∧
      (∀ n : Nat, cit n ≠ 47) ∧
      (∀ n : Nat, ∃ k, cit n = 23 * k + 1) := by
  refine ⟨cit_zero, cit_one, cit_two,
    fun n => cit_eq_one_iff,
    fun n => cit_eq_twentyfour_iff,
    cit_le_twentyfour_or_seventy_le,
    cit_ne_fortyseven,
    cit_eq_twentythree_mul_add_one⟩

end Theorem107
