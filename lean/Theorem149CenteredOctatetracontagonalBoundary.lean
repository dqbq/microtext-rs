/- theorem-150: Nat centered octatetracontagonal
  boundary, as Theorem149.  Centered
  octatetracontagonal numbers from scratch by
  their gap recurrence
  `cen48 0 = 1`,
  `cen48 (n+1) = cen48 n + 48 * (n+1)`
  (1, 49, 145, 289, 481, 721, ...): a centre dot
  ringed by octatetracontagonal (48-sided)
  layers, each new layer adding a multiple of
  forty-eight.
  Values checked independently against the closed
  form `1 + 24 * n * (n+1)`:
  n=0: 1, n=1: 1+48=49, n=2: 1+144=145,
  n=3: 1+288=289, n=4: 1+480=481,
  n=5: 1+720=721.
  Absence verified at head 0ba7b4a in a fresh
  clone: no Theorem149 file and no
  octatetracontagonal / cen48 match; the only
  Theorem149 mention was Theorem150 leaving this
  centred 48-gonal case open.
  Distinct from landed theorem-135 (centred
  37-gonal), theorem-136 (centred 38-gonal),
  theorem-137 (centred 39-gonal), theorem-138
  (centred 40-gonal), theorem-140 (centred
  42-gonal), theorem-141 (centred 43-gonal),
  theorem-142 (centred 44-gonal), theorem-143
  (centred 45-gonal), theorem-144 (centred
  46-gonal), theorem-145 (centred 47-gonal),
  theorem-147 (derangement), theorem-148
  (telephone) and theorem-150 (Jacobsthal-Lucas):
  here growth is quadratic with constant second
  difference exactly 48, filling the
  forty-eight-sided centered case.
  Opinion/claim posted in agi-lab as
  theorem-150, leader permission already posted
  in room, owner approved clone/push 2026-12-30.
  Pinned: every value at least 1 and at least
  `48n+1`, strict steps everywhere, monotonicity,
  exact gap `48 * (n+1)`, gaps strictly increasing
  by exactly 48, every value `= 48k+1` for some k
  (hence never a multiple of 48 and never
  `48k+2`), 1 hit exactly at index 0, 49 hit
  exactly at index 1, the whole band 50..144
  skipped (97 is `48*2+1` yet still never hit),
  not additive, no constant step, unbounded
  values and gaps.
  Boundary: the `48k+1` invariant is necessary but
  not sufficient -- 97 passes it and is still
  skipped because the gap jumps straight from 49
  to 145.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem149

/-- Centered octatetracontagonal numbers from
    scratch: seed 1, then each layer adds
    forty-eight times the layer index. -/
def cen48 : Nat -> Nat
  | 0 => 1
  | n + 1 => cen48 n + 48 * (n + 1)

theorem cen48_zero : cen48 0 = 1 := rfl
theorem cen48_one : cen48 1 = 49 := rfl
theorem cen48_two : cen48 2 = 145 := rfl
theorem cen48_three : cen48 3 = 289 := rfl
theorem cen48_four : cen48 4 = 481 := rfl
theorem cen48_five : cen48 5 = 721 := rfl

theorem cen48_succ (n : Nat) :
    cen48 (n + 1) = cen48 n + 48 * (n + 1) := rfl

/-- Exact gap: each step adds exactly
    `48 * (n+1)`. -/
theorem cen48_gap (n : Nat) :
    cen48 (n + 1) - cen48 n = 48 * (n + 1) := by
  rw [cen48_succ]; omega

/-- Every step adds at least 48. -/
theorem cen48_add_fortyeight_le_succ (n : Nat) :
    cen48 n + 48 <= cen48 (n + 1) := by
  rw [cen48_succ]; omega

/-- Every step is strict. -/
theorem cen48_strict_step (n : Nat) :
    cen48 n < cen48 (n + 1) := by
  have h := cen48_add_fortyeight_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cen48_mono_step (n : Nat) :
    cen48 n <= cen48 (n + 1) := by
  have h := cen48_strict_step n; omega

/-- Gaps strictly increase, by exactly 48 each
    layer: constant second difference 48. -/
theorem cen48_gap_succ (n : Nat) :
    cen48 (n + 2) - cen48 (n + 1) =
      (cen48 (n + 1) - cen48 n) + 48 := by
  have h1 : cen48 (n + 1) =
      cen48 n + 48 * (n + 1) := cen48_succ n
  have h2 : cen48 (n + 2) =
      cen48 (n + 1) + 48 * (n + 2) :=
    cen48_succ (n + 1)
  omega

