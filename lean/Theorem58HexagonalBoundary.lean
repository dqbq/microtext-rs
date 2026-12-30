/- theorem-58: Nat hexagonal-number boundary.  Hexagonal numbers
  from scratch by H 0 = 0, H (n+1) = H n + (4n+1), giving
  0, 1, 6, 15, 28, 45, 66, 91, 120, ...  Distinct from theorem-57
  Pentagonal (gap 3n+1, second difference 3) and theorem-56 Padovan /
  theorem-55 Tribonacci (recurrences summing earlier terms) and from
  theorem-41 Triangular / theorem-42 Square / theorem-49 Pronic /
  theorem-50 Cube (other figurate shapes): here the step itself grows
  by exactly 4 each time, so the gaps are 1, 5, 9, 13, 17, ...
  Pinned: exact gap 4n+1, gap congruent 1 mod 4, H n congruent n
  mod 4, parity flips every step (period 2, since every gap is odd),
  strict monotonicity and injectivity, closed form H n + n =
  2 * (n * n) with quadratic corridor n * n <= H n <= 2 * (n * n),
  every value strictly between consecutive terms skipped by all
  indices, 2..5 and 7..14 never hit, 0, 1, 6 hit exactly once each,
  unbounded values and gaps.  Boundary: a constant second difference
  of 4 still skips almost everything -- the skipped runs lengthen
  without bound while the mod-4 residue and parity stay rigid.
  Classical prior art.  Condition 8: no novelty claim.  Core Lean
  only, no sorry. -/

namespace Theorem58

/-- Hexagonal numbers from scratch: start at 0, each step adds
    the next gap 1, 5, 9, 13, ... i.e. `4n+1` at step `n`. -/
def hex : Nat -> Nat
  | 0 => 0
  | n + 1 => hex n + (4 * n + 1)

theorem hex_zero : hex 0 = 0 := rfl
theorem hex_one : hex 1 = 1 := rfl
theorem hex_two : hex 2 = 6 := rfl
theorem hex_three : hex 3 = 15 := rfl

theorem hex_succ (n : Nat) :
    hex (n + 1) = hex n + (4 * n + 1) := rfl

/-- Exact step gap: the defining increment, nothing hidden. -/
theorem hex_gap (n : Nat) :
    hex (n + 1) - hex n = 4 * n + 1 := by
  rw [hex_succ]; omega

/-- Every gap is 1 mod 4: gaps never hit a multiple of 4, nor
    2 or 3 mod 4. -/
theorem hex_gap_mod_four (n : Nat) :
    (hex (n + 1) - hex n) % 4 = 1 := by
  rw [hex_gap]; omega

/-- The gaps themselves grow by exactly 4 per step: constant
    second difference, the hexagonal signature. -/
theorem hex_gap_grows_by_four (n : Nat) :
    hex (n + 2) - hex (n + 1) = (hex (n + 1) - hex n) + 4 := by
  have h1 := hex_gap (n + 1)
  have h0 := hex_gap n
  have heq : hex (n + 2) = hex (n + 1 + 1) := rfl
  omega

/-- Residue rigidity: `hex n` is congruent to `n` mod 4, since
    every gap adds exactly 1 mod 4. -/
theorem hex_mod_four (n : Nat) :
    hex n % 4 = n % 4 := by
  induction n with
  | zero => decide
  | succ n ih =>
    show hex (n + 1) % 4 = (n + 1) % 4
    rw [hex_succ]; omega

/-- Every gap `4n+1` is odd, so parity flips at every step --
    unlike pentagonal numbers, whose parity has period 4. -/
theorem hex_parity_flip (n : Nat) :
    hex (n + 1) % 2 = 1 - hex n % 2 := by
  rw [hex_succ]; omega

/-- Parity has period 2: two flips restore the original parity. -/
theorem hex_parity_period_two (n : Nat) :
    hex (n + 2) % 2 = hex n % 2 := by
  have h1 := hex_parity_flip (n + 1)
  have h0 := hex_parity_flip n
  have heq : hex (n + 2) = hex (n + 1 + 1) := rfl
  omega

