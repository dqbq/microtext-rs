/- theorem-61: Nat pronic (oblong) boundary, direct form.
  Pronic numbers defined from scratch directly as
  `pronic n = n * (n + 1)`, giving 0, 2, 6, 12, 20, 30, ...
  Distinct from theorem-58/59 hexagonal (gap 4n+1, parity flips)
  and from theorem-49, which built the same sequence recursively
  and pinned closed form/evenness/gap: here the direct product
  definition is the starting point and the pinned facts are the
  ones the product form makes visible -- the value sits strictly
  between consecutive squares `n*n` and `(n+1)*(n+1)` (for n >= 1
  on the left), `4 * pronic n + 1` is exactly the odd square
  `(2n+1)*(2n+1)`, consecutive values sum to twice a square
  `pronic n + pronic (n+1) = 2 * ((n+1)*(n+1))`, and doubling
  the index obeys `pronic (2n) + 2n = 4 * pronic n`.  Also pinned:
  exact gap `2*(n+1)` growing by exactly 2 per step (constant
  second difference 2), evenness, strict monotonicity and
  injectivity, every value strictly between consecutive terms
  skipped by all indices, 1 and 3..5 and 7..11 never hit,
  0, 2, 6 hit exactly once each, unbounded values and gaps.
  Boundary: a product of two consecutive naturals is trapped
  between two consecutive squares, so it is never itself a
  square (for n >= 1), while `4P+1` always lands exactly on
  an odd square -- the skipped runs lengthen without bound
  around a rigid square corridor.  Classical prior art.
  Condition 8: no novelty claim.  Core Lean only, no sorry. -/

namespace Theorem61

/-- Pronic (oblong) numbers from scratch, direct product form:
    `pronic n = n * (n + 1)`. -/
def pronic : Nat -> Nat
  | n => n * (n + 1)

theorem pronic_zero : pronic 0 = 0 := rfl
theorem pronic_one : pronic 1 = 2 := rfl
theorem pronic_two : pronic 2 = 6 := rfl
theorem pronic_three : pronic 3 = 12 := rfl

/-- Auxiliary expansion: distributivity over two sums, proved
    from core `Nat.add_mul` / `Nat.mul_add` only. -/
theorem expand_mul_add (a b c d : Nat) :
    (a + b) * (c + d) = a * c + a * d + b * c + b * d := by
  calc (a + b) * (c + d) = a * (c + d) + b * (c + d) :=
        Nat.add_mul a b (c + d)
    _ = (a * c + a * d) + (b * c + b * d) := by
        rw [Nat.mul_add, Nat.mul_add]
    _ = a * c + a * d + b * c + b * d := by omega

/-- Auxiliary: doubling both factors quadruples the square. -/
theorem two_mul_sq (n : Nat) :
    (2 * n) * (2 * n) = 4 * (n * n) := by
  have hcomm : n * (2 * n) = 2 * (n * n) := by
    rw [← Nat.mul_assoc n 2 n, Nat.mul_comm n 2,
      Nat.mul_assoc 2 n n]
  calc (2 * n) * (2 * n) = 2 * (n * (2 * n)) :=
        Nat.mul_assoc 2 n (2 * n)
    _ = 2 * (2 * (n * n)) := by rw [hcomm]
    _ = 4 * (n * n) := by omega

/-- The direct form unfolded against the square: `pronic n`
    is the square `n*n` plus the index itself. -/
theorem pronic_eq_sq_add (n : Nat) :
    pronic n = n * n + n := by
  show n * (n + 1) = n * n + n
  rw [Nat.mul_succ, Nat.mul_one]

/-- Exact step gap: each step adds the next even number. -/
theorem pronic_succ (n : Nat) :
    pronic (n + 1) = pronic n + 2 * (n + 1) := by
  have h1 : pronic (n + 1) = (n + 1) * (n + 2) := rfl
  have h2 := expand_mul_add n 1 n 2
  have h3 := pronic_eq_sq_add n
  omega

theorem pronic_gap (n : Nat) :
    pronic (n + 1) - pronic n = 2 * (n + 1) := by
  have h := pronic_succ n; omega

/-- Every gap is even: the sequence only ever lands on evens. -/
theorem pronic_gap_even (n : Nat) :
    ∃ k, pronic (n + 1) - pronic n = 2 * k := by
  exact ⟨n + 1, pronic_gap n⟩

/-- The gaps grow by exactly 2 per step: constant second
    difference 2, the pronic signature. -/
theorem pronic_gap_grows_by_two (n : Nat) :
    pronic (n + 2) - pronic (n + 1) =
      (pronic (n + 1) - pronic n) + 2 := by
  have h1 := pronic_gap (n + 1)
  have h0 := pronic_gap n
  have heq : pronic (n + 2) = pronic (n + 1 + 1) := rfl
  omega

