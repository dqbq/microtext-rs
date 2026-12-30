/- theorem-123: Nat centered triacontahenagonal
  boundary.  Centered triacontahenagonal numbers
  from scratch by their gap recurrence
  `ctria 0 = 1`,
  `ctria (n+1) = ctria n + 31 * (n+1)`
  (1, 32, 94, 187, 311, 466, ...): a centre dot
  ringed by triacontahenagonal (31-sided) layers,
  each new layer adding a multiple of thirty-one.
  Values checked independently against the closed
  form `1 + 31 * n * (n+1) / 2`.
  Absence verified against the main tree: no
  Theorem123 file and no triacontahenagonal file
  (centered triacontagonal is theorem-121,
  icosihenagonal pyramidal is theorem-122).
  Distinct from theorem-121 (30-sided, second
  difference exactly 30) and theorem-122
  (icosihenagonal pyramidal): here growth is
  quadratic with constant second difference
  exactly 31, filling the missing thirty-one-sided
  centered case in the alternating series.
  Pinned: every value at least 1 and at least
  `31n+1`, strict steps everywhere, monotonicity,
  exact gap `31 * (n+1)`, gaps strictly increasing
  by exactly 31, every value `= 31k+1` for some k
  (hence never a multiple of 31 and never
  `31k+2`), 1 hit exactly at index 0, 32 hit
  exactly at index 1, the whole band 33..93
  skipped (63 is `31*2+1` yet still never hit),
  not additive, no constant step, unbounded
  values and gaps.
  Boundary: the `31k+1` invariant is necessary but
  not sufficient -- 63 passes it and is still
  skipped because the gap jumps straight from 32
  to 94.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem123

/-- Centered triacontahenagonal numbers from
    scratch: seed 1, then each layer adds
    thirty-one times the layer index. -/
def ctria : Nat -> Nat
  | 0 => 1
  | n + 1 => ctria n + 31 * (n + 1)

theorem ctria_zero : ctria 0 = 1 := rfl
theorem ctria_one : ctria 1 = 32 := rfl
theorem ctria_two : ctria 2 = 94 := rfl
theorem ctria_three : ctria 3 = 187 := rfl
theorem ctria_four : ctria 4 = 311 := rfl
theorem ctria_five : ctria 5 = 466 := rfl

theorem ctria_succ (n : Nat) :
    ctria (n + 1) = ctria n + 31 * (n + 1) := rfl

/-- Exact gap: each step adds exactly
    `31 * (n+1)`. -/
theorem ctria_gap (n : Nat) :
    ctria (n + 1) - ctria n = 31 * (n + 1) := by
  rw [ctria_succ]; omega

/-- Every step adds at least 31. -/
theorem ctria_add_thirtyone_le_succ (n : Nat) :
    ctria n + 31 <= ctria (n + 1) := by
  rw [ctria_succ]; omega

/-- Every step is strict. -/
theorem ctria_strict_step (n : Nat) :
    ctria n < ctria (n + 1) := by
  have h := ctria_add_thirtyone_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem ctria_mono_step (n : Nat) :
    ctria n <= ctria (n + 1) := by
  have h := ctria_strict_step n; omega

/-- Gaps strictly increase, by exactly 31 each
    layer: constant second difference 31. -/
theorem ctria_gap_succ (n : Nat) :
    ctria (n + 2) - ctria (n + 1) =
      (ctria (n + 1) - ctria n) + 31 := by
  have h1 : ctria (n + 1) =
      ctria n + 31 * (n + 1) := ctria_succ n
  have h2 : ctria (n + 2) =
      ctria (n + 1) + 31 * (n + 2) :=
    ctria_succ (n + 1)
  omega

/-- Linear lower bound: at least `31n+1`, tight
    at the first two indices. -/
theorem thirtyone_mul_add_one_le_ctria (n : Nat) :
    31 * n + 1 <= ctria n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [ctria_succ]
    show 31 * (n + 1) + 1 <= ctria n + 31 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_ctria (n : Nat) :
    1 <= ctria n := by
  have h := thirtyone_mul_add_one_le_ctria n; omega

