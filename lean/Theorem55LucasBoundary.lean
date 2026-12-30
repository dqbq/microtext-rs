/- theorem-55: Nat Lucas boundary. luc 0 = 2, luc 1 = 1,
  luc (n+2) = luc (n+1) + luc n, from scratch (2, 1, 3, 4, 7, 11, 18, 29, ...).
  Distinct from theorem-53 Pell (2*prev+prevprev), theorem-52 Jacobsthal
  (prev+2*prevprev) and theorem-43 Fibonacci (same shape, seeds 0,1): Lucas
  seeds 2,1 reverse the first step, so monotonicity starts only at index 1.
  Pinned: positivity everywhere, strict steps from 1, exact gap = luc n,
  monotonicity from 1, n <= luc n, n+1 <= luc (n+2), luc (n+3) <= 2*luc (n+2),
  5 and 6 never hit, 2 only at index 0, 1 only at index 1, unbounded values
  and gaps. Boundary: the seed pair is the one fall; after it every step is
  strict, gaps are exactly the value two steps back, skipped runs widen.
  Classical prior art. Condition 8: no novelty claim. Core Lean, no sorry. -/

namespace Theorem55

/-- Lucas numbers from scratch: seeds 2, 1, then sum of previous two. -/
def luc : Nat -> Nat
  | 0 => 2
  | 1 => 1
  | n + 2 => luc (n + 1) + luc n

theorem luc_zero : luc 0 = 2 := rfl
theorem luc_one : luc 1 = 1 := rfl
theorem luc_two : luc 2 = 3 := rfl
theorem luc_three : luc 3 = 4 := rfl

theorem luc_succ_succ (n : Nat) :
    luc (n + 2) = luc (n + 1) + luc n := rfl