/-- Square corridor, lower wall: the square is at or below
    the pronic number, strictly below from index 1 on. -/
theorem sq_le_pronic (n : Nat) :
    n * n <= pronic n := by
  have h := pronic_eq_sq_add n; omega

theorem sq_lt_pronic_succ (n : Nat) :
    (n + 1) * (n + 1) < pronic (n + 1) := by
  have h := pronic_eq_sq_add (n + 1); omega

/-- Square corridor, upper wall: the pronic number is strictly
    below the next square, at every index. -/
theorem pronic_lt_next_sq (n : Nat) :
    pronic n < (n + 1) * (n + 1) := by
  have h1 := pronic_eq_sq_add n
  have h2 := expand_mul_add n 1 n 1
  omega

/-- The corridor in one statement: for `n >= 1` the pronic
    number lies strictly between two consecutive squares. -/
theorem pronic_between_squares (n : Nat) :
    (n + 1) * (n + 1) < pronic (n + 1) ∧
    pronic (n + 1) < (n + 2) * (n + 2) := by
  refine ⟨sq_lt_pronic_succ n, ?_⟩
  have h := pronic_lt_next_sq (n + 1)
  have heq : (n + 1 + 1) = n + 2 := rfl
  omega

/-- Four times a pronic number plus one is exactly the odd
    square `(2n+1)*(2n+1)`: the square corridor made exact. -/
theorem four_pronic_add_one (n : Nat) :
    4 * pronic n + 1 = (2 * n + 1) * (2 * n + 1) := by
  have h1 := pronic_eq_sq_add n
  have h2 := expand_mul_add (2 * n) 1 (2 * n) 1
  have h3 := two_mul_sq n
  omega

/-- Consecutive pronic numbers sum to twice a square. -/
theorem pronic_add_succ (n : Nat) :
    pronic n + pronic (n + 1) = 2 * ((n + 1) * (n + 1)) := by
  have h1 := pronic_eq_sq_add n
  have h2 := pronic_eq_sq_add (n + 1)
  have h3 := expand_mul_add n 1 n 1
  omega

/-- Doubling the index: `pronic (2n) + 2n = 4 * pronic n`,
    so doubling falls short of quadrupling by exactly `2n`. -/
theorem pronic_double (n : Nat) :
    pronic (2 * n) + 2 * n = 4 * pronic n := by
  have h1 : pronic (2 * n) = (2 * n) * (2 * n + 1) := rfl
  have h2 : (2 * n) * (2 * n + 1) =
      (2 * n) * (2 * n) + 2 * n := by
    rw [Nat.mul_succ, Nat.mul_one]
  have h3 := two_mul_sq n
  have h4 := pronic_eq_sq_add n
  omega

/-- Every pronic value is even. -/
theorem pronic_even (n : Nat) :
    ∃ k, pronic n = 2 * k := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    refine ⟨k + (n + 1), ?_⟩
    have h := pronic_succ n
    omega

/-- Boundary: no value is odd, so every odd number is skipped. -/
theorem pronic_ne_odd (n k : Nat) :
    pronic n ≠ 2 * k + 1 := by
  obtain ⟨j, hj⟩ := pronic_even n
  omega

/-- The index never exceeds its pronic number. -/
theorem le_pronic (n : Nat) : n <= pronic n := by
  have h := pronic_eq_sq_add n; omega

/-- Every step is strict: the gap `2*(n+1)` is always positive. -/
theorem pronic_strict_step (n : Nat) :
    pronic n < pronic (n + 1) := by
  have h := pronic_succ n; omega

