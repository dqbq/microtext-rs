/- Cartesian pairs boundary (lean-36).

    Opinion first: agi-lab #2298 (leader permission #2295, owner
    explicitly approved clone work/push despite flags 2026-12-30;
    clone flagged, so integrated via the API route).
    No local build/lint/test, CI only. Continues the list-operation
    boundary series (sublists lean-35): pairs enumerates every
    ordered combination of one element from each of two lists.
    Distinct from zip (lean-17), which pairs positionally and
    truncates to the shorter list: here each left element meets
    every right element, so the count multiplies (n * m) instead
    of taking a minimum, and position is discarded entirely.
    Also distinct from interleave (lean-27), which merges two
    lists into one sequence, and from sublists (lean-35), which
    enumerates subsequences of a single list: here the two
    sources stay separate as the two coordinates of each member.

    Results, for own pairs/mapSnd/append/mem/len/mul from scratch:
      - pairs [] ys = [], pairs xs [] = [], pairs [x] ys is x
        paired with each element of ys, and a cons is x paired
        with all of ys followed by the pairs of the tail;
      - exactly n * m members for inputs of lengths n and m:
        the count multiplies, it does not add or truncate;
      - membership is exactly coordinate-wise membership:
        (a, b) is a member iff a is in the left list and b is
        in the right list, both ways, so no pair is invented
        and none is omitted;
      - in particular (x, x) is a member of pairs xs xs whenever
        x is in xs, and pairs is empty as soon as either side
        is empty, however long the other side is;
      - boundary collapse: the count certifies n * m, not the
        factorisation or the values (2-by-2 and 4-by-1 both give
        four), and duplicate copies on either side produce the
        same pair twice, hiding which copy supplied it.
    Scope lock only: nothing about token correctness, data, model
    stage, representability or advantage. Cartesian product is a
    standard prior technique; no novelty claimed. Core Lean only
    (no Mathlib, no sorry). Condition 8: all definitions here are
    from scratch. -/

/- Own length. -/
def lean36Len {α : Type} : List α -> Nat
  | [] => 0
  | _ :: xs => lean36Len xs + 1

/- Own append. -/
def lean36Append {α : Type} : List α -> List α -> List α
  | [], ys => ys
  | x :: xs, ys => x :: lean36Append xs ys

/- Own membership proposition. -/
def lean36Mem {α : Type} (y : α) : List α -> Prop
  | [] => False
  | x :: xs => y = x ∨ lean36Mem y xs

/- Own multiplication, by repeated addition. -/
def lean36Mul : Nat -> Nat -> Nat
  | 0, _ => 0
  | n + 1, m => m + lean36Mul n m

/- Own pairing of a fixed left element with every right one. -/
def lean36MapSnd (x : Nat) : List Nat -> List (Nat × Nat)
  | [] => []
  | y :: ys => (x, y) :: lean36MapSnd x ys

/- Own cartesian pairs: every left element meets every right
    element, left-major order. -/
def lean36Pairs : List Nat -> List Nat -> List (Nat × Nat)
  | [], _ => []
  | x :: xs, ys =>
    lean36Append (lean36MapSnd x ys) (lean36Pairs xs ys)

/- Appending adds lengths exactly. -/
theorem lean36LenAppend {α : Type} (xs ys : List α) :
    lean36Len (lean36Append xs ys)
      = lean36Len xs + lean36Len ys := by
  induction xs with
  | nil => simp [lean36Append, lean36Len]
  | cons x xs ih =>
    simp only [lean36Append, lean36Len]; rw [ih]; omega

/- Appending nothing on the right changes nothing. -/
theorem lean36AppendNil {α : Type} (xs : List α) :
    lean36Append xs [] = xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show x :: lean36Append xs [] = x :: xs
    rw [ih]

/- A member of the left part is a member of the append. -/
theorem lean36MemAppendLeft {α : Type} (y : α)
    (xs ys : List α) (hs : lean36Mem y xs) :
    lean36Mem y (lean36Append xs ys) := by
  induction xs with
  | nil => exact False.elim hs
  | cons x xs ih =>
    simp only [lean36Mem] at hs
    cases hs with
    | inl hs => exact Or.inl hs
    | inr hs => exact Or.inr (ih hs)

/- A member of the right part is a member of the append. -/
theorem lean36MemAppendRight {α : Type} (y : α)
    (xs ys : List α) (hs : lean36Mem y ys) :
    lean36Mem y (lean36Append xs ys) := by
  induction xs with
  | nil => exact hs
  | cons x xs ih => exact Or.inr ih

/- A member of an append comes from one of the parts. -/
theorem lean36MemAppendCases {α : Type} (y : α)
    (xs ys : List α) (hs : lean36Mem y (lean36Append xs ys)) :
    lean36Mem y xs ∨ lean36Mem y ys := by
  induction xs with
  | nil => exact Or.inr hs
  | cons x xs ih =>
    simp only [lean36Append, lean36Mem] at hs
    cases hs with
    | inl hs => exact Or.inl (Or.inl hs)
    | inr hs =>
      cases ih hs with
      | inl h => exact Or.inl (Or.inr h)
      | inr h => exact Or.inr h

/- Pairing with a fixed left element preserves length. -/
theorem lean36LenMapSnd (x : Nat) (ys : List Nat) :
    lean36Len (lean36MapSnd x ys) = lean36Len ys := by
  induction ys with
  | nil => rfl
  | cons y ys ih =>
    show lean36Len (lean36MapSnd x ys) + 1 = lean36Len ys + 1
    rw [ih]

