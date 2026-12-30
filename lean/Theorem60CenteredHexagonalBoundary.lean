/- theorem-60: Nat centered hexagonal-number boundary.  Centered
  hexagonal numbers from scratch by C 0 = 1, C (n+1) = C n + 6*(n+1),
  giving 1, 7, 19, 37, 61, 91, 127, ...  Distinct from theorem-58/59
  Hexagonal (start 0, gap 4n+1, parity flips) and theorem-49 Pronic:
  here a central point is surrounded by shells of 6, 12, 18, ... so
  every gap is a multiple of 6, every value is odd and congruent to
  1 mod 6 (hence 1 mod 2 and 1 mod 3), and parity never flips.
  Pinned: exact gap 6*(n+1), gap 0 mod 6 and even, gap grows by 6,
  C n mod 6 = 1, strict monotonicity and injectivity, closed form
  C n = 3*n*(n+1)+1 with quadratic corridor, every value strictly
  between consecutive terms skipped, 2..6 and 8..18 never hit,
  1, 7, 19 hit exactly once each, unbounded values and gaps.
  Boundary: shells grow linearly yet skip almost everything, while
  the residue 1 mod 6 stays rigid.  Classical prior art.
  Condition 8: no novelty claim.  Core Lean only, no sorry. -/

namespace Theorem60

/-- Centered hexagonal numbers from scratch: central point 1, each
    shell adds 6, 12, 18, ... i.e. `6*(n+1)` at step `n`. -/
def ch : Nat -> Nat
  | 0 => 1
  | n + 1 => ch n + 6 * (n + 1)

theorem ch_zero : ch 0 = 1 := rfl
theorem ch_one : ch 1 = 7 := rfl
theorem ch_two : ch 2 = 19 := rfl
theorem ch_three : ch 3 = 37 := rfl

theorem ch_succ (n : Nat) :
    ch (n + 1) = ch n + 6 * (n + 1) := rfl

/-- Exact shell gap. -/
theorem ch_gap (n : Nat) :
    ch (n + 1) - ch n = 6 * (n + 1) := by
  rw [ch_succ]; omega

theorem ch_gap_mod_six (n : Nat) :
    (ch (n + 1) - ch n) % 6 = 0 := by
  rw [ch_gap]; omega

theorem ch_gap_even (n : Nat) :
    (ch (n + 1) - ch n) % 2 = 0 := by
  rw [ch_gap]; omega

/-- Gaps grow by exactly 6 per shell: constant second difference 6. -/
theorem ch_gap_grows_by_six (n : Nat) :
    ch (n + 2) - ch (n + 1) = (ch (n + 1) - ch n) + 6 := by
  have h1 := ch_gap (n + 1)
  have h0 := ch_gap n
  have heq : ch (n + 2) = ch (n + 1 + 1) := rfl
  omega

theorem ch_two_steps (n : Nat) :
    ch (n + 2) = ch n + (12 * n + 18) := by
  have e1 : ch (n + 2) = ch (n + 1) + 6 * (n + 1 + 1) :=
    ch_succ (n + 1)
  have e2 : ch (n + 1) = ch n + 6 * (n + 1) := ch_succ n
  omega

/-- Residue rigidity: every value is 1 mod 6. -/
theorem ch_mod_six (n : Nat) :
    ch n % 6 = 1 := by
  induction n with
  | zero => decide
  | succ n ih =>
    show ch (n + 1) % 6 = 1
    rw [ch_succ]; omega

theorem ch_mod_two (n : Nat) :
    ch n % 2 = 1 := by
  have h := ch_mod_six n; omega

theorem ch_mod_three (n : Nat) :
    ch n % 3 = 1 := by
  have h := ch_mod_six n; omega

/-- Parity never flips, unlike hexagonal numbers. -/
theorem ch_parity_stable (n : Nat) :
    ch (n + 1) % 2 = ch n % 2 := by
  rw [ch_succ]; omega

theorem ch_strict_step (n : Nat) :
    ch n < ch (n + 1) := by
  rw [ch_succ]; omega

