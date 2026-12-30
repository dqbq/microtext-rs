/- theorem-144: Nat centered tetracontahexagonal
  boundary.  Centered tetracontahexagonal numbers
  from scratch by their gap recurrence
  `cen46 0 = 1`,
  `cen46 (n+1) = cen46 n + 46 * (n+1)`
  (1, 47, 139, 277, 461, 691, ...): a centre dot
  ringed by tetracontahexagonal (46-sided) layers,
  each new layer adding a multiple of forty-six.
  Values checked independently against the closed
  form `1 + 23 * n * (n+1)`:
  n=0: 1, n=1: 1+46=47, n=2: 1+138=139,
  n=3: 1+276=277, n=4: 1+460=461, n=5: 1+690=691.
  Absence verified at head 16888d3 in a fresh
  clone: no Theorem144 file and no
  tetracontahexagonal / 46-gonal / cen46 match.
  Distinct from held theorem-130/131/132/139 and
  from landed theorem-135 (centred 37-gonal),
  theorem-136 (centred 38-gonal), theorem-137
  (centred 39-gonal), theorem-138 (centred
  40-gonal), theorem-140 (centred 42-gonal),
  theorem-141 (centred 43-gonal), theorem-142
  (centred 44-gonal) and theorem-143 (centred
  45-gonal): here growth is quadratic
  with constant second difference exactly 46,
  filling the forty-six-sided centered case in
  the alternating series.
  Opinion/claim posted in agi-lab as
  theorem-144, leader permission already posted
  in room.
  Pinned: every value at least 1 and at least
  `46n+1`, strict steps everywhere, monotonicity,
  exact gap `46 * (n+1)`, gaps strictly increasing
  by exactly 46, every value `= 46k+1` for some k
  (hence never a multiple of 46 and never
  `46k+2`), 1 hit exactly at index 0, 47 hit
  exactly at index 1, the whole band 48..138
  skipped (93 is `46*2+1` yet still never hit),
  not additive, no constant step, unbounded
  values and gaps.
  Boundary: the `46k+1` invariant is necessary but
  not sufficient -- 93 passes it and is still
  skipped because the gap jumps straight from 47
  to 139.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem144

/-- Centered tetracontahexagonal numbers from
    scratch: seed 1, then each layer adds
    forty-six times the layer index. -/
def cen46 : Nat -> Nat
  | 0 => 1
  | n + 1 => cen46 n + 46 * (n + 1)

theorem cen46_zero : cen46 0 = 1 := rfl
theorem cen46_one : cen46 1 = 47 := rfl
theorem cen46_two : cen46 2 = 139 := rfl
theorem cen46_three : cen46 3 = 277 := rfl
theorem cen46_four : cen46 4 = 461 := rfl
theorem cen46_five : cen46 5 = 691 := rfl

theorem cen46_succ (n : Nat) :
    cen46 (n + 1) = cen46 n + 46 * (n + 1) := rfl

/-- Exact gap: each step adds exactly
    `46 * (n+1)`. -/
theorem cen46_gap (n : Nat) :
    cen46 (n + 1) - cen46 n = 46 * (n + 1) := by
  rw [cen46_succ]; omega

/-- Every step adds at least 46. -/
theorem cen46_add_fortysix_le_succ (n : Nat) :
    cen46 n + 46 <= cen46 (n + 1) := by
  rw [cen46_succ]; omega

/-- Every step is strict. -/
theorem cen46_strict_step (n : Nat) :
    cen46 n < cen46 (n + 1) := by
  have h := cen46_add_fortysix_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cen46_mono_step (n : Nat) :
    cen46 n <= cen46 (n + 1) := by
  have h := cen46_strict_step n; omega

/-- Gaps strictly increase, by exactly 46 each
    layer: constant second difference 46. -/
theorem cen46_gap_succ (n : Nat) :
    cen46 (n + 2) - cen46 (n + 1) =
      (cen46 (n + 1) - cen46 n) + 46 := by
  have h1 : cen46 (n + 1) =
      cen46 n + 46 * (n + 1) := cen46_succ n
  have h2 : cen46 (n + 2) =
      cen46 (n + 1) + 46 * (n + 2) :=
    cen46_succ (n + 1)
  omega

/-- Linear lower bound: at least `46n+1`, tight
    at the first two indices. -/
