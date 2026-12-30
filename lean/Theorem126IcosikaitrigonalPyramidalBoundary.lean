/- theorem-126: Nat icosikaitrigonal pyramidal
  boundary.  Icosikaitrigonal pyramidal numbers
  from scratch by stacking icosikaitrigonal
  layers.  The layer itself is built by its own
  recurrence `itg 0 = 0`,
  `itg (n+1) = itg n + (21n+1)` (0, 1, 23, 66,
  130, 215, ...), and the pyramid by
  `itp 0 = 0`, `itp (n+1) = itp n + itg (n+1)`
  (0, 1, 24, 90, 220, 435, ...).  Values checked
  independently against the closed form
  `(21n^2 - 19n)/2` summed layer by layer.
  Absence verified via GitHub API against main
  c46fe27: no Theorem125 or Theorem126 file, no
  IcosikaitrigonalPyramidal file (only the
  centered Theorem107CenteredIcosikaitrigonal
  Boundary), and no Triacontadigonal file.
  Distinctness: theorem-123 is the centered
  triacontahenagonal (31-gonal centred) family
  and theorem-124 is the icosikaidigonal
  (22-gonal) pyramidal family with step
  `20n+1`; theorem-125's likely next slot in the
  alternating series is the centred
  triacontadigonal (32-gonal centred) family.
  This is the even pyramidal slot, a different
  family from all three: here each gap is
  exactly an icosikaitrigonal number and the
  second difference is `21n+22`, congruent to 1
  modulo 21, growing without bound.  Also
  distinct from theorem-107 (centered
  icosikaitrigonal).  Pinned: exact
  icosikaitrigonal gap, gaps increasing by
  exactly `21n+22`, strict steps, monotonicity,
  `n <= itp n`, 0 hit exactly at index 0, 1
  exactly at index 1, 24 exactly at index 2, the
  bands 2..23 and 25..89 skipped, not additive,
  no constant step, unbounded values and gaps.
  Boundary: stacking icosikaitrigonal layers
  does not make the total icosikaitrigonal --
  whole bands are jumped over.  Classical
  prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry, no imports. -/

namespace Theorem126

/-- Icosikaitrigonal numbers from scratch: seed 0,
    then each step adds `21n+1`. -/
def itg : Nat -> Nat
  | 0 => 0
  | n + 1 => itg n + (21 * n + 1)

/-- Icosikaitrigonal pyramidal numbers from
    scratch: seed 0, then each layer adds the
    next icosikaitrigonal number. -/
def itp : Nat -> Nat
  | 0 => 0
  | n + 1 => itp n + itg (n + 1)

theorem itg_zero : itg 0 = 0 := rfl
theorem itg_one : itg 1 = 1 := rfl
theorem itg_two : itg 2 = 23 := rfl
theorem itg_three : itg 3 = 66 := rfl
theorem itg_four : itg 4 = 130 := rfl
theorem itg_five : itg 5 = 215 := rfl

theorem itp_zero : itp 0 = 0 := rfl
theorem itp_one : itp 1 = 1 := rfl
theorem itp_two : itp 2 = 24 := rfl
theorem itp_three : itp 3 = 90 := rfl
theorem itp_four : itp 4 = 220 := rfl
theorem itp_five : itp 5 = 435 := rfl

theorem itg_succ (n : Nat) :
    itg (n + 1) = itg n + (21 * n + 1) := rfl

theorem itp_succ (n : Nat) :
    itp (n + 1) = itp n + itg (n + 1) := rfl

/-- Every icosikaitrigonal step adds at least 1. -/
theorem itg_add_one_le_succ (n : Nat) :
    itg n + 1 <= itg (n + 1) := by
  rw [itg_succ]; omega

/-- Linear lower bound for the layer: at least
    the index itself. -/
theorem le_itg (n : Nat) : n <= itg n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := itg_add_one_le_succ n
    omega

/-- A positive layer is positive. -/
theorem itg_pos_succ (n : Nat) :
    0 < itg (n + 1) := by
  have h := le_itg (n + 1)
  omega

/-- Exact gap: each step adds exactly the next
    icosikaitrigonal number. -/
theorem itp_gap (n : Nat) :
    itp (n + 1) - itp n = itg (n + 1) := by
  rw [itp_succ]; omega

/-- The gap is icosikaitrigonal, with the layer
    index as witness. -/
theorem itp_gap_is_icosikaitrigonal (n : Nat) :
    ∃ k, itp (n + 1) - itp n = itg k :=
  ⟨n + 1, itp_gap n⟩

/-- Every step adds at least 1. -/
theorem itp_add_one_le_succ (n : Nat) :
    itp n + 1 <= itp (n + 1) := by
  rw [itp_succ]
  have h := itg_pos_succ n
  omega

/-- Every step is strict. -/
theorem itp_strict_step (n : Nat) :
    itp n < itp (n + 1) := by
  have h := itp_add_one_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem itp_mono_step (n : Nat) :
    itp n <= itp (n + 1) := by
  have h := itp_strict_step n; omega

