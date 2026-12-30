/- Partition boundary (lean-26).

    Opinion first: agi-lab #1899 (leader permission
    #1894, owner approved clone work/push despite
    flags 2026-12-30). No local build/lint/test, CI
    only. Continues lean-25 takeWhile/dropWhile:
    that split stops at the first failure and each
    half alone loses the other; partition instead
    scans the whole list and keeps every entry in
    exactly one half. Distinct from lean-15 filter,
    which discards failing entries entirely, and
    from lean-23 all/any, which keeps no entries.

    Results, for own partition halves/mem/len from
    scratch over a Bool predicate p on List Nat:
      - the two half lengths sum to the input
        length, so no entry is dropped or doubled;
      - every member of the yes half passes p and
        every member of the no half fails p;
      - membership is preserved exactly: y is in
        the input iff y is in the yes half or the
        no half;
      - neither half is longer than the input;
      - boundary collapse: partition loses the
        interleaving of passing and failing entries
        ([1, 2] and [2, 1] both give ([1], [2])
        under x == 1), so the input order across
        the halves cannot be recovered, while order
        within each half is kept ([2, 1, 2, 1] gives
        ([1, 1], [2, 2])).

    Scope lock only: this proves nothing about token
    correctness, Bangla/English data, any model
    stage, representability or advantage. Partition
    is a standard prior technique; no novelty is
    claimed. Core Lean only (no Mathlib, no sorry).
    Condition 8: partition halves, mem and len are
    defined here from scratch, no prior mechanism
    adopted. -/

/- Own yes half: entries passing p, in order. -/
def lean26PartYes (p : Nat -> Bool) :
    List Nat -> List Nat
  | [] => []
  | x :: xs =>
    if p x then x :: lean26PartYes p xs
    else lean26PartYes p xs

/- Own no half: entries failing p, in order. -/
def lean26PartNo (p : Nat -> Bool) :
    List Nat -> List Nat
  | [] => []
  | x :: xs =>
    if p x then lean26PartNo p xs
    else x :: lean26PartNo p xs

/- Own partition: the pair of both halves. -/
def lean26Partition (p : Nat -> Bool)
    (xs : List Nat) : List Nat × List Nat :=
  (lean26PartYes p xs, lean26PartNo p xs)

/- Own membership: y occurs at the head, or in the
    rest. -/
def lean26Mem (y : Nat) : List Nat -> Prop
  | [] => False
  | x :: xs => y = x ∨ lean26Mem y xs

/- Own length. -/
def lean26Len : List Nat -> Nat
  | [] => 0
  | _ :: xs => lean26Len xs + 1

theorem lean26PartitionNil (p : Nat -> Bool) :
    lean26Partition p [] = ([], []) := rfl

/- No entry dropped or doubled: half lengths sum
    to the input length. -/
theorem lean26LenSum (p : Nat -> Bool)
    (xs : List Nat) :
    lean26Len (lean26PartYes p xs)
        + lean26Len (lean26PartNo p xs)
      = lean26Len xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    cases hp : p x <;>
      simp [lean26PartYes, lean26PartNo,
        lean26Len, hp] <;> omega

/- Every member of the yes half passes. -/
theorem lean26YesAllPass (p : Nat -> Bool)
    (xs : List Nat) :
    ∀ y : Nat, lean26Mem y (lean26PartYes p xs)
      -> p y = true := by
  induction xs with
  | nil =>
    intro y hy
    exact False.elim hy
  | cons x xs ih =>
    intro y hy
    cases hp : p x with
    | true =>
      simp only [lean26PartYes, hp, if_true] at hy
      cases hy with
      | inl hy =>
        rw [hy]
        exact hp
      | inr hy =>
        exact ih y hy
    | false =>
      simp only [lean26PartYes, hp, if_false] at hy
      exact ih y hy

/- Every member of the no half fails. -/
theorem lean26NoAllFail (p : Nat -> Bool)
    (xs : List Nat) :
    ∀ y : Nat, lean26Mem y (lean26PartNo p xs)
      -> p y = false := by
  induction xs with
  | nil =>
    intro y hy
    exact False.elim hy
  | cons x xs ih =>
    intro y hy
    cases hp : p x with
    | true =>
      simp only [lean26PartNo, hp, if_true] at hy
      exact ih y hy
    | false =>
      simp only [lean26PartNo, hp, if_false] at hy
      cases hy with
      | inl hy =>
        rw [hy]
        exact hp
      | inr hy =>
        exact ih y hy

