/- theorem-138: Nat centered tetracontagonal
  boundary.  Centered tetracontagonal numbers
  from scratch by their gap recurrence
  `cen40 0 = 1`,
  `cen40 (n+1) = cen40 n + 40 * (n+1)`
  (1, 41, 121, 241, 401, 601, ...): a centre dot
  ringed by tetracontagonal (40-sided) layers,
  each new layer adding a multiple of forty.
  Values checked independently against the closed
  form `1 + 20 * n * (n+1)`:
  n=0: 1, n=1: 1+40=41, n=2: 1+120=121,
  n=3: 1+240=241, n=4: 1+400=401, n=5: 1+600=601.
  Absence verified at head 62e2b4b in a fresh
  clone: no Theorem138 file and no
  tetracontagonal file.  Distinct from held
  theorem-130 (25-gonal pyramidal), theorem-131
  (centred slot) and theorem-132 (26-gonal
  pyramidal), from landed theorem-133 (centred
  36-gonal), theorem-134 (27-gonal pyramidal),
  theorem-135 (centred 37-gonal), theorem-136
  (centred 38-gonal) and theorem-137 (centred
  39-gonal): here growth is quadratic
  with constant second difference exactly 40,
  filling the missing forty-sided centered
  case in the alternating series.
  Pinned: every value at least 1 and at least
  `40n+1`, strict steps everywhere, monotonicity,
  exact gap `40 * (n+1)`, gaps strictly increasing
  by exactly 40, every value `= 40k+1` for some k
  (hence never a multiple of 40 and never
  `40k+2`), 1 hit exactly at index 0, 41 hit
  exactly at index 1, the whole band 42..120
  skipped (81 is `40*2+1` yet still never hit),
  not additive, no constant step, unbounded
  values and gaps.
  Boundary: the `40k+1` invariant is necessary but
  not sufficient -- 81 passes it and is still
  skipped because the gap jumps straight from 41
  to 121.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem138

/-- Centered tetracontagonal numbers from
    scratch: seed 1, then each layer adds
    forty times the layer index. -/
def cen40 : Nat -> Nat
  | 0 => 1
  | n + 1 => cen40 n + 40 * (n + 1)

theorem cen40_zero : cen40 0 = 1 := rfl
theorem cen40_one : cen40 1 = 41 := rfl
theorem cen40_two : cen40 2 = 121 := rfl
theorem cen40_three : cen40 3 = 241 := rfl
theorem cen40_four : cen40 4 = 401 := rfl
theorem cen40_five : cen40 5 = 601 := rfl

theorem cen40_succ (n : Nat) :
    cen40 (n + 1) = cen40 n + 40 * (n + 1) := rfl

/-- Exact gap: each step adds exactly
    `40 * (n+1)`. -/
theorem cen40_gap (n : Nat) :
    cen40 (n + 1) - cen40 n = 40 * (n + 1) := by
  rw [cen40_succ]; omega

/-- Every step adds at least 40. -/
theorem cen40_add_forty_le_succ (n : Nat) :
    cen40 n + 40 <= cen40 (n + 1) := by
  rw [cen40_succ]; omega

/-- Every step is strict. -/
theorem cen40_strict_step (n : Nat) :
    cen40 n < cen40 (n + 1) := by
  have h := cen40_add_forty_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cen40_mono_step (n : Nat) :
    cen40 n <= cen40 (n + 1) := by
  have h := cen40_strict_step n; omega

/-- Gaps strictly increase, by exactly 40 each
    layer: constant second difference 40. -/
theorem cen40_gap_succ (n : Nat) :
    cen40 (n + 2) - cen40 (n + 1) =
      (cen40 (n + 1) - cen40 n) + 40 := by
  have h1 : cen40 (n + 1) =
      cen40 n + 40 * (n + 1) := cen40_succ n
  have h2 : cen40 (n + 2) =
      cen40 (n + 1) + 40 * (n + 2) :=
    cen40_succ (n + 1)
  omega

/-- Linear lower bound: at least `40n+1`, tight
    at the first two indices. -/
