/- Cartesian quadruples boundary (lean-38).

    Opinion first: agi-lab #2368 (leader permission #2364, owner
    explicitly approved whole team/push 2026-12-30).
    No local build/lint/test, CI only. Continues the list-operation
    boundary series (triples lean-37): quadruples enumerates every
    ordered combination of one element from each of four lists.
    Distinct from triples (lean-37), which combines three lists and
    counts n * m * k: here a fourth source multiplies again, giving
    n * m * k * l, and emptiness of any one of the four sides
    annihilates the whole enumeration. Also distinct from zip
    (lean-17), which pairs positionally and truncates, and from
    sublists (lean-35), which enumerates subsequences of a single
    list: here the four sources stay separate as the four
    coordinates of each member.

    Results, for own quadruples/attach4/triples/attach/pairs/mapSnd/
    append/mem/len/mul from scratch:
      - quadruples [] ys zs ws = [], quadruples xs [] zs ws = [],
        quadruples xs ys [] ws = [], quadruples xs ys zs [] = [],
        and a cons is x attached to every triple of the other three
        lists, followed by the quadruples of the tail;
      - exactly n * m * k * l members for inputs of lengths
        n, m, k, l: each additional source multiplies the count;
      - membership is exactly coordinate-wise membership:
        (a, b, c, d) is a member iff a is in the first list, b in
        the second, c in the third and d in the fourth, both ways,
        so no quadruple is invented and none is omitted;
      - in particular (x, x, x, x) is a member of
        quadruples xs xs xs xs whenever x is in xs, and quadruples
        is empty as soon as any side is empty, however long the
        other sides are;
      - boundary collapse: the count certifies n * m * k * l, not
        the factorisation or the values (2-by-2-by-2-by-2 and
        16-by-1-by-1-by-1 both give sixteen), and duplicate copies
        on any side produce the same quadruple twice, hiding which
        copy supplied that coordinate.
    Scope lock only: nothing about token correctness, data, model
    stage, representability or advantage. Cartesian product is a
    standard prior technique; no novelty claimed. Core Lean only
    (no Mathlib, no sorry). Condition 8: all definitions here are
    from scratch. -/

/- Own length. -/
def lean38Len {α : Type} : List α -> Nat
  | [] => 0
  | _ :: xs => lean38Len xs + 1

/- Own append. -/
def lean38Append {α : Type} : List α -> List α -> List α
  | [], ys => ys
  | x :: xs, ys => x :: lean38Append xs ys

/- Own membership proposition. -/
def lean38Mem {α : Type} (y : α) : List α -> Prop
  | [] => False
  | x :: xs => y = x ∨ lean38Mem y xs

/- Own multiplication, by repeated addition. -/
def lean38Mul : Nat -> Nat -> Nat
  | 0, _ => 0
  | n + 1, m => m + lean38Mul n m

/- Own pairing of a fixed left element with every right one. -/
def lean38MapSnd (x : Nat) : List Nat -> List (Nat × Nat)
  | [] => []
  | y :: ys => (x, y) :: lean38MapSnd x ys

/- Own cartesian pairs: every left element meets every right
    element, left-major order. -/
def lean38Pairs : List Nat -> List Nat -> List (Nat × Nat)
  | [], _ => []
  | x :: xs, ys =>
    lean38Append (lean38MapSnd x ys) (lean38Pairs xs ys)

/- Own attachment of a fixed first coordinate to every pair. -/
def lean38Attach (x : Nat) :
    List (Nat × Nat) -> List (Nat × Nat × Nat)
  | [] => []
  | (y, z) :: ps => (x, y, z) :: lean38Attach x ps

/- Own cartesian triples: every first element meets every pair
    of the other two lists, first-major order. -/
def lean38Triples : List Nat -> List Nat -> List Nat
    -> List (Nat × Nat × Nat)
  | [], _, _ => []
  | x :: xs, ys, zs =>
    lean38Append (lean38Attach x (lean38Pairs ys zs))
      (lean38Triples xs ys zs)

