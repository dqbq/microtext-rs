/- theorem-104: Nat dodecagonal pyramidal boundary.
  Dodecagonal pyramidal numbers from scratch by
  stacking dodecagonal layers.  The layer itself
  is built by its own recurrence `dod 0 = 0`,
  `dod (n+1) = dod n + (10n+1)` (0, 1, 12, 33, 64,
  105, ...), and the pyramid by `dp 0 = 0`,
  `dp (n+1) = dp n + dod (n+1)` (0, 1, 13, 46, 110,
  215, ...).  Absence verified against the main
  tree at 29a4239: grep for DodecagonalPyramidal
  and Theorem104 gave 0 hits; centered
  dodecagonal is theorem-87, square pyramidal is
  theorem-90, pentagonal pyramidal is theorem-91,
  hexagonal pyramidal is theorem-94, octagonal
  pyramidal is theorem-96, heptagonal pyramidal
  is theorem-98, decagonal pyramidal is
  theorem-100, hendecagonal pyramidal is
  theorem-102, and no dodecagonal pyramidal file
  exists.  Distinct from theorem-102 (hendecagonal
  layers, second difference `9n+10`) and
  theorem-87 (centered dodecagonal, gap a multiple
  of twelve): here each gap is exactly a
  dodecagonal number and the second difference is
  `10n+11`, congruent to 1 modulo 10, growing
  without bound.  Pinned: exact dodecagonal gap,
  gaps increasing by exactly `10n+11`, strict
  steps, monotonicity, `n <= dp n`, 0 hit exactly
  at index 0, 1 exactly at index 1, 13 exactly at
  index 2, the bands 2..12 and 14..45 skipped,
  not additive, no constant step, unbounded
  values and gaps.  Boundary: stacking
  dodecagonal layers does not make the total
  dodecagonal -- whole bands are jumped over.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem104

/-- Dodecagonal numbers from scratch: seed 0, then
    each step adds `10n+1`. -/
def dod : Nat -> Nat
  | 0 => 0
  | n + 1 => dod n + (10 * n + 1)

/-- Dodecagonal pyramidal numbers from scratch:
    seed 0, then each layer adds the next
    dodecagonal number. -/
def dp : Nat -> Nat
  | 0 => 0
  | n + 1 => dp n + dod (n + 1)

theorem dod_zero : dod 0 = 0 := rfl
theorem dod_one : dod 1 = 1 := rfl
theorem dod_two : dod 2 = 12 := rfl
theorem dod_three : dod 3 = 33 := rfl
theorem dod_four : dod 4 = 64 := rfl
theorem dod_five : dod 5 = 105 := rfl

theorem dp_zero : dp 0 = 0 := rfl
theorem dp_one : dp 1 = 1 := rfl
theorem dp_two : dp 2 = 13 := rfl
theorem dp_three : dp 3 = 46 := rfl
theorem dp_four : dp 4 = 110 := rfl
theorem dp_five : dp 5 = 215 := rfl

theorem dod_succ (n : Nat) :
    dod (n + 1) = dod n + (10 * n + 1) := rfl

theorem dp_succ (n : Nat) :
    dp (n + 1) = dp n + dod (n + 1) := rfl

/-- Every dodecagonal step adds at least 1. -/
theorem dod_add_one_le_succ (n : Nat) :
    dod n + 1 <= dod (n + 1) := by
  rw [dod_succ]; omega

/-- Linear lower bound for the layer: at least the
    index itself. -/
theorem le_dod (n : Nat) : n <= dod n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := dod_add_one_le_succ n
    omega

/-- A positive layer is positive. -/
theorem dod_pos_succ (n : Nat) :
    0 < dod (n + 1) := by
  have h := le_dod (n + 1)
  omega

/-- Exact gap: each step adds exactly the next
    dodecagonal number. -/
theorem dp_gap (n : Nat) :
    dp (n + 1) - dp n = dod (n + 1) := by
  rw [dp_succ]; omega

/-- The gap is dodecagonal, with the layer index
    as witness. -/
theorem dp_gap_is_dodecagonal (n : Nat) :
    ∃ k, dp (n + 1) - dp n = dod k :=
  ⟨n + 1, dp_gap n⟩

/-- Every step adds at least 1. -/
theorem dp_add_one_le_succ (n : Nat) :
    dp n + 1 <= dp (n + 1) := by
  rw [dp_succ]
  have h := dod_pos_succ n
  omega

/-- Every step is strict. -/
theorem dp_strict_step (n : Nat) :
    dp n < dp (n + 1) := by
  have h := dp_add_one_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem dp_mono_step (n : Nat) :
    dp n <= dp (n + 1) := by
  have h := dp_strict_step n; omega

/-- Gaps increase by exactly `10n+11`: the second
    difference is 1 modulo 10 and unbounded, unlike
    the `9n+10` second difference of hendecagonal
    pyramidal numbers (theorem-102). -/
