/- theorem-95: Nat centered heptadecagonal boundary.
  Centered heptadecagonal numbers from scratch by their
  gap recurrence `chep 0 = 1`,
  `chep (n+1) = chep n + 17 * (n+1)`
  (1, 18, 52, 103, 171, 256, ...): a centre dot ringed
  by heptadecagonal (17-sided) layers, each new layer
  adding a multiple of seventeen.  Centered
  heptadecagonal absence verified by grep over lean/
  filenames (no heptadecagonal file; centered
  hexadecagonal is theorem-93, centered
  pentadecagonal is theorem-92).  Distinct from the
  other centered polygonal cases: here growth is
  quadratic with constant second difference exactly
  17, filling the missing seventeen-sided case.
  Pinned: every value at least 1 and at least
  `17n+1`, strict steps everywhere, monotonicity,
  exact gap `17 * (n+1)`, gaps strictly increasing
  by exactly 17, every value `= 17k+1` for some k
  (hence never a multiple of 17 and never `17k+2`),
  1 hit exactly at index 0, 18 hit exactly at index
  1, the whole band 19..51 skipped (35 is `17*2+1`
  yet still never hit), not additive, no constant
  step, unbounded values and gaps.
  Boundary: the `17k+1` invariant is necessary but
  not sufficient -- 35 passes it and is still skipped
  because the gap jumps straight from 18 to 52.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem95

/-- Centered heptadecagonal numbers from scratch: seed 1,
    then each layer adds seventeen times the layer index. -/
def chep : Nat -> Nat
  | 0 => 1
  | n + 1 => chep n + 17 * (n + 1)

theorem chep_zero : chep 0 = 1 := rfl
theorem chep_one : chep 1 = 18 := rfl
theorem chep_two : chep 2 = 52 := rfl
theorem chep_three : chep 3 = 103 := rfl
theorem chep_four : chep 4 = 171 := rfl
theorem chep_five : chep 5 = 256 := rfl

theorem chep_succ (n : Nat) :
    chep (n + 1) = chep n + 17 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `17 * (n+1)`. -/
theorem chep_gap (n : Nat) :
    chep (n + 1) - chep n = 17 * (n + 1) := by
  rw [chep_succ]; omega

/-- Every step adds at least 17. -/
theorem chep_add_seventeen_le_succ (n : Nat) :
    chep n + 17 <= chep (n + 1) := by
  rw [chep_succ]; omega

/-- Every step is strict. -/
theorem chep_strict_step (n : Nat) :
    chep n < chep (n + 1) := by
  have h := chep_add_seventeen_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem chep_mono_step (n : Nat) :
    chep n <= chep (n + 1) := by
  have h := chep_strict_step n; omega

/-- Gaps strictly increase, by exactly 17 each layer:
    constant second difference 17. -/
theorem chep_gap_succ (n : Nat) :
    chep (n + 2) - chep (n + 1) =
      (chep (n + 1) - chep n) + 17 := by
  have h1 : chep (n + 1) = chep n + 17 * (n + 1) := chep_succ n
  have h2 : chep (n + 2) = chep (n + 1) + 17 * (n + 2) :=
    chep_succ (n + 1)
  omega

/-- Linear lower bound: at least `17n+1`, tight at the
    first two indices. -/
theorem seventeen_mul_add_one_le_chep (n : Nat) :
    17 * n + 1 <= chep n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [chep_succ]
    show 17 * (n + 1) + 1 <= chep n + 17 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_chep (n : Nat) :
    1 <= chep n := by
  have h := seventeen_mul_add_one_le_chep n; omega

/-- Monotonicity: later layers never shrink. -/
theorem chep_mono {m n : Nat} (h : m <= n) :
    chep m <= chep n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := chep_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `17k+1` invariant: every value is seventeen times
    something plus one. -/
theorem chep_eq_eighteen_mul_add_one (n : Nat) :
    ∃ k, chep n = 17 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [chep_succ, hk]; omega⟩

/-- No value is a multiple of 17, and none is `17k+2`:
    the invariant excludes both residue classes. -/
theorem chep_not_multiple_or_two (n : Nat) :
    (∀ k, chep n ≠ 17 * k) ∧ (∀ k, chep n ≠ 17 * k + 2) := by
  obtain ⟨k, hk⟩ := chep_eq_eighteen_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem chep_eq_one_iff {n : Nat} :
    chep n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := seventeen_mul_add_one_le_chep n
      omega
  · rintro rfl; rfl

/-- 18 is hit exactly at index 1. -/
theorem chep_eq_eighteen_iff {n : Nat} :
    chep n = 18 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, chep_zero] at h; omega
      · omega
    · have hge : chep 2 <= chep n := chep_mono (by omega)
      rw [chep_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 19..51 is skipped entirely: every value is
    at most 18 or at least 52. -/
theorem chep_le_eighteen_or_fiftytwo_le (n : Nat) :
    chep n <= 18 ∨ 52 <= chep n := by
  by_cases hn : n <= 1
  · left
    have hle : chep n <= chep 1 := chep_mono hn
    rw [chep_one] at hle
    exact hle
  · right
    have hge : chep 2 <= chep n := chep_mono (by omega)
    rw [chep_two] at hge
    exact hge

/-- Boundary witness: 35 satisfies the `17k+1` invariant
    (`35 = 17*2+1`) yet is never hit, so the invariant
    is necessary but not sufficient. -/
theorem chep_ne_thirtyfive (n : Nat) : chep n ≠ 35 := by
  rcases chep_le_eighteen_or_fiftytwo_le n with h | h <;> omega

/-- Not additive: `chep 2 ≠ chep 1 + chep 1` (52 against 36),
    and no constant step: the first two gaps differ. -/
theorem chep_not_additive_no_constant_step :
    chep 2 ≠ chep 1 + chep 1 ∧
    chep 1 - chep 0 ≠ chep 2 - chep 1 := by
  decide

/-- Unbounded values: past any bound some layer exceeds
    it, already at index equal to the bound. -/
theorem chep_unbounded (bound : Nat) :
    ∃ n, bound < chep n := by
  exact ⟨bound, by
    have h := seventeen_mul_add_one_le_chep bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds more
    than that bound. -/
theorem chep_gap_unbounded (bound : Nat) :
    ∃ n, bound < chep (n + 1) - chep n := by
  exact ⟨bound, by rw [chep_gap]; omega⟩

/-- Boundary: 1 and 18 are hit exactly at indices 0
    and 1, the band 19..51 is skipped, and 35 passes
    the `17k+1` invariant yet is never hit. -/
theorem boundary :
    chep 0 = 1 ∧ chep 1 = 18 ∧ chep 2 = 52 ∧
      (∀ n : Nat, chep n = 1 ↔ n = 0) ∧
      (∀ n : Nat, chep n = 18 ↔ n = 1) ∧
      (∀ n : Nat, chep n <= 18 ∨ 52 <= chep n) ∧
      (∀ n : Nat, chep n ≠ 35) ∧
      (∀ n : Nat, ∃ k, chep n = 17 * k + 1) := by
  refine ⟨chep_zero, chep_one, chep_two,
    fun n => chep_eq_one_iff,
    fun n => chep_eq_eighteen_iff,
    chep_le_eighteen_or_fiftytwo_le,
    chep_ne_thirtyfive,
    chep_eq_eighteen_mul_add_one⟩

end Theorem95
