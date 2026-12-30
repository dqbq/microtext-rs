/- theorem-102: Nat hendecagonal pyramidal boundary.
  Hendecagonal pyramidal numbers from scratch by
  stacking hendecagonal layers.  The layer itself
  is built by its own recurrence `hen 0 = 0`,
  `hen (n+1) = hen n + (9n+1)` (0, 1, 11, 30, 58,
  95, ...), and the pyramid by `hp 0 = 0`,
  `hp (n+1) = hp n + hen (n+1)` (0, 1, 12, 42, 100,
  195, ...).  Absence verified against the main
  tree at 70b266d: grep for HendecagonalPyramidal,
  "hendecagonal pyramidal" and Theorem102 gave 0
  hits; centered hendecagonal is theorem-81, square
  pyramidal is theorem-90, pentagonal pyramidal is
  theorem-91, hexagonal pyramidal is theorem-94,
  octagonal pyramidal is theorem-96, heptagonal
  pyramidal is theorem-98, decagonal pyramidal is
  theorem-100, and no hendecagonal pyramidal file
  exists.  Distinct from theorem-100 (decagonal
  layers, second difference `8n+9`) and theorem-98
  (heptagonal layers, second difference `5n+6`):
  here each gap is exactly a hendecagonal number
  and the second difference is `9n+10`, congruent
  to 1 modulo 9, growing without bound.  Pinned:
  exact hendecagonal gap, gaps increasing by
  exactly `9n+10`, strict steps, monotonicity,
  `n <= hp n`, 0 hit exactly at index 0, 1 exactly
  at index 1, 12 exactly at index 2, the bands
  2..11 and 13..41 skipped, not additive, no
  constant step, unbounded values and gaps.
  Boundary: stacking hendecagonal layers does not
  make the total hendecagonal -- whole bands are
  jumped over.  Classical prior art.  Condition 8:
  no novelty claim.  Core Lean only, no sorry, no
  imports. -/

namespace Theorem102

/-- Hendecagonal numbers from scratch: seed 0, then
    each step adds `9n+1`. -/
def hen : Nat -> Nat
  | 0 => 0
  | n + 1 => hen n + (9 * n + 1)

/-- Hendecagonal pyramidal numbers from scratch:
    seed 0, then each layer adds the next
    hendecagonal number. -/
def hp : Nat -> Nat
  | 0 => 0
  | n + 1 => hp n + hen (n + 1)

theorem hen_zero : hen 0 = 0 := rfl
theorem hen_one : hen 1 = 1 := rfl
theorem hen_two : hen 2 = 11 := rfl
theorem hen_three : hen 3 = 30 := rfl
theorem hen_four : hen 4 = 58 := rfl
theorem hen_five : hen 5 = 95 := rfl

theorem hp_zero : hp 0 = 0 := rfl
theorem hp_one : hp 1 = 1 := rfl
theorem hp_two : hp 2 = 12 := rfl
theorem hp_three : hp 3 = 42 := rfl
theorem hp_four : hp 4 = 100 := rfl
theorem hp_five : hp 5 = 195 := rfl

theorem hen_succ (n : Nat) :
    hen (n + 1) = hen n + (9 * n + 1) := rfl

theorem hp_succ (n : Nat) :
    hp (n + 1) = hp n + hen (n + 1) := rfl

/-- Every hendecagonal step adds at least 1. -/
theorem hen_add_one_le_succ (n : Nat) :
    hen n + 1 <= hen (n + 1) := by
  rw [hen_succ]; omega

/-- Linear lower bound for the layer: at least the
    index itself. -/
theorem le_hen (n : Nat) : n <= hen n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := hen_add_one_le_succ n
    omega

/-- A positive layer is positive. -/
theorem hen_pos_succ (n : Nat) :
    0 < hen (n + 1) := by
  have h := le_hen (n + 1)
  omega

/-- Exact gap: each step adds exactly the next
    hendecagonal number. -/
theorem hp_gap (n : Nat) :
    hp (n + 1) - hp n = hen (n + 1) := by
  rw [hp_succ]; omega

/-- The gap is hendecagonal, with the layer index
    as witness. -/
theorem hp_gap_is_hendecagonal (n : Nat) :
    ∃ k, hp (n + 1) - hp n = hen k :=
  ⟨n + 1, hp_gap n⟩

/-- Every step adds at least 1. -/
theorem hp_add_one_le_succ (n : Nat) :
    hp n + 1 <= hp (n + 1) := by
  rw [hp_succ]
  have h := hen_pos_succ n
  omega

/-- Every step is strict. -/
theorem hp_strict_step (n : Nat) :
    hp n < hp (n + 1) := by
  have h := hp_add_one_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem hp_mono_step (n : Nat) :
    hp n <= hp (n + 1) := by
  have h := hp_strict_step n; omega

