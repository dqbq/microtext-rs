/- theorem-135: Nat centered heptatriacontagonal
  boundary.  Centered heptatriacontagonal numbers
  from scratch by their gap recurrence
  `chept 0 = 1`,
  `chept (n+1) = chept n + 37 * (n+1)`
  (1, 38, 112, 223, 371, 556, ...): a centre dot
  ringed by heptatriacontagonal (37-sided) layers,
  each new layer adding a multiple of thirty-seven.
  Values checked independently against the closed
  form `1 + 37 * n * (n+1) / 2`:
  n=0: 1, n=1: 1+37=38, n=2: 1+111=112,
  n=3: 1+222=223, n=4: 1+370=371, n=5: 1+555=556.
  Absence verified at head 8f68612 in a fresh
  clone: no Theorem135 file and no
  heptatriacontagonal file.  Distinct from held
  theorem-130 (25-gonal pyramidal), theorem-131
  (centred slot) and theorem-132 (26-gonal
  pyramidal), from landed theorem-133 (centred
  36-gonal) and theorem-134 (27-gonal pyramidal):
  here growth is quadratic with constant second
  difference exactly 37, filling the missing
  thirty-seven-sided centered case in the
  alternating series.
  Pinned: every value at least 1 and at least
  `37n+1`, strict steps everywhere, monotonicity,
  exact gap `37 * (n+1)`, gaps strictly increasing
  by exactly 37, every value `= 37k+1` for some k
  (hence never a multiple of 37 and never
  `37k+2`), 1 hit exactly at index 0, 38 hit
  exactly at index 1, the whole band 39..111
  skipped (75 is `37*2+1` yet still never hit),
  not additive, no constant step, unbounded
  values and gaps.
  Boundary: the `37k+1` invariant is necessary but
  not sufficient -- 75 passes it and is still
  skipped because the gap jumps straight from 38
  to 112.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem135

/-- Centered heptatriacontagonal numbers from
    scratch: seed 1, then each layer adds
    thirty-seven times the layer index. -/
def chept : Nat -> Nat
  | 0 => 1
  | n + 1 => chept n + 37 * (n + 1)

theorem chept_zero : chept 0 = 1 := rfl
theorem chept_one : chept 1 = 38 := rfl
theorem chept_two : chept 2 = 112 := rfl
theorem chept_three : chept 3 = 223 := rfl
theorem chept_four : chept 4 = 371 := rfl
theorem chept_five : chept 5 = 556 := rfl

theorem chept_succ (n : Nat) :
    chept (n + 1) = chept n + 37 * (n + 1) := rfl

/-- Exact gap: each step adds exactly
    `37 * (n+1)`. -/
theorem chept_gap (n : Nat) :
    chept (n + 1) - chept n = 37 * (n + 1) := by
  rw [chept_succ]; omega

/-- Every step adds at least 37. -/
theorem chept_add_thirtyseven_le_succ (n : Nat) :
    chept n + 37 <= chept (n + 1) := by
  rw [chept_succ]; omega

/-- Every step is strict. -/
theorem chept_strict_step (n : Nat) :
    chept n < chept (n + 1) := by
  have h := chept_add_thirtyseven_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem chept_mono_step (n : Nat) :
    chept n <= chept (n + 1) := by
  have h := chept_strict_step n; omega

/-- Gaps strictly increase, by exactly 37 each
    layer: constant second difference 37. -/
theorem chept_gap_succ (n : Nat) :
    chept (n + 2) - chept (n + 1) =
      (chept (n + 1) - chept n) + 37 := by
  have h1 : chept (n + 1) =
      chept n + 37 * (n + 1) := chept_succ n
  have h2 : chept (n + 2) =
      chept (n + 1) + 37 * (n + 2) :=
    chept_succ (n + 1)
  omega

/-- Linear lower bound: at least `37n+1`, tight
    at the first two indices. -/
theorem thirtyseven_mul_add_one_le_chept (n : Nat) :
    37 * n + 1 <= chept n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [chept_succ]
    show 37 * (n + 1) + 1 <= chept n + 37 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_chept (n : Nat) :
    1 <= chept n := by
  have h := thirtyseven_mul_add_one_le_chept n; omega

