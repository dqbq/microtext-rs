/- theorem-71: Nat centered square boundary. Centered square
  numbers from scratch by their gap recurrence
  `csq 0 = 1`, `csq (n+1) = csq n + 4 * (n+1)`
  (1, 5, 13, 25, 41, 61, ...): a centre dot ringed by
  square layers, each new layer adding a multiple of four.
  Distinct from theorem-42 square (gap `2n+1`, odd gaps),
  theorem-49/61 pronic, theorem-57 pentagonal and
  theorem-58/59 hexagonal (already landed, so not repeated
  here), theorem-60 centered hexagonal (gap multiple of
  six) and theorem-64 star.  Pinned: every value at least
  1 and at least `4n+1`, strict steps everywhere,
  monotonicity and injectivity, exact gap `4 * (n+1)`,
  gaps strictly increasing with constant second difference
  exactly 4, every value `= 4k+1` for some k (hence odd,
  never even, never 2, 3 or 4), 1 hit exactly at index 0,
  5 hit exactly at index 1, the whole band 6..12 skipped
  (9 is `1 mod 4` yet still never hit), not additive, no
  constant step, doubling fails (13 to 25), unbounded
  values and gaps.  Boundary: the mod-4 invariant is
  necessary but not sufficient -- 9 passes it and is still
  skipped because the gap jumps straight from 5 to 13.
  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry. -/

namespace Theorem71

/-- Centered square numbers from scratch: seed 1, then
    each layer adds four times the layer index. -/
def csq : Nat -> Nat
  | 0 => 1
  | n + 1 => csq n + 4 * (n + 1)

theorem csq_zero : csq 0 = 1 := rfl
theorem csq_one : csq 1 = 5 := rfl
theorem csq_two : csq 2 = 13 := rfl
theorem csq_three : csq 3 = 25 := rfl
theorem csq_four : csq 4 = 41 := rfl
theorem csq_five : csq 5 = 61 := rfl

theorem csq_succ (n : Nat) :
    csq (n + 1) = csq n + 4 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `4 * (n+1)`. -/
theorem csq_gap (n : Nat) :
    csq (n + 1) - csq n = 4 * (n + 1) := by
  rw [csq_succ]; omega

/-- Every step adds at least 4. -/
theorem csq_add_four_le_succ (n : Nat) :
    csq n + 4 <= csq (n + 1) := by
  rw [csq_succ]; omega

/-- Every step is strict. -/
theorem csq_strict_step (n : Nat) :
    csq n < csq (n + 1) := by
  have h := csq_add_four_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem csq_mono_step (n : Nat) :
    csq n <= csq (n + 1) := by
  have h := csq_strict_step n; omega

/-- Linear lower bound: at least `4n+1`, tight at the
    first two indices and strict from index 2 on. -/
theorem four_mul_add_one_le_csq (n : Nat) :
    4 * n + 1 <= csq n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [csq_succ]
    show 4 * (n + 1) + 1 <= csq n + 4 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_csq (n : Nat) :
    1 <= csq n := by
  have h := four_mul_add_one_le_csq n; omega

/-- The mod-4 invariant: every value is `4k+1` for some
    k, since the seed is 1 and every gap is a multiple
    of four. -/
theorem csq_eq_four_mul_add_one (n : Nat) :
    ∃ k, csq n = 4 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    refine ⟨k + (n + 1), ?_⟩
    rw [csq_succ, hk]
    omega

/-- Hence every value is odd. -/
theorem csq_odd (n : Nat) :
    ∃ k, csq n = 2 * k + 1 := by
  obtain ⟨k, hk⟩ := csq_eq_four_mul_add_one n
  exact ⟨2 * k, by omega⟩

/-- Hence no value is even. -/
theorem csq_ne_even (n : Nat) :
    ¬ ∃ k, csq n = 2 * k := by
  obtain ⟨k, hk⟩ := csq_eq_four_mul_add_one n
  intro h
  obtain ⟨m, hm⟩ := h
  omega

/-- Two, three and four are never hit. -/
theorem csq_ne_two_three_four (n : Nat) :
    csq n ≠ 2 ∧ csq n ≠ 3 ∧ csq n ≠ 4 := by
  obtain ⟨k, hk⟩ := csq_eq_four_mul_add_one n
  omega

/-- Gaps strictly increase: each layer adds four more
    than the previous layer did. -/
theorem csq_gap_lt_next_gap (n : Nat) :
    csq (n + 1) - csq n <
      csq (n + 1 + 1) - csq (n + 1) := by
  have g1 := csq_gap n
  have g2 := csq_gap (n + 1)
  omega

/-- Constant second difference, exactly 4: the quadratic
    signature, pinned without any closed form. -/
theorem csq_second_difference (n : Nat) :
    (csq (n + 1 + 1) - csq (n + 1)) -
      (csq (n + 1) - csq n) = 4 := by
  have g1 := csq_gap n
  have g2 := csq_gap (n + 1)
  omega

