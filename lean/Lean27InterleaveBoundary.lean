/- Interleave boundary (lean-27).

    Opinion first: agi-lab #1935 (leader permission
    #1925, owner approved clone work/push despite
    flags 2026-12-30), corrected in-room after the
    collision check: zip is already lean-17 and
    flatten is lean-18, so neither is redone here.
    No local build/lint/test, CI only. Continues
    lean-26 partition: partition splits one list
    into halves and loses the interleaving across
    them; interleave is the merging counterpart,
    alternating entries from two lists, and it
    loses the split point instead. Distinct from
    lean-17 zip, which truncates to the shorter
    list and drops the longer tail, and from
    lean-18 concat/flatten, which concatenates
    whole inner lists rather than alternating.

    Results, for own interleave/mem/len from
    scratch over List Nat:
      - interleave [] ys = ys and
        interleave xs [] = xs, so an empty side
        contributes nothing and hides nothing;
      - the interleaved length is exactly the sum
        of both lengths, so no entry is dropped
        or doubled (unlike zip truncation);
      - each side length is at most the
        interleaved length;
      - membership is preserved exactly: y is in
        the interleave iff y is in the left list
        or in the right list;
      - when both sides are nonempty the first
        two entries are the two heads, left first;
      - boundary collapse: interleave loses the
        split point ([1, 3] with [2] and [1] with
        [2, 3] both give [1, 2, 3] although the
        left lists differ), and the output alone
        cannot certify which side an entry came
        from ([] with [1] and [1] with [] both
        give [1]).

    Scope lock only: this proves nothing about
    token correctness, Bangla/English data, any
    model stage, representability or advantage.
    Interleave is a standard prior technique; no
    novelty is claimed. Core Lean only (no
    Mathlib, no sorry). Condition 8: interleave,
    mem and len are defined here from scratch, no
    prior mechanism adopted. -/

/- Own interleave: alternate heads, left first;
    when one side runs out, the rest of the other
    side follows whole. -/
def lean27Interleave : List Nat -> List Nat ->
    List Nat
  | [], ys => ys
  | xs, [] => xs
  | x :: xs, y :: ys =>
    x :: y :: lean27Interleave xs ys

/- Own membership: y occurs at the head, or in
    the rest. -/
def lean27Mem (y : Nat) : List Nat -> Prop
  | [] => False
  | x :: xs => y = x ∨ lean27Mem y xs

/- Own length. -/
def lean27Len : List Nat -> Nat
  | [] => 0
  | _ :: xs => lean27Len xs + 1

/- Empty left side: the right list passes
    through whole. -/
theorem lean27InterleaveNilLeft (ys : List Nat) :
    lean27Interleave [] ys = ys := by
  cases ys with
  | nil => rfl
  | cons y ys => rfl

/- Empty right side: the left list passes
    through whole. -/
theorem lean27InterleaveNilRight (xs : List Nat) :
    lean27Interleave xs [] = xs := by
  cases xs with
  | nil => rfl
  | cons x xs => rfl

/- Both heads lead, left first, when both sides
    are nonempty. -/
theorem lean27InterleaveHeads (x y : Nat)
    (xs ys : List Nat) :
    lean27Interleave (x :: xs) (y :: ys)
      = x :: y :: lean27Interleave xs ys := rfl

/- No entry dropped or doubled: the interleaved
    length is exactly the sum of both lengths. -/
theorem lean27LenInterleave (xs ys : List Nat) :
    lean27Len (lean27Interleave xs ys)
      = lean27Len xs + lean27Len ys := by
  induction xs generalizing ys with
  | nil =>
    rw [lean27InterleaveNilLeft]
    simp [lean27Len]
  | cons x xs ih =>
    cases ys with
    | nil =>
      rw [lean27InterleaveNilRight]
      simp [lean27Len]
    | cons y ys =>
      show lean27Len
          (x :: y :: lean27Interleave xs ys)
        = lean27Len (x :: xs)
          + lean27Len (y :: ys)
      simp only [lean27Len]
      have h := ih ys
      omega

/- The left side is no longer than the
    interleave. -/
