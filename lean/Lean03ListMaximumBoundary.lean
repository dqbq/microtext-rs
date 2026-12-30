/- lean-03: list-maximum certificate boundary for Nat lists.

    Opinion first: agi-lab #1144 (individual, batch forbidden,
    nobody posts for another; leader permission #1138, owner
    approved whole team/everyone pushes and explicitly approved
    clone work/push despite flags 2026-12-30).
    Fresh-clone log checked before writing (head d238e16):
    recent slices cover adjacent-duplicate collapse, blind
    partition, finite Nat sum, contact gate, refcount guard,
    threshold observation and blind eventual constancy. The
    Lean family also has a sorted-pair lo/hi boundary (two
    values only). What is not locked is the plain finite-list
    maximum as a certificate: exactly what it certifies (an
    upper bound attained by a member) and exactly what it
    cannot see (order, duplicates, length, the other entries).
    That matters before any peak-style summary is quoted: a
    maximum is order- and multiplicity-blind by construction,
    so it can never by itself certify order, count, or total.

    Results, listMax = hand-written recursive maximum with
    empty list mapped to 0, Mem/AllLe defined locally:
      1. Every member is at most the maximum.
      2. The maximum is at most b iff every entry is at most
         b (the exact upper-bound characterisation).
      3. Append takes the max of the two maxima; hence block
         order and an adjacent swap are invisible.
      4. A duplicated head and a head/tail zero are invisible.
      5. On a nonempty list the maximum is attained: it is a
         member. The empty list is the boundary exception --
         its conventional 0 need not come from any entry.
      6. Non-determination: equal maxima with different lists,
         lengths and heads ([1,3] vs [3,3] vs [3]).
      7. Packaged boundary combining the above.

    Limits: elementary facts about finite maxima of naturals,
    prior art, no novelty claimed (Condition 8: this adopts no
    prior mechanism as a model mechanism; it is a certificate
    boundary, not a proposed architecture, pooling/attention
    mechanism, optimiser, debt formula, kappa/c_r value,
    representability, model-advantage or AGI claim). Signed/Rat
    lists are out of scope: there the empty-list convention
    and the zero-invisibility statements change, which is
    precisely why the Nat restriction is stated. Whether any
    real stage output is summarised by such a maximum remains
    a separate proof obligation. Core Lean only, no Mathlib,
    no sorry. Definitions restated locally so the file stands
    alone. -/

namespace Lean03ListMax

/-- Hand-written finite maximum over a Nat list; the empty
    list maps to 0 by convention. -/
def listMax : List Nat -> Nat
  | [] => 0
  | x :: xs => max x (listMax xs)

/-- Membership, stated recursively. -/
def Mem (x : Nat) : List Nat -> Prop
  | [] => False
  | y :: ys => x = y ∨ Mem x ys

/-- Every entry is at most b, stated recursively. -/
def AllLe (b : Nat) : List Nat -> Prop
  | [] => True
  | y :: ys => y ≤ b ∧ AllLe b ys

/- (1) Every member is at most the maximum. -/
theorem mem_le_listMax : ∀ (xs : List Nat) (x : Nat),
    Mem x xs -> x ≤ listMax xs := by
  intro xs
  induction xs with
  | nil => intro x h; exact False.elim h
  | cons y ys ih =>
      intro x h
      cases h with
      | inl hxy => simp only [listMax]; omega
      | inr hmem =>
          have hle := ih x hmem
          simp only [listMax]; omega

/- (2) Exact upper-bound characterisation: the maximum is
    at most b iff every entry is at most b. -/
theorem listMax_le_iff : ∀ (xs : List Nat) (b : Nat),
    listMax xs ≤ b ↔ AllLe b xs := by
  intro xs
  induction xs with
  | nil => intro b; simp [listMax, AllLe]
  | cons y ys ih =>
      intro b
      constructor
      · intro h
        have h' : max y (listMax ys) ≤ b := by
          simpa only [listMax] using h
        exact ⟨by omega, (ih b).mp (by omega)⟩
      · rintro ⟨hy, hys⟩
        show listMax (y :: ys) ≤ b
        simp only [listMax]
        have hle : listMax ys ≤ b := (ih b).mpr hys
        omega

/- (3a) Append takes the max of the two maxima. -/
theorem listMax_append : ∀ xs ys : List Nat,
    listMax (xs ++ ys) = max (listMax xs) (listMax ys) := by
  intro xs
  induction xs with
  | nil => intro ys; simp [listMax]
  | cons x xs ih =>
      intro ys
      simp only [List.cons_append, listMax, ih]
      omega

/- (3b) Block order is invisible to the maximum. -/
theorem listMax_append_comm (xs ys : List Nat) :
    listMax (xs ++ ys) = listMax (ys ++ xs) := by
  rw [listMax_append, listMax_append]
  omega

