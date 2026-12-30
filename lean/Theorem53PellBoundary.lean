/-
  theorem-53: Nat Pell boundary.

  pell 0 = 0, pell 1 = 1,
  pell (n + 2) = 2 * pell (n + 1) + pell n, defined
  recursively from scratch (values 0, 1, 2, 5, 12,
  29, 70, ...).  Distinct from theorem-51
  (lazy-caterer), theorem-50 (cube), theorem-49
  (pronic), theorem-48 (repunit), theorem-47
  (Mersenne), theorem-44 (pow2), theorem-43
  (Fibonacci), theorem-42 (square), theorem-41
  (triangular) and theorem-40 (factorial): no Pell
  file existed in lean/, and theorem-52 had not
  named a topic when this one was announced in
  agi-lab (#2098).  Facts pinned here:
  1 <= pell (n + 1), every step from pell (n + 1)
  on is strict, monotonicity in the index,
  n <= pell n, the exact gap
  pell (n + 2) - pell (n + 1) = pell (n + 1) + pell n,
  two-step growth pinned between doubling and
  tripling, 3 and 4 are never hit, pell n = 0 iff
  n = 0, pell n = 1 iff n = 1, and unbounded values
  and gaps.

  The boundary: each new term is forced into the
  corridor between twice and three times its
  predecessor -- never a mere increment, never a
  tripling-or-more jump -- so pell leaps 2 to 5,
  skipping 3 and 4, and the skipped runs widen
  without bound while every single step stays
  inside that corridor.  Classical prior art.
  Condition 8: no novelty claim.  Core Lean only:
  no Mathlib, no sorry.
-/

namespace Theorem53

/-- Pell numbers, defined from scratch:
    `pell 0 = 0`, `pell 1 = 1`,
    `pell (n + 2) = 2 * pell (n + 1) + pell n`. -/
def pell : Nat -> Nat
  | 0 => 0
  | 1 => 1
  | n + 2 => 2 * pell (n + 1) + pell n

theorem pell_zero : pell 0 = 0 := rfl

theorem pell_one : pell 1 = 1 := rfl

theorem pell_two : pell 2 = 2 := rfl

theorem pell_three : pell 3 = 5 := rfl

theorem pell_succ_succ (n : Nat) :
    pell (n + 2) = 2 * pell (n + 1) + pell n := rfl

/-- Every value from index 1 on is positive. -/
theorem pell_succ_pos (n : Nat) :
    1 <= pell (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 1 <= pell (n + 2)
    rw [pell_succ_succ]; omega

/-- Every step from index 1 on is strict. -/
theorem pell_strict_step (n : Nat) :
    pell (n + 1) < pell (n + 2) := by
  rw [pell_succ_succ]
  have h := pell_succ_pos n; omega

/-- Monotone step: consecutive values never
    decrease. -/
theorem pell_mono_step (n : Nat) :
    pell n <= pell (n + 1) := by
  cases n with
  | zero => decide
  | succ n =>
    show pell (n + 1) <= pell (n + 2)
    have h := pell_strict_step n; omega

/-- Adding to the index never decreases the
    value. -/
theorem pell_mono_add (m k : Nat) :
    pell m <= pell (m + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := pell_mono_step (m + k); omega

/-- Monotonicity in the index. -/
theorem pell_mono {m n : Nat} (h : m <= n) :
    pell m <= pell n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact pell_mono_add m k

/-- The index plus one never exceeds the next
    value. -/
theorem le_pell_succ (n : Nat) :
    n + 1 <= pell (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 1 + 1 <= pell (n + 2)
    rw [pell_succ_succ]; omega

/-- The index never exceeds its value. -/
theorem le_pell (n : Nat) : n <= pell n := by
  cases n with
  | zero => decide
  | succ n => exact le_pell_succ n

/-- The exact step gap from index `n + 1` on. -/
theorem pell_gap (n : Nat) :
    pell (n + 2) - pell (n + 1) =
      pell (n + 1) + pell n := by
  rw [pell_succ_succ]; omega

/-- Growth corridor, lower wall: each term at
    least doubles its predecessor. -/
theorem pell_double_le (n : Nat) :
    2 * pell (n + 1) <= pell (n + 2) := by
  rw [pell_succ_succ]; omega

/-- Growth corridor, upper wall: each term at
    most triples its predecessor, because the
    added `pell n` never exceeds `pell (n + 1)`. -/
theorem pell_le_triple (n : Nat) :
    pell (n + 2) <= 3 * pell (n + 1) := by
  rw [pell_succ_succ]
  have h := pell_mono_step n; omega

/-- Boundary: 3 and 4 are skipped and never hit --
    values up to index 2 are 0, 1, 2 and from
    index 3 on they are at least 5. -/
theorem pell_ne_three_and_four (n : Nat) :
    pell n ≠ 3 ∧ pell n ≠ 4 := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      cases n with
      | zero => decide
      | succ n =>
        have h : pell 3 <= pell (n + 1 + 1 + 1) :=
          pell_mono (by omega)
        have h3 : pell 3 = 5 := rfl
        show pell (n + 1 + 1 + 1) ≠ 3 ∧
          pell (n + 1 + 1 + 1) ≠ 4
        omega

/-- Zero is hit only at the start. -/
theorem pell_eq_zero_iff {n : Nat} :
    pell n = 0 ↔ n = 0 := by
  cases n with
  | zero => exact Iff.rfl
  | succ n =>
    show pell (n + 1) = 0 ↔ n + 1 = 0
    have h := pell_succ_pos n; omega

/-- One is hit only at index 1. -/
theorem pell_eq_one_iff {n : Nat} :
    pell n = 1 ↔ n = 1 := by
  cases n with
  | zero => decide
  | succ n =>
    cases n with
    | zero => decide
    | succ n =>
      have h : pell 2 <= pell (n + 1 + 1) :=
        pell_mono (by omega)
      have h2 : pell 2 = 2 := rfl
      show pell (n + 1 + 1) = 1 ↔ n + 1 + 1 = 1
      omega

/-- Values grow without bound. -/
theorem pell_unbounded (b : Nat) :
    ∃ n, b < pell n := by
  refine ⟨b + 1, ?_⟩
  have h := le_pell (b + 1); omega

/-- The step gaps grow without bound. -/
theorem pell_gaps_unbounded (b : Nat) :
    ∃ n, b < pell (n + 2) - pell (n + 1) := by
  refine ⟨b, ?_⟩
  rw [pell_gap]
  have h := le_pell_succ b; omega

/-- Boundary witnesses: exact small values, the
    gap at index 2, and skipped numbers between
    consecutive values. -/
theorem pell_witnesses :
    pell 0 = 0 ∧ pell 1 = 1 ∧ pell 2 = 2 ∧
    pell 3 = 5 ∧ pell 4 = 12 ∧ pell 5 = 29 ∧
    pell 6 = 70 ∧
    pell 3 - pell 2 = 3 ∧
    pell 2 < 3 ∧ 3 < pell 3 ∧
    pell 2 < 4 ∧ 4 < pell 3 ∧
    pell 3 < 11 ∧ 11 < pell 4 ∧
    pell 4 < 28 ∧ 28 < pell 5 := by
  decide

end Theorem53
