/- theorem-92: Nat centered pentadecagonal boundary.
  Centered pentadecagonal numbers from scratch by their
  gap recurrence `cpd 0 = 1`,
  `cpd (n+1) = cpd n + 15 * (n+1)`
  (1, 16, 46, 91, 151, 226, ...): a centre dot ringed
  by pentadecagonal (15-sided) layers, each new layer
  adding a multiple of fifteen.  Centered
  pentadecagonal absence verified by grep over lean/
  filenames (no pentadecagonal file; centered
  tetradecagonal is theorem-89, centered tridecagonal
  is theorem-88).  Distinct from theorem-91's pick
  (pentagonal pyramidal) and from the other centered
  polygonal cases: here growth is quadratic with
  constant second difference exactly 15, filling the
  missing fifteen-sided case.  Pinned: every value at
  least 1 and at least `15n+1`, strict steps
  everywhere, monotonicity, exact gap `15 * (n+1)`,
  gaps strictly increasing by exactly 15, every value
  `= 15k+1` for some k (hence never a multiple of 15
  and never `15k+2`), 1 hit exactly at index 0, 16 hit
  exactly at index 1, the whole band 17..45 skipped
  (31 is `15*2+1` yet still never hit), not additive,
  no constant step, unbounded values and gaps.
  Boundary: the `15k+1` invariant is necessary but
  not sufficient -- 31 passes it and is still skipped
  because the gap jumps straight from 16 to 46.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem92

/-- Centered pentadecagonal numbers from scratch: seed 1,
    then each layer adds fifteen times the layer index. -/
def cpd : Nat -> Nat
  | 0 => 1
  | n + 1 => cpd n + 15 * (n + 1)

theorem cpd_zero : cpd 0 = 1 := rfl
theorem cpd_one : cpd 1 = 16 := rfl
theorem cpd_two : cpd 2 = 46 := rfl
theorem cpd_three : cpd 3 = 91 := rfl
theorem cpd_four : cpd 4 = 151 := rfl
theorem cpd_five : cpd 5 = 226 := rfl

theorem cpd_succ (n : Nat) :
    cpd (n + 1) = cpd n + 15 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `15 * (n+1)`. -/
theorem cpd_gap (n : Nat) :
    cpd (n + 1) - cpd n = 15 * (n + 1) := by
  rw [cpd_succ]; omega

/-- Every step adds at least 15. -/
theorem cpd_add_fifteen_le_succ (n : Nat) :
    cpd n + 15 <= cpd (n + 1) := by
  rw [cpd_succ]; omega

/-- Every step is strict. -/
theorem cpd_strict_step (n : Nat) :
    cpd n < cpd (n + 1) := by
  have h := cpd_add_fifteen_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cpd_mono_step (n : Nat) :
    cpd n <= cpd (n + 1) := by
  have h := cpd_strict_step n; omega

/-- Gaps strictly increase, by exactly 15 each layer:
    constant second difference 15. -/
theorem cpd_gap_succ (n : Nat) :
    cpd (n + 2) - cpd (n + 1) =
      (cpd (n + 1) - cpd n) + 15 := by
  have h1 : cpd (n + 1) = cpd n + 15 * (n + 1) := cpd_succ n
  have h2 : cpd (n + 2) = cpd (n + 1) + 15 * (n + 2) :=
    cpd_succ (n + 1)
  omega

/-- Linear lower bound: at least `15n+1`, tight at the
    first two indices. -/
theorem fifteen_mul_add_one_le_cpd (n : Nat) :
    15 * n + 1 <= cpd n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cpd_succ]
    show 15 * (n + 1) + 1 <= cpd n + 15 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cpd (n : Nat) :
    1 <= cpd n := by
  have h := fifteen_mul_add_one_le_cpd n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cpd_mono {m n : Nat} (h : m <= n) :
    cpd m <= cpd n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cpd_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `15k+1` invariant: every value is fifteen times
    something plus one. -/
theorem cpd_eq_fifteen_mul_add_one (n : Nat) :
    ∃ k, cpd n = 15 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cpd_succ, hk]; omega⟩

/-- No value is a multiple of 15, and none is `15k+2`:
    the invariant excludes both residue classes. -/
theorem cpd_not_multiple_or_two (n : Nat) :
    (∀ k, cpd n ≠ 15 * k) ∧ (∀ k, cpd n ≠ 15 * k + 2) := by
  obtain ⟨k, hk⟩ := cpd_eq_fifteen_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cpd_eq_one_iff {n : Nat} :
    cpd n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := fifteen_mul_add_one_le_cpd n
      omega
  · rintro rfl; rfl

/-- 16 is hit exactly at index 1. -/
theorem cpd_eq_sixteen_iff {n : Nat} :
    cpd n = 16 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cpd_zero] at h; omega
      · omega
    · have hge : cpd 2 <= cpd n := cpd_mono (by omega)
      rw [cpd_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 17..45 is skipped entirely: every value is
    at most 16 or at least 46. -/
theorem cpd_le_sixteen_or_fortysix_le (n : Nat) :
    cpd n <= 16 ∨ 46 <= cpd n := by
  by_cases hn : n <= 1
  · left
    have hle : cpd n <= cpd 1 := cpd_mono hn
    rw [cpd_one] at hle
    exact hle
  · right
    have hge : cpd 2 <= cpd n := cpd_mono (by omega)
    rw [cpd_two] at hge
    exact hge

/-- Boundary witness: 31 satisfies the `15k+1` invariant
    (`31 = 15*2+1`) yet is never hit, so the invariant
    is necessary but not sufficient. -/
theorem cpd_ne_thirtyone (n : Nat) : cpd n ≠ 31 := by
  rcases cpd_le_sixteen_or_fortysix_le n with h | h <;> omega

/-- Not additive: `cpd 2 ≠ cpd 1 + cpd 1` (46 against 32),
    and no constant step: the first two gaps differ. -/
theorem cpd_not_additive_no_constant_step :
    cpd 2 ≠ cpd 1 + cpd 1 ∧
    cpd 1 - cpd 0 ≠ cpd 2 - cpd 1 := by
  decide

/-- Unbounded values: past any bound some layer exceeds
    it, already at index equal to the bound. -/
theorem cpd_unbounded (bound : Nat) :
    ∃ n, bound < cpd n := by
  exact ⟨bound, by
    have h := fifteen_mul_add_one_le_cpd bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds more
    than that bound. -/
theorem cpd_gap_unbounded (bound : Nat) :
    ∃ n, bound < cpd (n + 1) - cpd n := by
  exact ⟨bound, by rw [cpd_gap]; omega⟩

/-- Boundary: 1 and 16 are hit exactly at indices 0
    and 1, the band 17..45 is skipped, and 31 passes
    the `15k+1` invariant yet is never hit. -/
theorem boundary :
    cpd 0 = 1 ∧ cpd 1 = 16 ∧ cpd 2 = 46 ∧
      (∀ n : Nat, cpd n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cpd n = 16 ↔ n = 1) ∧
      (∀ n : Nat, cpd n <= 16 ∨ 46 <= cpd n) ∧
      (∀ n : Nat, cpd n ≠ 31) ∧
      (∀ n : Nat, ∃ k, cpd n = 15 * k + 1) := by
  refine ⟨cpd_zero, cpd_one, cpd_two,
    fun n => cpd_eq_one_iff,
    fun n => cpd_eq_sixteen_iff,
    cpd_le_sixteen_or_fortysix_le,
    cpd_ne_thirtyone,
    cpd_eq_fifteen_mul_add_one⟩

end Theorem92
