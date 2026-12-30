/- theorem-67: Nat Stern boundary.  Stern's diatomic series
  from scratch by the halving recurrence
  `stern 0 = 0`, `stern 1 = 1`, `stern (2n) = stern n`,
  `stern (2n+1) = stern n + stern (n+1)`,
  giving 0, 1, 1, 2, 1, 3, 2, 3, 1, 4, 3, 5, 2, 5, 3, 4, ...
  The sequence is built by a fuel recursion (`sternF`,
  fuel = index + 1) and the fuel is proved irrelevant once
  it exceeds the index (`sternF_stable`,
  `sternF_eq_stern_of_lt`), which yields the exact even and
  odd recurrences with no well-founded recursion.  This is a
  halving sequence, distinct from theorem-66 Bell, from
  theorem-65 Motzkin (carried term plus convolution), from
  theorem-63 Catalan (pure convolution), and from the
  figurate families before it: here the index is halved, so
  values repeat and fall as often as they rise.
  Pinned: zero hit exactly at index 0, positivity from
  index 1 on, `stern n <= n`, the even duplication
  `stern (2n) = stern n` and its scaling form
  `stern (2^k * n) = stern n`, every power of two maps to
  1, `stern (2^(n+1) - 1) = n + 1`, every positive value
  hit (no skipped values, unlike the convolution
  families), unbounded values, and failure of monotonicity
  in both directions (`stern 2 < stern 3` yet
  `stern 4 < stern 3`).  Boundary: halving forces endless
  repetition and descent, while the odd step's sum still
  reaches every positive integer exactly along
  `2^(n+1) - 1`.
  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry. -/

namespace Theorem67

/-- Stern's diatomic series by fuel recursion: `sternF fuel n`
    unfolds the halving recurrence `fuel` times.  Fuel beyond
    the index is proved irrelevant below, so
    `stern n = sternF (n+1) n` is the genuine Stern
    sequence. -/
def sternF : Nat -> Nat -> Nat
  | 0, _ => 0
  | _ + 1, 0 => 0
  | _ + 1, 1 => 1
  | fuel + 1, m + 2 =>
      if (m + 2) % 2 = 0 then sternF fuel ((m + 2) / 2)
      else sternF fuel ((m + 1) / 2) +
        sternF fuel ((m + 3) / 2)

/-- The Stern diatomic series:
    0, 1, 1, 2, 1, 3, 2, 3, 1, 4, 3, 5, 2, 5, 3, 4, ... -/
def stern (n : Nat) : Nat := sternF (n + 1) n

theorem stern_zero : stern 0 = 0 := rfl
theorem stern_one : stern 1 = 1 := by decide
theorem stern_two : stern 2 = 1 := by decide
theorem stern_three : stern 3 = 2 := by decide
theorem stern_four : stern 4 = 1 := by decide
theorem stern_five : stern 5 = 3 := by decide
theorem stern_six : stern 6 = 2 := by decide
theorem stern_seven : stern 7 = 3 := by decide
theorem stern_eight : stern 8 = 1 := by decide
theorem stern_fifteen : stern 15 = 4 := by decide

/-- One unfolding step of the fuel recursion at indices
    `m + 2`, exact. -/
theorem sternF_succ_succ (fuel m : Nat) :
    sternF (fuel + 1) (m + 2) =
      if (m + 2) % 2 = 0 then sternF fuel ((m + 2) / 2)
      else sternF fuel ((m + 1) / 2) +
        sternF fuel ((m + 3) / 2) := rfl

/-- Fuel stability: once fuel exceeds the index, one more
    unit of fuel changes nothing.  Every recursive index is
    strictly below `m + 2`, which is the termination content
    of the halving recurrence. -/
theorem sternF_stable :
    ∀ fuel n, n < fuel -> sternF (fuel + 1) n = sternF fuel n := by
  intro fuel
  induction fuel with
  | zero => intro n h; omega
  | succ fuel ih =>
    intro n h
    cases n with
    | zero => rfl
    | succ n =>
      cases n with
      | zero => rfl
      | succ m =>
        rw [sternF_succ_succ, sternF_succ_succ]
        by_cases hc : (m + 2) % 2 = 0
        · rw [if_pos hc, if_pos hc]
          exact ih ((m + 2) / 2) (by omega)
        · rw [if_neg hc, if_neg hc, ih ((m + 1) / 2) (by omega),
            ih ((m + 3) / 2) (by omega)]

/-- Any fuel exceeding the index computes the same `stern`
    value. -/
