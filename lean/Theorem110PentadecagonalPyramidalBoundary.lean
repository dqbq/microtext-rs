/- theorem-110: Nat pentadecagonal pyramidal boundary.
  Pentadecagonal pyramidal numbers from scratch by
  stacking pentadecagonal layers.  The layer itself
  is built by its own recurrence `ped 0 = 0`,
  `ped (n+1) = ped n + (13n+1)` (0, 1, 15, 42, 82,
  135, ...), and the pyramid by `pdp 0 = 0`,
  `pdp (n+1) = pdp n + ped (n+1)` (0, 1, 16, 58, 140,
  275, ...).  Absence verified against the main
  tree at 3ed5b18: grep for PentadecagonalPyramidal
  and Theorem110 gave 0 hits.  Centered
  pentadecagonal is theorem-92; the pyramidal
  sequence already has square theorem-90,
  pentagonal theorem-91, hexagonal theorem-94,
  octagonal theorem-96, heptagonal theorem-98,
  decagonal theorem-100, hendecagonal theorem-102,
  dodecagonal theorem-104, tridecagonal theorem-106,
  and tetradecagonal theorem-108.  Theorem-109
  claimed centered icosikaitetragonal in agi-lab,
  so this is the alternating next pyramidal slice.
  Distinct from theorem-108 (tetradecagonal layers,
  second difference `12n+13`) and theorem-92
  (centered pentadecagonal): here each gap is
  exactly a pentadecagonal number and the second
  difference is `13n+14`, congruent to 1 modulo 13,
  growing without bound.  Pinned: exact
  pentadecagonal gap, gaps increasing by exactly
  `13n+14`, strict steps, monotonicity,
  `n <= pdp n`, 0 hit exactly at index 0, 1 exactly
  at index 1, 16 exactly at index 2, the bands
  2..15 and 17..57 skipped, not additive, no
  constant step, unbounded values and gaps.
  Boundary: stacking pentadecagonal layers does
  not make the total pentadecagonal -- whole bands
  are jumped over.  Classical prior art.
  Condition 8: no novelty claim.  Core Lean only,
  no sorry, no imports. -/

namespace Theorem110

/-- Pentadecagonal numbers from scratch: seed 0, then
    each step adds `13n+1`. -/
def ped : Nat -> Nat
  | 0 => 0
  | n + 1 => ped n + (13 * n + 1)

/-- Pentadecagonal pyramidal numbers from scratch:
    seed 0, then each layer adds the next
    pentadecagonal number. -/
def pdp : Nat -> Nat
  | 0 => 0
  | n + 1 => pdp n + ped (n + 1)

theorem ped_zero : ped 0 = 0 := rfl
theorem ped_one : ped 1 = 1 := rfl
theorem ped_two : ped 2 = 15 := rfl
theorem ped_three : ped 3 = 42 := rfl
theorem ped_four : ped 4 = 82 := rfl
theorem ped_five : ped 5 = 135 := rfl

theorem pdp_zero : pdp 0 = 0 := rfl
theorem pdp_one : pdp 1 = 1 := rfl
theorem pdp_two : pdp 2 = 16 := rfl
theorem pdp_three : pdp 3 = 58 := rfl
theorem pdp_four : pdp 4 = 140 := rfl
theorem pdp_five : pdp 5 = 275 := rfl

theorem ped_succ (n : Nat) :
    ped (n + 1) = ped n + (13 * n + 1) := rfl

theorem pdp_succ (n : Nat) :
    pdp (n + 1) = pdp n + ped (n + 1) := rfl

/-- Every pentadecagonal step adds at least 1. -/
theorem ped_add_one_le_succ (n : Nat) :
    ped n + 1 <= ped (n + 1) := by
  rw [ped_succ]; omega

/-- Linear lower bound for the layer: at least the
    index itself. -/
theorem le_ped (n : Nat) : n <= ped n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := ped_add_one_le_succ n
    omega

/-- A positive layer is positive. -/
theorem ped_pos_succ (n : Nat) :
    0 < ped (n + 1) := by
  have h := le_ped (n + 1)
  omega

/-- Exact gap: each step adds exactly the next
    pentadecagonal number. -/
theorem pdp_gap (n : Nat) :
    pdp (n + 1) - pdp n = ped (n + 1) := by
  rw [pdp_succ]; omega

/-- The gap is pentadecagonal, with the layer index
    as witness. -/
theorem pdp_gap_is_pentadecagonal (n : Nat) :
    ∃ k, pdp (n + 1) - pdp n = ped k :=
  ⟨n + 1, pdp_gap n⟩

/-- Every step adds at least 1. -/
theorem pdp_add_one_le_succ (n : Nat) :
    pdp n + 1 <= pdp (n + 1) := by
  rw [pdp_succ]
  have h := ped_pos_succ n
  omega

/-- Every step is strict. -/
theorem pdp_strict_step (n : Nat) :
    pdp n < pdp (n + 1) := by
  have h := pdp_add_one_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem pdp_mono_step (n : Nat) :
    pdp n <= pdp (n + 1) := by
  have h := pdp_strict_step n; omega

