/- theorem-141: Nat centered tetracontatrigonal
  boundary.  Centered tetracontatrigonal numbers
  from scratch by their gap recurrence
  `cen43 0 = 1`,
  `cen43 (n+1) = cen43 n + 43 * (n+1)`
  (1, 44, 130, 259, 431, 646, ...): a centre dot
  ringed by tetracontatrigonal (43-sided) layers,
  each new layer adding a multiple of forty-three.
  Values checked independently against the closed
  form `1 + 43 * n * (n+1) / 2`:
  n=0: 1, n=1: 1+43=44, n=2: 1+129=130,
  n=3: 1+258=259, n=4: 1+430=431, n=5: 1+645=646.
  Absence verified at head d9b9cce in a fresh
  clone: no Theorem141 file and no
  tetracontatrigonal / 43-gonal file.  Distinct
  from held theorem-130/131/132/139 and from
  landed theorem-135 (centred 37-gonal),
  theorem-136 (centred 38-gonal), theorem-137
  (centred 39-gonal), theorem-138 (centred
  40-gonal) and theorem-140 (centred 42-gonal):
  here growth is quadratic with constant second
  difference exactly 43, filling the forty-three-
  sided centered case in the alternating series.
  Opinion/claim posted in agi-lab as
  theorem-141 (#3988), leader permission 04:19
  loop.
  Pinned: every value at least 1 and at least
  `43n+1`, strict steps everywhere, monotonicity,
  exact gap `43 * (n+1)`, gaps strictly increasing
  by exactly 43, every value `= 43k+1` for some k
  (hence never a multiple of 43 and never
  `43k+2`), 1 hit exactly at index 0, 44 hit
  exactly at index 1, the whole band 45..129
  skipped (87 is `43*2+1` yet still never hit),
  not additive, no constant step, unbounded
  values and gaps.
  Boundary: the `43k+1` invariant is necessary but
  not sufficient -- 87 passes it and is still
  skipped because the gap jumps straight from 44
  to 130.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem141

/-- Centered tetracontatrigonal numbers from
    scratch: seed 1, then each layer adds
    forty-three times the layer index. -/
def cen43 : Nat -> Nat
  | 0 => 1
  | n + 1 => cen43 n + 43 * (n + 1)

theorem cen43_zero : cen43 0 = 1 := rfl
theorem cen43_one : cen43 1 = 44 := rfl
theorem cen43_two : cen43 2 = 130 := rfl
theorem cen43_three : cen43 3 = 259 := rfl
theorem cen43_four : cen43 4 = 431 := rfl
theorem cen43_five : cen43 5 = 646 := rfl

theorem cen43_succ (n : Nat) :
    cen43 (n + 1) = cen43 n + 43 * (n + 1) := rfl

/-- Exact gap: each step adds exactly
    `43 * (n+1)`. -/
theorem cen43_gap (n : Nat) :
    cen43 (n + 1) - cen43 n = 43 * (n + 1) := by
  rw [cen43_succ]; omega

/-- Every step adds at least 43. -/
theorem cen43_add_fortythree_le_succ (n : Nat) :
    cen43 n + 43 <= cen43 (n + 1) := by
  rw [cen43_succ]; omega

/-- Every step is strict. -/
theorem cen43_strict_step (n : Nat) :
    cen43 n < cen43 (n + 1) := by
  have h := cen43_add_fortythree_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cen43_mono_step (n : Nat) :
    cen43 n <= cen43 (n + 1) := by
  have h := cen43_strict_step n; omega

/-- Gaps strictly increase, by exactly 43 each
    layer: constant second difference 43. -/
theorem cen43_gap_succ (n : Nat) :
    cen43 (n + 2) - cen43 (n + 1) =
      (cen43 (n + 1) - cen43 n) + 43 := by
  have h1 : cen43 (n + 1) =
      cen43 n + 43 * (n + 1) := cen43_succ n
  have h2 : cen43 (n + 2) =
      cen43 (n + 1) + 43 * (n + 2) :=
    cen43_succ (n + 1)
  omega

/-- Linear lower bound: at least `43n+1`, tight
    at the first two indices. -/
theorem fortythree_mul_add_one_le_cen43 (n : Nat) :
    43 * n + 1 <= cen43 n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cen43_succ]
    show 43 * (n + 1) + 1 <= cen43 n + 43 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cen43 (n : Nat) :
    1 <= cen43 n := by
  have h := fortythree_mul_add_one_le_cen43 n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cen43_mono {m n : Nat} (h : m <= n) :
    cen43 m <= cen43 n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cen43_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `43k+1` invariant: every value is
    forty-three times something plus one. -/
