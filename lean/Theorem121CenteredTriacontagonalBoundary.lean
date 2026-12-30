/- theorem-121: Nat centered triacontagonal boundary.
  Centered triacontagonal numbers from scratch by
  their gap recurrence `ctri 0 = 1`,
  `ctri (n+1) = ctri n + 30 * (n+1)`
  (1, 31, 91, 181, 301, 451, ...): a centre dot
  ringed by triacontagonal (30-sided) layers, each
  new layer adding a multiple of thirty.
  Values checked independently against the closed form
  `1 + 30 * n * (n+1) / 2`.
  Absence: no Theorem121 or triacontagonal file in
  the main tree (centered icosikaienneagonal is
  theorem-119, icosagonal pyramidal is
  theorem-120).
  Distinct from the other centered polygonal cases:
  here growth is quadratic with constant second
  difference exactly 30, filling the missing
  thirty-sided case.
  Pinned: every value at least 1 and at least
  `30n+1`, strict steps everywhere, monotonicity,
  exact gap `30 * (n+1)`, gaps strictly increasing
  by exactly 30, every value `= 30k+1` for some k
  (hence never a multiple of 30 and never `30k+2`),
  1 hit exactly at index 0, 31 hit exactly at index
  1, the whole band 32..90 skipped (61 is `30*2+1`
  yet still never hit), not additive, no constant
  step, unbounded values and gaps.
  Boundary: the `30k+1` invariant is necessary but
  not sufficient -- 61 passes it and is still skipped
  because the gap jumps straight from 31 to 91.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem121

/-- Centered triacontagonal numbers from scratch:
    seed 1, then each layer adds thirty times
    the layer index. -/
def ctri : Nat -> Nat
  | 0 => 1
  | n + 1 => ctri n + 30 * (n + 1)

theorem ctri_zero : ctri 0 = 1 := rfl
theorem ctri_one : ctri 1 = 31 := rfl
theorem ctri_two : ctri 2 = 91 := rfl
theorem ctri_three : ctri 3 = 181 := rfl
theorem ctri_four : ctri 4 = 301 := rfl
theorem ctri_five : ctri 5 = 451 := rfl

theorem ctri_succ (n : Nat) :
    ctri (n + 1) = ctri n + 30 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `30 * (n+1)`. -/
theorem ctri_gap (n : Nat) :
    ctri (n + 1) - ctri n = 30 * (n + 1) := by
  rw [ctri_succ]; omega

/-- Every step adds at least 30. -/
theorem ctri_add_thirty_le_succ (n : Nat) :
    ctri n + 30 <= ctri (n + 1) := by
  rw [ctri_succ]; omega

/-- Every step is strict. -/
theorem ctri_strict_step (n : Nat) :
    ctri n < ctri (n + 1) := by
  have h := ctri_add_thirty_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem ctri_mono_step (n : Nat) :
    ctri n <= ctri (n + 1) := by
  have h := ctri_strict_step n; omega

/-- Gaps strictly increase, by exactly 30 each layer:
    constant second difference 30. -/
theorem ctri_gap_succ (n : Nat) :
    ctri (n + 2) - ctri (n + 1) =
      (ctri (n + 1) - ctri n) + 30 := by
  have h1 : ctri (n + 1) = ctri n + 30 * (n + 1) := ctri_succ n
  have h2 : ctri (n + 2) = ctri (n + 1) + 30 * (n + 2) :=
    ctri_succ (n + 1)
  omega

/-- Linear lower bound: at least `30n+1`, tight at the
    first two indices. -/
theorem thirty_mul_add_one_le_ctri (n : Nat) :
    30 * n + 1 <= ctri n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [ctri_succ]
    show 30 * (n + 1) + 1 <= ctri n + 30 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_ctri (n : Nat) :
    1 <= ctri n := by
  have h := thirty_mul_add_one_le_ctri n; omega

