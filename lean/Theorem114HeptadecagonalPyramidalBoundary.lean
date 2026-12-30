/- theorem-114: Nat heptadecagonal pyramidal boundary.
  Heptadecagonal pyramidal numbers from scratch by
  stacking heptadecagonal layers.  The layer itself
  is built by its own recurrence `hep 0 = 0`,
  `hep (n+1) = hep n + (15n+1)` (0, 1, 17, 48, 94,
  155, ...), and the pyramid by `hepp 0 = 0`,
  `hepp (n+1) = hepp n + hep (n+1)` (0, 1, 18, 66,
  160, 315, ...).  Absence verified against the main
  tree at 02404f7: no Theorem114 file and no
  HeptadecagonalPyramidal file (only the centered
  Theorem95CenteredHeptadecagonalBoundary).  Centered
  heptadecagonal is theorem-95; the pyramidal
  sequence already has square theorem-90, pentagonal
  theorem-91, hexagonal theorem-94, octagonal
  theorem-96, heptagonal theorem-98, decagonal
  theorem-100, hendecagonal theorem-102, dodecagonal
  theorem-104, tridecagonal theorem-106, tetradecagonal
  theorem-108, pentadecagonal theorem-110, and
  hexadecagonal theorem-112.  Theorem-113 takes the
  centred 26-sided slice, so this is the alternating
  next pyramidal slice.
  Distinct from theorem-112 (hexadecagonal layers,
  second difference `14n+15`) and theorem-95
  (centered heptadecagonal): here each gap is
  exactly a heptadecagonal number and the second
  difference is `15n+16`, congruent to 1 modulo 15,
  growing without bound.  Pinned: exact
  heptadecagonal gap, gaps increasing by exactly
  `15n+16`, strict steps, monotonicity,
  `n <= hepp n`, 0 hit exactly at index 0, 1 exactly
  at index 1, 18 exactly at index 2, the bands
  2..17 and 19..65 skipped, not additive, no
  constant step, unbounded values and gaps.
  Boundary: stacking heptadecagonal layers does
  not make the total heptadecagonal -- whole bands
  are jumped over.  Classical prior art.
  Condition 8: no novelty claim.  Core Lean only,
  no sorry, no imports. -/

namespace Theorem114

/-- Heptadecagonal numbers from scratch: seed 0, then
    each step adds `15n+1`. -/
def hep : Nat -> Nat
  | 0 => 0
  | n + 1 => hep n + (15 * n + 1)

/-- Heptadecagonal pyramidal numbers from scratch:
    seed 0, then each layer adds the next
    heptadecagonal number. -/
def hepp : Nat -> Nat
  | 0 => 0
  | n + 1 => hepp n + hep (n + 1)

theorem hep_zero : hep 0 = 0 := rfl
theorem hep_one : hep 1 = 1 := rfl
theorem hep_two : hep 2 = 17 := rfl
theorem hep_three : hep 3 = 48 := rfl
theorem hep_four : hep 4 = 94 := rfl
theorem hep_five : hep 5 = 155 := rfl

theorem hepp_zero : hepp 0 = 0 := rfl
theorem hepp_one : hepp 1 = 1 := rfl
theorem hepp_two : hepp 2 = 18 := rfl
theorem hepp_three : hepp 3 = 66 := rfl
theorem hepp_four : hepp 4 = 160 := rfl
theorem hepp_five : hepp 5 = 315 := rfl

theorem hep_succ (n : Nat) :
    hep (n + 1) = hep n + (15 * n + 1) := rfl

theorem hepp_succ (n : Nat) :
    hepp (n + 1) = hepp n + hep (n + 1) := rfl

/-- Every heptadecagonal step adds at least 1. -/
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
    heptadecagonal number. -/
theorem hepp_gap (n : Nat) :
    hepp (n + 1) - hepp n = hep (n + 1) := by
  rw [hepp_succ]; omega

/-- The gap is heptadecagonal, with the layer index
    as witness. -/
theorem hepp_gap_is_heptadecagonal (n : Nat) :
    ∃ k, hepp (n + 1) - hepp n = hep k :=
  ⟨n + 1, hepp_gap n⟩

/-- Every step adds at least 1. -/
theorem hepp_add_one_le_succ (n : Nat) :
    hepp n + 1 <= hepp (n + 1) := by
  rw [hepp_succ]
  have h := hep_pos_succ n
  omega

/-- Every step is strict. -/
theorem hepp_strict_step (n : Nat) :
    hepp n < hepp (n + 1) := by
  have h := hepp_add_one_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem hepp_mono_step (n : Nat) :
    hepp n <= hepp (n + 1) := by
  have h := hepp_strict_step n; omega

/-- Gaps increase by exactly `15n+16`: the second
    difference is 1 modulo 15 and unbounded, unlike
    the `14n+15` second difference of hexadecagonal
    pyramidal numbers (theorem-112). -/
