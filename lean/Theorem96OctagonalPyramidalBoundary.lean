/- theorem-96: Nat octagonal pyramidal boundary.
  Octagonal pyramidal numbers from scratch by
  stacking octagonal layers.  The layer itself is
  built by its own recurrence `oct 0 = 0`,
  `oct (n+1) = oct n + (6n+1)` (0, 1, 8, 21, 40,
  65, ...), and the pyramid by `op 0 = 0`,
  `op (n+1) = op n + oct (n+1)` (0, 1, 9, 30, 70,
  135, ...).  Absence verified against the main tree
  at 6302eb1: octagonal is theorem-62, centered
  octagonal is theorem-83, square pyramidal is
  theorem-90, pentagonal pyramidal is theorem-91,
  hexagonal pyramidal is theorem-94, and no
  octagonal pyramidal file exists.  Heptagonal
  pyramidal and centered heptadecagonal are left
  untouched for theorem-95.  Distinct from
  theorem-94 (hexagonal layers, second difference
  `4n+5`) and theorem-91 (pentagonal layers, second
  difference `3n+4`): here each gap is exactly an
  octagonal number and the second difference is
  `6n+7`, congruent to 1 modulo 6, growing without
  bound.  Pinned: exact octagonal gap, gaps
  increasing by exactly `6n+7`, strict steps,
  monotonicity, `n <= op n`, 0 hit exactly at
  index 0, 1 exactly at index 1, 9 exactly at index
  2, the bands 2..8 and 10..29 skipped, not
  additive, no constant step, unbounded values and
  gaps.  Boundary: stacking octagonal layers does
  not make the total octagonal -- whole bands are
  jumped over.  Classical prior art.  Condition 8:
  no novelty claim.  Core Lean only, no sorry, no
  imports. -/

namespace Theorem96

/-- Octagonal numbers from scratch: seed 0, then
    each step adds `6n+1`. -/
def oct : Nat -> Nat
  | 0 => 0
  | n + 1 => oct n + (6 * n + 1)

/-- Octagonal pyramidal numbers from scratch: seed
    0, then each layer adds the next octagonal
    number. -/
def op : Nat -> Nat
  | 0 => 0
  | n + 1 => op n + oct (n + 1)

theorem oct_zero : oct 0 = 0 := rfl
theorem oct_one : oct 1 = 1 := rfl
theorem oct_two : oct 2 = 8 := rfl
theorem oct_three : oct 3 = 21 := rfl
theorem oct_four : oct 4 = 40 := rfl

theorem op_zero : op 0 = 0 := rfl
theorem op_one : op 1 = 1 := rfl
theorem op_two : op 2 = 9 := rfl
theorem op_three : op 3 = 30 := rfl
theorem op_four : op 4 = 70 := rfl
theorem op_five : op 5 = 135 := rfl

theorem oct_succ (n : Nat) :
    oct (n + 1) = oct n + (6 * n + 1) := rfl

theorem op_succ (n : Nat) :
    op (n + 1) = op n + oct (n + 1) := rfl

/-- Every octagonal step adds at least 1. -/
theorem oct_add_one_le_succ (n : Nat) :
    oct n + 1 <= oct (n + 1) := by
  rw [oct_succ]; omega

/-- Linear lower bound for the layer: at least the
    index itself. -/
theorem le_oct (n : Nat) : n <= oct n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := oct_add_one_le_succ n
    omega

/-- A positive layer is positive. -/
theorem oct_pos_succ (n : Nat) :
    0 < oct (n + 1) := by
  have h := le_oct (n + 1)
  omega

/-- Exact gap: each step adds exactly the next
    octagonal number. -/
theorem op_gap (n : Nat) :
    op (n + 1) - op n = oct (n + 1) := by
  rw [op_succ]; omega

/-- The gap is octagonal, with the layer index as
    witness. -/
theorem op_gap_is_octagonal (n : Nat) :
    ∃ k, op (n + 1) - op n = oct k :=
  ⟨n + 1, op_gap n⟩

/-- Every step adds at least 1. -/
theorem op_add_one_le_succ (n : Nat) :
    op n + 1 <= op (n + 1) := by
  rw [op_succ]
  have h := oct_pos_succ n
  omega

/-- Every step is strict. -/
theorem op_strict_step (n : Nat) :
    op n < op (n + 1) := by
  have h := op_add_one_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem op_mono_step (n : Nat) :
    op n <= op (n + 1) := by
  have h := op_strict_step n; omega

/-- Gaps increase by exactly `6n+7`: the second
    difference is 1 modulo 6 and unbounded, unlike
    the `4n+5` second difference of hexagonal
    pyramidal numbers (theorem-94). -/
