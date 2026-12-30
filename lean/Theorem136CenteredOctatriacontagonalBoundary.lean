/- theorem-136: Nat centered octatriacontagonal
  boundary.  Centered octatriacontagonal numbers
  from scratch by their gap recurrence
  `cocta 0 = 1`,
  `cocta (n+1) = cocta n + 38 * (n+1)`
  (1, 39, 115, 229, 381, 571, ...): a centre dot
  ringed by octatriacontagonal (38-sided) layers,
  each new layer adding a multiple of thirty-eight.
  Values checked independently against the closed
  form `1 + 19 * n * (n+1)`:
  n=0: 1, n=1: 1+38=39, n=2: 1+114=115,
  n=3: 1+228=229, n=4: 1+380=381, n=5: 1+570=571.
  Absence verified at head 3b08cd9 in a fresh
  clone: no Theorem136 and no
  octatriacontagonal anywhere in the tree.
  Distinct from held theorem-130/131/132 and
  from landed theorem-133 (centred 36-gonal),
  theorem-134 (27-gonal pyramidal) and
  theorem-135 (centred 37-gonal): here growth is
  quadratic with constant second difference
  exactly 38, filling the next thirty-eight-sided
  centered case in the alternating series.
  Pinned: every value at least 1 and at least
  `38n+1`, strict steps everywhere, monotonicity,
  exact gap `38 * (n+1)`, gaps strictly increasing
  by exactly 38, every value `= 38k+1` for some k
  (hence never a multiple of 38 and never
  `38k+2`), 1 hit exactly at index 0, 39 hit
  exactly at index 1, the whole band 40..114
  skipped (77 is `38*2+1` yet still never hit),
  not additive, no constant step, unbounded
  values and gaps.
  Boundary: the `38k+1` invariant is necessary but
  not sufficient -- 77 passes it and is still
  skipped because the gap jumps straight from 39
  to 115.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem136

/-- Centered octatriacontagonal numbers from
    scratch: seed 1, then each layer adds
    thirty-eight times the layer index. -/
def cocta : Nat -> Nat
  | 0 => 1
  | n + 1 => cocta n + 38 * (n + 1)

theorem cocta_zero : cocta 0 = 1 := rfl
theorem cocta_one : cocta 1 = 39 := rfl
theorem cocta_two : cocta 2 = 115 := rfl
theorem cocta_three : cocta 3 = 229 := rfl
theorem cocta_four : cocta 4 = 381 := rfl
theorem cocta_five : cocta 5 = 571 := rfl

theorem cocta_succ (n : Nat) :
    cocta (n + 1) = cocta n + 38 * (n + 1) := rfl

/-- Exact gap: each step adds exactly
    `38 * (n+1)`. -/
theorem cocta_gap (n : Nat) :
    cocta (n + 1) - cocta n = 38 * (n + 1) := by
  rw [cocta_succ]; omega

/-- Every step adds at least 38. -/
theorem cocta_add_thirtyeight_le_succ (n : Nat) :
    cocta n + 38 <= cocta (n + 1) := by
  rw [cocta_succ]; omega

/-- Every step is strict. -/
theorem cocta_strict_step (n : Nat) :
    cocta n < cocta (n + 1) := by
  have h := cocta_add_thirtyeight_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cocta_mono_step (n : Nat) :
    cocta n <= cocta (n + 1) := by
  have h := cocta_strict_step n; omega

/-- Gaps strictly increase, by exactly 38 each
    layer: constant second difference 38. -/
theorem cocta_gap_succ (n : Nat) :
    cocta (n + 2) - cocta (n + 1) =
      (cocta (n + 1) - cocta n) + 38 := by
  have h1 : cocta (n + 1) =
      cocta n + 38 * (n + 1) := cocta_succ n
  have h2 : cocta (n + 2) =
      cocta (n + 1) + 38 * (n + 2) :=
    cocta_succ (n + 1)
  omega

/-- Linear lower bound: at least `38n+1`, tight
    at the first two indices. -/