theorem lean27LeftLenLe (xs ys : List Nat) :
    lean27Len xs
      <= lean27Len (lean27Interleave xs ys) := by
  have h := lean27LenInterleave xs ys
  omega

/- The right side is no longer than the
    interleave. -/
theorem lean27RightLenLe (xs ys : List Nat) :
    lean27Len ys
      <= lean27Len (lean27Interleave xs ys) := by
  have h := lean27LenInterleave xs ys
  omega

/- Interleaving a list with itself exactly
    doubles its length. -/
theorem lean27LenInterleaveSelf (xs : List Nat) :
    lean27Len (lean27Interleave xs xs)
      = 2 * lean27Len xs := by
  have h := lean27LenInterleave xs xs
  omega

/- Membership in a side lands in the
    interleave. -/
theorem lean27MemToInterleave (xs ys : List Nat)
    (y : Nat) :
    lean27Mem y xs ∨ lean27Mem y ys
      -> lean27Mem y (lean27Interleave xs ys) := by
  induction xs generalizing ys with
  | nil =>
    intro hy
    rw [lean27InterleaveNilLeft]
    cases hy with
    | inl hy => exact False.elim hy
    | inr hy => exact hy
  | cons x xs ih =>
    intro hy
    cases ys with
    | nil =>
      rw [lean27InterleaveNilRight]
      cases hy with
      | inl hy => exact hy
      | inr hy => exact False.elim hy
    | cons z ys =>
      show y = x ∨ y = z
        ∨ lean27Mem y (lean27Interleave xs ys)
      cases hy with
      | inl hy =>
        cases hy with
        | inl hy => exact Or.inl hy
        | inr hy =>
          exact Or.inr (Or.inr
            (ih ys (Or.inl hy)))
      | inr hy =>
        cases hy with
        | inl hy => exact Or.inr (Or.inl hy)
        | inr hy =>
          exact Or.inr (Or.inr
            (ih ys (Or.inr hy)))

/- Membership in the interleave came from a
    side. -/
theorem lean27MemFromInterleave (xs ys : List Nat)
    (y : Nat) :
    lean27Mem y (lean27Interleave xs ys)
      -> lean27Mem y xs ∨ lean27Mem y ys := by
  induction xs generalizing ys with
  | nil =>
    intro hy
    rw [lean27InterleaveNilLeft] at hy
    exact Or.inr hy
  | cons x xs ih =>
    intro hy
    cases ys with
    | nil =>
      rw [lean27InterleaveNilRight] at hy
      exact Or.inl hy
    | cons z ys =>
      have hy' : y = x ∨ y = z
          ∨ lean27Mem y
            (lean27Interleave xs ys) := hy
      cases hy' with
      | inl hy =>
        exact Or.inl (Or.inl hy)
      | inr hy =>
        cases hy with
        | inl hy =>
          exact Or.inr (Or.inl hy)
        | inr hy =>
          cases ih ys hy with
          | inl hy =>
            exact Or.inl (Or.inr hy)
          | inr hy =>
            exact Or.inr (Or.inr hy)

/- Boundary: the split point is lost. Two
    different left lists, with different right
    lists, interleave to the same output, so the
    boundary between the sides cannot be
    recovered from the output alone. -/
theorem lean27LosesSplitPoint :
    lean27Interleave [1, 3] [2] = [1, 2, 3]
      ∧ lean27Interleave [1] [2, 3] = [1, 2, 3]
      ∧ ([1, 3] : List Nat) ≠ [1] :=
  ⟨rfl, rfl, by decide⟩

/- Boundary: the output alone cannot certify
    which side an entry came from. -/
theorem lean27SideNotCertified :
    lean27Interleave [] [1]
        = lean27Interleave [1] []
      ∧ lean27Interleave [1] [] = [1] :=
  ⟨rfl, rfl⟩

/- Boundary contrast with zip truncation
    (lean-17): a longer side keeps its tail
    whole instead of dropping it. -/
theorem lean27KeepsLongerTail :
    lean27Interleave [1, 2, 3] [10]
      = [1, 10, 2, 3] := rfl
