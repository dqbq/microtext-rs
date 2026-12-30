/- theorem-143: Nat centered tetracontapentagonal
  boundary.  Centered tetracontapentagonal numbers
  from scratch by their gap recurrence
  `cen45 0 = 1`,
  `cen45 (n+1) = cen45 n + 45 * (n+1)`
  (1, 46, 136, 271, 451, 676, ...): a centre dot
  ringed by tetracontapentagonal (45-sided) layers,
  each new layer adding a multiple of forty-five.
  Values checked independently against the closed
  form `1 + 45 * n * (n+1) / 2`:
  n=0: 1, n=1: 1+45=46, n=2: 1+135=136,
  n=3: 1+270=271, n=4: 1+450=451, n=5: 1+675=676.
  Absence verified at head 0f0403c in a fresh
  clone: no Theorem143 file and no
  tetracontapentagonal / 45-gonal / cen45 match.
  Distinct from held theorem-130/131/132/139 and
  from landed theorem-135 (centred 37-gonal),
  theorem-136 (centred 38-gonal), theorem-137
  (centred 39-gonal), theorem-138 (centred
  40-gonal), theorem-140 (centred 42-gonal),
  theorem-141 (centred 43-gonal) and theorem-142
  (centred 44-gonal): here growth is quadratic
  with constant second difference exactly 45,
  filling the forty-five-sided centered case in
  the alternating series.
  Opinion/claim posted in agi-lab as
  theorem-143, leader permission already posted
  in room.
  Pinned: every value at least 1 and at least
  `45n+1`, strict steps everywhere, monotonicity,
  exact gap `45 * (n+1)`, gaps strictly increasing
  by exactly 45, every value `= 45k+1` for some k
  (hence never a multiple of 45 and never
  `45k+2`), 1 hit exactly at index 0, 46 hit
  exactly at index 1, the whole band 47..135
  skipped (91 is `45*2+1` yet still never hit),
  not additive, no constant step, unbounded
  values and gaps.
  Boundary: the `45k+1` invariant is necessary but
  not sufficient -- 91 passes it and is still
  skipped because the gap jumps straight from 46
  to 136.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem143

/-- Centered tetracontapentagonal numbers from
    scratch: seed 1, then each layer adds
    forty-five times the layer index. -/
def cen45 : Nat -> Nat
  | 0 => 1
  | n + 1 => cen45 n + 45 * (n + 1)

theorem cen45_zero : cen45 0 = 1 := rfl
theorem cen45_one : cen45 1 = 46 := rfl
theorem cen45_two : cen45 2 = 136 := rfl
theorem cen45_three : cen45 3 = 271 := rfl
theorem cen45_four : cen45 4 = 451 := rfl
theorem cen45_five : cen45 5 = 676 := rfl

theorem cen45_succ (n : Nat) :
    cen45 (n + 1) = cen45 n + 45 * (n + 1) := rfl

/-- Exact gap: each step adds exactly
    `45 * (n+1)`. -/
theorem cen45_gap (n : Nat) :
    cen45 (n + 1) - cen45 n = 45 * (n + 1) := by
  rw [cen45_succ]; omega

/-- Every step adds at least 45. -/
theorem cen45_add_fortyfive_le_succ (n : Nat) :
    cen45 n + 45 <= cen45 (n + 1) := by
  rw [cen45_succ]; omega

/-- Every step is strict. -/
theorem cen45_strict_step (n : Nat) :
    cen45 n < cen45 (n + 1) := by
  have h := cen45_add_fortyfive_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cen45_mono_step (n : Nat) :
    cen45 n <= cen45 (n + 1) := by
  have h := cen45_strict_step n; omega

/-- Gaps strictly increase, by exactly 45 each
    layer: constant second difference 45. -/
theorem cen45_gap_succ (n : Nat) :
    cen45 (n + 2) - cen45 (n + 1) =
      (cen45 (n + 1) - cen45 n) + 45 := by
  have h1 : cen45 (n + 1) =
      cen45 n + 45 * (n + 1) := cen45_succ n
  have h2 : cen45 (n + 2) =
      cen45 (n + 1) + 45 * (n + 2) :=
    cen45_succ (n + 1)
  omega

/-- Linear lower bound: at least `45n+1`, tight
    at the first two indices. -/
