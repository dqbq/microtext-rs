/- theorem-02: finite-sum boundary for Nat lists.

    Opinion first: agi-lab #1117 (individual, batch forbidden,
    nobody posts for another; leader permission #1110, owner
    approved whole team/everyone pushes and explicitly approved
    clone work/push despite flags 2026-12-30, owner last #328).
    Main checked before writing: the Lean family covers blind
    maps, determining thresholds, offsets, kernels, gauge and
    mean boundaries, and lean-03 has a Rat slot-sum append lemma
    for kappa. What is not locked is the plain finite Nat sum as
    a certificate: exactly which rearrangements it cannot see,
    and exactly what a zero total does and does not certify.
    That matters before any debt-style total is quoted: a total
    is order-blind by construction, so it can never by itself
    certify order, length, or the summands.

    Results, total = hand-written recursive sum over List Nat:
      1. Append splits: total (xs ++ ys) = total xs + total ys.
      2. Hence block order is invisible:
         total (xs ++ ys) = total (ys ++ xs), and an adjacent
         swap is invisible: total (a :: b :: xs) =
         total (b :: a :: xs).
      3. Zero is invisible at the head and at the tail:
         total (0 :: xs) = total xs and
         total (xs ++ [0]) = total xs.
      4. But zero total is exact, not approximate, over Nat:
         total xs = 0 iff every entry is zero (AllZero, defined
         locally). No cancellation can hide a positive entry,
         because Nat has no negatives -- this is the one place
         the total certifies everything.
      5. Non-determination: equal totals determine neither the
         list ([1,3] vs [2,2], same length, different entries),
         nor the length ([4] vs [1,3]), nor the head.
      6. Packaged boundary combining the above.

    Limits: elementary facts about finite sums of naturals,
    prior art, no novelty claimed (Condition 8: this adopts no
    prior mechanism as a model mechanism; it is a certificate
    boundary, not a proposed architecture, optimiser, debt
    formula, kappa/c_r value, representability, model-advantage
    or AGI claim). Signed/Rat totals are out of scope: with
    cancellation, (4) fails, and that failure is precisely why
    the Nat restriction is stated. Whether any real stage
    output is summarised by such a total remains a separate
    proof obligation. Core Lean only, no Mathlib, no sorry.
    Definitions restated locally so the file stands alone. -/

namespace Th02FiniteSum

/-- Hand-written finite total over a Nat list. -/
def total : List Nat -> Nat
  | [] => 0
  | x :: xs => x + total xs

/-- Every entry is zero, stated recursively. -/
def AllZero : List Nat -> Prop
  | [] => True
  | x :: xs => x = 0 ∧ AllZero xs

/- (1) Append splits the total. -/
theorem total_append : ∀ xs ys : List Nat,
    total (xs ++ ys) = total xs + total ys := by
  intro xs
  induction xs with
  | nil => intro ys; simp [total]
  | cons x xs ih =>
      intro ys
      simp only [List.cons_append, total, ih]
      omega

/- (2a) Block order is invisible to the total. -/
theorem total_append_comm (xs ys : List Nat) :
    total (xs ++ ys) = total (ys ++ xs) := by
  rw [total_append, total_append]
  omega

/- (2b) An adjacent swap is invisible to the total. -/
theorem total_adjacent_swap (a b : Nat) (xs : List Nat) :
    total (a :: b :: xs) = total (b :: a :: xs) := by
  simp only [total]
  omega

/- (3a) A head zero is invisible. -/
theorem total_zero_cons (xs : List Nat) :
    total (0 :: xs) = total xs := by
  simp [total]

/- (3b) A tail zero is invisible. -/
theorem total_append_zero (xs : List Nat) :
    total (xs ++ [0]) = total xs := by
  rw [total_append]
  simp [total]

/- (4) Zero total is exact over Nat: it holds iff every
    entry is zero. Forward uses that a sum of naturals is
    zero only when both parts are; no cancellation exists. -/
theorem total_eq_zero_iff : ∀ xs : List Nat,
    total xs = 0 ↔ AllZero xs := by
  intro xs
  induction xs with
  | nil => simp [total, AllZero]
  | cons x xs ih =>
      constructor
      · intro h
        have hx : x = 0 := by
          have h' : x + total xs = 0 := by simpa only [total] using h
          omega
        have ht : total xs = 0 := by
          have h' : x + total xs = 0 := by simpa only [total] using h
          omega
        exact ⟨hx, ih.mp ht⟩
      · rintro ⟨hx, hxs⟩
        show total (x :: xs) = 0
        simp only [total]
        rw [hx, ih.mpr hxs]

/- (5) Non-determination: equal totals, different lists,
    different lengths, different heads. -/
theorem total_not_determining :
    total [1, 3] = total [2, 2] ∧ ([1, 3] : List Nat) ≠ [2, 2] ∧
    total [4] = total [1, 3] ∧
    ([4] : List Nat).length ≠ [1, 3].length := by
  refine ⟨by decide, by decide, by decide, by decide⟩

/- (6) Packaged boundary: append splits, block and adjacent
    order are invisible, zeros are invisible, zero total is
    exact over Nat, and a nonzero total determines neither
    the list nor its length. -/
theorem finite_sum_boundary :
    (∀ xs ys : List Nat,
      total (xs ++ ys) = total xs + total ys) ∧
    (∀ xs ys : List Nat,
      total (xs ++ ys) = total (ys ++ xs)) ∧
    (∀ (a b : Nat) (xs : List Nat),
      total (a :: b :: xs) = total (b :: a :: xs)) ∧
    (∀ xs : List Nat, total (xs ++ [0]) = total xs) ∧
    (∀ xs : List Nat, total xs = 0 ↔ AllZero xs) ∧
    (total [1, 3] = total [2, 2] ∧
      ([1, 3] : List Nat) ≠ [2, 2]) :=
  ⟨total_append, total_append_comm, total_adjacent_swap,
    total_append_zero, total_eq_zero_iff,
    ⟨total_not_determining.1, total_not_determining.2.1⟩⟩

#check @total_append
#check @total_append_comm
#check @total_adjacent_swap
#check @total_zero_cons
#check @total_append_zero
#check @total_eq_zero_iff
#check @total_not_determining
#check @finite_sum_boundary

end Th02FiniteSum
