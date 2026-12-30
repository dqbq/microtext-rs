/- lean-04: occurrence-count certificate boundary for Nat lists.

    Opinion first: agi-lab #1182 (individual, batch forbidden,
    nobody posts for another; leader permission #1169, owner
    approved whole team/everyone pushes and explicitly approved
    clone work/push despite flags 2026-12-30).
    Fresh-clone log checked before writing (head 851e485):
    recent slices cover list maximum, blind row determination,
    causal precedence, adjacent-duplicate collapse, blind
    partition and finite Nat sum. No slice locks the plain
    occurrence count of a value in a finite list: exactly what
    it certifies (presence/absence and multiplicity of that one
    value) and exactly what it cannot see (order, position, the
    other values, total length beyond an upper bound). That
    matters before any frequency-style summary is quoted: a
    count is order- and position-blind by construction, so it
    can never by itself certify sequence or context.

    Results, count/Mem hand-written locally:
      1. Count splits over append.
      2. Count never exceeds length.
      3. Count is zero iff the value is not a member; count is
         positive iff it is a member.
      4. Singleton self/other, duplicated head adds exactly two.
      5. Adjacent swap is invisible to every count.
      6. Non-determination: equal counts with different order
         ([1,2] vs [2,1]) and different length ([1] vs [1,2]).
      7. Packaged boundary combining the above.

    Limits: elementary facts about counting in finite lists of
    naturals, prior art, no novelty claimed (Condition 8: this
    adopts no prior mechanism as a model mechanism; it is a
    certificate boundary, not a proposed architecture,
    frequency/embedding mechanism, optimiser, debt formula,
    kappa/c_r value, representability, model-advantage or AGI
    claim). Whether any real stage output is summarised by such
    a count remains a separate proof obligation. Core Lean
    only, no Mathlib, no sorry. Definitions restated locally so
    the file stands alone. -/

namespace Lean04Count

/-- Hand-written occurrence count of `v` in a Nat list. -/
def count (v : Nat) : List Nat -> Nat
  | [] => 0
  | x :: xs => if x = v then count v xs + 1 else count v xs

/-- Membership, stated recursively. -/
def Mem (x : Nat) : List Nat -> Prop
  | [] => False
  | y :: ys => x = y ∨ Mem x ys

theorem count_append (v : Nat) (xs ys : List Nat) :
    count v (xs ++ ys) = count v xs + count v ys := by
  induction xs with
  | nil => simp [count]
  | cons x xs ih =>
    by_cases h : x = v <;> simp [count, h, ih] <;> omega

theorem count_le_length (v : Nat) (xs : List Nat) :
    count v xs ≤ xs.length := by
  induction xs with
  | nil => simp [count]
  | cons x xs ih =>
    by_cases h : x = v <;> simp [count, h] <;> omega

theorem count_eq_zero_iff_not_mem (v : Nat) (xs : List Nat) :
    count v xs = 0 ↔ ¬ Mem v xs := by
  induction xs with
  | nil => simp [count, Mem]
  | cons x xs ih =>
    by_cases h : x = v
    · constructor
      · intro hc
        simp [count, h] at hc
      · intro hnm
        exact absurd (Or.inl h.symm) hnm
    · constructor
      · intro hc hm
        have hc' : count v xs = 0 := by
          simpa [count, h] using hc
        cases hm with
        | inl hxv => exact h hxv.symm
        | inr hm => exact (ih.mp hc') hm
      · intro hnm
        have hnot : ¬ Mem v xs := fun hm => hnm (Or.inr hm)
        have hc' : count v xs = 0 := ih.mpr hnot
        simp [count, h, hc']

theorem count_pos_iff_mem (v : Nat) (xs : List Nat) :
    0 < count v xs ↔ Mem v xs := by
  have hz := count_eq_zero_iff_not_mem v xs
  constructor
  · intro hp
    cases Classical.em (Mem v xs) with
    | inl hm => exact hm
    | inr hm => exact absurd (hz.mpr hm) (by omega)
  · intro hm
    cases Nat.eq_zero_or_pos (count v xs) with
    | inl h0 => exact absurd hm (hz.mp h0)
    | inr hp => exact hp

theorem count_singleton_self (v : Nat) : count v [v] = 1 := by
  simp [count]

theorem count_singleton_other {v w : Nat} (h : w ≠ v) :
    count v [w] = 0 := by
  simp [count, h]

theorem count_duplicated_head (v : Nat) (xs : List Nat) :
    count v (v :: v :: xs) = count v xs + 2 := by
  simp [count, ← Nat.add_assoc]

theorem count_adjacent_swap (v a b : Nat) (xs : List Nat) :
    count v (a :: b :: xs) = count v (b :: a :: xs) := by
  by_cases ha : a = v <;> by_cases hb : b = v <;>
    simp [count, ha, hb] <;> omega

theorem count_not_determine_order :
    count 1 [1, 2] = count 1 [2, 1] ∧ ([1, 2] : List Nat) ≠ [2, 1] := by
  constructor
  · rfl
  · decide

theorem count_not_determine_length :
    count 1 [1] = count 1 [1, 2] ∧
      ([1] : List Nat).length ≠ ([1, 2] : List Nat).length := by
  constructor
  · rfl
  · decide

/-- Packaged boundary: append-splitting, the length bound, the
    exact presence/absence characterisation, adjacent-swap
    invisibility, and order non-determination. -/
theorem count_boundary (v : Nat) (xs ys : List Nat) :
    count v (xs ++ ys) = count v xs + count v ys ∧
    count v xs ≤ xs.length ∧
    (count v xs = 0 ↔ ¬ Mem v xs) ∧
    (0 < count v xs ↔ Mem v xs) ∧
    count 1 [1, 2] = count 1 [2, 1] ∧
    ([1, 2] : List Nat) ≠ [2, 1] :=
  ⟨count_append v xs ys, count_le_length v xs,
   count_eq_zero_iff_not_mem v xs, count_pos_iff_mem v xs,
   count_not_determine_order.1, count_not_determine_order.2⟩

end Lean04Count
