/- theorem-120: Nat icosagonal pyramidal boundary.
  Icosagonal pyramidal numbers from scratch by
  stacking icosagonal layers.  The layer itself
  is built by its own recurrence `ico 0 = 0`,
  `ico (n+1) = ico n + (18n+1)` (0, 1, 20, 57,
  112, 185, ...), and the pyramid by `icop 0 = 0`,
  `icop (n+1) = icop n + ico (n+1)` (0, 1, 21,
  78, 190, 375, ...).  Values checked independently
  against the closed form `9n^2 - 8n` summed layer
  by layer.  Absence verified against the main tree
  at 9c142c8: no Theorem119/120 file and no
  IcosagonalPyramidal file (only the centered
  Theorem101CenteredIcosagonalBoundary).  This is
  the next pyramidal slice after nonadecagonal
  theorem-118 in the alternating series.
  Distinct from theorem-118 (nonadecagonal layers,
  step `17n+1`, second difference `17n+18`) and
  theorem-101 (centered icosagonal): here each
  gap is exactly an icosagonal number and the
  second difference is `18n+19`, congruent to 1
  modulo 18, growing without bound.  Pinned: exact
  icosagonal gap, gaps increasing by exactly
  `18n+19`, strict steps, monotonicity,
  `n <= icop n`, 0 hit exactly at index 0, 1
  exactly at index 1, 21 exactly at index 2, the
  bands 2..20 and 22..77 skipped, not additive, no
  constant step, unbounded values and gaps.
  Boundary: stacking icosagonal layers does not
  make the total icosagonal -- whole bands are
  jumped over.  Classical prior art.  Condition 8:
  no novelty claim.  Core Lean only, no sorry, no
  imports. -/

namespace Theorem120

/-- Icosagonal numbers from scratch: seed 0, then
    each step adds `18n+1`. -/
def ico : Nat -> Nat
  | 0 => 0
  | n + 1 => ico n + (18 * n + 1)

/-- Icosagonal pyramidal numbers from scratch:
    seed 0, then each layer adds the next
    icosagonal number. -/
def icop : Nat -> Nat
  | 0 => 0
  | n + 1 => icop n + ico (n + 1)

theorem ico_zero : ico 0 = 0 := rfl
theorem ico_one : ico 1 = 1 := rfl
theorem ico_two : ico 2 = 20 := rfl
theorem ico_three : ico 3 = 57 := rfl
theorem ico_four : ico 4 = 112 := rfl
theorem ico_five : ico 5 = 185 := rfl

theorem icop_zero : icop 0 = 0 := rfl
theorem icop_one : icop 1 = 1 := rfl
theorem icop_two : icop 2 = 21 := rfl
theorem icop_three : icop 3 = 78 := rfl
theorem icop_four : icop 4 = 190 := rfl
theorem icop_five : icop 5 = 375 := rfl

theorem ico_succ (n : Nat) :
    ico (n + 1) = ico n + (18 * n + 1) := rfl

theorem icop_succ (n : Nat) :
    icop (n + 1) = icop n + ico (n + 1) := rfl

/-- Every icosagonal step adds at least 1. -/
theorem ico_add_one_le_succ (n : Nat) :
    ico n + 1 <= ico (n + 1) := by
  rw [ico_succ]; omega

/-- Linear lower bound for the layer: at least the
    index itself. -/
theorem le_ico (n : Nat) : n <= ico n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := ico_add_one_le_succ n
    omega

/-- A positive layer is positive. -/
theorem ico_pos_succ (n : Nat) :
    0 < ico (n + 1) := by
  have h := le_ico (n + 1)
  omega

/-- Exact gap: each step adds exactly the next
    icosagonal number. -/
theorem icop_gap (n : Nat) :
    icop (n + 1) - icop n = ico (n + 1) := by
  rw [icop_succ]; omega

/-- The gap is icosagonal, with the layer index
    as witness. -/
theorem icop_gap_is_icosagonal (n : Nat) :
    ∃ k, icop (n + 1) - icop n = ico k :=
  ⟨n + 1, icop_gap n⟩

/-- Every step adds at least 1. -/
theorem icop_add_one_le_succ (n : Nat) :
    icop n + 1 <= icop (n + 1) := by
  rw [icop_succ]
  have h := ico_pos_succ n
  omega

/-- Every step is strict. -/
theorem icop_strict_step (n : Nat) :
    icop n < icop (n + 1) := by
  have h := icop_add_one_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem icop_mono_step (n : Nat) :
    icop n <= icop (n + 1) := by
  have h := icop_strict_step n; omega

/-- Gaps increase by exactly `18n+19`: the second
    difference is 1 modulo 18 and unbounded, unlike
    the `17n+18` second difference of nonadecagonal
    pyramidal numbers (theorem-118). -/
