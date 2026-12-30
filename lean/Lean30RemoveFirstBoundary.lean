/- Remove-first-occurrence boundary (lean-30).

    Opinion first: agi-lab #2065 (leader
    permission #2042, owner explicitly approved
    clone work/push despite flags 2026-12-30;
    clone flagged, so this landed by the GitHub
    API route). No local build/lint/test, CI
    only. Continues the list-operation boundary
    series (filter lean-15, partition lean-26,
    dedup lean-29): removeFirst drops exactly
    one occurrence of one chosen value, the
    first, and keeps everything else in order.
    Distinct from filter, which drops every
    match of a predicate, and from dedup, which
    keeps the first occurrence of each value
    and drops later repeats of all of them:
    here later repeats of the chosen value
    survive, and no other value is touched.

    Results, for own removeFirst/mem/len from
    scratch over List Nat:
      - empty input passes through, a matching
        head is dropped with the tail kept
        whole, and a mismatching head is kept
        while the search continues in the tail;
      - only the first occurrence goes: a later
        repeat of the chosen value survives
        ([x, y, x] becomes [y, x]);
      - the output is never longer than the
        input, and when the chosen value occurs
        the length drops by exactly one;
      - when the chosen value is absent the
        list is returned unchanged;
      - every member of the output was a member
        of the input, and every member other
        than the chosen value survives, so no
        other value is invented or lost;
      - boundary collapse: position is erased
        ([1, 2, 1] and [2, 1, 1] both become
        [2, 1] after removing 1, although the
        removed occurrence sat in different
        places), and presence itself is not
        certified (removing 9 from [2, 1], where
        9 never occurs, gives the same [2, 1] as
        removing 1 from [1, 2, 1]), so the output
        alone cannot certify which value was
        removed, where it sat, or whether it was
        there at all.

    Scope lock only: this proves nothing about
    token correctness, Bangla/English data, any
    model stage, representability or advantage.
    Remove-first-occurrence is a standard prior
    technique; no novelty is claimed. Core Lean
    only (no Mathlib, no sorry). Condition 8:
    removeFirst, mem and len are defined here
    from scratch, no prior mechanism adopted. -/

/- Own membership proposition. -/
def lean30Mem (y : Nat) : List Nat -> Prop
  | [] => False
  | x :: xs => y = x ∨ lean30Mem y xs

/- Own length. -/
def lean30Len : List Nat -> Nat
  | [] => 0
  | _ :: xs => lean30Len xs + 1

/- Own remove-first-occurrence: a matching head
    is dropped and the tail kept whole; any
    other head is kept and the search continues
    in the tail. -/
def lean30RemoveFirst (x : Nat) :
    List Nat -> List Nat
  | [] => []
  | y :: xs =>
    if x = y then xs
    else y :: lean30RemoveFirst x xs

/- Empty input passes through unchanged. -/
theorem lean30RemoveFirstNil (x : Nat) :
    lean30RemoveFirst x [] = [] := rfl

/- A matching head is dropped, tail kept whole. -/
theorem lean30RemoveFirstHeadMatch (x : Nat)
    (xs : List Nat) :
    lean30RemoveFirst x (x :: xs) = xs := by
  simp [lean30RemoveFirst]

/- A mismatching head is kept and the search
    continues in the tail. -/
theorem lean30RemoveFirstHeadMismatch (x y : Nat)
    (xs : List Nat) (h : x ≠ y) :
    lean30RemoveFirst x (y :: xs)
      = y :: lean30RemoveFirst x xs := by
  simp [lean30RemoveFirst, h]

/- Only the first occurrence goes: a later
    repeat of the chosen value survives. -/
theorem lean30LaterRepeatSurvives (x y : Nat) :
    lean30RemoveFirst x [x, y, x] = [y, x] := by
  simp [lean30RemoveFirst]

/- A singleton holding the chosen value becomes
    empty. -/
theorem lean30RemoveFirstSingletonMatch (x : Nat) :
    lean30RemoveFirst x [x] = [] := by
  simp [lean30RemoveFirst]

/- A singleton holding any other value is kept
    whole. -/
theorem lean30RemoveFirstSingletonMismatch
    (x y : Nat) (h : x ≠ y) :
    lean30RemoveFirst x [y] = [y] := by
  simp [lean30RemoveFirst, h]

