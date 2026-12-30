/- theorem-73: Nat centered triangular boundary. Centered
  triangular numbers from scratch by their gap recurrence
  `ctr 0 = 1`, `ctr (n+1) = ctr n + 3 * (n+1)`
  (1, 4, 10, 19, 31, 46, ...): a centre dot ringed by
  triangular layers, each new layer adding a multiple of
  three.  Distinct from theorem-71 centered square (gap
  multiple of four, values `1 mod 4`), theorem-60 centered
  hexagonal (gap multiple of six), theorem-72
  tripling-plus-one (multiplicative, exponential) and the
  ordinary polygonal boundaries: here growth is quadratic
  with constant second difference exactly 3.  Pinned:
  every value at least 1 and at least `3n+1`, strict steps
  everywhere, monotonicity and injectivity, exact gap
  `3 * (n+1)`, gaps strictly increasing, every value
  `= 3k+1` for some k (hence `1 mod 3`, never 0, 2 or 3),
  1 hit exactly at index 0, 4 hit exactly at index 1, the
  whole band 5..9 skipped (7 is `1 mod 3` yet still never
  hit), not additive, no constant step, doubling fails
  (10 to 19), unbounded values and gaps.  Boundary: the
  mod-3 invariant is necessary but not sufficient -- 7
  passes it and is still skipped because the gap jumps
  straight from 4 to 10.
  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry. -/

namespace Theorem73

/-- Centered triangular numbers from scratch: seed 1, then
    each layer adds three times the layer index. -/
def ctr : Nat -> Nat
  | 0 => 1
  | n + 1 => ctr n + 3 * (n + 1)

theorem ctr_zero : ctr 0 = 1 := rfl
theorem ctr_one : ctr 1 = 4 := rfl
theorem ctr_two : ctr 2 = 10 := rfl
theorem ctr_three : ctr 3 = 19 := rfl
theorem ctr_four : ctr 4 = 31 := rfl
theorem ctr_five : ctr 5 = 46 := rfl

theorem ctr_succ (n : Nat) :
    ctr (n + 1) = ctr n + 3 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `3 * (n+1)`. -/
theorem ctr_gap (n : Nat) :
    ctr (n + 1) - ctr n = 3 * (n + 1) := by
  rw [ctr_succ]; omega

/-- Every step adds at least 3. -/
theorem ctr_add_three_le_succ (n : Nat) :
    ctr n + 3 <= ctr (n + 1) := by
  rw [ctr_succ]; omega

/-- Every step is strict. -/
theorem ctr_strict_step (n : Nat) :
    ctr n < ctr (n + 1) := by
  have h := ctr_add_three_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem ctr_mono_step (n : Nat) :
    ctr n <= ctr (n + 1) := by
  have h := ctr_strict_step n; omega

/-- Linear lower bound: at least `3n+1`, tight at the
    first two indices and strict from index 2 on. -/
theorem three_mul_add_one_le_ctr (n : Nat) :
    3 * n + 1 <= ctr n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [ctr_succ]
    show 3 * (n + 1) + 1 <= ctr n + 3 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_ctr (n : Nat) :
    1 <= ctr n := by
  have h := three_mul_add_one_le_ctr n; omega

/-- The mod-3 invariant: every value is `3k+1` for some
    k, since the seed is 1 and every gap is a multiple
    of three. -/
theorem ctr_eq_three_mul_add_one (n : Nat) :
    ∃ k, ctr n = 3 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    refine ⟨k + (n + 1), ?_⟩
    rw [ctr_succ, hk]
    omega

/-- Hence every value is congruent to 1 mod 3. -/
theorem ctr_mod_three (n : Nat) :
    ctr n % 3 = 1 := by
  obtain ⟨k, hk⟩ := ctr_eq_three_mul_add_one n
  omega

/-- Zero, two and three are never hit. -/
theorem ctr_ne_zero_two_three (n : Nat) :
    ctr n ≠ 0 ∧ ctr n ≠ 2 ∧ ctr n ≠ 3 := by
  obtain ⟨k, hk⟩ := ctr_eq_three_mul_add_one n
  omega

/-- Gaps strictly increase: each layer adds three more
    than the previous layer did. -/
theorem ctr_gap_lt_next_gap (n : Nat) :
    ctr (n + 1) - ctr n <
      ctr (n + 1 + 1) - ctr (n + 1) := by
  have g1 := ctr_gap n
  have g2 := ctr_gap (n + 1)
  omega

/-- Constant second difference, exactly 3: the quadratic
    signature, pinned without any closed form. -/
theorem ctr_second_difference (n : Nat) :
    (ctr (n + 1 + 1) - ctr (n + 1)) -
      (ctr (n + 1) - ctr n) = 3 := by
  have g1 := ctr_gap n
  have g2 := ctr_gap (n + 1)
  omega

/-- Strict growth over any positive index jump. -/
theorem ctr_lt_add_succ (m k : Nat) :
    ctr m < ctr (m + 1 + k) := by
  induction k with
  | zero =>
    rw [Nat.add_zero]
    exact ctr_strict_step m
  | succ k ih =>
    have hstep := ctr_strict_step (m + 1 + k)
    have heq : m + 1 + (k + 1) = (m + 1 + k) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity in the index. -/