/-- Gaps increase by exactly `9n+10`: the second
    difference is 1 modulo 9 and unbounded, unlike
    the `8n+9` second difference of decagonal
    pyramidal numbers (theorem-100). -/
theorem hp_gap_succ (n : Nat) :
    hp (n + 2) - hp (n + 1) =
      (hp (n + 1) - hp n) + (9 * n + 10) := by
  have h1 : hp (n + 1) = hp n + hen (n + 1) :=
    hp_succ n
  have h2 : hp (n + 2) =
      hp (n + 1) + hen (n + 2) := hp_succ (n + 1)
  have h3 : hen (n + 2) =
      hen (n + 1) + (9 * (n + 1) + 1) :=
    hen_succ (n + 1)
  omega

/-- The second difference is 1 modulo 9. -/
theorem hp_second_diff_mod_nine (n : Nat) :
    ∃ k, hp (n + 2) - hp (n + 1) =
      (hp (n + 1) - hp n) + (9 * k + 1) :=
  ⟨n + 1, by have h := hp_gap_succ n; omega⟩

/-- Linear lower bound: at least the index itself. -/
theorem le_hp (n : Nat) : n <= hp n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := hp_add_one_le_succ n
    omega

/-- Monotonicity: later layers never shrink. -/
theorem hp_mono {m n : Nat} (h : m <= n) :
    hp m <= hp n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := hp_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity between distinct indices. -/
theorem hp_strict_mono {m n : Nat} (h : m < n) :
    hp m < hp n := by
  have hstep := hp_strict_step m
  have hmono : hp (m + 1) <= hp n := hp_mono (by omega)
  omega

/-- 0 is hit exactly at index 0. -/
theorem hp_eq_zero_iff (n : Nat) :
    hp n = 0 ↔ n = 0 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ 1 <= n := by omega
    rcases hcases with rfl | hge
    · rfl
    · have h1 : hp 1 <= hp n := hp_mono hge
      rw [hp_one] at h1
      omega
  · intro h; rw [h]; rfl

/-- 1 is hit exactly at index 1. -/
theorem hp_eq_one_iff (n : Nat) :
    hp n = 1 ↔ n = 1 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ 2 <= n := by omega
    rcases hcases with rfl | rfl | hge
    · rw [hp_zero] at h; omega
    · rfl
    · have h2 : hp 2 <= hp n := hp_mono hge
      rw [hp_two] at h2
      omega
  · intro h; rw [h]; rfl

/-- 12 is hit exactly at index 2. -/
theorem hp_eq_twelve_iff (n : Nat) :
    hp n = 12 ↔ n = 2 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ n = 2 ∨ 3 <= n := by
      omega
    rcases hcases with rfl | rfl | rfl | hge
    · rw [hp_zero] at h; omega
    · rw [hp_one] at h; omega
    · rfl
    · have h3 : hp 3 <= hp n := hp_mono hge
      rw [hp_three] at h3
      omega
  · intro h; rw [h]; rfl

/-- The band 2..11 is skipped entirely: the gap
    jumps from 1 straight to 12. -/
theorem hp_skips_two_to_eleven (n : Nat) (k : Nat)
    (hk : 2 <= k ∧ k <= 11) : hp n ≠ k := by
  intro h
  have hcases : n <= 1 ∨ 2 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : hp n <= hp 1 := hp_mono hle
    rw [hp_one] at hmono
    omega
  · have hmono : hp 2 <= hp n := hp_mono hge
    rw [hp_two] at hmono
    omega

/-- The band 13..41 is skipped entirely: the gap
    jumps from 12 straight to 42. -/
theorem hp_skips_thirteen_to_fortyone (n : Nat)
    (k : Nat) (hk : 13 <= k ∧ k <= 41) :
    hp n ≠ k := by
  intro h
  have hcases : n <= 2 ∨ 3 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : hp n <= hp 2 := hp_mono hle
    rw [hp_two] at hmono
    omega
  · have hmono : hp 3 <= hp n := hp_mono hge
    rw [hp_three] at hmono
    omega

/-- Not additive: `hp (1+1) = 12` but `hp 1 + hp 1
    = 2`. -/
theorem hp_not_additive :
    hp (1 + 1) ≠ hp 1 + hp 1 := by decide

/-- No constant step: the first two gaps differ. -/
theorem hp_no_constant_step :
    hp 1 - hp 0 ≠ hp 2 - hp 1 := by decide

/-- Values are unbounded. -/
theorem hp_unbounded (b : Nat) :
    ∃ n, b < hp n :=
  ⟨b + 1, by have h := le_hp (b + 1); omega⟩

/-- Gaps are unbounded: the gap at layer `b`
    already exceeds `b`. -/
theorem hp_gaps_unbounded (b : Nat) :
    ∃ n, b < hp (n + 1) - hp n := by
  refine ⟨b, ?_⟩
  rw [hp_gap]
  have h := le_hen (b + 1)
  omega

end Theorem102
