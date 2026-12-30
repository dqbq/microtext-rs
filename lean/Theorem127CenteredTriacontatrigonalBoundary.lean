/- theorem-127: Nat centered triacontatrigonal
  boundary.  Centered triacontatrigonal numbers
  from scratch by their gap recurrence
  `cttg 0 = 1`,
  `cttg (n+1) = cttg n + 33 * (n+1)`
  (1, 34, 100, 199, 331, 496, ...): a centre dot
  ringed by triacontatrigonal (33-sided) layers,
  each new layer adding a multiple of thirty-three.
  Values checked independently against the closed
  form `1 + 33 * n * (n+1) / 2`.
  Absence verified against the main tree at
  7061281: no Theorem127 file and no
  triacontatrigonal file (centered
  triacontadigonal is theorem-125,
  icosikaitrigonal pyramidal is theorem-126).
  Distinct from theorem-125 (32-sided, second
  difference exactly 32) and theorem-126
  (icosikaitrigonal pyramidal): here growth is
  quadratic with constant second difference
  exactly 33, filling the missing thirty-three-sided
  centered case in the alternating series.
  Pinned: every value at least 1 and at least
  `33n+1`, strict steps everywhere, monotonicity,
  exact gap `33 * (n+1)`, gaps strictly increasing
  by exactly 33, every value `= 33k+1` for some k
  (hence never a multiple of 33 and never
  `33k+2`), 1 hit exactly at index 0, 34 hit
  exactly at index 1, the whole band 35..99
  skipped (67 is `33*2+1` yet still never hit),
  not additive, no constant step, unbounded
  values and gaps.
  Boundary: the `33k+1` invariant is necessary but
  not sufficient -- 67 passes it and is still
  skipped because the gap jumps straight from 34
  to 100.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem127

/-- Centered triacontatrigonal numbers from
    scratch: seed 1, then each layer adds
    thirty-three times the layer index. -/
def cttg : Nat -> Nat
  | 0 => 1
  | n + 1 => cttg n + 33 * (n + 1)

theorem cttg_zero : cttg 0 = 1 := rfl
theorem cttg_one : cttg 1 = 34 := rfl
theorem cttg_two : cttg 2 = 100 := rfl
theorem cttg_three : cttg 3 = 199 := rfl
theorem cttg_four : cttg 4 = 331 := rfl
theorem cttg_five : cttg 5 = 496 := rfl

theorem cttg_succ (n : Nat) :
    cttg (n + 1) = cttg n + 33 * (n + 1) := rfl

/-- Exact gap: each step adds exactly
    `33 * (n+1)`. -/
theorem cttg_gap (n : Nat) :
    cttg (n + 1) - cttg n = 33 * (n + 1) := by
  rw [cttg_succ]; omega

/-- Every step adds at least 33. -/
theorem cttg_add_thirtythree_le_succ (n : Nat) :
    cttg n + 33 <= cttg (n + 1) := by
  rw [cttg_succ]; omega

/-- Every step is strict. -/
theorem cttg_strict_step (n : Nat) :
    cttg n < cttg (n + 1) := by
  have h := cttg_add_thirtythree_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cttg_mono_step (n : Nat) :
    cttg n <= cttg (n + 1) := by
  have h := cttg_strict_step n; omega

/-- Gaps strictly increase, by exactly 33 each
    layer: constant second difference 33. -/
theorem cttg_gap_succ (n : Nat) :
    cttg (n + 2) - cttg (n + 1) =
      (cttg (n + 1) - cttg n) + 33 := by
  have h1 : cttg (n + 1) =
      cttg n + 33 * (n + 1) := cttg_succ n
  have h2 : cttg (n + 2) =
      cttg (n + 1) + 33 * (n + 2) :=
    cttg_succ (n + 1)
  omega

/-- Linear lower bound: at least `33n+1`, tight
    at the first two indices. -/
