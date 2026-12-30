/- Cartesian triples boundary (lean-37).

    Opinion first: agi-lab #2337 (leader permission #2325, owner
    explicitly approved whole team/push 2026-12-30).
    No local build/lint/test, CI only. Continues the list-operation
    boundary series (pairs lean-36): triples enumerates every
    ordered combination of one element from each of three lists.
    Distinct from pairs (lean-36), which combines two lists and
    counts n * m: here a third source multiplies again, giving
    n * m * k, and emptiness of any one of the three sides
    annihilates the whole enumeration. Also distinct from zip
    (lean-17), which pairs positionally and truncates, and from
    sublists (lean-35), which enumerates subsequences of a single
    list: here the three sources stay separate as the three
    coordinates of each member.

    Results, for own triples/attach/pairs/mapSnd/append/mem/len/mul
    from scratch:
      - triples [] ys zs = [], triples xs [] zs = [],
        triples xs ys [] = [], and a cons is x attached to every
        pair of the other two lists, followed by the triples of
        the tail;
      - exactly n * m * k members for inputs of lengths n, m, k:
        each additional source multiplies the count;
      - membership is exactly coordinate-wise membership:
        (a, b, c) is a member iff a is in the first list, b in
        the second and c in the third, both ways, so no triple
        is invented and none is omitted;
      - in particular (x, x, x) is a member of triples xs xs xs
        whenever x is in xs, and triples is empty as soon as any
        side is empty, however long the other sides are;
      - boundary collapse: the count certifies n * m * k, not the
        factorisation or the values (2-by-2-by-2 and 8-by-1-by-1
        both give eight), and duplicate copies on any side
        produce the same triple twice, hiding which copy
        supplied that coordinate.
    Scope lock only: nothing about token correctness, data, model
    stage, representability or advantage. Cartesian product is a
    standard prior technique; no novelty claimed. Core Lean only
    (no Mathlib, no sorry). Condition 8: all definitions here are
    from scratch. -/

/- Own length. -/
def lean37Len {α : Type} : List α -> Nat
  | [] => 0
  | _ :: xs => lean37Len xs + 1

/- Own append. -/
def lean37Append {α : Type} : List α -> List α -> List α
  | [], ys => ys
  | x :: xs, ys => x :: lean37Append xs ys

/- Own membership proposition. -/
def lean37Mem {α : Type} (y : α) : List α -> Prop
  | [] => False
  | x :: xs => y = x ∨ lean37Mem y xs

/- Own multiplication, by repeated addition. -/
def lean37Mul : Nat -> Nat -> Nat
  | 0, _ => 0
  | n + 1, m => m + lean37Mul n m

/- Own pairing of a fixed left element with every right one. -/
def lean37MapSnd (x : Nat) : List Nat -> List (Nat × Nat)
  | [] => []
  | y :: ys => (x, y) :: lean37MapSnd x ys

/- Own cartesian pairs: every left element meets every right
    element, left-major order. -/
def lean37Pairs : List Nat -> List Nat -> List (Nat × Nat)
  | [], _ => []
  | x :: xs, ys =>
    lean37Append (lean37MapSnd x ys) (lean37Pairs xs ys)

/- Own attachment of a fixed first coordinate to every pair. -/
def lean37Attach (x : Nat) :
    List (Nat × Nat) -> List (Nat × Nat × Nat)
  | [] => []
  | (y, z) :: ps => (x, y, z) :: lean37Attach x ps

/- Own cartesian triples: every first element meets every pair
    of the other two lists, first-major order. -/
def lean37Triples : List Nat -> List Nat -> List Nat
    -> List (Nat × Nat × Nat)
  | [], _, _ => []
  | x :: xs, ys, zs =>
    lean37Append (lean37Attach x (lean37Pairs ys zs))
      (lean37Triples xs ys zs)

/- Appending adds lengths exactly. -/
theorem lean37LenAppend {α : Type} (xs ys : List α) :
    lean37Len (lean37Append xs ys)
      = lean37Len xs + lean37Len ys := by
  induction xs with
  | nil => simp [lean37Append, lean37Len]
  | cons x xs ih =>
    simp only [lean37Append, lean37Len]; rw [ih]; omega

/- Appending nothing on the right changes nothing. -/
theorem lean37AppendNil {α : Type} (xs : List α) :
    lean37Append xs [] = xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show x :: lean37Append xs [] = x :: xs
    rw [ih]

