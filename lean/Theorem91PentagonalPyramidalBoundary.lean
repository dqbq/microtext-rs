/- theorem-91: Nat pentagonal pyramidal boundary.
  Pentagonal pyramidal numbers from scratch by
  stacking pentagonal layers.  The layer itself is
  built by its own recurrence `pent 0 = 0`,
  `pent (n+1) = pent n + (3n+1)` (0, 1, 5, 12, 22,
  35, ...), and the pyramid by `pp 0 = 0`,
  `pp (n+1) = pp n + pent (n+1)` (0, 1, 6, 18, 40,
  75, ...).  Absence verified against the main tree
  at b549337: pentagonal is theorem-57, centered
  pentagonal is theorem-75, square pyramidal is
  theorem-90, centered tetradecagonal is theorem-89,
  and no pentagonal pyramidal file exists.  Distinct
  from theorem-90 (square layers, second difference
  the odd number `2n+3`) and theorem-69 tetrahedral
  (triangular layers): here each gap is exactly a
  pentagonal number and the second difference is
  `3n+4`, congruent to 1 modulo 3, growing without
  bound.  Pinned: exact pentagonal gap, gaps
  increasing by exactly `3n+4`, strict steps,
  monotonicity, `n <= pp n`, 0 hit exactly at index
  0, 1 exactly at index 1, 6 exactly at index 2, the
  bands 2..5 and 7..17 skipped, not additive, no
  constant step, unbounded values and gaps.
  Boundary: stacking pentagonal layers does not make
  the total pentagonal -- whole bands are jumped
  over.  Classical prior art.  Condition 8: no
  novelty claim.  Core Lean only, no sorry, no
  imports. -/

namespace Theorem91

/-- Pentagonal numbers from scratch: seed 0, then
    each step adds `3n+1`. -/
def pent : Nat -> Nat
  | 0 => 0
  | n + 1 => pent n + (3 * n + 1)

/-- Pentagonal pyramidal numbers from scratch: seed
    0, then each layer adds the next pentagonal
    number. -/
def pp : Nat -> Nat
  | 0 => 0
  | n + 1 => pp n + pent (n + 1)

theorem pent_zero : pent 0 = 0 := rfl
theorem pent_one : pent 1 = 1 := rfl
theorem pent_two : pent 2 = 5 := rfl
theorem pent_three : pent 3 = 12 := rfl
theorem pent_four : pent 4 = 22 := rfl

theorem pp_zero : pp 0 = 0 := rfl
theorem pp_one : pp 1 = 1 := rfl
theorem pp_two : pp 2 = 6 := rfl
theorem pp_three : pp 3 = 18 := rfl
theorem pp_four : pp 4 = 40 := rfl
theorem pp_five : pp 5 = 75 := rfl

theorem pent_succ (n : Nat) :
    pent (n + 1) = pent n + (3 * n + 1) := rfl

theorem pp_succ (n : Nat) :
    pp (n + 1) = pp n + pent (n + 1) := rfl

/-- Every pentagonal step adds at least 1. -/
theorem pent_add_one_le_succ (n : Nat) :
    pent n + 1 <= pent (n + 1) := by
  rw [pent_succ]; omega

/-- Linear lower bound for the layer: at least the
    index itself. -/
theorem le_pent (n : Nat) : n <= pent n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := pent_add_one_le_succ n
    omega

/-- A positive layer is positive. -/
theorem pent_pos_succ (n : Nat) :
    0 < pent (n + 1) := by
  have h := le_pent (n + 1)
  omega

/-- Exact gap: each step adds exactly the next
    pentagonal number. -/
theorem pp_gap (n : Nat) :
    pp (n + 1) - pp n = pent (n + 1) := by
  rw [pp_succ]; omega

/-- The gap is pentagonal, with the layer index as
    witness. -/
theorem pp_gap_is_pentagonal (n : Nat) :
    ∃ k, pp (n + 1) - pp n = pent k :=
  ⟨n + 1, pp_gap n⟩

/-- Every step adds at least 1. -/
theorem pp_add_one_le_succ (n : Nat) :
    pp n + 1 <= pp (n + 1) := by
  rw [pp_succ]
  have h := pent_pos_succ n
  omega

/-- Every step is strict. -/
theorem pp_strict_step (n : Nat) :
    pp n < pp (n + 1) := by
  have h := pp_add_one_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem pp_mono_step (n : Nat) :
    pp n <= pp (n + 1) := by
  have h := pp_strict_step n; omega

/-- Gaps increase by exactly `3n+4`: the second
    difference is 1 modulo 3 and unbounded, unlike
    the odd second difference of square pyramidal
    numbers (theorem-90). -/
