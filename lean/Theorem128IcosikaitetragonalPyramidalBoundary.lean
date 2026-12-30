/- theorem-128: Nat icosikaitetragonal pyramidal
  boundary.  Icosikaitetragonal pyramidal numbers
  from scratch by stacking icosikaitetragonal
  layers.  The layer itself is built by its own
  recurrence `itetg 0 = 0`,
  `itetg (n+1) = itetg n + (22n+1)` (0, 1, 24, 69,
  136, 225, ...), and the pyramid by
  `itetp 0 = 0`, `itetp (n+1) = itetp n + itetg (n+1)`
  (0, 1, 25, 94, 230, 455, ...).  Values checked
  independently against the closed form
  `(22n^2 - 20n)/2 = 11n^2 - 10n` summed layer by
  layer.  Absence and sequence verified via GitHub
  API against main 7061281: pyramidal slots run
  theorem-120 (20-gonal), 122 (21-gonal), 124
  (22-gonal), 126 (23-gonal), so this even slot is
  the 24-gonal pyramidal family; no Theorem128
  file and no IcosikaitetragonalPyramidal file
  (only the centered Theorem109Centered
  IcosikaitetragonalBoundary).  Distinctness:
  theorem-125 is the centered triacontadigonal
  (32-gonal centred) family and theorem-126 is
  the icosikaitrigonal (23-gonal) pyramidal family
  with step `21n+1`; theorem-127's likely next
  slot in the alternating series is the centred
  triacontatrigonal (33-gonal centred) family.
  This is the even pyramidal slot, a different
  family from all three: here each gap is exactly
  an icosikaitetragonal number and the second
  difference is `22n+23`, congruent to 1 modulo
  22, growing without bound.  Also distinct from
  theorem-109 (centered icosikaitetragonal).
  Pinned: exact icosikaitetragonal gap, gaps
  increasing by exactly `22n+23`, strict steps,
  monotonicity, `n <= itetp n`, 0 hit exactly at
  index 0, 1 exactly at index 1, 25 exactly at
  index 2, the bands 2..24 and 26..93 skipped,
  not additive, no constant step, unbounded
  values and gaps.  Boundary: stacking
  icosikaitetragonal layers does not make the
  total icosikaitetragonal -- whole bands are
  jumped over.  Classical prior art.  Condition
  8: no novelty claim.  Core Lean only, no sorry,
  no imports. -/


namespace Theorem128

/-- Icosikaitetragonal numbers from scratch: seed 0,
    then each step adds `22n+1`. -/
def itetg : Nat -> Nat
  | 0 => 0
  | n + 1 => itetg n + (22 * n + 1)

/-- Icosikaitetragonal pyramidal numbers from
    scratch: seed 0, then each layer adds the
    next icosikaitetragonal number. -/
def itetp : Nat -> Nat
  | 0 => 0
  | n + 1 => itetp n + itetg (n + 1)

theorem itetg_zero : itetg 0 = 0 := rfl
theorem itetg_one : itetg 1 = 1 := rfl
theorem itetg_two : itetg 2 = 24 := rfl
theorem itetg_three : itetg 3 = 69 := rfl
theorem itetg_four : itetg 4 = 136 := rfl
theorem itetg_five : itetg 5 = 225 := rfl

theorem itetp_zero : itetp 0 = 0 := rfl
theorem itetp_one : itetp 1 = 1 := rfl
theorem itetp_two : itetp 2 = 25 := rfl
theorem itetp_three : itetp 3 = 94 := rfl
theorem itetp_four : itetp 4 = 230 := rfl
theorem itetp_five : itetp 5 = 455 := rfl

theorem itetg_succ (n : Nat) :
    itetg (n + 1) = itetg n + (22 * n + 1) := rfl

theorem itetp_succ (n : Nat) :
    itetp (n + 1) = itetp n + itetg (n + 1) := rfl

/-- Every icosikaitetragonal step adds at least 1. -/
theorem itetg_add_one_le_succ (n : Nat) :
    itetg n + 1 <= itetg (n + 1) := by
  rw [itetg_succ]; omega

/-- Linear lower bound for the layer: at least
    the index itself. -/
theorem le_itetg (n : Nat) : n <= itetg n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := itetg_add_one_le_succ n
    omega

/-- A positive layer is positive. -/
theorem itetg_pos_succ (n : Nat) :
    0 < itetg (n + 1) := by
  have h := le_itetg (n + 1)
  omega

/-- Exact gap: each step adds exactly the next
    icosikaitetragonal number. -/
theorem itetp_gap (n : Nat) :
    itetp (n + 1) - itetp n = itetg (n + 1) := by
  rw [itetp_succ]; omega

/-- The gap is icosikaitetragonal, with the layer
    index as witness. -/
theorem itetp_gap_is_icosikaitetragonal (n : Nat) :
    ∃ k, itetp (n + 1) - itetp n = itetg k :=
  ⟨n + 1, itetp_gap n⟩

/-- Every step adds at least 1. -/
theorem itetp_add_one_le_succ (n : Nat) :
    itetp n + 1 <= itetp (n + 1) := by
  rw [itetp_succ]
  have h := itetg_pos_succ n
  omega

/-- Every step is strict. -/
theorem itetp_strict_step (n : Nat) :
    itetp n < itetp (n + 1) := by
  have h := itetp_add_one_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem itetp_mono_step (n : Nat) :
    itetp n <= itetp (n + 1) := by
  have h := itetp_strict_step n; omega

