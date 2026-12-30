/- theorem-97: Nat centered octadecagonal boundary.
  Centered octadecagonal numbers from scratch by their
  gap recurrence `codc 0 = 1`,
  `codc (n+1) = codc n + 18 * (n+1)`
  (1, 19, 55, 109, 181, 271, ...): a centre dot ringed
  by octadecagonal (18-sided) layers, each new layer
  adding a multiple of eighteen.  Centered
  octadecagonal absence verified by grep over the whole
  tree (0 hits for octadecagonal, Theorem97 and
  theorem-97 at head 8e127f0; centered heptadecagonal
  is theorem-95, centered hexadecagonal is theorem-93).
  Distinct from the other centered polygonal cases:
  here growth is quadratic with constant second
  difference exactly 18, filling the missing
  eighteen-sided case.
  Pinned: every value at least 1 and at least
  `18n+1`, strict steps everywhere, monotonicity,
  exact gap `18 * (n+1)`, gaps strictly increasing
  by exactly 18, every value `= 18k+1` for some k
  (hence never a multiple of 18 and never `18k+2`),
  1 hit exactly at index 0, 19 hit exactly at index
  1, the whole band 20..54 skipped (37 is `18*2+1`
  yet still never hit), not additive, no constant
  step, unbounded values and gaps.
  Boundary: the `18k+1` invariant is necessary but
  not sufficient -- 37 passes it and is still skipped
  because the gap jumps straight from 19 to 55.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem97

/-- Centered octadecagonal numbers from scratch: seed 1,
    then each layer adds eighteen times the layer index. -/
def codc : Nat -> Nat
  | 0 => 1
  | n + 1 => codc n + 18 * (n + 1)

theorem codc_zero : codc 0 = 1 := rfl
theorem codc_one : codc 1 = 19 := rfl
theorem codc_two : codc 2 = 55 := rfl
theorem codc_three : codc 3 = 109 := rfl
theorem codc_four : codc 4 = 181 := rfl
theorem codc_five : codc 5 = 271 := rfl

theorem codc_succ (n : Nat) :
    codc (n + 1) = codc n + 18 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `18 * (n+1)`. -/
theorem codc_gap (n : Nat) :
    codc (n + 1) - codc n = 18 * (n + 1) := by
  rw [codc_succ]; omega

/-- Every step adds at least 18. -/
theorem codc_add_eighteen_le_succ (n : Nat) :
    codc n + 18 <= codc (n + 1) := by
  rw [codc_succ]; omega

/-- Every step is strict. -/
theorem codc_strict_step (n : Nat) :
    codc n < codc (n + 1) := by
  have h := codc_add_eighteen_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem codc_mono_step (n : Nat) :
    codc n <= codc (n + 1) := by
  have h := codc_strict_step n; omega

/-- Gaps strictly increase, by exactly 18 each layer:
    constant second difference 18. -/
theorem codc_gap_succ (n : Nat) :
    codc (n + 2) - codc (n + 1) =
      (codc (n + 1) - codc n) + 18 := by
  have h1 : codc (n + 1) = codc n + 18 * (n + 1) := codc_succ n
  have h2 : codc (n + 2) = codc (n + 1) + 18 * (n + 2) :=
    codc_succ (n + 1)
  omega

/-- Linear lower bound: at least `18n+1`, tight at the
    first two indices. -/
theorem eighteen_mul_add_one_le_codc (n : Nat) :
    18 * n + 1 <= codc n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [codc_succ]
    show 18 * (n + 1) + 1 <= codc n + 18 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_codc (n : Nat) :
    1 <= codc n := by
  have h := eighteen_mul_add_one_le_codc n; omega

/-- Monotonicity: later layers never shrink. -/
theorem codc_mono {m n : Nat} (h : m <= n) :
    codc m <= codc n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := codc_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `18k+1` invariant: every value is eighteen times
    something plus one. -/
theorem codc_eq_eighteen_mul_add_one (n : Nat) :
    ∃ k, codc n = 18 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [codc_succ, hk]; omega⟩

/-- No value is a multiple of 18, and none is `18k+2`:
    the invariant excludes both residue classes. -/
theorem codc_not_multiple_or_two (n : Nat) :
    (∀ k, codc n ≠ 18 * k) ∧ (∀ k, codc n ≠ 18 * k + 2) := by
  obtain ⟨k, hk⟩ := codc_eq_eighteen_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem codc_eq_one_iff {n : Nat} :
    codc n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := eighteen_mul_add_one_le_codc n
      omega
  · rintro rfl; rfl

/-- 19 is hit exactly at index 1. -/
theorem codc_eq_nineteen_iff {n : Nat} :
    codc n = 19 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, codc_zero] at h; omega
      · omega
    · have hge : codc 2 <= codc n := codc_mono (by omega)
      rw [codc_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 20..54 is skipped entirely: every value is
    at most 19 or at least 55. -/
theorem codc_le_nineteen_or_fiftyfive_le (n : Nat) :
    codc n <= 19 ∨ 55 <= codc n := by
  by_cases hn : n <= 1
  · left
    have hle : codc n <= codc 1 := codc_mono hn
    rw [codc_one] at hle
    exact hle
  · right
    have hge : codc 2 <= codc n := codc_mono (by omega)
    rw [codc_two] at hge
    exact hge

/-- Boundary witness: 37 satisfies the `18k+1` invariant
    (`37 = 18*2+1`) yet is never hit, so the invariant
    is necessary but not sufficient. -/
theorem codc_ne_thirtyseven (n : Nat) : codc n ≠ 37 := by
  rcases codc_le_nineteen_or_fiftyfive_le n with h | h <;> omega

/-- Not additive: `codc 2 ≠ codc 1 + codc 1` (55 against 38),
    and no constant step: the first two gaps differ. -/
theorem codc_not_additive_no_constant_step :
    codc 2 ≠ codc 1 + codc 1 ∧
    codc 1 - codc 0 ≠ codc 2 - codc 1 := by
  decide

/-- Unbounded values: past any bound some layer exceeds
    it, already at index equal to the bound. -/
theorem codc_unbounded (bound : Nat) :
    ∃ n, bound < codc n := by
  exact ⟨bound, by
    have h := eighteen_mul_add_one_le_codc bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds more
    than that bound. -/
theorem codc_gap_unbounded (bound : Nat) :
    ∃ n, bound < codc (n + 1) - codc n := by
  exact ⟨bound, by rw [codc_gap]; omega⟩

/-- Boundary: 1 and 19 are hit exactly at indices 0
    and 1, the band 20..54 is skipped, and 37 passes
    the `18k+1` invariant yet is never hit. -/
theorem boundary :
    codc 0 = 1 ∧ codc 1 = 19 ∧ codc 2 = 55 ∧
      (∀ n : Nat, codc n = 1 ↔ n = 0) ∧
      (∀ n : Nat, codc n = 19 ↔ n = 1) ∧
      (∀ n : Nat, codc n <= 19 ∨ 55 <= codc n) ∧
      (∀ n : Nat, codc n ≠ 37) ∧
      (∀ n : Nat, ∃ k, codc n = 18 * k + 1) := by
  refine ⟨codc_zero, codc_one, codc_two,
    fun n => codc_eq_one_iff,
    fun n => codc_eq_nineteen_iff,
    codc_le_nineteen_or_fiftyfive_le,
    codc_ne_thirtyseven,
    codc_eq_eighteen_mul_add_one⟩

end Theorem97
