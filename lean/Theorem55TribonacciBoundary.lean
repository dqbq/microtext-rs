/- theorem-55: Nat Tribonacci boundary. trib 0 = 0, trib 1 = 0, trib 2 = 1,
  trib (n+3) = trib (n+2) + trib (n+1) + trib n, from scratch
  (0, 0, 1, 1, 2, 4, 7, 13, 24, ...).  Distinct from theorem-54 Lucas and
  theorem-53 Pell / theorem-52 Jacobsthal (two-term recurrences) and
  theorem-43 Fibonacci: this is the three-term boundary, with two flat
  starts (0,0 and 1,1) before strict growth.  Pinned: positivity from
  index 2, monotone steps everywhere, strict steps from index 3, exact
  gap trib (n+3) - trib (n+2) = trib (n+1) + trib n, monotonicity,
  n+1 <= trib (n+3), corridor trib (n+3) <= 3 * trib (n+2), 3, 5 and 6
  never hit, 0 hit exactly at indices 0 and 1, 1 hit exactly at 2 and 3,
  unbounded values and gaps.  Boundary: remembering three terms instead
  of two still skips values (3 between 2 and 4; 5, 6 between 4 and 7)
  while no step more than triples.  Classical prior art.  Condition 8:
  no novelty claim.  Core Lean only, no sorry. -/

namespace Theorem55

/-- Tribonacci numbers from scratch: seeds 0, 0, 1, then sum of
    previous three. -/
def trib : Nat -> Nat
  | 0 => 0
  | 1 => 0
  | 2 => 1
  | n + 3 => trib (n + 2) + trib (n + 1) + trib n

theorem trib_zero : trib 0 = 0 := rfl
theorem trib_one : trib 1 = 0 := rfl
theorem trib_two : trib 2 = 1 := rfl
theorem trib_three : trib 3 = 1 := rfl

theorem trib_add_three (n : Nat) :
    trib (n + 3) = trib (n + 2) + trib (n + 1) + trib n := rfl

/-- Every value from index 2 on is positive. -/
theorem trib_add_two_pos (n : Nat) :
    1 <= trib (n + 2) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 1 <= trib (n + 3)
    rw [trib_add_three]; omega

/-- Monotone step: consecutive values never decrease, flat starts
    included. -/
theorem trib_mono_step (n : Nat) :
    trib n <= trib (n + 1) := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      show trib (n + 2) <= trib (n + 3)
      rw [trib_add_three]; omega

/-- Both starts are flat, so `trib` is not injective. -/
theorem trib_not_injective :
    ¬ Function.Injective trib := by
  intro h
  have heq : trib 0 = trib 1 := rfl
  have := h heq
  omega

/-- Every step from index 3 on is strict: the added history terms
    include a positive `trib (n + 2)`. -/
theorem trib_strict_step (n : Nat) :
    trib (n + 3) < trib (n + 4) := by
  show trib (n + 3) < trib ((n + 1) + 3)
  rw [trib_add_three (n + 1)]
  have heq : trib (n + 1 + 2) = trib (n + 3) := rfl
  have heq2 : trib (n + 1 + 1) = trib (n + 2) := rfl
  have hpos := trib_add_two_pos n; omega

/-- Exact step gap: sum of the two older history terms. -/
theorem trib_gap (n : Nat) :
    trib (n + 3) - trib (n + 2) = trib (n + 1) + trib n := by
  rw [trib_add_three]; omega

