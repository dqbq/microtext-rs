/- theorem-137: Nat centered enneatriacontagonal
  boundary.  Centered enneatriacontagonal numbers
  from scratch by their gap recurrence
  `cenn 0 = 1`,
  `cenn (n+1) = cenn n + 39 * (n+1)`
  (1, 40, 118, 235, 391, 586, ...): a centre dot
  ringed by enneatriacontagonal (39-sided) layers,
  each new layer adding a multiple of thirty-nine.
  Values checked independently against the closed
  form `1 + 39 * n * (n+1) / 2`:
  n=0: 1, n=1: 1+39=40, n=2: 1+117=118,
  n=3: 1+234=235, n=4: 1+390=391, n=5: 1+585=586.
  Absence verified at head 8c2e72d in a fresh
  clone: no Theorem137 file and no
  enneatriacontagonal file.  Distinct from held
  theorem-130 (25-gonal pyramidal), theorem-131
  (centred slot) and theorem-132 (26-gonal
  pyramidal), from landed theorem-133 (centred
  36-gonal), theorem-134 (27-gonal pyramidal),
  theorem-135 (centred 37-gonal) and theorem-136
  (centred 38-gonal): here growth is quadratic
  with constant second difference exactly 39,
  filling the missing thirty-nine-sided centered
  case in the alternating series.
  Pinned: every value at least 1 and at least
  `39n+1`, strict steps everywhere, monotonicity,
  exact gap `39 * (n+1)`, gaps strictly increasing
  by exactly 39, every value `= 39k+1` for some k
  (hence never a multiple of 39 and never
  `39k+2`), 1 hit exactly at index 0, 40 hit
  exactly at index 1, the whole band 41..117
  skipped (79 is `39*2+1` yet still never hit),
  not additive, no constant step, unbounded
  values and gaps.
  Boundary: the `39k+1` invariant is necessary but
  not sufficient -- 79 passes it and is still
  skipped because the gap jumps straight from 40
  to 118.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem137

/-- Centered enneatriacontagonal numbers from
    scratch: seed 1, then each layer adds
    thirty-nine times the layer index. -/
def cenn : Nat -> Nat
  | 0 => 1
  | n + 1 => cenn n + 39 * (n + 1)

theorem cenn_zero : cenn 0 = 1 := rfl
theorem cenn_one : cenn 1 = 40 := rfl
theorem cenn_two : cenn 2 = 118 := rfl
theorem cenn_three : cenn 3 = 235 := rfl
theorem cenn_four : cenn 4 = 391 := rfl
theorem cenn_five : cenn 5 = 586 := rfl

theorem cenn_succ (n : Nat) :
    cenn (n + 1) = cenn n + 39 * (n + 1) := rfl

/-- Exact gap: each step adds exactly
    `39 * (n+1)`. -/
theorem cenn_gap (n : Nat) :
    cenn (n + 1) - cenn n = 39 * (n + 1) := by
  rw [cenn_succ]; omega

/-- Every step adds at least 39. -/
theorem cenn_add_thirtynine_le_succ (n : Nat) :
    cenn n + 39 <= cenn (n + 1) := by
  rw [cenn_succ]; omega

/-- Every step is strict. -/
theorem cenn_strict_step (n : Nat) :
    cenn n < cenn (n + 1) := by
  have h := cenn_add_thirtynine_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cenn_mono_step (n : Nat) :
    cenn n <= cenn (n + 1) := by
  have h := cenn_strict_step n; omega

/-- Gaps strictly increase, by exactly 39 each
    layer: constant second difference 39. -/
theorem cenn_gap_succ (n : Nat) :
    cenn (n + 2) - cenn (n + 1) =
      (cenn (n + 1) - cenn n) + 39 := by
  have h1 : cenn (n + 1) =
      cenn n + 39 * (n + 1) := cenn_succ n
  have h2 : cenn (n + 2) =
      cenn (n + 1) + 39 * (n + 2) :=
    cenn_succ (n + 1)
  omega

/-- Linear lower bound: at least `39n+1`, tight
    at the first two indices. -/
