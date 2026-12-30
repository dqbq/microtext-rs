/- theorem-98: Nat heptagonal pyramidal boundary.
  Heptagonal pyramidal numbers from scratch by
  stacking heptagonal layers.  The layer itself is
  built by its own recurrence `hep 0 = 0`,
  `hep (n+1) = hep n + (5n+1)` (0, 1, 7, 18, 34,
  55, ...), and the pyramid by `hp 0 = 0`,
  `hp (n+1) = hp n + hep (n+1)` (0, 1, 8, 26, 60,
  115, ...).  Absence verified against the main tree
  at 8e127f0: git grep for heptagonal pyramidal /
  HeptagonalPyramidal / Theorem98 gave 0 hits;
  centered heptagonal is theorem-77, centered
  heptadecagonal is theorem-95, square pyramidal is
  theorem-90, pentagonal pyramidal is theorem-91,
  hexagonal pyramidal is theorem-94, octagonal
  pyramidal is theorem-96, and no heptagonal
  pyramidal file exists.  Distinct from theorem-96
  (octagonal layers, second difference `6n+7`) and
  theorem-94 (hexagonal layers, second difference
  `4n+5`): here each gap is exactly a heptagonal
  number and the second difference is `5n+6`,
  congruent to 1 modulo 5, growing without bound.
  Pinned: exact heptagonal gap, gaps increasing by
  exactly `5n+6`, strict steps, monotonicity,
  `n <= hp n`, 0 hit exactly at index 0, 1 exactly
  at index 1, 8 exactly at index 2, the bands 2..7
  and 9..25 skipped, not additive, no constant
  step, unbounded values and gaps.  Boundary:
  stacking heptagonal layers does not make the
  total heptagonal -- whole bands are jumped over.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem98

/-- Heptagonal numbers from scratch: seed 0, then
    each step adds `5n+1`. -/
def hep : Nat -> Nat
  | 0 => 0
  | n + 1 => hep n + (5 * n + 1)

/-- Heptagonal pyramidal numbers from scratch: seed
    0, then each layer adds the next heptagonal
    number. -/
def hp : Nat -> Nat
  | 0 => 0
  | n + 1 => hp n + hep (n + 1)

theorem hep_zero : hep 0 = 0 := rfl
theorem hep_one : hep 1 = 1 := rfl
theorem hep_two : hep 2 = 7 := rfl
theorem hep_three : hep 3 = 18 := rfl
theorem hep_four : hep 4 = 34 := rfl
theorem hep_five : hep 5 = 55 := rfl

theorem hp_zero : hp 0 = 0 := rfl
theorem hp_one : hp 1 = 1 := rfl
theorem hp_two : hp 2 = 8 := rfl
theorem hp_three : hp 3 = 26 := rfl
theorem hp_four : hp 4 = 60 := rfl
theorem hp_five : hp 5 = 115 := rfl

theorem hep_succ (n : Nat) :
    hep (n + 1) = hep n + (5 * n + 1) := rfl

theorem hp_succ (n : Nat) :
    hp (n + 1) = hp n + hep (n + 1) := rfl

/-- Every heptagonal step adds at least 1. -/
theorem hep_add_one_le_succ (n : Nat) :
    hep n + 1 <= hep (n + 1) := by
  rw [hep_succ]; omega

/-- Linear lower bound for the layer: at least the
    index itself. -/
theorem le_hep (n : Nat) : n <= hep n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := hep_add_one_le_succ n
    omega

/-- A positive layer is positive. -/
theorem hep_pos_succ (n : Nat) :
    0 < hep (n + 1) := by
  have h := le_hep (n + 1)
  omega

/-- Exact gap: each step adds exactly the next
    heptagonal number. -/
theorem hp_gap (n : Nat) :
    hp (n + 1) - hp n = hep (n + 1) := by
  rw [hp_succ]; omega

/-- The gap is heptagonal, with the layer index as
    witness. -/
theorem hp_gap_is_heptagonal (n : Nat) :
    ∃ k, hp (n + 1) - hp n = hep k :=
  ⟨n + 1, hp_gap n⟩

/-- Every step adds at least 1. -/
theorem hp_add_one_le_succ (n : Nat) :
    hp n + 1 <= hp (n + 1) := by
  rw [hp_succ]
  have h := hep_pos_succ n
  omega

/-- Every step is strict. -/
theorem hp_strict_step (n : Nat) :
    hp n < hp (n + 1) := by
  have h := hp_add_one_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem hp_mono_step (n : Nat) :
    hp n <= hp (n + 1) := by
  have h := hp_strict_step n; omega

/-- Gaps increase by exactly `5n+6`: the second
    difference is 1 modulo 5 and unbounded, unlike
    the `6n+7` second difference of octagonal
    pyramidal numbers (theorem-96). -/
theorem hp_gap_succ (n : Nat) :
    hp (n + 2) - hp (n + 1) =
      (hp (n + 1) - hp n) + (5 * n + 6) := by
  have h1 : hp (n + 1) = hp n + hep (n + 1) :=
    hp_succ n
  have h2 : hp (n + 2) =
      hp (n + 1) + hep (n + 2) := hp_succ (n + 1)
  have h3 : hep (n + 2) =
      hep (n + 1) + (5 * (n + 1) + 1) :=
    hep_succ (n + 1)
  omega

/-- The second difference is 1 modulo 5. -/
theorem hp_second_diff_mod_five (n : Nat) :
    ∃ k, hp (n + 2) - hp (n + 1) =
      (hp (n + 1) - hp n) + (5 * k + 1) :=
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

/-- 8 is hit exactly at index 2. -/
theorem hp_eq_eight_iff (n : Nat) :
    hp n = 8 ↔ n = 2 := by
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

/-- The band 2..7 is skipped entirely: the gap jumps
    from 1 straight to 8. -/
theorem hp_skips_two_to_seven (n : Nat) (k : Nat)
    (hk : 2 <= k ∧ k <= 7) : hp n ≠ k := by
  intro h
  have hcases : n <= 1 ∨ 2 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : hp n <= hp 1 := hp_mono hle
    rw [hp_one] at hmono
    omega
  · have hmono : hp 2 <= hp n := hp_mono hge
    rw [hp_two] at hmono
    omega

/-- The band 9..25 is skipped entirely: the gap
    jumps from 8 straight to 26. -/
theorem hp_skips_nine_to_twentyfive (n : Nat) (k : Nat)
    (hk : 9 <= k ∧ k <= 25) : hp n ≠ k := by
  intro h
  have hcases : n <= 2 ∨ 3 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : hp n <= hp 2 := hp_mono hle
    rw [hp_two] at hmono
    omega
  · have hmono : hp 3 <= hp n := hp_mono hge
    rw [hp_three] at hmono
    omega

/-- Not additive: `hp (1+1) = 8` but `hp 1 + hp 1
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

/-- Gaps are unbounded: the gap at layer `b` already
    exceeds `b`. -/
theorem hp_gaps_unbounded (b : Nat) :
    ∃ n, b < hp (n + 1) - hp n := by
  refine ⟨b, ?_⟩
  rw [hp_gap]
  have h := le_hep (b + 1)
  omega

end Theorem98