/- A member of the left part is a member of the append. -/
theorem lean37MemAppendLeft {α : Type} (y : α)
    (xs ys : List α) (hs : lean37Mem y xs) :
    lean37Mem y (lean37Append xs ys) := by
  induction xs with
  | nil => exact False.elim hs
  | cons x xs ih =>
    simp only [lean37Mem] at hs
    cases hs with
    | inl hs => exact Or.inl hs
    | inr hs => exact Or.inr (ih hs)

/- A member of the right part is a member of the append. -/
theorem lean37MemAppendRight {α : Type} (y : α)
    (xs ys : List α) (hs : lean37Mem y ys) :
    lean37Mem y (lean37Append xs ys) := by
  induction xs with
  | nil => exact hs
  | cons x xs ih => exact Or.inr ih

/- A member of an append comes from one of the parts. -/
theorem lean37MemAppendCases {α : Type} (y : α)
    (xs ys : List α) (hs : lean37Mem y (lean37Append xs ys)) :
    lean37Mem y xs ∨ lean37Mem y ys := by
  induction xs with
  | nil => exact Or.inr hs
  | cons x xs ih =>
    simp only [lean37Append, lean37Mem] at hs
    cases hs with
    | inl hs => exact Or.inl (Or.inl hs)
    | inr hs =>
      cases ih hs with
      | inl h => exact Or.inl (Or.inr h)
      | inr h => exact Or.inr h

/- Pairing with a fixed left element preserves length. -/
theorem lean37LenMapSnd (x : Nat) (ys : List Nat) :
    lean37Len (lean37MapSnd x ys) = lean37Len ys := by
  induction ys with
  | nil => rfl
  | cons y ys ih =>
    show lean37Len (lean37MapSnd x ys) + 1 = lean37Len ys + 1
    rw [ih]

/- A paired member is x together with a right member. -/
theorem lean37MemMapSndIff (x a b : Nat) (ys : List Nat) :
    lean37Mem (a, b) (lean37MapSnd x ys)
      ↔ a = x ∧ lean37Mem b ys := by
  induction ys with
  | nil =>
    constructor
    · intro h; exact False.elim h
    · intro h; exact False.elim h.2
  | cons y ys ih =>
    constructor
    · intro h
      simp only [lean37MapSnd, lean37Mem] at h
      cases h with
      | inl h =>
        have h1 : a = x := congrArg Prod.fst h
        have h2 : b = y := congrArg Prod.snd h
        exact ⟨h1, Or.inl h2⟩
      | inr h =>
        have h' := ih.mp h
        exact ⟨h'.1, Or.inr h'.2⟩
    · intro h
      show lean37Mem (a, b) ((x, y) :: lean37MapSnd x ys)
      cases h.2 with
      | inl h2 => exact Or.inl (Prod.ext h.1 h2)
      | inr h2 => exact Or.inr (ih.mpr ⟨h.1, h2⟩)

/- No left elements, no pairs. -/
theorem lean37PairsNilLeft (ys : List Nat) :
    lean37Pairs [] ys = [] := rfl

/- No right elements, no pairs, however long the left is. -/
theorem lean37PairsNilRight (xs : List Nat) :
    lean37Pairs xs [] = [] := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show lean37Append (lean37MapSnd x []) (lean37Pairs xs []) = []
    rw [ih]
    rfl

/- Exactly n * m pairs: the count multiplies. -/
theorem lean37LenPairs (xs ys : List Nat) :
    lean37Len (lean37Pairs xs ys)
      = lean37Mul (lean37Len xs) (lean37Len ys) := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show lean37Len (lean37Append (lean37MapSnd x ys)
        (lean37Pairs xs ys))
      = lean37Mul (lean37Len xs + 1) (lean37Len ys)
    rw [lean37LenAppend, lean37LenMapSnd, ih]
    have hmul : lean37Mul (lean37Len xs + 1) (lean37Len ys)
        = lean37Len ys
          + lean37Mul (lean37Len xs) (lean37Len ys) := rfl
    rw [hmul]

