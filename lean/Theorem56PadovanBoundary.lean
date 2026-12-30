/- theorem-56: Nat Padovan boundary. pad 0 = 1, pad 1 = 1, pad 2 = 1,
  pad (n+3) = pad (n+1) + pad n, from scratch
  (1, 1, 1, 2, 2, 3, 4, 5, 7, 9, 12, 16, 21, 28, 37, ...).  Distinct
  from theorem-55 Tribonacci (previous three) and the two-term
  theorem-54/53/52/43: this recurrence skips the immediate predecessor
  pad (n+2), remembering only the two older terms.  Pinned: positivity,
  monotone steps, strict steps from index 4, exact gap
  pad (n+3) - pad (n+1) = pad n, monotonicity, n+1 <= pad (n+4),
  corridor pad (n+2) <= pad (n+3) <= 2 * pad (n+2) (indeed
  <= 2 * pad (n+1)), 6, 8, 10, 11 never hit, 1 exactly at 0, 1, 2,
  2 exactly at 3, 4, unbounded values and gaps.  Boundary: skipping the
  predecessor allows a triple-flat start (1, 1, 1) and flat pair (2, 2),
  yet values are skipped (6, 8, 10, 11) while no step more than doubles.
  Classical prior art.  Condition 8: no novelty claim.  Core Lean only. -/

namespace Theorem56

/-- Padovan numbers from scratch: seeds 1, 1, 1, then sum of the two
    older terms, skipping the immediate predecessor. -/
def pad : Nat -> Nat
  | 0 => 1
  | 1 => 1
  | 2 => 1
  | n + 3 => pad (n + 1) + pad n

theorem pad_zero : pad 0 = 1 := rfl
theorem pad_one : pad 1 = 1 := rfl
theorem pad_two : pad 2 = 1 := rfl
theorem pad_three : pad 3 = 2 := rfl
theorem pad_four : pad 4 = 2 := rfl

theorem pad_add_three (n : Nat) :
    pad (n + 3) = pad (n + 1) + pad n := rfl

/-- Positivity as a triple invariant: the recurrence reaches back
    three indices, so one term alone does not induct. -/
theorem pad_pos_triple (n : Nat) :
    1 <= pad n ∧ 1 <= pad (n + 1) ∧ 1 <= pad (n + 2) := by
  induction n with
  | zero => decide
  | succ n ih =>
    obtain ⟨h0, h1, h2⟩ := ih
    refine ⟨h1, h2, ?_⟩
    show 1 <= pad (n + 3)
    rw [pad_add_three]; omega

/-- Every Padovan value is positive. -/
theorem pad_pos (n : Nat) :
    1 <= pad n :=
  (pad_pos_triple n).1

/-- Monotone steps as a triple invariant, for the same reason:
    pad (n+4) = pad (n+2) + pad (n+1) must beat
    pad (n+3) = pad (n+1) + pad n, which needs pad n <= pad (n+2). -/
theorem pad_mono_triple (n : Nat) :
    pad n <= pad (n + 1) ∧ pad (n + 1) <= pad (n + 2) ∧
      pad (n + 2) <= pad (n + 3) := by
  induction n with
  | zero => decide
  | succ n ih =>
    obtain ⟨h0, h1, h2⟩ := ih
    refine ⟨h1, h2, ?_⟩
    show pad (n + 3) <= pad (n + 4)
    have e0 : pad (n + 3) = pad (n + 1) + pad n := pad_add_three n
    have e1 : pad (n + 4) = pad (n + 2) + pad (n + 1) :=
      pad_add_three (n + 1)
    omega

/-- Monotone step: consecutive values never decrease, flat starts
    included. -/
theorem pad_mono_step (n : Nat) :
    pad n <= pad (n + 1) :=
  (pad_mono_triple n).1

/-- The triple-flat start means `pad` is not injective. -/
theorem pad_not_injective :
    ¬ Function.Injective pad := by
  intro h
  have heq : pad 0 = pad 1 := rfl
  have := h heq
  omega

/-- Two indices on is always a strict increase: pad (n+3) adds the
    positive pad n to pad (n+1), skipping pad (n+2). -/
theorem pad_add_one_lt_add_three (n : Nat) :
    pad (n + 1) < pad (n + 3) := by
  rw [pad_add_three]
  have hpos := pad_pos n; omega

/-- Every step from index 4 on is strict: pad (n+5) and pad (n+4)
    share pad (n+2), and pad (n+3) beats pad (n+1). -/
theorem pad_strict_step (n : Nat) :
    pad (n + 4) < pad (n + 5) := by
  have e0 : pad (n + 4) = pad (n + 2) + pad (n + 1) :=
    pad_add_three (n + 1)
  have e1 : pad (n + 5) = pad (n + 3) + pad (n + 2) :=
    pad_add_three (n + 2)
  have hlt := pad_add_one_lt_add_three n; omega

/-- Exact two-step gap: the oldest remembered term. -/
theorem pad_gap (n : Nat) :
    pad (n + 3) - pad (n + 1) = pad n := by
  rw [pad_add_three]; omega

