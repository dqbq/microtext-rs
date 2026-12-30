/- theorem-129: Nat centered tetratriacontagonal
  boundary.  Centered tetratriacontagonal numbers
  from scratch by their gap recurrence
  `ctetra 0 = 1`,
  `ctetra (n+1) = ctetra n + 34 * (n+1)`
  (1, 35, 103, 205, 341, 511, ...): a centre dot
  ringed by tetratriacontagonal (34-sided) layers,
  each new layer adding a multiple of thirty-four.
  Values checked independently against the closed
  form `1 + 34 * n * (n+1) / 2 = 1 + 17 * n * (n+1)`:
  n=0: 1, n=1: 1+34=35, n=2: 1+102=103,
  n=3: 1+204=205, n=4: 1+340=341, n=5: 1+510=511.
  Absence verified against the main tree at
  991a734: no Theorem129 file and no
  tetratriacontagonal file (centered
  triacontatrigonal is theorem-127,
  icosikaitetragonal pyramidal is theorem-128).
  Distinct from theorem-127 (33-sided, second
  difference exactly 33) and theorem-128
  (icosikaitetragonal pyramidal): here growth is
  quadratic with constant second difference
  exactly 34, filling the missing thirty-four-sided
  centered case in the alternating series.
  Pinned: every value at least 1 and at least
  `34n+1`, strict steps everywhere, monotonicity,
  exact gap `34 * (n+1)`, gaps strictly increasing
  by exactly 34, every value `= 34k+1` for some k
  (hence never a multiple of 34 and never
  `34k+2`), 1 hit exactly at index 0, 35 hit
  exactly at index 1, the whole band 36..102
  skipped (69 is `34*2+1` yet still never hit),
  not additive, no constant step, unbounded
  values and gaps.
  Boundary: the `34k+1` invariant is necessary but
  not sufficient -- 69 passes it and is still
  skipped because the gap jumps straight from 35
  to 103.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem129

/-- Centered tetratriacontagonal numbers from
    scratch: seed 1, then each layer adds
    thirty-four times the layer index. -/
def ctetra : Nat -> Nat
  | 0 => 1
  | n + 1 => ctetra n + 34 * (n + 1)

theorem ctetra_zero : ctetra 0 = 1 := rfl
theorem ctetra_one : ctetra 1 = 35 := rfl
theorem ctetra_two : ctetra 2 = 103 := rfl
theorem ctetra_three : ctetra 3 = 205 := rfl
theorem ctetra_four : ctetra 4 = 341 := rfl
theorem ctetra_five : ctetra 5 = 511 := rfl

theorem ctetra_succ (n : Nat) :
    ctetra (n + 1) = ctetra n + 34 * (n + 1) := rfl

/-- Exact gap: each step adds exactly
    `34 * (n+1)`. -/
theorem ctetra_gap (n : Nat) :
    ctetra (n + 1) - ctetra n = 34 * (n + 1) := by
  rw [ctetra_succ]; omega

/-- Every step adds at least 34. -/
theorem ctetra_add_thirtyfour_le_succ (n : Nat) :
    ctetra n + 34 <= ctetra (n + 1) := by
  rw [ctetra_succ]; omega

/-- Every step is strict. -/
theorem ctetra_strict_step (n : Nat) :
    ctetra n < ctetra (n + 1) := by
  have h := ctetra_add_thirtyfour_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem ctetra_mono_step (n : Nat) :
    ctetra n <= ctetra (n + 1) := by
  have h := ctetra_strict_step n; omega

/-- Gaps strictly increase, by exactly 34 each
    layer: constant second difference 34. -/
theorem ctetra_gap_succ (n : Nat) :
    ctetra (n + 2) - ctetra (n + 1) =
      (ctetra (n + 1) - ctetra n) + 34 := by
  have h1 : ctetra (n + 1) =
      ctetra n + 34 * (n + 1) := ctetra_succ n
  have h2 : ctetra (n + 2) =
      ctetra (n + 1) + 34 * (n + 2) :=
    ctetra_succ (n + 1)
  omega

/-- Linear lower bound: at least `34n+1`, tight
    at the first two indices. -/
theorem thirtyfour_mul_add_one_le_ctetra (n : Nat) :
    34 * n + 1 <= ctetra n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [ctetra_succ]
    show 34 * (n + 1) + 1 <= ctetra n + 34 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_ctetra (n : Nat) :
    1 <= ctetra n := by
  have h := thirtyfour_mul_add_one_le_ctetra n; omega

