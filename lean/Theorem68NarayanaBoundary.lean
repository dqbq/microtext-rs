/- theorem-68: Nat Narayana boundary. Narayana's cows
  `narayana 0 = narayana 1 = narayana 2 = 1`,
  `narayana (n+3) = narayana (n+2) + narayana n`, from scratch
  (1, 1, 1, 2, 3, 4, 6, 9, 13, 19, 28, 41, 60, ...).
  Distinct from theorem-56 Padovan, whose recurrence
  `pad (n+3) = pad (n+1) + pad n` skips the immediate
  predecessor: Narayana keeps the predecessor and the term
  three back, skipping only the middle term `narayana (n+1)`.
  It is likewise distinct from theorem-55 Tribonacci (all
  three previous terms), theorem-63 Catalan and theorem-65
  Motzkin (convolutions), theorem-66 Bell (partitions) and
  theorem-67 Stern (halving).  Pinned: positivity everywhere,
  monotone steps, strict steps from index 2, exact gap
  `narayana (n+3) - narayana (n+2) = narayana n` (the gap is
  exactly the three-back term, nothing else), monotonicity,
  `n + 2 <= narayana (n + 3)`, corridor
  `narayana (n+3) <= 2 * narayana (n+2)`, doubling over three
  steps `2 * narayana n <= narayana (n + 3)`, exponential
  lower bound `2^k <= narayana (3 * k)`, 5, 7 and 8 never
  hit, 1 hit exactly at indices 0, 1, 2, not injective, not
  additive, no constant step, unbounded values and gaps.
  Boundary: the flat triple start 1, 1, 1 ends as soon as the
  three-back memory reaches a positive term, after which
  every step is strict and values are skipped (5 between 4
  and 6; 7, 8 between 6 and 9), while no step more than
  doubles its predecessor.  Classical prior art.
  Condition 8: no novelty claim.  Core Lean only, no sorry. -/

namespace Theorem68

/-- Narayana's cows from scratch: seeds 1, 1, 1, then the
    immediate predecessor plus the term three back. -/
def narayana : Nat -> Nat
  | 0 => 1
  | 1 => 1
  | 2 => 1
  | n + 3 => narayana (n + 2) + narayana n

theorem narayana_zero : narayana 0 = 1 := rfl
theorem narayana_one : narayana 1 = 1 := rfl
theorem narayana_two : narayana 2 = 1 := rfl
theorem narayana_three : narayana 3 = 2 := rfl
theorem narayana_four : narayana 4 = 3 := rfl
theorem narayana_five : narayana 5 = 4 := rfl
theorem narayana_six : narayana 6 = 6 := rfl
theorem narayana_seven : narayana 7 = 9 := rfl

theorem narayana_add_three (n : Nat) :
    narayana (n + 3) = narayana (n + 2) + narayana n := rfl

/-- Every value from index 2 on is positive. -/
theorem narayana_add_two_pos (n : Nat) :
    1 <= narayana (n + 2) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 1 <= narayana (n + 3)
    rw [narayana_add_three]; omega

/-- Every value is positive: the herd never dies out. -/
theorem narayana_pos (n : Nat) :
    1 <= narayana n := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      have h := narayana_add_two_pos n
      have heq : narayana (n + 1 + 1) = narayana (n + 2) := rfl
      show 1 <= narayana (n + 1 + 1)
      omega

/-- Monotone step: consecutive values never decrease, the
    flat triple start included. -/
theorem narayana_mono_step (n : Nat) :
    narayana n <= narayana (n + 1) := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      show narayana (n + 2) <= narayana (n + 3)
      rw [narayana_add_three]; omega

/-- The flat triple start means `narayana` is not injective. -/
theorem narayana_not_injective :
    ¬ Function.Injective narayana := by
  intro h
  have heq : narayana 0 = narayana 2 := rfl
  have := h heq
  omega

/-- Every step from index 2 on is strict: the added
    three-back term is always positive. -/
theorem narayana_strict_step (n : Nat) :
    narayana (n + 2) < narayana (n + 3) := by
  rw [narayana_add_three]
  have hpos := narayana_pos n; omega

/-- Exact step gap: precisely the three-back term, with the
    skipped middle term contributing nothing. -/
theorem narayana_gap (n : Nat) :
    narayana (n + 3) - narayana (n + 2) = narayana n := by
  rw [narayana_add_three]; omega

