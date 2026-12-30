/- theorem-108: Nat tetradecagonal pyramidal boundary.
  Tetradecagonal pyramidal numbers from scratch by
  stacking tetradecagonal layers.  The layer itself
  is built by its own recurrence `ted 0 = 0`,
  `ted (n+1) = ted n + (12n+1)` (0, 1, 14, 39, 76,
  125, ...), and the pyramid by `tdp 0 = 0`,
  `tdp (n+1) = tdp n + ted (n+1)` (0, 1, 15, 54, 130,
  255, ...).  Absence verified against the main
  tree at b35b2ed: code search for
  TetradecagonalPyramidal gave 0 hits and the lean/
  listing ends at theorem-106; centered
  tetradecagonal is theorem-89, square pyramidal is
  theorem-90, pentagonal pyramidal is theorem-91,
  hexagonal pyramidal is theorem-94, octagonal
  pyramidal is theorem-96, heptagonal pyramidal is
  theorem-98, decagonal pyramidal is theorem-100,
  hendecagonal pyramidal is theorem-102,
  dodecagonal pyramidal is theorem-104,
  tridecagonal pyramidal is theorem-106, and no
  tetradecagonal pyramidal file exists.  Distinct
  from theorem-106 (tridecagonal layers, second
  difference `11n+12`) and theorem-89 (centered
  tetradecagonal): here each gap is exactly a
  tetradecagonal number and the second difference
  is `12n+13`, congruent to 1 modulo 12, growing
  without bound.  Pinned: exact tetradecagonal gap,
  gaps increasing by exactly `12n+13`, strict
  steps, monotonicity, `n <= tdp n`, 0 hit exactly
  at index 0, 1 exactly at index 1, 15 exactly at
  index 2, the bands 2..14 and 16..53 skipped,
  not additive, no constant step, unbounded
  values and gaps.  Boundary: stacking
  tetradecagonal layers does not make the total
  tetradecagonal -- whole bands are jumped over.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem108

/-- Tetradecagonal numbers from scratch: seed 0, then
    each step adds `12n+1`. -/
def ted : Nat -> Nat
  | 0 => 0
  | n + 1 => ted n + (12 * n + 1)

/-- Tetradecagonal pyramidal numbers from scratch:
    seed 0, then each layer adds the next
    tetradecagonal number. -/
def tdp : Nat -> Nat
  | 0 => 0
  | n + 1 => tdp n + ted (n + 1)

theorem ted_zero : ted 0 = 0 := rfl
theorem ted_one : ted 1 = 1 := rfl
theorem ted_two : ted 2 = 14 := rfl
theorem ted_three : ted 3 = 39 := rfl
theorem ted_four : ted 4 = 76 := rfl
theorem ted_five : ted 5 = 125 := rfl

theorem tdp_zero : tdp 0 = 0 := rfl
theorem tdp_one : tdp 1 = 1 := rfl
theorem tdp_two : tdp 2 = 15 := rfl
theorem tdp_three : tdp 3 = 54 := rfl
theorem tdp_four : tdp 4 = 130 := rfl
theorem tdp_five : tdp 5 = 255 := rfl

theorem ted_succ (n : Nat) :
    ted (n + 1) = ted n + (12 * n + 1) := rfl

theorem tdp_succ (n : Nat) :
    tdp (n + 1) = tdp n + ted (n + 1) := rfl

/-- Every tetradecagonal step adds at least 1. -/
theorem ted_add_one_le_succ (n : Nat) :
    ted n + 1 <= ted (n + 1) := by
  rw [ted_succ]; omega

/-- Linear lower bound for the layer: at least the
    index itself. -/
theorem le_ted (n : Nat) : n <= ted n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := ted_add_one_le_succ n
    omega

/-- A positive layer is positive. -/
theorem ted_pos_succ (n : Nat) :
    0 < ted (n + 1) := by
  have h := le_ted (n + 1)
  omega

/-- Exact gap: each step adds exactly the next
    tetradecagonal number. -/
theorem tdp_gap (n : Nat) :
    tdp (n + 1) - tdp n = ted (n + 1) := by
  rw [tdp_succ]; omega

/-- The gap is tetradecagonal, with the layer index
    as witness. -/
theorem tdp_gap_is_tetradecagonal (n : Nat) :
    ∃ k, tdp (n + 1) - tdp n = ted k :=
  ⟨n + 1, tdp_gap n⟩

/-- Every step adds at least 1. -/
theorem tdp_add_one_le_succ (n : Nat) :
    tdp n + 1 <= tdp (n + 1) := by
  rw [tdp_succ]
  have h := ted_pos_succ n
  omega

/-- Every step is strict. -/
theorem tdp_strict_step (n : Nat) :
    tdp n < tdp (n + 1) := by
  have h := tdp_add_one_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem tdp_mono_step (n : Nat) :
    tdp n <= tdp (n + 1) := by
  have h := tdp_strict_step n; omega

/-- Gaps increase by exactly `12n+13`: the second
    difference is 1 modulo 12 and unbounded, unlike
    the `11n+12` second difference of tridecagonal
    pyramidal numbers (theorem-106). -/
