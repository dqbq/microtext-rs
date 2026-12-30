/- theorem-57: Nat pentagonal-number boundary.  Pentagonal numbers
  from scratch by P 0 = 0, P (n+1) = P n + (3n+1), giving
  0, 1, 5, 12, 22, 35, 51, 70, 92, ...  Distinct from theorem-56
  Padovan and theorem-55 Tribonacci / theorem-54 Lucas (recurrences
  summing earlier terms) and from theorem-41 Triangular /
  theorem-42 Square / theorem-49 Pronic / theorem-50 Cube (other
  figurate shapes): here the step itself grows by exactly 3 each
  time, so the gaps are 1, 4, 7, 10, 13, ...  Pinned: exact gap
  3n+1, gap congruent 1 mod 3, P n congruent n mod 3, parity period
  4, strict monotonicity and injectivity, closed form
  2 * P n + n = 3 * (n * n) with quadratic corridor, every value
  strictly between consecutive terms skipped by all indices, 2, 3, 4
  and 6..11 never hit, 0, 1, 5 hit exactly once each, unbounded
  values and gaps.  Boundary: a constant second difference still
  skips almost everything -- the skipped runs lengthen without
  bound while the residue classes stay rigid.  Classical prior art.
  Condition 8: no novelty claim.  Core Lean only, no sorry. -/

namespace Theorem57

/-- Pentagonal numbers from scratch: start at 0, each step adds
    the next gap 1, 4, 7, 10, ... i.e. `3n+1` at step `n`. -/
def pent : Nat -> Nat
  | 0 => 0
  | n + 1 => pent n + (3 * n + 1)

theorem pent_zero : pent 0 = 0 := rfl
theorem pent_one : pent 1 = 1 := rfl
theorem pent_two : pent 2 = 5 := rfl
theorem pent_three : pent 3 = 12 := rfl

theorem pent_succ (n : Nat) :
    pent (n + 1) = pent n + (3 * n + 1) := rfl

/-- Exact step gap: the defining increment, nothing hidden. -/
theorem pent_gap (n : Nat) :
    pent (n + 1) - pent n = 3 * n + 1 := by
  rw [pent_succ]; omega

/-- Every gap is 1 mod 3: gaps never hit a multiple of 3. -/
theorem pent_gap_mod_three (n : Nat) :
    (pent (n + 1) - pent n) % 3 = 1 := by
  rw [pent_gap]; omega

/-- The gaps themselves grow by exactly 3 per step: constant
    second difference, the pentagonal signature. -/
theorem pent_gap_grows_by_three (n : Nat) :
    pent (n + 2) - pent (n + 1) = (pent (n + 1) - pent n) + 3 := by
  have h1 := pent_gap (n + 1)
  have h0 := pent_gap n
  have heq : pent (n + 2) = pent (n + 1 + 1) := rfl
  omega

/-- Residue rigidity: `pent n` is congruent to `n` mod 3, since
    every gap adds exactly 1 mod 3. -/
theorem pent_mod_three (n : Nat) :
    pent n % 3 = n % 3 := by
  induction n with
  | zero => decide
  | succ n ih =>
    show pent (n + 1) % 3 = (n + 1) % 3
    rw [pent_succ]; omega

/-- Parity has period 4: four consecutive gaps sum to an even
    number, so `pent (n+4)` and `pent n` share parity. -/
theorem pent_parity_period_four (n : Nat) :
    pent (n + 4) % 2 = pent n % 2 := by
  have e1 : pent (n + 4) = pent (n + 3) + (3 * (n + 3) + 1) :=
    pent_succ (n + 3)
  have e2 : pent (n + 3) = pent (n + 2) + (3 * (n + 2) + 1) :=
    pent_succ (n + 2)
  have e3 : pent (n + 2) = pent (n + 1) + (3 * (n + 1) + 1) :=
    pent_succ (n + 1)
  have e4 : pent (n + 1) = pent n + (3 * n + 1) := pent_succ n
  omega

/-- Every step is strict: the gap `3n+1` is always positive, so
    unlike Tribonacci there are no flat starts. -/
theorem pent_strict_step (n : Nat) :
    pent n < pent (n + 1) := by
  rw [pent_succ]; omega

