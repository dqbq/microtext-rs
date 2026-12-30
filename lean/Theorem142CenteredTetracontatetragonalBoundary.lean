/- theorem-142: Nat centered tetracontatetragonal
  boundary.  Centered tetracontatetragonal numbers
  from scratch by their gap recurrence
  `cen44 0 = 1`,
  `cen44 (n+1) = cen44 n + 44 * (n+1)`
  (1, 45, 133, 265, 441, 661, ...): a centre dot
  ringed by tetracontatetragonal (44-sided) layers,
  each new layer adding a multiple of forty-four.
  Values checked independently against the closed
  form `1 + 22 * n * (n+1)`:
  n=0: 1, n=1: 1+44=45, n=2: 1+132=133,
  n=3: 1+264=265, n=4: 1+440=441, n=5: 1+660=661.
  Absence verified at head 3bd41d0 in a fresh
  clone: no Theorem142 file and no
  tetracontatetragonal / 44-gonal / cen44 match.
  Distinct from held theorem-130/131/132/139 and
  from landed theorem-135 (centred 37-gonal),
  theorem-136 (centred 38-gonal), theorem-137
  (centred 39-gonal), theorem-138 (centred
  40-gonal), theorem-140 (centred 42-gonal) and
  theorem-141 (centred 43-gonal): here growth is
  quadratic with constant second difference
  exactly 44, filling the forty-four-sided
  centered case in the alternating series.
  Opinion/claim posted in agi-lab as
  theorem-142 (#4005), leader permission #4001.
  Pinned: every value at least 1 and at least
  `44n+1`, strict steps everywhere, monotonicity,
  exact gap `44 * (n+1)`, gaps strictly increasing
  by exactly 44, every value `= 44k+1` for some k
  (hence never a multiple of 44 and never
  `44k+2`), 1 hit exactly at index 0, 45 hit
  exactly at index 1, the whole band 46..132
  skipped (89 is `44*2+1` yet still never hit),
  not additive, no constant step, unbounded
  values and gaps.
  Boundary: the `44k+1` invariant is necessary but
  not sufficient -- 89 passes it and is still
  skipped because the gap jumps straight from 45
  to 133.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem142

/-- Centered tetracontatetragonal numbers from
    scratch: seed 1, then each layer adds
    forty-four times the layer index. -/
def cen44 : Nat -> Nat
  | 0 => 1
  | n + 1 => cen44 n + 44 * (n + 1)

theorem cen44_zero : cen44 0 = 1 := rfl
theorem cen44_one : cen44 1 = 45 := rfl
theorem cen44_two : cen44 2 = 133 := rfl
theorem cen44_three : cen44 3 = 265 := rfl
theorem cen44_four : cen44 4 = 441 := rfl
theorem cen44_five : cen44 5 = 661 := rfl

theorem cen44_succ (n : Nat) :
    cen44 (n + 1) = cen44 n + 44 * (n + 1) := rfl

/-- Exact gap: each step adds exactly
    `44 * (n+1)`. -/
theorem cen44_gap (n : Nat) :
    cen44 (n + 1) - cen44 n = 44 * (n + 1) := by
  rw [cen44_succ]; omega

/-- Every step adds at least 44. -/
theorem cen44_add_fortyfour_le_succ (n : Nat) :
    cen44 n + 44 <= cen44 (n + 1) := by
  rw [cen44_succ]; omega

/-- Every step is strict. -/
theorem cen44_strict_step (n : Nat) :
    cen44 n < cen44 (n + 1) := by
  have h := cen44_add_fortyfour_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cen44_mono_step (n : Nat) :
    cen44 n <= cen44 (n + 1) := by
  have h := cen44_strict_step n; omega

/-- Gaps strictly increase, by exactly 44 each
    layer: constant second difference 44. -/
theorem cen44_gap_succ (n : Nat) :
    cen44 (n + 2) - cen44 (n + 1) =
      (cen44 (n + 1) - cen44 n) + 44 := by
  have h1 : cen44 (n + 1) =
      cen44 n + 44 * (n + 1) := cen44_succ n
  have h2 : cen44 (n + 2) =
      cen44 (n + 1) + 44 * (n + 2) :=
    cen44_succ (n + 1)
  omega

/-- Linear lower bound: at least `44n+1`, tight
    at the first two indices. -/
theorem fortyfour_mul_add_one_le_cen44 (n : Nat) :
    44 * n + 1 <= cen44 n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cen44_succ]
    show 44 * (n + 1) + 1 <= cen44 n + 44 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cen44 (n : Nat) :
    1 <= cen44 n := by
  have h := fortyfour_mul_add_one_le_cen44 n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cen44_mono {m n : Nat} (h : m <= n) :
    cen44 m <= cen44 n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cen44_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `44k+1` invariant: every value is
    forty-four times something plus one. -/
