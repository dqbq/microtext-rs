/- theorem-70: Nat Sylvester boundary. Sylvester's sequence
  `syl 0 = 2`, `syl (n+1) = syl n * (syl n - 1) + 1`, from
  scratch (2, 3, 7, 43, 1807, ...).  Distinct from the
  neighbouring linear recurrences (theorem-55 Tribonacci,
  theorem-56 Padovan, theorem-68 Narayana): here each term
  is built from the previous term alone, multiplied by one
  less than itself, so growth is doubly exponential in
  character rather than exponential.  It is likewise
  distinct from theorem-63 Catalan and theorem-65 Motzkin
  (convolutions), theorem-66 Bell (partitions) and
  theorem-67 Stern (halving).  Pinned: every value at least
  2, strict steps everywhere, monotonicity and injectivity,
  the exact identity `syl (n+1) - 1 = syl n * (syl n - 1)`,
  the square corridor
  `(syl n - 1) * (syl n - 1) < syl (n+1) <= syl n * syl n`,
  doubling at every step from index 1 on, the exponential
  lower bound `3 * 2^k <= syl (k + 1)`, 0 and 1 never hit,
  4, 5 and 6 never hit, 2 hit exactly at index 0, 3 hit
  exactly at index 1, not additive, no constant step,
  unbounded values and gaps.  Boundary: the seed 2 is the
  only term that fails to at least double at the next step
  (2 to 3); from 3 on the multiplier `syl n - 1` is at
  least 2, every step at least doubles, and whole bands of
  values (4, 5, 6 between 3 and 7) are skipped forever.
  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry. -/

namespace Theorem70

/-- Sylvester's sequence from scratch: seed 2, then each
    term is the previous term times one less than itself,
    plus one. -/
def syl : Nat -> Nat
  | 0 => 2
  | n + 1 => syl n * (syl n - 1) + 1

theorem syl_zero : syl 0 = 2 := rfl
theorem syl_one : syl 1 = 3 := rfl
theorem syl_two : syl 2 = 7 := rfl
theorem syl_three : syl 3 = 43 := rfl
theorem syl_four : syl 4 = 1807 := rfl

theorem syl_succ (n : Nat) :
    syl (n + 1) = syl n * (syl n - 1) + 1 := rfl

/-- Every value is at least 2: the product term is at
    least `2 * 1`, so the sequence never falls back. -/
theorem two_le_syl (n : Nat) :
    2 <= syl n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [syl_succ]
    have hmul : 2 * 1 <= syl n * (syl n - 1) :=
      Nat.mul_le_mul ih (by omega)
    omega

/-- Zero and one are never hit. -/
theorem syl_ne_zero_one (n : Nat) :
    syl n ≠ 0 ∧ syl n ≠ 1 := by
  have h := two_le_syl n; omega

/-- Every step is strict: the multiplier `syl n - 1` is at
    least 1, so the product is at least `syl n` itself and
    the final `+ 1` pushes strictly past it. -/
theorem syl_strict_step (n : Nat) :
    syl n < syl (n + 1) := by
  rw [syl_succ]
  have h2 := two_le_syl n
  have hmul : syl n * 1 <= syl n * (syl n - 1) :=
    Nat.mul_le_mul (Nat.le_refl _) (by omega)
  rw [Nat.mul_one] at hmul
  omega

/-- Monotone step, from the strict step. -/
theorem syl_mono_step (n : Nat) :
    syl n <= syl (n + 1) := by
  have h := syl_strict_step n; omega

/-- Every value from index 1 on is at least 3. -/
theorem three_le_syl_succ (n : Nat) :
    3 <= syl (n + 1) := by
  have h1 := syl_strict_step n
  have h2 := two_le_syl n
  omega

/-- Exact identity: one less than the next term is exactly
    the previous term times one less than itself, nothing
    else. -/
theorem syl_succ_sub_one (n : Nat) :
    syl (n + 1) - 1 = syl n * (syl n - 1) := by
  rw [syl_succ]; omega

/-- Square corridor, lower wall: the next term strictly
    exceeds the square of one less than the current term. -/
theorem syl_pred_sq_lt_succ (n : Nat) :
    (syl n - 1) * (syl n - 1) < syl (n + 1) := by
  rw [syl_succ]
  have h2 := two_le_syl n
  have hmul : (syl n - 1) * (syl n - 1) <=
      syl n * (syl n - 1) :=
    Nat.mul_le_mul (by omega) (Nat.le_refl _)
  omega

/-- Square corridor, upper wall: the next term is at most
    the square of the current term, since
    `syl n * (syl n - 1) + 1 <= syl n * (syl n - 1) + syl n`
    and the right side is `syl n * syl n`. -/
theorem syl_succ_le_sq (n : Nat) :
    syl (n + 1) <= syl n * syl n := by
  have h2 := two_le_syl n
  have hdecomp : syl n = (syl n - 1) + 1 := by omega
  calc syl (n + 1) = syl n * (syl n - 1) + 1 := rfl
    _ <= syl n * (syl n - 1) + syl n := by omega
    _ = syl n * ((syl n - 1) + 1) := by
        rw [Nat.mul_add, Nat.mul_one]
    _ = syl n * syl n := by rw [← hdecomp]

/-- Doubling boundary: once a term is at least 3, the
    multiplier `syl n - 1` is at least 2, so the next term
    at least doubles it.  Only the seed 2 escapes. -/
theorem double_le_syl_succ_of_three_le {n : Nat}
    (h : 3 <= syl n) :
    2 * syl n <= syl (n + 1) := by
  rw [syl_succ]
  have hmul : syl n * 2 <= syl n * (syl n - 1) :=
    Nat.mul_le_mul (Nat.le_refl _) (by omega)
  omega