/-- Gaps increase by exactly `13n+14`: the second
    difference is 1 modulo 13 and unbounded, unlike
    the `12n+13` second difference of tetradecagonal
    pyramidal numbers (theorem-108). -/
theorem pdp_gap_succ (n : Nat) :
    pdp (n + 2) - pdp (n + 1) =
      (pdp (n + 1) - pdp n) + (13 * n + 14) := by
  have h1 : pdp (n + 1) = pdp n + ped (n + 1) :=
    pdp_succ n
  have h2 : pdp (n + 2) =
      pdp (n + 1) + ped (n + 2) := pdp_succ (n + 1)
  have h3 : ped (n + 2) =
      ped (n + 1) + (13 * (n + 1) + 1) :=
    ped_succ (n + 1)
  omega

/-- The second difference is 1 modulo 13. -/
theorem pdp_second_diff_mod_thirteen (n : Nat) :
    ∃ k, pdp (n + 2) - pdp (n + 1) =
      (pdp (n + 1) - pdp n) + (13 * k + 1) :=
  ⟨n + 1, by have h := pdp_gap_succ n; omega⟩

/-- Linear lower bound: at least the index itself. -/
theorem le_pdp (n : Nat) : n <= pdp n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := pdp_add_one_le_succ n
    omega

/-- Monotonicity: later layers never shrink. -/
theorem pdp_mono {m n : Nat} (h : m <= n) :
    pdp m <= pdp n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := pdp_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity between distinct indices. -/
theorem pdp_strict_mono {m n : Nat} (h : m < n) :
    pdp m < pdp n := by
  have hstep := pdp_strict_step m
  have hmono : pdp (m + 1) <= pdp n := pdp_mono (by omega)
  omega

/-- 0 is hit exactly at index 0. -/
theorem pdp_eq_zero_iff (n : Nat) :
    pdp n = 0 ↔ n = 0 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ 1 <= n := by omega
    rcases hcases with rfl | hge
    · rfl
    · have h1 : pdp 1 <= pdp n := pdp_mono hge
      rw [pdp_one] at h1
      omega
  · intro h; rw [h]; rfl

/-- 1 is hit exactly at index 1. -/
theorem pdp_eq_one_iff (n : Nat) :
    pdp n = 1 ↔ n = 1 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ 2 <= n := by omega
    rcases hcases with rfl | rfl | hge
    · rw [pdp_zero] at h; omega
    · rfl
    · have h2 : pdp 2 <= pdp n := pdp_mono hge
      rw [pdp_two] at h2
      omega
  · intro h; rw [h]; rfl

/-- 16 is hit exactly at index 2. -/
theorem pdp_eq_sixteen_iff (n : Nat) :
    pdp n = 16 ↔ n = 2 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ n = 2 ∨ 3 <= n := by
      omega
    rcases hcases with rfl | rfl | rfl | hge
    · rw [pdp_zero] at h; omega
    · rw [pdp_one] at h; omega
    · rfl
    · have h3 : pdp 3 <= pdp n := pdp_mono hge
      rw [pdp_three] at h3
      omega
  · intro h; rw [h]; rfl

/-- The band 2..15 is skipped entirely: the gap
    jumps from 1 straight to 16. -/
theorem pdp_skips_two_to_fifteen (n : Nat) (k : Nat)
    (hk : 2 <= k ∧ k <= 15) : pdp n ≠ k := by
  intro h
  have hcases : n <= 1 ∨ 2 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : pdp n <= pdp 1 := pdp_mono hle
    rw [pdp_one] at hmono
    omega
  · have hmono : pdp 2 <= pdp n := pdp_mono hge
    rw [pdp_two] at hmono
    omega

/-- The band 17..57 is skipped entirely: the gap
    jumps from 16 straight to 58. -/
theorem pdp_skips_seventeen_to_fiftyseven (n : Nat)
    (k : Nat) (hk : 17 <= k ∧ k <= 57) :
    pdp n ≠ k := by
  intro h
  have hcases : n <= 2 ∨ 3 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : pdp n <= pdp 2 := pdp_mono hle
    rw [pdp_two] at hmono
    omega
  · have hmono : pdp 3 <= pdp n := pdp_mono hge
    rw [pdp_three] at hmono
    omega

/-- Not additive: `pdp (1+1) = 16` but `pdp 1 + pdp 1
    = 2`. -/
theorem pdp_not_additive :
    pdp (1 + 1) ≠ pdp 1 + pdp 1 := by decide

/-- No constant step: the first two gaps differ. -/
theorem pdp_no_constant_step :
    pdp 1 - pdp 0 ≠ pdp 2 - pdp 1 := by decide

/-- Values are unbounded. -/
theorem pdp_unbounded (b : Nat) :
    ∃ n, b < pdp n :=
  ⟨b + 1, by have h := le_pdp (b + 1); omega⟩

/-- Gaps are unbounded: the gap at layer `b`
    already exceeds `b`. -/
theorem pdp_gaps_unbounded (b : Nat) :
    ∃ n, b < pdp (n + 1) - pdp n := by
  refine ⟨b, ?_⟩
  rw [pdp_gap]
  have h := le_ped (b + 1)
  omega

end Theorem110
