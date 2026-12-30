/- theorem-72: Nat tripling-plus-one boundary.  The sequence
  `tri 0 = 1`, `tri (n+1) = 3 * tri n + 1`, from scratch
  (1, 4, 13, 40, 121, 364, ...).  Distinct from
  theorem-52 Jacobsthal (history-weighted doubling, flat
  first step, odd values), theorem-47 Mersenne and
  theorem-48 repunit (closed powers), theorem-70 Sylvester
  (self-multiplying, doubly exponential character) and the
  neighbouring polygonal/convolution boundaries: here one
  previous term alone is tripled and shifted by one, so
  growth is exactly exponential with ratio 3.  Pinned: the
  exact doubled closed form `2 * tri n + 1 = 3 * 3 ^ n`,
  the corridor `3 ^ n <= tri n < 2 * 3 ^ n`, every value
  congruent to 1 mod 3, strict steps everywhere, the exact
  gap `tri (n+1) - tri n = 2 * tri n + 1` (always at
  least 3 and strictly larger than the current value),
  the step corridor `3 * tri n < tri (n+1) <= 4 * tri n`,
  parity flipping at every step, monotonicity and
  injectivity, 0, 2 and 3 never hit, the whole band
  5..12 never hit, 1 hit exactly at index 0, 4 hit exactly
  at index 1, not additive, no constant step, unbounded
  values and gaps.  Boundary: the `+1` shift pins every
  value to 1 mod 3, so two of every three integers are
  skipped forever, yet the seed 1 still lets the first
  step exactly quadruple (`tri 1 = 4 * tri 0`) -- the only
  step attaining the upper wall of the corridor.
  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry. -/

namespace Theorem72

/-- Tripling-plus-one sequence from scratch: seed 1, then
    each term is three times the previous term, plus one. -/
def tri : Nat -> Nat
  | 0 => 1
  | n + 1 => 3 * tri n + 1

theorem tri_zero : tri 0 = 1 := rfl
theorem tri_one : tri 1 = 4 := rfl
theorem tri_two : tri 2 = 13 := rfl
theorem tri_three : tri 3 = 40 := rfl
theorem tri_four : tri 4 = 121 := rfl
theorem tri_five : tri 5 = 364 := rfl

theorem tri_succ (n : Nat) :
    tri (n + 1) = 3 * tri n + 1 := rfl

/-- Every value is at least 1. -/
theorem one_le_tri (n : Nat) :
    1 <= tri n := by
  induction n with
  | zero => decide
  | succ n _ih =>
    rw [tri_succ]; omega

/-- Every value is positive. -/
theorem tri_pos (n : Nat) :
    0 < tri n := by
  have h := one_le_tri n; omega

/-- Exact doubled closed form: doubling a value and adding
    one lands exactly on the next power of three.  This is
    the whole sequence in one identity. -/
theorem two_mul_tri_add_one (n : Nat) :
    2 * tri n + 1 = 3 * 3 ^ n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have hpow : 3 ^ (n + 1) = 3 ^ n * 3 := rfl
    rw [tri_succ, hpow]
    omega

/-- Power corridor, lower wall: a value is at least the
    matching power of three. -/
theorem pow_three_le_tri (n : Nat) :
    3 ^ n <= tri n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have hpow : 3 ^ (n + 1) = 3 ^ n * 3 := rfl
    rw [tri_succ, hpow]
    omega

/-- Power corridor, upper wall: a value stays strictly
    below twice the matching power of three, from the
    exact doubled closed form. -/
theorem tri_lt_two_mul_pow_three (n : Nat) :
    tri n < 2 * 3 ^ n := by
  have h := two_mul_tri_add_one n
  have hpos : 0 < 3 ^ n :=
    Nat.pow_pos (show (0 : Nat) < 3 by decide)
  omega

/-- Boundary: every value is congruent to 1 mod 3.  The
    seed is 1 and tripling contributes nothing mod 3, so
    the `+1` shift is the only residue ever seen. -/
theorem tri_mod_three (n : Nat) :
    tri n % 3 = 1 := by
  cases n with
  | zero => decide
  | succ n =>
    rw [tri_succ]; omega