/-- Strict growth over any positive index jump. -/
theorem csq_lt_add_succ (m k : Nat) :
    csq m < csq (m + 1 + k) := by
  induction k with
  | zero =>
    rw [Nat.add_zero]
    exact csq_strict_step m
  | succ k ih =>
    have hstep := csq_strict_step (m + 1 + k)
    have heq : m + 1 + (k + 1) = (m + 1 + k) + 1 := by omega
    rw [heq]
    omega

/-- Strict monotonicity in the index. -/
theorem csq_strict_mono {m n : Nat} (h : m < n) :
    csq m < csq n := by
  obtain ⟨k, hk⟩ := Nat.le.dest (show m + 1 <= n by omega)
  rw [← hk]
  exact csq_lt_add_succ m k

/-- Monotonicity in the index. -/
theorem csq_mono {m n : Nat} (h : m <= n) :
    csq m <= csq n := by
  by_cases heq : m = n
  · rw [heq]; exact Nat.le_refl _
  · have h' := csq_strict_mono (show m < n by omega); omega

/-- Injectivity: no value repeats. -/
theorem csq_injective : Function.Injective csq := by
  intro m n h
  by_cases h1 : m < n
  · have h' := csq_strict_mono h1; omega
  · by_cases h2 : n < m
    · have h' := csq_strict_mono h2; omega
    · omega

/-- One is hit exactly at the seed index. -/
theorem csq_eq_one_iff {n : Nat} :
    csq n = 1 ↔ n = 0 := by
  cases n with
  | zero => decide
  | succ n =>
    have h := four_mul_add_one_le_csq (n + 1)
    show csq (n + 1) = 1 ↔ n + 1 = 0
    omega

/-- Five is hit exactly at index 1. -/
theorem csq_eq_five_iff {n : Nat} :
    csq n = 5 ↔ n = 1 := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      have h : csq 2 <= csq (n + 1 + 1) :=
        csq_mono (by omega)
      have h2 : csq 2 = 13 := rfl
      show csq (n + 1 + 1) = 5 ↔ n + 1 + 1 = 1
      omega

/-- Boundary: the whole band 6..12 is skipped.  Most of
    it already fails the mod-4 invariant, but 9 passes
    that invariant and is skipped anyway -- the gap jumps
    from 5 straight to 13, and monotonicity keeps every
    later value at least 13. -/
theorem csq_ne_six_to_twelve (n : Nat) :
    csq n ≠ 6 ∧ csq n ≠ 7 ∧ csq n ≠ 8 ∧ csq n ≠ 9 ∧
    csq n ≠ 10 ∧ csq n ≠ 11 ∧ csq n ≠ 12 := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      have h : csq 2 <= csq (n + 1 + 1) :=
        csq_mono (by omega)
      have h2 : csq 2 = 13 := rfl
      show csq (n + 1 + 1) ≠ 6 ∧ csq (n + 1 + 1) ≠ 7 ∧
        csq (n + 1 + 1) ≠ 8 ∧ csq (n + 1 + 1) ≠ 9 ∧
        csq (n + 1 + 1) ≠ 10 ∧ csq (n + 1 + 1) ≠ 11 ∧
        csq (n + 1 + 1) ≠ 12
      omega

/-- Not additive: the value at a sum of indices is not
    the sum of the values. -/
theorem csq_not_additive :
    csq (1 + 1) ≠ csq 1 + csq 1 := by
  decide

/-- No constant step: the first gap is 4, the second is
    8, so no single difference fits every step. -/
theorem csq_no_constant_step :
    ¬ ∃ d, ∀ n, csq (n + 1) = csq n + d := by
  intro h
  obtain ⟨d, hd⟩ := h
  have h1 := hd 0
  have h2 := hd 1
  have e1 : csq (0 + 1) = 5 := rfl
  have e2 : csq 0 = 1 := rfl
  have e3 : csq (1 + 1) = 13 := rfl
  have e4 : csq 1 = 5 := rfl
  omega

/-- Doubling fails: 13 to 25 does not double, unlike
    the exponential neighbours. -/
theorem csq_not_always_doubling :
    ¬ ∀ n, 2 * csq n <= csq (n + 1) := by
  intro h
  have h2 := h 2
  have e1 : csq 2 = 13 := rfl
  have e2 : csq (2 + 1) = 25 := rfl
  omega

/-- Values grow without bound. -/
theorem csq_unbounded (b : Nat) :
    ∃ n, b < csq n := by
  refine ⟨b + 1, ?_⟩
  have h := four_mul_add_one_le_csq (b + 1); omega

/-- Gaps grow without bound: the gap at index b is
    exactly `4 * (b+1)`, already past b. -/
theorem csq_gaps_unbounded (b : Nat) :
    ∃ n, b < csq (n + 1) - csq n := by
  refine ⟨b, ?_⟩
  have h := csq_gap b
  omega

/-- Witnesses: small values, the skipped 9, and the
    failed doubling step. -/
theorem csq_witnesses :
    csq 0 = 1 ∧ csq 1 = 5 ∧ csq 2 = 13 ∧ csq 3 = 25 ∧
    csq 4 = 41 ∧ csq 5 = 61 ∧
    csq 1 < 9 ∧ 9 < csq 2 ∧
    2 * csq 1 <= csq 2 ∧ ¬ 2 * csq 2 <= csq 3 := by
  decide

end Theorem71