theorem thirtyeight_mul_add_one_le_cocta (n : Nat) :
    38 * n + 1 <= cocta n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cocta_succ]
    show 38 * (n + 1) + 1 <= cocta n + 38 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cocta (n : Nat) :
    1 <= cocta n := by
  have h := thirtyeight_mul_add_one_le_cocta n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cocta_mono {m n : Nat} (h : m <= n) :
    cocta m <= cocta n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cocta_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `38k+1` invariant: every value is
    thirty-eight times something plus one. -/
theorem cocta_eq_thirtyeight_mul_add_one (n : Nat) :
    ∃ k, cocta n = 38 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cocta_succ, hk]; omega⟩

/-- No value is a multiple of 38, and none is
    `38k+2`: the invariant excludes both residue
    classes. -/
theorem cocta_not_multiple_or_two (n : Nat) :
    (∀ k, cocta n ≠ 38 * k) ∧
      (∀ k, cocta n ≠ 38 * k + 2) := by
  obtain ⟨k, hk⟩ := cocta_eq_thirtyeight_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cocta_eq_one_iff {n : Nat} :
    cocta n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := thirtyeight_mul_add_one_le_cocta n
      omega
  · rintro rfl; rfl

/-- 39 is hit exactly at index 1. -/
theorem cocta_eq_thirtynine_iff {n : Nat} :
    cocta n = 39 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cocta_zero] at h; omega
      · omega
    · have hge : cocta 2 <= cocta n :=
        cocta_mono (by omega)
      rw [cocta_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 40..114 is skipped entirely: every
    value is at most 39 or at least 115. -/
theorem cocta_le_thirtynine_or_hundredfifteen_le
    (n : Nat) :
    cocta n <= 39 ∨ 115 <= cocta n := by
  by_cases hn : n <= 1
  · left
    have hle : cocta n <= cocta 1 := cocta_mono hn
    rw [cocta_one] at hle
    exact hle
  · right
    have hge : cocta 2 <= cocta n := cocta_mono (by omega)
    rw [cocta_two] at hge
    exact hge

/-- Boundary witness: 77 satisfies the `38k+1`
    invariant (`77 = 38*2+1`) yet is never hit,
    so the invariant is necessary but not
    sufficient. -/
theorem cocta_ne_seventyseven (n : Nat) :
    cocta n ≠ 77 := by
  rcases cocta_le_thirtynine_or_hundredfifteen_le n with
    h | h <;> omega

/-- Not additive: `cocta 2 ≠ cocta 1 + cocta 1`
    (115 against 78), and no constant step: the
    first two gaps differ. -/
theorem cocta_not_additive_no_constant_step :
    cocta 2 ≠ cocta 1 + cocta 1 ∧
    cocta 1 - cocta 0 ≠ cocta 2 - cocta 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the
    bound. -/
theorem cocta_unbounded (bound : Nat) :
    ∃ n, bound < cocta n := by
  exact ⟨bound, by
    have h := thirtyeight_mul_add_one_le_cocta bound
    omega⟩

/-- Unbounded gaps: past any bound some layer
    adds more than that bound. -/
theorem cocta_gap_unbounded (bound : Nat) :
    ∃ n, bound < cocta (n + 1) - cocta n := by
  exact ⟨bound, by rw [cocta_gap]; omega⟩

/-- Boundary: 1 and 39 are hit exactly at indices
    0 and 1, the band 40..114 is skipped, and 77
    passes the `38k+1` invariant yet is never
    hit. -/
theorem boundary :
    cocta 0 = 1 ∧ cocta 1 = 39 ∧ cocta 2 = 115 ∧
      (∀ n : Nat, cocta n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cocta n = 39 ↔ n = 1) ∧
      (∀ n : Nat, cocta n <= 39 ∨ 115 <= cocta n) ∧
      (∀ n : Nat, cocta n ≠ 77) ∧
      (∀ n : Nat, ∃ k, cocta n = 38 * k + 1) := by
  refine ⟨cocta_zero, cocta_one, cocta_two,
    fun n => cocta_eq_one_iff,
    fun n => cocta_eq_thirtynine_iff,
    cocta_le_thirtynine_or_hundredfifteen_le,
    cocta_ne_seventyseven,
    cocta_eq_thirtyeight_mul_add_one⟩

end Theorem136