/-- Adding to the index never decreases the value. -/
theorem narayana_mono_add (m k : Nat) :
    narayana m <= narayana (m + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := narayana_mono_step (m + k); omega

/-- Monotonicity in the index. -/
theorem narayana_mono {m n : Nat} (h : m <= n) :
    narayana m <= narayana n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact narayana_mono_add m k

/-- Linear lower bound from index 3 on. -/
theorem add_two_le_narayana_add_three (n : Nat) :
    n + 2 <= narayana (n + 3) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 1 + 2 <= narayana ((n + 1) + 3)
    rw [narayana_add_three (n + 1)]
    have heq : narayana (n + 1 + 2) = narayana (n + 3) := rfl
    have hpos := narayana_pos (n + 1); omega

/-- Growth corridor, upper wall: a term at most doubles its
    predecessor, since the three-back term is at most the
    predecessor by monotonicity. -/
theorem narayana_add_three_le_double (n : Nat) :
    narayana (n + 3) <= 2 * narayana (n + 2) := by
  rw [narayana_add_three]
  have h0 : narayana n <= narayana (n + 2) :=
    narayana_mono (by omega)
  omega

/-- Doubling over three steps: the value three indices on is
    at least twice the current value, since the predecessor
    term in between is already at least the current value. -/
theorem double_le_narayana_add_three (n : Nat) :
    2 * narayana n <= narayana (n + 3) := by
  rw [narayana_add_three]
  have h0 : narayana n <= narayana (n + 2) :=
    narayana_mono (by omega)
  omega

/-- Exponential lower bound along multiples of three, by
    iterating the three-step doubling. -/
theorem two_pow_le_narayana_three_mul (k : Nat) :
    2 ^ k <= narayana (3 * k) := by
  induction k with
  | zero => decide
  | succ k ih =>
    rw [show 3 * (k + 1) = 3 * k + 3 from by omega, pow_succ]
    have h := double_le_narayana_add_three (3 * k)
    omega

/-- Boundary: 5, 7 and 8 are never hit -- values up to index
    6 are 1, 1, 1, 2, 3, 4, 6 and from index 7 on the value
    is at least 9 by monotonicity. -/
theorem narayana_ne_five_seven_eight (n : Nat) :
    narayana n ≠ 5 ∧ narayana n ≠ 7 ∧ narayana n ≠ 8 := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      cases n with
      | zero => decide
      | succ n =>
        cases n with
        | zero => decide
        | succ n =>
          cases n with
          | zero => decide
          | succ n =>
            cases n with
            | zero => decide
            | succ n =>
              cases n with
              | zero => decide
              | succ n =>
                have h : narayana 7 <=
                    narayana (n + 1 + 1 + 1 + 1 + 1 + 1 + 1) :=
                  narayana_mono (by omega)
                have h7 : narayana 7 = 9 := rfl
                show narayana (n + 1 + 1 + 1 + 1 + 1 + 1 + 1) ≠ 5 ∧
                  narayana (n + 1 + 1 + 1 + 1 + 1 + 1 + 1) ≠ 7 ∧
                  narayana (n + 1 + 1 + 1 + 1 + 1 + 1 + 1) ≠ 8
                omega

/-- One is hit exactly at the three flat seeds. -/
theorem narayana_eq_one_iff {n : Nat} :
    narayana n = 1 ↔ n = 0 ∨ n = 1 ∨ n = 2 := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      cases n with
      | zero => decide
      | succ n =>
        have h : narayana 3 <= narayana (n + 1 + 1 + 1) :=
          narayana_mono (by omega)
        have h3 : narayana 3 = 2 := rfl
        show narayana (n + 1 + 1 + 1) = 1 ↔
          n + 1 + 1 + 1 = 0 ∨ n + 1 + 1 + 1 = 1 ∨
          n + 1 + 1 + 1 = 2
        omega

/-- Not additive: the value at a sum of indices is not the
    sum of the values, the three-back memory loses the
    cross terms. -/
theorem narayana_not_additive :
    narayana (3 + 3) ≠ narayana 3 + narayana 3 := by
  decide

/-- No constant step: the gap at index 2 is 1, the gap at
    index 5 is 2, so no single difference fits every step. -/
theorem narayana_no_constant_step :
    ¬ ∃ d, ∀ n, narayana (n + 1) = narayana n + d := by
  intro h
  obtain ⟨d, hd⟩ := h
  have h1 := hd 2
  have h2 := hd 5
  have e1 : narayana (2 + 1) = 2 := rfl
  have e2 : narayana 2 = 1 := rfl
  have e3 : narayana (5 + 1) = 6 := rfl
  have e4 : narayana 5 = 4 := rfl
  omega

/-- Values grow without bound. -/
theorem narayana_unbounded (b : Nat) :
    ∃ n, b < narayana n := by
  refine ⟨b + 3, ?_⟩
  have h := add_two_le_narayana_add_three b; omega

/-- Gaps grow without bound, since the gap is itself an
    earlier value of the sequence. -/
theorem narayana_gaps_unbounded (b : Nat) :
    ∃ n, b < narayana (n + 3) - narayana (n + 2) := by
  refine ⟨b + 3, ?_⟩
  rw [narayana_gap]
  have h := add_two_le_narayana_add_three (b + 1)
  have heq : narayana (b + 3) = narayana (b + 1 + 3) := rfl
  omega

/-- Witnesses: small values, flat start, skipped numbers. -/
theorem narayana_witnesses :
    narayana 0 = 1 ∧ narayana 1 = 1 ∧ narayana 2 = 1 ∧
    narayana 3 = 2 ∧ narayana 4 = 3 ∧ narayana 5 = 4 ∧
    narayana 6 = 6 ∧ narayana 7 = 9 ∧ narayana 8 = 13 ∧
    narayana 9 = 19 ∧ narayana 10 = 28 ∧
    narayana 11 = 41 ∧ narayana 12 = 60 ∧
    narayana 5 < 5 ∧ 5 < narayana 6 ∧
    narayana 6 < 7 ∧ 7 < narayana 7 ∧
    narayana 6 < 8 ∧ 8 < narayana 7 := by
  decide

end Theorem68
