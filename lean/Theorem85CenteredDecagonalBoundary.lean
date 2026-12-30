/- theorem-85: Nat centered decagonal boundary.
  Centered decagonal numbers from scratch by their
  gap recurrence `cd 0 = 1`, `cd (n+1) = cd n + 10 * (n+1)`
  (1, 11, 31, 61, 101, 151, ...): a centre dot ringed by
  decagonal (10-sided) layers, each new layer adding
  a multiple of ten.  Centered decagonal absence
  verified by grep over lean/ filenames at 7ca2d49
  (the only decagonal substring match is theorem-81
  centered hendecagonal, 11-sided, gap multiple of
  eleven).  Distinct from theorem-84 Perrin (a
  three-term linear recurrence with zero seed),
  theorem-83 centered octagonal (gap multiple of
  eight), theorem-82 abundant/deficient (a divisor-sum
  comparison), theorem-81 centered hendecagonal (gap
  multiple of eleven), theorem-79 centered nonagonal
  (gap multiple of nine), theorem-77 centered
  heptagonal (gap multiple of seven), theorem-75
  centered pentagonal (gap multiple of five),
  theorem-73 centered triangular (gap multiple of
  three), theorem-71 centered square (gap multiple of
  four) and theorem-60 centered hexagonal (gap
  multiple of six): here growth is quadratic with
  constant second difference exactly 10, filling the
  missing ten-sided case.  Pinned: every value at
  least 1 and at least `10n+1`, strict steps everywhere,
  monotonicity, exact gap `10 * (n+1)`, gaps strictly
  increasing by exactly 10, every value `= 10k+1` for
  some k (hence never a multiple of 10 and never
  `10k+2`), 1 hit exactly at index 0, 11 hit exactly at
  index 1, the whole band 12..30 skipped (21 is
  `10*2+1` yet still never hit), not additive, no
  constant step, unbounded values and gaps.  Boundary:
  the `10k+1` invariant is necessary but not sufficient
  -- 21 passes it and is still skipped because the gap
  jumps straight from 11 to 31.  Classical prior art.
  Condition 8: no novelty claim.  Core Lean only,
  no sorry. -/

namespace Theorem85

/-- Centered decagonal numbers from scratch: seed 1,
    then each layer adds ten times the layer index. -/
def cd : Nat -> Nat
  | 0 => 1
  | n + 1 => cd n + 10 * (n + 1)

theorem cd_zero : cd 0 = 1 := rfl
theorem cd_one : cd 1 = 11 := rfl
theorem cd_two : cd 2 = 31 := rfl
theorem cd_three : cd 3 = 61 := rfl
theorem cd_four : cd 4 = 101 := rfl
theorem cd_five : cd 5 = 151 := rfl

theorem cd_succ (n : Nat) :
    cd (n + 1) = cd n + 10 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `10 * (n+1)`. -/
theorem cd_gap (n : Nat) :
    cd (n + 1) - cd n = 10 * (n + 1) := by
  rw [cd_succ]; omega

/-- Every step adds at least 10. -/
theorem cd_add_ten_le_succ (n : Nat) :
    cd n + 10 <= cd (n + 1) := by
  rw [cd_succ]; omega

/-- Every step is strict. -/
theorem cd_strict_step (n : Nat) :
    cd n < cd (n + 1) := by
  have h := cd_add_ten_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cd_mono_step (n : Nat) :
    cd n <= cd (n + 1) := by
  have h := cd_strict_step n; omega

/-- Gaps strictly increase, by exactly 10 each layer:
    constant second difference 10. -/
theorem cd_gap_succ (n : Nat) :
    cd (n + 2) - cd (n + 1) =
      (cd (n + 1) - cd n) + 10 := by
  have h1 : cd (n + 1) = cd n + 10 * (n + 1) := cd_succ n
  have h2 : cd (n + 2) = cd (n + 1) + 10 * (n + 2) :=
    cd_succ (n + 1)
  omega

/-- Linear lower bound: at least `10n+1`, tight at the
    first two indices. -/