/-- Adding to the index never decreases the value. -/
theorem trib_mono_add (m k : Nat) :
    trib m <= trib (m + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := trib_mono_step (m + k); omega

/-- Monotonicity in the index. -/
theorem trib_mono {m n : Nat} (h : m <= n) :
    trib m <= trib n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact trib_mono_add m k

/-- Linear lower bound from index 3 on. -/
theorem succ_le_trib_add_three (n : Nat) :
    n + 1 <= trib (n + 3) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 1 + 1 <= trib ((n + 1) + 3)
    rw [trib_add_three (n + 1)]
    have heq : trib (n + 1 + 2) = trib (n + 3) := rfl
    have heq2 : trib (n + 1 + 1) = trib (n + 2) := rfl
    have hpos := trib_add_two_pos n; omega

/-- Growth corridor, upper wall: a term at most triples its
    predecessor, since both older terms are at most `trib (n + 2)`. -/
theorem trib_add_three_le_triple (n : Nat) :
    trib (n + 3) <= 3 * trib (n + 2) := by
  rw [trib_add_three]
  have h1 : trib (n + 1) <= trib (n + 2) := trib_mono (by omega)
  have h0 : trib n <= trib (n + 2) := trib_mono (by omega)
  omega

/-- Boundary: 3, 5 and 6 are never hit -- values up to index 5 are
    0, 0, 1, 1, 2, 4 and from index 6 on at least 7; the case split
    below also covers 3 directly before the jump 2 to 4. -/
theorem trib_ne_three_five_six (n : Nat) :
    trib n ≠ 3 ∧ trib n ≠ 5 ∧ trib n ≠ 6 := by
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
              have h : trib 6 <= trib (n + 1 + 1 + 1 + 1 + 1 + 1) :=
                trib_mono (by omega)
              have h6 : trib 6 = 7 := rfl
              show trib (n + 1 + 1 + 1 + 1 + 1 + 1) ≠ 3 ∧
                trib (n + 1 + 1 + 1 + 1 + 1 + 1) ≠ 5 ∧
                trib (n + 1 + 1 + 1 + 1 + 1 + 1) ≠ 6
              omega

/-- Zero is hit exactly at the two flat seeds. -/
theorem trib_eq_zero_iff {n : Nat} :
    trib n = 0 ↔ n = 0 ∨ n = 1 := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      have hpos := trib_add_two_pos n
      show trib (n + 1 + 1) = 0 ↔ n + 1 + 1 = 0 ∨ n + 1 + 1 = 1
      have heq : trib (n + 1 + 1) = trib (n + 2) := rfl
      omega

/-- One is hit exactly at indices 2 and 3, the second flat pair. -/
theorem trib_eq_one_iff {n : Nat} :
    trib n = 1 ↔ n = 2 ∨ n = 3 := by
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
          have h : trib 4 <= trib (n + 1 + 1 + 1 + 1) :=
            trib_mono (by omega)
          have h4 : trib 4 = 2 := rfl
          show trib (n + 1 + 1 + 1 + 1) = 1 ↔
            n + 1 + 1 + 1 + 1 = 2 ∨ n + 1 + 1 + 1 + 1 = 3
          omega

/-- Values grow without bound. -/
theorem trib_unbounded (b : Nat) :
    ∃ n, b < trib n := by
  refine ⟨b + 3, ?_⟩
  have h := succ_le_trib_add_three b; omega

/-- Gaps grow without bound. -/
theorem trib_gaps_unbounded (b : Nat) :
    ∃ n, b < trib (n + 3) - trib (n + 2) := by
  refine ⟨b + 3, ?_⟩
  rw [trib_gap]
  have h := succ_le_trib_add_three (b + 1)
  have heq : trib (b + 3 + 1) = trib (b + 1 + 3) := rfl
  omega

/-- Witnesses: small values, flat starts, skipped numbers. -/
theorem trib_witnesses :
    trib 0 = 0 ∧ trib 1 = 0 ∧ trib 2 = 1 ∧
    trib 3 = 1 ∧ trib 4 = 2 ∧ trib 5 = 4 ∧
    trib 6 = 7 ∧ trib 7 = 13 ∧ trib 8 = 24 ∧
    trib 4 < 3 ∧ 3 < trib 5 ∧
    trib 5 < 5 ∧ 5 < trib 6 ∧
    trib 5 < 6 ∧ 6 < trib 6 ∧
    trib 6 < 12 ∧ 12 < trib 7 := by
  decide

end Theorem55
