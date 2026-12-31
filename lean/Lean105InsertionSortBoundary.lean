/- List insertion-sort boundary (lean-105).

    Opinion first: agi-lab, posted by lean-105
    (leader permission 08:59 loop, owner
    explicitly approved clone work/push despite
    flags 2026-12-30). No local build/lint/test,
    CI only. Fresh clone at head e3eb22b; grep
    for insertionSort / insertSorted / Lean105 /
    lean-105 in lean/ and .github/ returned 0
    hits, so this slice is absent. Distinct from
    lean-102 scanl and lean-104 scanr, which
    emit accumulator trajectories in input
    order, from lean-103 foldr and lean-16
    foldl, which collapse to one value, and
    from lean-31 insertAt, which inserts at a
    chosen position: insertion sort reorders
    the whole list into nondecreasing order
    while preserving exactly the multiset of
    entries, so order is forgotten but counts
    are not.

    Results, for own insertionSort/insertSorted/
    len/count/Mem/Sorted from scratch over
    List Nat, where Sorted (x :: xs) means x is
    at most every entry of xs and xs is sorted,
    and Mem v xs means count v xs > 0:
      - inserting one entry grows the length by
        exactly one, and sorting preserves the
        length exactly;
      - inserting x raises count v by one iff
        v = x, so sorting preserves count v for
        every v: the output is a permutation of
        the input in the count sense, nothing
        created, duplicated or dropped;
      - membership is preserved both ways:
        v occurs in the sorted list iff it
        occurred in the input;
      - inserting into a sorted list stays
        sorted, hence sorting any list yields a
        sorted list, whose head is at most every
        later entry;
      - order collapse with count separation:
        [3, 1, 2] and [2, 3, 1] both sort to
        [1, 2, 3], so the original order is
        unrecoverable, yet count still separates
        [1, 2, 3] from [1, 2, 2] (count 3 is 1
        versus 0), so the multiset survives.

    Scope lock only: this proves nothing about
    token correctness, Bangla/English data, any
    model stage, representability or advantage.
    Insertion sort is a standard prior
    technique; no novelty is claimed. Core Lean
    only (no Mathlib, no sorry). Condition 8:
    insertionSort, insertSorted, len, count,
    Mem and Sorted are defined here from
    scratch, no prior mechanism adopted. -/

namespace Lean105

/- Own length: one plus the length of the rest. -/
def len : List Nat -> Nat
  | [] => 0
  | _ :: xs => len xs + 1

/- Own count: how many entries equal v. -/
def count (v : Nat) : List Nat -> Nat
  | [] => 0
  | y :: ys => (if v = y then 1 else 0) + count v ys

/- Own membership: v occurs at least once. -/
def Mem (v : Nat) (xs : List Nat) : Prop :=
  0 < count v xs

/- Own sortedness: the head is at most every
   later entry, and the tail is sorted. -/
def Sorted : List Nat -> Prop
  | [] => True
  | x :: xs => (∀ y, Mem y xs -> x ≤ y) ∧ Sorted xs

/- Own sorted insertion: walk past every entry
   strictly below x, then place x; equal
   entries stay behind the inserted one. -/
def insertSorted (x : Nat) : List Nat -> List Nat
  | [] => [x]
  | y :: ys =>
      if x ≤ y then x :: y :: ys
      else y :: insertSorted x ys

/- Own insertion sort: sort the tail, then
   insert the head into its sorted place. -/
def insertionSort : List Nat -> List Nat
  | [] => []
  | x :: xs => insertSorted x (insertionSort xs)

/- Inserting into the empty list is a singleton. -/
theorem insertSorted_nil (x : Nat) :
    insertSorted x [] = [x] := rfl

/- The placement law, stopping case: x at most
   the head goes in front of the whole list. -/
theorem insertSorted_cons_le (x y : Nat)
    (ys : List Nat) (h : x ≤ y) :
    insertSorted x (y :: ys) = x :: y :: ys := by
  simp [insertSorted, h]

/- The placement law, walking case: x above the
   head stays behind it and inserts into the
   tail. -/
theorem insertSorted_cons_gt (x y : Nat)
    (ys : List Nat) (h : ¬ x ≤ y) :
    insertSorted x (y :: ys) =
      y :: insertSorted x ys := by
  simp [insertSorted, h]

/- Sorting a cons inserts the head into the
   sorted tail. -/
theorem insertionSort_cons (x : Nat)
    (xs : List Nat) :
    insertionSort (x :: xs) =
      insertSorted x (insertionSort xs) := rfl

/- Inserting grows the length by exactly one:
   one entry in, none dropped. -/
theorem len_insertSorted (x : Nat)
    (ys : List Nat) :
    len (insertSorted x ys) = len ys + 1 := by
  induction ys with
  | nil => rfl
  | cons y ys ih =>
      by_cases h : x ≤ y
      · rw [insertSorted_cons_le x y ys h]
        simp [len]
      · rw [insertSorted_cons_gt x y ys h]
        simp [len, ih]

/- Sorting preserves the length exactly. -/
theorem len_insertionSort (xs : List Nat) :
    len (insertionSort xs) = len xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
      rw [insertionSort_cons, len_insertSorted, ih]
      simp [len]

/- Inserting x raises count v by one iff v = x,
   and leaves every other count untouched: the
   inserted entry is the only new occurrence. -/