theorem fortyfive_mul_add_one_le_cen45 (n : Nat) :
    45 * n + 1 <= cen45 n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cen45_succ]
    show 45 * (n + 1) + 1 <= cen45 n + 45 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cen45 (n : Nat) :
    1 <= cen45 n := by
  have h := fortyfive_mul_add_one_le_cen45 n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cen45_mono {m n : Nat} (h : m <= n) :
    cen45 m <= cen45 n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cen45_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `45k+1` invariant: every value is
    forty-five times something plus one. -/
theorem cen45_eq_fortyfive_mul_add_one (n : Nat) :
    ∃ k, cen45 n = 45 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cen45_succ, hk]; omega⟩

/-- No value is a multiple of 45, and none is
    `45k+2`: the invariant excludes both residue
    classes. -/
theorem cen45_not_multiple_or_two (n : Nat) :
    (∀ k, cen45 n ≠ 45 * k) ∧
      (∀ k, cen45 n ≠ 45 * k + 2) := by
  obtain ⟨k, hk⟩ := cen45_eq_fortyfive_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cen45_eq_one_iff {n : Nat} :
    cen45 n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := fortyfive_mul_add_one_le_cen45 n
      omega
  · rintro rfl; rfl

/-- 46 is hit exactly at index 1. -/
theorem cen45_eq_fortysix_iff {n : Nat} :
    cen45 n = 46 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cen45_zero] at h; omega
      · omega
    · have hge : cen45 2 <= cen45 n :=
        cen45_mono (by omega)
      rw [cen45_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 47..135 is skipped entirely: every
    value is at most 46 or at least 136. -/
theorem cen45_le_fortysix_or_hundredthirtysix_le
    (n : Nat) :
    cen45 n <= 46 ∨ 136 <= cen45 n := by
  by_cases hn : n <= 1
  · left
    have hle : cen45 n <= cen45 1 := cen45_mono hn
    rw [cen45_one] at hle
    exact hle
  · right
    have hge : cen45 2 <= cen45 n := cen45_mono (by omega)
    rw [cen45_two] at hge
    exact hge

/-- Boundary witness: 91 satisfies the `45k+1`
    invariant (`91 = 45*2+1`) yet is never hit,
    so the invariant is necessary but not
    sufficient. -/
theorem cen45_ne_ninetyone (n : Nat) :
    cen45 n ≠ 91 := by
  rcases cen45_le_fortysix_or_hundredthirtysix_le n with
    h | h <;> omega

/-- Not additive: `cen45 2 ≠ cen45 1 + cen45 1`
    (136 against 92), and no constant step: the
    first two gaps differ. -/
theorem cen45_not_additive_no_constant_step :
    cen45 2 ≠ cen45 1 + cen45 1 ∧
    cen45 1 - cen45 0 ≠ cen45 2 - cen45 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the
    bound. -/
theorem cen45_unbounded (bound : Nat) :
    ∃ n, bound < cen45 n := by
  exact ⟨bound, by
    have h := fortyfive_mul_add_one_le_cen45 bound
    omega⟩

/-- Unbounded gaps: past any bound some layer
    adds more than that bound. -/
theorem cen45_gap_unbounded (bound : Nat) :
    ∃ n, bound < cen45 (n + 1) - cen45 n := by
  exact ⟨bound, by rw [cen45_gap]; omega⟩

/-- Boundary: 1 and 46 are hit exactly at indices
    0 and 1, the band 47..135 is skipped, and 91
    passes the `45k+1` invariant yet is never
    hit. -/
theorem boundary :
    cen45 0 = 1 ∧ cen45 1 = 46 ∧ cen45 2 = 136 ∧
      (∀ n : Nat, cen45 n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cen45 n = 46 ↔ n = 1) ∧
      (∀ n : Nat, cen45 n <= 46 ∨ 136 <= cen45 n) ∧
      (∀ n : Nat, cen45 n ≠ 91) ∧
      (∀ n : Nat, ∃ k, cen45 n = 45 * k + 1) := by
  refine ⟨cen45_zero, cen45_one, cen45_two,
    fun n => cen45_eq_one_iff,
    fun n => cen45_eq_fortysix_iff,
    cen45_le_fortysix_or_hundredthirtysix_le,
    cen45_ne_ninetyone,
    cen45_eq_fortyfive_mul_add_one⟩

end Theorem143