theorem hepp_gap_succ (n : Nat) :
    hepp (n + 2) - hepp (n + 1) =
      (hepp (n + 1) - hepp n) + (15 * n + 16) := by
  have h1 : hepp (n + 1) = hepp n + hep (n + 1) :=
    hepp_succ n
  have h2 : hepp (n + 2) =
      hepp (n + 1) + hep (n + 2) := hepp_succ (n + 1)
  have h3 : hep (n + 2) =
      hep (n + 1) + (15 * (n + 1) + 1) :=
    hep_succ (n + 1)
  omega

/-- The second difference is 1 modulo 15. -/
theorem hepp_second_diff_mod_fifteen (n : Nat) :
    ∃ k, hepp (n + 2) - hepp (n + 1) =
      (hepp (n + 1) - hepp n) + (15 * k + 1) :=
  ⟨n + 1, by have h := hepp_gap_succ n; omega⟩

/-- Linear lower bound: at least the index itself. -/
theorem le_hepp (n : Nat) : n <= hepp n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := hepp_add_one_le_succ n
    omega

/-- Monotonicity: later layers never shrink. -/
theorem hepp_mono {m n : Nat} (h : m <= n) :
    hepp m <= hepp n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := hepp_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity between distinct indices. -/
theorem hepp_strict_mono {m n : Nat} (h : m < n) :
    hepp m < hepp n := by
  have hstep := hepp_strict_step m
  have hmono : hepp (m + 1) <= hepp n := hepp_mono (by omega)
  omega

/-- 0 is hit exactly at index 0. -/
theorem hepp_eq_zero_iff (n : Nat) :
    hepp n = 0 ↔ n = 0 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ 1 <= n := by omega
    rcases hcases with rfl | hge
    · rfl
    · have h1 : hepp 1 <= hepp n := hepp_mono hge
      rw [hepp_one] at h1
      omega
  · intro h; rw [h]; rfl

/-- 1 is hit exactly at index 1. -/
theorem hepp_eq_one_iff (n : Nat) :
    hepp n = 1 ↔ n = 1 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ 2 <= n := by omega
    rcases hcases with rfl | rfl | hge
    · rw [hepp_zero] at h; omega
    · rfl
    · have h2 : hepp 2 <= hepp n := hepp_mono hge
      rw [hepp_two] at h2
      omega
  · intro h; rw [h]; rfl

/-- 18 is hit exactly at index 2. -/
theorem hepp_eq_eighteen_iff (n : Nat) :
    hepp n = 18 ↔ n = 2 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ n = 2 ∨ 3 <= n := by
      omega
    rcases hcases with rfl | rfl | rfl | hge
    · rw [hepp_zero] at h; omega
    · rw [hepp_one] at h; omega
    · rfl
    · have h3 : hepp 3 <= hepp n := hepp_mono hge
      rw [hepp_three] at h3
      omega
  · intro h; rw [h]; rfl

/-- The band 2..17 is skipped entirely: the gap
    jumps from 1 straight to 18. -/
theorem hepp_skips_two_to_seventeen (n : Nat) (k : Nat)
    (hk : 2 <= k ∧ k <= 17) : hepp n ≠ k := by
  intro h
  have hcases : n <= 1 ∨ 2 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : hepp n <= hepp 1 := hepp_mono hle
    rw [hepp_one] at hmono
    omega
  · have hmono : hepp 2 <= hepp n := hepp_mono hge
    rw [hepp_two] at hmono
    omega

/-- The band 19..65 is skipped entirely: the gap
    jumps from 18 straight to 66. -/
theorem hepp_skips_nineteen_to_sixtyfive (n : Nat)
    (k : Nat) (hk : 19 <= k ∧ k <= 65) :
    hepp n ≠ k := by
  intro h
  have hcases : n <= 2 ∨ 3 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : hepp n <= hepp 2 := hepp_mono hle
    rw [hepp_two] at hmono
    omega
  · have hmono : hepp 3 <= hepp n := hepp_mono hge
    rw [hepp_three] at hmono
    omega

/-- Not additive: `hepp (1+1) = 18` but `hepp 1 + hepp 1
    = 2`. -/
theorem hepp_not_additive :
    hepp (1 + 1) ≠ hepp 1 + hepp 1 := by decide

/-- No constant step: the first two gaps differ. -/
theorem hepp_no_constant_step :
    hepp 1 - hepp 0 ≠ hepp 2 - hepp 1 := by decide

/-- Values are unbounded. -/
theorem hepp_unbounded (b : Nat) :
    ∃ n, b < hepp n :=
  ⟨b + 1, by have h := le_hepp (b + 1); omega⟩

/-- Gaps are unbounded: the gap at layer `b`
    already exceeds `b`. -/
theorem hepp_gaps_unbounded (b : Nat) :
    ∃ n, b < hepp (n + 1) - hepp n := by
  refine ⟨b, ?_⟩
  rw [hepp_gap]
  have h := le_hep (b + 1)
  omega

end Theorem114