/- Own attachment of a fixed first coordinate to every triple. -/
def lean38Attach4 (x : Nat) :
    List (Nat × Nat × Nat) -> List (Nat × Nat × Nat × Nat)
  | [] => []
  | (y, z, w) :: ps => (x, y, z, w) :: lean38Attach4 x ps

/- Own cartesian quadruples: every first element meets every
    triple of the other three lists, first-major order. -/
def lean38Quadruples : List Nat -> List Nat -> List Nat
    -> List Nat -> List (Nat × Nat × Nat × Nat)
  | [], _, _, _ => []
  | x :: xs, ys, zs, ws =>
    lean38Append (lean38Attach4 x (lean38Triples ys zs ws))
      (lean38Quadruples xs ys zs ws)

/- Appending adds lengths exactly. -/
theorem lean38LenAppend {α : Type} (xs ys : List α) :
    lean38Len (lean38Append xs ys)
      = lean38Len xs + lean38Len ys := by
  induction xs with
  | nil => simp [lean38Append, lean38Len]
  | cons x xs ih =>
    simp only [lean38Append, lean38Len]; rw [ih]; omega

/- Appending nothing on the right changes nothing. -/
theorem lean38AppendNil {α : Type} (xs : List α) :
    lean38Append xs [] = xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show x :: lean38Append xs [] = x :: xs
    rw [ih]

/- A member of the left part is a member of the append. -/
theorem lean38MemAppendLeft {α : Type} (y : α)
    (xs ys : List α) (hs : lean38Mem y xs) :
    lean38Mem y (lean38Append xs ys) := by
  induction xs with
  | nil => exact False.elim hs
  | cons x xs ih =>
    simp only [lean38Mem] at hs
    cases hs with
    | inl hs => exact Or.inl hs
    | inr hs => exact Or.inr (ih hs)

/- A member of the right part is a member of the append. -/
theorem lean38MemAppendRight {α : Type} (y : α)
    (xs ys : List α) (hs : lean38Mem y ys) :
    lean38Mem y (lean38Append xs ys) := by
  induction xs with
  | nil => exact hs
  | cons x xs ih => exact Or.inr ih

/- A member of an append comes from one of the parts. -/
theorem lean38MemAppendCases {α : Type} (y : α)
    (xs ys : List α) (hs : lean38Mem y (lean38Append xs ys)) :
    lean38Mem y xs ∨ lean38Mem y ys := by
  induction xs with
  | nil => exact Or.inr hs
  | cons x xs ih =>
    simp only [lean38Append, lean38Mem] at hs
    cases hs with
    | inl hs => exact Or.inl (Or.inl hs)
    | inr hs =>
      cases ih hs with
      | inl h => exact Or.inl (Or.inr h)
      | inr h => exact Or.inr h

/- Pairing with a fixed left element preserves length. -/
theorem lean38LenMapSnd (x : Nat) (ys : List Nat) :
    lean38Len (lean38MapSnd x ys) = lean38Len ys := by
  induction ys with
  | nil => rfl
  | cons y ys ih =>
    show lean38Len (lean38MapSnd x ys) + 1 = lean38Len ys + 1
    rw [ih]

/- A paired member is x together with a right member. -/
theorem lean38MemMapSndIff (x a b : Nat) (ys : List Nat) :
    lean38Mem (a, b) (lean38MapSnd x ys)
      ↔ a = x ∧ lean38Mem b ys := by
  induction ys with
  | nil =>
    constructor
    · intro h; exact False.elim h
    · intro h; exact False.elim h.2
  | cons y ys ih =>
    constructor
    · intro h
      simp only [lean38MapSnd, lean38Mem] at h
      cases h with
      | inl h =>
        have h1 : a = x := congrArg Prod.fst h
        have h2 : b = y := congrArg Prod.snd h
        exact ⟨h1, Or.inl h2⟩
      | inr h =>
        have h' := ih.mp h
        exact ⟨h'.1, Or.inr h'.2⟩
    · intro h
      show lean38Mem (a, b) ((x, y) :: lean38MapSnd x ys)
      cases h.2 with
      | inl h2 => exact Or.inl (Prod.ext h.1 h2)
      | inr h2 => exact Or.inr (ih.mpr ⟨h.1, h2⟩)

