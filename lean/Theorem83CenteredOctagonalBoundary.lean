/- theorem-83: Nat centered octagonal boundary.
  Centered octagonal numbers from scratch by their
  gap recurrence `co 0 = 1`, `co (n+1) = co n + 8 * (n+1)`
  (1, 9, 25, 49, 81, 121, ...): a centre dot ringed by
  octagonal (8-sided) layers, each new layer adding
  a multiple of eight.  Centered octagonal absence
  verified by grep over lean/ filenames at 412836f.
  Distinct from theorem-73 centered triangular (gap
  multiple of three), theorem-71 centered square (gap
  multiple of four), theorem-75 centered pentagonal
  (gap multiple of five), theorem-60 centered hexagonal
  (gap multiple of six), theorem-77 centered heptagonal
  (gap multiple of seven), theorem-79 centered nonagonal
  (gap multiple of nine), theorem-81 centered
  hendecagonal (gap multiple of eleven) and theorem-82
  abundant/deficient (a divisor-sum comparison, not a
  sequence): here growth is quadratic with constant
  second difference exactly 8.  Pinned: every value at
  least 1 and at least `8n+1`, strict steps everywhere,
  monotonicity, exact gap `8 * (n+1)`, gaps strictly
  increasing by exactly 8, every value `= 8k+1` for
  some k (hence never a multiple of 8 and never
  `8k+2`), 1 hit exactly at index 0, 9 hit exactly at
  index 1, the whole band 10..24 skipped (17 is
  `8*2+1` yet still never hit), not additive, no
  constant step, unbounded values and gaps.  Boundary:
  the `8k+1` invariant is necessary but not sufficient
  -- 17 passes it and is still skipped because the gap
  jumps straight from 9 to 25.  Classical prior art.
  Condition 8: no novelty claim.  Core Lean only,
  no sorry. -/

namespace Theorem83

/-- Centered octagonal numbers from scratch: seed 1,
    then each layer adds eight times the layer index. -/
def co : Nat -> Nat
  | 0 => 1
  | n + 1 => co n + 8 * (n + 1)

theorem co_zero : co 0 = 1 := rfl
theorem co_one : co 1 = 9 := rfl
theorem co_two : co 2 = 25 := rfl
theorem co_three : co 3 = 49 := rfl
theorem co_four : co 4 = 81 := rfl
theorem co_five : co 5 = 121 := rfl

theorem co_succ (n : Nat) :
    co (n + 1) = co n + 8 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `8 * (n+1)`. -/
theorem co_gap (n : Nat) :
    co (n + 1) - co n = 8 * (n + 1) := by
  rw [co_succ]; omega

/-- Every step adds at least 8. -/
theorem co_add_eight_le_succ (n : Nat) :
    co n + 8 <= co (n + 1) := by
  rw [co_succ]; omega

/-- Every step is strict. -/
theorem co_strict_step (n : Nat) :
    co n < co (n + 1) := by
  have h := co_add_eight_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem co_mono_step (n : Nat) :
    co n <= co (n + 1) := by
  have h := co_strict_step n; omega

/-- Gaps strictly increase, by exactly 8 each layer:
    constant second difference 8. -/
theorem co_gap_succ (n : Nat) :
    co (n + 2) - co (n + 1) =
      (co (n + 1) - co n) + 8 := by
  have h1 : co (n + 1) = co n + 8 * (n + 1) := co_succ n
  have h2 : co (n + 2) = co (n + 1) + 8 * (n + 2) :=
    co_succ (n + 1)
  omega

/-- Linear lower bound: at least `8n+1`, tight at the
    first two indices. -/
theorem eight_mul_add_one_le_co (n : Nat) :
    8 * n + 1 <= co n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [co_succ]
    show 8 * (n + 1) + 1 <= co n + 8 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_co (n : Nat) :
    1 <= co n := by
  have h := eight_mul_add_one_le_co n; omega

/-- Monotonicity: later layers never shrink. -/
theorem co_mono {m n : Nat} (h : m <= n) :
    co m <= co n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := co_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `8k+1` invariant: every value is eight times
    something plus one. -/
theorem co_eq_eight_mul_add_one (n : Nat) :
    ∃ k, co n = 8 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [co_succ, hk]; omega⟩

/-- No value is a multiple of 8, and none is `8k+2`:
    the invariant excludes both residue classes. -/
theorem co_not_multiple_or_two (n : Nat) :
    (∀ k, co n ≠ 8 * k) ∧ (∀ k, co n ≠ 8 * k + 2) := by
  obtain ⟨k, hk⟩ := co_eq_eight_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem co_eq_one_iff {n : Nat} :
    co n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := eight_mul_add_one_le_co n
      omega
  · rintro rfl; rfl

/-- 9 is hit exactly at index 1. -/
theorem co_eq_nine_iff {n : Nat} :
    co n = 9 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, co_zero] at h; omega
      · omega
    · have hge : co 2 <= co n := co_mono (by omega)
      rw [co_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 10..24 is skipped entirely: every value is
    at most 9 or at least 25. -/
theorem co_le_nine_or_twentyfive_le (n : Nat) :
    co n <= 9 ∨ 25 <= co n := by
  by_cases hn : n <= 1
  · left
    have hle : co n <= co 1 := co_mono hn
    rw [co_one] at hle
    exact hle
  · right
    have hge : co 2 <= co n := co_mono (by omega)
    rw [co_two] at hge
    exact hge

/-- Boundary witness: 17 satisfies the `8k+1` invariant
    (`17 = 8*2+1`) yet is never hit, so the invariant
    is necessary but not sufficient. -/
theorem co_ne_seventeen (n : Nat) : co n ≠ 17 := by
  rcases co_le_nine_or_twentyfive_le n with h | h <;> omega

/-- Not additive: `co 2 ≠ co 1 + co 1` (25 against 18),
    and no constant step: the first two gaps differ. -/
theorem co_not_additive_no_constant_step :
    co 2 ≠ co 1 + co 1 ∧
    co 1 - co 0 ≠ co 2 - co 1 := by
  decide

/-- Unbounded values: past any bound some layer exceeds
    it, already at index equal to the bound. -/
theorem co_unbounded (bound : Nat) :
    ∃ n, bound < co n := by
  exact ⟨bound, by
    have h := eight_mul_add_one_le_co bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds more
    than that bound. -/
theorem co_gap_unbounded (bound : Nat) :
    ∃ n, bound < co (n + 1) - co n := by
  exact ⟨bound, by rw [co_gap]; omega⟩

end Theorem83