/-- Adding to the index never decreases the value. -/
theorem pronic_mono_add (m k : Nat) :
    pronic m <= pronic (m + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := pronic_strict_step (m + k); omega

/-- Monotonicity in the index. -/
theorem pronic_mono {m n : Nat} (h : m <= n) :
    pronic m <= pronic n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact pronic_mono_add m k

/-- Strict monotonicity: a larger index always gives a strictly
    larger pronic number. -/
theorem pronic_strict_mono {m n : Nat} (h : m < n) :
    pronic m < pronic n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  have hstep := pronic_strict_step (m + k)
  have hmono := pronic_mono_add m k
  have heq : pronic n = pronic (m + k + 1) := by
    have hn : n = m + k + 1 := by omega
    rw [hn]
  omega

/-- Injectivity: no value is ever hit twice. -/
theorem pronic_injective : Function.Injective pronic := by
  intro a b h
  have h1 : ¬ a < b := by
    intro hlt
    have := pronic_strict_mono hlt; omega
  have h2 : ¬ b < a := by
    intro hlt
    have := pronic_strict_mono hlt; omega
  omega

/-- The skipped-run boundary in full generality: any value lying
    strictly between consecutive terms is hit by no index at all. -/
theorem pronic_skips_between (n k : Nat)
    (hlo : pronic n < k) (hhi : k < pronic (n + 1)) :
    ∀ m, pronic m ≠ k := by
  intro m
  have h : m <= n ∨ n + 1 <= m := by omega
  rcases h with h | h
  · have hle := pronic_mono h; omega
  · have hge := pronic_mono h; omega

/-- Boundary: 1 is never hit, and neither are 3, 4 or 5 -- they
    fall in the gaps `0 -> 2` and `2 -> 6`. -/
theorem pronic_ne_one_three_four_five (n : Nat) :
    pronic n ≠ 1 ∧ pronic n ≠ 3 ∧
    pronic n ≠ 4 ∧ pronic n ≠ 5 := by
  have h : n <= 1 ∨ 2 <= n := by omega
  rcases h with h | h
  · have hle := pronic_mono h
    have hv : pronic 1 = 2 := rfl
    have hodd1 := pronic_ne_odd n 0
    omega
  · have hge := pronic_mono h
    have hv : pronic 2 = 6 := rfl
    omega

/-- Boundary: 7 through 11 are never hit -- the skipped run from
    `pronic 2 = 6` to `pronic 3 = 12`. -/
theorem pronic_ne_seven_to_eleven (n : Nat) :
    pronic n ≠ 7 ∧ pronic n ≠ 8 ∧ pronic n ≠ 9 ∧
    pronic n ≠ 10 ∧ pronic n ≠ 11 := by
  have h : n <= 2 ∨ 3 <= n := by omega
  rcases h with h | h
  · have hle := pronic_mono h
    have hv : pronic 2 = 6 := rfl
    omega
  · have hge := pronic_mono h
    have hv : pronic 3 = 12 := rfl
    omega

/-- Zero is hit exactly at index 0. -/
theorem pronic_eq_zero_iff {n : Nat} :
    pronic n = 0 ↔ n = 0 := by
  cases n with
  | zero => decide
  | succ n =>
    show pronic (n + 1) = 0 ↔ n + 1 = 0
    have h := pronic_strict_step n
    have hv : pronic 0 = 0 := rfl
    have hmono := pronic_mono (Nat.zero_le n)
    omega

/-- Two is hit exactly at index 1. -/
theorem pronic_eq_two_iff {n : Nat} :
    pronic n = 2 ↔ n = 1 := by
  have h : n <= 0 ∨ n = 1 ∨ 2 <= n := by omega
  rcases h with h | h | h
  · have hle := pronic_mono h
    have hv : pronic 0 = 0 := rfl
    omega
  · subst h; decide
  · have hge := pronic_mono h
    have hv : pronic 2 = 6 := rfl
    omega

/-- Six is hit exactly at index 2. -/
theorem pronic_eq_six_iff {n : Nat} :
    pronic n = 6 ↔ n = 2 := by
  have h : n <= 1 ∨ n = 2 ∨ 3 <= n := by omega
  rcases h with h | h | h
  · have hle := pronic_mono h
    have hv : pronic 1 = 2 := rfl
    omega
  · subst h; decide
  · have hge := pronic_mono h
    have hv : pronic 3 = 12 := rfl
    omega

/-- Values grow without bound. -/
theorem pronic_unbounded (b : Nat) :
    ∃ n, b < pronic n := by
  refine ⟨b + 1, ?_⟩
  have h := le_pronic (b + 1)
  have h2 := pronic_strict_step b
  have h3 := le_pronic b
  omega

/-- Gaps grow without bound, so the skipped runs between
    consecutive terms lengthen forever. -/
theorem pronic_gaps_unbounded (b : Nat) :
    ∃ n, b < pronic (n + 1) - pronic n := by
  refine ⟨b, ?_⟩
  rw [pronic_gap]; omega

/-- Witnesses: small values, the square corridor at index 3
    (`9 < 12 < 16`), `4 * 12 + 1 = 49 = 7 * 7`, consecutive
    sum `12 + 20 = 2 * 16`, and the first skipped runs. -/
theorem pronic_witnesses :
    pronic 0 = 0 ∧ pronic 1 = 2 ∧ pronic 2 = 6 ∧
    pronic 3 = 12 ∧ pronic 4 = 20 ∧ pronic 5 = 30 ∧
    3 * 3 < pronic 3 ∧ pronic 3 < 4 * 4 ∧
    4 * pronic 3 + 1 = 7 * 7 ∧
    pronic 3 + pronic 4 = 2 * (4 * 4) ∧
    pronic 1 < 3 ∧ 5 < pronic 2 ∧
    pronic 2 < 7 ∧ 11 < pronic 3 ∧
    pronic 3 < 13 ∧ 19 < pronic 4 := by
  decide

end Theorem61