theorem sternF_eq_stern_of_lt :
    ∀ fuel n, n < fuel -> sternF fuel n = stern n := by
  intro fuel
  induction fuel with
  | zero => intro n h; omega
  | succ fuel ih =>
    intro n h
    have hcase : n = fuel ∨ n < fuel := by omega
    rcases hcase with hcase | hcase
    · subst hcase; rfl
    · rw [sternF_stable fuel n hcase]
      exact ih n hcase

/-- The even recurrence, exact: `stern (2n) = stern n`.
    Doubling the index changes nothing. -/
theorem stern_even (n : Nat) :
    stern (2 * n) = stern n := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ m =>
      show sternF (2 * (m + 2) + 1) (2 * (m + 2)) = stern (m + 2)
      rw [show 2 * (m + 2) + 1 = (2 * m + 4) + 1 from by omega,
        show 2 * (m + 2) = (2 * m + 2) + 2 from by omega,
        sternF_succ_succ, if_pos (by omega),
        show (2 * m + 2 + 2) / 2 = m + 2 from by omega]
      exact sternF_eq_stern_of_lt (2 * m + 4) (m + 2) (by omega)

/-- The odd recurrence, exact:
    `stern (2n+1) = stern n + stern (n+1)`. -/
theorem stern_odd (n : Nat) :
    stern (2 * n + 1) = stern n + stern (n + 1) := by
  cases n with
  | zero => decide
  | succ m =>
    show sternF (2 * (m + 1) + 1 + 1) (2 * (m + 1) + 1) =
      stern (m + 1) + stern (m + 1 + 1)
    rw [show 2 * (m + 1) + 1 + 1 = (2 * m + 3) + 1 from by omega,
      show 2 * (m + 1) + 1 = (2 * m + 1) + 2 from by omega,
      sternF_succ_succ, if_neg (by omega),
      show (2 * m + 1 + 1) / 2 = m + 1 from by omega,
      show (2 * m + 1 + 3) / 2 = m + 2 from by omega,
      sternF_eq_stern_of_lt (2 * m + 3) (m + 1) (by omega),
      sternF_eq_stern_of_lt (2 * m + 3) (m + 2) (by omega)]

/-- Positivity on the fuel recursion: every index from 1 on
    within fuel gives at least 1.  In the odd branch the
    first summand already contributes 1. -/
theorem sternF_pos :
    ∀ fuel n, 1 <= n -> n <= fuel -> 1 <= sternF fuel n := by
  intro fuel
  induction fuel with
  | zero => intro n _ h; omega
  | succ fuel ih =>
    intro n h1 hle
    cases n with
    | zero => omega
    | succ n =>
      cases n with
      | zero => exact Nat.le_refl 1
      | succ m =>
        rw [sternF_succ_succ]
        by_cases hc : (m + 2) % 2 = 0
        · rw [if_pos hc]
          exact ih ((m + 2) / 2) (by omega) (by omega)
        · rw [if_neg hc]
          have h := ih ((m + 1) / 2) (by omega) (by omega)
          omega

/-- Positivity: every Stern value from index 1 on is at
    least 1. -/
theorem stern_pos {n : Nat} (hn : 1 <= n) :
    1 <= stern n :=
  sternF_pos (n + 1) n hn (by omega)

theorem stern_ne_zero_of_pos {n : Nat} (hn : 1 <= n) :
    stern n ≠ 0 := by
  have h := stern_pos hn; omega

/-- Zero is hit exactly at index 0. -/
theorem stern_eq_zero_iff {n : Nat} :
    stern n = 0 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · exact absurd h (stern_ne_zero_of_pos (by omega))
  · intro h; subst h; rfl

/-- Index bound on the fuel recursion: the value never
    exceeds the index.  In the odd branch the two summand
    indices add to at most `m + 2`. -/
theorem sternF_le :
    ∀ fuel n, n <= fuel -> sternF fuel n <= n := by
  intro fuel
  induction fuel with
  | zero =>
    intro n h
    have hn : n = 0 := by omega
    subst hn; decide
  | succ fuel ih =>
    intro n hle
    cases n with
    | zero => exact Nat.le_refl 0
    | succ n =>
      cases n with
      | zero => exact Nat.le_refl 1
      | succ m =>
        rw [sternF_succ_succ]
        by_cases hc : (m + 2) % 2 = 0
        · rw [if_pos hc]
          have h := ih ((m + 2) / 2) (by omega)
          omega
        · rw [if_neg hc]
          have h1 := ih ((m + 1) / 2) (by omega)
          have h2 := ih ((m + 3) / 2) (by omega)
          omega

