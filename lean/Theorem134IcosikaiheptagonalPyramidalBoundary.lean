/- theorem-134: Nat icosikaiheptagonal pyramidal
  boundary.  Icosikaiheptagonal pyramidal numbers
  from scratch by stacking icosikaiheptagonal
  layers.  The layer itself is built by its own
  recurrence `ihepg 0 = 0`,
  `ihepg (n+1) = ihepg n + (25n+1)` (0, 1, 27, 78,
  154, 255, ...), and the pyramid by
  `ihepp 0 = 0`, `ihepp (n+1) = ihepp n + ihepg (n+1)`
  (0, 1, 28, 106, 260, 515, ...).  Values checked
  independently against the closed form
  `(25n^2 - 23n)/2` summed layer by layer.
  Absence verified via GitHub API tree against
  main dd9e324: no Theorem134 file and no
  IcosikaiheptagonalPyramidal file (only the
  centred Theorem115CenteredIcosikaiheptagonal
  Boundary); latest landed pyramidal slot is
  theorem-128 (24-gonal), with theorem-130
  (25-gonal pyramidal), theorem-131 (centred
  slot) and theorem-132 (26-gonal pyramidal)
  held, and theorem-133 the centred
  hexatriacontagonal (36-gonal) family, so this
  slot is the 27-gonal pyramidal family.
  Distinctness: held theorem-132 is the
  26-gonal pyramidal family with step `24n+1`
  and theorem-133 is centred 36-gonal; here
  each gap is exactly an icosikaiheptagonal
  number and the second difference is `25n+26`,
  congruent to 1 modulo 25, growing without
  bound.  Also distinct from theorem-115
  (centred icosikaiheptagonal).  Pinned: exact
  icosikaiheptagonal gap, gaps increasing by
  exactly `25n+26`, strict steps, monotonicity,
  `n <= ihepp n`, 0 hit exactly at index 0, 1
  exactly at index 1, 28 exactly at index 2,
  the bands 2..27 and 29..105 skipped, not
  additive, no constant step, unbounded values
  and gaps.  Boundary: stacking
  icosikaiheptagonal layers does not make the
  total icosikaiheptagonal -- whole bands are
  jumped over.  Classical prior art.  Condition
  8: no novelty claim.  Core Lean only, no sorry,
  no imports. -/


namespace Theorem134

/-- Icosikaiheptagonal numbers from scratch: seed 0,
    then each step adds `25n+1`. -/
def ihepg : Nat -> Nat
  | 0 => 0
  | n + 1 => ihepg n + (25 * n + 1)

/-- Icosikaiheptagonal pyramidal numbers from
    scratch: seed 0, then each layer adds the
    next icosikaiheptagonal number. -/
def ihepp : Nat -> Nat
  | 0 => 0
  | n + 1 => ihepp n + ihepg (n + 1)

theorem ihepg_zero : ihepg 0 = 0 := rfl
theorem ihepg_one : ihepg 1 = 1 := rfl
theorem ihepg_two : ihepg 2 = 27 := rfl
theorem ihepg_three : ihepg 3 = 78 := rfl
theorem ihepg_four : ihepg 4 = 154 := rfl
theorem ihepg_five : ihepg 5 = 255 := rfl

theorem ihepp_zero : ihepp 0 = 0 := rfl
theorem ihepp_one : ihepp 1 = 1 := rfl
theorem ihepp_two : ihepp 2 = 28 := rfl
theorem ihepp_three : ihepp 3 = 106 := rfl
theorem ihepp_four : ihepp 4 = 260 := rfl
theorem ihepp_five : ihepp 5 = 515 := rfl

theorem ihepg_succ (n : Nat) :
    ihepg (n + 1) = ihepg n + (25 * n + 1) := rfl

theorem ihepp_succ (n : Nat) :
    ihepp (n + 1) = ihepp n + ihepg (n + 1) := rfl

/-- Every icosikaiheptagonal step adds at least 1. -/
theorem ihepg_add_one_le_succ (n : Nat) :
    ihepg n + 1 <= ihepg (n + 1) := by
  rw [ihepg_succ]; omega

/-- Linear lower bound for the layer: at least
    the index itself. -/
theorem le_ihepg (n : Nat) : n <= ihepg n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := ihepg_add_one_le_succ n
    omega

/-- A positive layer is positive. -/
theorem ihepg_pos_succ (n : Nat) :
    0 < ihepg (n + 1) := by
  have h := le_ihepg (n + 1)
  omega

/-- Exact gap: each step adds exactly the next
    icosikaiheptagonal number. -/
theorem ihepp_gap (n : Nat) :
    ihepp (n + 1) - ihepp n = ihepg (n + 1) := by
  rw [ihepp_succ]; omega

/-- The gap is icosikaiheptagonal, with the layer
    index as witness. -/
theorem ihepp_gap_is_icosikaiheptagonal (n : Nat) :
    ∃ k, ihepp (n + 1) - ihepp n = ihepg k :=
  ⟨n + 1, ihepp_gap n⟩

/-- Every step adds at least 1. -/
theorem ihepp_add_one_le_succ (n : Nat) :
    ihepp n + 1 <= ihepp (n + 1) := by
  rw [ihepp_succ]
  have h := ihepg_pos_succ n
  omega

/-- Every step is strict. -/
theorem ihepp_strict_step (n : Nat) :
    ihepp n < ihepp (n + 1) := by
  have h := ihepp_add_one_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem ihepp_mono_step (n : Nat) :
    ihepp n <= ihepp (n + 1) := by
  have h := ihepp_strict_step n; omega