theorem dp_gap_succ (n : Nat) :
    dp (n + 2) - dp (n + 1) =
      (dp (n + 1) - dp n) + (10 * n + 11) := by
  have h1 : dp (n + 1) = dp n + dod (n + 1) :=
    dp_succ n
  have h2 : dp (n + 2) =
      dp (n + 1) + dod (n + 2) := dp_succ (n + 1)
  have h3 : dod (n + 2) =
      dod (n + 1) + (10 * (n + 1) + 1) :=
    dod_succ (n + 1)
  omega

/-- The second difference is 1 modulo 10. -/
theorem dp_second_diff_mod_ten (n : Nat) :
    ∃ k, dp (n + 2) - dp (n + 1) =
      (dp (n + 1) - dp n) + (10 * k + 1) :=
  ⟨n + 1, by have h := dp_gap_succ n; omega⟩

/-- Linear lower bound: at least the index itself. -/
theorem le_dp (n : Nat) : n <= dp n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := dp_add_one_le_succ n
    omega

/-- Monotonicity: later layers never shrink. -/
theorem dp_mono {m n : Nat} (h : m <= n) :
    dp m <= dp n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := dp_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity between distinct indices. -/
theorem dp_strict_mono {m n : Nat} (h : m < n) :
    dp m < dp n := by
  have hstep := dp_strict_step m
  have hmono : dp (m + 1) <= dp n := dp_mono (by omega)
  omega

/-- 0 is hit exactly at index 0. -/
theorem dp_eq_zero_iff (n : Nat) :
    dp n = 0 ↔ n = 0 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ 1 <= n := by omega
    rcases hcases with rfl | hge
    · rfl
    · have h1 : dp 1 <= dp n := dp_mono hge
      rw [dp_one] at h1
      omega
  · intro h; rw [h]; rfl

/-- 1 is hit exactly at index 1. -/
theorem dp_eq_one_iff (n : Nat) :
    dp n = 1 ↔ n = 1 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ 2 <= n := by omega
    rcases hcases with rfl | rfl | hge
    · rw [dp_zero] at h; omega
    · rfl
    · have h2 : dp 2 <= dp n := dp_mono hge
      rw [dp_two] at h2
      omega
  · intro h; rw [h]; rfl

/-- 12 is hit exactly at index 2. -/
theorem dp_eq_thirteen_iff (n : Nat) :
    dp n = 13 ↔ n = 2 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ n = 2 ∨ 3 <= n := by
      omega
    rcases hcases with rfl | rfl | rfl | hge
    · rw [dp_zero] at h; omega
    · rw [dp_one] at h; omega
    · rfl
    · have h3 : dp 3 <= dp n := dp_mono hge
      rw [dp_three] at h3
      omega
  · intro h; rw [h]; rfl

/-- The band 2..12 is skipped entirely: the gap
    jumps from 1 straight to 13. -/
theorem dp_skips_two_to_twelve (n : Nat) (k : Nat)
    (hk : 2 <= k ∧ k <= 12) : dp n ≠ k := by
  intro h
  have hcases : n <= 1 ∨ 2 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : dp n <= dp 1 := dp_mono hle
    rw [dp_one] at hmono
    omega
  · have hmono : dp 2 <= dp n := dp_mono hge
    rw [dp_two] at hmono
    omega

/-- The band 14..45 is skipped entirely: the gap
    jumps from 13 straight to 46. -/
theorem dp_skips_fourteen_to_fortyfive (n : Nat)
    (k : Nat) (hk : 14 <= k ∧ k <= 45) :
    dp n ≠ k := by
  intro h
  have hcases : n <= 2 ∨ 3 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : dp n <= dp 2 := dp_mono hle
    rw [dp_two] at hmono
    omega
  · have hmono : dp 3 <= dp n := dp_mono hge
    rw [dp_three] at hmono
    omega

/-- Not additive: `dp (1+1) = 13` but `dp 1 + dp 1
    = 2`. -/
theorem dp_not_additive :
    dp (1 + 1) ≠ dp 1 + dp 1 := by decide

/-- No constant step: the first two gaps differ. -/
theorem dp_no_constant_step :
    dp 1 - dp 0 ≠ dp 2 - dp 1 := by decide

/-- Values are unbounded. -/
theorem dp_unbounded (b : Nat) :
    ∃ n, b < dp n :=
  ⟨b + 1, by have h := le_dp (b + 1); omega⟩

/-- Gaps are unbounded: the gap at layer `b`
    already exceeds `b`. -/
theorem dp_gaps_unbounded (b : Nat) :
    ∃ n, b < dp (n + 1) - dp n := by
  refine ⟨b, ?_⟩
  rw [dp_gap]
  have h := le_dod (b + 1)
  omega

end Theorem104