/- Pair membership is exactly coordinate-wise membership. -/
theorem lean37MemPairsIff (a b : Nat) (xs ys : List Nat) :
    lean37Mem (a, b) (lean37Pairs xs ys)
      ↔ lean37Mem a xs ∧ lean37Mem b ys := by
  induction xs with
  | nil =>
    constructor
    · intro h; exact False.elim h
    · intro h; exact False.elim h.1
  | cons x xs ih =>
    constructor
    · intro h
      have h' : lean37Mem (a, b)
          (lean37Append (lean37MapSnd x ys)
            (lean37Pairs xs ys)) := h
      cases lean37MemAppendCases (a, b) _ _ h' with
      | inl h1 =>
        have h2 := (lean37MemMapSndIff x a b ys).mp h1
        exact ⟨Or.inl h2.1, h2.2⟩
      | inr h1 =>
        have h2 := ih.mp h1
        exact ⟨Or.inr h2.1, h2.2⟩
    · intro h
      show lean37Mem (a, b)
        (lean37Append (lean37MapSnd x ys) (lean37Pairs xs ys))
      cases h.1 with
      | inl h1 =>
        exact lean37MemAppendLeft (a, b) _ _
          ((lean37MemMapSndIff x a b ys).mpr ⟨h1, h.2⟩)
      | inr h1 =>
        exact lean37MemAppendRight (a, b) _ _
          (ih.mpr ⟨h1, h.2⟩)

/- Attaching a fixed first coordinate preserves length. -/
theorem lean37LenAttach (x : Nat) (ps : List (Nat × Nat)) :
    lean37Len (lean37Attach x ps) = lean37Len ps := by
  induction ps with
  | nil => rfl
  | cons p ps ih =>
    cases p with
    | mk y z =>
      show lean37Len (lean37Attach x ps) + 1 = lean37Len ps + 1
      rw [ih]

/- An attached member is x together with a member pair. -/
theorem lean37MemAttachIff (x a b c : Nat)
    (ps : List (Nat × Nat)) :
    lean37Mem (a, b, c) (lean37Attach x ps)
      ↔ a = x ∧ lean37Mem (b, c) ps := by
  induction ps with
  | nil =>
    constructor
    · intro h; exact False.elim h
    · intro h; exact False.elim h.2
  | cons p ps ih =>
    cases p with
    | mk y z =>
      constructor
      · intro h
        simp only [lean37Attach, lean37Mem] at h
        cases h with
        | inl h =>
          have h1 : a = x := congrArg Prod.fst h
          have h2 : (b, c) = (y, z) := congrArg Prod.snd h
          exact ⟨h1, Or.inl h2⟩
        | inr h =>
          have h' := ih.mp h
          exact ⟨h'.1, Or.inr h'.2⟩
      · intro h
        show lean37Mem (a, b, c) ((x, y, z) :: lean37Attach x ps)
        cases h.2 with
        | inl h2 => exact Or.inl (Prod.ext h.1 h2)
        | inr h2 => exact Or.inr (ih.mpr ⟨h.1, h2⟩)

/- No first elements, no triples. -/
theorem lean37TriplesNilLeft (ys zs : List Nat) :
    lean37Triples [] ys zs = [] := rfl

/- No second elements, no triples, however long the rest is. -/
theorem lean37TriplesNilMid (xs zs : List Nat) :
    lean37Triples xs [] zs = [] := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show lean37Append (lean37Attach x (lean37Pairs [] zs))
        (lean37Triples xs [] zs) = []
    rw [ih]
    rfl

/- No third elements, no triples, however long the rest is. -/
theorem lean37TriplesNilRight (xs ys : List Nat) :
    lean37Triples xs ys [] = [] := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show lean37Append (lean37Attach x (lean37Pairs ys []))
        (lean37Triples xs ys []) = []
    rw [lean37PairsNilRight, ih]
    rfl

/- A singleton first side attaches its element to every pair. -/
theorem lean37TriplesSingleton (x : Nat) (ys zs : List Nat) :
    lean37Triples [x] ys zs
      = lean37Attach x (lean37Pairs ys zs) := by
  show lean37Append (lean37Attach x (lean37Pairs ys zs))
      (lean37Triples [] ys zs)
    = lean37Attach x (lean37Pairs ys zs)
  rw [lean37TriplesNilLeft, lean37AppendNil]

/- A cons is x attached to all pairs, then the tail triples. -/
theorem lean37TriplesCons (x : Nat) (xs ys zs : List Nat) :
    lean37Triples (x :: xs) ys zs
      = lean37Append (lean37Attach x (lean37Pairs ys zs))
          (lean37Triples xs ys zs) :=
  rfl

