/- theorem-116: Nat octadecagonal pyramidal boundary.
  Octadecagonal pyramidal numbers from scratch by
  stacking octadecagonal layers.  The layer itself
  is built by its own recurrence `oct 0 = 0`,
  `oct (n+1) = oct n + (16n+1)` (0, 1, 18, 51, 100,
  165, ...), and the pyramid by `octp 0 = 0`,
  `octp (n+1) = octp n + oct (n+1)` (0, 1, 19, 70,
  170, 335, ...).  Absence verified against the main
  tree at ab45dfe: no Theorem115/116 file and no
  OctadecagonalPyramidal file (only the centered
  Theorem97CenteredOctadecagonalBoundary).
  Theorem-115 takes the centred slice in this
  rotation, so this is the alternating next
  pyramidal slice after heptadecagonal theorem-114.
  Distinct from theorem-114 (heptadecagonal layers,
  second difference `15n+16`) and theorem-97
  (centered octadecagonal): here each gap is
  exactly an octadecagonal number and the second
  difference is `16n+17`, congruent to 1 modulo 16,
  growing without bound.  Pinned: exact
  octadecagonal gap, gaps increasing by exactly
  `16n+17`, strict steps, monotonicity,
  `n <= octp n`, 0 hit exactly at index 0, 1 exactly
  at index 1, 19 exactly at index 2, the bands
  2..18 and 20..69 skipped, not additive, no
  constant step, unbounded values and gaps.
  Boundary: stacking octadecagonal layers does
  not make the total octadecagonal -- whole bands
  are jumped over.  Classical prior art.
  Condition 8: no novelty claim.  Core Lean only,
  no sorry, no imports. -/

namespace Theorem116

/-- Octadecagonal numbers from scratch: seed 0, then
    each step adds `16n+1`. -/
def oct : Nat -> Nat
  | 0 => 0
  | n + 1 => oct n + (16 * n + 1)

/-- Octadecagonal pyramidal numbers from scratch:
    seed 0, then each layer adds the next
    octadecagonal number. -/
def octp : Nat -> Nat
  | 0 => 0
  | n + 1 => octp n + oct (n + 1)

theorem oct_zero : oct 0 = 0 := rfl
theorem oct_one : oct 1 = 1 := rfl
theorem oct_two : oct 2 = 18 := rfl
theorem oct_three : oct 3 = 51 := rfl
theorem oct_four : oct 4 = 100 := rfl
theorem oct_five : oct 5 = 165 := rfl

theorem octp_zero : octp 0 = 0 := rfl
theorem octp_one : octp 1 = 1 := rfl
theorem octp_two : octp 2 = 19 := rfl
theorem octp_three : octp 3 = 70 := rfl
theorem octp_four : octp 4 = 170 := rfl
theorem octp_five : octp 5 = 335 := rfl

theorem oct_succ (n : Nat) :
    oct (n + 1) = oct n + (16 * n + 1) := rfl

theorem octp_succ (n : Nat) :
    octp (n + 1) = octp n + oct (n + 1) := rfl

/-- Every octadecagonal step adds at least 1. -/
theorem oct_add_one_le_succ (n : Nat) :
    oct n + 1 <= oct (n + 1) := by
  rw [oct_succ]; omega

/-- Linear lower bound for the layer: at least the
    index itself. -/
theorem le_oct (n : Nat) : n <= oct n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := oct_add_one_le_succ n
    omega

/-- A positive layer is positive. -/
theorem oct_pos_succ (n : Nat) :
    0 < oct (n + 1) := by
  have h := le_oct (n + 1)
  omega

/-- Exact gap: each step adds exactly the next
    octadecagonal number. -/
theorem octp_gap (n : Nat) :
    octp (n + 1) - octp n = oct (n + 1) := by
  rw [octp_succ]; omega

/-- The gap is octadecagonal, with the layer index
    as witness. -/
theorem octp_gap_is_octadecagonal (n : Nat) :
    ∃ k, octp (n + 1) - octp n = oct k :=
  ⟨n + 1, octp_gap n⟩

/-- Every step adds at least 1. -/
theorem octp_add_one_le_succ (n : Nat) :
    octp n + 1 <= octp (n + 1) := by
  rw [octp_succ]
  have h := oct_pos_succ n
  omega

/-- Every step is strict. -/
theorem octp_strict_step (n : Nat) :
    octp n < octp (n + 1) := by
  have h := octp_add_one_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem octp_mono_step (n : Nat) :
    octp n <= octp (n + 1) := by
  have h := octp_strict_step n; omega

/-- Gaps increase by exactly `15n+16`: the second
    difference is 1 modulo 16 and unbounded, unlike
    the `15n+16` second difference of heptadecagonal
    pyramidal numbers (theorem-114). -/