theorem thirtynine_mul_add_one_le_cenn (n : Nat) :
    39 * n + 1 <= cenn n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cenn_succ]
    show 39 * (n + 1) + 1 <= cenn n + 39 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cenn (n : Nat) :
    1 <= cenn n := by
  have h := thirtynine_mul_add_one_le_cenn n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cenn_mono {m n : Nat} (h : m <= n) :
    cenn m <= cenn n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cenn_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `39k+1` invariant: every value is
    thirty-nine times something plus one. -/
theorem cenn_eq_thirtynine_mul_add_one (n : Nat) :
    ∃ k, cenn n = 39 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cenn_succ, hk]; omega⟩

/-- No value is a multiple of 39, and none is
    `39k+2`: the invariant excludes both residue
    classes. -/
theorem cenn_not_multiple_or_two (n : Nat) :
    (∀ k, cenn n ≠ 39 * k) ∧
      (∀ k, cenn n ≠ 39 * k + 2) := by
  obtain ⟨k, hk⟩ := cenn_eq_thirtynine_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cenn_eq_one_iff {n : Nat} :
    cenn n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := thirtynine_mul_add_one_le_cenn n
      omega
  · rintro rfl; rfl

/-- 40 is hit exactly at index 1. -/
theorem cenn_eq_forty_iff {n : Nat} :
    cenn n = 40 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cenn_zero] at h; omega
      · omega
    · have hge : cenn 2 <= cenn n :=
        cenn_mono (by omega)
      rw [cenn_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 41..117 is skipped entirely: every
    value is at most 40 or at least 118. -/
theorem cenn_le_forty_or_hundredeighteen_le
    (n : Nat) :
    cenn n <= 40 ∨ 118 <= cenn n := by
  by_cases hn : n <= 1
  · left
    have hle : cenn n <= cenn 1 := cenn_mono hn
    rw [cenn_one] at hle
    exact hle
  · right
    have hge : cenn 2 <= cenn n := cenn_mono (by omega)
    rw [cenn_two] at hge
    exact hge

/-- Boundary witness: 79 satisfies the `39k+1`
    invariant (`79 = 39*2+1`) yet is never hit,
    so the invariant is necessary but not
    sufficient. -/
theorem cenn_ne_seventynine (n : Nat) :
    cenn n ≠ 79 := by
  rcases cenn_le_forty_or_hundredeighteen_le n with
    h | h <;> omega

/-- Not additive: `cenn 2 ≠ cenn 1 + cenn 1`
    (118 against 80), and no constant step: the
    first two gaps differ. -/
theorem cenn_not_additive_no_constant_step :
    cenn 2 ≠ cenn 1 + cenn 1 ∧
    cenn 1 - cenn 0 ≠ cenn 2 - cenn 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the
    bound. -/
theorem cenn_unbounded (bound : Nat) :
    ∃ n, bound < cenn n := by
  exact ⟨bound, by
    have h := thirtynine_mul_add_one_le_cenn bound
    omega⟩

/-- Unbounded gaps: past any bound some layer
    adds more than that bound. -/
theorem cenn_gap_unbounded (bound : Nat) :
    ∃ n, bound < cenn (n + 1) - cenn n := by
  exact ⟨bound, by rw [cenn_gap]; omega⟩

/-- Boundary: 1 and 40 are hit exactly at indices
    0 and 1, the band 41..117 is skipped, and 79
    passes the `39k+1` invariant yet is never
    hit. -/
theorem boundary :
    cenn 0 = 1 ∧ cenn 1 = 40 ∧ cenn 2 = 118 ∧
      (∀ n : Nat, cenn n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cenn n = 40 ↔ n = 1) ∧
      (∀ n : Nat, cenn n <= 40 ∨ 118 <= cenn n) ∧
      (∀ n : Nat, cenn n ≠ 79) ∧
      (∀ n : Nat, ∃ k, cenn n = 39 * k + 1) := by
  refine ⟨cenn_zero, cenn_one, cenn_two,
    fun n => cenn_eq_one_iff,
    fun n => cenn_eq_forty_iff,
    cenn_le_forty_or_hundredeighteen_le,
    cenn_ne_seventynine,
    cenn_eq_thirtynine_mul_add_one⟩

end Theorem137