/- Exactly n * m * k members: each source multiplies. -/
theorem lean37LenTriples (xs ys zs : List Nat) :
    lean37Len (lean37Triples xs ys zs)
      = lean37Mul (lean37Len xs)
          (lean37Mul (lean37Len ys) (lean37Len zs)) := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show lean37Len (lean37Append
        (lean37Attach x (lean37Pairs ys zs))
        (lean37Triples xs ys zs))
      = lean37Mul (lean37Len xs + 1)
          (lean37Mul (lean37Len ys) (lean37Len zs))
    rw [lean37LenAppend, lean37LenAttach, lean37LenPairs, ih]
    have hmul : lean37Mul (lean37Len xs + 1)
          (lean37Mul (lean37Len ys) (lean37Len zs))
        = lean37Mul (lean37Len ys) (lean37Len zs)
          + lean37Mul (lean37Len xs)
              (lean37Mul (lean37Len ys) (lean37Len zs)) := rfl
    rw [hmul]

/- Membership is exactly coordinate-wise membership. -/
theorem lean37MemTriplesIff (a b c : Nat)
    (xs ys zs : List Nat) :
    lean37Mem (a, b, c) (lean37Triples xs ys zs)
      ↔ lean37Mem a xs ∧ lean37Mem b ys ∧ lean37Mem c zs := by
  induction xs with
  | nil =>
    constructor
    · intro h; exact False.elim h
    · intro h; exact False.elim h.1
  | cons x xs ih =>
    constructor
    · intro h
      have h' : lean37Mem (a, b, c)
          (lean37Append (lean37Attach x (lean37Pairs ys zs))
            (lean37Triples xs ys zs)) := h
      cases lean37MemAppendCases (a, b, c) _ _ h' with
      | inl h1 =>
        have h2 := (lean37MemAttachIff x a b c _).mp h1
        have h3 := (lean37MemPairsIff b c ys zs).mp h2.2
        exact ⟨Or.inl h2.1, h3.1, h3.2⟩
      | inr h1 =>
        have h2 := ih.mp h1
        exact ⟨Or.inr h2.1, h2.2.1, h2.2.2⟩
    · intro h
      show lean37Mem (a, b, c)
        (lean37Append (lean37Attach x (lean37Pairs ys zs))
          (lean37Triples xs ys zs))
      cases h.1 with
      | inl h1 =>
        exact lean37MemAppendLeft (a, b, c) _ _
          ((lean37MemAttachIff x a b c _).mpr
            ⟨h1, (lean37MemPairsIff b c ys zs).mpr
              ⟨h.2.1, h.2.2⟩⟩)
      | inr h1 =>
        exact lean37MemAppendRight (a, b, c) _ _
          (ih.mpr ⟨h1, h.2.1, h.2.2⟩)

/- The diagonal is always present: (x, x, x) triples x itself. -/
theorem lean37DiagMemTriples (x : Nat) (xs : List Nat)
    (hx : lean37Mem x xs) :
    lean37Mem (x, x, x) (lean37Triples xs xs xs) :=
  (lean37MemTriplesIff x x x xs xs xs).mpr ⟨hx, hx, hx⟩

/- Triples of a list with itself has n * n * n members. -/
theorem lean37LenTriplesSelf (xs : List Nat) :
    lean37Len (lean37Triples xs xs xs)
      = lean37Mul (lean37Len xs)
          (lean37Mul (lean37Len xs) (lean37Len xs)) :=
  lean37LenTriples xs xs xs

/- Boundary: the count certifies n * m * k, not the
    factorisation or the values; duplicate copies on any side
    make the same triple twice, hiding which copy supplied it. -/
theorem lean37BoundaryCollapse :
    lean37Len (lean37Triples [1, 2] [3, 4] [5, 6])
      = lean37Len
          (lean37Triples [7, 8, 9, 10, 11, 12, 13, 14] [15] [16])
    ∧ ([1, 2] : List Nat) ≠ [7, 8, 9, 10, 11, 12, 13, 14]
    ∧ lean37Triples [1, 1] [2] [3] = [(1, 2, 3), (1, 2, 3)]
    ∧ lean37Triples [1] [2, 2] [3] = [(1, 2, 3), (1, 2, 3)]
    ∧ lean37Triples [1] [2] [3, 3] = [(1, 2, 3), (1, 2, 3)] := by
  decide