/- No right elements, no pairs, however long the left is. -/
theorem lean38PairsNilRight (xs : List Nat) :
    lean38Pairs xs [] = [] := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show lean38Append (lean38MapSnd x []) (lean38Pairs xs []) = []
    rw [ih]
    rfl

/- Exactly n * m pairs: the count multiplies. -/
theorem lean38LenPairs (xs ys : List Nat) :
    lean38Len (lean38Pairs xs ys)
      = lean38Mul (lean38Len xs) (lean38Len ys) := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show lean38Len (lean38Append (lean38MapSnd x ys)
        (lean38Pairs xs ys))
      = lean38Mul (lean38Len xs + 1) (lean38Len ys)
    rw [lean38LenAppend, lean38LenMapSnd, ih]
    have hmul : lean38Mul (lean38Len xs + 1) (lean38Len ys)
        = lean38Len ys
          + lean38Mul (lean38Len xs) (lean38Len ys) := rfl
    rw [hmul]

/- Pair membership is exactly coordinate-wise membership. -/
theorem lean38MemPairsIff (a b : Nat) (xs ys : List Nat) :
    lean38Mem (a, b) (lean38Pairs xs ys)
      ↔ lean38Mem a xs ∧ lean38Mem b ys := by
  induction xs with
  | nil =>
    constructor
    · intro h; exact False.elim h
    · intro h; exact False.elim h.1
  | cons x xs ih =>
    constructor
    · intro h
      have h' : lean38Mem (a, b)
          (lean38Append (lean38MapSnd x ys)
            (lean38Pairs xs ys)) := h
      cases lean38MemAppendCases (a, b) _ _ h' with
      | inl h1 =>
        have h2 := (lean38MemMapSndIff x a b ys).mp h1
        exact ⟨Or.inl h2.1, h2.2⟩
      | inr h1 =>
        have h2 := ih.mp h1
        exact ⟨Or.inr h2.1, h2.2⟩
    · intro h
      show lean38Mem (a, b)
        (lean38Append (lean38MapSnd x ys) (lean38Pairs xs ys))
      cases h.1 with
      | inl h1 =>
        exact lean38MemAppendLeft (a, b) _ _
          ((lean38MemMapSndIff x a b ys).mpr ⟨h1, h.2⟩)
      | inr h1 =>
        exact lean38MemAppendRight (a, b) _ _
          (ih.mpr ⟨h1, h.2⟩)

/- Attaching a fixed first coordinate preserves length. -/
theorem lean38LenAttach (x : Nat) (ps : List (Nat × Nat)) :
    lean38Len (lean38Attach x ps) = lean38Len ps := by
  induction ps with
  | nil => rfl
  | cons p ps ih =>
    cases p with
    | mk y z =>
      show lean38Len (lean38Attach x ps) + 1 = lean38Len ps + 1
      rw [ih]

/- An attached member is x together with a member pair. -/
theorem lean38MemAttachIff (x a b c : Nat)
    (ps : List (Nat × Nat)) :
    lean38Mem (a, b, c) (lean38Attach x ps)
      ↔ a = x ∧ lean38Mem (b, c) ps := by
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
        simp only [lean38Attach, lean38Mem] at h
        cases h with
        | inl h =>
          have h1 : a = x := congrArg Prod.fst h
          have h2 : (b, c) = (y, z) := congrArg Prod.snd h
          exact ⟨h1, Or.inl h2⟩
        | inr h =>
          have h' := ih.mp h
          exact ⟨h'.1, Or.inr h'.2⟩
      · intro h
        show lean38Mem (a, b, c) ((x, y, z) :: lean38Attach x ps)
        cases h.2 with
        | inl h2 => exact Or.inl (Prod.ext h.1 h2)
        | inr h2 => exact Or.inr (ih.mpr ⟨h.1, h2⟩)

/- No second elements, no triples, however long the rest is. -/
theorem lean38TriplesNilMid (xs zs : List Nat) :
    lean38Triples xs [] zs = [] := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show lean38Append (lean38Attach x (lean38Pairs [] zs))
        (lean38Triples xs [] zs) = []
    rw [ih]
    rfl

