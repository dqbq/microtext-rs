/- theorem-93: Nat centered hexadecagonal boundary.
  Centered hexadecagonal numbers from scratch by their
  gap recurrence `chd 0 = 1`,
  `chd (n+1) = chd n + 16 * (n+1)`
  (1, 17, 49, 97, 161, 241, ...): a centre dot ringed
  by hexadecagonal (16-sided) layers, each new layer
  adding a multiple of sixteen.  Centered
  hexadecagonal absence verified by grep over lean/
  filenames (no hexadecagonal file; centered
  pentadecagonal is theorem-92, centered
  tetradecagonal is theorem-89).  Distinct from the
  other centered polygonal cases: here growth is
  quadratic with constant second difference exactly
  16, filling the missing sixteen-sided case.
  Pinned: every value at least 1 and at least
  `16n+1`, strict steps everywhere, monotonicity,
  exact gap `16 * (n+1)`, gaps strictly increasing
  by exactly 16, every value `= 16k+1` for some k
  (hence never a multiple of 16 and never `16k+2`),
  1 hit exactly at index 0, 17 hit exactly at index
  1, the whole band 18..48 skipped (33 is `16*2+1`
  yet still never hit), not additive, no constant
  step, unbounded values and gaps.
  Boundary: the `16k+1` invariant is necessary but
  not sufficient -- 33 passes it and is still skipped
  because the gap jumps straight from 17 to 49.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem93

/-- Centered hexadecagonal numbers from scratch: seed 1,
    then each layer adds sixteen times the layer index. -/
def chd : Nat -> Nat
  | 0 => 1
  | n + 1 => chd n + 16 * (n + 1)

theorem chd_zero : chd 0 = 1 := rfl
theorem chd_one : chd 1 = 17 := rfl
theorem chd_two : chd 2 = 49 := rfl
theorem chd_three : chd 3 = 97 := rfl
theorem chd_four : chd 4 = 161 := rfl
theorem chd_five : chd 5 = 241 := rfl

theorem chd_succ (n : Nat) :
    chd (n + 1) = chd n + 16 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `16 * (n+1)`. -/
theorem chd_gap (n : Nat) :
    chd (n + 1) - chd n = 16 * (n + 1) := by
  rw [chd_succ]; omega

/-- Every step adds at least 16. -/
theorem chd_add_sixteen_le_succ (n : Nat) :
    chd n + 16 <= chd (n + 1) := by
  rw [chd_succ]; omega

/-- Every step is strict. -/
theorem chd_strict_step (n : Nat) :
    chd n < chd (n + 1) := by
  have h := chd_add_sixteen_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem chd_mono_step (n : Nat) :
    chd n <= chd (n + 1) := by
  have h := chd_strict_step n; omega

/-- Gaps strictly increase, by exactly 16 each layer:
    constant second difference 16. -/
theorem chd_gap_succ (n : Nat) :
    chd (n + 2) - chd (n + 1) =
      (chd (n + 1) - chd n) + 16 := by
  have h1 : chd (n + 1) = chd n + 16 * (n + 1) := chd_succ n
  have h2 : chd (n + 2) = chd (n + 1) + 16 * (n + 2) :=
    chd_succ (n + 1)
  omega

/-- Linear lower bound: at least `16n+1`, tight at the
    first two indices. -/
theorem sixteen_mul_add_one_le_chd (n : Nat) :
    16 * n + 1 <= chd n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [chd_succ]
    show 16 * (n + 1) + 1 <= chd n + 16 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_chd (n : Nat) :
    1 <= chd n := by
  have h := sixteen_mul_add_one_le_chd n; omega

/-- Monotonicity: later layers never shrink. -/
theorem chd_mono {m n : Nat} (h : m <= n) :
    chd m <= chd n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := chd_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `16k+1` invariant: every value is sixteen times
    something plus one. -/
theorem chd_eq_sixteen_mul_add_one (n : Nat) :
    ∃ k, chd n = 16 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [chd_succ, hk]; omega⟩

/-- No value is a multiple of 16, and none is `16k+2`:
    the invariant excludes both residue classes. -/
theorem chd_not_multiple_or_two (n : Nat) :
    (∀ k, chd n ≠ 16 * k) ∧ (∀ k, chd n ≠ 16 * k + 2) := by
  obtain ⟨k, hk⟩ := chd_eq_sixteen_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem chd_eq_one_iff {n : Nat} :
    chd n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := sixteen_mul_add_one_le_chd n
      omega
  · rintro rfl; rfl

/-- 17 is hit exactly at index 1. -/
theorem chd_eq_seventeen_iff {n : Nat} :
    chd n = 17 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, chd_zero] at h; omega
      · omega
    · have hge : chd 2 <= chd n := chd_mono (by omega)
      rw [chd_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 18..48 is skipped entirely: every value is
    at most 17 or at least 49. -/
theorem chd_le_seventeen_or_fortynine_le (n : Nat) :
    chd n <= 17 ∨ 49 <= chd n := by
  by_cases hn : n <= 1
  · left
    have hle : chd n <= chd 1 := chd_mono hn
    rw [chd_one] at hle
    exact hle
  · right
    have hge : chd 2 <= chd n := chd_mono (by omega)
    rw [chd_two] at hge
    exact hge

/-- Boundary witness: 33 satisfies the `16k+1` invariant
    (`33 = 16*2+1`) yet is never hit, so the invariant
    is necessary but not sufficient. -/
theorem chd_ne_thirtythree (n : Nat) : chd n ≠ 33 := by
  rcases chd_le_seventeen_or_fortynine_le n with h | h <;> omega

/-- Not additive: `chd 2 ≠ chd 1 + chd 1` (49 against 34),
    and no constant step: the first two gaps differ. -/
theorem chd_not_additive_no_constant_step :
    chd 2 ≠ chd 1 + chd 1 ∧
    chd 1 - chd 0 ≠ chd 2 - chd 1 := by
  decide

/-- Unbounded values: past any bound some layer exceeds
    it, already at index equal to the bound. -/
theorem chd_unbounded (bound : Nat) :
    ∃ n, bound < chd n := by
  exact ⟨bound, by
    have h := sixteen_mul_add_one_le_chd bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds more
    than that bound. -/
theorem chd_gap_unbounded (bound : Nat) :
    ∃ n, bound < chd (n + 1) - chd n := by
  exact ⟨bound, by rw [chd_gap]; omega⟩

/-- Boundary: 1 and 17 are hit exactly at indices 0
    and 1, the band 18..48 is skipped, and 33 passes
    the `16k+1` invariant yet is never hit. -/
theorem boundary :
    chd 0 = 1 ∧ chd 1 = 17 ∧ chd 2 = 49 ∧
      (∀ n : Nat, chd n = 1 ↔ n = 0) ∧
      (∀ n : Nat, chd n = 17 ↔ n = 1) ∧
      (∀ n : Nat, chd n <= 17 ∨ 49 <= chd n) ∧
      (∀ n : Nat, chd n ≠ 33) ∧
      (∀ n : Nat, ∃ k, chd n = 16 * k + 1) := by
  refine ⟨chd_zero, chd_one, chd_two,
    fun n => chd_eq_one_iff,
    fun n => chd_eq_seventeen_iff,
    chd_le_seventeen_or_fortynine_le,
    chd_ne_thirtythree,
    chd_eq_sixteen_mul_add_one⟩

end Theorem93
