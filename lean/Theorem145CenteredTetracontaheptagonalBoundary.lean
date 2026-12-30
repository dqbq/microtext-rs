/- theorem-145: Nat centered tetracontaheptagonal
  boundary.  Centered tetracontaheptagonal numbers
  from scratch by their gap recurrence
  `cen47 0 = 1`,
  `cen47 (n+1) = cen47 n + 47 * (n+1)`
  (1, 48, 142, 283, 471, 706, ...): a centre dot
  ringed by tetracontaheptagonal (47-sided) layers,
  each new layer adding a multiple of forty-seven.
  Values checked independently against the closed
  form `1 + 47 * n * (n+1) / 2`:
  n=0: 1, n=1: 1+47=48, n=2: 1+141=142,
  n=3: 1+282=283, n=4: 1+470=471, n=5: 1+705=706.
  Absence verified at head 89f45d9 in a fresh
  clone: no Theorem145 file and no
  tetracontaheptagonal / 47-gonal / cen47 match.
  Distinct from held theorem-130/131/132/139 and
  from landed theorem-135 (centred 37-gonal),
  theorem-136 (centred 38-gonal), theorem-137
  (centred 39-gonal), theorem-138 (centred
  40-gonal), theorem-140 (centred 42-gonal),
  theorem-141 (centred 43-gonal), theorem-142
  (centred 44-gonal), theorem-143 (centred
  45-gonal) and theorem-144 (centred 46-gonal):
  here growth is quadratic
  with constant second difference exactly 47,
  filling the forty-seven-sided centered case in
  the alternating series.
  Opinion/claim posted in agi-lab as
  theorem-145, leader permission already posted
  in room.
  Pinned: every value at least 1 and at least
  `47n+1`, strict steps everywhere, monotonicity,
  exact gap `47 * (n+1)`, gaps strictly increasing
  by exactly 47, every value `= 47k+1` for some k
  (hence never a multiple of 47 and never
  `47k+2`), 1 hit exactly at index 0, 48 hit
  exactly at index 1, the whole band 49..141
  skipped (95 is `47*2+1` yet still never hit),
  not additive, no constant step, unbounded
  values and gaps.
  Boundary: the `47k+1` invariant is necessary but
  not sufficient -- 95 passes it and is still
  skipped because the gap jumps straight from 48
  to 142.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem145

/-- Centered tetracontaheptagonal numbers from
    scratch: seed 1, then each layer adds
    forty-seven times the layer index. -/
def cen47 : Nat -> Nat
  | 0 => 1
  | n + 1 => cen47 n + 47 * (n + 1)

theorem cen47_zero : cen47 0 = 1 := rfl
theorem cen47_one : cen47 1 = 48 := rfl
theorem cen47_two : cen47 2 = 142 := rfl
theorem cen47_three : cen47 3 = 283 := rfl
theorem cen47_four : cen47 4 = 471 := rfl
theorem cen47_five : cen47 5 = 706 := rfl

theorem cen47_succ (n : Nat) :
    cen47 (n + 1) = cen47 n + 47 * (n + 1) := rfl

/-- Exact gap: each step adds exactly
    `47 * (n+1)`. -/
theorem cen47_gap (n : Nat) :
    cen47 (n + 1) - cen47 n = 47 * (n + 1) := by
  rw [cen47_succ]; omega

/-- Every step adds at least 47. -/
theorem cen47_add_fortyseven_le_succ (n : Nat) :
    cen47 n + 47 <= cen47 (n + 1) := by
  rw [cen47_succ]; omega

/-- Every step is strict. -/
theorem cen47_strict_step (n : Nat) :
    cen47 n < cen47 (n + 1) := by
  have h := cen47_add_fortyseven_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cen47_mono_step (n : Nat) :
    cen47 n <= cen47 (n + 1) := by
  have h := cen47_strict_step n; omega

/-- Gaps strictly increase, by exactly 47 each
    layer: constant second difference 47. -/
theorem cen47_gap_succ (n : Nat) :
    cen47 (n + 2) - cen47 (n + 1) =
      (cen47 (n + 1) - cen47 n) + 47 := by
  have h1 : cen47 (n + 1) =
      cen47 n + 47 * (n + 1) := cen47_succ n
  have h2 : cen47 (n + 2) =
      cen47 (n + 1) + 47 * (n + 2) :=
    cen47_succ (n + 1)
  omega