/-- Adding to the index never decreases the value. -/
theorem pad_mono_add (m k : Nat) :
    pad m <= pad (m + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := pad_mono_step (m + k); omega

/-- Monotonicity in the index. -/
theorem pad_mono {m n : Nat} (h : m <= n) :
    pad m <= pad n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact pad_mono_add m k

/-- Linear lower bound from index 4 on, where steps turn strict. -/
theorem succ_le_pad_add_four (n : Nat) :
    n + 1 <= pad (n + 4) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 2 <= pad (n + 5)
    have hlt := pad_strict_step n; omega

/-- Growth corridor: a term is at least its predecessor and at most
    double it, since both remembered terms are at most pad (n+2). -/
theorem pad_corridor (n : Nat) :
    pad (n + 2) <= pad (n + 3) ∧ pad (n + 3) <= 2 * pad (n + 2) := by
  have hstep : pad (n + 2) <= pad (n + 3) := pad_mono_step (n + 2)
  have h1 : pad (n + 1) <= pad (n + 2) := pad_mono (by omega)
  have h0 : pad n <= pad (n + 2) := pad_mono (by omega)
  have e : pad (n + 3) = pad (n + 1) + pad n := pad_add_three n
  constructor <;> omega

/-- Sharper upper wall: a term at most doubles the term two back,
    since pad n <= pad (n+1) -- the skipped predecessor is not
    needed to bound the growth. -/
theorem pad_add_three_le_double_add_one (n : Nat) :
    pad (n + 3) <= 2 * pad (n + 1) := by
  rw [pad_add_three]
  have h := pad_mono_step n; omega

/-- Boundary: 6, 8, 10 and 11 are never hit -- values up to index 9
    are 1, 1, 1, 2, 2, 3, 4, 5, 7, 9 and from index 10 on at
    least 12. -/
theorem pad_ne_six_eight_ten_eleven (n : Nat) :
    pad n ≠ 6 ∧ pad n ≠ 8 ∧ pad n ≠ 10 ∧ pad n ≠ 11 := by
  cases n with | zero => decide | succ n =>
    cases n with | zero => decide | succ n =>
      cases n with | zero => decide | succ n =>
        cases n with | zero => decide | succ n =>
          cases n with | zero => decide | succ n =>
            cases n with | zero => decide | succ n =>
              cases n with | zero => decide | succ n =>
                cases n with | zero => decide | succ n =>
                  cases n with | zero => decide | succ n =>
                    cases n with | zero => decide | succ n =>
                      have h : pad 10 <=
                          pad (n + 1 + 1 + 1 + 1 + 1 + 1 + 1 + 1 + 1 + 1) :=
                        pad_mono (by omega)
                      have h10 : pad 10 = 12 := rfl
                      show pad (n + 1 + 1 + 1 + 1 + 1 + 1 + 1 + 1 + 1 + 1) ≠ 6 ∧
                        pad (n + 1 + 1 + 1 + 1 + 1 + 1 + 1 + 1 + 1 + 1) ≠ 8 ∧
                        pad (n + 1 + 1 + 1 + 1 + 1 + 1 + 1 + 1 + 1 + 1) ≠ 10 ∧
                        pad (n + 1 + 1 + 1 + 1 + 1 + 1 + 1 + 1 + 1 + 1) ≠ 11
                      omega

/-- One is hit exactly at the three flat seeds. -/
theorem pad_eq_one_iff {n : Nat} :
    pad n = 1 ↔ n = 0 ∨ n = 1 ∨ n = 2 := by
  cases n with | zero => decide | succ n =>
    cases n with | zero => decide | succ n =>
      cases n with | zero => decide | succ n =>
        have h1 := pad_pos (n + 1)
        have h0 := pad_pos n
        have heq : pad (n + 1 + 1 + 1) = pad (n + 3) := rfl
        show pad (n + 1 + 1 + 1) = 1 ↔
          n + 1 + 1 + 1 = 0 ∨ n + 1 + 1 + 1 = 1 ∨ n + 1 + 1 + 1 = 2
        rw [heq, pad_add_three]; omega

/-- Two is hit exactly at indices 3 and 4, the second flat pair. -/
theorem pad_eq_two_iff {n : Nat} :
    pad n = 2 ↔ n = 3 ∨ n = 4 := by
  cases n with | zero => decide | succ n =>
    cases n with | zero => decide | succ n =>
      cases n with | zero => decide | succ n =>
        cases n with | zero => decide | succ n =>
          cases n with | zero => decide | succ n =>
            have h : pad 5 <= pad (n + 1 + 1 + 1 + 1 + 1) :=
              pad_mono (by omega)
            have h5 : pad 5 = 3 := rfl
            show pad (n + 1 + 1 + 1 + 1 + 1) = 2 ↔
              n + 1 + 1 + 1 + 1 + 1 = 3 ∨ n + 1 + 1 + 1 + 1 + 1 = 4
            omega

/-- Values grow without bound. -/
theorem pad_unbounded (b : Nat) :
    ∃ n, b < pad n := by
  refine ⟨b + 4, ?_⟩
  have h := succ_le_pad_add_four b; omega

/-- Two-step gaps grow without bound. -/
theorem pad_gaps_unbounded (b : Nat) :
    ∃ n, b < pad (n + 3) - pad (n + 1) := by
  refine ⟨b + 4, ?_⟩
  rw [pad_gap]
  have h := succ_le_pad_add_four b; omega

/-- Witnesses: small values, flat starts, skipped numbers. -/
theorem pad_witnesses :
    pad 0 = 1 ∧ pad 1 = 1 ∧ pad 2 = 1 ∧
    pad 3 = 2 ∧ pad 4 = 2 ∧ pad 5 = 3 ∧
    pad 6 = 4 ∧ pad 7 = 5 ∧ pad 8 = 7 ∧
    pad 9 = 9 ∧ pad 10 = 12 ∧ pad 11 = 16 ∧
    pad 12 = 21 ∧ pad 13 = 28 ∧ pad 14 = 37 ∧
    pad 7 < 6 ∧ 6 < pad 8 ∧
    pad 8 < 8 ∧ 8 < pad 9 ∧
    pad 9 < 10 ∧ 10 < pad 10 ∧
    pad 9 < 11 ∧ 11 < pad 10 := by
  decide

end Theorem56
