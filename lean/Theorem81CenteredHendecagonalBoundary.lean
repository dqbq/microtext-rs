/- theorem-81: Nat centered hendecagonal boundary.
  Centered hendecagonal numbers from scratch by their
  gap recurrence `ch 0 = 1`, `ch (n+1) = ch n + 11 * (n+1)`
  (1, 12, 34, 67, 111, 166, ...): a centre dot ringed by
  hendecagonal (11-sided) layers, each new layer adding
  a multiple of eleven.  Hendecagonal absence verified
  by grep over lean/ and .github/ at 75f9803.  Distinct
  from theorem-73 centered triangular (gap multiple of
  three), theorem-71 centered square (gap multiple of
  four), theorem-75 centered pentagonal (gap multiple
  of five), theorem-60 centered hexagonal (gap multiple
  of six), theorem-77 centered heptagonal (gap multiple
  of seven), theorem-79 centered nonagonal (gap multiple
  of nine) and theorem-80 common multiple (a relation,
  not a sequence): here growth is quadratic with constant
  second difference exactly 11.  Pinned: every value at
  least 1 and at least `11n+1`, strict steps everywhere,
  monotonicity, exact gap `11 * (n+1)`, gaps strictly
  increasing by exactly 11, every value `= 11k+1` for
  some k (hence never a multiple of 11 and never
  `11k+2`), 1 hit exactly at index 0, 12 hit exactly at
  index 1, the whole band 13..33 skipped (23 is
  `11*2+1` yet still never hit), not additive, no
  constant step, unbounded values and gaps.  Boundary:
  the `11k+1` invariant is necessary but not sufficient
  -- 23 passes it and is still skipped because the gap
  jumps straight from 12 to 34.  Classical prior art.
  Condition 8: no novelty claim.  Core Lean only,
  no sorry. -/

namespace Theorem81

/-- Centered hendecagonal numbers from scratch: seed 1,
    then each layer adds eleven times the layer index. -/
def ch : Nat -> Nat
  | 0 => 1
  | n + 1 => ch n + 11 * (n + 1)

theorem ch_zero : ch 0 = 1 := rfl
theorem ch_one : ch 1 = 12 := rfl
theorem ch_two : ch 2 = 34 := rfl
theorem ch_three : ch 3 = 67 := rfl
theorem ch_four : ch 4 = 111 := rfl
theorem ch_five : ch 5 = 166 := rfl

theorem ch_succ (n : Nat) :
    ch (n + 1) = ch n + 11 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `11 * (n+1)`. -/
theorem ch_gap (n : Nat) :
    ch (n + 1) - ch n = 11 * (n + 1) := by
  rw [ch_succ]; omega

/-- Every step adds at least 11. -/
theorem ch_add_eleven_le_succ (n : Nat) :
    ch n + 11 <= ch (n + 1) := by
  rw [ch_succ]; omega

/-- Every step is strict. -/
theorem ch_strict_step (n : Nat) :
    ch n < ch (n + 1) := by
  have h := ch_add_eleven_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem ch_mono_step (n : Nat) :
    ch n <= ch (n + 1) := by
  have h := ch_strict_step n; omega

/-- Gaps strictly increase, by exactly 11 each layer:
    constant second difference 11. -/
theorem ch_gap_succ (n : Nat) :
    ch (n + 2) - ch (n + 1) =
      (ch (n + 1) - ch n) + 11 := by
  have h1 : ch (n + 1) = ch n + 11 * (n + 1) := ch_succ n
  have h2 : ch (n + 2) = ch (n + 1) + 11 * (n + 2) :=
    ch_succ (n + 1)
  omega

/-- Linear lower bound: at least `11n+1`, tight at the
    first two indices. -/
theorem eleven_mul_add_one_le_ch (n : Nat) :
    11 * n + 1 <= ch n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [ch_succ]
    show 11 * (n + 1) + 1 <= ch n + 11 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_ch (n : Nat) :
    1 <= ch n := by
  have h := eleven_mul_add_one_le_ch n; omega

/-- Monotonicity: later layers never shrink. -/
theorem ch_mono {m n : Nat} (h : m <= n) :
    ch m <= ch n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := ch_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `11k+1` invariant: every value is eleven times
    something plus one. -/
theorem ch_eq_eleven_mul_add_one (n : Nat) :
    ∃ k, ch n = 11 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [ch_succ, hk]; omega⟩

/-- No value is a multiple of 11, and none is `11k+2`:
    the invariant excludes both residue classes. -/
theorem ch_not_multiple_or_two (n : Nat) :
    (∀ k, ch n ≠ 11 * k) ∧ (∀ k, ch n ≠ 11 * k + 2) := by
  obtain ⟨k, hk⟩ := ch_eq_eleven_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem ch_eq_one_iff {n : Nat} :
    ch n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := eleven_mul_add_one_le_ch n
      omega
  · rintro rfl; rfl

/-- 12 is hit exactly at index 1. -/
theorem ch_eq_twelve_iff {n : Nat} :
    ch n = 12 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, ch_zero] at h; omega
      · omega
    · have hge : ch 2 <= ch n := ch_mono (by omega)
      rw [ch_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 13..33 is skipped entirely: every value is
    at most 12 or at least 34. -/
theorem ch_le_twelve_or_thirtyfour_le (n : Nat) :
    ch n <= 12 ∨ 34 <= ch n := by
  by_cases hn : n <= 1
  · left
    have hle : ch n <= ch 1 := ch_mono hn
    rw [ch_one] at hle
    exact hle
  · right
    have hge : ch 2 <= ch n := ch_mono (by omega)
    rw [ch_two] at hge
    exact hge

/-- Boundary witness: 23 satisfies the `11k+1` invariant
    (`23 = 11*2+1`) yet is never hit, so the invariant
    is necessary but not sufficient. -/
theorem ch_ne_twentythree (n : Nat) : ch n ≠ 23 := by
  rcases ch_le_twelve_or_thirtyfour_le n with h | h <;> omega

/-- Not additive: `ch 2 ≠ ch 1 + ch 1` (34 against 24),
    and no constant step: the first two gaps differ. -/
theorem ch_not_additive_no_constant_step :
    ch 2 ≠ ch 1 + ch 1 ∧
    ch 1 - ch 0 ≠ ch 2 - ch 1 := by
  decide

/-- Unbounded values: past any bound some layer exceeds
    it, already at index equal to the bound. -/
theorem ch_unbounded (bound : Nat) :
    ∃ n, bound < ch n := by
  exact ⟨bound, by
    have h := eleven_mul_add_one_le_ch bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds more
    than that bound. -/
theorem ch_gap_unbounded (bound : Nat) :
    ∃ n, bound < ch (n + 1) - ch n := by
  exact ⟨bound, by rw [ch_gap]; omega⟩

end Theorem81