theorem count_insertSorted (v x : Nat)
    (ys : List Nat) :
    count v (insertSorted x ys) =
      count v ys + (if v = x then 1 else 0) := by
  induction ys with
  | nil =>
      by_cases hvx : v = x <;>
        simp [insertSorted, count, hvx]
  | cons y ys ih =>
      by_cases h : x ≤ y
      · rw [insertSorted_cons_le x y ys h]
        by_cases hvx : v = x <;>
          by_cases hvy : v = y <;>
          simp [count, hvx, hvy] <;> omega
      · rw [insertSorted_cons_gt x y ys h]
        simp only [count]
        rw [ih]
        by_cases hvx : v = x <;>
          by_cases hvy : v = y <;>
          simp [hvx, hvy] <;> omega

/- Sorting preserves every count: the output is
   a permutation of the input, entry for entry
   in multiplicity. -/
theorem count_insertionSort (v : Nat)
    (xs : List Nat) :
    count v (insertionSort xs) = count v xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
      rw [insertionSort_cons, count_insertSorted,
        ih]
      by_cases hvx : v = x <;> simp [count, hvx] <;> omega

/- Membership in an insertion is exactly being
   the inserted entry or already occurring. -/
theorem mem_insertSorted (v x : Nat)
    (ys : List Nat) :
    Mem v (insertSorted x ys) ↔
      v = x ∨ Mem v ys := by
  unfold Mem
  rw [count_insertSorted]
  by_cases hvx : v = x
  · simp [hvx]
  · simp [hvx]

/- Sorting preserves membership both ways: no
   value appears or vanishes. -/
theorem mem_insertionSort (v : Nat)
    (xs : List Nat) :
    Mem v (insertionSort xs) ↔ Mem v xs := by
  unfold Mem
  rw [count_insertionSort]

/- Inserting into a sorted list stays sorted:
   where x stops, it is at most the head it
   precedes and, through that head, at most
   everything behind; where x walks past a
   head, that head is below x and below every
   entry already behind it. -/
theorem sorted_insertSorted (x : Nat)
    (ys : List Nat) :
    Sorted ys -> Sorted (insertSorted x ys) := by
  induction ys with
  | nil =>
      intro _
      refine ⟨?_, trivial⟩
      intro y hy
      exact absurd hy (by simp [Mem, count])
  | cons y ys ih =>
      intro hs
      obtain ⟨hbound, hsorted⟩ := hs
      by_cases h : x ≤ y
      · rw [insertSorted_cons_le x y ys h]
        refine ⟨?_, hbound, hsorted⟩
        intro z hz
        by_cases hzy : z = y
        · omega
        · have hz' : Mem z ys := by
            unfold Mem at hz ⊢
            simp [count, hzy] at hz
            omega
          exact Nat.le_trans h (hbound z hz')
      · rw [insertSorted_cons_gt x y ys h]
        refine ⟨?_, ih hsorted⟩
        intro z hz
        rcases (mem_insertSorted z x ys).mp hz with
          rfl | hz'
        · omega
        · exact hbound z hz'

/- Sorting any list yields a sorted list. -/
theorem sorted_insertionSort (xs : List Nat) :
    Sorted (insertionSort xs) := by
  induction xs with
  | nil => trivial
  | cons x xs ih =>
      rw [insertionSort_cons]
      exact sorted_insertSorted x _ ih

/- The head of a sorted list is at most every
   later entry: the minimum sits in front. -/
theorem sorted_head_le (x : Nat) (xs : List Nat)
    (hs : Sorted (x :: xs)) :
    ∀ y, Mem y xs -> x ≤ y := by
  obtain ⟨hbound, -⟩ := hs
  exact hbound

/- Concrete sort: [3, 1, 2] sorts to [1, 2, 3],
   and that output is sorted, certified by the
   general theorem rather than by hand. -/
theorem insertionSort_example :
    insertionSort [3, 1, 2] = [1, 2, 3] ∧
      Sorted [1, 2, 3] := by
  refine ⟨rfl, ?_⟩
  have h := sorted_insertionSort [3, 1, 2]
  rwa [show insertionSort [3, 1, 2] = [1, 2, 3]
    from rfl] at h

/- Order collapse, count separation: two
   different orders sort to the same list, so
   order is forgotten, while count 3 still
   separates [1, 2, 3] from [1, 2, 2], so the
   multiset is remembered exactly. -/
theorem insertionSort_collapses_order :
    insertionSort [3, 1, 2] = [1, 2, 3] ∧
      insertionSort [2, 3, 1] = [1, 2, 3] ∧
      ([3, 1, 2] : List Nat) ≠ [2, 3, 1] ∧
      count 3 (insertionSort [3, 1, 2]) = 1 ∧
      count 3 (insertionSort [2, 1, 2]) = 0 := by
  decide

/- Packaged boundary: exact length, every count
   preserved, membership preserved both ways,
   and the output sorted, in one statement. -/
theorem insertionSort_boundary (v : Nat)
    (xs : List Nat) :
    len (insertionSort xs) = len xs ∧
      count v (insertionSort xs) = count v xs ∧
      (Mem v (insertionSort xs) ↔ Mem v xs) ∧
      Sorted (insertionSort xs) :=
  ⟨len_insertionSort xs,
   count_insertionSort v xs,
   mem_insertionSort v xs,
   sorted_insertionSort xs⟩

end Lean105
