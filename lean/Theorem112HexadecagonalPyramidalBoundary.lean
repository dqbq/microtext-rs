/- theorem-112: Nat hexadecagonal pyramidal boundary.
  Hexadecagonal pyramidal numbers from scratch by
  stacking hexadecagonal layers.  The layer itself
  is built by its own recurrence `hed 0 = 0`,
  `hed (n+1) = hed n + (14n+1)` (0, 1, 16, 45, 88,
  145, ...), and the pyramid by `hdp 0 = 0`,
  `hdp (n+1) = hdp n + hed (n+1)` (0, 1, 17, 62, 150,
  295, ...).  Absence verified against the main
  tree at 6e90413: code search for
  HexadecagonalPyramidal and Theorem112 gave 0
  hits.  Centered hexadecagonal is theorem-93; the
  pyramidal sequence already has square theorem-90,
  pentagonal theorem-91, hexagonal theorem-94,
  octagonal theorem-96, heptagonal theorem-98,
  decagonal theorem-100, hendecagonal theorem-102,
  dodecagonal theorem-104, tridecagonal theorem-106,
  tetradecagonal theorem-108, and pentadecagonal
  theorem-110.  Theorem-111 claimed centered
  icosikaipentagonal in agi-lab (#3322), so this is
  the alternating next pyramidal slice.
  Distinct from theorem-110 (pentadecagonal layers,
  second difference `13n+14`) and theorem-93
  (centered hexadecagonal): here each gap is
  exactly a hexadecagonal number and the second
  difference is `14n+15`, congruent to 1 modulo 14,
  growing without bound.  Pinned: exact
  hexadecagonal gap, gaps increasing by exactly
  `14n+15`, strict steps, monotonicity,
  `n <= hdp n`, 0 hit exactly at index 0, 1 exactly
  at index 1, 17 exactly at index 2, the bands
  2..16 and 18..61 skipped, not additive, no
  constant step, unbounded values and gaps.
  Boundary: stacking hexadecagonal layers does
  not make the total hexadecagonal -- whole bands
  are jumped over.  Classical prior art.
  Condition 8: no novelty claim.  Core Lean only,
  no sorry, no imports. -/

namespace Theorem112

/-- Hexadecagonal numbers from scratch: seed 0, then
    each step adds `14n+1`. -/
def hed : Nat -> Nat
  | 0 => 0
  | n + 1 => hed n + (14 * n + 1)

/-- Hexadecagonal pyramidal numbers from scratch:
    seed 0, then each layer adds the next
    hexadecagonal number. -/
def hdp : Nat -> Nat
  | 0 => 0
  | n + 1 => hdp n + hed (n + 1)

theorem hed_zero : hed 0 = 0 := rfl
theorem hed_one : hed 1 = 1 := rfl
theorem hed_two : hed 2 = 16 := rfl
theorem hed_three : hed 3 = 45 := rfl
theorem hed_four : hed 4 = 88 := rfl
theorem hed_five : hed 5 = 145 := rfl

theorem hdp_zero : hdp 0 = 0 := rfl
theorem hdp_one : hdp 1 = 1 := rfl
theorem hdp_two : hdp 2 = 17 := rfl
theorem hdp_three : hdp 3 = 62 := rfl
theorem hdp_four : hdp 4 = 150 := rfl
theorem hdp_five : hdp 5 = 295 := rfl

theorem hed_succ (n : Nat) :
    hed (n + 1) = hed n + (14 * n + 1) := rfl

theorem hdp_succ (n : Nat) :
    hdp (n + 1) = hdp n + hed (n + 1) := rfl

/-- Every hexadecagonal step adds at least 1. -/
theorem hed_add_one_le_succ (n : Nat) :
    hed n + 1 <= hed (n + 1) := by
  rw [hed_succ]; omega

/-- Linear lower bound for the layer: at least the
    index itself. -/
theorem le_hed (n : Nat) : n <= hed n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := hed_add_one_le_succ n
    omega

/-- A positive layer is positive. -/
theorem hed_pos_succ (n : Nat) :
    0 < hed (n + 1) := by
  have h := le_hed (n + 1)
  omega

/-- Exact gap: each step adds exactly the next
    hexadecagonal number. -/
theorem hdp_gap (n : Nat) :
    hdp (n + 1) - hdp n = hed (n + 1) := by
  rw [hdp_succ]; omega

/-- The gap is hexadecagonal, with the layer index
    as witness. -/
theorem hdp_gap_is_hexadecagonal (n : Nat) :
    ∃ k, hdp (n + 1) - hdp n = hed k :=
  ⟨n + 1, hdp_gap n⟩

/-- Every step adds at least 1. -/
theorem hdp_add_one_le_succ (n : Nat) :
    hdp n + 1 <= hdp (n + 1) := by
  rw [hdp_succ]
  have h := hed_pos_succ n
  omega

/-- Every step is strict. -/
theorem hdp_strict_step (n : Nat) :
    hdp n < hdp (n + 1) := by
  have h := hdp_add_one_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem hdp_mono_step (n : Nat) :
    hdp n <= hdp (n + 1) := by
  have h := hdp_strict_step n; omega

/-- Gaps increase by exactly `14n+15`: the second
    difference is 1 modulo 14 and unbounded, unlike
    the `13n+14` second difference of pentadecagonal
    pyramidal numbers (theorem-110). -/
theorem hdp_gap_succ (n : Nat) :
    hdp (n + 2) - hdp (n + 1) =
      (hdp (n + 1) - hdp n) + (14 * n + 15) := by
  have h1 : hdp (n + 1) = hdp n + hed (n + 1) :=
    hdp_succ n
  have h2 : hdp (n + 2) =
      hdp (n + 1) + hed (n + 2) := hdp_succ (n + 1)
  have h3 : hed (n + 2) =
      hed (n + 1) + (14 * (n + 1) + 1) :=
    hed_succ (n + 1)
  omega

/-- The second difference is 1 modulo 14. -/
theorem hdp_second_diff_mod_fourteen (n : Nat) :
    ∃ k, hdp (n + 2) - hdp (n + 1) =
      (hdp (n + 1) - hdp n) + (14 * k + 1) :=
  ⟨n + 1, by have h := hdp_gap_succ n; omega⟩

/-- Linear lower bound: at least the index itself. -/
theorem le_hdp (n : Nat) : n <= hdp n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := hdp_add_one_le_succ n
    omega

/-- Monotonicity: later layers never shrink. -/
theorem hdp_mono {m n : Nat} (h : m <= n) :
    hdp m <= hdp n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := hdp_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity between distinct indices. -/
theorem hdp_strict_mono {m n : Nat} (h : m < n) :
    hdp m < hdp n := by
  have hstep := hdp_strict_step m
  have hmono : hdp (m + 1) <= hdp n := hdp_mono (by omega)
  omega

/-- 0 is hit exactly at index 0. -/
theorem hdp_eq_zero_iff (n : Nat) :
    hdp n = 0 ↔ n = 0 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ 1 <= n := by omega
    rcases hcases with rfl | hge
    · rfl
    · have h1 : hdp 1 <= hdp n := hdp_mono hge
      rw [hdp_one] at h1
      omega
  · intro h; rw [h]; rfl

/-- 1 is hit exactly at index 1. -/
theorem hdp_eq_one_iff (n : Nat) :
    hdp n = 1 ↔ n = 1 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ 2 <= n := by omega
    rcases hcases with rfl | rfl | hge
    · rw [hdp_zero] at h; omega
    · rfl
    · have h2 : hdp 2 <= hdp n := hdp_mono hge
      rw [hdp_two] at h2
      omega
  · intro h; rw [h]; rfl

/-- 17 is hit exactly at index 2. -/
theorem hdp_eq_seventeen_iff (n : Nat) :
    hdp n = 17 ↔ n = 2 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ n = 2 ∨ 3 <= n := by
      omega
    rcases hcases with rfl | rfl | rfl | hge
    · rw [hdp_zero] at h; omega
    · rw [hdp_one] at h; omega
    · rfl
    · have h3 : hdp 3 <= hdp n := hdp_mono hge
      rw [hdp_three] at h3
      omega
  · intro h; rw [h]; rfl

/-- The band 2..16 is skipped entirely: the gap
    jumps from 1 straight to 17. -/
theorem hdp_skips_two_to_sixteen (n : Nat) (k : Nat)
    (hk : 2 <= k ∧ k <= 16) : hdp n ≠ k := by
  intro h
  have hcases : n <= 1 ∨ 2 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : hdp n <= hdp 1 := hdp_mono hle
    rw [hdp_one] at hmono
    omega
  · have hmono : hdp 2 <= hdp n := hdp_mono hge
    rw [hdp_two] at hmono
    omega

/-- The band 18..61 is skipped entirely: the gap
    jumps from 17 straight to 62. -/
theorem hdp_skips_eighteen_to_sixtyone (n : Nat)
    (k : Nat) (hk : 18 <= k ∧ k <= 61) :
    hdp n ≠ k := by
  intro h
  have hcases : n <= 2 ∨ 3 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : hdp n <= hdp 2 := hdp_mono hle
    rw [hdp_two] at hmono
    omega
  · have hmono : hdp 3 <= hdp n := hdp_mono hge
    rw [hdp_three] at hmono
    omega

/-- Not additive: `hdp (1+1) = 17` but `hdp 1 + hdp 1
    = 2`. -/
theorem hdp_not_additive :
    hdp (1 + 1) ≠ hdp 1 + hdp 1 := by decide

/-- No constant step: the first two gaps differ. -/
theorem hdp_no_constant_step :
    hdp 1 - hdp 0 ≠ hdp 2 - hdp 1 := by decide

/-- Values are unbounded. -/
theorem hdp_unbounded (b : Nat) :
    ∃ n, b < hdp n :=
  ⟨b + 1, by have h := le_hdp (b + 1); omega⟩

/-- Gaps are unbounded: the gap at layer `b`
    already exceeds `b`. -/
theorem hdp_gaps_unbounded (b : Nat) :
    ∃ n, b < hdp (n + 1) - hdp n := by
  refine ⟨b, ?_⟩
  rw [hdp_gap]
  have h := le_hed (b + 1)
  omega

end Theorem112