/-- Zero, two and three are never hit: wrong residue
    mod 3 (and zero is below every value anyway). -/
theorem tri_ne_zero_two_three (n : Nat) :
    tri n ≠ 0 ∧ tri n ≠ 2 ∧ tri n ≠ 3 := by
  have h := tri_mod_three n
  have h1 := one_le_tri n
  omega

/-- Every step is strict. -/
theorem tri_strict_step (n : Nat) :
    tri n < tri (n + 1) := by
  rw [tri_succ]
  have h := one_le_tri n; omega

/-- Monotone step, from the strict step. -/
theorem tri_mono_step (n : Nat) :
    tri n <= tri (n + 1) := by
  have h := tri_strict_step n; omega

/-- Exact gap: each step adds twice the current value
    plus one -- the gap itself is the doubled closed-form
    quantity, so gaps triple in step with the values. -/
theorem tri_gap (n : Nat) :
    tri (n + 1) - tri n = 2 * tri n + 1 := by
  rw [tri_succ]; omega

/-- Every gap is at least 3, attained only at the seed
    step 1 to 4. -/
theorem three_le_tri_gap (n : Nat) :
    3 <= tri (n + 1) - tri n := by
  rw [tri_gap]
  have h := one_le_tri n; omega

/-- Every gap strictly exceeds the current value: the
    sequence more than doubles its distance travelled at
    each step. -/
theorem tri_lt_tri_gap (n : Nat) :
    tri n < tri (n + 1) - tri n := by
  rw [tri_gap]
  have h := one_le_tri n; omega

/-- Step corridor, lower wall: the next value strictly
    exceeds triple the current value. -/
theorem three_mul_tri_lt_succ (n : Nat) :
    3 * tri n < tri (n + 1) := by
  rw [tri_succ]; omega

/-- Step corridor, upper wall: the next value is at most
    quadruple the current value, since the `+1` shift is
    absorbed by `1 <= tri n`.  Equality holds only at the
    seed step. -/
theorem tri_succ_le_four_mul (n : Nat) :
    tri (n + 1) <= 4 * tri n := by
  rw [tri_succ]
  have h := one_le_tri n; omega

/-- The first step attains the upper wall exactly; every
    later step is strictly inside the corridor. -/
theorem tri_succ_lt_four_mul_succ (n : Nat) :
    tri (n + 1 + 1) < 4 * tri (n + 1) := by
  rw [tri_succ (n + 1)]
  have h : 2 <= tri (n + 1) := by
    rw [tri_succ]
    have h1 := one_le_tri n; omega
  omega

/-- Parity flips at every step: tripling preserves parity
    and the `+1` shift reverses it. -/
theorem tri_parity_flip (n : Nat) :
    tri (n + 1) % 2 ≠ tri n % 2 := by
  rw [tri_succ]; omega

/-- Linear lower bound, for unboundedness. -/
theorem add_one_le_tri (n : Nat) :
    n + 1 <= tri n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := tri_strict_step n
    show n + 1 + 1 <= tri (n + 1)
    omega

/-- Strict growth over any positive index jump. -/
theorem tri_lt_add_succ (m k : Nat) :
    tri m < tri (m + 1 + k) := by
  induction k with
  | zero =>
    rw [Nat.add_zero]
    exact tri_strict_step m
  | succ k ih =>
    have hstep := tri_strict_step (m + 1 + k)
    have heq : m + 1 + (k + 1) = (m + 1 + k) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity in the index. -/
theorem tri_strict_mono {m n : Nat} (h : m < n) :
    tri m < tri n := by
  obtain ⟨k, hk⟩ := Nat.le.dest (show m + 1 <= n by omega)
  rw [← hk]
  exact tri_lt_add_succ m k

/-- Monotonicity in the index. -/
theorem tri_mono {m n : Nat} (h : m <= n) :
    tri m <= tri n := by
  by_cases heq : m = n
  · rw [heq]; exact Nat.le_refl _
  · have h' := tri_strict_mono (show m < n by omega); omega

/-- Injectivity: no value repeats; unlike Jacobsthal there
    is no flat first step. -/