theorem op_gap_succ (n : Nat) :
    op (n + 2) - op (n + 1) =
      (op (n + 1) - op n) + (6 * n + 7) := by
  have h1 : op (n + 1) = op n + oct (n + 1) :=
    op_succ n
  have h2 : op (n + 2) =
      op (n + 1) + oct (n + 2) := op_succ (n + 1)
  have h3 : oct (n + 2) =
      oct (n + 1) + (6 * (n + 1) + 1) :=
    oct_succ (n + 1)
  omega

/-- The second difference is 1 modulo 6. -/
theorem op_second_diff_mod_six (n : Nat) :
    ∃ k, op (n + 2) - op (n + 1) =
      (op (n + 1) - op n) + (6 * k + 1) :=
  ⟨n + 1, by have h := op_gap_succ n; omega⟩

/-- Linear lower bound: at least the index itself. -/
theorem le_op (n : Nat) : n <= op n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := op_add_one_le_succ n
    omega

/-- Monotonicity: later layers never shrink. -/
theorem op_mono {m n : Nat} (h : m <= n) :
    op m <= op n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := op_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity between distinct indices. -/
theorem op_strict_mono {m n : Nat} (h : m < n) :
    op m < op n := by
  have hstep := op_strict_step m
  have hmono : op (m + 1) <= op n := op_mono (by omega)
  omega

/-- 0 is hit exactly at index 0. -/
theorem op_eq_zero_iff (n : Nat) :
    op n = 0 ↔ n = 0 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ 1 <= n := by omega
    rcases hcases with rfl | hge
    · rfl
    · have h1 : op 1 <= op n := op_mono hge
      rw [op_one] at h1
      omega
  · intro h; rw [h]; rfl

/-- 1 is hit exactly at index 1. -/
theorem op_eq_one_iff (n : Nat) :
    op n = 1 ↔ n = 1 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ 2 <= n := by omega
    rcases hcases with rfl | rfl | hge
    · rw [op_zero] at h; omega
    · rfl
    · have h2 : op 2 <= op n := op_mono hge
      rw [op_two] at h2
      omega
  · intro h; rw [h]; rfl

/-- 9 is hit exactly at index 2. -/
theorem op_eq_nine_iff (n : Nat) :
    op n = 9 ↔ n = 2 := by
  constructor
  · intro h
    have hcases : n = 0 ∨ n = 1 ∨ n = 2 ∨ 3 <= n := by
      omega
    rcases hcases with rfl | rfl | rfl | hge
    · rw [op_zero] at h; omega
    · rw [op_one] at h; omega
    · rfl
    · have h3 : op 3 <= op n := op_mono hge
      rw [op_three] at h3
      omega
  · intro h; rw [h]; rfl

/-- The band 2..8 is skipped entirely: the gap jumps
    from 1 straight to 9. -/
theorem op_skips_two_to_eight (n : Nat) (k : Nat)
    (hk : 2 <= k ∧ k <= 8) : op n ≠ k := by
  intro h
  have hcases : n <= 1 ∨ 2 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : op n <= op 1 := op_mono hle
    rw [op_one] at hmono
    omega
  · have hmono : op 2 <= op n := op_mono hge
    rw [op_two] at hmono
    omega

/-- The band 10..29 is skipped entirely: the gap
    jumps from 9 straight to 30. -/
theorem op_skips_ten_to_twentynine (n : Nat) (k : Nat)
    (hk : 10 <= k ∧ k <= 29) : op n ≠ k := by
  intro h
  have hcases : n <= 2 ∨ 3 <= n := by omega
  rcases hcases with hle | hge
  · have hmono : op n <= op 2 := op_mono hle
    rw [op_two] at hmono
    omega
  · have hmono : op 3 <= op n := op_mono hge
    rw [op_three] at hmono
    omega

/-- Not additive: `op (1+1) = 9` but `op 1 + op 1
    = 2`. -/
theorem op_not_additive :
    op (1 + 1) ≠ op 1 + op 1 := by decide

/-- No constant step: the first two gaps differ. -/
theorem op_no_constant_step :
    op 1 - op 0 ≠ op 2 - op 1 := by decide

/-- Values are unbounded. -/
theorem op_unbounded (b : Nat) :
    ∃ n, b < op n :=
  ⟨b + 1, by have h := le_op (b + 1); omega⟩

/-- Gaps are unbounded: the gap at layer `b` already
    exceeds `b`. -/
theorem op_gaps_unbounded (b : Nat) :
    ∃ n, b < op (n + 1) - op n := by
  refine ⟨b, ?_⟩
  rw [op_gap]
  have h := le_oct (b + 1)
  omega

end Theorem96
