/- theorem-87: Nat centered dodecagonal boundary.
  Centered dodecagonal numbers from scratch by their
  gap recurrence `cdd 0 = 1`, `cdd (n+1) = cdd n + 12 * (n+1)`
  (1, 13, 37, 73, 121, 181, ...): a centre dot ringed by
  dodecagonal (12-sided) layers, each new layer adding
  a multiple of twelve.  Centered dodecagonal absence
  verified against lean/Theorem*.lean list at ce9820e
  (centered hendecagonal Theorem81, decagonal 85,
  octagonal 83, nonagonal 79, heptagonal 77 present;
  no dodecagonal file).  Distinct from theorem-86 cake
  numbers, theorem-85 centered decagonal (gap multiple
  of ten) and theorem-81 centered hendecagonal (gap
  multiple of eleven): here growth is quadratic with
  constant second difference exactly 12, filling the
  missing twelve-sided case.  Pinned: every value at
  least 1 and at least `12n+1`, strict steps everywhere,
  monotonicity, exact gap `12 * (n+1)`, gaps strictly
  increasing by exactly 12, every value `= 12k+1` for
  some k (hence never a multiple of 12 and never
  `12k+2`), 1 hit exactly at index 0, 13 hit exactly at
  index 1, the whole band 14..36 skipped (25 is
  `12*2+1` yet still never hit), not additive, no
  constant step, unbounded values and gaps.  Boundary:
  the `12k+1` invariant is necessary but not sufficient
  -- 25 passes it and is still skipped because the gap
  jumps straight from 13 to 37.  Classical prior art.
  Condition 8: no novelty claim.  Core Lean only,
  no sorry. -/

namespace Theorem87

/-- Centered dodecagonal numbers from scratch: seed 1,
    then each layer adds twelve times the layer index. -/
def cdd : Nat -> Nat
  | 0 => 1
  | n + 1 => cdd n + 12 * (n + 1)

theorem cdd_zero : cdd 0 = 1 := rfl
theorem cdd_one : cdd 1 = 13 := rfl
theorem cdd_two : cdd 2 = 37 := rfl
theorem cdd_three : cdd 3 = 73 := rfl
theorem cdd_four : cdd 4 = 121 := rfl
theorem cdd_five : cdd 5 = 181 := rfl

theorem cdd_succ (n : Nat) :
    cdd (n + 1) = cdd n + 12 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `12 * (n+1)`. -/
theorem cdd_gap (n : Nat) :
    cdd (n + 1) - cdd n = 12 * (n + 1) := by
  rw [cdd_succ]; omega

/-- Every step adds at least 12. -/
theorem cdd_add_twelve_le_succ (n : Nat) :
    cdd n + 12 <= cdd (n + 1) := by
  rw [cdd_succ]; omega

/-- Every step is strict. -/
theorem cdd_strict_step (n : Nat) :
    cdd n < cdd (n + 1) := by
  have h := cdd_add_twelve_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cdd_mono_step (n : Nat) :
    cdd n <= cdd (n + 1) := by
  have h := cdd_strict_step n; omega

/-- Gaps strictly increase, by exactly 12 each layer:
    constant second difference 12. -/
theorem cdd_gap_succ (n : Nat) :
    cdd (n + 2) - cdd (n + 1) =
      (cdd (n + 1) - cdd n) + 12 := by
  have h1 : cdd (n + 1) = cdd n + 12 * (n + 1) := cdd_succ n
  have h2 : cdd (n + 2) = cdd (n + 1) + 12 * (n + 2) :=
    cdd_succ (n + 1)
  omega

/-- Linear lower bound: at least `12n+1`, tight at the
    first two indices. -/
theorem twelve_mul_add_one_le_cdd (n : Nat) :
    12 * n + 1 <= cdd n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cdd_succ]
    show 12 * (n + 1) + 1 <= cdd n + 12 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cdd (n : Nat) :
    1 <= cdd n := by
  have h := twelve_mul_add_one_le_cdd n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cdd_mono {m n : Nat} (h : m <= n) :
    cdd m <= cdd n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cdd_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `12k+1` invariant: every value is twelve times
    something plus one. -/