theorem ten_mul_add_one_le_cd (n : Nat) :
    10 * n + 1 <= cd n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cd_succ]
    show 10 * (n + 1) + 1 <= cd n + 10 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cd (n : Nat) :
    1 <= cd n := by
  have h := ten_mul_add_one_le_cd n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cd_mono {m n : Nat} (h : m <= n) :
    cd m <= cd n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cd_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `10k+1` invariant: every value is ten times
    something plus one. -/
theorem cd_eq_ten_mul_add_one (n : Nat) :
    ∃ k, cd n = 10 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cd_succ, hk]; omega⟩

/-- No value is a multiple of 10, and none is `10k+2`:
    the invariant excludes both residue classes. -/
theorem cd_not_multiple_or_two (n : Nat) :
    (∀ k, cd n ≠ 10 * k) ∧ (∀ k, cd n ≠ 10 * k + 2) := by
  obtain ⟨k, hk⟩ := cd_eq_ten_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cd_eq_one_iff {n : Nat} :
    cd n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := ten_mul_add_one_le_cd n
      omega
  · rintro rfl; rfl

/-- 11 is hit exactly at index 1. -/
theorem cd_eq_eleven_iff {n : Nat} :
    cd n = 11 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cd_zero] at h; omega
      · omega
    · have hge : cd 2 <= cd n := cd_mono (by omega)
      rw [cd_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 12..30 is skipped entirely: every value is
    at most 11 or at least 31. -/
theorem cd_le_eleven_or_thirtyone_le (n : Nat) :
    cd n <= 11 ∨ 31 <= cd n := by
  by_cases hn : n <= 1
  · left
    have hle : cd n <= cd 1 := cd_mono hn
    rw [cd_one] at hle
    exact hle
  · right
    have hge : cd 2 <= cd n := cd_mono (by omega)
    rw [cd_two] at hge
    exact hge

/-- Boundary witness: 21 satisfies the `10k+1` invariant
    (`21 = 10*2+1`) yet is never hit, so the invariant
    is necessary but not sufficient. -/
theorem cd_ne_twentyone (n : Nat) : cd n ≠ 21 := by
  rcases cd_le_eleven_or_thirtyone_le n with h | h <;> omega

/-- Not additive: `cd 2 ≠ cd 1 + cd 1` (31 against 22),
    and no constant step: the first two gaps differ. -/
theorem cd_not_additive_no_constant_step :
    cd 2 ≠ cd 1 + cd 1 ∧
    cd 1 - cd 0 ≠ cd 2 - cd 1 := by
  decide

/-- Unbounded values: past any bound some layer exceeds
    it, already at index equal to the bound. -/
theorem cd_unbounded (bound : Nat) :
    ∃ n, bound < cd n := by
  exact ⟨bound, by
    have h := ten_mul_add_one_le_cd bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds more
    than that bound. -/
theorem cd_gap_unbounded (bound : Nat) :
    ∃ n, bound < cd (n + 1) - cd n := by
  exact ⟨bound, by rw [cd_gap]; omega⟩

/-- Boundary: 1 and 11 are hit exactly at indices 0
    and 1, the band 12..30 is skipped, and 21 passes
    the `10k+1` invariant yet is never hit. -/
theorem boundary :
    cd 0 = 1 ∧ cd 1 = 11 ∧ cd 2 = 31 ∧
      (∀ n : Nat, cd n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cd n = 11 ↔ n = 1) ∧
      (∀ n : Nat, cd n <= 11 ∨ 31 <= cd n) ∧
      (∀ n : Nat, cd n ≠ 21) ∧
      (∀ n : Nat, ∃ k, cd n = 10 * k + 1) := by
  refine ⟨cd_zero, cd_one, cd_two,
    fun n => cd_eq_one_iff,
    fun n => cd_eq_eleven_iff,
    cd_le_eleven_or_thirtyone_le,
    cd_ne_twentyone,
    cd_eq_ten_mul_add_one⟩

end Theorem85