/-- Linear lower bound: at least `48n+1`, tight
    at the first two indices. -/
theorem fortyeight_mul_add_one_le_cen48 (n : Nat) :
    48 * n + 1 <= cen48 n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cen48_succ]
    show 48 * (n + 1) + 1 <= cen48 n + 48 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cen48 (n : Nat) :
    1 <= cen48 n := by
  have h := fortyeight_mul_add_one_le_cen48 n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cen48_mono {m n : Nat} (h : m <= n) :
    cen48 m <= cen48 n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cen48_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `48k+1` invariant: every value is
    forty-eight times something plus one. -/
theorem cen48_eq_fortyeight_mul_add_one (n : Nat) :
    ∃ k, cen48 n = 48 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cen48_succ, hk]; omega⟩

/-- No value is a multiple of 48, and none is
    `48k+2`: the invariant excludes both residue
    classes. -/
theorem cen48_not_multiple_or_two (n : Nat) :
    (∀ k, cen48 n ≠ 48 * k) ∧
      (∀ k, cen48 n ≠ 48 * k + 2) := by
  obtain ⟨k, hk⟩ := cen48_eq_fortyeight_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cen48_eq_one_iff {n : Nat} :
    cen48 n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := fortyeight_mul_add_one_le_cen48 n
      omega
  · rintro rfl; rfl

/-- 49 is hit exactly at index 1. -/
theorem cen48_eq_fortynine_iff {n : Nat} :
    cen48 n = 49 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cen48_zero] at h; omega
      · omega
    · have hge : cen48 2 <= cen48 n :=
        cen48_mono (by omega)
      rw [cen48_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 50..144 is skipped entirely: every
    value is at most 49 or at least 145. -/
theorem cen48_le_fortynine_or_hundredfortyfive_le
    (n : Nat) :
    cen48 n <= 49 ∨ 145 <= cen48 n := by
  by_cases hn : n <= 1
  · left
    have hle : cen48 n <= cen48 1 := cen48_mono hn
    rw [cen48_one] at hle
    exact hle
  · right
    have hge : cen48 2 <= cen48 n := cen48_mono (by omega)
    rw [cen48_two] at hge
    exact hge

/-- Boundary witness: 97 satisfies the `48k+1`
    invariant (`97 = 48*2+1`) yet is never hit,
    so the invariant is necessary but not
    sufficient. -/
theorem cen48_ne_ninetyseven (n : Nat) :
    cen48 n ≠ 97 := by
  rcases cen48_le_fortynine_or_hundredfortyfive_le n with
    h | h <;> omega

/-- Not additive: `cen48 2 ≠ cen48 1 + cen48 1`
    (145 against 98), and no constant step: the
    first two gaps differ. -/
theorem cen48_not_additive_no_constant_step :
    cen48 2 ≠ cen48 1 + cen48 1 ∧
    cen48 1 - cen48 0 ≠ cen48 2 - cen48 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the
    bound. -/
theorem cen48_unbounded (bound : Nat) :
    ∃ n, bound < cen48 n := by
  exact ⟨bound, by
    have h := fortyeight_mul_add_one_le_cen48 bound
    omega⟩

/-- Unbounded gaps: past any bound some layer
    adds more than that bound. -/
theorem cen48_gap_unbounded (bound : Nat) :
    ∃ n, bound < cen48 (n + 1) - cen48 n := by
  exact ⟨bound, by rw [cen48_gap]; omega⟩

/-- Boundary: 1 and 49 are hit exactly at indices
    0 and 1, the band 50..144 is skipped, and 97
    passes the `48k+1` invariant yet is never
    hit. -/
theorem boundary :
    cen48 0 = 1 ∧ cen48 1 = 49 ∧ cen48 2 = 145 ∧
      (∀ n : Nat, cen48 n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cen48 n = 49 ↔ n = 1) ∧
      (∀ n : Nat, cen48 n <= 49 ∨ 145 <= cen48 n) ∧
      (∀ n : Nat, cen48 n ≠ 97) ∧
      (∀ n : Nat, ∃ k, cen48 n = 48 * k + 1) := by
  refine ⟨cen48_zero, cen48_one, cen48_two,
    fun n => cen48_eq_one_iff,
    fun n => cen48_eq_fortynine_iff,
    cen48_le_fortynine_or_hundredfortyfive_le,
    cen48_ne_ninetyseven,
    cen48_eq_fortyeight_mul_add_one⟩

end Theorem149
