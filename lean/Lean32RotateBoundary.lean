/- Rotate-left-by-one boundary (lean-32).

    Opinion first: agi-lab #2126 (leader
    permission #2122, owner explicitly approved
    clone work/push despite flags 2026-12-30).
    No local build/lint/test, CI only.
    Continues the list-operation boundary
    series (removeFirst lean-30, insertAt
    lean-31): rotate moves the head to the
    end and shifts every other element one
    place earlier, dropping nothing and
    inventing nothing. Distinct from
    insertAt, which adds one element, from
    removeFirst, which drops one occurrence,
    and from reverse, which flips the whole
    order: here exactly one position changes
    hands, from front to back.

    Results, for own rotate/append/mem/len
    from scratch over List Nat:
      - the empty list and every singleton
        are fixed points, and a cons rotates
        to its tail followed by its head;
      - appending adds lengths exactly, and
        membership in an append is membership
        in either side, nothing more;
      - rotation preserves length exactly:
        no element is gained or lost;
      - membership is preserved both ways:
        every original member survives, and
        every output member was already an
        original member, so the member set
        is unchanged even though order moves;
      - rotating a two-element list twice
        returns it, so on pairs rotation is
        its own inverse;
      - boundary collapse: equal copies are
        indistinguishable, so rotate [1, 1]
        is [1, 1] and the output cannot
        certify that a move happened at all,
        while rotate [1, 2] is not [1, 2], so
        fixedness is a property of the values,
        not of rotation itself. Likewise the
        empty and singleton fixed points mean
        a fixed output cannot certify length.

    Scope lock only: this proves nothing about token
    correctness, Bangla/English data, any
    model stage, representability or advantage.
    Rotation is a standard prior technique; no novelty
    is claimed. Core Lean only (no Mathlib, no sorry).
    Condition 8: rotate, append, mem and len are defined
    here from scratch, no prior mechanism adopted. -/

/- Own membership proposition. -/
def lean32Mem (y : Nat) : List Nat -> Prop
  | [] => False
  | x :: xs => y = x ∨ lean32Mem y xs

/- Own length. -/
def lean32Len : List Nat -> Nat
  | [] => 0
  | _ :: xs => lean32Len xs + 1

/- Own append. -/
def lean32Append : List Nat -> List Nat -> List Nat
  | [], ys => ys
  | x :: xs, ys => x :: lean32Append xs ys

/- Own rotate-left-by-one: the head moves to
    the end, the tail shifts earlier. -/
def lean32Rotate : List Nat -> List Nat
  | [] => []
  | x :: xs => lean32Append xs [x]

/- The empty list is a fixed point. -/
theorem lean32RotateNil :
    lean32Rotate [] = [] := rfl

/- Every singleton is a fixed point: its only
    element is both head and tail end. -/
theorem lean32RotateSingleton (x : Nat) :
    lean32Rotate [x] = [x] := rfl

/- A cons rotates to its tail followed by its
    head. -/
theorem lean32RotateCons (x : Nat)
    (xs : List Nat) :
    lean32Rotate (x :: xs)
      = lean32Append xs [x] := rfl

/- Appending the empty list on the right
    changes nothing. -/
theorem lean32AppendNil (xs : List Nat) :
    lean32Append xs [] = xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    simp only [lean32Append]
    rw [ih]

/- Appending adds lengths exactly. -/
theorem lean32LenAppend (xs ys : List Nat) :
    lean32Len (lean32Append xs ys)
      = lean32Len xs + lean32Len ys := by
  induction xs with
  | nil => simp [lean32Append, lean32Len]
  | cons x xs ih =>
    simp only [lean32Append, lean32Len]
    rw [ih]
    omega

/- Membership in an append is membership in
    either side: append invents no member. -/
theorem lean32MemAppend (y : Nat)
    (xs ys : List Nat) :
    lean32Mem y (lean32Append xs ys)
      ↔ lean32Mem y xs ∨ lean32Mem y ys := by
  induction xs with
  | nil =>
    simp only [lean32Append, lean32Mem]
    constructor
    · intro hy; exact Or.inr hy
    · intro hy
      cases hy with
      | inl hy => exact False.elim hy
      | inr hy => exact hy
  | cons x xs ih =>
    simp only [lean32Append, lean32Mem]
    constructor
    · intro hy
      cases hy with
      | inl hy => exact Or.inl (Or.inl hy)
      | inr hy =>
        cases ih.mp hy with
        | inl h => exact Or.inl (Or.inr h)
        | inr h => exact Or.inr h
    · intro hy
      cases hy with
      | inl hy =>
        cases hy with
        | inl hy => exact Or.inl hy
        | inr hy => exact Or.inr (ih.mpr (Or.inl hy))
      | inr hy => exact Or.inr (ih.mpr (Or.inr hy))

/- Rotation preserves length exactly: one
    element moves, none is gained or lost. -/
theorem lean32LenRotate (xs : List Nat) :
    lean32Len (lean32Rotate xs) = lean32Len xs := by
  cases xs with
  | nil => rfl
  | cons x xs =>
    rw [lean32RotateCons, lean32LenAppend]
    simp [lean32Len]

/- Membership is preserved both ways: the
    member set is unchanged by rotation. -/
theorem lean32MemRotate (y : Nat)
    (xs : List Nat) :
    lean32Mem y (lean32Rotate xs)
      ↔ lean32Mem y xs := by
  cases xs with
  | nil =>
    simp only [lean32Rotate, lean32Mem]
  | cons x xs =>
    rw [lean32RotateCons]
    constructor
    · intro hy
      cases (lean32MemAppend y xs [x]).mp hy with
      | inl h => exact Or.inr h
      | inr h =>
        cases h with
        | inl h => exact Or.inl h
        | inr h => exact False.elim h
    · intro hy
      apply (lean32MemAppend y xs [x]).mpr
      cases hy with
      | inl hy => exact Or.inr (Or.inl hy)
      | inr hy => exact Or.inl hy

/- Every original member survives rotation. -/
theorem lean32MemPreserved (y : Nat)
    (xs : List Nat) :
    lean32Mem y xs
      -> lean32Mem y (lean32Rotate xs) :=
  fun hy => (lean32MemRotate y xs).mpr hy

/- Every output member was already present:
    rotation invents nothing. -/
theorem lean32MemFromRotate (y : Nat)
    (xs : List Nat) :
    lean32Mem y (lean32Rotate xs)
      -> lean32Mem y xs :=
  fun hy => (lean32MemRotate y xs).mp hy

/- On a pair, rotating twice returns the
    original list. -/
theorem lean32RotateTwicePair (a b : Nat) :
    lean32Rotate (lean32Rotate [a, b]) = [a, b] :=
  rfl

/- Boundary: equal copies hide the move.
    Rotating [1, 1] gives [1, 1], so the
    output cannot certify a move happened,
    while rotating [1, 2] moves it, so
    fixedness depends on the values. -/
theorem lean32EqualCopiesHideMove :
    lean32Rotate [1, 1] = [1, 1]
      ∧ lean32Rotate [1, 2] ≠ [1, 2] := by
  decide

/- Boundary: a fixed output cannot certify
    length, since both the empty list and a
    singleton are fixed points. -/
theorem lean32FixedOutputNoLength :
    lean32Rotate [] = []
      ∧ lean32Rotate [7] = [7]
      ∧ lean32Len ([] : List Nat)
        ≠ lean32Len [7] := by
  decide