/-- Monotonicity: later layers never shrink. -/
theorem ctri_mono {m n : Nat} (h : m <= n) :
    ctri m <= ctri n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := ctri_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `30k+1` invariant: every value is thirty
    times something plus one. -/
theorem ctri_eq_thirty_mul_add_one (n : Nat) :
    ∃ k, ctri n = 30 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [ctri_succ, hk]; omega⟩

/-- No value is a multiple of 30, and none is `30k+2`:
    the invariant excludes both residue classes. -/
theorem ctri_not_multiple_or_two (n : Nat) :
    (∀ k, ctri n ≠ 30 * k) ∧ (∀ k, ctri n ≠ 30 * k + 2) := by
  obtain ⟨k, hk⟩ := ctri_eq_thirty_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem ctri_eq_one_iff {n : Nat} :
    ctri n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := thirty_mul_add_one_le_ctri n
      omega
  · rintro rfl; rfl

/-- 31 is hit exactly at index 1. -/
theorem ctri_eq_thirtyone_iff {n : Nat} :
    ctri n = 31 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, ctri_zero] at h; omega
      · omega
    · have hge : ctri 2 <= ctri n := ctri_mono (by omega)
      rw [ctri_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 32..90 is skipped entirely: every value
    is at most 31 or at least 91. -/
theorem ctri_le_thirtyone_or_ninetyone_le (n : Nat) :
    ctri n <= 31 ∨ 91 <= ctri n := by
  by_cases hn : n <= 1
  · left
    have hle : ctri n <= ctri 1 := ctri_mono hn
    rw [ctri_one] at hle
    exact hle
  · right
    have hge : ctri 2 <= ctri n := ctri_mono (by omega)
    rw [ctri_two] at hge
    exact hge

/-- Boundary witness: 61 satisfies the `30k+1`
    invariant (`61 = 30*2+1`) yet is never hit, so
    the invariant is necessary but not sufficient. -/
theorem ctri_ne_sixtyone (n : Nat) : ctri n ≠ 61 := by
  rcases ctri_le_thirtyone_or_ninetyone_le n with h | h <;> omega

/-- Not additive: `ctri 2 ≠ ctri 1 + ctri 1` (91
    against 62), and no constant step: the first two
    gaps differ. -/
theorem ctri_not_additive_no_constant_step :
    ctri 2 ≠ ctri 1 + ctri 1 ∧
    ctri 1 - ctri 0 ≠ ctri 2 - ctri 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the bound. -/
theorem ctri_unbounded (bound : Nat) :
    ∃ n, bound < ctri n := by
  exact ⟨bound, by
    have h := thirty_mul_add_one_le_ctri bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds
    more than that bound. -/
theorem ctri_gap_unbounded (bound : Nat) :
    ∃ n, bound < ctri (n + 1) - ctri n := by
  exact ⟨bound, by rw [ctri_gap]; omega⟩

/-- Boundary: 1 and 31 are hit exactly at indices 0
    and 1, the band 32..90 is skipped, and 61 passes
    the `30k+1` invariant yet is never hit. -/
theorem boundary :
    ctri 0 = 1 ∧ ctri 1 = 31 ∧ ctri 2 = 91 ∧
      (∀ n : Nat, ctri n = 1 ↔ n = 0) ∧
      (∀ n : Nat, ctri n = 31 ↔ n = 1) ∧
      (∀ n : Nat, ctri n <= 31 ∨ 91 <= ctri n) ∧
      (∀ n : Nat, ctri n ≠ 61) ∧
      (∀ n : Nat, ∃ k, ctri n = 30 * k + 1) := by
  refine ⟨ctri_zero, ctri_one, ctri_two,
    fun n => ctri_eq_one_iff,
    fun n => ctri_eq_thirtyone_iff,
    ctri_le_thirtyone_or_ninetyone_le,
    ctri_ne_sixtyone,
    ctri_eq_thirty_mul_add_one⟩

end Theorem121