theorem ctr_strict_mono {m n : Nat} (h : m < n) :
    ctr m < ctr n := by
  obtain ⟨k, hk⟩ := Nat.le.dest (show m + 1 <= n by omega)
  rw [← hk]
  exact ctr_lt_add_succ m k

/-- Monotonicity in the index. -/
theorem ctr_mono {m n : Nat} (h : m <= n) :
    ctr m <= ctr n := by
  by_cases heq : m = n
  · rw [heq]; exact Nat.le_refl _
  · have h' := ctr_strict_mono (show m < n by omega); omega

/-- Injectivity: no value repeats. -/
theorem ctr_injective : Function.Injective ctr := by
  intro m n h
  by_cases h1 : m < n
  · have h' := ctr_strict_mono h1; omega
  · by_cases h2 : n < m
    · have h' := ctr_strict_mono h2; omega
    · omega

/-- One is hit exactly at the seed index. -/
theorem ctr_eq_one_iff {n : Nat} :
    ctr n = 1 ↔ n = 0 := by
  cases n with
  | zero => decide
  | succ n =>
    have h := three_mul_add_one_le_ctr (n + 1)
    show ctr (n + 1) = 1 ↔ n + 1 = 0
    omega

/-- Four is hit exactly at index 1. -/
theorem ctr_eq_four_iff {n : Nat} :
    ctr n = 4 ↔ n = 1 := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      have h : ctr 2 <= ctr (n + 1 + 1) :=
        ctr_mono (by omega)
      have h2 : ctr 2 = 10 := rfl
      show ctr (n + 1 + 1) = 4 ↔ n + 1 + 1 = 1
      omega

/-- Boundary: the whole band 5..9 is skipped.  Most of
    it already fails the mod-3 invariant, but 7 passes
    that invariant and is skipped anyway -- the gap jumps
    from 4 straight to 10, and monotonicity keeps every
    later value at least 10. -/
theorem ctr_ne_five_to_nine (n : Nat) :
    ctr n ≠ 5 ∧ ctr n ≠ 6 ∧ ctr n ≠ 7 ∧ ctr n ≠ 8 ∧
    ctr n ≠ 9 := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      have h : ctr 2 <= ctr (n + 1 + 1) :=
        ctr_mono (by omega)
      have h2 : ctr 2 = 10 := rfl
      show ctr (n + 1 + 1) ≠ 5 ∧ ctr (n + 1 + 1) ≠ 6 ∧
        ctr (n + 1 + 1) ≠ 7 ∧ ctr (n + 1 + 1) ≠ 8 ∧
        ctr (n + 1 + 1) ≠ 9
      omega

/-- Not additive: the value at a sum of indices is not
    the sum of the values. -/
theorem ctr_not_additive :
    ctr (1 + 1) ≠ ctr 1 + ctr 1 := by
  decide

/-- No constant step: the first gap is 3, the second is
    6, so no single difference fits every step. -/
theorem ctr_no_constant_step :
    ¬ ∃ d, ∀ n, ctr (n + 1) = ctr n + d := by
  intro h
  obtain ⟨d, hd⟩ := h
  have h1 := hd 0
  have h2 := hd 1
  have e1 : ctr (0 + 1) = 4 := rfl
  have e2 : ctr 0 = 1 := rfl
  have e3 : ctr (1 + 1) = 10 := rfl
  have e4 : ctr 1 = 4 := rfl
  omega

/-- Doubling fails: 10 to 19 does not double, unlike
    the exponential neighbours. -/
theorem ctr_not_always_doubling :
    ¬ ∀ n, 2 * ctr n <= ctr (n + 1) := by
  intro h
  have h2 := h 2
  have e1 : ctr 2 = 10 := rfl
  have e2 : ctr (2 + 1) = 19 := rfl
  omega

/-- Values grow without bound. -/
theorem ctr_unbounded (b : Nat) :
    ∃ n, b < ctr n := by
  refine ⟨b + 1, ?_⟩
  have h := three_mul_add_one_le_ctr (b + 1); omega

/-- Gaps grow without bound: the gap at index b is
    exactly `3 * (b+1)`, already past b. -/
theorem ctr_gaps_unbounded (b : Nat) :
    ∃ n, b < ctr (n + 1) - ctr n := by
  refine ⟨b, ?_⟩
  have h := ctr_gap b
  omega

/-- Witnesses: small values, the skipped 7, and the
    failed doubling step. -/
theorem ctr_witnesses :
    ctr 0 = 1 ∧ ctr 1 = 4 ∧ ctr 2 = 10 ∧ ctr 3 = 19 ∧
    ctr 4 = 31 ∧ ctr 5 = 46 ∧
    ctr 1 < 7 ∧ 7 < ctr 2 ∧
    2 * ctr 1 <= ctr 2 ∧ ¬ 2 * ctr 2 <= ctr 3 := by
  decide

end Theorem73