theorem tri_injective : Function.Injective tri := by
  intro m n h
  by_cases h1 : m < n
  · have h' := tri_strict_mono h1; omega
  · by_cases h2 : n < m
    · have h' := tri_strict_mono h2; omega
    · omega

/-- Boundary: the whole band 5..12 is never hit -- the
    values at indices 0 and 1 are 1 and 4, and from index
    2 on the value is at least 13 by monotonicity. -/
theorem tri_ne_five_to_twelve (n : Nat) :
    tri n ≠ 5 ∧ tri n ≠ 6 ∧ tri n ≠ 7 ∧ tri n ≠ 8 ∧
    tri n ≠ 9 ∧ tri n ≠ 10 ∧ tri n ≠ 11 ∧ tri n ≠ 12 := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      have h : tri 2 <= tri (n + 1 + 1) :=
        tri_mono (by omega)
      have h2 : tri 2 = 13 := rfl
      show tri (n + 1 + 1) ≠ 5 ∧ tri (n + 1 + 1) ≠ 6 ∧
        tri (n + 1 + 1) ≠ 7 ∧ tri (n + 1 + 1) ≠ 8 ∧
        tri (n + 1 + 1) ≠ 9 ∧ tri (n + 1 + 1) ≠ 10 ∧
        tri (n + 1 + 1) ≠ 11 ∧ tri (n + 1 + 1) ≠ 12
      omega

/-- One is hit exactly at the seed index. -/
theorem tri_eq_one_iff {n : Nat} :
    tri n = 1 ↔ n = 0 := by
  cases n with
  | zero => decide
  | succ n =>
    have h : 4 <= tri (n + 1) := by
      rw [tri_succ]
      have h1 := one_le_tri n; omega
    show tri (n + 1) = 1 ↔ n + 1 = 0
    omega

/-- Four is hit exactly at index 1: the one step that
    attains the quadruple upper wall. -/
theorem tri_eq_four_iff {n : Nat} :
    tri n = 4 ↔ n = 1 := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      have h : tri 2 <= tri (n + 1 + 1) :=
        tri_mono (by omega)
      have h2 : tri 2 = 13 := rfl
      show tri (n + 1 + 1) = 4 ↔ n + 1 + 1 = 1
      omega

/-- Not additive: the value at a sum of indices is not the
    sum of the values. -/
theorem tri_not_additive :
    tri (1 + 1) ≠ tri 1 + tri 1 := by
  decide

/-- No constant step: the first gap is 3, the second is 9,
    so no single difference fits every step. -/
theorem tri_no_constant_step :
    ¬ ∃ d, ∀ n, tri (n + 1) = tri n + d := by
  intro h
  obtain ⟨d, hd⟩ := h
  have h1 := hd 0
  have h2 := hd 1
  have e1 : tri (0 + 1) = 4 := rfl
  have e2 : tri 0 = 1 := rfl
  have e3 : tri (1 + 1) = 13 := rfl
  have e4 : tri 1 = 4 := rfl
  omega

/-- Values grow without bound. -/
theorem tri_unbounded (b : Nat) :
    ∃ n, b < tri n := by
  refine ⟨b + 1, ?_⟩
  have h := add_one_le_tri (b + 1); omega

/-- Gaps grow without bound: the gap at index `b` is
    `2 * tri b + 1`, already past `b` by the linear lower
    bound. -/
theorem tri_gaps_unbounded (b : Nat) :
    ∃ n, b < tri (n + 1) - tri n := by
  refine ⟨b, ?_⟩
  rw [tri_gap]
  have h := add_one_le_tri b; omega

/-- Witnesses: small values, the skipped band, and the
    seed step attaining the quadruple wall. -/
theorem tri_witnesses :
    tri 0 = 1 ∧ tri 1 = 4 ∧ tri 2 = 13 ∧ tri 3 = 40 ∧
    tri 4 = 121 ∧ tri 5 = 364 ∧
    tri 1 < 5 ∧ 12 < tri 2 ∧
    tri 1 = 4 * tri 0 ∧ tri 2 < 4 * tri 1 := by
  decide

end Theorem72