/- Removing never lengthens the list. -/
theorem lean30LenRemoveFirstLe (x : Nat)
    (xs : List Nat) :
    lean30Len (lean30RemoveFirst x xs)
      ≤ lean30Len xs := by
  induction xs with
  | nil => simp [lean30RemoveFirst, lean30Len]
  | cons y xs ih =>
    by_cases h : x = y
    · subst h
      rw [lean30RemoveFirstHeadMatch]
      simp only [lean30Len]
      omega
    · rw [lean30RemoveFirstHeadMismatch x y xs h]
      simp only [lean30Len]
      omega

/- When the chosen value occurs, the length
    drops by exactly one: one occurrence is
    removed, never more. -/
theorem lean30LenRemoveFirstOfMem (x : Nat)
    (xs : List Nat) :
    lean30Mem x xs
      -> lean30Len (lean30RemoveFirst x xs) + 1
        = lean30Len xs := by
  induction xs with
  | nil => intro h; exact False.elim h
  | cons y xs ih =>
    intro h
    by_cases hxy : x = y
    · subst hxy
      rw [lean30RemoveFirstHeadMatch]
      simp only [lean30Len]
      omega
    · have hmem : lean30Mem x xs := by
        cases h with
        | inl e => exact absurd e hxy
        | inr hm => exact hm
      have hlen := ih hmem
      rw [lean30RemoveFirstHeadMismatch x y xs hxy]
      simp only [lean30Len]
      omega

/- When the chosen value is absent, the list is
    returned unchanged. -/
theorem lean30RemoveFirstOfNotMem (x : Nat)
    (xs : List Nat) :
    ¬ lean30Mem x xs
      -> lean30RemoveFirst x xs = xs := by
  induction xs with
  | nil => intro _; rfl
  | cons y xs ih =>
    intro hnot
    have hxy : x ≠ y :=
      fun e => hnot (Or.inl e)
    have hnot' : ¬ lean30Mem x xs :=
      fun hm => hnot (Or.inr hm)
    rw [lean30RemoveFirstHeadMismatch x y xs hxy,
      ih hnot']

/- Every output member was an input member:
    removing invents nothing. -/
theorem lean30MemFromRemoveFirst (x y : Nat)
    (xs : List Nat) :
    lean30Mem y (lean30RemoveFirst x xs)
      -> lean30Mem y xs := by
  induction xs with
  | nil => intro hy; exact False.elim hy
  | cons z xs ih =>
    intro hy
    by_cases h : x = z
    · subst h
      rw [lean30RemoveFirstHeadMatch] at hy
      exact Or.inr hy
    · rw [lean30RemoveFirstHeadMismatch x z xs h] at hy
      cases hy with
      | inl hy => exact Or.inl hy
      | inr hy => exact Or.inr (ih hy)

/- Every member other than the chosen value
    survives: no other value is lost. -/
theorem lean30MemPreservedOther (x y : Nat)
    (hxy : y ≠ x) (xs : List Nat) :
    lean30Mem y xs
      -> lean30Mem y (lean30RemoveFirst x xs) := by
  induction xs with
  | nil => intro hy; exact False.elim hy
  | cons z xs ih =>
    intro hy
    by_cases h : x = z
    · subst h
      cases hy with
      | inl hy => exact absurd hy hxy
      | inr hy =>
        rw [lean30RemoveFirstHeadMatch]
        exact hy
    · rw [lean30RemoveFirstHeadMismatch x z xs h]
      cases hy with
      | inl hy => exact Or.inl hy
      | inr hy => exact Or.inr (ih hy)

/- Boundary: the position of the removed
    occurrence is erased, so [1, 2, 1] and
    [2, 1, 1] agree after removing 1 although
    the removed 1 sat in different places. -/
theorem lean30PositionNotCertified :
    lean30RemoveFirst 1 [1, 2, 1]
      = lean30RemoveFirst 1 [2, 1, 1]
      ∧ ([1, 2, 1] : List Nat) ≠ [2, 1, 1] := by
  decide

/- Boundary: presence is not certified either.
    Removing 9 from [2, 1], where 9 never
    occurs, gives the same output as removing 1
    from [1, 2, 1], so the output alone cannot
    certify which value was removed or whether
    it was there at all. -/
theorem lean30PresenceNotCertified :
    lean30RemoveFirst 9 [2, 1]
      = lean30RemoveFirst 1 [1, 2, 1]
      ∧ ([2, 1] : List Nat) ≠ [1, 2, 1] := by
  decide
