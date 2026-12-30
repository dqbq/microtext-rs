/- theorem-124: Nat icosikaidigonal pyramidal
  boundary.  Icosikaidigonal pyramidal numbers
  from scratch by stacking icosikaidigonal
  layers.  The layer itself is built by its own
  recurrence `idg 0 = 0`,
  `idg (n+1) = idg n + (20n+1)` (0, 1, 22, 63,
  124, 205, ...), and the pyramid by
  `idp 0 = 0`, `idp (n+1) = idp n + idg (n+1)`
  (0, 1, 23, 86, 210, 415, ...).  Values checked
  independently against the closed form
  `10n^2 - 9n` summed layer by layer.
  Absence verified against the main tree: no
  Theorem124 file and no
  IcosikaidigonalPyramidal file (only the
  centered Theorem105CenteredIcosikaidigonal
  Boundary).  This is the next pyramidal slice
  after icosihenagonal theorem-122 in the
  alternating series, distinct from theorem-123
  (the odd centred slot; this is the even
  pyramidal slot).
  Distinct from theorem-122 (icosihenagonal
  layers, step `19n+1`, second difference
  `19n+20`) and theorem-105 (centered
  icosikaidigonal): here each gap is exactly an
  icosikaidigonal number and the second
  difference is `20n+21`, congruent to 1 modulo
  20, growing without bound.  Pinned: exact
  icosikaidigonal gap, gaps increasing by
  exactly `20n+21`, strict steps, monotonicity,
  `n <= idp n`, 0 hit exactly at index 0, 1
  exactly at index 1, 23 exactly at index 2, the
  bands 2..22 and 24..85 skipped, not additive,
  no constant step, unbounded values and gaps.
  Boundary: stacking icosikaidigonal layers
  does not make the total icosikaidigonal --
  whole bands are jumped over.  Classical
  prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry, no imports. -/

namespace Theorem124

/-- Icosikaidigonal numbers from scratch: seed 0,
    then each step adds `20n+1`. -/
def idg : Nat -> Nat
  | 0 => 0
  | n + 1 => idg n + (20 * n + 1)

/-- Icosikaidigonal pyramidal numbers from
    scratch: seed 0, then each layer adds the
    next icosikaidigonal number. -/
def idp : Nat -> Nat
  | 0 => 0
  | n + 1 => idp n + idg (n + 1)

theorem idg_zero : idg 0 = 0 := rfl
theorem idg_one : idg 1 = 1 := rfl
theorem idg_two : idg 2 = 22 := rfl
theorem idg_three : idg 3 = 63 := rfl
theorem idg_four : idg 4 = 124 := rfl
theorem idg_five : idg 5 = 205 := rfl

theorem idp_zero : idp 0 = 0 := rfl
theorem idp_one : idp 1 = 1 := rfl
theorem idp_two : idp 2 = 23 := rfl
theorem idp_three : idp 3 = 86 := rfl
theorem idp_four : idp 4 = 210 := rfl
theorem idp_five : idp 5 = 415 := rfl

theorem idg_succ (n : Nat) :
    idg (n + 1) = idg n + (20 * n + 1) := rfl

theorem idp_succ (n : Nat) :
    idp (n + 1) = idp n + idg (n + 1) := rfl

/-- Every icosikaidigonal step adds at least 1. -/
theorem idg_add_one_le_succ (n : Nat) :
    idg n + 1 <= idg (n + 1) := by
  rw [idg_succ]; omega

/-- Linear lower bound for the layer: at least
    the index itself. -/
theorem le_idg (n : Nat) : n <= idg n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := idg_add_one_le_succ n
    omega

/-- A positive layer is positive. -/
theorem idg_pos_succ (n : Nat) :
    0 < idg (n + 1) := by
  have h := le_idg (n + 1)
  omega

/-- Exact gap: each step adds exactly the next
    icosikaidigonal number. -/
theorem idp_gap (n : Nat) :
    idp (n + 1) - idp n = idg (n + 1) := by
  rw [idp_succ]; omega

/-- The gap is icosikaidigonal, with the layer
    index as witness. -/
theorem idp_gap_is_icosikaidigonal (n : Nat) :
    ∃ k, idp (n + 1) - idp n = idg k :=
  ⟨n + 1, idp_gap n⟩

/-- Every step adds at least 1. -/
theorem idp_add_one_le_succ (n : Nat) :
    idp n + 1 <= idp (n + 1) := by
  rw [idp_succ]
  have h := idg_pos_succ n
  omega

/-- Every step is strict. -/
theorem idp_strict_step (n : Nat) :
    idp n < idp (n + 1) := by
  have h := idp_add_one_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem idp_mono_step (n : Nat) :
    idp n <= idp (n + 1) := by
  have h := idp_strict_step n; omega

/-- Gaps increase by exactly `20n+21`: the
    second difference is 1 modulo 20 and
    unbounded, unlike the `19n+20` second
    difference of icosihenagonal pyramidal numbers
    (theorem-122). -/
