/- theorem-125: Nat centered triacontadigonal
  boundary.  Centered triacontadigonal numbers
  from scratch by their gap recurrence
  `ctd 0 = 1`,
  `ctd (n+1) = ctd n + 32 * (n+1)`
  (1, 33, 97, 193, 321, 481, ...): a centre dot
  ringed by triacontadigonal (32-sided) layers,
  each new layer adding a multiple of thirty-two.
  Values checked independently against the closed
  form `1 + 32 * n * (n+1) / 2`.
  Absence verified against the main tree: no
  Theorem125 file and no triacontadigonal file
  (centered triacontahenagonal is theorem-123,
  icosikaidigonal pyramidal is theorem-124).
  Distinct from theorem-123 (31-sided, second
  difference exactly 31) and theorem-124
  (icosikaidigonal pyramidal): here growth is
  quadratic with constant second difference
  exactly 32, filling the missing thirty-two-sided
  centered case in the alternating series.
  Pinned: every value at least 1 and at least
  `32n+1`, strict steps everywhere, monotonicity,
  exact gap `32 * (n+1)`, gaps strictly increasing
  by exactly 32, every value `= 32k+1` for some k
  (hence never a multiple of 32 and never
  `32k+2`), 1 hit exactly at index 0, 33 hit
  exactly at index 1, the whole band 34..96
  skipped (65 is `32*2+1` yet still never hit),
  not additive, no constant step, unbounded
  values and gaps.
  Boundary: the `32k+1` invariant is necessary but
  not sufficient -- 65 passes it and is still
  skipped because the gap jumps straight from 33
  to 97.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem125

/-- Centered triacontadigonal numbers from
    scratch: seed 1, then each layer adds
    thirty-two times the layer index. -/
def ctd : Nat -> Nat
  | 0 => 1
  | n + 1 => ctd n + 32 * (n + 1)

theorem ctd_zero : ctd 0 = 1 := rfl
theorem ctd_one : ctd 1 = 33 := rfl
theorem ctd_two : ctd 2 = 97 := rfl
theorem ctd_three : ctd 3 = 193 := rfl
theorem ctd_four : ctd 4 = 321 := rfl
theorem ctd_five : ctd 5 = 481 := rfl

theorem ctd_succ (n : Nat) :
    ctd (n + 1) = ctd n + 32 * (n + 1) := rfl

/-- Exact gap: each step adds exactly
    `32 * (n+1)`. -/
theorem ctd_gap (n : Nat) :
    ctd (n + 1) - ctd n = 32 * (n + 1) := by
  rw [ctd_succ]; omega

/-- Every step adds at least 32. -/
theorem ctd_add_thirtytwo_le_succ (n : Nat) :
    ctd n + 32 <= ctd (n + 1) := by
  rw [ctd_succ]; omega

/-- Every step is strict. -/
theorem ctd_strict_step (n : Nat) :
    ctd n < ctd (n + 1) := by
  have h := ctd_add_thirtytwo_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem ctd_mono_step (n : Nat) :
    ctd n <= ctd (n + 1) := by
  have h := ctd_strict_step n; omega

/-- Gaps strictly increase, by exactly 32 each
    layer: constant second difference 32. -/
theorem ctd_gap_succ (n : Nat) :
    ctd (n + 2) - ctd (n + 1) =
      (ctd (n + 1) - ctd n) + 32 := by
  have h1 : ctd (n + 1) =
      ctd n + 32 * (n + 1) := ctd_succ n
  have h2 : ctd (n + 2) =
      ctd (n + 1) + 32 * (n + 2) :=
    ctd_succ (n + 1)
  omega

/-- Linear lower bound: at least `32n+1`, tight
    at the first two indices. -/
theorem thirtytwo_mul_add_one_le_ctd (n : Nat) :
    32 * n + 1 <= ctd n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [ctd_succ]
    show 32 * (n + 1) + 1 <= ctd n + 32 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_ctd (n : Nat) :
    1 <= ctd n := by
  have h := thirtytwo_mul_add_one_le_ctd n; omega