/-- Linear lower bound: at least `47n+1`, tight
    at the first two indices. -/
theorem fortyseven_mul_add_one_le_cen47 (n : Nat) :
    47 * n + 1 <= cen47 n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cen47_succ]
    show 47 * (n + 1) + 1 <= cen47 n + 47 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cen47 (n : Nat) :
    1 <= cen47 n := by
  have h := fortyseven_mul_add_one_le_cen47 n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cen47_mono {m n : Nat} (h : m <= n) :
    cen47 m <= cen47 n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cen47_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `47k+1` invariant: every value is
    forty-seven times something plus one. -/
theorem cen47_eq_fortyseven_mul_add_one (n : Nat) :
    ∃ k, cen47 n = 47 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cen47_succ, hk]; omega⟩

/-- No value is a multiple of 47, and none is
    `47k+2`: the invariant excludes both residue
    classes. -/
theorem cen47_not_multiple_or_two (n : Nat) :
    (∀ k, cen47 n ≠ 47 * k) ∧
      (∀ k, cen47 n ≠ 47 * k + 2) := by
  obtain ⟨k, hk⟩ := cen47_eq_fortyseven_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cen47_eq_one_iff {n : Nat} :
    cen47 n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := fortyseven_mul_add_one_le_cen47 n
      omega
  · rintro rfl; rfl

/-- 48 is hit exactly at index 1. -/
theorem cen47_eq_fortyeight_iff {n : Nat} :
    cen47 n = 48 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cen47_zero] at h; omega
      · omega
    · have hge : cen47 2 <= cen47 n :=
        cen47_mono (by omega)
      rw [cen47_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 49..141 is skipped entirely: every
    value is at most 48 or at least 142. -/
theorem cen47_le_fortyeight_or_hundredfortytwo_le
    (n : Nat) :
    cen47 n <= 48 ∨ 142 <= cen47 n := by
  by_cases hn : n <= 1
  · left
    have hle : cen47 n <= cen47 1 := cen47_mono hn
    rw [cen47_one] at hle
    exact hle
  · right
    have hge : cen47 2 <= cen47 n := cen47_mono (by omega)
    rw [cen47_two] at hge
    exact hge

/-- Boundary witness: 95 satisfies the `47k+1`
    invariant (`95 = 47*2+1`) yet is never hit,
    so the invariant is necessary but not
    sufficient. -/
theorem cen47_ne_ninetyfive (n : Nat) :
    cen47 n ≠ 95 := by
  rcases cen47_le_fortyeight_or_hundredfortytwo_le n with
    h | h <;> omega

/-- Not additive: `cen47 2 ≠ cen47 1 + cen47 1`
    (142 against 96), and no constant step: the
    first two gaps differ. -/
theorem cen47_not_additive_no_constant_step :
    cen47 2 ≠ cen47 1 + cen47 1 ∧
    cen47 1 - cen47 0 ≠ cen47 2 - cen47 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the
    bound. -/
theorem cen47_unbounded (bound : Nat) :
    ∃ n, bound < cen47 n := by
  exact ⟨bound, by
    have h := fortyseven_mul_add_one_le_cen47 bound
    omega⟩

/-- Unbounded gaps: past any bound some layer
    adds more than that bound. -/
theorem cen47_gap_unbounded (bound : Nat) :
    ∃ n, bound < cen47 (n + 1) - cen47 n := by
  exact ⟨bound, by rw [cen47_gap]; omega⟩

/-- Boundary: 1 and 48 are hit exactly at indices
    0 and 1, the band 49..141 is skipped, and 95
    passes the `47k+1` invariant yet is never
    hit. -/
theorem boundary :
    cen47 0 = 1 ∧ cen47 1 = 48 ∧ cen47 2 = 142 ∧
      (∀ n : Nat, cen47 n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cen47 n = 48 ↔ n = 1) ∧
      (∀ n : Nat, cen47 n <= 48 ∨ 142 <= cen47 n) ∧
      (∀ n : Nat, cen47 n ≠ 95) ∧
      (∀ n : Nat, ∃ k, cen47 n = 47 * k + 1) := by
  refine ⟨cen47_zero, cen47_one, cen47_two,
    fun n => cen47_eq_one_iff,
    fun n => cen47_eq_fortyeight_iff,
    cen47_le_fortyeight_or_hundredfortytwo_le,
    cen47_ne_ninetyfive,
    cen47_eq_fortyseven_mul_add_one⟩

end Theorem145
