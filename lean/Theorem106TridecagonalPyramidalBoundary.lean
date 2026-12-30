/- theorem-106: Nat tridecagonal pyramidal boundary.
  Tridecagonal pyramidal numbers from scratch by
  stacking tridecagonal layers.  The layer itself
  is built by its own recurrence `trd 0 = 0`,
  `trd (n+1) = trd n + (11n+1)` (0, 1, 13, 36, 70,
  115, ...), and the pyramid by `tp 0 = 0`,
  `tp (n+1) = tp n + trd (n+1)` (0, 1, 14, 50, 120,
  235, ...).  Absence verified against the main
  tree at dc7e0e8: code search for
  TridecagonalPyramidal and Theorem106 gave 0
  hits; centered tridecagonal is theorem-88,
  square pyramidal is theorem-90, pentagonal
  pyramidal is theorem-91, hexagonal pyramidal
  is theorem-94, octagonal pyramidal is
  theorem-96, heptagonal pyramidal is theorem-98,
  decagonal pyramidal is theorem-100,
  hendecagonal pyramidal is theorem-102,
  dodecagonal pyramidal is theorem-104, and no
  tridecagonal pyramidal file exists.  Distinct
  from theorem-104 (dodecagonal layers, second
  difference `10n+11`), theorem-105 (centered
  icosikaidigonal, claimed in agi-lab #3148) and
  theorem-88 (centered tridecagonal, gap a
  multiple of thirteen): here each gap is exactly
  a tridecagonal number and the second difference
  is `11n+12`, congruent to 1 modulo 11, growing
  without bound.  Pinned: exact tridecagonal gap,
  gaps increasing by exactly `11n+12`, strict
  steps, monotonicity, `n <= tp n`, 0 hit exactly
  at index 0, 1 exactly at index 1, 14 exactly at
  index 2, the bands 2..13 and 15..49 skipped,
  not additive, no constant step, unbounded
  values and gaps.  Boundary: stacking
  tridecagonal layers does not make the total
  tridecagonal -- whole bands are jumped over.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem106

/-- Tridecagonal numbers from scratch: seed 0, then
    each step adds `11n+1`. -/
def trd : Nat -> Nat
  | 0 => 0
  | n + 1 => trd n + (11 * n + 1)

/-- Tridecagonal pyramidal numbers from scratch:
    seed 0, then each layer adds the next
    tridecagonal number. -/
def tp : Nat -> Nat
  | 0 => 0
  | n + 1 => tp n + trd (n + 1)

theorem trd_zero : trd 0 = 0 := rfl
theorem trd_one : trd 1 = 1 := rfl
theorem trd_two : trd 2 = 13 := rfl
theorem trd_three : trd 3 = 36 := rfl
theorem trd_four : trd 4 = 70 := rfl
theorem trd_five : trd 5 = 115 := rfl

theorem tp_zero : tp 0 = 0 := rfl
theorem tp_one : tp 1 = 1 := rfl
theorem tp_two : tp 2 = 14 := rfl
theorem tp_three : tp 3 = 50 := rfl
theorem tp_four : tp 4 = 120 := rfl
theorem tp_five : tp 5 = 235 := rfl

theorem trd_succ (n : Nat) :
    trd (n + 1) = trd n + (11 * n + 1) := rfl

theorem tp_succ (n : Nat) :
    tp (n + 1) = tp n + trd (n + 1) := rfl

/-- Every tridecagonal step adds at least 1. -/
theorem trd_add_one_le_succ (n : Nat) :
    trd n + 1 <= trd (n + 1) := by
  rw [trd_succ]; omega

/-- Linear lower bound for the layer: at least the
    index itself. -/
theorem le_trd (n : Nat) : n <= trd n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := trd_add_one_le_succ n
    omega

/-- A positive layer is positive. -/
theorem trd_pos_succ (n : Nat) :
    0 < trd (n + 1) := by
  have h := le_trd (n + 1)
  omega

/-- Exact gap: each step adds exactly the next
    tridecagonal number. -/
theorem tp_gap (n : Nat) :
    tp (n + 1) - tp n = trd (n + 1) := by
  rw [tp_succ]; omega

/-- The gap is tridecagonal, with the layer index
    as witness. -/
theorem tp_gap_is_tridecagonal (n : Nat) :
    ∃ k, tp (n + 1) - tp n = trd k :=
  ⟨n + 1, tp_gap n⟩

/-- Every step adds at least 1. -/
theorem tp_add_one_le_succ (n : Nat) :
    tp n + 1 <= tp (n + 1) := by
  rw [tp_succ]
  have h := trd_pos_succ n
  omega

/-- Every step is strict. -/
theorem tp_strict_step (n : Nat) :
    tp n < tp (n + 1) := by
  have h := tp_add_one_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem tp_mono_step (n : Nat) :
    tp n <= tp (n + 1) := by
  have h := tp_strict_step n; omega

/-- Gaps increase by exactly `11n+12`: the second
    difference is 1 modulo 11 and unbounded, unlike
    the `10n+11` second difference of dodecagonal
    pyramidal numbers (theorem-104). -/
theorem tp_gap_succ (n : Nat) :
    tp (n + 2) - tp (n + 1) =
      (tp (n + 1) - tp n) + (11 * n + 12) := by
  have h1 : tp (n + 1) = tp n + trd (n + 1) :=
    tp_succ n
  have h2 : tp (n + 2) =
      tp (n + 1) + trd (n + 2) := tp_succ (n + 1)
  have h3 : trd (n + 2) =
      trd (n + 1) + (11 * (n + 1) + 1) :=
    trd_succ (n + 1)
  omega

/-- The second difference is 1 modulo 11. -/
theorem tp_second_diff_mod_eleven (n : Nat) :
    ∃ k, tp (n + 2) - tp (n + 1) =
      (tp (n + 1) - tp n) + (11 * k + 1) :=
  ⟨n + 1, by have h := tp_gap_succ n; omega⟩

/-- Linear lower bound: at least the index itself. -/
theorem le_tp (n : Nat) : n <= tp n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := tp_add_one_le_succ n
    omega

/-- Monotonicity: later layers never shrink. -/
theorem tp_mono {m n : Nat} (h : m <= n) :
    tp m <= tp n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := tp_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity between distinct indices. -/
theorem tp_strict_mono {m n : Nat} (h : m < n) :
    tp m < tp n := by
  have hstep := tp_strict_step m
  have hmono : tp (m + 1) <= tp n := tp_mono (by omega)
  omega

/-- 0 is hit exactly at index 0. -/
theorem tp_eq_zero_iff (n : Nat) :
    tp n = 0 ↔ n = 0 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ 1 <= n := by omega
    rcases hcases with rfl | hge
    · rfl
    · have h1 : tp 1 <= tp n := tp_mono hge
      rw [tp_one] at h1
      omega
  · intro h; rw [h]; rfl

/-- 1 is hit exactly at index 1. -/
theorem tp_eq_one_iff (n : Nat) :
    tp n = 1 ↔ n = 1 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ 2 <= n := by omega
    rcases hcases with rfl | rfl | hge
    · rw [tp_zero] at h; omega
    · rfl
    · have h2 : tp 2 <= tp n := tp_mono hge
      rw [tp_two] at h2
      omega
  · intro h; rw [h]; rfl

/-- 14 is hit exactly at index 2. -/
theorem tp_eq_fourteen_iff (n : Nat) :
    tp n = 14 ↔ n = 2 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ n = 2 ∨ 3 <= n := by
      omega
    rcases hcases with rfl | rfl | rfl | hge
    · rw [tp_zero] at h; omega
    · rw [tp_one] at h; omega
    · rfl
    · have h3 : tp 3 <= tp n := tp_mono hge
      rw [tp_three] at h3
      omega
  · intro h; rw [h]; rfl

/-- The band 2..13 is skipped entirely: the gap
    jumps from 1 straight to 14. -/
theorem tp_skips_two_to_thirteen (n : Nat) (k : Nat)
    (hk : 2 <= k ∧ k <= 13) : tp n ≠ k := by
  intro h
  have hcases : n <= 1 ∨ 2 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : tp n <= tp 1 := tp_mono hle
    rw [tp_one] at hmono
    omega
  · have hmono : tp 2 <= tp n := tp_mono hge
    rw [tp_two] at hmono
    omega

/-- The band 15..49 is skipped entirely: the gap
    jumps from 14 straight to 50. -/
theorem tp_skips_fifteen_to_fortynine (n : Nat)
    (k : Nat) (hk : 15 <= k ∧ k <= 49) :
    tp n ≠ k := by
  intro h
  have hcases : n <= 2 ∨ 3 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : tp n <= tp 2 := tp_mono hle
    rw [tp_two] at hmono
    omega
  · have hmono : tp 3 <= tp n := tp_mono hge
    rw [tp_three] at hmono
    omega

/-- Not additive: `tp (1+1) = 14` but `tp 1 + tp 1
    = 2`. -/
theorem tp_not_additive :
    tp (1 + 1) ≠ tp 1 + tp 1 := by decide

/-- No constant step: the first two gaps differ. -/
theorem tp_no_constant_step :
    tp 1 - tp 0 ≠ tp 2 - tp 1 := by decide

/-- Values are unbounded. -/
theorem tp_unbounded (b : Nat) :
    ∃ n, b < tp n :=
  ⟨b + 1, by have h := le_tp (b + 1); omega⟩

/-- Gaps are unbounded: the gap at layer `b`
    already exceeds `b`. -/
theorem tp_gaps_unbounded (b : Nat) :
    ∃ n, b < tp (n + 1) - tp n := by
  refine ⟨b, ?_⟩
  rw [tp_gap]
  have h := le_trd (b + 1)
  omega

end Theorem106