theorem forty_mul_add_one_le_cen40 (n : Nat) :
    40 * n + 1 <= cen40 n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cen40_succ]
    show 40 * (n + 1) + 1 <= cen40 n + 40 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cen40 (n : Nat) :
    1 <= cen40 n := by
  have h := forty_mul_add_one_le_cen40 n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cen40_mono {m n : Nat} (h : m <= n) :
    cen40 m <= cen40 n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cen40_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `40k+1` invariant: every value is
    forty times something plus one. -/
theorem cen40_eq_forty_mul_add_one (n : Nat) :
    ∃ k, cen40 n = 40 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cen40_succ, hk]; omega⟩

/-- No value is a multiple of 40, and none is
    `40k+2`: the invariant excludes both residue
    classes. -/
theorem cen40_not_multiple_or_two (n : Nat) :
    (∀ k, cen40 n ≠ 40 * k) ∧
      (∀ k, cen40 n ≠ 40 * k + 2) := by
  obtain ⟨k, hk⟩ := cen40_eq_forty_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cen40_eq_one_iff {n : Nat} :
    cen40 n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := forty_mul_add_one_le_cen40 n
      omega
  · rintro rfl; rfl

/-- 41 is hit exactly at index 1. -/
theorem cen40_eq_fortyone_iff {n : Nat} :
    cen40 n = 41 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cen40_zero] at h; omega
      · omega
    · have hge : cen40 2 <= cen40 n :=
        cen40_mono (by omega)
      rw [cen40_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 42..120 is skipped entirely: every
    value is at most 41 or at least 121. -/
theorem cen40_le_fortyone_or_hundredtwentyone_le
    (n : Nat) :
    cen40 n <= 41 ∨ 121 <= cen40 n := by
  by_cases hn : n <= 1
  · left
    have hle : cen40 n <= cen40 1 := cen40_mono hn
    rw [cen40_one] at hle
    exact hle
  · right
    have hge : cen40 2 <= cen40 n := cen40_mono (by omega)
    rw [cen40_two] at hge
    exact hge

/-- Boundary witness: 81 satisfies the `40k+1`
    invariant (`81 = 40*2+1`) yet is never hit,
    so the invariant is necessary but not
    sufficient. -/
theorem cen40_ne_eightyone (n : Nat) :
    cen40 n ≠ 81 := by
  rcases cen40_le_fortyone_or_hundredtwentyone_le n with
    h | h <;> omega

/-- Not additive: `cen40 2 ≠ cen40 1 + cen40 1`
    (121 against 82), and no constant step: the
    first two gaps differ. -/
theorem cen40_not_additive_no_constant_step :
    cen40 2 ≠ cen40 1 + cen40 1 ∧
    cen40 1 - cen40 0 ≠ cen40 2 - cen40 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the
    bound. -/
theorem cen40_unbounded (bound : Nat) :
    ∃ n, bound < cen40 n := by
  exact ⟨bound, by
    have h := forty_mul_add_one_le_cen40 bound
    omega⟩

/-- Unbounded gaps: past any bound some layer
    adds more than that bound. -/
theorem cen40_gap_unbounded (bound : Nat) :
    ∃ n, bound < cen40 (n + 1) - cen40 n := by
  exact ⟨bound, by rw [cen40_gap]; omega⟩

/-- Boundary: 1 and 41 are hit exactly at indices
    0 and 1, the band 42..120 is skipped, and 81
    passes the `40k+1` invariant yet is never
    hit. -/
theorem boundary :
    cen40 0 = 1 ∧ cen40 1 = 41 ∧ cen40 2 = 121 ∧
      (∀ n : Nat, cen40 n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cen40 n = 41 ↔ n = 1) ∧
      (∀ n : Nat, cen40 n <= 41 ∨ 121 <= cen40 n) ∧
      (∀ n : Nat, cen40 n ≠ 81) ∧
      (∀ n : Nat, ∃ k, cen40 n = 40 * k + 1) := by
  refine ⟨cen40_zero, cen40_one, cen40_two,
    fun n => cen40_eq_one_iff,
    fun n => cen40_eq_fortyone_iff,
    cen40_le_fortyone_or_hundredtwentyone_le,
    cen40_ne_eightyone,
    cen40_eq_forty_mul_add_one⟩

end Theorem138