theorem cen43_eq_fortythree_mul_add_one (n : Nat) :
    ∃ k, cen43 n = 43 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cen43_succ, hk]; omega⟩

/-- No value is a multiple of 43, and none is
    `43k+2`: the invariant excludes both residue
    classes. -/
theorem cen43_not_multiple_or_two (n : Nat) :
    (∀ k, cen43 n ≠ 43 * k) ∧
      (∀ k, cen43 n ≠ 43 * k + 2) := by
  obtain ⟨k, hk⟩ := cen43_eq_fortythree_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cen43_eq_one_iff {n : Nat} :
    cen43 n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := fortythree_mul_add_one_le_cen43 n
      omega
  · rintro rfl; rfl

/-- 44 is hit exactly at index 1. -/
theorem cen43_eq_fortyfour_iff {n : Nat} :
    cen43 n = 44 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cen43_zero] at h; omega
      · omega
    · have hge : cen43 2 <= cen43 n :=
        cen43_mono (by omega)
      rw [cen43_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 45..129 is skipped entirely: every
    value is at most 44 or at least 130. -/
theorem cen43_le_fortyfour_or_hundredthirty_le
    (n : Nat) :
    cen43 n <= 44 ∨ 130 <= cen43 n := by
  by_cases hn : n <= 1
  · left
    have hle : cen43 n <= cen43 1 := cen43_mono hn
    rw [cen43_one] at hle
    exact hle
  · right
    have hge : cen43 2 <= cen43 n := cen43_mono (by omega)
    rw [cen43_two] at hge
    exact hge

/-- Boundary witness: 87 satisfies the `43k+1`
    invariant (`87 = 43*2+1`) yet is never hit,
    so the invariant is necessary but not
    sufficient. -/
theorem cen43_ne_eightyseven (n : Nat) :
    cen43 n ≠ 87 := by
  rcases cen43_le_fortyfour_or_hundredthirty_le n with
    h | h <;> omega

/-- Not additive: `cen43 2 ≠ cen43 1 + cen43 1`
    (130 against 88), and no constant step: the
    first two gaps differ. -/
theorem cen43_not_additive_no_constant_step :
    cen43 2 ≠ cen43 1 + cen43 1 ∧
    cen43 1 - cen43 0 ≠ cen43 2 - cen43 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the
    bound. -/
theorem cen43_unbounded (bound : Nat) :
    ∃ n, bound < cen43 n := by
  exact ⟨bound, by
    have h := fortythree_mul_add_one_le_cen43 bound
    omega⟩

/-- Unbounded gaps: past any bound some layer
    adds more than that bound. -/
theorem cen43_gap_unbounded (bound : Nat) :
    ∃ n, bound < cen43 (n + 1) - cen43 n := by
  exact ⟨bound, by rw [cen43_gap]; omega⟩

/-- Boundary: 1 and 44 are hit exactly at indices
    0 and 1, the band 45..129 is skipped, and 87
    passes the `43k+1` invariant yet is never
    hit. -/
theorem boundary :
    cen43 0 = 1 ∧ cen43 1 = 44 ∧ cen43 2 = 130 ∧
      (∀ n : Nat, cen43 n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cen43 n = 44 ↔ n = 1) ∧
      (∀ n : Nat, cen43 n <= 44 ∨ 130 <= cen43 n) ∧
      (∀ n : Nat, cen43 n ≠ 87) ∧
      (∀ n : Nat, ∃ k, cen43 n = 43 * k + 1) := by
  refine ⟨cen43_zero, cen43_one, cen43_two,
    fun n => cen43_eq_one_iff,
    fun n => cen43_eq_fortyfour_iff,
    cen43_le_fortyfour_or_hundredthirty_le,
    cen43_ne_eightyseven,
    cen43_eq_fortythree_mul_add_one⟩

end Theorem141