/-- Index bound: `stern n <= n` for every index, tight at
    `n = 0` and `n = 1` and strict from `n = 2` on in the
    witnesses below. -/
theorem stern_le_self (n : Nat) :
    stern n <= n :=
  sternF_le (n + 1) n (by omega)

/-- Scaling boundary: multiplying the index by any power of
    two changes nothing, so every value repeats at
    infinitely many indices. -/
theorem stern_mul_pow_two (k n : Nat) :
    stern (2 ^ k * n) = stern n := by
  induction k with
  | zero =>
    show stern (1 * n) = stern n
    rw [Nat.one_mul]
  | succ k ih =>
    have hpow : 2 ^ (k + 1) = 2 ^ k * 2 := rfl
    rw [hpow, Nat.mul_comm (2 ^ k) 2, Nat.mul_assoc, stern_even, ih]

theorem pow_two_pos : ∀ n, 1 <= 2 ^ n := by
  intro n
  induction n with
  | zero => decide
  | succ n ih =>
    have hpow : 2 ^ (n + 1) = 2 ^ n * 2 := rfl
    rw [hpow]
    omega

/-- Every power of two maps to 1: the value 1 is hit at
    indices 1, 2, 4, 8, 16, ... without end. -/
theorem stern_pow_two (n : Nat) :
    stern (2 ^ n) = 1 := by
  induction n with
  | zero => decide
  | succ n ih =>
    have hpow : 2 ^ (n + 1) = 2 ^ n * 2 := rfl
    rw [hpow, Nat.mul_comm, stern_even, ih]

/-- One below a power of two maps to the exponent:
    `stern (2^(n+1) - 1) = n + 1`, by the odd recurrence
    splitting into the previous such index and the power of
    two itself. -/
theorem stern_pow_two_sub_one (n : Nat) :
    stern (2 ^ (n + 1) - 1) = n + 1 := by
  induction n with
  | zero => decide
  | succ n ih =>
    have hpos := pow_two_pos (n + 1)
    have hpow : 2 ^ (n + 1 + 1) = 2 ^ (n + 1) * 2 := rfl
    have heq : 2 ^ (n + 1 + 1) - 1 = 2 * (2 ^ (n + 1) - 1) + 1 := by
      omega
    rw [heq, stern_odd, ih,
      show 2 ^ (n + 1) - 1 + 1 = 2 ^ (n + 1) from by omega,
      stern_pow_two]

/-- No skipped values: every positive integer is hit, at
    one below a power of two.  This is the opposite boundary
    from the convolution families, whose gaps skip values. -/
theorem stern_hits_every_pos (k : Nat) (hk : 1 <= k) :
    ∃ n, stern n = k := by
  refine ⟨2 ^ k - 1, ?_⟩
  have h := stern_pow_two_sub_one (k - 1)
  rwa [show k - 1 + 1 = k from by omega] at h

/-- Values grow without bound, along `2^(n+1) - 1`. -/
theorem stern_unbounded (b : Nat) :
    ∃ n, b < stern n := by
  refine ⟨2 ^ (b + 1) - 1, ?_⟩
  rw [stern_pow_two_sub_one]
  omega

/-- Monotonicity fails in both directions: the series rises
    from index 2 to 3 and falls from index 3 to 4, so it is
    neither non-decreasing nor non-increasing. -/
theorem stern_not_mono :
    ¬ (∀ m n, m <= n -> stern m <= stern n) ∧
    ¬ (∀ m n, m <= n -> stern n <= stern m) := by
  constructor
  · intro h
    have h34 := h 3 4 (by omega)
    rw [stern_three, stern_four] at h34
    omega
  · intro h
    have h23 := h 2 3 (by omega)
    rw [stern_two, stern_three] at h23
    omega

/-- Witnesses: the first values, an even duplication, an odd
    split, a power of two, and the rise-then-fall boundary. -/
theorem stern_witnesses :
    stern 0 = 0 ∧ stern 1 = 1 ∧ stern 2 = 1 ∧
    stern 3 = 2 ∧ stern 4 = 1 ∧ stern 5 = 3 ∧
    stern 6 = 2 ∧ stern 7 = 3 ∧ stern 8 = 1 ∧
    stern 9 = 4 ∧ stern 10 = 3 ∧ stern 11 = 5 ∧
    stern 12 = 2 ∧ stern 13 = 5 ∧ stern 14 = 3 ∧
    stern 15 = 4 ∧
    stern (2 * 5) = stern 5 ∧
    stern (2 * 5 + 1) = stern 5 + stern 6 ∧
    stern 2 < stern 3 ∧ stern 4 < stern 3 := by
  decide

end Theorem67