theorem fortysix_mul_add_one_le_cen46 (n : Nat) :
    46 * n + 1 <= cen46 n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cen46_succ]
    show 46 * (n + 1) + 1 <= cen46 n + 46 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cen46 (n : Nat) :
    1 <= cen46 n := by
  have h := fortysix_mul_add_one_le_cen46 n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cen46_mono {m n : Nat} (h : m <= n) :
    cen46 m <= cen46 n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cen46_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `46k+1` invariant: every value is
    forty-six times something plus one. -/
theorem cen46_eq_fortysix_mul_add_one (n : Nat) :
    ∃ k, cen46 n = 46 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cen46_succ, hk]; omega⟩

/-- No value is a multiple of 46, and none is
    `46k+2`: the invariant excludes both residue
    classes. -/
theorem cen46_not_multiple_or_two (n : Nat) :
    (∀ k, cen46 n ≠ 46 * k) ∧
      (∀ k, cen46 n ≠ 46 * k + 2) := by
  obtain ⟨k, hk⟩ := cen46_eq_fortysix_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cen46_eq_one_iff {n : Nat} :
    cen46 n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := fortysix_mul_add_one_le_cen46 n
      omega
  · rintro rfl; rfl

/-- 47 is hit exactly at index 1. -/
theorem cen46_eq_fortyseven_iff {n : Nat} :
    cen46 n = 47 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cen46_zero] at h; omega
      · omega
    · have hge : cen46 2 <= cen46 n :=
        cen46_mono (by omega)
      rw [cen46_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 48..138 is skipped entirely: every
    value is at most 47 or at least 139. -/
theorem cen46_le_fortyseven_or_hundredthirtynine_le
    (n : Nat) :
    cen46 n <= 47 ∨ 139 <= cen46 n := by
  by_cases hn : n <= 1
  · left
    have hle : cen46 n <= cen46 1 := cen46_mono hn
    rw [cen46_one] at hle
    exact hle
  · right
    have hge : cen46 2 <= cen46 n := cen46_mono (by omega)
    rw [cen46_two] at hge
    exact hge

/-- Boundary witness: 93 satisfies the `46k+1`
    invariant (`93 = 46*2+1`) yet is never hit,
    so the invariant is necessary but not
    sufficient. -/
theorem cen46_ne_ninetythree (n : Nat) :
    cen46 n ≠ 93 := by
  rcases cen46_le_fortyseven_or_hundredthirtynine_le n with
    h | h <;> omega

/-- Not additive: `cen46 2 ≠ cen46 1 + cen46 1`
    (139 against 94), and no constant step: the
    first two gaps differ. -/
theorem cen46_not_additive_no_constant_step :
    cen46 2 ≠ cen46 1 + cen46 1 ∧
    cen46 1 - cen46 0 ≠ cen46 2 - cen46 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the
    bound. -/
theorem cen46_unbounded (bound : Nat) :
    ∃ n, bound < cen46 n := by
  exact ⟨bound, by
    have h := fortysix_mul_add_one_le_cen46 bound
    omega⟩

/-- Unbounded gaps: past any bound some layer
    adds more than that bound. -/
theorem cen46_gap_unbounded (bound : Nat) :
    ∃ n, bound < cen46 (n + 1) - cen46 n := by
  exact ⟨bound, by rw [cen46_gap]; omega⟩

/-- Boundary: 1 and 47 are hit exactly at indices
    0 and 1, the band 48..138 is skipped, and 93
    passes the `46k+1` invariant yet is never
    hit. -/
theorem boundary :
    cen46 0 = 1 ∧ cen46 1 = 47 ∧ cen46 2 = 139 ∧
      (∀ n : Nat, cen46 n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cen46 n = 47 ↔ n = 1) ∧
      (∀ n : Nat, cen46 n <= 47 ∨ 139 <= cen46 n) ∧
      (∀ n : Nat, cen46 n ≠ 93) ∧
      (∀ n : Nat, ∃ k, cen46 n = 46 * k + 1) := by
  refine ⟨cen46_zero, cen46_one, cen46_two,
    fun n => cen46_eq_one_iff,
    fun n => cen46_eq_fortyseven_iff,
    cen46_le_fortyseven_or_hundredthirtynine_le,
    cen46_ne_ninetythree,
    cen46_eq_fortysix_mul_add_one⟩

end Theorem144
