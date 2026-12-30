/- theorem-105: Nat centered icosikaidigonal boundary.
  Centered icosikaidigonal numbers from scratch by
  their gap recurrence `cik 0 = 1`,
  `cik (n+1) = cik n + 22 * (n+1)`
  (1, 23, 67, 133, 221, 331, ...): a centre dot
  ringed by icosikaidigonal (22-sided) layers, each
  new layer adding a multiple of twenty-two.
  Centered icosikaidigonal absence verified in the
  lean/ listing (no Theorem105 or icosikaidigonal
  file at head dc7e0e8; centered icosihenagonal is
  theorem-103, dodecagonal pyramidal is
  theorem-104).
  Distinct from the other centered polygonal cases:
  here growth is quadratic with constant second
  difference exactly 22, filling the missing
  twenty-two-sided case.
  Pinned: every value at least 1 and at least
  `22n+1`, strict steps everywhere, monotonicity,
  exact gap `22 * (n+1)`, gaps strictly increasing
  by exactly 22, every value `= 22k+1` for some k
  (hence never a multiple of 22 and never `22k+2`),
  1 hit exactly at index 0, 23 hit exactly at index
  1, the whole band 24..66 skipped (45 is `22*2+1`
  yet still never hit), not additive, no constant
  step, unbounded values and gaps.
  Boundary: the `22k+1` invariant is necessary but
  not sufficient -- 45 passes it and is still skipped
  because the gap jumps straight from 23 to 67.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem105

/-- Centered icosikaidigonal numbers from scratch:
    seed 1, then each layer adds twenty-two times
    the layer index. -/
def cik : Nat -> Nat
  | 0 => 1
  | n + 1 => cik n + 22 * (n + 1)

theorem cik_zero : cik 0 = 1 := rfl
theorem cik_one : cik 1 = 23 := rfl
theorem cik_two : cik 2 = 67 := rfl
theorem cik_three : cik 3 = 133 := rfl
theorem cik_four : cik 4 = 221 := rfl
theorem cik_five : cik 5 = 331 := rfl

theorem cik_succ (n : Nat) :
    cik (n + 1) = cik n + 22 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `22 * (n+1)`. -/
theorem cik_gap (n : Nat) :
    cik (n + 1) - cik n = 22 * (n + 1) := by
  rw [cik_succ]; omega

/-- Every step adds at least 22. -/
theorem cik_add_twentytwo_le_succ (n : Nat) :
    cik n + 22 <= cik (n + 1) := by
  rw [cik_succ]; omega

/-- Every step is strict. -/
theorem cik_strict_step (n : Nat) :
    cik n < cik (n + 1) := by
  have h := cik_add_twentytwo_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cik_mono_step (n : Nat) :
    cik n <= cik (n + 1) := by
  have h := cik_strict_step n; omega

/-- Gaps strictly increase, by exactly 22 each layer:
    constant second difference 22. -/
theorem cik_gap_succ (n : Nat) :
    cik (n + 2) - cik (n + 1) =
      (cik (n + 1) - cik n) + 22 := by
  have h1 : cik (n + 1) = cik n + 22 * (n + 1) := cik_succ n
  have h2 : cik (n + 2) = cik (n + 1) + 22 * (n + 2) :=
    cik_succ (n + 1)
  omega

/-- Linear lower bound: at least `22n+1`, tight at the
    first two indices. -/
theorem twentytwo_mul_add_one_le_cik (n : Nat) :
    22 * n + 1 <= cik n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cik_succ]
    show 22 * (n + 1) + 1 <= cik n + 22 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cik (n : Nat) :
    1 <= cik n := by
  have h := twentytwo_mul_add_one_le_cik n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cik_mono {m n : Nat} (h : m <= n) :
    cik m <= cik n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cik_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `22k+1` invariant: every value is twenty-two
    times something plus one. -/
theorem cik_eq_twentytwo_mul_add_one (n : Nat) :
    ∃ k, cik n = 22 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cik_succ, hk]; omega⟩

/-- No value is a multiple of 22, and none is `22k+2`:
    the invariant excludes both residue classes. -/
theorem cik_not_multiple_or_two (n : Nat) :
    (∀ k, cik n ≠ 22 * k) ∧ (∀ k, cik n ≠ 22 * k + 2) := by
  obtain ⟨k, hk⟩ := cik_eq_twentytwo_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cik_eq_one_iff {n : Nat} :
    cik n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := twentytwo_mul_add_one_le_cik n
      omega
  · rintro rfl; rfl

/-- 23 is hit exactly at index 1. -/
theorem cik_eq_twentythree_iff {n : Nat} :
    cik n = 23 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cik_zero] at h; omega
      · omega
    · have hge : cik 2 <= cik n := cik_mono (by omega)
      rw [cik_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 24..66 is skipped entirely: every value
    is at most 23 or at least 67. -/
theorem cik_le_twentythree_or_sixtyseven_le (n : Nat) :
    cik n <= 23 ∨ 67 <= cik n := by
  by_cases hn : n <= 1
  · left
    have hle : cik n <= cik 1 := cik_mono hn
    rw [cik_one] at hle
    exact hle
  · right
    have hge : cik 2 <= cik n := cik_mono (by omega)
    rw [cik_two] at hge
    exact hge

/-- Boundary witness: 45 satisfies the `22k+1`
    invariant (`45 = 22*2+1`) yet is never hit, so
    the invariant is necessary but not sufficient. -/
theorem cik_ne_fortyfive (n : Nat) : cik n ≠ 45 := by
  rcases cik_le_twentythree_or_sixtyseven_le n with h | h <;> omega

/-- Not additive: `cik 2 ≠ cik 1 + cik 1` (67 against
    46), and no constant step: the first two gaps
    differ. -/
theorem cik_not_additive_no_constant_step :
    cik 2 ≠ cik 1 + cik 1 ∧
    cik 1 - cik 0 ≠ cik 2 - cik 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the bound. -/
theorem cik_unbounded (bound : Nat) :
    ∃ n, bound < cik n := by
  exact ⟨bound, by
    have h := twentytwo_mul_add_one_le_cik bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds
    more than that bound. -/
theorem cik_gap_unbounded (bound : Nat) :
    ∃ n, bound < cik (n + 1) - cik n := by
  exact ⟨bound, by rw [cik_gap]; omega⟩

/-- Boundary: 1 and 23 are hit exactly at indices 0
    and 1, the band 24..66 is skipped, and 45 passes
    the `22k+1` invariant yet is never hit. -/
theorem boundary :
    cik 0 = 1 ∧ cik 1 = 23 ∧ cik 2 = 67 ∧
      (∀ n : Nat, cik n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cik n = 23 ↔ n = 1) ∧
      (∀ n : Nat, cik n <= 23 ∨ 67 <= cik n) ∧
      (∀ n : Nat, cik n ≠ 45) ∧
      (∀ n : Nat, ∃ k, cik n = 22 * k + 1) := by
  refine ⟨cik_zero, cik_one, cik_two,
    fun n => cik_eq_one_iff,
    fun n => cik_eq_twentythree_iff,
    cik_le_twentythree_or_sixtyseven_le,
    cik_ne_fortyfive,
    cik_eq_twentytwo_mul_add_one⟩

end Theorem105