/-- Positivity as a pair, the shape a two-step recurrence needs. -/
theorem luc_pos_pair (n : Nat) :
    1 <= luc n ∧ 1 <= luc (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 1 <= luc (n + 1) ∧ 1 <= luc (n + 2)
    rw [luc_succ_succ]; omega

/-- Every Lucas value is positive, including the seed `luc 0 = 2`. -/
theorem luc_pos (n : Nat) : 1 <= luc n :=
  (luc_pos_pair n).1

/-- The first step falls: seeds break monotonicity at index 0 only. -/
theorem luc_zero_gt_one : luc 1 < luc 0 := by
  decide

/-- Every step from index 1 on is strict (gap is a positive value). -/
theorem luc_strict_step (n : Nat) :
    luc (n + 1) < luc (n + 2) := by
  rw [luc_succ_succ]
  have h := luc_pos n; omega

/-- Monotone step from index 1 on. -/
theorem luc_mono_step (n : Nat) :
    luc (n + 1) <= luc (n + 2) := by
  have h := luc_strict_step n; omega

/-- Exact step gap: the value two steps back, unweighted. -/
theorem luc_gap (n : Nat) :
    luc (n + 2) - luc (n + 1) = luc n := by
  rw [luc_succ_succ]; omega

/-- Three steps out: `luc (n+3) = 2 * luc (n+1) + luc n`. -/
theorem luc_add_three (n : Nat) :
    luc (n + 3) = 2 * luc (n + 1) + luc n := by
  show luc ((n + 1) + 2) = 2 * luc (n + 1) + luc n
  rw [luc_succ_succ (n + 1)]
  have heq : luc (n + 1 + 1) = luc (n + 2) := rfl
  have hrec := luc_succ_succ n; omega

/-- Adding to an index at least 1 never decreases the value. -/
theorem luc_mono_add (n k : Nat) :
    luc (n + 1) <= luc (n + 1 + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show n + 1 + (k + 1) = (n + 1 + k) + 1 from by omega]
    have hstep := luc_mono_step (n + k)
    have e1 : luc (n + 1 + k) = luc (n + k + 1) := by
      congr 1; omega
    have e2 : luc ((n + 1 + k) + 1) = luc (n + k + 2) := by
      congr 1; omega
    omega

/-- Monotonicity in the index, from index 1 on. -/
theorem luc_mono {m n : Nat} (h1 : 1 <= m)
    (h : m <= n) : luc m <= luc n := by
  cases m with
  | zero => omega
  | succ m =>
    obtain ⟨k, hk⟩ := Nat.le.dest h
    rw [← hk]
    exact luc_mono_add m k

/-- Linear lower bound from index 2 on. -/
theorem succ_le_luc_add_two (n : Nat) :
    n + 1 <= luc (n + 2) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 1 + 1 <= luc ((n + 1) + 2)
    rw [luc_succ_succ (n + 1)]
    have heq : luc (n + 1 + 1) = luc (n + 2) := rfl
    have hpos := luc_pos (n + 1); omega

/-- The index never exceeds its value, even at the falling seed. -/
theorem le_luc (n : Nat) : n <= luc n := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      show n + 1 + 1 <= luc (n + 1 + 1)
      have h := succ_le_luc_add_two n
      have heq : luc (n + 1 + 1) = luc (n + 2) := rfl
      omega

/-- Corridor upper wall from index 3: at most doubling.  At index 2
    it fails (`luc 2 = 3 > 2 * luc 1`) -- exactly the seed boundary. -/
theorem luc_add_three_le_double (n : Nat) :
    luc (n + 3) <= 2 * luc (n + 2) := by
  show luc ((n + 1) + 2) <= 2 * luc (n + 2)
  rw [luc_succ_succ (n + 1)]
  have heq : luc (n + 1 + 1) = luc (n + 2) := rfl
  have h := luc_mono_step n; omega

/-- Boundary: 5 and 6 never hit -- up to index 3 values are 2,1,3,4
    and from index 4 on at least 7. -/
theorem luc_ne_five_and_six (n : Nat) :
    luc n ≠ 5 ∧ luc n ≠ 6 := by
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
          have h : luc 4 <= luc (n + 1 + 1 + 1 + 1) :=
            luc_mono (by omega) (by omega)
          have h4 : luc 4 = 7 := rfl
          show luc (n + 1 + 1 + 1 + 1) ≠ 5 ∧
            luc (n + 1 + 1 + 1 + 1) ≠ 6
          omega

/-- Two is hit only at the seed: from 1 on values are 1, then >= 3. -/
theorem luc_succ_ne_two (n : Nat) :
    luc (n + 1) ≠ 2 := by
  cases n with
  | zero => decide
  | succ n =>
    have h : luc 2 <= luc (n + 1 + 1) :=
      luc_mono (by omega) (by omega)
    have h2 : luc 2 = 3 := rfl
    show luc (n + 1 + 1) ≠ 2
    omega

/-- One is hit only at index 1. -/
theorem luc_eq_one_iff {n : Nat} :
    luc n = 1 ↔ n = 1 := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      have h : luc 2 <= luc (n + 1 + 1) :=
        luc_mono (by omega) (by omega)
      have h2 : luc 2 = 3 := rfl
      show luc (n + 1 + 1) = 1 ↔ n + 1 + 1 = 1
      omega

/-- Values grow without bound. -/
theorem luc_unbounded (b : Nat) :
    ∃ n, b < luc n := by
  refine ⟨b + 2, ?_⟩
  have h := succ_le_luc_add_two b; omega

/-- Gaps grow without bound: gap at `n+2` is `luc n` itself. -/
theorem luc_gaps_unbounded (b : Nat) :
    ∃ n, b < luc (n + 2) - luc (n + 1) := by
  refine ⟨b + 2, ?_⟩
  rw [luc_gap]
  have h := succ_le_luc_add_two b; omega

/-- Witnesses: small values, falling first step, skipped numbers. -/
theorem luc_witnesses :
    luc 0 = 2 ∧ luc 1 = 1 ∧ luc 2 = 3 ∧
    luc 3 = 4 ∧ luc 4 = 7 ∧ luc 5 = 11 ∧
    luc 6 = 18 ∧ luc 7 = 29 ∧
    luc 1 < luc 0 ∧ luc 0 < luc 2 ∧
    luc 3 < 5 ∧ 5 < luc 4 ∧
    luc 3 < 6 ∧ 6 < luc 4 ∧
    luc 4 < 10 ∧ 10 < luc 5 ∧
    luc 5 < 17 ∧ 17 < luc 6 := by
  decide

end Theorem55