theorem idp_gap_succ (n : Nat) :
    idp (n + 2) - idp (n + 1) =
      (idp (n + 1) - idp n) + (20 * n + 21) := by
  have h1 : idp (n + 1) = idp n + idg (n + 1) :=
    idp_succ n
  have h2 : idp (n + 2) =
      idp (n + 1) + idg (n + 2) := idp_succ (n + 1)
  have h3 : idg (n + 2) =
      idg (n + 1) + (20 * (n + 1) + 1) :=
    idg_succ (n + 1)
  omega

/-- The second difference is 1 modulo 20. -/
theorem idp_second_diff_mod_twenty (n : Nat) :
    ∃ k, idp (n + 2) - idp (n + 1) =
      (idp (n + 1) - idp n) + (20 * k + 1) :=
  ⟨n + 1, by have h := idp_gap_succ n; omega⟩

/-- Linear lower bound: at least the index
    itself. -/
theorem le_idp (n : Nat) : n <= idp n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := idp_add_one_le_succ n
    omega

/-- Monotonicity: later layers never shrink. -/
theorem idp_mono {m n : Nat} (h : m <= n) :
    idp m <= idp n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := idp_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity between distinct
    indices. -/
theorem idp_strict_mono {m n : Nat} (h : m < n) :
    idp m < idp n := by
  have hstep := idp_strict_step m
  have hmono : idp (m + 1) <= idp n :=
    idp_mono (by omega)
  omega

/-- 0 is hit exactly at index 0. -/
theorem idp_eq_zero_iff (n : Nat) :
    idp n = 0 ↔ n = 0 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ 1 <= n := by omega
    rcases hcases with rfl | hge
    · rfl
    · have h1 : idp 1 <= idp n := idp_mono hge
      rw [idp_one] at h1
      omega
  · intro h; rw [h]; rfl

/-- 1 is hit exactly at index 1. -/
theorem idp_eq_one_iff (n : Nat) :
    idp n = 1 ↔ n = 1 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ 2 <= n := by omega
    rcases hcases with rfl | rfl | hge
    · rw [idp_zero] at h; omega
    · rfl
    · have h2 : idp 2 <= idp n := idp_mono hge
      rw [idp_two] at h2
      omega
  · intro h; rw [h]; rfl

/-- 23 is hit exactly at index 2. -/
theorem idp_eq_twentythree_iff (n : Nat) :
    idp n = 23 ↔ n = 2 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ n = 2 ∨ 3 <= n := by
      omega
    rcases hcases with rfl | rfl | rfl | hge
    · rw [idp_zero] at h; omega
    · rw [idp_one] at h; omega
    · rfl
    · have h3 : idp 3 <= idp n := idp_mono hge
      rw [idp_three] at h3
      omega
  · intro h; rw [h]; rfl

/-- The band 2..22 is skipped entirely: the gap
    jumps from 1 straight to 23. -/
theorem idp_skips_two_to_twentytwo (n : Nat)
    (k : Nat) (hk : 2 <= k ∧ k <= 22) :
    idp n ≠ k := by
  intro h
  have hcases : n <= 1 ∨ 2 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : idp n <= idp 1 := idp_mono hle
    rw [idp_one] at hmono
    omega
  · have hmono : idp 2 <= idp n := idp_mono hge
    rw [idp_two] at hmono
    omega

/-- The band 24..85 is skipped entirely: the gap
    jumps from 23 straight to 86. -/
theorem idp_skips_twentyfour_to_eightyfive
    (n : Nat) (k : Nat) (hk : 24 <= k ∧ k <= 85) :
    idp n ≠ k := by
  intro h
  have hcases : n <= 2 ∨ 3 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : idp n <= idp 2 := idp_mono hle
    rw [idp_two] at hmono
    omega
  · have hmono : idp 3 <= idp n := idp_mono hge
    rw [idp_three] at hmono
    omega

/-- Not additive: `idp (1+1) = 23` but
    `idp 1 + idp 1 = 2`. -/
theorem idp_not_additive :
    idp (1 + 1) ≠ idp 1 + idp 1 := by decide

/-- No constant step: the first two gaps
    differ. -/
theorem idp_no_constant_step :
    idp 1 - idp 0 ≠ idp 2 - idp 1 := by decide

/-- Values are unbounded. -/
theorem idp_unbounded (b : Nat) :
    ∃ n, b < idp n :=
  ⟨b + 1, by have h := le_idp (b + 1); omega⟩

/-- Gaps are unbounded: the gap at layer `b`
    already exceeds `b`. -/
theorem idp_gaps_unbounded (b : Nat) :
    ∃ n, b < idp (n + 1) - idp n := by
  refine ⟨b, ?_⟩
  rw [idp_gap]
  have h := le_idg (b + 1)
  omega

end Theorem124