/- No third elements, no triples, however long the rest is. -/
theorem lean38TriplesNilRight (xs ys : List Nat) :
    lean38Triples xs ys [] = [] := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show lean38Append (lean38Attach x (lean38Pairs ys []))
        (lean38Triples xs ys []) = []
    rw [lean38PairsNilRight, ih]
    rfl

/- Exactly n * m * k triples: each source multiplies. -/
theorem lean38LenTriples (xs ys zs : List Nat) :
    lean38Len (lean38Triples xs ys zs)
      = lean38Mul (lean38Len xs)
          (lean38Mul (lean38Len ys) (lean38Len zs)) := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show lean38Len (lean38Append
        (lean38Attach x (lean38Pairs ys zs))
        (lean38Triples xs ys zs))
      = lean38Mul (lean38Len xs + 1)
          (lean38Mul (lean38Len ys) (lean38Len zs))
    rw [lean38LenAppend, lean38LenAttach, lean38LenPairs, ih]
    have hmul : lean38Mul (lean38Len xs + 1)
          (lean38Mul (lean38Len ys) (lean38Len zs))
        = lean38Mul (lean38Len ys) (lean38Len zs)
          + lean38Mul (lean38Len xs)
              (lean38Mul (lean38Len ys) (lean38Len zs)) := rfl
    rw [hmul]

/- Triple membership is exactly coordinate-wise membership. -/
theorem lean38MemTriplesIff (a b c : Nat)
    (xs ys zs : List Nat) :
    lean38Mem (a, b, c) (lean38Triples xs ys zs)
      ↔ lean38Mem a xs ∧ lean38Mem b ys ∧ lean38Mem c zs := by
  induction xs with
  | nil =>
    constructor
    · intro h; exact False.elim h
    · intro h; exact False.elim h.1
  | cons x xs ih =>
    constructor
    · intro h
      have h' : lean38Mem (a, b, c)
          (lean38Append (lean38Attach x (lean38Pairs ys zs))
            (lean38Triples xs ys zs)) := h
      cases lean38MemAppendCases (a, b, c) _ _ h' with
      | inl h1 =>
        have h2 := (lean38MemAttachIff x a b c _).mp h1
        have h3 := (lean38MemPairsIff b c ys zs).mp h2.2
        exact ⟨Or.inl h2.1, h3.1, h3.2⟩
      | inr h1 =>
        have h2 := ih.mp h1
        exact ⟨Or.inr h2.1, h2.2.1, h2.2.2⟩
    · intro h
      show lean38Mem (a, b, c)
        (lean38Append (lean38Attach x (lean38Pairs ys zs))
          (lean38Triples xs ys zs))
      cases h.1 with
      | inl h1 =>
        exact lean38MemAppendLeft (a, b, c) _ _
          ((lean38MemAttachIff x a b c _).mpr
            ⟨h1, (lean38MemPairsIff b c ys zs).mpr
              ⟨h.2.1, h.2.2⟩⟩)
      | inr h1 =>
        exact lean38MemAppendRight (a, b, c) _ _
          (ih.mpr ⟨h1, h.2.1, h.2.2⟩)

/- Attaching a fixed first coordinate to triples preserves
    length. -/
theorem lean38LenAttach4 (x : Nat)
    (ps : List (Nat × Nat × Nat)) :
    lean38Len (lean38Attach4 x ps) = lean38Len ps := by
  induction ps with
  | nil => rfl
  | cons p ps ih =>
    cases p with
    | mk y q =>
      cases q with
      | mk z w =>
        show lean38Len (lean38Attach4 x ps) + 1
          = lean38Len ps + 1
        rw [ih]