theorem pp_gap_succ (n : Nat) :
    pp (n + 2) - pp (n + 1) =
      (pp (n + 1) - pp n) + (3 * n + 4) := by
  have h1 : pp (n + 1) = pp n + pent (n + 1) :=
    pp_succ n
  have h2 : pp (n + 2) =
      pp (n + 1) + pent (n + 2) := pp_succ (n + 1)
  have h3 : pent (n + 2) =
      pent (n + 1) + (3 * (n + 1) + 1) :=
    pent_succ (n + 1)
  omega

/-- The second difference is 1 modulo 3. -/
theorem pp_second_diff_mod_three (n : Nat) :
    ∃ k, pp (n + 2) - pp (n + 1) =
      (pp (n + 1) - pp n) + (3 * k + 1) :=
  ⟨n + 1, by have h := pp_gap_succ n; omega⟩

/-- Linear lower bound: at least the index itself. -/
theorem le_pp (n : Nat) : n <= pp n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := pp_add_one_le_succ n
    omega

/-- Monotonicity: later layers never shrink. -/
theorem pp_mono {m n : Nat} (h : m <= n) :
    pp m <= pp n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := pp_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity between distinct indices. -/
theorem pp_strict_mono {m n : Nat} (h : m < n) :
    pp m < pp n := by
  have hstep := pp_strict_step m
  have hmono : pp (m + 1) <= pp n := pp_mono (by omega)
  omega

/-- 0 is hit exactly at index 0. -/
theorem pp_eq_zero_iff (n : Nat) :
    pp n = 0 ↔ n = 0 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ 1 <= n := by omega
    rcases hcases with rfl | hge
    · rfl
    · have h1 : pp 1 <= pp n := pp_mono hge
      rw [pp_one] at h1
      omega
  · intro h; rw [h]; rfl

/-- 1 is hit exactly at index 1. -/
theorem pp_eq_one_iff (n : Nat) :
    pp n = 1 ↔ n = 1 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ 2 <= n := by omega
    rcases hcases with rfl | rfl | hge
    · rw [pp_zero] at h; omega
    · rfl
    · have h2 : pp 2 <= pp n := pp_mono hge
      rw [pp_two] at h2
      omega
  · intro h; rw [h]; rfl

/-- 6 is hit exactly at index 2. -/
theorem pp_eq_six_iff (n : Nat) :
    pp n = 6 ↔ n = 2 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ n = 2 ∨ 3 <= n := by
      omega
    rcases hcases with rfl | rfl | rfl | hge
    · rw [pp_zero] at h; omega
    · rw [pp_one] at h; omega
    · rfl
    · have h3 : pp 3 <= pp n := pp_mono hge
      rw [pp_three] at h3
      omega
  · intro h; rw [h]; rfl

/-- The band 2..5 is skipped entirely: the gap jumps
    from 1 straight to 6. -/
theorem pp_skips_two_to_five (n : Nat) (k : Nat)
    (hk : 2 <= k ∧ k <= 5) : pp n ≠ k := by
  intro h
  have hcases : n <= 1 ∨ 2 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : pp n <= pp 1 := pp_mono hle
    rw [pp_one] at hmono
    omega
  · have hmono : pp 2 <= pp n := pp_mono hge
    rw [pp_two] at hmono
    omega

/-- The band 7..17 is skipped entirely: the gap jumps
    from 6 straight to 18. -/
theorem pp_skips_seven_to_seventeen (n : Nat) (k : Nat)
    (hk : 7 <= k ∧ k <= 17) : pp n ≠ k := by
  intro h
  have hcases : n <= 2 ∨ 3 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : pp n <= pp 2 := pp_mono hle
    rw [pp_two] at hmono
    omega
  · have hmono : pp 3 <= pp n := pp_mono hge
    rw [pp_three] at hmono
    omega

/-- Not additive: `pp (1+1) = 6` but `pp 1 + pp 1
    = 2`. -/
theorem pp_not_additive :
    pp (1 + 1) ≠ pp 1 + pp 1 := by decide

/-- No constant step: the first two gaps differ. -/
theorem pp_no_constant_step :
    pp 1 - pp 0 ≠ pp 2 - pp 1 := by decide

/-- Values are unbounded. -/
theorem pp_unbounded (b : Nat) :
    ∃ n, b < pp n :=
  ⟨b + 1, by have h := le_pp (b + 1); omega⟩

/-- Gaps are unbounded: the gap at layer `b` already
    exceeds `b`. -/
theorem pp_gaps_unbounded (b : Nat) :
    ∃ n, b < pp (n + 1) - pp n := by
  refine ⟨b, ?_⟩
  rw [pp_gap]
  have h := le_pent (b + 1)
  omega

end Theorem91