/-- Monotonicity: later layers never shrink. -/
theorem ctria_mono {m n : Nat} (h : m <= n) :
    ctria m <= ctria n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := ctria_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `31k+1` invariant: every value is
    thirty-one times something plus one. -/
theorem ctria_eq_thirtyone_mul_add_one (n : Nat) :
    ∃ k, ctria n = 31 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [ctria_succ, hk]; omega⟩

/-- No value is a multiple of 31, and none is
    `31k+2`: the invariant excludes both residue
    classes. -/
theorem ctria_not_multiple_or_two (n : Nat) :
    (∀ k, ctria n ≠ 31 * k) ∧
      (∀ k, ctria n ≠ 31 * k + 2) := by
  obtain ⟨k, hk⟩ := ctria_eq_thirtyone_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem ctria_eq_one_iff {n : Nat} :
    ctria n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := thirtyone_mul_add_one_le_ctria n
      omega
  · rintro rfl; rfl

/-- 32 is hit exactly at index 1. -/
theorem ctria_eq_thirtytwo_iff {n : Nat} :
    ctria n = 32 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, ctria_zero] at h; omega
      · omega
    · have hge : ctria 2 <= ctria n :=
        ctria_mono (by omega)
      rw [ctria_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 33..93 is skipped entirely: every
    value is at most 32 or at least 94. -/
theorem ctria_le_thirtytwo_or_ninetyfour_le
    (n : Nat) :
    ctria n <= 32 ∨ 94 <= ctria n := by
  by_cases hn : n <= 1
  · left
    have hle : ctria n <= ctria 1 := ctria_mono hn
    rw [ctria_one] at hle
    exact hle
  · right
    have hge : ctria 2 <= ctria n := ctria_mono (by omega)
    rw [ctria_two] at hge
    exact hge

/-- Boundary witness: 63 satisfies the `31k+1`
    invariant (`63 = 31*2+1`) yet is never hit,
    so the invariant is necessary but not
    sufficient. -/
theorem ctria_ne_sixtythree (n : Nat) :
    ctria n ≠ 63 := by
  rcases ctria_le_thirtytwo_or_ninetyfour_le n with
    h | h <;> omega

/-- Not additive: `ctria 2 ≠ ctria 1 + ctria 1`
    (94 against 64), and no constant step: the
    first two gaps differ. -/
theorem ctria_not_additive_no_constant_step :
    ctria 2 ≠ ctria 1 + ctria 1 ∧
    ctria 1 - ctria 0 ≠ ctria 2 - ctria 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the
    bound. -/
theorem ctria_unbounded (bound : Nat) :
    ∃ n, bound < ctria n := by
  exact ⟨bound, by
    have h := thirtyone_mul_add_one_le_ctria bound
    omega⟩

/-- Unbounded gaps: past any bound some layer
    adds more than that bound. -/
theorem ctria_gap_unbounded (bound : Nat) :
    ∃ n, bound < ctria (n + 1) - ctria n := by
  exact ⟨bound, by rw [ctria_gap]; omega⟩

/-- Boundary: 1 and 32 are hit exactly at indices
    0 and 1, the band 33..93 is skipped, and 63
    passes the `31k+1` invariant yet is never
    hit. -/
theorem boundary :
    ctria 0 = 1 ∧ ctria 1 = 32 ∧ ctria 2 = 94 ∧
      (∀ n : Nat, ctria n = 1 ↔ n = 0) ∧
      (∀ n : Nat, ctria n = 32 ↔ n = 1) ∧
      (∀ n : Nat, ctria n <= 32 ∨ 94 <= ctria n) ∧
      (∀ n : Nat, ctria n ≠ 63) ∧
      (∀ n : Nat, ∃ k, ctria n = 31 * k + 1) := by
  refine ⟨ctria_zero, ctria_one, ctria_two,
    fun n => ctria_eq_one_iff,
    fun n => ctria_eq_thirtytwo_iff,
    ctria_le_thirtytwo_or_ninetyfour_le,
    ctria_ne_sixtythree,
    ctria_eq_thirtyone_mul_add_one⟩

end Theorem123
