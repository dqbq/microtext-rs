/- theorem-122: Nat icosihenagonal pyramidal
  boundary.  Icosihenagonal pyramidal numbers
  from scratch by stacking icosihenagonal
  layers.  The layer itself is built by its own
  recurrence `ihg 0 = 0`,
  `ihg (n+1) = ihg n + (19n+1)` (0, 1, 21, 60,
  118, 195, ...), and the pyramid by
  `ihp 0 = 0`, `ihp (n+1) = ihp n + ihg (n+1)`
  (0, 1, 22, 82, 200, 395, ...).  Values checked
  independently against the closed form
  `(19n^2 - 17n) / 2` summed layer by layer.
  Absence verified against the main tree: no
  Theorem122 file and no
  IcosihenagonalPyramidal file (only the
  centered Theorem103CenteredIcosihenagonal
  Boundary).  This is the next pyramidal slice
  after icosagonal theorem-120 in the
  alternating series, distinct from theorem-121
  (centered triacontagonal, 30-sided).
  Distinct from theorem-120 (icosagonal layers,
  step `18n+1`, second difference `18n+19`) and
  theorem-103 (centered icosihenagonal): here
  each gap is exactly an icosihenagonal number
  and the second difference is `19n+20`,
  congruent to 1 modulo 19, growing without
  bound.  Pinned: exact icosihenagonal gap,
  gaps increasing by exactly `19n+20`, strict
  steps, monotonicity, `n <= ihp n`, 0 hit
  exactly at index 0, 1 exactly at index 1, 22
  exactly at index 2, the bands 2..21 and
  23..81 skipped, not additive, no constant
  step, unbounded values and gaps.
  Boundary: stacking icosihenagonal layers
  does not make the total icosihenagonal --
  whole bands are jumped over.  Classical
  prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry, no imports. -/

namespace Theorem122

/-- Icosihenagonal numbers from scratch: seed 0,
    then each step adds `19n+1`. -/
def ihg : Nat -> Nat
  | 0 => 0
  | n + 1 => ihg n + (19 * n + 1)

/-- Icosihenagonal pyramidal numbers from
    scratch: seed 0, then each layer adds the
    next icosihenagonal number. -/
def ihp : Nat -> Nat
  | 0 => 0
  | n + 1 => ihp n + ihg (n + 1)

theorem ihg_zero : ihg 0 = 0 := rfl
theorem ihg_one : ihg 1 = 1 := rfl
theorem ihg_two : ihg 2 = 21 := rfl
theorem ihg_three : ihg 3 = 60 := rfl
theorem ihg_four : ihg 4 = 118 := rfl
theorem ihg_five : ihg 5 = 195 := rfl

theorem ihp_zero : ihp 0 = 0 := rfl
theorem ihp_one : ihp 1 = 1 := rfl
theorem ihp_two : ihp 2 = 22 := rfl
theorem ihp_three : ihp 3 = 82 := rfl
theorem ihp_four : ihp 4 = 200 := rfl
theorem ihp_five : ihp 5 = 395 := rfl

theorem ihg_succ (n : Nat) :
    ihg (n + 1) = ihg n + (19 * n + 1) := rfl

theorem ihp_succ (n : Nat) :
    ihp (n + 1) = ihp n + ihg (n + 1) := rfl

/-- Every icosihenagonal step adds at least 1. -/
theorem ihg_add_one_le_succ (n : Nat) :
    ihg n + 1 <= ihg (n + 1) := by
  rw [ihg_succ]; omega

/-- Linear lower bound for the layer: at least
    the index itself. -/
theorem le_ihg (n : Nat) : n <= ihg n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := ihg_add_one_le_succ n
    omega

/-- A positive layer is positive. -/
theorem ihg_pos_succ (n : Nat) :
    0 < ihg (n + 1) := by
  have h := le_ihg (n + 1)
  omega

/-- Exact gap: each step adds exactly the next
    icosihenagonal number. -/
theorem ihp_gap (n : Nat) :
    ihp (n + 1) - ihp n = ihg (n + 1) := by
  rw [ihp_succ]; omega

/-- The gap is icosihenagonal, with the layer
    index as witness. -/
theorem ihp_gap_is_icosihenagonal (n : Nat) :
    ∃ k, ihp (n + 1) - ihp n = ihg k :=
  ⟨n + 1, ihp_gap n⟩

/-- Every step adds at least 1. -/
theorem ihp_add_one_le_succ (n : Nat) :
    ihp n + 1 <= ihp (n + 1) := by
  rw [ihp_succ]
  have h := ihg_pos_succ n
  omega

/-- Every step is strict. -/
theorem ihp_strict_step (n : Nat) :
    ihp n < ihp (n + 1) := by
  have h := ihp_add_one_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem ihp_mono_step (n : Nat) :
    ihp n <= ihp (n + 1) := by
  have h := ihp_strict_step n; omega

/-- Gaps increase by exactly `19n+20`: the
    second difference is 1 modulo 19 and
    unbounded, unlike the `18n+19` second
    difference of icosagonal pyramidal numbers
    (theorem-120). -/