theorem icop_gap_succ (n : Nat) :
    icop (n + 2) - icop (n + 1) =
      (icop (n + 1) - icop n) + (18 * n + 19) := by
  have h1 : icop (n + 1) = icop n + ico (n + 1) :=
    icop_succ n
  have h2 : icop (n + 2) =
      icop (n + 1) + ico (n + 2) := icop_succ (n + 1)
  have h3 : ico (n + 2) =
      ico (n + 1) + (18 * (n + 1) + 1) :=
    ico_succ (n + 1)
  omega

/-- The second difference is 1 modulo 18. -/
theorem icop_second_diff_mod_eighteen (n : Nat) :
    ∃ k, icop (n + 2) - icop (n + 1) =
      (icop (n + 1) - icop n) + (18 * k + 1) :=
  ⟨n + 1, by have h := icop_gap_succ n; omega⟩

/-- Linear lower bound: at least the index itself. -/
theorem le_icop (n : Nat) : n <= icop n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := icop_add_one_le_succ n
    omega

/-- Monotonicity: later layers never shrink. -/
theorem icop_mono {m n : Nat} (h : m <= n) :
    icop m <= icop n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := icop_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity between distinct indices. -/
theorem icop_strict_mono {m n : Nat} (h : m < n) :
    icop m < icop n := by
  have hstep := icop_strict_step m
  have hmono : icop (m + 1) <= icop n :=
    icop_mono (by omega)
  omega

/-- 0 is hit exactly at index 0. -/
theorem icop_eq_zero_iff (n : Nat) :
    icop n = 0 ↔ n = 0 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ 1 <= n := by omega
    rcases hcases with rfl | hge
    · rfl
    · have h1 : icop 1 <= icop n := icop_mono hge
      rw [icop_one] at h1
      omega
  · intro h; rw [h]; rfl

/-- 1 is hit exactly at index 1. -/
theorem icop_eq_one_iff (n : Nat) :
    icop n = 1 ↔ n = 1 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ 2 <= n := by omega
    rcases hcases with rfl | rfl | hge
    · rw [icop_zero] at h; omega
    · rfl
    · have h2 : icop 2 <= icop n := icop_mono hge
      rw [icop_two] at h2
      omega
  · intro h; rw [h]; rfl

/-- 21 is hit exactly at index 2. -/
theorem icop_eq_twentyone_iff (n : Nat) :
    icop n = 21 ↔ n = 2 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ n = 2 ∨ 3 <= n := by
      omega
    rcases hcases with rfl | rfl | rfl | hge
    · rw [icop_zero] at h; omega
    · rw [icop_one] at h; omega
    · rfl
    · have h3 : icop 3 <= icop n := icop_mono hge
      rw [icop_three] at h3
      omega
  · intro h; rw [h]; rfl

/-- The band 2..20 is skipped entirely: the gap
    jumps from 1 straight to 21. -/
theorem icop_skips_two_to_twenty (n : Nat)
    (k : Nat) (hk : 2 <= k ∧ k <= 20) :
    icop n ≠ k := by
  intro h
  have hcases : n <= 1 ∨ 2 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : icop n <= icop 1 := icop_mono hle
    rw [icop_one] at hmono
    omega
  · have hmono : icop 2 <= icop n := icop_mono hge
    rw [icop_two] at hmono
    omega

/-- The band 22..77 is skipped entirely: the gap
    jumps from 21 straight to 78. -/
theorem icop_skips_twentytwo_to_seventyseven
    (n : Nat) (k : Nat) (hk : 22 <= k ∧ k <= 77) :
    icop n ≠ k := by
  intro h
  have hcases : n <= 2 ∨ 3 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : icop n <= icop 2 := icop_mono hle
    rw [icop_two] at hmono
    omega
  · have hmono : icop 3 <= icop n := icop_mono hge
    rw [icop_three] at hmono
    omega

/-- Not additive: `icop (1+1) = 21` but
    `icop 1 + icop 1 = 2`. -/
theorem icop_not_additive :
    icop (1 + 1) ≠ icop 1 + icop 1 := by decide

/-- No constant step: the first two gaps differ. -/
theorem icop_no_constant_step :
    icop 1 - icop 0 ≠ icop 2 - icop 1 := by decide

/-- Values are unbounded. -/
theorem icop_unbounded (b : Nat) :
    ∃ n, b < icop n :=
  ⟨b + 1, by have h := le_icop (b + 1); omega⟩

/-- Gaps are unbounded: the gap at layer `b`
    already exceeds `b`. -/
theorem icop_gaps_unbounded (b : Nat) :
    ∃ n, b < icop (n + 1) - icop n := by
  refine ⟨b, ?_⟩
  rw [icop_gap]
  have h := le_ico (b + 1)
  omega

end Theorem120
