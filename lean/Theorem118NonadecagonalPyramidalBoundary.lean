/- theorem-118: Nat nonadecagonal pyramidal boundary.
  Nonadecagonal pyramidal numbers from scratch by
  stacking nonadecagonal layers.  The layer itself
  is built by its own recurrence `nona 0 = 0`,
  `nona (n+1) = nona n + (17n+1)` (0, 1, 19, 54,
  106, 175, ...), and the pyramid by `nonap 0 = 0`,
  `nonap (n+1) = nonap n + nona (n+1)` (0, 1, 20,
  74, 180, 355, ...).  Values checked independently
  against the closed form `n(17n-15)/2` summed layer
  by layer.  Absence verified against the main tree
  at c56a6f8: no Theorem117/118 file and no
  NonadecagonalPyramidal file (only the centered
  Theorem99CenteredNonadecagonalBoundary).  This is
  the next pyramidal slice after octadecagonal
  theorem-116 in the alternating series (even
  numbers pyramidal, odd numbers centered).
  Distinct from theorem-116 (octadecagonal layers,
  step `16n+1`, second difference `16n+17`) and
  theorem-99 (centered nonadecagonal): here each
  gap is exactly a nonadecagonal number and the
  second difference is `17n+18`, congruent to 1
  modulo 17, growing without bound.  Pinned: exact
  nonadecagonal gap, gaps increasing by exactly
  `17n+18`, strict steps, monotonicity,
  `n <= nonap n`, 0 hit exactly at index 0, 1
  exactly at index 1, 20 exactly at index 2, the
  bands 2..19 and 21..73 skipped, not additive, no
  constant step, unbounded values and gaps.
  Boundary: stacking nonadecagonal layers does not
  make the total nonadecagonal -- whole bands are
  jumped over.  Classical prior art.  Condition 8:
  no novelty claim.  Core Lean only, no sorry, no
  imports. -/

namespace Theorem118

/-- Nonadecagonal numbers from scratch: seed 0, then
    each step adds `17n+1`. -/
def nona : Nat -> Nat
  | 0 => 0
  | n + 1 => nona n + (17 * n + 1)

/-- Nonadecagonal pyramidal numbers from scratch:
    seed 0, then each layer adds the next
    nonadecagonal number. -/
def nonap : Nat -> Nat
  | 0 => 0
  | n + 1 => nonap n + nona (n + 1)

theorem nona_zero : nona 0 = 0 := rfl
theorem nona_one : nona 1 = 1 := rfl
theorem nona_two : nona 2 = 19 := rfl
theorem nona_three : nona 3 = 54 := rfl
theorem nona_four : nona 4 = 106 := rfl
theorem nona_five : nona 5 = 175 := rfl

theorem nonap_zero : nonap 0 = 0 := rfl
theorem nonap_one : nonap 1 = 1 := rfl
theorem nonap_two : nonap 2 = 20 := rfl
theorem nonap_three : nonap 3 = 74 := rfl
theorem nonap_four : nonap 4 = 180 := rfl
theorem nonap_five : nonap 5 = 355 := rfl

theorem nona_succ (n : Nat) :
    nona (n + 1) = nona n + (17 * n + 1) := rfl

theorem nonap_succ (n : Nat) :
    nonap (n + 1) = nonap n + nona (n + 1) := rfl

/-- Every nonadecagonal step adds at least 1. -/
theorem nona_add_one_le_succ (n : Nat) :
    nona n + 1 <= nona (n + 1) := by
  rw [nona_succ]; omega

/-- Linear lower bound for the layer: at least the
    index itself. -/
theorem le_nona (n : Nat) : n <= nona n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := nona_add_one_le_succ n
    omega

/-- A positive layer is positive. -/
theorem nona_pos_succ (n : Nat) :
    0 < nona (n + 1) := by
  have h := le_nona (n + 1)
  omega

/-- Exact gap: each step adds exactly the next
    nonadecagonal number. -/
theorem nonap_gap (n : Nat) :
    nonap (n + 1) - nonap n = nona (n + 1) := by
  rw [nonap_succ]; omega

/-- The gap is nonadecagonal, with the layer index
    as witness. -/
theorem nonap_gap_is_nonadecagonal (n : Nat) :
    ∃ k, nonap (n + 1) - nonap n = nona k :=
  ⟨n + 1, nonap_gap n⟩

/-- Every step adds at least 1. -/
theorem nonap_add_one_le_succ (n : Nat) :
    nonap n + 1 <= nonap (n + 1) := by
  rw [nonap_succ]
  have h := nona_pos_succ n
  omega

/-- Every step is strict. -/
theorem nonap_strict_step (n : Nat) :
    nonap n < nonap (n + 1) := by
  have h := nonap_add_one_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem nonap_mono_step (n : Nat) :
    nonap n <= nonap (n + 1) := by
  have h := nonap_strict_step n; omega

/-- Gaps increase by exactly `17n+18`: the second
    difference is 1 modulo 17 and unbounded, unlike
    the `16n+17` second difference of octadecagonal
    pyramidal numbers (theorem-116). -/
