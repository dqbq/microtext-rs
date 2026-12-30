/- theorem-119: Nat centered icosikaienneagonal boundary.
  Centered icosikaienneagonal numbers from scratch by
  their gap recurrence `cienn 0 = 1`,
  `cienn (n+1) = cienn n + 29 * (n+1)`
  (1, 30, 88, 175, 291, 436, ...): a centre dot
  ringed by icosikaienneagonal (29-sided) layers, each
  new layer adding a multiple of twenty-nine.
  Values checked independently against the closed form
  `1 + 29 * n * (n+1) / 2`.
  Absence: no Theorem119 or icosikaienneagonal file in
  the main tree (centered icosikaioctagonal is
  theorem-117, nonadecagonal pyramidal is
  theorem-118).
  Distinct from the other centered polygonal cases:
  here growth is quadratic with constant second
  difference exactly 29, filling the missing
  twenty-nine-sided case.
  Pinned: every value at least 1 and at least
  `29n+1`, strict steps everywhere, monotonicity,
  exact gap `29 * (n+1)`, gaps strictly increasing
  by exactly 29, every value `= 29k+1` for some k
  (hence never a multiple of 29 and never `29k+2`),
  1 hit exactly at index 0, 30 hit exactly at index
  1, the whole band 31..87 skipped (59 is `29*2+1`
  yet still never hit), not additive, no constant
  step, unbounded values and gaps.
  Boundary: the `29k+1` invariant is necessary but
  not sufficient -- 59 passes it and is still skipped
  because the gap jumps straight from 30 to 88.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem119

/-- Centered icosikaienneagonal numbers from scratch:
    seed 1, then each layer adds twenty-nine times
    the layer index. -/
def cienn : Nat -> Nat
  | 0 => 1
  | n + 1 => cienn n + 29 * (n + 1)

theorem cienn_zero : cienn 0 = 1 := rfl
theorem cienn_one : cienn 1 = 30 := rfl
theorem cienn_two : cienn 2 = 88 := rfl
theorem cienn_three : cienn 3 = 175 := rfl
theorem cienn_four : cienn 4 = 291 := rfl
theorem cienn_five : cienn 5 = 436 := rfl

theorem cienn_succ (n : Nat) :
    cienn (n + 1) = cienn n + 29 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `29 * (n+1)`. -/
theorem cienn_gap (n : Nat) :
    cienn (n + 1) - cienn n = 29 * (n + 1) := by
  rw [cienn_succ]; omega

/-- Every step adds at least 29. -/
theorem cienn_add_twentynine_le_succ (n : Nat) :
    cienn n + 29 <= cienn (n + 1) := by
  rw [cienn_succ]; omega

/-- Every step is strict. -/
theorem cienn_strict_step (n : Nat) :
    cienn n < cienn (n + 1) := by
  have h := cienn_add_twentynine_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cienn_mono_step (n : Nat) :
    cienn n <= cienn (n + 1) := by
  have h := cienn_strict_step n; omega

/-- Gaps strictly increase, by exactly 29 each layer:
    constant second difference 29. -/
theorem cienn_gap_succ (n : Nat) :
    cienn (n + 2) - cienn (n + 1) =
      (cienn (n + 1) - cienn n) + 29 := by
  have h1 : cienn (n + 1) = cienn n + 29 * (n + 1) := cienn_succ n
  have h2 : cienn (n + 2) = cienn (n + 1) + 29 * (n + 2) :=
    cienn_succ (n + 1)
  omega

/-- Linear lower bound: at least `29n+1`, tight at the
    first two indices. -/
theorem twentynine_mul_add_one_le_cienn (n : Nat) :
    29 * n + 1 <= cienn n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cienn_succ]
    show 29 * (n + 1) + 1 <= cienn n + 29 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cienn (n : Nat) :
    1 <= cienn n := by
  have h := twentynine_mul_add_one_le_cienn n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cienn_mono {m n : Nat} (h : m <= n) :
    cienn m <= cienn n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cienn_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `29k+1` invariant: every value is twenty-nine
    times something plus one. -/
theorem cienn_eq_twentynine_mul_add_one (n : Nat) :
    ∃ k, cienn n = 29 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cienn_succ, hk]; omega⟩

/-- No value is a multiple of 29, and none is `29k+2`:
    the invariant excludes both residue classes. -/
theorem cienn_not_multiple_or_two (n : Nat) :
    (∀ k, cienn n ≠ 29 * k) ∧ (∀ k, cienn n ≠ 29 * k + 2) := by
  obtain ⟨k, hk⟩ := cienn_eq_twentynine_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cienn_eq_one_iff {n : Nat} :
    cienn n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := twentynine_mul_add_one_le_cienn n
      omega
  · rintro rfl; rfl

/-- 30 is hit exactly at index 1. -/
theorem cienn_eq_thirty_iff {n : Nat} :
    cienn n = 30 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cienn_zero] at h; omega
      · omega
    · have hge : cienn 2 <= cienn n := cienn_mono (by omega)
      rw [cienn_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 31..87 is skipped entirely: every value
    is at most 30 or at least 88. -/
theorem cienn_le_thirty_or_eightyeight_le (n : Nat) :
    cienn n <= 30 ∨ 88 <= cienn n := by
  by_cases hn : n <= 1
  · left
    have hle : cienn n <= cienn 1 := cienn_mono hn
    rw [cienn_one] at hle
    exact hle
  · right
    have hge : cienn 2 <= cienn n := cienn_mono (by omega)
    rw [cienn_two] at hge
    exact hge

/-- Boundary witness: 59 satisfies the `29k+1`
    invariant (`59 = 29*2+1`) yet is never hit, so
    the invariant is necessary but not sufficient. -/
theorem cienn_ne_fiftynine (n : Nat) : cienn n ≠ 59 := by
  rcases cienn_le_thirty_or_eightyeight_le n with h | h <;> omega

/-- Not additive: `cienn 2 ≠ cienn 1 + cienn 1` (88
    against 60), and no constant step: the first two
    gaps differ. -/
theorem cienn_not_additive_no_constant_step :
    cienn 2 ≠ cienn 1 + cienn 1 ∧
    cienn 1 - cienn 0 ≠ cienn 2 - cienn 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the bound. -/
theorem cienn_unbounded (bound : Nat) :
    ∃ n, bound < cienn n := by
  exact ⟨bound, by
    have h := twentynine_mul_add_one_le_cienn bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds
    more than that bound. -/
theorem cienn_gap_unbounded (bound : Nat) :
    ∃ n, bound < cienn (n + 1) - cienn n := by
  exact ⟨bound, by rw [cienn_gap]; omega⟩

/-- Boundary: 1 and 30 are hit exactly at indices 0
    and 1, the band 31..87 is skipped, and 59 passes
    the `29k+1` invariant yet is never hit. -/
theorem boundary :
    cienn 0 = 1 ∧ cienn 1 = 30 ∧ cienn 2 = 88 ∧
      (∀ n : Nat, cienn n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cienn n = 30 ↔ n = 1) ∧
      (∀ n : Nat, cienn n <= 30 ∨ 88 <= cienn n) ∧
      (∀ n : Nat, cienn n ≠ 59) ∧
      (∀ n : Nat, ∃ k, cienn n = 29 * k + 1) := by
  refine ⟨cienn_zero, cienn_one, cienn_two,
    fun n => cienn_eq_one_iff,
    fun n => cienn_eq_thirty_iff,
    cienn_le_thirty_or_eightyeight_le,
    cienn_ne_fiftynine,
    cienn_eq_twentynine_mul_add_one⟩

end Theorem119
