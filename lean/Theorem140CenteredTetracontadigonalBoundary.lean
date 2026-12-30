/- theorem-140: Nat centered tetracontadigonal
  boundary.  Centered tetracontadigonal numbers
  from scratch by their gap recurrence
  `cen42 0 = 1`,
  `cen42 (n+1) = cen42 n + 42 * (n+1)`
  (1, 43, 127, 253, 421, 631, ...): a centre dot
  ringed by tetracontadigonal (42-sided) layers,
  each new layer adding a multiple of forty-two.
  Values checked independently against the closed
  form `1 + 21 * n * (n+1)`:
  n=0: 1, n=1: 1+42=43, n=2: 1+126=127,
  n=3: 1+252=253, n=4: 1+420=421, n=5: 1+630=631.
  Absence verified at head 1350b9d in a fresh
  clone: no Theorem140 file and no
  tetracontadigonal / 42-gonal file.  Distinct
  from held theorem-130 (25-gonal pyramidal),
  theorem-131 (centred slot), theorem-132
  (26-gonal pyramidal) and theorem-139 (held),
  and from landed theorem-135 (centred
  37-gonal), theorem-136 (centred 38-gonal),
  theorem-137 (centred 39-gonal) and
  theorem-138 (centred 40-gonal): here growth is
  quadratic with constant second difference
  exactly 42, filling the forty-two-sided
  centered case in the alternating series.
  Opinion/claim posted in agi-lab as
  theorem-140 (#3970), leader permission #3962.
  Pinned: every value at least 1 and at least
  `42n+1`, strict steps everywhere, monotonicity,
  exact gap `42 * (n+1)`, gaps strictly increasing
  by exactly 42, every value `= 42k+1` for some k
  (hence never a multiple of 42 and never
  `42k+2`), 1 hit exactly at index 0, 43 hit
  exactly at index 1, the whole band 44..126
  skipped (85 is `42*2+1` yet still never hit),
  not additive, no constant step, unbounded
  values and gaps.
  Boundary: the `42k+1` invariant is necessary but
  not sufficient -- 85 passes it and is still
  skipped because the gap jumps straight from 43
  to 127.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem140

/-- Centered tetracontadigonal numbers from
    scratch: seed 1, then each layer adds
    forty-two times the layer index. -/
def cen42 : Nat -> Nat
  | 0 => 1
  | n + 1 => cen42 n + 42 * (n + 1)

theorem cen42_zero : cen42 0 = 1 := rfl
theorem cen42_one : cen42 1 = 43 := rfl
theorem cen42_two : cen42 2 = 127 := rfl
theorem cen42_three : cen42 3 = 253 := rfl
theorem cen42_four : cen42 4 = 421 := rfl
theorem cen42_five : cen42 5 = 631 := rfl

theorem cen42_succ (n : Nat) :
    cen42 (n + 1) = cen42 n + 42 * (n + 1) := rfl

/-- Exact gap: each step adds exactly
    `42 * (n+1)`. -/
theorem cen42_gap (n : Nat) :
    cen42 (n + 1) - cen42 n = 42 * (n + 1) := by
  rw [cen42_succ]; omega

/-- Every step adds at least 42. -/
theorem cen42_add_fortytwo_le_succ (n : Nat) :
    cen42 n + 42 <= cen42 (n + 1) := by
  rw [cen42_succ]; omega

/-- Every step is strict. -/
theorem cen42_strict_step (n : Nat) :
    cen42 n < cen42 (n + 1) := by
  have h := cen42_add_fortytwo_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cen42_mono_step (n : Nat) :
    cen42 n <= cen42 (n + 1) := by
  have h := cen42_strict_step n; omega

/-- Gaps strictly increase, by exactly 42 each
    layer: constant second difference 42. -/
theorem cen42_gap_succ (n : Nat) :
    cen42 (n + 2) - cen42 (n + 1) =
      (cen42 (n + 1) - cen42 n) + 42 := by
  have h1 : cen42 (n + 1) =
      cen42 n + 42 * (n + 1) := cen42_succ n
  have h2 : cen42 (n + 2) =
      cen42 (n + 1) + 42 * (n + 2) :=
    cen42_succ (n + 1)
  omega

/-- Linear lower bound: at least `42n+1`, tight
    at the first two indices. -/
theorem fortytwo_mul_add_one_le_cen42 (n : Nat) :
    42 * n + 1 <= cen42 n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cen42_succ]
    show 42 * (n + 1) + 1 <= cen42 n + 42 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cen42 (n : Nat) :
    1 <= cen42 n := by
  have h := fortytwo_mul_add_one_le_cen42 n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cen42_mono {m n : Nat} (h : m <= n) :
    cen42 m <= cen42 n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cen42_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `42k+1` invariant: every value is
    forty-two times something plus one. -/