/- (3c) An adjacent swap is invisible to the maximum. -/
theorem listMax_adjacent_swap (a b : Nat) (xs : List Nat) :
    listMax (a :: b :: xs) = listMax (b :: a :: xs) := by
  simp only [listMax]
  omega

/- (4a) A duplicated head is invisible: multiplicity of the
    peak is not certified. -/
theorem listMax_dup_head (a : Nat) (xs : List Nat) :
    listMax (a :: a :: xs) = listMax (a :: xs) := by
  simp only [listMax]
  omega

/- (4b) A head zero is invisible over Nat. -/
theorem listMax_zero_cons (xs : List Nat) :
    listMax (0 :: xs) = listMax xs := by
  simp only [listMax]
  omega

/- (4c) A tail zero is invisible over Nat. -/
theorem listMax_append_zero (xs : List Nat) :
    listMax (xs ++ [0]) = listMax xs := by
  rw [listMax_append]
  simp only [listMax]
  omega

/- (5) Attainment on nonempty lists: the maximum is a
    member. Induction on the tail: if the head dominates
    the tail maximum it is the maximum and is the head;
    otherwise the tail is nonempty in effect (its maximum
    is positive, so the tail cannot be empty) and the
    induction hypothesis supplies the member. Stated with
    an explicit head so nonemptiness is structural. -/
theorem listMax_mem_cons : ∀ (x : Nat) (xs : List Nat),
    Mem (listMax (x :: xs)) (x :: xs) := by
  intro x xs
  induction xs generalizing x with
  | nil =>
      show Mem (listMax [x]) [x]
      simp only [listMax, Mem]
      left
      omega
  | cons y ys ih =>
      by_cases h : y ≤ x ∧ listMax ys ≤ x
      · have hmax : listMax (x :: y :: ys) = x := by
          simp only [listMax]
          omega
        rw [hmax]
        show Mem x (x :: y :: ys)
        simp only [Mem]
        left
        rfl
      · have htail : Mem (listMax (y :: ys)) (y :: ys) := ih y
        have hmax : listMax (x :: y :: ys) = listMax (y :: ys) := by
          simp only [listMax]
          by_cases hx : x ≤ max y (listMax ys)
          · omega
          · exfalso
            apply h
            constructor <;> omega
        rw [hmax]
        show Mem (listMax (y :: ys)) (x :: y :: ys)
        simp only [Mem]
        right
        exact htail

/- (5b) The empty list is the boundary exception: its
    conventional maximum 0 is not a member, because there
    are no members at all. -/
theorem listMax_nil_not_mem :
    ¬ Mem (listMax ([] : List Nat)) ([] : List Nat) := by
  simp [Mem]

/- (6) Non-determination: equal maxima, different lists,
    different lengths, different heads. -/
theorem listMax_not_determining :
    listMax [1, 3] = listMax [3, 3] ∧
    ([1, 3] : List Nat) ≠ [3, 3] ∧
    listMax [3] = listMax [1, 3] ∧
    ([3] : List Nat).length ≠ [1, 3].length := by
  refine ⟨by decide, by decide, by decide, by decide⟩

/- (7) Packaged boundary: members are bounded by the
    maximum, the upper-bound characterisation is exact,
    append/block/adjacent order and duplicated heads are
    invisible, the maximum is attained on nonempty lists,
    and equal maxima determine neither list nor length. -/
theorem list_maximum_boundary :
    (∀ (xs : List Nat) (x : Nat), Mem x xs -> x ≤ listMax xs) ∧
    (∀ (xs : List Nat) (b : Nat),
      listMax xs ≤ b ↔ AllLe b xs) ∧
    (∀ xs ys : List Nat,
      listMax (xs ++ ys) = max (listMax xs) (listMax ys)) ∧
    (∀ xs ys : List Nat,
      listMax (xs ++ ys) = listMax (ys ++ xs)) ∧
    (∀ (a : Nat) (xs : List Nat),
      listMax (a :: a :: xs) = listMax (a :: xs)) ∧
    (∀ (x : Nat) (xs : List Nat),
      Mem (listMax (x :: xs)) (x :: xs)) ∧
    (listMax [1, 3] = listMax [3, 3] ∧
      ([1, 3] : List Nat) ≠ [3, 3]) :=
  ⟨mem_le_listMax, listMax_le_iff, listMax_append,
    listMax_append_comm, listMax_dup_head, listMax_mem_cons,
    ⟨listMax_not_determining.1,
      listMax_not_determining.2.1⟩⟩

#check @mem_le_listMax
#check @listMax_le_iff
#check @listMax_append
#check @listMax_append_comm
#check @listMax_adjacent_swap
#check @listMax_dup_head
#check @listMax_zero_cons
#check @listMax_append_zero
#check @listMax_mem_cons
#check @listMax_nil_not_mem
#check @listMax_not_determining
#check @list_maximum_boundary

end Lean03ListMax