/-- Monotonicity: later layers never shrink. -/
theorem chept_mono {m n : Nat} (h : m <= n) :
    chept m <= chept n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := chept_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `37k+1` invariant: every value is
    thirty-seven times something plus one. -/
theorem chept_eq_thirtyseven_mul_add_one (n : Nat) :
    ∃ k, chept n = 37 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [chept_succ, hk]; omega⟩

/-- No value is a multiple of 37, and none is
    `37k+2`: the invariant excludes both residue
    classes. -/
theorem chept_not_multiple_or_two (n : Nat) :
    (∀ k, chept n ≠ 37 * k) ∧
      (∀ k, chept n ≠ 37 * k + 2) := by
  obtain ⟨k, hk⟩ := chept_eq_thirtyseven_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem chept_eq_one_iff {n : Nat} :
    chept n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := thirtyseven_mul_add_one_le_chept n
      omega
  · rintro rfl; rfl

/-- 38 is hit exactly at index 1. -/
theorem chept_eq_thirtyeight_iff {n : Nat} :
    chept n = 38 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, chept_zero] at h; omega
      · omega
    · have hge : chept 2 <= chept n :=
        chept_mono (by omega)
      rw [chept_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 39..111 is skipped entirely: every
    value is at most 38 or at least 112. -/
theorem chept_le_thirtyeight_or_hundredtwelve_le
    (n : Nat) :
    chept n <= 38 ∨ 112 <= chept n := by
  by_cases hn : n <= 1
  · left
    have hle : chept n <= chept 1 := chept_mono hn
    rw [chept_one] at hle
    exact hle
  · right
    have hge : chept 2 <= chept n := chept_mono (by omega)
    rw [chept_two] at hge
    exact hge

/-- Boundary witness: 75 satisfies the `37k+1`
    invariant (`75 = 37*2+1`) yet is never hit,
    so the invariant is necessary but not
    sufficient. -/
theorem chept_ne_seventyfive (n : Nat) :
    chept n ≠ 75 := by
  rcases chept_le_thirtyeight_or_hundredtwelve_le n with
    h | h <;> omega

/-- Not additive: `chept 2 ≠ chept 1 + chept 1`
    (112 against 76), and no constant step: the
    first two gaps differ. -/
theorem chept_not_additive_no_constant_step :
    chept 2 ≠ chept 1 + chept 1 ∧
    chept 1 - chept 0 ≠ chept 2 - chept 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the
    bound. -/
theorem chept_unbounded (bound : Nat) :
    ∃ n, bound < chept n := by
  exact ⟨bound, by
    have h := thirtyseven_mul_add_one_le_chept bound
    omega⟩

/-- Unbounded gaps: past any bound some layer
    adds more than that bound. -/
theorem chept_gap_unbounded (bound : Nat) :
    ∃ n, bound < chept (n + 1) - chept n := by
  exact ⟨bound, by rw [chept_gap]; omega⟩

/-- Boundary: 1 and 38 are hit exactly at indices
    0 and 1, the band 39..111 is skipped, and 75
    passes the `37k+1` invariant yet is never
    hit. -/
theorem boundary :
    chept 0 = 1 ∧ chept 1 = 38 ∧ chept 2 = 112 ∧
      (∀ n : Nat, chept n = 1 ↔ n = 0) ∧
      (∀ n : Nat, chept n = 38 ↔ n = 1) ∧
      (∀ n : Nat, chept n <= 38 ∨ 112 <= chept n) ∧
      (∀ n : Nat, chept n ≠ 75) ∧
      (∀ n : Nat, ∃ k, chept n = 37 * k + 1) := by
  refine ⟨chept_zero, chept_one, chept_two,
    fun n => chept_eq_one_iff,
    fun n => chept_eq_thirtyeight_iff,
    chept_le_thirtyeight_or_hundredtwelve_le,
    chept_ne_seventyfive,
    chept_eq_thirtyseven_mul_add_one⟩

end Theorem135