theorem tdp_gap_succ (n : Nat) :
    tdp (n + 2) - tdp (n + 1) =
      (tdp (n + 1) - tdp n) + (12 * n + 13) := by
  have h1 : tdp (n + 1) = tdp n + ted (n + 1) :=
    tdp_succ n
  have h2 : tdp (n + 2) =
      tdp (n + 1) + ted (n + 2) := tdp_succ (n + 1)
  have h3 : ted (n + 2) =
      ted (n + 1) + (12 * (n + 1) + 1) :=
    ted_succ (n + 1)
  omega

/-- The second difference is 1 modulo 12. -/
theorem tdp_second_diff_mod_twelve (n : Nat) :
    ∃ k, tdp (n + 2) - tdp (n + 1) =
      (tdp (n + 1) - tdp n) + (12 * k + 1) :=
  ⟨n + 1, by have h := tdp_gap_succ n; omega⟩

/-- Linear lower bound: at least the index itself. -/
theorem le_tdp (n : Nat) : n <= tdp n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := tdp_add_one_le_succ n
    omega

/-- Monotonicity: later layers never shrink. -/
theorem tdp_mono {m n : Nat} (h : m <= n) :
    tdp m <= tdp n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := tdp_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity between distinct indices. -/
theorem tdp_strict_mono {m n : Nat} (h : m < n) :
    tdp m < tdp n := by
  have hstep := tdp_strict_step m
  have hmono : tdp (m + 1) <= tdp n := tdp_mono (by omega)
  omega

/-- 0 is hit exactly at index 0. -/
theorem tdp_eq_zero_iff (n : Nat) :
    tdp n = 0 ↔ n = 0 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ 1 <= n := by omega
    rcases hcases with rfl | hge
    · rfl
    · have h1 : tdp 1 <= tdp n := tdp_mono hge
      rw [tdp_one] at h1
      omega
  · intro h; rw [h]; rfl

/-- 1 is hit exactly at index 1. -/
theorem tdp_eq_one_iff (n : Nat) :
    tdp n = 1 ↔ n = 1 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ 2 <= n := by omega
    rcases hcases with rfl | rfl | hge
    · rw [tdp_zero] at h; omega
    · rfl
    · have h2 : tdp 2 <= tdp n := tdp_mono hge
      rw [tdp_two] at h2
      omega
  · intro h; rw [h]; rfl

/-- 15 is hit exactly at index 2. -/
theorem tdp_eq_fifteen_iff (n : Nat) :
    tdp n = 15 ↔ n = 2 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ n = 2 ∨ 3 <= n := by
      omega
    rcases hcases with rfl | rfl | rfl | hge
    · rw [tdp_zero] at h; omega
    · rw [tdp_one] at h; omega
    · rfl
    · have h3 : tdp 3 <= tdp n := tdp_mono hge
      rw [tdp_three] at h3
      omega
  · intro h; rw [h]; rfl

/-- The band 2..14 is skipped entirely: the gap
    jumps from 1 straight to 15. -/
theorem tdp_skips_two_to_fourteen (n : Nat) (k : Nat)
    (hk : 2 <= k ∧ k <= 14) : tdp n ≠ k := by
  intro h
  have hcases : n <= 1 ∨ 2 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : tdp n <= tdp 1 := tdp_mono hle
    rw [tdp_one] at hmono
    omega
  · have hmono : tdp 2 <= tdp n := tdp_mono hge
    rw [tdp_two] at hmono
    omega

/-- The band 16..53 is skipped entirely: the gap
    jumps from 15 straight to 54. -/
theorem tdp_skips_sixteen_to_fiftythree (n : Nat)
    (k : Nat) (hk : 16 <= k ∧ k <= 53) :
    tdp n ≠ k := by
  intro h
  have hcases : n <= 2 ∨ 3 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : tdp n <= tdp 2 := tdp_mono hle
    rw [tdp_two] at hmono
    omega
  · have hmono : tdp 3 <= tdp n := tdp_mono hge
    rw [tdp_three] at hmono
    omega

/-- Not additive: `tdp (1+1) = 15` but `tdp 1 + tdp 1
    = 2`. -/
theorem tdp_not_additive :
    tdp (1 + 1) ≠ tdp 1 + tdp 1 := by decide

/-- No constant step: the first two gaps differ. -/
theorem tdp_no_constant_step :
    tdp 1 - tdp 0 ≠ tdp 2 - tdp 1 := by decide

/-- Values are unbounded. -/
theorem tdp_unbounded (b : Nat) :
    ∃ n, b < tdp n :=
  ⟨b + 1, by have h := le_tdp (b + 1); omega⟩

/-- Gaps are unbounded: the gap at layer `b`
    already exceeds `b`. -/
theorem tdp_gaps_unbounded (b : Nat) :
    ∃ n, b < tdp (n + 1) - tdp n := by
  refine ⟨b, ?_⟩
  rw [tdp_gap]
  have h := le_ted (b + 1)
  omega

end Theorem108