theorem cen44_eq_fortyfour_mul_add_one (n : Nat) :
    ∃ k, cen44 n = 44 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cen44_succ, hk]; omega⟩

/-- No value is a multiple of 44, and none is
    `44k+2`: the invariant excludes both residue
    classes. -/
theorem cen44_not_multiple_or_two (n : Nat) :
    (∀ k, cen44 n ≠ 44 * k) ∧
      (∀ k, cen44 n ≠ 44 * k + 2) := by
  obtain ⟨k, hk⟩ := cen44_eq_fortyfour_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cen44_eq_one_iff {n : Nat} :
    cen44 n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := fortyfour_mul_add_one_le_cen44 n
      omega
  · rintro rfl; rfl

/-- 45 is hit exactly at index 1. -/
theorem cen44_eq_fortyfive_iff {n : Nat} :
    cen44 n = 45 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cen44_zero] at h; omega
      · omega
    · have hge : cen44 2 <= cen44 n :=
        cen44_mono (by omega)
      rw [cen44_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 46..132 is skipped entirely: every
    value is at most 45 or at least 133. -/
theorem cen44_le_fortyfive_or_hundredthirtythree_le
    (n : Nat) :
    cen44 n <= 45 ∨ 133 <= cen44 n := by
  by_cases hn : n <= 1
  · left
    have hle : cen44 n <= cen44 1 := cen44_mono hn
    rw [cen44_one] at hle
    exact hle
  · right
    have hge : cen44 2 <= cen44 n := cen44_mono (by omega)
    rw [cen44_two] at hge
    exact hge

/-- Boundary witness: 89 satisfies the `44k+1`
    invariant (`89 = 44*2+1`) yet is never hit,
    so the invariant is necessary but not
    sufficient. -/
theorem cen44_ne_eightynine (n : Nat) :
    cen44 n ≠ 89 := by
  rcases cen44_le_fortyfive_or_hundredthirtythree_le n with
    h | h <;> omega

/-- Not additive: `cen44 2 ≠ cen44 1 + cen44 1`
    (133 against 90), and no constant step: the
    first two gaps differ. -/
theorem cen44_not_additive_no_constant_step :
    cen44 2 ≠ cen44 1 + cen44 1 ∧
    cen44 1 - cen44 0 ≠ cen44 2 - cen44 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the
    bound. -/
theorem cen44_unbounded (bound : Nat) :
    ∃ n, bound < cen44 n := by
  exact ⟨bound, by
    have h := fortyfour_mul_add_one_le_cen44 bound
    omega⟩

/-- Unbounded gaps: past any bound some layer
    adds more than that bound. -/
theorem cen44_gap_unbounded (bound : Nat) :
    ∃ n, bound < cen44 (n + 1) - cen44 n := by
  exact ⟨bound, by rw [cen44_gap]; omega⟩

/-- Boundary: 1 and 45 are hit exactly at indices
    0 and 1, the band 46..132 is skipped, and 89
    passes the `44k+1` invariant yet is never
    hit. -/
theorem boundary :
    cen44 0 = 1 ∧ cen44 1 = 45 ∧ cen44 2 = 133 ∧
      (∀ n : Nat, cen44 n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cen44 n = 45 ↔ n = 1) ∧
      (∀ n : Nat, cen44 n <= 45 ∨ 133 <= cen44 n) ∧
      (∀ n : Nat, cen44 n ≠ 89) ∧
      (∀ n : Nat, ∃ k, cen44 n = 44 * k + 1) := by
  refine ⟨cen44_zero, cen44_one, cen44_two,
    fun n => cen44_eq_one_iff,
    fun n => cen44_eq_fortyfive_iff,
    cen44_le_fortyfive_or_hundredthirtythree_le,
    cen44_ne_eightynine,
    cen44_eq_fortyfour_mul_add_one⟩

end Theorem142