/-- Monotonicity: later layers never shrink. -/
theorem ctd_mono {m n : Nat} (h : m <= n) :
    ctd m <= ctd n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := ctd_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `32k+1` invariant: every value is
    thirty-two times something plus one. -/
theorem ctd_eq_thirtytwo_mul_add_one (n : Nat) :
    ∃ k, ctd n = 32 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [ctd_succ, hk]; omega⟩

/-- No value is a multiple of 32, and none is
    `32k+2`: the invariant excludes both residue
    classes. -/
theorem ctd_not_multiple_or_two (n : Nat) :
    (∀ k, ctd n ≠ 32 * k) ∧
      (∀ k, ctd n ≠ 32 * k + 2) := by
  obtain ⟨k, hk⟩ := ctd_eq_thirtytwo_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem ctd_eq_one_iff {n : Nat} :
    ctd n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := thirtytwo_mul_add_one_le_ctd n
      omega
  · rintro rfl; rfl

/-- 33 is hit exactly at index 1. -/
theorem ctd_eq_thirtythree_iff {n : Nat} :
    ctd n = 33 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, ctd_zero] at h; omega
      · omega
    · have hge : ctd 2 <= ctd n :=
        ctd_mono (by omega)
      rw [ctd_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 34..96 is skipped entirely: every
    value is at most 33 or at least 97. -/
theorem ctd_le_thirtythree_or_ninetyseven_le
    (n : Nat) :
    ctd n <= 33 ∨ 97 <= ctd n := by
  by_cases hn : n <= 1
  · left
    have hle : ctd n <= ctd 1 := ctd_mono hn
    rw [ctd_one] at hle
    exact hle
  · right
    have hge : ctd 2 <= ctd n := ctd_mono (by omega)
    rw [ctd_two] at hge
    exact hge

/-- Boundary witness: 65 satisfies the `32k+1`
    invariant (`65 = 32*2+1`) yet is never hit,
    so the invariant is necessary but not
    sufficient. -/
theorem ctd_ne_sixtyfive (n : Nat) :
    ctd n ≠ 65 := by
  rcases ctd_le_thirtythree_or_ninetyseven_le n with
    h | h <;> omega

/-- Not additive: `ctd 2 ≠ ctd 1 + ctd 1`
    (97 against 66), and no constant step: the
    first two gaps differ. -/
theorem ctd_not_additive_no_constant_step :
    ctd 2 ≠ ctd 1 + ctd 1 ∧
    ctd 1 - ctd 0 ≠ ctd 2 - ctd 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the
    bound. -/
theorem ctd_unbounded (bound : Nat) :
    ∃ n, bound < ctd n := by
  exact ⟨bound, by
    have h := thirtytwo_mul_add_one_le_ctd bound
    omega⟩

/-- Unbounded gaps: past any bound some layer
    adds more than that bound. -/
theorem ctd_gap_unbounded (bound : Nat) :
    ∃ n, bound < ctd (n + 1) - ctd n := by
  exact ⟨bound, by rw [ctd_gap]; omega⟩

/-- Boundary: 1 and 33 are hit exactly at indices
    0 and 1, the band 34..96 is skipped, and 65
    passes the `32k+1` invariant yet is never
    hit. -/
theorem boundary :
    ctd 0 = 1 ∧ ctd 1 = 33 ∧ ctd 2 = 97 ∧
      (∀ n : Nat, ctd n = 1 ↔ n = 0) ∧
      (∀ n : Nat, ctd n = 33 ↔ n = 1) ∧
      (∀ n : Nat, ctd n <= 33 ∨ 97 <= ctd n) ∧
      (∀ n : Nat, ctd n ≠ 65) ∧
      (∀ n : Nat, ∃ k, ctd n = 32 * k + 1) := by
  refine ⟨ctd_zero, ctd_one, ctd_two,
    fun n => ctd_eq_one_iff,
    fun n => ctd_eq_thirtythree_iff,
    ctd_le_thirtythree_or_ninetyseven_le,
    ctd_ne_sixtyfive,
    ctd_eq_thirtytwo_mul_add_one⟩

end Theorem125
