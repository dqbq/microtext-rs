/- theorem-62: Nat octagonal-number boundary.  Octagonal numbers
  from scratch by O 0 = 0, O (n+1) = O n + (6*n + 1), giving
  0, 1, 8, 21, 40, 65, 96, ...  Distinct from theorem-60 centered
  hexagonal (start 1, shell gap 6*(n+1), value 1 mod 6 rigid) and
  theorem-61 pronic (product n*(n+1), even values, square corridor),
  and from theorem-57 pentagonal / theorem-58-59 hexagonal: here
  the gap is 6*n+1, so every gap is odd and 1 mod 6, the value
  itself satisfies O n % 6 = n % 6 (hence parity O n % 2 = n % 2,
  flipping every step), and the closed form is pinned without
  subtraction as O n + 2*n = 3*(n*n).
  Pinned: exact gap 6*n+1, gap 1 mod 6 and odd, gap grows by 6,
  O n % 6 = n % 6, strict monotonicity and injectivity, closed
  form with quadratic corridor, every value strictly between
  consecutive terms skipped, 2..7 and 9..20 never hit,
  0, 1, 8 hit exactly once each, unbounded values and gaps.
  Boundary: gaps grow linearly yet skip almost everything, while
  the residue of the value tracks the index residue exactly.
  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry. -/

namespace Theorem62

/-- Octagonal numbers from scratch: start at 0, each step adds
    `6*n + 1` at step `n`, i.e. gaps 1, 7, 13, 19, ... -/
def oct : Nat -> Nat
  | 0 => 0
  | n + 1 => oct n + (6 * n + 1)

theorem oct_zero : oct 0 = 0 := rfl
theorem oct_one : oct 1 = 1 := rfl
theorem oct_two : oct 2 = 8 := rfl
theorem oct_three : oct 3 = 21 := rfl

theorem oct_succ (n : Nat) :
    oct (n + 1) = oct n + (6 * n + 1) := rfl

/-- Exact gap. -/
theorem oct_gap (n : Nat) :
    oct (n + 1) - oct n = 6 * n + 1 := by
  rw [oct_succ]; omega

theorem oct_gap_mod_six (n : Nat) :
    (oct (n + 1) - oct n) % 6 = 1 := by
  rw [oct_gap]; omega

theorem oct_gap_odd (n : Nat) :
    (oct (n + 1) - oct n) % 2 = 1 := by
  rw [oct_gap]; omega

/-- Gaps grow by exactly 6 per step: constant second difference 6. -/
theorem oct_gap_grows_by_six (n : Nat) :
    oct (n + 2) - oct (n + 1) = (oct (n + 1) - oct n) + 6 := by
  have h1 := oct_gap (n + 1)
  have h0 := oct_gap n
  have heq : oct (n + 2) = oct (n + 1 + 1) := rfl
  omega

theorem oct_two_steps (n : Nat) :
    oct (n + 2) = oct n + (12 * n + 8) := by
  have e1 : oct (n + 2) = oct (n + 1) + (6 * (n + 1) + 1) :=
    oct_succ (n + 1)
  have e2 : oct (n + 1) = oct n + (6 * n + 1) := oct_succ n
  omega

/-- Residue tracking: the value residue mod 6 is exactly the
    index residue mod 6, unlike the rigid 1 mod 6 of theorem-60. -/
theorem oct_mod_six (n : Nat) :
    oct n % 6 = n % 6 := by
  induction n with
  | zero => decide
  | succ n ih =>
    show oct (n + 1) % 6 = (n + 1) % 6
    rw [oct_succ]; omega

theorem oct_mod_two (n : Nat) :
    oct n % 2 = n % 2 := by
  have h := oct_mod_six n; omega

/-- Parity flips every step, since every gap is odd. -/
theorem oct_parity_flips (n : Nat) :
    oct (n + 1) % 2 ≠ oct n % 2 := by
  rw [oct_succ]; omega

theorem oct_strict_step (n : Nat) :
    oct n < oct (n + 1) := by
  rw [oct_succ]; omega