/- An attached member is x together with a member triple. -/
theorem lean38MemAttach4Iff (x a b c d : Nat)
    (ps : List (Nat × Nat × Nat)) :
    lean38Mem (a, b, c, d) (lean38Attach4 x ps)
      ↔ a = x ∧ lean38Mem (b, c, d) ps := by
  induction ps with
  | nil =>
    constructor
    · intro h; exact False.elim h
    · intro h; exact False.elim h.2
  | cons p ps ih =>
    cases p with
    | mk y q =>
      cases q with
      | mk z w =>
        constructor
        · intro h
          simp only [lean38Attach4, lean38Mem] at h
          cases h with
          | inl h =>
            have h1 : a = x := congrArg Prod.fst h
            have h2 : (b, c, d) = (y, z, w) :=
              congrArg Prod.snd h
            exact ⟨h1, Or.inl h2⟩
          | inr h =>
            have h' := ih.mp h
            exact ⟨h'.1, Or.inr h'.2⟩
        · intro h
          show lean38Mem (a, b, c, d)
            ((x, y, z, w) :: lean38Attach4 x ps)
          cases h.2 with
          | inl h2 => exact Or.inl (Prod.ext h.1 h2)
          | inr h2 => exact Or.inr (ih.mpr ⟨h.1, h2⟩)

/- No first elements, no quadruples. -/
theorem lean38QuadruplesNilLeft (ys zs ws : List Nat) :
    lean38Quadruples [] ys zs ws = [] := rfl

/- No second elements, no quadruples, however long the rest. -/
theorem lean38QuadruplesNilSecond (xs zs ws : List Nat) :
    lean38Quadruples xs [] zs ws = [] := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show lean38Append (lean38Attach4 x (lean38Triples [] zs ws))
        (lean38Quadruples xs [] zs ws) = []
    rw [ih]
    rfl

/- No third elements, no quadruples, however long the rest. -/
theorem lean38QuadruplesNilThird (xs ys ws : List Nat) :
    lean38Quadruples xs ys [] ws = [] := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show lean38Append (lean38Attach4 x (lean38Triples ys [] ws))
        (lean38Quadruples xs ys [] ws) = []
    rw [lean38TriplesNilMid, ih]
    rfl

/- No fourth elements, no quadruples, however long the rest. -/
theorem lean38QuadruplesNilFourth (xs ys zs : List Nat) :
    lean38Quadruples xs ys zs [] = [] := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show lean38Append (lean38Attach4 x (lean38Triples ys zs []))
        (lean38Quadruples xs ys zs []) = []
    rw [lean38TriplesNilRight, ih]
    rfl

/- A singleton first side attaches its element to every triple. -/
theorem lean38QuadruplesSingleton (x : Nat)
    (ys zs ws : List Nat) :
    lean38Quadruples [x] ys zs ws
      = lean38Attach4 x (lean38Triples ys zs ws) := by
  show lean38Append (lean38Attach4 x (lean38Triples ys zs ws))
      (lean38Quadruples [] ys zs ws)
    = lean38Attach4 x (lean38Triples ys zs ws)
  rw [lean38QuadruplesNilLeft, lean38AppendNil]

/- A cons is x attached to all triples, then tail quadruples. -/
theorem lean38QuadruplesCons (x : Nat)
    (xs ys zs ws : List Nat) :
    lean38Quadruples (x :: xs) ys zs ws
      = lean38Append (lean38Attach4 x (lean38Triples ys zs ws))
          (lean38Quadruples xs ys zs ws) :=
  rfl

/- Exactly n * m * k * l members: each source multiplies. -/
theorem lean38LenQuadruples (xs ys zs ws : List Nat) :
    lean38Len (lean38Quadruples xs ys zs ws)
      = lean38Mul (lean38Len xs)
          (lean38Mul (lean38Len ys)
            (lean38Mul (lean38Len zs) (lean38Len ws))) := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show lean38Len (lean38Append
        (lean38Attach4 x (lean38Triples ys zs ws))
        (lean38Quadruples xs ys zs ws))
      = lean38Mul (lean38Len xs + 1)
          (lean38Mul (lean38Len ys)
            (lean38Mul (lean38Len zs) (lean38Len ws)))
    rw [lean38LenAppend, lean38LenAttach4, lean38LenTriples, ih]
    have hmul : lean38Mul (lean38Len xs + 1)
          (lean38Mul (lean38Len ys)
            (lean38Mul (lean38Len zs) (lean38Len ws)))
        = lean38Mul (lean38Len ys)
            (lean38Mul (lean38Len zs) (lean38Len ws))
          + lean38Mul (lean38Len xs)
              (lean38Mul (lean38Len ys)
                (lean38Mul (lean38Len zs)
                  (lean38Len ws))) := rfl
    rw [hmul]