/-- Gaps increase by exactly `22n+23`: the
    second difference is 1 modulo 22 and
    unbounded, unlike the `21n+22` second
    difference of icosikaitrigonal pyramidal numbers
    (theorem-126). -/
theorem itetp_gap_succ (n : Nat) :
    itetp (n + 2) - itetp (n + 1) =
      (itetp (n + 1) - itetp n) + (22 * n + 23) := by
  have h1 : itetp (n + 1) = itetp n + itetg (n + 1) :=
    itetp_succ n
  have h2 : itetp (n + 2) =
      itetp (n + 1) + itetg (n + 2) := itetp_succ (n + 1)
  have h3 : itetg (n + 2) =
      itetg (n + 1) + (22 * (n + 1) + 1) :=
    itetg_succ (n + 1)
  omega

/-- The second difference is 1 modulo 22. -/
theorem itetp_second_diff_mod_twentytwo (n : Nat) :
    ∃ k, itetp (n + 2) - itetp (n + 1) =
      (itetp (n + 1) - itetp n) + (22 * k + 1) :=
  ⟨n + 1, by have h := itetp_gap_succ n; omega⟩

/-- Linear lower bound: at least the index
    itself. -/
theorem le_itetp (n : Nat) : n <= itetp n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := itetp_add_one_le_succ n
    omega

/-- Monotonicity: later layers never shrink. -/
theorem itetp_mono {m n : Nat} (h : m <= n) :
    itetp m <= itetp n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := itetp_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity between distinct
    indices. -/
theorem itetp_strict_mono {m n : Nat} (h : m < n) :
    itetp m < itetp n := by
  have hstep := itetp_strict_step m
  have hmono : itetp (m + 1) <= itetp n :=
    itetp_mono (by omega)
  omega

/-- 0 is hit exactly at index 0. -/
theorem itetp_eq_zero_iff (n : Nat) :
    itetp n = 0 ↔ n = 0 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ 1 <= n := by omega
    rcases hcases with rfl | hge
    · rfl
    · have h1 : itetp 1 <= itetp n := itetp_mono hge
      rw [itetp_one] at h1
      omega
  · intro h; rw [h]; rfl

/-- 1 is hit exactly at index 1. -/
theorem itetp_eq_one_iff (n : Nat) :
    itetp n = 1 ↔ n = 1 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ 2 <= n := by omega
    rcases hcases with rfl | rfl | hge
    · rw [itetp_zero] at h; omega
    · rfl
    · have h2 : itetp 2 <= itetp n := itetp_mono hge
      rw [itetp_two] at h2
      omega
  · intro h; rw [h]; rfl

/-- 25 is hit exactly at index 2. -/
theorem itetp_eq_twentyfive_iff (n : Nat) :
    itetp n = 25 ↔ n = 2 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ n = 2 ∨ 3 <= n := by
      omega
    rcases hcases with rfl | rfl | rfl | hge
    · rw [itetp_zero] at h; omega
    · rw [itetp_one] at h; omega
    · rfl
    · have h3 : itetp 3 <= itetp n := itetp_mono hge
      rw [itetp_three] at h3
      omega
  · intro h; rw [h]; rfl

/-- The band 2..24 is skipped entirely: the gap
    jumps from 1 straight to 25. -/
theorem itetp_skips_two_to_twentyfour (n : Nat)
    (k : Nat) (hk : 2 <= k ∧ k <= 24) :
    itetp n ≠ k := by
  intro h
  have hcases : n <= 1 ∨ 2 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : itetp n <= itetp 1 := itetp_mono hle
    rw [itetp_one] at hmono
    omega
  · have hmono : itetp 2 <= itetp n := itetp_mono hge
    rw [itetp_two] at hmono
    omega

/-- The band 26..93 is skipped entirely: the gap
    jumps from 25 straight to 94. -/
theorem itetp_skips_twentysix_to_ninetythree
    (n : Nat) (k : Nat) (hk : 26 <= k ∧ k <= 93) :
    itetp n ≠ k := by
  intro h
  have hcases : n <= 2 ∨ 3 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : itetp n <= itetp 2 := itetp_mono hle
    rw [itetp_two] at hmono
    omega
  · have hmono : itetp 3 <= itetp n := itetp_mono hge
    rw [itetp_three] at hmono
    omega

/-- Not additive: `itetp (1+1) = 25` but
    `itetp 1 + itetp 1 = 2`. -/
theorem itetp_not_additive :
    itetp (1 + 1) ≠ itetp 1 + itetp 1 := by decide

/-- No constant step: the first two gaps
    differ. -/
theorem itetp_no_constant_step :
    itetp 1 - itetp 0 ≠ itetp 2 - itetp 1 := by decide

/-- Values are unbounded. -/
theorem itetp_unbounded (b : Nat) :
    ∃ n, b < itetp n :=
  ⟨b + 1, by have h := le_itetp (b + 1); omega⟩

/-- Gaps are unbounded: the gap at layer `b`
    already exceeds `b`. -/
theorem itetp_gaps_unbounded (b : Nat) :
    ∃ n, b < itetp (n + 1) - itetp n := by
  refine ⟨b, ?_⟩
  rw [itetp_gap]
  have h := le_itetg (b + 1)
  omega

end Theorem128
