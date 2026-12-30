/- theorem-77: Nat centered heptagonal boundary.
  Centered heptagonal numbers from scratch by their gap
  recurrence `che 0 = 1`, `che (n+1) = che n + 7 * (n+1)`
  (1, 8, 22, 43, 71, 106, ...): a centre dot ringed by
  heptagonal layers, each new layer adding a multiple of
  seven.  Distinct from theorem-73 centered triangular
  (gap multiple of three), theorem-71 centered square
  (gap multiple of four), theorem-75 centered pentagonal
  (gap multiple of five), theorem-60 centered hexagonal
  (gap multiple of six) and theorem-76 gcd (a relation,
  not a sequence): here growth is quadratic with constant
  second difference exactly 7.  Pinned: every value at
  least 1 and at least `7n+1`, strict steps everywhere,
  monotonicity, exact gap `7 * (n+1)`, gaps strictly
  increasing by exactly 7, every value `= 7k+1` for some
  k (hence never a multiple of 7 and never `7k+2`), 1 hit
  exactly at index 0, 8 hit exactly at index 1, the whole
  band 9..21 skipped (15 is `7*2+1` yet still never hit),
  not additive, no constant step, unbounded values and
  gaps.  Boundary: the `7k+1` invariant is necessary but
  not sufficient -- 15 passes it and is still skipped
  because the gap jumps straight from 8 to 22.
  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry. -/

namespace Theorem77

/-- Centered heptagonal numbers from scratch: seed 1, then
    each layer adds seven times the layer index. -/
def che : Nat -> Nat
  | 0 => 1
  | n + 1 => che n + 7 * (n + 1)

theorem che_zero : che 0 = 1 := rfl
theorem che_one : che 1 = 8 := rfl
theorem che_two : che 2 = 22 := rfl
theorem che_three : che 3 = 43 := rfl
theorem che_four : che 4 = 71 := rfl
theorem che_five : che 5 = 106 := rfl

theorem che_succ (n : Nat) :
    che (n + 1) = che n + 7 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `7 * (n+1)`. -/
theorem che_gap (n : Nat) :
    che (n + 1) - che n = 7 * (n + 1) := by
  rw [che_succ]; omega

/-- Every step adds at least 7. -/
theorem che_add_seven_le_succ (n : Nat) :
    che n + 7 <= che (n + 1) := by
  rw [che_succ]; omega

/-- Every step is strict. -/
theorem che_strict_step (n : Nat) :
    che n < che (n + 1) := by
  have h := che_add_seven_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem che_mono_step (n : Nat) :
    che n <= che (n + 1) := by
  have h := che_strict_step n; omega

/-- Gaps strictly increase, by exactly 7 each layer:
    constant second difference 7. -/
theorem che_gap_succ (n : Nat) :
    che (n + 2) - che (n + 1) =
      (che (n + 1) - che n) + 7 := by
  have h1 : che (n + 1) = che n + 7 * (n + 1) := che_succ n
  have h2 : che (n + 2) = che (n + 1) + 7 * (n + 2) :=
    che_succ (n + 1)
  omega

/-- Linear lower bound: at least `7n+1`, tight at the
    first two indices. -/
theorem seven_mul_add_one_le_che (n : Nat) :
    7 * n + 1 <= che n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [che_succ]
    show 7 * (n + 1) + 1 <= che n + 7 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_che (n : Nat) :
    1 <= che n := by
  have h := seven_mul_add_one_le_che n; omega

/-- Monotonicity: later layers never shrink. -/
theorem che_mono {m n : Nat} (h : m <= n) :
    che m <= che n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := che_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `7k+1` invariant: every value is seven times
    something plus one. -/
theorem che_eq_seven_mul_add_one (n : Nat) :
    ∃ k, che n = 7 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [che_succ, hk]; omega⟩

/-- No value is a multiple of 7, and none is `7k+2`:
    the invariant excludes both residue classes. -/
theorem che_not_multiple_or_two (n : Nat) :
    (∀ k, che n ≠ 7 * k) ∧ (∀ k, che n ≠ 7 * k + 2) := by
  obtain ⟨k, hk⟩ := che_eq_seven_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem che_eq_one_iff {n : Nat} :
    che n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := seven_mul_add_one_le_che n
      omega
  · rintro rfl; rfl

/-- 8 is hit exactly at index 1. -/
theorem che_eq_eight_iff {n : Nat} :
    che n = 8 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, che_zero] at h; omega
      · omega
    · have hge : che 2 <= che n := che_mono (by omega)
      rw [che_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 9..21 is skipped entirely: every value is
    at most 8 or at least 22. -/
theorem che_le_eight_or_twentytwo_le (n : Nat) :
    che n <= 8 ∨ 22 <= che n := by
  by_cases hn : n <= 1
  · left
    have hle : che n <= che 1 := che_mono hn
    rw [che_one] at hle
    exact hle
  · right
    have hge : che 2 <= che n := che_mono (by omega)
    rw [che_two] at hge
    exact hge

/-- Boundary witness: 15 satisfies the `7k+1` invariant
    (`15 = 7*2+1`) yet is never hit, so the invariant is
    necessary but not sufficient. -/
theorem che_ne_fifteen (n : Nat) : che n ≠ 15 := by
  rcases che_le_eight_or_twentytwo_le n with h | h <;> omega

/-- Not additive: `che 2 ≠ che 1 + che 1` (22 against 16),
    and no constant step: the first two gaps differ. -/
theorem che_not_additive_no_constant_step :
    che 2 ≠ che 1 + che 1 ∧
    che 1 - che 0 ≠ che 2 - che 1 := by
  decide

/-- Unbounded values: past any bound some layer exceeds
    it, already at index equal to the bound. -/
theorem che_unbounded (bound : Nat) :
    ∃ n, bound < che n := by
  exact ⟨bound, by
    have h := seven_mul_add_one_le_che bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds more
    than that bound. -/
theorem che_gap_unbounded (bound : Nat) :
    ∃ n, bound < che (n + 1) - che n := by
  exact ⟨bound, by rw [che_gap]; omega⟩

end Theorem77