theorem nonap_gap_succ (n : Nat) :
    nonap (n + 2) - nonap (n + 1) =
      (nonap (n + 1) - nonap n) + (17 * n + 18) := by
  have h1 : nonap (n + 1) = nonap n + nona (n + 1) :=
    nonap_succ n
  have h2 : nonap (n + 2) =
      nonap (n + 1) + nona (n + 2) := nonap_succ (n + 1)
  have h3 : nona (n + 2) =
      nona (n + 1) + (17 * (n + 1) + 1) :=
    nona_succ (n + 1)
  omega

/-- The second difference is 1 modulo 17. -/
theorem nonap_second_diff_mod_seventeen (n : Nat) :
    ∃ k, nonap (n + 2) - nonap (n + 1) =
      (nonap (n + 1) - nonap n) + (17 * k + 1) :=
  ⟨n + 1, by have h := nonap_gap_succ n; omega⟩

/-- Linear lower bound: at least the index itself. -/
theorem le_nonap (n : Nat) : n <= nonap n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := nonap_add_one_le_succ n
    omega

/-- Monotonicity: later layers never shrink. -/
theorem nonap_mono {m n : Nat} (h : m <= n) :
    nonap m <= nonap n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := nonap_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity between distinct indices. -/
theorem nonap_strict_mono {m n : Nat} (h : m < n) :
    nonap m < nonap n := by
  have hstep := nonap_strict_step m
  have hmono : nonap (m + 1) <= nonap n :=
    nonap_mono (by omega)
  omega

/-- 0 is hit exactly at index 0. -/
theorem nonap_eq_zero_iff (n : Nat) :
    nonap n = 0 ↔ n = 0 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ 1 <= n := by omega
    rcases hcases with rfl | hge
    · rfl
    · have h1 : nonap 1 <= nonap n := nonap_mono hge
      rw [nonap_one] at h1
      omega
  · intro h; rw [h]; rfl

/-- 1 is hit exactly at index 1. -/
theorem nonap_eq_one_iff (n : Nat) :
    nonap n = 1 ↔ n = 1 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ 2 <= n := by omega
    rcases hcases with rfl | rfl | hge
    · rw [nonap_zero] at h; omega
    · rfl
    · have h2 : nonap 2 <= nonap n := nonap_mono hge
      rw [nonap_two] at h2
      omega
  · intro h; rw [h]; rfl

/-- 20 is hit exactly at index 2. -/
theorem nonap_eq_twenty_iff (n : Nat) :
    nonap n = 20 ↔ n = 2 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ n = 2 ∨ 3 <= n := by
      omega
    rcases hcases with rfl | rfl | rfl | hge
    · rw [nonap_zero] at h; omega
    · rw [nonap_one] at h; omega
    · rfl
    · have h3 : nonap 3 <= nonap n := nonap_mono hge
      rw [nonap_three] at h3
      omega
  · intro h; rw [h]; rfl

/-- The band 2..19 is skipped entirely: the gap
    jumps from 1 straight to 20. -/
theorem nonap_skips_two_to_nineteen (n : Nat)
    (k : Nat) (hk : 2 <= k ∧ k <= 19) :
    nonap n ≠ k := by
  intro h
  have hcases : n <= 1 ∨ 2 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : nonap n <= nonap 1 := nonap_mono hle
    rw [nonap_one] at hmono
    omega
  · have hmono : nonap 2 <= nonap n := nonap_mono hge
    rw [nonap_two] at hmono
    omega

/-- The band 21..73 is skipped entirely: the gap
    jumps from 20 straight to 74. -/
theorem nonap_skips_twentyone_to_seventythree
    (n : Nat) (k : Nat) (hk : 21 <= k ∧ k <= 73) :
    nonap n ≠ k := by
  intro h
  have hcases : n <= 2 ∨ 3 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : nonap n <= nonap 2 := nonap_mono hle
    rw [nonap_two] at hmono
    omega
  · have hmono : nonap 3 <= nonap n := nonap_mono hge
    rw [nonap_three] at hmono
    omega

/-- Not additive: `nonap (1+1) = 20` but
    `nonap 1 + nonap 1 = 2`. -/
theorem nonap_not_additive :
    nonap (1 + 1) ≠ nonap 1 + nonap 1 := by decide

/-- No constant step: the first two gaps differ. -/
theorem nonap_no_constant_step :
    nonap 1 - nonap 0 ≠ nonap 2 - nonap 1 := by decide

/-- Values are unbounded. -/
theorem nonap_unbounded (b : Nat) :
    ∃ n, b < nonap n :=
  ⟨b + 1, by have h := le_nonap (b + 1); omega⟩

/-- Gaps are unbounded: the gap at layer `b`
    already exceeds `b`. -/
theorem nonap_gaps_unbounded (b : Nat) :
    ∃ n, b < nonap (n + 1) - nonap n := by
  refine ⟨b, ?_⟩
  rw [nonap_gap]
  have h := le_nona (b + 1)
  omega

end Theorem118