theorem ch_mono_add (m k : Nat) :
    ch m <= ch (m + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := ch_strict_step (m + k); omega

theorem ch_mono {m n : Nat} (h : m <= n) :
    ch m <= ch n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact ch_mono_add m k

theorem ch_strict_mono {m n : Nat} (h : m < n) :
    ch m < ch n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  have hstep := ch_strict_step (m + k)
  have hmono := ch_mono_add m k
  have heq : ch n = ch (m + k + 1) := by
    have hn : n = m + k + 1 := by omega
    rw [hn]
  omega

theorem ch_injective : Function.Injective ch := by
  intro a b h
  have h1 : ¬ a < b := by
    intro hlt
    have := ch_strict_mono hlt; omega
  have h2 : ¬ b < a := by
    intro hlt
    have := ch_strict_mono hlt; omega
  omega

/-- Closed form: `ch n = 3 * (n * (n + 1)) + 1`. -/
theorem ch_closed_form (n : Nat) :
    ch n = 3 * (n * (n + 1)) + 1 := by
  induction n with
  | zero => decide
  | succ n ih =>
    show ch (n + 1) = 3 * ((n + 1) * (n + 1 + 1)) + 1
    rw [ch_succ]
    have hexp : (n + 1) * (n + 1 + 1) = n * (n + 1) + 2 * (n + 1) := by
      calc (n + 1) * (n + 1 + 1)
          = n * (n + 1 + 1) + (n + 1 + 1) := by
            rw [Nat.add_mul, Nat.one_mul]
        _ = (n * (n + 1) + n) + (n + 2) := by
            rw [Nat.mul_add, Nat.mul_one]
        _ = n * (n + 1) + 2 * (n + 1) := by omega
    omega

theorem ch_ge_one (n : Nat) :
    1 <= ch n := by
  have h := ch_mod_six n; omega

theorem ch_ge_self (n : Nat) :
    n <= ch n := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 1 <= ch (n + 1)
    rw [ch_succ]; omega

/-- Quadratic corridor: between `3*(n*n)+1` and `3*((n+1)*(n+1))`. -/
theorem ch_corridor (n : Nat) :
    3 * (n * n) + 1 <= ch n ∧ ch n <= 3 * ((n + 1) * (n + 1)) := by
  have h := ch_closed_form n
  have e1 : n * (n + 1) = n * n + n := by
    rw [Nat.mul_add, Nat.mul_one]
  have e2 : (n + 1) * (n + 1) = n * n + 2 * n + 1 := by
    calc (n + 1) * (n + 1) = n * (n + 1) + (n + 1) := by
          rw [Nat.add_mul, Nat.one_mul]
      _ = (n * n + n) + (n + 1) := by
          rw [Nat.mul_add, Nat.mul_one]
      _ = n * n + 2 * n + 1 := by omega
  omega

theorem ch_skips_between (n k : Nat)
    (hlo : ch n < k) (hhi : k < ch (n + 1)) :
    ∀ m, ch m ≠ k := by
  intro m
  have h : m <= n ∨ n + 1 <= m := by omega
  rcases h with h | h
  · have hle := ch_mono h; omega
  · have hge := ch_mono h; omega

theorem ch_ne_two_to_six (n : Nat) :
    ch n ≠ 2 ∧ ch n ≠ 3 ∧ ch n ≠ 4 ∧ ch n ≠ 5 ∧ ch n ≠ 6 := by
  have h : n <= 0 ∨ 1 <= n := by omega
  rcases h with h | h
  · have hle := ch_mono h
    have hv : ch 0 = 1 := rfl
    omega
  · have hge := ch_mono h
    have hv : ch 1 = 7 := rfl
    omega

theorem ch_ne_eight_to_eighteen (n : Nat) :
    ch n ≠ 8 ∧ ch n ≠ 9 ∧ ch n ≠ 10 ∧ ch n ≠ 11 ∧ ch n ≠ 12 ∧
    ch n ≠ 13 ∧ ch n ≠ 14 ∧ ch n ≠ 15 ∧ ch n ≠ 16 ∧ ch n ≠ 17 ∧
    ch n ≠ 18 := by
  have h : n <= 1 ∨ 2 <= n := by omega
  rcases h with h | h
  · have hle := ch_mono h
    have hv : ch 1 = 7 := rfl
    omega
  · have hge := ch_mono h
    have hv : ch 2 = 19 := rfl
    omega

theorem ch_ne_zero (n : Nat) :
    ch n ≠ 0 := by
  have h := ch_ge_one n; omega

theorem ch_eq_one_iff {n : Nat} :
    ch n = 1 ↔ n = 0 := by
  have h : n = 0 ∨ 1 <= n := by omega
  rcases h with h | h
  · subst h; decide
  · have hge := ch_mono h
    have hv : ch 1 = 7 := rfl
    omega

theorem ch_eq_seven_iff {n : Nat} :
    ch n = 7 ↔ n = 1 := by
  have h : n <= 0 ∨ n = 1 ∨ 2 <= n := by omega
  rcases h with h | h | h
  · have hle := ch_mono h
    have hv : ch 0 = 1 := rfl
    omega
  · subst h; decide
  · have hge := ch_mono h
    have hv : ch 2 = 19 := rfl
    omega

theorem ch_eq_nineteen_iff {n : Nat} :
    ch n = 19 ↔ n = 2 := by
  have h : n <= 1 ∨ n = 2 ∨ 3 <= n := by omega
  rcases h with h | h | h
  · have hle := ch_mono h
    have hv : ch 1 = 7 := rfl
    omega
  · subst h; decide
  · have hge := ch_mono h
    have hv : ch 3 = 37 := rfl
    omega

theorem ch_unbounded (b : Nat) :
    ∃ n, b < ch n := by
  refine ⟨b + 1, ?_⟩
  have h := ch_ge_self (b + 1); omega

theorem ch_gaps_unbounded (b : Nat) :
    ∃ n, b < ch (n + 1) - ch n := by
  refine ⟨b, ?_⟩
  rw [ch_gap]; omega

theorem ch_witnesses :
    ch 0 = 1 ∧ ch 1 = 7 ∧ ch 2 = 19 ∧
    ch 3 = 37 ∧ ch 4 = 61 ∧ ch 5 = 91 ∧
    ch 6 = 127 ∧
    ch 0 < 2 ∧ 6 < ch 1 ∧
    ch 1 < 8 ∧ 18 < ch 2 ∧
    ch 2 < 20 ∧ 36 < ch 3 := by
  decide

end Theorem60