/-- Doubling at every step from index 1 on. -/
theorem double_le_syl_succ_succ (n : Nat) :
    2 * syl (n + 1) <= syl (n + 1 + 1) :=
  double_le_syl_succ_of_three_le (three_le_syl_succ n)

/-- Exponential lower bound from index 1 on, by iterating
    the doubling. -/
theorem three_mul_two_pow_le_syl (k : Nat) :
    3 * 2 ^ k <= syl (k + 1) := by
  induction k with
  | zero => decide
  | succ k ih =>
    have hpow : 2 ^ (k + 1) = 2 ^ k * 2 := rfl
    have hd := double_le_syl_succ_succ k
    rw [hpow]
    show 3 * (2 ^ k * 2) <= syl (k + 1 + 1)
    omega

/-- Linear lower bound, for unboundedness. -/
theorem add_two_le_syl (n : Nat) :
    n + 2 <= syl n := by
  induction n with
  | zero => decide
  | succ n ih =>
    have h := syl_strict_step n
    show n + 1 + 2 <= syl (n + 1)
    omega

/-- Strict growth over any positive index jump. -/
theorem syl_lt_add_succ (m k : Nat) :
    syl m < syl (m + 1 + k) := by
  induction k with
  | zero =>
    rw [Nat.add_zero]
    exact syl_strict_step m
  | succ k ih =>
    have hstep := syl_strict_step (m + 1 + k)
    have heq : m + 1 + (k + 1) = (m + 1 + k) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity in the index. -/
theorem syl_strict_mono {m n : Nat} (h : m < n) :
    syl m < syl n := by
  obtain ⟨k, hk⟩ := Nat.le.dest (show m + 1 <= n by omega)
  rw [← hk]
  exact syl_lt_add_succ m k

/-- Monotonicity in the index. -/
theorem syl_mono {m n : Nat} (h : m <= n) :
    syl m <= syl n := by
  by_cases heq : m = n
  · rw [heq]; exact Nat.le_refl _
  · have h' := syl_strict_mono (show m < n by omega); omega

/-- Injectivity: no value repeats, unlike the flat starts
    of the neighbouring linear recurrences. -/
theorem syl_injective : Function.Injective syl := by
  intro m n h
  by_cases h1 : m < n
  · have h' := syl_strict_mono h1; omega
  · by_cases h2 : n < m
    · have h' := syl_strict_mono h2; omega
    · omega

/-- Boundary: 4, 5 and 6 are never hit -- the values at
    indices 0 and 1 are 2 and 3, and from index 2 on the
    value is at least 7 by monotonicity. -/
theorem syl_ne_four_five_six (n : Nat) :
    syl n ≠ 4 ∧ syl n ≠ 5 ∧ syl n ≠ 6 := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      have h : syl 2 <= syl (n + 1 + 1) :=
        syl_mono (by omega)
      have h2 : syl 2 = 7 := rfl
      show syl (n + 1 + 1) ≠ 4 ∧ syl (n + 1 + 1) ≠ 5 ∧
        syl (n + 1 + 1) ≠ 6
      omega

/-- Two is hit exactly at the seed index. -/
theorem syl_eq_two_iff {n : Nat} :
    syl n = 2 ↔ n = 0 := by
  cases n with
  | zero => decide
  | succ n =>
    have h := three_le_syl_succ n
    show syl (n + 1) = 2 ↔ n + 1 = 0
    omega

/-- Three is hit exactly at index 1: the one step that
    does not double. -/
theorem syl_eq_three_iff {n : Nat} :
    syl n = 3 ↔ n = 1 := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      have h : syl 2 <= syl (n + 1 + 1) :=
        syl_mono (by omega)
      have h2 : syl 2 = 7 := rfl
      show syl (n + 1 + 1) = 3 ↔ n + 1 + 1 = 1
      omega

/-- Not additive: the value at a sum of indices is not the
    sum of the values. -/
theorem syl_not_additive :
    syl (1 + 1) ≠ syl 1 + syl 1 := by
  decide

/-- No constant step: the first gap is 1, the second is 4,
    so no single difference fits every step. -/
theorem syl_no_constant_step :
    ¬ ∃ d, ∀ n, syl (n + 1) = syl n + d := by
  intro h
  obtain ⟨d, hd⟩ := h
  have h1 := hd 0
  have h2 := hd 1
  have e1 : syl (0 + 1) = 3 := rfl
  have e2 : syl 0 = 2 := rfl
  have e3 : syl (1 + 1) = 7 := rfl
  have e4 : syl 1 = 3 := rfl
  omega

/-- Values grow without bound. -/
theorem syl_unbounded (b : Nat) :
    ∃ n, b < syl n := by
  refine ⟨b + 1, ?_⟩
  have h := add_two_le_syl (b + 1); omega

/-- Gaps grow without bound: from index 1 on each step at
    least doubles, so the gap is at least the current
    value, which itself grows without bound. -/
theorem syl_gaps_unbounded (b : Nat) :
    ∃ n, b < syl (n + 1) - syl n := by
  refine ⟨b + 1, ?_⟩
  have hd := double_le_syl_succ_of_three_le
    (three_le_syl_succ b)
  have hl := add_two_le_syl (b + 1)
  show b < syl (b + 1 + 1) - syl (b + 1)
  omega

/-- Witnesses: small values and the skipped band. -/
theorem syl_witnesses :
    syl 0 = 2 ∧ syl 1 = 3 ∧ syl 2 = 7 ∧ syl 3 = 43 ∧
    syl 4 = 1807 ∧
    syl 1 < 4 ∧ 6 < syl 2 ∧
    2 * syl 0 > syl 1 ∧ 2 * syl 1 <= syl 2 := by
  decide

end Theorem70