theorem octp_gap_succ (n : Nat) :
    octp (n + 2) - octp (n + 1) =
      (octp (n + 1) - octp n) + (16 * n + 17) := by
  have h1 : octp (n + 1) = octp n + oct (n + 1) :=
    octp_succ n
  have h2 : octp (n + 2) =
      octp (n + 1) + oct (n + 2) := octp_succ (n + 1)
  have h3 : oct (n + 2) =
      oct (n + 1) + (16 * (n + 1) + 1) :=
    oct_succ (n + 1)
  omega

/-- The second difference is 1 modulo 16. -/
theorem octp_second_diff_mod_sixteen (n : Nat) :
    ∃ k, octp (n + 2) - octp (n + 1) =
      (octp (n + 1) - octp n) + (16 * k + 1) :=
  ⟨n + 1, by have h := octp_gap_succ n; omega⟩

/-- Linear lower bound: at least the index itself. -/
theorem le_octp (n : Nat) : n <= octp n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := octp_add_one_le_succ n
    omega

/-- Monotonicity: later layers never shrink. -/
theorem octp_mono {m n : Nat} (h : m <= n) :
    octp m <= octp n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := octp_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity between distinct indices. -/
theorem octp_strict_mono {m n : Nat} (h : m < n) :
    octp m < octp n := by
  have hstep := octp_strict_step m
  have hmono : octp (m + 1) <= octp n := octp_mono (by omega)
  omega

/-- 0 is hit exactly at index 0. -/
theorem octp_eq_zero_iff (n : Nat) :
    octp n = 0 ↔ n = 0 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ 1 <= n := by omega
    rcases hcases with rfl | hge
    · rfl
    · have h1 : octp 1 <= octp n := octp_mono hge
      rw [octp_one] at h1
      omega
  · intro h; rw [h]; rfl

/-- 1 is hit exactly at index 1. -/
theorem octp_eq_one_iff (n : Nat) :
    octp n = 1 ↔ n = 1 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ 2 <= n := by omega
    rcases hcases with rfl | rfl | hge
    · rw [octp_zero] at h; omega
    · rfl
    · have h2 : octp 2 <= octp n := octp_mono hge
      rw [octp_two] at h2
      omega
  · intro h; rw [h]; rfl

/-- 19 is hit exactly at index 2. -/
theorem octp_eq_nineteen_iff (n : Nat) :
    octp n = 19 ↔ n = 2 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ n = 2 ∨ 3 <= n := by
      omega
    rcases hcases with rfl | rfl | rfl | hge
    · rw [octp_zero] at h; omega
    · rw [octp_one] at h; omega
    · rfl
    · have h3 : octp 3 <= octp n := octp_mono hge
      rw [octp_three] at h3
      omega
  · intro h; rw [h]; rfl

/-- The band 2..18 is skipped entirely: the gap
    jumps from 1 straight to 19. -/
theorem octp_skips_two_to_eighteen (n : Nat) (k : Nat)
    (hk : 2 <= k ∧ k <= 18) : octp n ≠ k := by
  intro h
  have hcases : n <= 1 ∨ 2 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : octp n <= octp 1 := octp_mono hle
    rw [octp_one] at hmono
    omega
  · have hmono : octp 2 <= octp n := octp_mono hge
    rw [octp_two] at hmono
    omega

/-- The band 20..69 is skipped entirely: the gap
    jumps from 19 straight to 70. -/
theorem octp_skips_twenty_to_sixtynine (n : Nat)
    (k : Nat) (hk : 20 <= k ∧ k <= 69) :
    octp n ≠ k := by
  intro h
  have hcases : n <= 2 ∨ 3 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : octp n <= octp 2 := octp_mono hle
    rw [octp_two] at hmono
    omega
  · have hmono : octp 3 <= octp n := octp_mono hge
    rw [octp_three] at hmono
    omega

/-- Not additive: `octp (1+1) = 19` but `octp 1 + octp 1
    = 2`. -/
theorem octp_not_additive :
    octp (1 + 1) ≠ octp 1 + octp 1 := by decide

/-- No constant step: the first two gaps differ. -/
theorem octp_no_constant_step :
    octp 1 - octp 0 ≠ octp 2 - octp 1 := by decide

/-- Values are unbounded. -/
theorem octp_unbounded (b : Nat) :
    ∃ n, b < octp n :=
  ⟨b + 1, by have h := le_octp (b + 1); omega⟩

/-- Gaps are unbounded: the gap at layer `b`
    already exceeds `b`. -/
theorem octp_gaps_unbounded (b : Nat) :
    ∃ n, b < octp (n + 1) - octp n := by
  refine ⟨b, ?_⟩
  rw [octp_gap]
  have h := le_oct (b + 1)
  omega

end Theorem116