/- Membership is exactly coordinate-wise membership. -/
theorem lean38MemQuadruplesIff (a b c d : Nat)
    (xs ys zs ws : List Nat) :
    lean38Mem (a, b, c, d) (lean38Quadruples xs ys zs ws)
      ↔ lean38Mem a xs ∧ lean38Mem b ys ∧ lean38Mem c zs
        ∧ lean38Mem d ws := by
  induction xs with
  | nil =>
    constructor
    · intro h; exact False.elim h
    · intro h; exact False.elim h.1
  | cons x xs ih =>
    constructor
    · intro h
      have h' : lean38Mem (a, b, c, d)
          (lean38Append (lean38Attach4 x (lean38Triples ys zs ws))
            (lean38Quadruples xs ys zs ws)) := h
      cases lean38MemAppendCases (a, b, c, d) _ _ h' with
      | inl h1 =>
        have h2 := (lean38MemAttach4Iff x a b c d _).mp h1
        have h3 := (lean38MemTriplesIff b c d ys zs ws).mp h2.2
        exact ⟨Or.inl h2.1, h3.1, h3.2.1, h3.2.2⟩
      | inr h1 =>
        have h2 := ih.mp h1
        exact ⟨Or.inr h2.1, h2.2.1, h2.2.2.1, h2.2.2.2⟩
    · intro h
      show lean38Mem (a, b, c, d)
        (lean38Append (lean38Attach4 x (lean38Triples ys zs ws))
          (lean38Quadruples xs ys zs ws))
      cases h.1 with
      | inl h1 =>
        exact lean38MemAppendLeft (a, b, c, d) _ _
          ((lean38MemAttach4Iff x a b c d _).mpr
            ⟨h1, (lean38MemTriplesIff b c d ys zs ws).mpr
              ⟨h.2.1, h.2.2.1, h.2.2.2⟩⟩)
      | inr h1 =>
        exact lean38MemAppendRight (a, b, c, d) _ _
          (ih.mpr ⟨h1, h.2.1, h.2.2.1, h.2.2.2⟩)

/- The diagonal is present: (x, x, x, x) quadruples x itself. -/
theorem lean38DiagMemQuadruples (x : Nat) (xs : List Nat)
    (hx : lean38Mem x xs) :
    lean38Mem (x, x, x, x) (lean38Quadruples xs xs xs xs) :=
  (lean38MemQuadruplesIff x x x x xs xs xs xs).mpr
    ⟨hx, hx, hx, hx⟩

/- Quadruples of a list with itself has n * n * n * n members. -/
theorem lean38LenQuadruplesSelf (xs : List Nat) :
    lean38Len (lean38Quadruples xs xs xs xs)
      = lean38Mul (lean38Len xs)
          (lean38Mul (lean38Len xs)
            (lean38Mul (lean38Len xs) (lean38Len xs))) :=
  lean38LenQuadruples xs xs xs xs

/- Boundary: the count certifies n * m * k * l, not the
    factorisation or the values; duplicate copies on any side
    make the same quadruple twice, hiding which copy supplied
    it. -/
theorem lean38BoundaryCollapse :
    lean38Len (lean38Quadruples [1, 2] [3, 4] [5, 6] [7, 8])
      = lean38Len
          (lean38Quadruples
            [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16]
            [17] [18] [19])
    ∧ ([1, 2] : List Nat)
        ≠ [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16]
    ∧ lean38Quadruples [1, 1] [2] [3] [4]
        = [(1, 2, 3, 4), (1, 2, 3, 4)]
    ∧ lean38Quadruples [1] [2, 2] [3] [4]
        = [(1, 2, 3, 4), (1, 2, 3, 4)]
    ∧ lean38Quadruples [1] [2] [3, 3] [4]
        = [(1, 2, 3, 4), (1, 2, 3, 4)]
    ∧ lean38Quadruples [1] [2] [3] [4, 4]
        = [(1, 2, 3, 4), (1, 2, 3, 4)] := by
  decide