/- Membership in the input lands in a half. -/
theorem lean26MemToHalf (p : Nat -> Bool)
    (xs : List Nat) (y : Nat) :
    lean26Mem y xs
      -> lean26Mem y (lean26PartYes p xs)
        ∨ lean26Mem y (lean26PartNo p xs) := by
  induction xs with
  | nil =>
    intro hy
    exact False.elim hy
  | cons x xs ih =>
    intro hy
    cases hy with
    | inl hy =>
      cases hp : p x with
      | true =>
        left
        simp only [lean26PartYes, hp, if_true,
          lean26Mem]
        exact Or.inl hy
      | false =>
        right
        simp only [lean26PartNo, hp, if_false,
          lean26Mem]
        exact Or.inl hy
    | inr hy =>
      cases ih hy with
      | inl hy =>
        left
        cases hp : p x with
        | true =>
          simp only [lean26PartYes, hp, if_true,
            lean26Mem]
          exact Or.inr hy
        | false =>
          simp only [lean26PartYes, hp, if_false]
          exact hy
      | inr hy =>
        right
        cases hp : p x with
        | true =>
          simp only [lean26PartNo, hp, if_true]
          exact hy
        | false =>
          simp only [lean26PartNo, hp, if_false,
            lean26Mem]
          exact Or.inr hy

/- Membership in a half came from the input. -/
theorem lean26MemFromHalf (p : Nat -> Bool)
    (xs : List Nat) (y : Nat) :
    lean26Mem y (lean26PartYes p xs)
        ∨ lean26Mem y (lean26PartNo p xs)
      -> lean26Mem y xs := by
  induction xs with
  | nil =>
    intro hy
    cases hy with
    | inl hy => exact False.elim hy
    | inr hy => exact False.elim hy
  | cons x xs ih =>
    intro hy
    cases hp : p x with
    | true =>
      cases hy with
      | inl hy =>
        simp only [lean26PartYes, hp, if_true] at hy
        cases hy with
        | inl hy =>
          simp only [lean26Mem]
          exact Or.inl hy
        | inr hy =>
          simp only [lean26Mem]
          exact Or.inr (ih (Or.inl hy))
      | inr hy =>
        simp only [lean26PartNo, hp, if_true] at hy
        simp only [lean26Mem]
        exact Or.inr (ih (Or.inr hy))
    | false =>
      cases hy with
      | inl hy =>
        simp only [lean26PartYes, hp, if_false] at hy
        simp only [lean26Mem]
        exact Or.inr (ih (Or.inl hy))
      | inr hy =>
        simp only [lean26PartNo, hp, if_false] at hy
        cases hy with
        | inl hy =>
          simp only [lean26Mem]
          exact Or.inl hy
        | inr hy =>
          simp only [lean26Mem]
          exact Or.inr (ih (Or.inr hy))

theorem lean26YesLenLe (p : Nat -> Bool)
    (xs : List Nat) :
    lean26Len (lean26PartYes p xs)
      <= lean26Len xs := by
  have h := lean26LenSum p xs
  omega

theorem lean26NoLenLe (p : Nat -> Bool)
    (xs : List Nat) :
    lean26Len (lean26PartNo p xs)
      <= lean26Len xs := by
  have h := lean26LenSum p xs
  omega

/- Boundary: interleaving across halves is lost. -/
theorem lean26LosesInterleaving :
    lean26Partition (fun x => x == 1) [1, 2]
        = lean26Partition (fun x => x == 1) [2, 1]
      ∧ lean26Partition (fun x => x == 1) [2, 1]
        = ([1], [2]) :=
  ⟨rfl, rfl⟩

/- Boundary: order within each half is kept, and
    later passing entries are not hidden (unlike
    takeWhile). -/
theorem lean26KeepsWithinHalfOrder :
    lean26Partition (fun x => x == 1) [2, 1, 2, 1]
      = ([1, 1], [2, 2]) := rfl
