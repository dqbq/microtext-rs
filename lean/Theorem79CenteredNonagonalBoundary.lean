/- theorem-79: Nat centered nonagonal boundary.
  Centered nonagonal numbers from scratch by their gap
  recurrence `cno 0 = 1`, `cno (n+1) = cno n + 9 * (n+1)`
  (1, 10, 28, 55, 91, 136, ...): a centre dot ringed by
  nonagonal layers, each new layer adding a multiple of
  nine.  Distinct from theorem-73 centered triangular
  (gap multiple of three), theorem-71 centered square
  (gap multiple of four), theorem-75 centered pentagonal
  (gap multiple of five), theorem-60 centered hexagonal
  (gap multiple of six), theorem-77 centered heptagonal
  (gap multiple of seven) and theorem-78 modular
  congruence (a relation, not a sequence): here growth
  is quadratic with constant second difference exactly
  9.  Pinned: every value at least 1 and at least
  `9n+1`, strict steps everywhere, monotonicity, exact
  gap `9 * (n+1)`, gaps strictly increasing by exactly
  9, every value `= 9k+1` for some k (hence never a
  multiple of 9 and never `9k+2`), 1 hit exactly at
  index 0, 10 hit exactly at index 1, the whole band
  11..27 skipped (19 is `9*2+1` yet still never hit),
  not additive, no constant step, unbounded values and
  gaps.  Boundary: the `9k+1` invariant is necessary
  but not sufficient -- 19 passes it and is still
  skipped because the gap jumps straight from 10 to 28.
  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry. -/

namespace Theorem79

/-- Centered nonagonal numbers from scratch: seed 1, then
    each layer adds nine times the layer index. -/
def cno : Nat -> Nat
  | 0 => 1
  | n + 1 => cno n + 9 * (n + 1)

theorem cno_zero : cno 0 = 1 := rfl
theorem cno_one : cno 1 = 10 := rfl
theorem cno_two : cno 2 = 28 := rfl
theorem cno_three : cno 3 = 55 := rfl
theorem cno_four : cno 4 = 91 := rfl
theorem cno_five : cno 5 = 136 := rfl

theorem cno_succ (n : Nat) :
    cno (n + 1) = cno n + 9 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `9 * (n+1)`. -/
theorem cno_gap (n : Nat) :
    cno (n + 1) - cno n = 9 * (n + 1) := by
  rw [cno_succ]; omega

/-- Every step adds at least 9. -/
theorem cno_add_nine_le_succ (n : Nat) :
    cno n + 9 <= cno (n + 1) := by
  rw [cno_succ]; omega

/-- Every step is strict. -/
theorem cno_strict_step (n : Nat) :
    cno n < cno (n + 1) := by
  have h := cno_add_nine_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cno_mono_step (n : Nat) :
    cno n <= cno (n + 1) := by
  have h := cno_strict_step n; omega

/-- Gaps strictly increase, by exactly 9 each layer:
    constant second difference 9. -/
theorem cno_gap_succ (n : Nat) :
    cno (n + 2) - cno (n + 1) =
      (cno (n + 1) - cno n) + 9 := by
  have h1 : cno (n + 1) = cno n + 9 * (n + 1) := cno_succ n
  have h2 : cno (n + 2) = cno (n + 1) + 9 * (n + 2) :=
    cno_succ (n + 1)
  omega

/-- Linear lower bound: at least `9n+1`, tight at the
    first two indices. -/
theorem nine_mul_add_one_le_cno (n : Nat) :
    9 * n + 1 <= cno n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cno_succ]
    show 9 * (n + 1) + 1 <= cno n + 9 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cno (n : Nat) :
    1 <= cno n := by
  have h := nine_mul_add_one_le_cno n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cno_mono {m n : Nat} (h : m <= n) :
    cno m <= cno n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cno_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `9k+1` invariant: every value is nine times
    something plus one. -/
theorem cno_eq_nine_mul_add_one (n : Nat) :
    ∃ k, cno n = 9 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cno_succ, hk]; omega⟩

/-- No value is a multiple of 9, and none is `9k+2`:
    the invariant excludes both residue classes. -/
theorem cno_not_multiple_or_two (n : Nat) :
    (∀ k, cno n ≠ 9 * k) ∧ (∀ k, cno n ≠ 9 * k + 2) := by
  obtain ⟨k, hk⟩ := cno_eq_nine_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cno_eq_one_iff {n : Nat} :
    cno n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := nine_mul_add_one_le_cno n
      omega
  · rintro rfl; rfl

/-- 10 is hit exactly at index 1. -/
theorem cno_eq_ten_iff {n : Nat} :
    cno n = 10 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cno_zero] at h; omega
      · omega
    · have hge : cno 2 <= cno n := cno_mono (by omega)
      rw [cno_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 11..27 is skipped entirely: every value is
    at most 10 or at least 28. -/
theorem cno_le_ten_or_twentyeight_le (n : Nat) :
    cno n <= 10 ∨ 28 <= cno n := by
  by_cases hn : n <= 1
  · left
    have hle : cno n <= cno 1 := cno_mono hn
    rw [cno_one] at hle
    exact hle
  · right
    have hge : cno 2 <= cno n := cno_mono (by omega)
    rw [cno_two] at hge
    exact hge

/-- Boundary witness: 19 satisfies the `9k+1` invariant
    (`19 = 9*2+1`) yet is never hit, so the invariant
    is necessary but not sufficient. -/
theorem cno_ne_nineteen (n : Nat) : cno n ≠ 19 := by
  rcases cno_le_ten_or_twentyeight_le n with h | h <;> omega

/-- Not additive: `cno 2 ≠ cno 1 + cno 1` (28 against
    20), and no constant step: the first two gaps
    differ. -/
theorem cno_not_additive_no_constant_step :
    cno 2 ≠ cno 1 + cno 1 ∧
    cno 1 - cno 0 ≠ cno 2 - cno 1 := by
  decide

/-- Unbounded values: past any bound some layer exceeds
    it, already at index equal to the bound. -/
theorem cno_unbounded (bound : Nat) :
    ∃ n, bound < cno n := by
  exact ⟨bound, by
    have h := nine_mul_add_one_le_cno bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds more
    than that bound. -/
theorem cno_gap_unbounded (bound : Nat) :
    ∃ n, bound < cno (n + 1) - cno n := by
  exact ⟨bound, by rw [cno_gap]; omega⟩

end Theorem79