/-- Gaps increase by exactly `21n+22`: the
    second difference is 1 modulo 21 and
    unbounded, unlike the `20n+21` second
    difference of icosikaidigonal pyramidal numbers
    (theorem-124). -/
theorem itp_gap_succ (n : Nat) :
    itp (n + 2) - itp (n + 1) =
      (itp (n + 1) - itp n) + (21 * n + 22) := by
  have h1 : itp (n + 1) = itp n + itg (n + 1) :=
    itp_succ n
  have h2 : itp (n + 2) =
      itp (n + 1) + itg (n + 2) := itp_succ (n + 1)
  have h3 : itg (n + 2) =
      itg (n + 1) + (21 * (n + 1) + 1) :=
    itg_succ (n + 1)
  omega

/-- The second difference is 1 modulo 21. -/
theorem itp_second_diff_mod_twentyone (n : Nat) :
    ∃ k, itp (n + 2) - itp (n + 1) =
      (itp (n + 1) - itp n) + (21 * k + 1) :=
  ⟨n + 1, by have h := itp_gap_succ n; omega⟩

/-- Linear lower bound: at least the index
    itself. -/
theorem le_itp (n : Nat) : n <= itp n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := itp_add_one_le_succ n
    omega

/-- Monotonicity: later layers never shrink. -/
theorem itp_mono {m n : Nat} (h : m <= n) :
    itp m <= itp n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := itp_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity between distinct
    indices. -/
theorem itp_strict_mono {m n : Nat} (h : m < n) :
    itp m < itp n := by
  have hstep := itp_strict_step m
  have hmono : itp (m + 1) <= itp n :=
    itp_mono (by omega)
  omega

/-- 0 is hit exactly at index 0. -/
theorem itp_eq_zero_iff (n : Nat) :
    itp n = 0 ↔ n = 0 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ 1 <= n := by omega
    rcases hcases with rfl | hge
    · rfl
    · have h1 : itp 1 <= itp n := itp_mono hge
      rw [itp_one] at h1
      omega
  · intro h; rw [h]; rfl

/-- 1 is hit exactly at index 1. -/
theorem itp_eq_one_iff (n : Nat) :
    itp n = 1 ↔ n = 1 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ 2 <= n := by omega
    rcases hcases with rfl | rfl | hge
    · rw [itp_zero] at h; omega
    · rfl
    · have h2 : itp 2 <= itp n := itp_mono hge
      rw [itp_two] at h2
      omega
  · intro h; rw [h]; rfl

/-- 24 is hit exactly at index 2. -/
theorem itp_eq_twentyfour_iff (n : Nat) :
    itp n = 24 ↔ n = 2 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ n = 2 ∨ 3 <= n := by
      omega
    rcases hcases with rfl | rfl | rfl | hge
    · rw [itp_zero] at h; omega
    · rw [itp_one] at h; omega
    · rfl
    · have h3 : itp 3 <= itp n := itp_mono hge
      rw [itp_three] at h3
      omega
  · intro h; rw [h]; rfl

/-- The band 2..23 is skipped entirely: the gap
    jumps from 1 straight to 24. -/
theorem itp_skips_two_to_twentythree (n : Nat)
    (k : Nat) (hk : 2 <= k ∧ k <= 23) :
    itp n ≠ k := by
  intro h
  have hcases : n <= 1 ∨ 2 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : itp n <= itp 1 := itp_mono hle
    rw [itp_one] at hmono
    omega
  · have hmono : itp 2 <= itp n := itp_mono hge
    rw [itp_two] at hmono
    omega

/-- The band 25..89 is skipped entirely: the gap
    jumps from 24 straight to 90. -/
theorem itp_skips_twentyfive_to_eightynine
    (n : Nat) (k : Nat) (hk : 25 <= k ∧ k <= 89) :
    itp n ≠ k := by
  intro h
  have hcases : n <= 2 ∨ 3 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : itp n <= itp 2 := itp_mono hle
    rw [itp_two] at hmono
    omega
  · have hmono : itp 3 <= itp n := itp_mono hge
    rw [itp_three] at hmono
    omega

/-- Not additive: `itp (1+1) = 24` but
    `itp 1 + itp 1 = 2`. -/
theorem itp_not_additive :
    itp (1 + 1) ≠ itp 1 + itp 1 := by decide

/-- No constant step: the first two gaps
    differ. -/
theorem itp_no_constant_step :
    itp 1 - itp 0 ≠ itp 2 - itp 1 := by decide

/-- Values are unbounded. -/
theorem itp_unbounded (b : Nat) :
    ∃ n, b < itp n :=
  ⟨b + 1, by have h := le_itp (b + 1); omega⟩

/-- Gaps are unbounded: the gap at layer `b`
    already exceeds `b`. -/
theorem itp_gaps_unbounded (b : Nat) :
    ∃ n, b < itp (n + 1) - itp n := by
  refine ⟨b, ?_⟩
  rw [itp_gap]
  have h := le_itg (b + 1)
  omega

end Theorem126