theorem ihp_gap_succ (n : Nat) :
    ihp (n + 2) - ihp (n + 1) =
      (ihp (n + 1) - ihp n) + (19 * n + 20) := by
  have h1 : ihp (n + 1) = ihp n + ihg (n + 1) :=
    ihp_succ n
  have h2 : ihp (n + 2) =
      ihp (n + 1) + ihg (n + 2) := ihp_succ (n + 1)
  have h3 : ihg (n + 2) =
      ihg (n + 1) + (19 * (n + 1) + 1) :=
    ihg_succ (n + 1)
  omega

/-- The second difference is 1 modulo 19. -/
theorem ihp_second_diff_mod_nineteen (n : Nat) :
    ∃ k, ihp (n + 2) - ihp (n + 1) =
      (ihp (n + 1) - ihp n) + (19 * k + 1) :=
  ⟨n + 1, by have h := ihp_gap_succ n; omega⟩

/-- Linear lower bound: at least the index
    itself. -/
theorem le_ihp (n : Nat) : n <= ihp n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := ihp_add_one_le_succ n
    omega

/-- Monotonicity: later layers never shrink. -/
theorem ihp_mono {m n : Nat} (h : m <= n) :
    ihp m <= ihp n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := ihp_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity between distinct
    indices. -/
theorem ihp_strict_mono {m n : Nat} (h : m < n) :
    ihp m < ihp n := by
  have hstep := ihp_strict_step m
  have hmono : ihp (m + 1) <= ihp n :=
    ihp_mono (by omega)
  omega

/-- 0 is hit exactly at index 0. -/
theorem ihp_eq_zero_iff (n : Nat) :
    ihp n = 0 ↔ n = 0 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ 1 <= n := by omega
    rcases hcases with rfl | hge
    · rfl
    · have h1 : ihp 1 <= ihp n := ihp_mono hge
      rw [ihp_one] at h1
      omega
  · intro h; rw [h]; rfl

/-- 1 is hit exactly at index 1. -/
theorem ihp_eq_one_iff (n : Nat) :
    ihp n = 1 ↔ n = 1 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ 2 <= n := by omega
    rcases hcases with rfl | rfl | hge
    · rw [ihp_zero] at h; omega
    · rfl
    · have h2 : ihp 2 <= ihp n := ihp_mono hge
      rw [ihp_two] at h2
      omega
  · intro h; rw [h]; rfl

/-- 22 is hit exactly at index 2. -/
theorem ihp_eq_twentytwo_iff (n : Nat) :
    ihp n = 22 ↔ n = 2 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ n = 2 ∨ 3 <= n := by
      omega
    rcases hcases with rfl | rfl | rfl | hge
    · rw [ihp_zero] at h; omega
    · rw [ihp_one] at h; omega
    · rfl
    · have h3 : ihp 3 <= ihp n := ihp_mono hge
      rw [ihp_three] at h3
      omega
  · intro h; rw [h]; rfl

/-- The band 2..21 is skipped entirely: the gap
    jumps from 1 straight to 22. -/
theorem ihp_skips_two_to_twentyone (n : Nat)
    (k : Nat) (hk : 2 <= k ∧ k <= 21) :
    ihp n ≠ k := by
  intro h
  have hcases : n <= 1 ∨ 2 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : ihp n <= ihp 1 := ihp_mono hle
    rw [ihp_one] at hmono
    omega
  · have hmono : ihp 2 <= ihp n := ihp_mono hge
    rw [ihp_two] at hmono
    omega

/-- The band 23..81 is skipped entirely: the gap
    jumps from 22 straight to 82. -/
theorem ihp_skips_twentythree_to_eightyone
    (n : Nat) (k : Nat) (hk : 23 <= k ∧ k <= 81) :
    ihp n ≠ k := by
  intro h
  have hcases : n <= 2 ∨ 3 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : ihp n <= ihp 2 := ihp_mono hle
    rw [ihp_two] at hmono
    omega
  · have hmono : ihp 3 <= ihp n := ihp_mono hge
    rw [ihp_three] at hmono
    omega

/-- Not additive: `ihp (1+1) = 22` but
    `ihp 1 + ihp 1 = 2`. -/
theorem ihp_not_additive :
    ihp (1 + 1) ≠ ihp 1 + ihp 1 := by decide

/-- No constant step: the first two gaps
    differ. -/
theorem ihp_no_constant_step :
    ihp 1 - ihp 0 ≠ ihp 2 - ihp 1 := by decide

/-- Values are unbounded. -/
theorem ihp_unbounded (b : Nat) :
    ∃ n, b < ihp n :=
  ⟨b + 1, by have h := le_ihp (b + 1); omega⟩

/-- Gaps are unbounded: the gap at layer `b`
    already exceeds `b`. -/
theorem ihp_gaps_unbounded (b : Nat) :
    ∃ n, b < ihp (n + 1) - ihp n := by
  refine ⟨b, ?_⟩
  rw [ihp_gap]
  have h := le_ihg (b + 1)
  omega

end Theorem122