/- A paired member is x together with a right member. -/
theorem lean36MemMapSndIff (x a b : Nat) (ys : List Nat) :
    lean36Mem (a, b) (lean36MapSnd x ys)
      ↔ a = x ∧ lean36Mem b ys := by
  induction ys with
  | nil =>
    constructor
    · intro h; exact False.elim h
    · intro h; exact False.elim h.2
  | cons y ys ih =>
    constructor
    · intro h
      simp only [lean36MapSnd, lean36Mem] at h
      cases h with
      | inl h =>
        have h1 : a = x := congrArg Prod.fst h
        have h2 : b = y := congrArg Prod.snd h
        exact ⟨h1, Or.inl h2⟩
      | inr h =>
        have h' := ih.mp h
        exact ⟨h'.1, Or.inr h'.2⟩
    · intro h
      show lean36Mem (a, b) ((x, y) :: lean36MapSnd x ys)
      cases h.2 with
      | inl h2 => exact Or.inl (Prod.ext h.1 h2)
      | inr h2 => exact Or.inr (ih.mpr ⟨h.1, h2⟩)

/- No left elements, no pairs. -/
theorem lean36PairsNilLeft (ys : List Nat) :
    lean36Pairs [] ys = [] := rfl

/- No right elements, no pairs, however long the left is. -/
theorem lean36PairsNilRight (xs : List Nat) :
    lean36Pairs xs [] = [] := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show lean36Append (lean36MapSnd x []) (lean36Pairs xs []) = []
    rw [ih]
    rfl

/- A singleton left side pairs its element with each right. -/
theorem lean36PairsSingleton (x : Nat) (ys : List Nat) :
    lean36Pairs [x] ys = lean36MapSnd x ys := by
  show lean36Append (lean36MapSnd x ys) (lean36Pairs [] ys)
    = lean36MapSnd x ys
  rw [lean36PairsNilLeft, lean36AppendNil]

/- A cons is x paired with all of ys, then the tail pairs. -/
theorem lean36PairsCons (x : Nat) (xs ys : List Nat) :
    lean36Pairs (x :: xs) ys
      = lean36Append (lean36MapSnd x ys) (lean36Pairs xs ys) :=
  rfl

/- Exactly n * m members: the count multiplies. -/
theorem lean36LenPairs (xs ys : List Nat) :
    lean36Len (lean36Pairs xs ys)
      = lean36Mul (lean36Len xs) (lean36Len ys) := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show lean36Len (lean36Append (lean36MapSnd x ys)
        (lean36Pairs xs ys))
      = lean36Mul (lean36Len xs + 1) (lean36Len ys)
    rw [lean36LenAppend, lean36LenMapSnd, ih]
    have hmul : lean36Mul (lean36Len xs + 1) (lean36Len ys)
        = lean36Len ys
          + lean36Mul (lean36Len xs) (lean36Len ys) := rfl
    rw [hmul]

/- Membership is exactly coordinate-wise membership. -/
theorem lean36MemPairsIff (a b : Nat) (xs ys : List Nat) :
    lean36Mem (a, b) (lean36Pairs xs ys)
      ↔ lean36Mem a xs ∧ lean36Mem b ys := by
  induction xs with
  | nil =>
    constructor
    · intro h; exact False.elim h
    · intro h; exact False.elim h.1
  | cons x xs ih =>
    constructor
    · intro h
      have h' : lean36Mem (a, b)
          (lean36Append (lean36MapSnd x ys)
            (lean36Pairs xs ys)) := h
      cases lean36MemAppendCases (a, b) _ _ h' with
      | inl h1 =>
        have h2 := (lean36MemMapSndIff x a b ys).mp h1
        exact ⟨Or.inl h2.1, h2.2⟩
      | inr h1 =>
        have h2 := ih.mp h1
        exact ⟨Or.inr h2.1, h2.2⟩
    · intro h
      show lean36Mem (a, b)
        (lean36Append (lean36MapSnd x ys) (lean36Pairs xs ys))
      cases h.1 with
      | inl h1 =>
        exact lean36MemAppendLeft (a, b) _ _
          ((lean36MemMapSndIff x a b ys).mpr ⟨h1, h.2⟩)
      | inr h1 =>
        exact lean36MemAppendRight (a, b) _ _
          (ih.mpr ⟨h1, h.2⟩)

/- The diagonal is always present: (x, x) pairs x with itself. -/
theorem lean36DiagMemPairs (x : Nat) (xs : List Nat)
    (hx : lean36Mem x xs) :
    lean36Mem (x, x) (lean36Pairs xs xs) :=
  (lean36MemPairsIff x x xs xs).mpr ⟨hx, hx⟩

/- Pairs of a list with itself has n * n members. -/
theorem lean36LenPairsSelf (xs : List Nat) :
    lean36Len (lean36Pairs xs xs)
      = lean36Mul (lean36Len xs) (lean36Len xs) :=
  lean36LenPairs xs xs

/- Boundary: the count certifies n * m, not the factorisation
    or the values; duplicate copies on either side make the
    same pair twice, hiding which copy supplied it. -/
theorem lean36BoundaryCollapse :
    lean36Len (lean36Pairs [1, 2] [3, 4])
      = lean36Len (lean36Pairs [5, 6, 7, 8] [9])
    ∧ ([1, 2] : List Nat) ≠ [5, 6, 7, 8]
    ∧ lean36Pairs [1, 1] [2] = [(1, 2), (1, 2)]
    ∧ lean36Pairs [1] [2, 2] = [(1, 2), (1, 2)] := by
  decide