theorem oct_mono_add (m k : Nat) :
    oct m <= oct (m + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := oct_strict_step (m + k); omega

theorem oct_mono {m n : Nat} (h : m <= n) :
    oct m <= oct n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact oct_mono_add m k

theorem oct_strict_mono {m n : Nat} (h : m < n) :
    oct m < oct n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  have hstep := oct_strict_step (m + k)
  have hmono := oct_mono_add m k
  have heq : oct n = oct (m + k + 1) := by
    have hn : n = m + k + 1 := by omega
    rw [hn]
  omega

theorem oct_injective : Function.Injective oct := by
  intro a b h
  have h1 : ¬ a < b := by
    intro hlt
    have := oct_strict_mono hlt; omega
  have h2 : ¬ b < a := by
    intro hlt
    have := oct_strict_mono hlt; omega
  omega

/-- Closed form without subtraction: `oct n + 2*n = 3*(n*n)`,
    i.e. the classical `3*n*n - 2*n` pinned in Nat-safe form. -/
theorem oct_closed_form (n : Nat) :
    oct n + 2 * n = 3 * (n * n) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show oct (n + 1) + 2 * (n + 1) = 3 * ((n + 1) * (n + 1))
    rw [oct_succ]
    have hexp : (n + 1) * (n + 1) = n * n + 2 * n + 1 := by
      calc (n + 1) * (n + 1) = n * (n + 1) + (n + 1) := by
            rw [Nat.add_mul, Nat.one_mul]
        _ = (n * n + n) + (n + 1) := by
            rw [Nat.mul_add, Nat.mul_one]
        _ = n * n + 2 * n + 1 := by omega
    omega

theorem oct_ge_self (n : Nat) :
    n <= oct n := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 1 <= oct (n + 1)
    rw [oct_succ]; omega

/-- Quadratic corridor from the closed form: the value is at
    most `3*(n*n)`, and `n*n` is at most the value plus `n`. -/
theorem oct_corridor (n : Nat) :
    oct n <= 3 * (n * n) ∧ n * n <= oct n + n := by
  have h := oct_closed_form n
  omega

theorem oct_skips_between (n k : Nat)
    (hlo : oct n < k) (hhi : k < oct (n + 1)) :
    ∀ m, oct m ≠ k := by
  intro m
  have h : m <= n ∨ n + 1 <= m := by omega
  rcases h with h | h
  · have hle := oct_mono h; omega
  · have hge := oct_mono h; omega

theorem oct_ne_two_to_seven (n : Nat) :
    oct n ≠ 2 ∧ oct n ≠ 3 ∧ oct n ≠ 4 ∧ oct n ≠ 5 ∧
    oct n ≠ 6 ∧ oct n ≠ 7 := by
  have h : n <= 1 ∨ 2 <= n := by omega
  rcases h with h | h
  · have hle := oct_mono h
    have hv : oct 1 = 1 := rfl
    omega
  · have hge := oct_mono h
    have hv : oct 2 = 8 := rfl
    omega

theorem oct_ne_nine_to_twenty (n : Nat) :
    oct n ≠ 9 ∧ oct n ≠ 10 ∧ oct n ≠ 11 ∧ oct n ≠ 12 ∧
    oct n ≠ 13 ∧ oct n ≠ 14 ∧ oct n ≠ 15 ∧ oct n ≠ 16 ∧
    oct n ≠ 17 ∧ oct n ≠ 18 ∧ oct n ≠ 19 ∧ oct n ≠ 20 := by
  have h : n <= 2 ∨ 3 <= n := by omega
  rcases h with h | h
  · have hle := oct_mono h
    have hv : oct 2 = 8 := rfl
    omega
  · have hge := oct_mono h
    have hv : oct 3 = 21 := rfl
    omega

theorem oct_eq_zero_iff {n : Nat} :
    oct n = 0 ↔ n = 0 := by
  have h : n = 0 ∨ 1 <= n := by omega
  rcases h with h | h
  · subst h; decide
  · have hge := oct_mono h
    have hv : oct 1 = 1 := rfl
    omega

theorem oct_eq_one_iff {n : Nat} :
    oct n = 1 ↔ n = 1 := by
  have h : n <= 0 ∨ n = 1 ∨ 2 <= n := by omega
  rcases h with h | h | h
  · have hle := oct_mono h
    have hv : oct 0 = 0 := rfl
    omega
  · subst h; decide
  · have hge := oct_mono h
    have hv : oct 2 = 8 := rfl
    omega

theorem oct_eq_eight_iff {n : Nat} :
    oct n = 8 ↔ n = 2 := by
  have h : n <= 1 ∨ n = 2 ∨ 3 <= n := by omega
  rcases h with h | h | h
  · have hle := oct_mono h
    have hv : oct 1 = 1 := rfl
    omega
  · subst h; decide
  · have hge := oct_mono h
    have hv : oct 3 = 21 := rfl
    omega

theorem oct_unbounded (b : Nat) :
    ∃ n, b < oct n := by
  refine ⟨b + 1, ?_⟩
  have h := oct_ge_self (b + 1); omega

theorem oct_gaps_unbounded (b : Nat) :
    ∃ n, b < oct (n + 1) - oct n := by
  refine ⟨b, ?_⟩
  rw [oct_gap]; omega

theorem oct_witnesses :
    oct 0 = 0 ∧ oct 1 = 1 ∧ oct 2 = 8 ∧
    oct 3 = 21 ∧ oct 4 = 40 ∧ oct 5 = 65 ∧
    oct 6 = 96 ∧
    oct 1 < 2 ∧ 7 < oct 2 ∧
    oct 2 < 9 ∧ 20 < oct 3 ∧
    oct 3 < 22 ∧ 39 < oct 4 := by
  decide

end Theorem62
