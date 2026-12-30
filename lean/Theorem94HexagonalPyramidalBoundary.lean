/- theorem-94: Nat hexagonal pyramidal boundary.
  Hexagonal pyramidal numbers from scratch by
  stacking hexagonal layers.  The layer itself is
  built by its own recurrence `hex 0 = 0`,
  `hex (n+1) = hex n + (4n+1)` (0, 1, 6, 15, 28,
  45, ...), and the pyramid by `hp 0 = 0`,
  `hp (n+1) = hp n + hex (n+1)` (0, 1, 7, 22, 50,
  95, ...).  Absence verified against the main tree
  at 85d4f46: hexagonal is theorem-58/59, centered
  hexagonal is theorem-60, square pyramidal is
  theorem-90, pentagonal pyramidal is theorem-91,
  centered pentadecagonal is theorem-92, and no
  hexagonal pyramidal file exists.  Distinct from
  theorem-91 (pentagonal layers, second difference
  `3n+4`) and theorem-90 (square layers): here each
  gap is exactly a hexagonal number and the second
  difference is `4n+5`, congruent to 1 modulo 4,
  growing without bound.  Pinned: exact hexagonal
  gap, gaps increasing by exactly `4n+5`, strict
  steps, monotonicity, `n <= hp n`, 0 hit exactly at
  index 0, 1 exactly at index 1, 7 exactly at index
  2, the bands 2..6 and 8..21 skipped, not additive,
  no constant step, unbounded values and gaps.
  Boundary: stacking hexagonal layers does not make
  the total hexagonal -- whole bands are jumped
  over.  Classical prior art.  Condition 8: no
  novelty claim.  Core Lean only, no sorry, no
  imports. -/

namespace Theorem94

/-- Hexagonal numbers from scratch: seed 0, then
    each step adds `4n+1`. -/
def hex : Nat -> Nat
  | 0 => 0
  | n + 1 => hex n + (4 * n + 1)

/-- Hexagonal pyramidal numbers from scratch: seed
    0, then each layer adds the next hexagonal
    number. -/
def hp : Nat -> Nat
  | 0 => 0
  | n + 1 => hp n + hex (n + 1)

theorem hex_zero : hex 0 = 0 := rfl
theorem hex_one : hex 1 = 1 := rfl
theorem hex_two : hex 2 = 6 := rfl
theorem hex_three : hex 3 = 15 := rfl
theorem hex_four : hex 4 = 28 := rfl

theorem hp_zero : hp 0 = 0 := rfl
theorem hp_one : hp 1 = 1 := rfl
theorem hp_two : hp 2 = 7 := rfl
theorem hp_three : hp 3 = 22 := rfl
theorem hp_four : hp 4 = 50 := rfl
theorem hp_five : hp 5 = 95 := rfl

theorem hex_succ (n : Nat) :
    hex (n + 1) = hex n + (4 * n + 1) := rfl

theorem hp_succ (n : Nat) :
    hp (n + 1) = hp n + hex (n + 1) := rfl

/-- Every hexagonal step adds at least 1. -/
theorem hex_add_one_le_succ (n : Nat) :
    hex n + 1 <= hex (n + 1) := by
  rw [hex_succ]; omega

/-- Linear lower bound for the layer: at least the
    index itself. -/
theorem le_hex (n : Nat) : n <= hex n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := hex_add_one_le_succ n
    omega

/-- A positive layer is positive. -/
theorem hex_pos_succ (n : Nat) :
    0 < hex (n + 1) := by
  have h := le_hex (n + 1)
  omega

/-- Exact gap: each step adds exactly the next
    hexagonal number. -/
theorem hp_gap (n : Nat) :
    hp (n + 1) - hp n = hex (n + 1) := by
  rw [hp_succ]; omega

/-- The gap is hexagonal, with the layer index as
    witness. -/
theorem hp_gap_is_hexagonal (n : Nat) :
    ∃ k, hp (n + 1) - hp n = hex k :=
  ⟨n + 1, hp_gap n⟩

/-- Every step adds at least 1. -/
theorem hp_add_one_le_succ (n : Nat) :
    hp n + 1 <= hp (n + 1) := by
  rw [hp_succ]
  have h := hex_pos_succ n
  omega

/-- Every step is strict. -/
theorem hp_strict_step (n : Nat) :
    hp n < hp (n + 1) := by
  have h := hp_add_one_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem hp_mono_step (n : Nat) :
    hp n <= hp (n + 1) := by
  have h := hp_strict_step n; omega

/-- Gaps increase by exactly `4n+5`: the second
    difference is 1 modulo 4 and unbounded, unlike
    the `3n+4` second difference of pentagonal
    pyramidal numbers (theorem-91). -/
theorem hp_gap_succ (n : Nat) :
    hp (n + 2) - hp (n + 1) =
      (hp (n + 1) - hp n) + (4 * n + 5) := by
  have h1 : hp (n + 1) = hp n + hex (n + 1) :=
    hp_succ n
  have h2 : hp (n + 2) =
      hp (n + 1) + hex (n + 2) := hp_succ (n + 1)
  have h3 : hex (n + 2) =
      hex (n + 1) + (4 * (n + 1) + 1) :=
    hex_succ (n + 1)
  omega

/-- The second difference is 1 modulo 4. -/
theorem hp_second_diff_mod_four (n : Nat) :
    ∃ k, hp (n + 2) - hp (n + 1) =
      (hp (n + 1) - hp n) + (4 * k + 1) :=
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

/-- 7 is hit exactly at index 2. -/
theorem hp_eq_seven_iff (n : Nat) :
    hp n = 7 ↔ n = 2 := by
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

/-- The band 2..6 is skipped entirely: the gap jumps
    from 1 straight to 7. -/
theorem hp_skips_two_to_six (n : Nat) (k : Nat)
    (hk : 2 <= k ∧ k <= 6) : hp n ≠ k := by
  intro h
  have hcases : n <= 1 ∨ 2 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : hp n <= hp 1 := hp_mono hle
    rw [hp_one] at hmono
    omega
  · have hmono : hp 2 <= hp n := hp_mono hge
    rw [hp_two] at hmono
    omega

/-- The band 8..21 is skipped entirely: the gap jumps
    from 7 straight to 22. -/
theorem hp_skips_eight_to_twentyone (n : Nat) (k : Nat)
    (hk : 8 <= k ∧ k <= 21) : hp n ≠ k := by
  intro h
  have hcases : n <= 2 ∨ 3 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : hp n <= hp 2 := hp_mono hle
    rw [hp_two] at hmono
    omega
  · have hmono : hp 3 <= hp n := hp_mono hge
    rw [hp_three] at hmono
    omega

/-- Not additive: `hp (1+1) = 7` but `hp 1 + hp 1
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
  have h := le_hex (b + 1)
  omega

end Theorem94