/-- Monotonicity: later layers never shrink. -/
theorem ctetra_mono {m n : Nat} (h : m <= n) :
    ctetra m <= ctetra n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := ctetra_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `34k+1` invariant: every value is
    thirty-four times something plus one. -/
theorem ctetra_eq_thirtyfour_mul_add_one (n : Nat) :
    ∃ k, ctetra n = 34 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [ctetra_succ, hk]; omega⟩

/-- No value is a multiple of 34, and none is
    `34k+2`: the invariant excludes both residue
    classes. -/
theorem ctetra_not_multiple_or_two (n : Nat) :
    (∀ k, ctetra n ≠ 34 * k) ∧
      (∀ k, ctetra n ≠ 34 * k + 2) := by
  obtain ⟨k, hk⟩ := ctetra_eq_thirtyfour_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem ctetra_eq_one_iff {n : Nat} :
    ctetra n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := thirtyfour_mul_add_one_le_ctetra n
      omega
  · rintro rfl; rfl

/-- 35 is hit exactly at index 1. -/
theorem ctetra_eq_thirtyfive_iff {n : Nat} :
    ctetra n = 35 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, ctetra_zero] at h; omega
      · omega
    · have hge : ctetra 2 <= ctetra n :=
        ctetra_mono (by omega)
      rw [ctetra_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 36..102 is skipped entirely: every
    value is at most 35 or at least 103. -/
theorem ctetra_le_thirtyfive_or_hundredthree_le
    (n : Nat) :
    ctetra n <= 35 ∨ 103 <= ctetra n := by
  by_cases hn : n <= 1
  · left
    have hle : ctetra n <= ctetra 1 := ctetra_mono hn
    rw [ctetra_one] at hle
    exact hle
  · right
    have hge : ctetra 2 <= ctetra n := ctetra_mono (by omega)
    rw [ctetra_two] at hge
    exact hge

/-- Boundary witness: 69 satisfies the `34k+1`
    invariant (`69 = 34*2+1`) yet is never hit,
    so the invariant is necessary but not
    sufficient. -/
theorem ctetra_ne_sixtynine (n : Nat) :
    ctetra n ≠ 69 := by
  rcases ctetra_le_thirtyfive_or_hundredthree_le n with
    h | h <;> omega

/-- Not additive: `ctetra 2 ≠ ctetra 1 + ctetra 1`
    (103 against 70), and no constant step: the
    first two gaps differ. -/
theorem ctetra_not_additive_no_constant_step :
    ctetra 2 ≠ ctetra 1 + ctetra 1 ∧
    ctetra 1 - ctetra 0 ≠ ctetra 2 - ctetra 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the
    bound. -/
theorem ctetra_unbounded (bound : Nat) :
    ∃ n, bound < ctetra n := by
  exact ⟨bound, by
    have h := thirtyfour_mul_add_one_le_ctetra bound
    omega⟩

/-- Unbounded gaps: past any bound some layer
    adds more than that bound. -/
theorem ctetra_gap_unbounded (bound : Nat) :
    ∃ n, bound < ctetra (n + 1) - ctetra n := by
  exact ⟨bound, by rw [ctetra_gap]; omega⟩

/-- Boundary: 1 and 35 are hit exactly at indices
    0 and 1, the band 36..102 is skipped, and 69
    passes the `34k+1` invariant yet is never
    hit. -/
theorem boundary :
    ctetra 0 = 1 ∧ ctetra 1 = 35 ∧ ctetra 2 = 103 ∧
      (∀ n : Nat, ctetra n = 1 ↔ n = 0) ∧
      (∀ n : Nat, ctetra n = 35 ↔ n = 1) ∧
      (∀ n : Nat, ctetra n <= 35 ∨ 103 <= ctetra n) ∧
      (∀ n : Nat, ctetra n ≠ 69) ∧
      (∀ n : Nat, ∃ k, ctetra n = 34 * k + 1) := by
  refine ⟨ctetra_zero, ctetra_one, ctetra_two,
    fun n => ctetra_eq_one_iff,
    fun n => ctetra_eq_thirtyfive_iff,
    ctetra_le_thirtyfive_or_hundredthree_le,
    ctetra_ne_sixtynine,
    ctetra_eq_thirtyfour_mul_add_one⟩

end Theorem129
