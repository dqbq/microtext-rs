/- theorem-101: Nat centered icosagonal boundary.
  Centered icosagonal numbers from scratch by their
  gap recurrence `cic 0 = 1`,
  `cic (n+1) = cic n + 20 * (n+1)`
  (1, 21, 61, 121, 201, 301, ...): a centre dot ringed
  by icosagonal (20-sided) layers, each new layer
  adding a multiple of twenty.  Centered icosagonal
  absence verified by grep over the whole tree
  (0 hits for icosagonal at head 70b266d, and code
  search 0 hits for icosagonal and Theorem101;
  centered nonadecagonal is theorem-99, decagonal
  pyramidal is theorem-100).
  Distinct from the other centered polygonal cases:
  here growth is quadratic with constant second
  difference exactly 20, filling the missing
  twenty-sided case.
  Pinned: every value at least 1 and at least
  `20n+1`, strict steps everywhere, monotonicity,
  exact gap `20 * (n+1)`, gaps strictly increasing
  by exactly 20, every value `= 20k+1` for some k
  (hence never a multiple of 20 and never `20k+2`),
  1 hit exactly at index 0, 21 hit exactly at index
  1, the whole band 22..60 skipped (41 is `20*2+1`
  yet still never hit), not additive, no constant
  step, unbounded values and gaps.
  Boundary: the `20k+1` invariant is necessary but
  not sufficient -- 41 passes it and is still skipped
  because the gap jumps straight from 21 to 61.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem101

/-- Centered icosagonal numbers from scratch: seed 1,
    then each layer adds twenty times the layer index. -/
def cic : Nat -> Nat
  | 0 => 1
  | n + 1 => cic n + 20 * (n + 1)

theorem cic_zero : cic 0 = 1 := rfl
theorem cic_one : cic 1 = 21 := rfl
theorem cic_two : cic 2 = 61 := rfl
theorem cic_three : cic 3 = 121 := rfl
theorem cic_four : cic 4 = 201 := rfl
theorem cic_five : cic 5 = 301 := rfl

theorem cic_succ (n : Nat) :
    cic (n + 1) = cic n + 20 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `20 * (n+1)`. -/
theorem cic_gap (n : Nat) :
    cic (n + 1) - cic n = 20 * (n + 1) := by
  rw [cic_succ]; omega

/-- Every step adds at least 20. -/
theorem cic_add_twenty_le_succ (n : Nat) :
    cic n + 20 <= cic (n + 1) := by
  rw [cic_succ]; omega

/-- Every step is strict. -/
theorem cic_strict_step (n : Nat) :
    cic n < cic (n + 1) := by
  have h := cic_add_twenty_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cic_mono_step (n : Nat) :
    cic n <= cic (n + 1) := by
  have h := cic_strict_step n; omega

/-- Gaps strictly increase, by exactly 20 each layer:
    constant second difference 20. -/
theorem cic_gap_succ (n : Nat) :
    cic (n + 2) - cic (n + 1) =
      (cic (n + 1) - cic n) + 20 := by
  have h1 : cic (n + 1) = cic n + 20 * (n + 1) := cic_succ n
  have h2 : cic (n + 2) = cic (n + 1) + 20 * (n + 2) :=
    cic_succ (n + 1)
  omega

/-- Linear lower bound: at least `20n+1`, tight at the
    first two indices. -/
theorem twenty_mul_add_one_le_cic (n : Nat) :
    20 * n + 1 <= cic n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cic_succ]
    show 20 * (n + 1) + 1 <= cic n + 20 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cic (n : Nat) :
    1 <= cic n := by
  have h := twenty_mul_add_one_le_cic n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cic_mono {m n : Nat} (h : m <= n) :
    cic m <= cic n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cic_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `20k+1` invariant: every value is twenty times
    something plus one. -/
theorem cic_eq_twenty_mul_add_one (n : Nat) :
    ∃ k, cic n = 20 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cic_succ, hk]; omega⟩

/-- No value is a multiple of 20, and none is `20k+2`:
    the invariant excludes both residue classes. -/
theorem cic_not_multiple_or_two (n : Nat) :
    (∀ k, cic n ≠ 20 * k) ∧ (∀ k, cic n ≠ 20 * k + 2) := by
  obtain ⟨k, hk⟩ := cic_eq_twenty_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cic_eq_one_iff {n : Nat} :
    cic n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := twenty_mul_add_one_le_cic n
      omega
  · rintro rfl; rfl

/-- 21 is hit exactly at index 1. -/
theorem cic_eq_twentyone_iff {n : Nat} :
    cic n = 21 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cic_zero] at h; omega
      · omega
    · have hge : cic 2 <= cic n := cic_mono (by omega)
      rw [cic_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 22..60 is skipped entirely: every value is
    at most 21 or at least 61. -/
theorem cic_le_twentyone_or_sixtyone_le (n : Nat) :
    cic n <= 21 ∨ 61 <= cic n := by
  by_cases hn : n <= 1
  · left
    have hle : cic n <= cic 1 := cic_mono hn
    rw [cic_one] at hle
    exact hle
  · right
    have hge : cic 2 <= cic n := cic_mono (by omega)
    rw [cic_two] at hge
    exact hge

/-- Boundary witness: 41 satisfies the `20k+1` invariant
    (`41 = 20*2+1`) yet is never hit, so the invariant
    is necessary but not sufficient. -/
theorem cic_ne_fortyone (n : Nat) : cic n ≠ 41 := by
  rcases cic_le_twentyone_or_sixtyone_le n with h | h <;> omega

/-- Not additive: `cic 2 ≠ cic 1 + cic 1` (61 against 42),
    and no constant step: the first two gaps differ. -/
theorem cic_not_additive_no_constant_step :
    cic 2 ≠ cic 1 + cic 1 ∧
    cic 1 - cic 0 ≠ cic 2 - cic 1 := by
  decide

/-- Unbounded values: past any bound some layer exceeds
    it, already at index equal to the bound. -/
theorem cic_unbounded (bound : Nat) :
    ∃ n, bound < cic n := by
  exact ⟨bound, by
    have h := twenty_mul_add_one_le_cic bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds more
    than that bound. -/
theorem cic_gap_unbounded (bound : Nat) :
    ∃ n, bound < cic (n + 1) - cic n := by
  exact ⟨bound, by rw [cic_gap]; omega⟩

/-- Boundary: 1 and 21 are hit exactly at indices 0
    and 1, the band 22..60 is skipped, and 41 passes
    the `20k+1` invariant yet is never hit. -/
theorem boundary :
    cic 0 = 1 ∧ cic 1 = 21 ∧ cic 2 = 61 ∧
      (∀ n : Nat, cic n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cic n = 21 ↔ n = 1) ∧
      (∀ n : Nat, cic n <= 21 ∨ 61 <= cic n) ∧
      (∀ n : Nat, cic n ≠ 41) ∧
      (∀ n : Nat, ∃ k, cic n = 20 * k + 1) := by
  refine ⟨cic_zero, cic_one, cic_two,
    fun n => cic_eq_one_iff,
    fun n => cic_eq_twentyone_iff,
    cic_le_twentyone_or_sixtyone_le,
    cic_ne_fortyone,
    cic_eq_twenty_mul_add_one⟩

end Theorem101