theorem thirtythree_mul_add_one_le_cttg (n : Nat) :
    33 * n + 1 <= cttg n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cttg_succ]
    show 33 * (n + 1) + 1 <= cttg n + 33 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cttg (n : Nat) :
    1 <= cttg n := by
  have h := thirtythree_mul_add_one_le_cttg n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cttg_mono {m n : Nat} (h : m <= n) :
    cttg m <= cttg n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cttg_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `33k+1` invariant: every value is
    thirty-three times something plus one. -/
theorem cttg_eq_thirtythree_mul_add_one (n : Nat) :
    ∃ k, cttg n = 33 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cttg_succ, hk]; omega⟩

/-- No value is a multiple of 33, and none is
    `33k+2`: the invariant excludes both residue
    classes. -/
theorem cttg_not_multiple_or_two (n : Nat) :
    (∀ k, cttg n ≠ 33 * k) ∧
      (∀ k, cttg n ≠ 33 * k + 2) := by
  obtain ⟨k, hk⟩ := cttg_eq_thirtythree_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cttg_eq_one_iff {n : Nat} :
    cttg n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := thirtythree_mul_add_one_le_cttg n
      omega
  · rintro rfl; rfl

/-- 34 is hit exactly at index 1. -/
theorem cttg_eq_thirtyfour_iff {n : Nat} :
    cttg n = 34 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cttg_zero] at h; omega
      · omega
    · have hge : cttg 2 <= cttg n :=
        cttg_mono (by omega)
      rw [cttg_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 35..99 is skipped entirely: every
    value is at most 34 or at least 100. -/
theorem cttg_le_thirtyfour_or_hundred_le
    (n : Nat) :
    cttg n <= 34 ∨ 100 <= cttg n := by
  by_cases hn : n <= 1
  · left
    have hle : cttg n <= cttg 1 := cttg_mono hn
    rw [cttg_one] at hle
    exact hle
  · right
    have hge : cttg 2 <= cttg n := cttg_mono (by omega)
    rw [cttg_two] at hge
    exact hge

/-- Boundary witness: 67 satisfies the `33k+1`
    invariant (`67 = 33*2+1`) yet is never hit,
    so the invariant is necessary but not
    sufficient. -/
theorem cttg_ne_sixtyseven (n : Nat) :
    cttg n ≠ 67 := by
  rcases cttg_le_thirtyfour_or_hundred_le n with
    h | h <;> omega

/-- Not additive: `cttg 2 ≠ cttg 1 + cttg 1`
    (100 against 68), and no constant step: the
    first two gaps differ. -/
theorem cttg_not_additive_no_constant_step :
    cttg 2 ≠ cttg 1 + cttg 1 ∧
    cttg 1 - cttg 0 ≠ cttg 2 - cttg 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the
    bound. -/
theorem cttg_unbounded (bound : Nat) :
    ∃ n, bound < cttg n := by
  exact ⟨bound, by
    have h := thirtythree_mul_add_one_le_cttg bound
    omega⟩

/-- Unbounded gaps: past any bound some layer
    adds more than that bound. -/
theorem cttg_gap_unbounded (bound : Nat) :
    ∃ n, bound < cttg (n + 1) - cttg n := by
  exact ⟨bound, by rw [cttg_gap]; omega⟩

/-- Boundary: 1 and 34 are hit exactly at indices
    0 and 1, the band 35..99 is skipped, and 67
    passes the `33k+1` invariant yet is never
    hit. -/
theorem boundary :
    cttg 0 = 1 ∧ cttg 1 = 34 ∧ cttg 2 = 100 ∧
      (∀ n : Nat, cttg n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cttg n = 34 ↔ n = 1) ∧
      (∀ n : Nat, cttg n <= 34 ∨ 100 <= cttg n) ∧
      (∀ n : Nat, cttg n ≠ 67) ∧
      (∀ n : Nat, ∃ k, cttg n = 33 * k + 1) := by
  refine ⟨cttg_zero, cttg_one, cttg_two,
    fun n => cttg_eq_one_iff,
    fun n => cttg_eq_thirtyfour_iff,
    cttg_le_thirtyfour_or_hundred_le,
    cttg_ne_sixtyseven,
    cttg_eq_thirtythree_mul_add_one⟩

end Theorem127
