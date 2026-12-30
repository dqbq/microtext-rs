/- theorem-99: Nat centered nonadecagonal boundary.
  Centered nonadecagonal numbers from scratch by their
  gap recurrence `cndc 0 = 1`,
  `cndc (n+1) = cndc n + 19 * (n+1)`
  (1, 20, 58, 115, 191, 286, ...): a centre dot ringed
  by nonadecagonal (19-sided) layers, each new layer
  adding a multiple of nineteen.  Centered
  nonadecagonal absence verified by grep over the whole
  tree (0 hits for nonadecagonal, enneadecagonal,
  Theorem99 and theorem-99 at head fb740f3; centered
  octadecagonal is theorem-97, heptagonal pyramidal
  is theorem-98).
  Distinct from the other centered polygonal cases:
  here growth is quadratic with constant second
  difference exactly 19, filling the missing
  nineteen-sided case.
  Pinned: every value at least 1 and at least
  `19n+1`, strict steps everywhere, monotonicity,
  exact gap `19 * (n+1)`, gaps strictly increasing
  by exactly 19, every value `= 19k+1` for some k
  (hence never a multiple of 19 and never `19k+2`),
  1 hit exactly at index 0, 20 hit exactly at index
  1, the whole band 21..57 skipped (39 is `19*2+1`
  yet still never hit), not additive, no constant
  step, unbounded values and gaps.
  Boundary: the `19k+1` invariant is necessary but
  not sufficient -- 39 passes it and is still skipped
  because the gap jumps straight from 20 to 58.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem99

/-- Centered nonadecagonal numbers from scratch: seed 1,
    then each layer adds nineteen times the layer index. -/
def cndc : Nat -> Nat
  | 0 => 1
  | n + 1 => cndc n + 19 * (n + 1)

theorem cndc_zero : cndc 0 = 1 := rfl
theorem cndc_one : cndc 1 = 20 := rfl
theorem cndc_two : cndc 2 = 58 := rfl
theorem cndc_three : cndc 3 = 115 := rfl
theorem cndc_four : cndc 4 = 191 := rfl
theorem cndc_five : cndc 5 = 286 := rfl

theorem cndc_succ (n : Nat) :
    cndc (n + 1) = cndc n + 19 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `19 * (n+1)`. -/
theorem cndc_gap (n : Nat) :
    cndc (n + 1) - cndc n = 19 * (n + 1) := by
  rw [cndc_succ]; omega

/-- Every step adds at least 19. -/
theorem cndc_add_nineteen_le_succ (n : Nat) :
    cndc n + 19 <= cndc (n + 1) := by
  rw [cndc_succ]; omega

/-- Every step is strict. -/
theorem cndc_strict_step (n : Nat) :
    cndc n < cndc (n + 1) := by
  have h := cndc_add_nineteen_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cndc_mono_step (n : Nat) :
    cndc n <= cndc (n + 1) := by
  have h := cndc_strict_step n; omega

/-- Gaps strictly increase, by exactly 19 each layer:
    constant second difference 19. -/
theorem cndc_gap_succ (n : Nat) :
    cndc (n + 2) - cndc (n + 1) =
      (cndc (n + 1) - cndc n) + 19 := by
  have h1 : cndc (n + 1) = cndc n + 19 * (n + 1) := cndc_succ n
  have h2 : cndc (n + 2) = cndc (n + 1) + 19 * (n + 2) :=
    cndc_succ (n + 1)
  omega

/-- Linear lower bound: at least `19n+1`, tight at the
    first two indices. -/
theorem nineteen_mul_add_one_le_cndc (n : Nat) :
    19 * n + 1 <= cndc n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cndc_succ]
    show 19 * (n + 1) + 1 <= cndc n + 19 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cndc (n : Nat) :
    1 <= cndc n := by
  have h := nineteen_mul_add_one_le_cndc n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cndc_mono {m n : Nat} (h : m <= n) :
    cndc m <= cndc n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cndc_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `19k+1` invariant: every value is nineteen times
    something plus one. -/
theorem cndc_eq_nineteen_mul_add_one (n : Nat) :
    ∃ k, cndc n = 19 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cndc_succ, hk]; omega⟩

/-- No value is a multiple of 19, and none is `19k+2`:
    the invariant excludes both residue classes. -/
theorem cndc_not_multiple_or_two (n : Nat) :
    (∀ k, cndc n ≠ 19 * k) ∧ (∀ k, cndc n ≠ 19 * k + 2) := by
  obtain ⟨k, hk⟩ := cndc_eq_nineteen_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cndc_eq_one_iff {n : Nat} :
    cndc n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := nineteen_mul_add_one_le_cndc n
      omega
  · rintro rfl; rfl

/-- 20 is hit exactly at index 1. -/
theorem cndc_eq_twenty_iff {n : Nat} :
    cndc n = 20 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cndc_zero] at h; omega
      · omega
    · have hge : cndc 2 <= cndc n := cndc_mono (by omega)
      rw [cndc_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 21..57 is skipped entirely: every value is
    at most 20 or at least 58. -/
theorem cndc_le_twenty_or_fiftyeight_le (n : Nat) :
    cndc n <= 20 ∨ 58 <= cndc n := by
  by_cases hn : n <= 1
  · left
    have hle : cndc n <= cndc 1 := cndc_mono hn
    rw [cndc_one] at hle
    exact hle
  · right
    have hge : cndc 2 <= cndc n := cndc_mono (by omega)
    rw [cndc_two] at hge
    exact hge

/-- Boundary witness: 39 satisfies the `19k+1` invariant
    (`39 = 19*2+1`) yet is never hit, so the invariant
    is necessary but not sufficient. -/
theorem cndc_ne_thirtynine (n : Nat) : cndc n ≠ 39 := by
  rcases cndc_le_twenty_or_fiftyeight_le n with h | h <;> omega

/-- Not additive: `cndc 2 ≠ cndc 1 + cndc 1` (58 against 40),
    and no constant step: the first two gaps differ. -/
theorem cndc_not_additive_no_constant_step :
    cndc 2 ≠ cndc 1 + cndc 1 ∧
    cndc 1 - cndc 0 ≠ cndc 2 - cndc 1 := by
  decide

/-- Unbounded values: past any bound some layer exceeds
    it, already at index equal to the bound. -/
theorem cndc_unbounded (bound : Nat) :
    ∃ n, bound < cndc n := by
  exact ⟨bound, by
    have h := nineteen_mul_add_one_le_cndc bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds more
    than that bound. -/
theorem cndc_gap_unbounded (bound : Nat) :
    ∃ n, bound < cndc (n + 1) - cndc n := by
  exact ⟨bound, by rw [cndc_gap]; omega⟩

/-- Boundary: 1 and 20 are hit exactly at indices 0
    and 1, the band 21..57 is skipped, and 39 passes
    the `19k+1` invariant yet is never hit. -/
theorem boundary :
    cndc 0 = 1 ∧ cndc 1 = 20 ∧ cndc 2 = 58 ∧
      (∀ n : Nat, cndc n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cndc n = 20 ↔ n = 1) ∧
      (∀ n : Nat, cndc n <= 20 ∨ 58 <= cndc n) ∧
      (∀ n : Nat, cndc n ≠ 39) ∧
      (∀ n : Nat, ∃ k, cndc n = 19 * k + 1) := by
  refine ⟨cndc_zero, cndc_one, cndc_two,
    fun n => cndc_eq_one_iff,
    fun n => cndc_eq_twenty_iff,
    cndc_le_twenty_or_fiftyeight_le,
    cndc_ne_thirtynine,
    cndc_eq_nineteen_mul_add_one⟩

end Theorem99
