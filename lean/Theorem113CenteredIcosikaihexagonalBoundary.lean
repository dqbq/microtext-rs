/- theorem-113: Nat centered icosikaihexagonal boundary.
  Centered icosikaihexagonal numbers from scratch by
  their gap recurrence `cihex 0 = 1`,
  `cihex (n+1) = cihex n + 26 * (n+1)`
  (1, 27, 79, 157, 261, 391, ...): a centre dot
  ringed by icosikaihexagonal (26-sided) layers, each
  new layer adding a multiple of twenty-six.
  Absence: no Theorem113 or icosikaihexagonal file in
  the main tree at 02404f7 (centered icosikaipentagonal
  is theorem-111, hexadecagonal pyramidal is
  theorem-112).
  Distinct from the other centered polygonal cases:
  here growth is quadratic with constant second
  difference exactly 26, filling the missing
  twenty-six-sided case.
  Pinned: every value at least 1 and at least
  `26n+1`, strict steps everywhere, monotonicity,
  exact gap `26 * (n+1)`, gaps strictly increasing
  by exactly 26, every value `= 26k+1` for some k
  (hence never a multiple of 26 and never `26k+2`),
  1 hit exactly at index 0, 27 hit exactly at index
  1, the whole band 28..78 skipped (53 is `26*2+1`
  yet still never hit), not additive, no constant
  step, unbounded values and gaps.
  Boundary: the `26k+1` invariant is necessary but
  not sufficient -- 53 passes it and is still skipped
  because the gap jumps straight from 27 to 79.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem113

/-- Centered icosikaihexagonal numbers from scratch:
    seed 1, then each layer adds twenty-six times
    the layer index. -/
def cihex : Nat -> Nat
  | 0 => 1
  | n + 1 => cihex n + 26 * (n + 1)

theorem cihex_zero : cihex 0 = 1 := rfl
theorem cihex_one : cihex 1 = 27 := rfl
theorem cihex_two : cihex 2 = 79 := rfl
theorem cihex_three : cihex 3 = 157 := rfl
theorem cihex_four : cihex 4 = 261 := rfl
theorem cihex_five : cihex 5 = 391 := rfl

theorem cihex_succ (n : Nat) :
    cihex (n + 1) = cihex n + 26 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `26 * (n+1)`. -/
theorem cihex_gap (n : Nat) :
    cihex (n + 1) - cihex n = 26 * (n + 1) := by
  rw [cihex_succ]; omega

/-- Every step adds at least 26. -/
theorem cihex_add_twentysix_le_succ (n : Nat) :
    cihex n + 26 <= cihex (n + 1) := by
  rw [cihex_succ]; omega

/-- Every step is strict. -/
theorem cihex_strict_step (n : Nat) :
    cihex n < cihex (n + 1) := by
  have h := cihex_add_twentysix_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cihex_mono_step (n : Nat) :
    cihex n <= cihex (n + 1) := by
  have h := cihex_strict_step n; omega

/-- Gaps strictly increase, by exactly 26 each layer:
    constant second difference 26. -/
theorem cihex_gap_succ (n : Nat) :
    cihex (n + 2) - cihex (n + 1) =
      (cihex (n + 1) - cihex n) + 26 := by
  have h1 : cihex (n + 1) = cihex n + 26 * (n + 1) := cihex_succ n
  have h2 : cihex (n + 2) = cihex (n + 1) + 26 * (n + 2) :=
    cihex_succ (n + 1)
  omega

/-- Linear lower bound: at least `26n+1`, tight at the
    first two indices. -/
theorem twentysix_mul_add_one_le_cihex (n : Nat) :
    26 * n + 1 <= cihex n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cihex_succ]
    show 26 * (n + 1) + 1 <= cihex n + 26 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cihex (n : Nat) :
    1 <= cihex n := by
  have h := twentysix_mul_add_one_le_cihex n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cihex_mono {m n : Nat} (h : m <= n) :
    cihex m <= cihex n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cihex_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `26k+1` invariant: every value is twenty-six
    times something plus one. -/
theorem cihex_eq_twentysix_mul_add_one (n : Nat) :
    ∃ k, cihex n = 26 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cihex_succ, hk]; omega⟩

/-- No value is a multiple of 26, and none is `26k+2`:
    the invariant excludes both residue classes. -/
theorem cihex_not_multiple_or_two (n : Nat) :
    (∀ k, cihex n ≠ 26 * k) ∧ (∀ k, cihex n ≠ 26 * k + 2) := by
  obtain ⟨k, hk⟩ := cihex_eq_twentysix_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cihex_eq_one_iff {n : Nat} :
    cihex n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := twentysix_mul_add_one_le_cihex n
      omega
  · rintro rfl; rfl

/-- 27 is hit exactly at index 1. -/
theorem cihex_eq_twentyseven_iff {n : Nat} :
    cihex n = 27 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cihex_zero] at h; omega
      · omega
    · have hge : cihex 2 <= cihex n := cihex_mono (by omega)
      rw [cihex_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 28..78 is skipped entirely: every value
    is at most 27 or at least 79. -/
theorem cihex_le_twentyseven_or_seventynine_le (n : Nat) :
    cihex n <= 27 ∨ 79 <= cihex n := by
  by_cases hn : n <= 1
  · left
    have hle : cihex n <= cihex 1 := cihex_mono hn
    rw [cihex_one] at hle
    exact hle
  · right
    have hge : cihex 2 <= cihex n := cihex_mono (by omega)
    rw [cihex_two] at hge
    exact hge

/-- Boundary witness: 53 satisfies the `26k+1`
    invariant (`53 = 26*2+1`) yet is never hit, so
    the invariant is necessary but not sufficient. -/
theorem cihex_ne_fiftythree (n : Nat) : cihex n ≠ 53 := by
  rcases cihex_le_twentyseven_or_seventynine_le n with h | h <;> omega

/-- Not additive: `cihex 2 ≠ cihex 1 + cihex 1` (79
    against 54), and no constant step: the first two
    gaps differ. -/
theorem cihex_not_additive_no_constant_step :
    cihex 2 ≠ cihex 1 + cihex 1 ∧
    cihex 1 - cihex 0 ≠ cihex 2 - cihex 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the bound. -/
theorem cihex_unbounded (bound : Nat) :
    ∃ n, bound < cihex n := by
  exact ⟨bound, by
    have h := twentysix_mul_add_one_le_cihex bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds
    more than that bound. -/
theorem cihex_gap_unbounded (bound : Nat) :
    ∃ n, bound < cihex (n + 1) - cihex n := by
  exact ⟨bound, by rw [cihex_gap]; omega⟩

/-- Boundary: 1 and 27 are hit exactly at indices 0
    and 1, the band 28..78 is skipped, and 53 passes
    the `26k+1` invariant yet is never hit. -/
theorem boundary :
    cihex 0 = 1 ∧ cihex 1 = 27 ∧ cihex 2 = 79 ∧
      (∀ n : Nat, cihex n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cihex n = 27 ↔ n = 1) ∧
      (∀ n : Nat, cihex n <= 27 ∨ 79 <= cihex n) ∧
      (∀ n : Nat, cihex n ≠ 53) ∧
      (∀ n : Nat, ∃ k, cihex n = 26 * k + 1) := by
  refine ⟨cihex_zero, cihex_one, cihex_two,
    fun n => cihex_eq_one_iff,
    fun n => cihex_eq_twentyseven_iff,
    cihex_le_twentyseven_or_seventynine_le,
    cihex_ne_fiftythree,
    cihex_eq_twentysix_mul_add_one⟩

end Theorem113