/-- Gaps increase by exactly `25n+26`: the
    second difference is 1 modulo 25 and
    unbounded, unlike the `24n+25` second
    difference of the held 26-gonal pyramidal
    family (theorem-132). -/
theorem ihepp_gap_succ (n : Nat) :
    ihepp (n + 2) - ihepp (n + 1) =
      (ihepp (n + 1) - ihepp n) + (25 * n + 26) := by
  have h1 : ihepp (n + 1) = ihepp n + ihepg (n + 1) :=
    ihepp_succ n
  have h2 : ihepp (n + 2) =
      ihepp (n + 1) + ihepg (n + 2) := ihepp_succ (n + 1)
  have h3 : ihepg (n + 2) =
      ihepg (n + 1) + (25 * (n + 1) + 1) :=
    ihepg_succ (n + 1)
  omega

/-- The second difference is 1 modulo 25. -/
theorem ihepp_second_diff_mod_twentyfive (n : Nat) :
    ∃ k, ihepp (n + 2) - ihepp (n + 1) =
      (ihepp (n + 1) - ihepp n) + (25 * k + 1) :=
  ⟨n + 1, by have h := ihepp_gap_succ n; omega⟩

/-- Linear lower bound: at least the index
    itself. -/
theorem le_ihepp (n : Nat) : n <= ihepp n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := ihepp_add_one_le_succ n
    omega

/-- Monotonicity: later layers never shrink. -/
theorem ihepp_mono {m n : Nat} (h : m <= n) :
    ihepp m <= ihepp n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := ihepp_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity between distinct
    indices. -/
theorem ihepp_strict_mono {m n : Nat} (h : m < n) :
    ihepp m < ihepp n := by
  have hstep := ihepp_strict_step m
  have hmono : ihepp (m + 1) <= ihepp n :=
    ihepp_mono (by omega)
  omega

/-- 0 is hit exactly at index 0. -/
theorem ihepp_eq_zero_iff (n : Nat) :
    ihepp n = 0 ↔ n = 0 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ 1 <= n := by omega
    rcases hcases with rfl | hge
    · rfl
    · have h1 : ihepp 1 <= ihepp n := ihepp_mono hge
      rw [ihepp_one] at h1
      omega
  · intro h; rw [h]; rfl

/-- 1 is hit exactly at index 1. -/
theorem ihepp_eq_one_iff (n : Nat) :
    ihepp n = 1 ↔ n = 1 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ 2 <= n := by omega
    rcases hcases with rfl | rfl | hge
    · rw [ihepp_zero] at h; omega
    · rfl
    · have h2 : ihepp 2 <= ihepp n := ihepp_mono hge
      rw [ihepp_two] at h2
      omega
  · intro h; rw [h]; rfl

/-- 28 is hit exactly at index 2. -/
theorem ihepp_eq_twentyeight_iff (n : Nat) :
    ihepp n = 28 ↔ n = 2 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ n = 2 ∨ 3 <= n := by
      omega
    rcases hcases with rfl | rfl | rfl | hge
    · rw [ihepp_zero] at h; omega
    · rw [ihepp_one] at h; omega
    · rfl
    · have h3 : ihepp 3 <= ihepp n := ihepp_mono hge
      rw [ihepp_three] at h3
      omega
  · intro h; rw [h]; rfl

/-- The band 2..27 is skipped entirely: the gap
    jumps from 1 straight to 28. -/
theorem ihepp_skips_two_to_twentyseven (n : Nat)
    (k : Nat) (hk : 2 <= k ∧ k <= 27) :
    ihepp n ≠ k := by
  intro h
  have hcases : n <= 1 ∨ 2 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : ihepp n <= ihepp 1 := ihepp_mono hle
    rw [ihepp_one] at hmono
    omega
  · have hmono : ihepp 2 <= ihepp n := ihepp_mono hge
    rw [ihepp_two] at hmono
    omega

/-- The band 29..105 is skipped entirely: the gap
    jumps from 28 straight to 106. -/
theorem ihepp_skips_twentynine_to_onehundredfive
    (n : Nat) (k : Nat) (hk : 29 <= k ∧ k <= 105) :
    ihepp n ≠ k := by
  intro h
  have hcases : n <= 2 ∨ 3 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : ihepp n <= ihepp 2 := ihepp_mono hle
    rw [ihepp_two] at hmono
    omega
  · have hmono : ihepp 3 <= ihepp n := ihepp_mono hge
    rw [ihepp_three] at hmono
    omega

/-- Not additive: `ihepp (1+1) = 28` but
    `ihepp 1 + ihepp 1 = 2`. -/
theorem ihepp_not_additive :
    ihepp (1 + 1) ≠ ihepp 1 + ihepp 1 := by decide

/-- No constant step: the first two gaps
    differ. -/
theorem ihepp_no_constant_step :
    ihepp 1 - ihepp 0 ≠ ihepp 2 - ihepp 1 := by decide

/-- Values are unbounded. -/
theorem ihepp_unbounded (b : Nat) :
    ∃ n, b < ihepp n :=
  ⟨b + 1, by have h := le_ihepp (b + 1); omega⟩

/-- Gaps are unbounded: the gap at layer `b`
    already exceeds `b`. -/
theorem ihepp_gaps_unbounded (b : Nat) :
    ∃ n, b < ihepp (n + 1) - ihepp n := by
  refine ⟨b, ?_⟩
  rw [ihepp_gap]
  have h := le_ihepg (b + 1)
  omega

end Theorem134