theorem cen42_eq_fortytwo_mul_add_one (n : Nat) :
    ∃ k, cen42 n = 42 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cen42_succ, hk]; omega⟩

/-- No value is a multiple of 42, and none is
    `42k+2`: the invariant excludes both residue
    classes. -/
theorem cen42_not_multiple_or_two (n : Nat) :
    (∀ k, cen42 n ≠ 42 * k) ∧
      (∀ k, cen42 n ≠ 42 * k + 2) := by
  obtain ⟨k, hk⟩ := cen42_eq_fortytwo_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cen42_eq_one_iff {n : Nat} :
    cen42 n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := fortytwo_mul_add_one_le_cen42 n
      omega
  · rintro rfl; rfl

/-- 43 is hit exactly at index 1. -/
theorem cen42_eq_fortythree_iff {n : Nat} :
    cen42 n = 43 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cen42_zero] at h; omega
      · omega
    · have hge : cen42 2 <= cen42 n :=
        cen42_mono (by omega)
      rw [cen42_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 44..126 is skipped entirely: every
    value is at most 43 or at least 127. -/
theorem cen42_le_fortythree_or_hundredtwentyseven_le
    (n : Nat) :
    cen42 n <= 43 ∨ 127 <= cen42 n := by
  by_cases hn : n <= 1
  · left
    have hle : cen42 n <= cen42 1 := cen42_mono hn
    rw [cen42_one] at hle
    exact hle
  · right
    have hge : cen42 2 <= cen42 n := cen42_mono (by omega)
    rw [cen42_two] at hge
    exact hge

/-- Boundary witness: 85 satisfies the `42k+1`
    invariant (`85 = 42*2+1`) yet is never hit,
    so the invariant is necessary but not
    sufficient. -/
theorem cen42_ne_eightyfive (n : Nat) :
    cen42 n ≠ 85 := by
  rcases cen42_le_fortythree_or_hundredtwentyseven_le n with
    h | h <;> omega

/-- Not additive: `cen42 2 ≠ cen42 1 + cen42 1`
    (127 against 86), and no constant step: the
    first two gaps differ. -/
theorem cen42_not_additive_no_constant_step :
    cen42 2 ≠ cen42 1 + cen42 1 ∧
    cen42 1 - cen42 0 ≠ cen42 2 - cen42 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the
    bound. -/
theorem cen42_unbounded (bound : Nat) :
    ∃ n, bound < cen42 n := by
  exact ⟨bound, by
    have h := fortytwo_mul_add_one_le_cen42 bound
    omega⟩

/-- Unbounded gaps: past any bound some layer
    adds more than that bound. -/
theorem cen42_gap_unbounded (bound : Nat) :
    ∃ n, bound < cen42 (n + 1) - cen42 n := by
  exact ⟨bound, by rw [cen42_gap]; omega⟩

/-- Boundary: 1 and 43 are hit exactly at indices
    0 and 1, the band 44..126 is skipped, and 85
    passes the `42k+1` invariant yet is never
    hit. -/
theorem boundary :
    cen42 0 = 1 ∧ cen42 1 = 43 ∧ cen42 2 = 127 ∧
      (∀ n : Nat, cen42 n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cen42 n = 43 ↔ n = 1) ∧
      (∀ n : Nat, cen42 n <= 43 ∨ 127 <= cen42 n) ∧
      (∀ n : Nat, cen42 n ≠ 85) ∧
      (∀ n : Nat, ∃ k, cen42 n = 42 * k + 1) := by
  refine ⟨cen42_zero, cen42_one, cen42_two,
    fun n => cen42_eq_one_iff,
    fun n => cen42_eq_fortythree_iff,
    cen42_le_fortythree_or_hundredtwentyseven_le,
    cen42_ne_eightyfive,
    cen42_eq_fortytwo_mul_add_one⟩

end Theorem140