/-- Every step is strict: the gap `4n+1` is always positive, so
    there are no flat starts. -/
theorem hex_strict_step (n : Nat) :
    hex n < hex (n + 1) := by
  rw [hex_succ]; omega

/-- Adding to the index never decreases the value. -/
theorem hex_mono_add (m k : Nat) :
    hex m <= hex (m + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := hex_strict_step (m + k); omega

/-- Monotonicity in the index. -/
theorem hex_mono {m n : Nat} (h : m <= n) :
    hex m <= hex n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact hex_mono_add m k

/-- Strict monotonicity: a larger index always gives a strictly
    larger hexagonal number. -/
theorem hex_strict_mono {m n : Nat} (h : m < n) :
    hex m < hex n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  -- n = m + k + 1 with the last step strict
  have hstep := hex_strict_step (m + k)
  have hmono := hex_mono_add m k
  have heq : hex n = hex (m + k + 1) := by
    have hn : n = m + k + 1 := by omega
    rw [hn]
  omega

/-- Injectivity: no value is ever hit twice. -/
theorem hex_injective : Function.Injective hex := by
  intro a b h
  have h1 : ¬ a < b := by
    intro hlt
    have := hex_strict_mono hlt; omega
  have h2 : ¬ b < a := by
    intro hlt
    have := hex_strict_mono hlt; omega
  omega

/-- Closed form, division-free: `hex n + n = 2 * (n * n)`,
    i.e. `hex n = n * (2n - 1)` without leaving Nat. -/
theorem hex_closed_form (n : Nat) :
    hex n + n = 2 * (n * n) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show hex (n + 1) + (n + 1) = 2 * ((n + 1) * (n + 1))
    rw [hex_succ]
    have hexp : (n + 1) * (n + 1) = n * n + 2 * n + 1 := by
      calc (n + 1) * (n + 1) = n * (n + 1) + (n + 1) := by
            rw [Nat.add_mul, Nat.one_mul]
        _ = (n * n + n) + (n + 1) := by
            rw [Nat.mul_add, Nat.mul_one]
        _ = n * n + 2 * n + 1 := by omega
    omega

/-- Auxiliary: the index never exceeds its own square. -/
theorem self_le_sq (n : Nat) :
    n <= n * n := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 1 <= (n + 1) * (n + 1)
    have hexp : (n + 1) * (n + 1) = n * n + 2 * n + 1 := by
      calc (n + 1) * (n + 1) = n * (n + 1) + (n + 1) := by
            rw [Nat.add_mul, Nat.one_mul]
        _ = (n * n + n) + (n + 1) := by
            rw [Nat.mul_add, Nat.mul_one]
        _ = n * n + 2 * n + 1 := by omega
    omega

/-- Quadratic corridor, lower wall: the square itself is below
    the hexagonal number, since `hex n = 2 * (n * n) - n` and
    `n <= n * n`. -/
theorem sq_le_hex (n : Nat) :
    n * n <= hex n := by
  have h := hex_closed_form n
  have hle := self_le_sq n; omega

/-- Quadratic corridor, upper wall. -/
theorem hex_le_two_sq (n : Nat) :
    hex n <= 2 * (n * n) := by
  have h := hex_closed_form n; omega

/-- Linear lower bound: the index never exceeds the value. -/
theorem hex_ge_self (n : Nat) :
    n <= hex n := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 1 <= hex (n + 1)
    rw [hex_succ]; omega

/-- Positivity from index 1 on. -/
theorem hex_succ_pos (n : Nat) :
    1 <= hex (n + 1) := by
  have h := hex_ge_self (n + 1); omega

/-- The skipped-run boundary in full generality: any value lying
    strictly between consecutive terms is hit by no index at all,
    early indices landing at or below the left term and late
    indices at or above the right term. -/
theorem hex_skips_between (n k : Nat)
    (hlo : hex n < k) (hhi : k < hex (n + 1)) :
    ∀ m, hex m ≠ k := by
  intro m
  have h : m <= n ∨ n + 1 <= m := by omega
  rcases h with h | h
  · have hle := hex_mono h; omega
  · have hge := hex_mono h; omega

/-- Boundary: 2, 3, 4 and 5 are never hit -- they fall in the gap
    from `hex 1 = 1` to `hex 2 = 6`. -/
theorem hex_ne_two_to_five (n : Nat) :
    hex n ≠ 2 ∧ hex n ≠ 3 ∧ hex n ≠ 4 ∧ hex n ≠ 5 := by
  have h : n <= 1 ∨ 2 <= n := by omega
  rcases h with h | h
  · have hle := hex_mono h
    have hv : hex 1 = 1 := rfl
    omega
  · have hge := hex_mono h
    have hv : hex 2 = 6 := rfl
    omega

/-- Boundary: 7 through 14 are never hit -- the skipped run from
    `hex 2 = 6` to `hex 3 = 15` is already eight values long. -/
theorem hex_ne_seven_to_fourteen (n : Nat) :
    hex n ≠ 7 ∧ hex n ≠ 8 ∧ hex n ≠ 9 ∧ hex n ≠ 10 ∧
    hex n ≠ 11 ∧ hex n ≠ 12 ∧ hex n ≠ 13 ∧ hex n ≠ 14 := by
  have h : n <= 2 ∨ 3 <= n := by omega
  rcases h with h | h
  · have hle := hex_mono h
    have hv : hex 2 = 6 := rfl
    omega
  · have hge := hex_mono h
    have hv : hex 3 = 15 := rfl
    omega

/-- Zero is hit exactly at index 0. -/
theorem hex_eq_zero_iff {n : Nat} :
    hex n = 0 ↔ n = 0 := by
  cases n with
  | zero => decide
  | succ n =>
    show hex (n + 1) = 0 ↔ n + 1 = 0
    have hpos := hex_succ_pos n; omega

/-- One is hit exactly at index 1. -/
theorem hex_eq_one_iff {n : Nat} :
    hex n = 1 ↔ n = 1 := by
  have h : n <= 0 ∨ n = 1 ∨ 2 <= n := by omega
  rcases h with h | h | h
  · have hle := hex_mono h
    have hv : hex 0 = 0 := rfl
    omega
  · subst h; decide
  · have hge := hex_mono h
    have hv : hex 2 = 6 := rfl
    omega

/-- Six is hit exactly at index 2. -/
theorem hex_eq_six_iff {n : Nat} :
    hex n = 6 ↔ n = 2 := by
  have h : n <= 1 ∨ n = 2 ∨ 3 <= n := by omega
  rcases h with h | h | h
  · have hle := hex_mono h
    have hv : hex 1 = 1 := rfl
    omega
  · subst h; decide
  · have hge := hex_mono h
    have hv : hex 3 = 15 := rfl
    omega

/-- Values grow without bound. -/
theorem hex_unbounded (b : Nat) :
    ∃ n, b < hex n := by
  refine ⟨b + 1, ?_⟩
  have h := hex_ge_self (b + 1); omega

/-- Gaps grow without bound, so the skipped runs between
    consecutive terms lengthen forever. -/
theorem hex_gaps_unbounded (b : Nat) :
    ∃ n, b < hex (n + 1) - hex n := by
  refine ⟨b, ?_⟩
  rw [hex_gap]; omega

/-- Witnesses: small values, gaps 1, 5, 9, 13, 17, 21, 25, 29 and
    the first skipped runs. -/
theorem hex_witnesses :
    hex 0 = 0 ∧ hex 1 = 1 ∧ hex 2 = 6 ∧
    hex 3 = 15 ∧ hex 4 = 28 ∧ hex 5 = 45 ∧
    hex 6 = 66 ∧ hex 7 = 91 ∧ hex 8 = 120 ∧
    hex 1 < 2 ∧ 5 < hex 2 ∧
    hex 2 < 7 ∧ 14 < hex 3 ∧
    hex 3 < 16 ∧ 27 < hex 4 ∧
    hex 4 < 29 ∧ 44 < hex 5 := by
  decide

end Theorem58