theorem cdd_eq_twelve_mul_add_one (n : Nat) :
    ∃ k, cdd n = 12 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cdd_succ, hk]; omega⟩

/-- No value is a multiple of 12, and none is `12k+2`:
    the invariant excludes both residue classes. -/
theorem cdd_not_multiple_or_two (n : Nat) :
    (∀ k, cdd n ≠ 12 * k) ∧ (∀ k, cdd n ≠ 12 * k + 2) := by
  obtain ⟨k, hk⟩ := cdd_eq_twelve_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cdd_eq_one_iff {n : Nat} :
    cdd n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := twelve_mul_add_one_le_cdd n
      omega
  · rintro rfl; rfl

/-- 13 is hit exactly at index 1. -/
theorem cdd_eq_thirteen_iff {n : Nat} :
    cdd n = 13 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cdd_zero] at h; omega
      · omega
    · have hge : cdd 2 <= cdd n := cdd_mono (by omega)
      rw [cdd_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 14..36 is skipped entirely: every value is
    at most 13 or at least 37. -/
theorem cdd_le_thirteen_or_thirtyseven_le (n : Nat) :
    cdd n <= 13 ∨ 37 <= cdd n := by
  by_cases hn : n <= 1
  · left
    have hle : cdd n <= cdd 1 := cdd_mono hn
    rw [cdd_one] at hle
    exact hle
  · right
    have hge : cdd 2 <= cdd n := cdd_mono (by omega)
    rw [cdd_two] at hge
    exact hge

/-- Boundary witness: 25 satisfies the `12k+1` invariant
    (`25 = 12*2+1`) yet is never hit, so the invariant
    is necessary but not sufficient. -/
theorem cdd_ne_twentyfive (n : Nat) : cdd n ≠ 25 := by
  rcases cdd_le_thirteen_or_thirtyseven_le n with h | h <;> omega

/-- Not additive: `cdd 2 ≠ cdd 1 + cdd 1` (37 against 26),
    and no constant step: the first two gaps differ. -/
theorem cdd_not_additive_no_constant_step :
    cdd 2 ≠ cdd 1 + cdd 1 ∧
    cdd 1 - cdd 0 ≠ cdd 2 - cdd 1 := by
  decide

/-- Unbounded values: past any bound some layer exceeds
    it, already at index equal to the bound. -/
theorem cdd_unbounded (bound : Nat) :
    ∃ n, bound < cdd n := by
  exact ⟨bound, by
    have h := twelve_mul_add_one_le_cdd bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds more
    than that bound. -/
theorem cdd_gap_unbounded (bound : Nat) :
    ∃ n, bound < cdd (n + 1) - cdd n := by
  exact ⟨bound, by rw [cdd_gap]; omega⟩

/-- Boundary: 1 and 13 are hit exactly at indices 0
    and 1, the band 14..36 is skipped, and 25 passes
    the `12k+1` invariant yet is never hit. -/
theorem boundary :
    cdd 0 = 1 ∧ cdd 1 = 13 ∧ cdd 2 = 37 ∧
      (∀ n : Nat, cdd n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cdd n = 13 ↔ n = 1) ∧
      (∀ n : Nat, cdd n <= 13 ∨ 37 <= cdd n) ∧
      (∀ n : Nat, cdd n ≠ 25) ∧
      (∀ n : Nat, ∃ k, cdd n = 12 * k + 1) := by
  refine ⟨cdd_zero, cdd_one, cdd_two,
    fun n => cdd_eq_one_iff,
    fun n => cdd_eq_thirteen_iff,
    cdd_le_thirteen_or_thirtyseven_le,
    cdd_ne_twentyfive,
    cdd_eq_twelve_mul_add_one⟩

end Theorem87