/-- Adding to the index never decreases the value. -/
theorem pent_mono_add (m k : Nat) :
    pent m <= pent (m + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := pent_strict_step (m + k); omega

/-- Monotonicity in the index. -/
theorem pent_mono {m n : Nat} (h : m <= n) :
    pent m <= pent n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact pent_mono_add m k

/-- Strict monotonicity: a larger index always gives a strictly
    larger pentagonal number. -/
theorem pent_strict_mono {m n : Nat} (h : m < n) :
    pent m < pent n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  -- n = m + k + 1 with the last step strict
  have hstep := pent_strict_step (m + k)
  have hmono := pent_mono_add m k
  have heq : pent n = pent (m + k + 1) := by
    have hn : n = m + k + 1 := by omega
    rw [hn]
  omega

/-- Injectivity: no value is ever hit twice. -/
theorem pent_injective : Function.Injective pent := by
  intro a b h
  have h1 : ¬ a < b := by
    intro hlt
    have := pent_strict_mono hlt; omega
  have h2 : ¬ b < a := by
    intro hlt
    have := pent_strict_mono hlt; omega
  omega

/-- Closed form, division-free: `2 * pent n + n = 3 * (n * n)`,
    i.e. `pent n = n * (3n - 1) / 2` without leaving Nat. -/
theorem pent_closed_form (n : Nat) :
    2 * pent n + n = 3 * (n * n) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 2 * pent (n + 1) + (n + 1) = 3 * ((n + 1) * (n + 1))
    rw [pent_succ]
    have hexp : (n + 1) * (n + 1) = n * n + 2 * n + 1 := by
      calc (n + 1) * (n + 1) = n * (n + 1) + (n + 1) := by
            rw [Nat.add_mul, Nat.one_mul]
        _ = (n * n + n) + (n + 1) := by
            rw [Nat.mul_add, Nat.mul_one]
        _ = n * n + 2 * n + 1 := by omega
    omega

/-- Quadratic corridor, lower wall. -/
theorem pent_sq_le (n : Nat) :
    n * n <= pent n + n := by
  have h := pent_closed_form n; omega

/-- Quadratic corridor, upper wall. -/
theorem pent_le_two_sq (n : Nat) :
    pent n <= 2 * (n * n) := by
  have h := pent_closed_form n; omega

/-- Linear lower bound: the index never exceeds the value. -/
theorem pent_ge_self (n : Nat) :
    n <= pent n := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 1 <= pent (n + 1)
    rw [pent_succ]; omega

/-- Positivity from index 1 on. -/
theorem pent_succ_pos (n : Nat) :
    1 <= pent (n + 1) := by
  have h := pent_ge_self (n + 1); omega

/-- The skipped-run boundary in full generality: any value lying
    strictly between consecutive terms is hit by no index at all,
    early indices landing at or below the left term and late
    indices at or above the right term. -/
theorem pent_skips_between (n k : Nat)
    (hlo : pent n < k) (hhi : k < pent (n + 1)) :
    ∀ m, pent m ≠ k := by
  intro m
  have h : m <= n ∨ n + 1 <= m := by omega
  rcases h with h | h
  · have hle := pent_mono h; omega
  · have hge := pent_mono h; omega

/-- Boundary: 2, 3 and 4 are never hit -- they fall in the gap
    from `pent 1 = 1` to `pent 2 = 5`. -/
theorem pent_ne_two_three_four (n : Nat) :
    pent n ≠ 2 ∧ pent n ≠ 3 ∧ pent n ≠ 4 := by
  have h : n <= 1 ∨ 2 <= n := by omega
  rcases h with h | h
  · have hle := pent_mono h
    have hv : pent 1 = 1 := rfl
    omega
  · have hge := pent_mono h
    have hv : pent 2 = 5 := rfl
    omega

/-- Boundary: 6 through 11 are never hit -- the skipped run from
    `pent 2 = 5` to `pent 3 = 12` is already six values long. -/
theorem pent_ne_six_to_eleven (n : Nat) :
    pent n ≠ 6 ∧ pent n ≠ 7 ∧ pent n ≠ 8 ∧
    pent n ≠ 9 ∧ pent n ≠ 10 ∧ pent n ≠ 11 := by
  have h : n <= 2 ∨ 3 <= n := by omega
  rcases h with h | h
  · have hle := pent_mono h
    have hv : pent 2 = 5 := rfl
    omega
  · have hge := pent_mono h
    have hv : pent 3 = 12 := rfl
    omega

/-- Zero is hit exactly at index 0. -/
theorem pent_eq_zero_iff {n : Nat} :
    pent n = 0 ↔ n = 0 := by
  cases n with
  | zero => decide
  | succ n =>
    show pent (n + 1) = 0 ↔ n + 1 = 0
    have hpos := pent_succ_pos n; omega

/-- One is hit exactly at index 1. -/
theorem pent_eq_one_iff {n : Nat} :
    pent n = 1 ↔ n = 1 := by
  have h : n <= 0 ∨ n = 1 ∨ 2 <= n := by omega
  rcases h with h | h | h
  · have hle := pent_mono h
    have hv : pent 0 = 0 := rfl
    omega
  · subst h; decide
  · have hge := pent_mono h
    have hv : pent 2 = 5 := rfl
    omega

/-- Five is hit exactly at index 2. -/
theorem pent_eq_five_iff {n : Nat} :
    pent n = 5 ↔ n = 2 := by
  have h : n <= 1 ∨ n = 2 ∨ 3 <= n := by omega
  rcases h with h | h | h
  · have hle := pent_mono h
    have hv : pent 1 = 1 := rfl
    omega
  · subst h; decide
  · have hge := pent_mono h
    have hv : pent 3 = 12 := rfl
    omega

/-- Values grow without bound. -/
theorem pent_unbounded (b : Nat) :
    ∃ n, b < pent n := by
  refine ⟨b + 1, ?_⟩
  have h := pent_ge_self (b + 1); omega

/-- Gaps grow without bound, so the skipped runs between
    consecutive terms lengthen forever. -/
theorem pent_gaps_unbounded (b : Nat) :
    ∃ n, b < pent (n + 1) - pent n := by
  refine ⟨b, ?_⟩
  rw [pent_gap]; omega

/-- Witnesses: small values, gaps 1, 4, 7, 10, 13, 16, 19, 22 and
    the first skipped runs. -/
theorem pent_witnesses :
    pent 0 = 0 ∧ pent 1 = 1 ∧ pent 2 = 5 ∧
    pent 3 = 12 ∧ pent 4 = 22 ∧ pent 5 = 35 ∧
    pent 6 = 51 ∧ pent 7 = 70 ∧ pent 8 = 92 ∧
    pent 1 < 2 ∧ 4 < pent 2 ∧
    pent 2 < 6 ∧ 11 < pent 3 ∧
    pent 3 < 13 ∧ 21 < pent 4 ∧
    pent 4 < 23 ∧ 34 < pent 5 := by
  decide

end Theorem57
