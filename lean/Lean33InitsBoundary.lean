/- Inits (all prefixes) boundary (lean-33).

    Opinion first: agi-lab #2173 (leader permission #2164, owner
    explicitly approved clone work/push despite flags 2026-12-30).
    No local build/lint/test, CI only. Continues the list-operation
    boundary series (removeFirst lean-30, insertAt lean-31, rotate
    lean-32): inits enumerates every cut point of a list, shortest
    first, as a list of lists. Distinct from take/drop (lean-12),
    which make one cut, from insertAt, which adds one element, and
    from rotate, which moves one element: here no element moves,
    and the output is one level deeper than the input.

    Results, for own inits/prefix/append/map/mem/len from scratch:
      - inits [] = [[]], inits [x] = [[], [x]], and a cons prepends
        [] to the mapped inits of the tail;
      - exactly n+1 members for an n-element input, so unlike
        rotate an output length certifies the input length exactly;
      - [] and the whole list are always members: both extreme
        cuts are present, and inits is never empty;
      - membership in inits is exactly being a prefix, both ways;
      - no member is longer than the input, and every length
        k <= n is realised, so no cut length is skipped;
      - prefixes stay inits members after appending on the right:
        later elements cannot revoke an earlier cut;
      - boundary collapse: output length certifies n, not values
        ([1,2] vs [3,4]), and equal copies [1,1] hide which copy
        a cut took.
    Scope lock only: nothing about token correctness, data, model
    stage, representability or advantage. Inits is a standard prior
    technique; no novelty claimed. Core Lean only (no Mathlib, no
    sorry). Condition 8: all definitions here are from scratch. -/

/- Own length. -/
def lean33Len {α : Type} : List α -> Nat
  | [] => 0
  | _ :: xs => lean33Len xs + 1

/- Own append. -/
def lean33Append {α : Type} : List α -> List α -> List α
  | [], ys => ys
  | x :: xs, ys => x :: lean33Append xs ys

/- Own map. -/
def lean33Map {α β : Type} (f : α -> β) : List α -> List β
  | [] => []
  | x :: xs => f x :: lean33Map f xs

/- Own membership proposition. -/
def lean33Mem {α : Type} (y : α) : List α -> Prop
  | [] => False
  | x :: xs => y = x ∨ lean33Mem y xs

/- Own inits: every prefix, shortest first. -/
def lean33Inits : List Nat -> List (List Nat)
  | [] => [[]]
  | x :: xs => [] :: lean33Map (fun ys => x :: ys) (lean33Inits xs)

/- Own prefix: a rest exists after it. -/
def lean33Prefix (p xs : List Nat) : Prop :=
  ∃ rest, xs = lean33Append p rest

/- Appending [] on the right changes nothing. -/
theorem lean33AppendNil {α : Type} (xs : List α) :
    lean33Append xs [] = xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih => simp only [lean33Append]; rw [ih]

/- Append is associative. -/
theorem lean33AppendAssoc {α : Type} (xs ys zs : List α) :
    lean33Append (lean33Append xs ys) zs
      = lean33Append xs (lean33Append ys zs) := by
  induction xs with
  | nil => rfl
  | cons x xs ih => simp only [lean33Append]; rw [ih]

/- Appending adds lengths exactly. -/
theorem lean33LenAppend {α : Type} (xs ys : List α) :
    lean33Len (lean33Append xs ys)
      = lean33Len xs + lean33Len ys := by
  induction xs with
  | nil => simp [lean33Append, lean33Len]
  | cons x xs ih =>
    simp only [lean33Append, lean33Len]; rw [ih]; omega

/- Mapping preserves length exactly. -/
theorem lean33LenMap {α β : Type} (f : α -> β) (xs : List α) :
    lean33Len (lean33Map f xs) = lean33Len xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih => simp only [lean33Map, lean33Len]; rw [ih]

/- Membership in a map is exactly being the image of a member. -/
theorem lean33MemMap {α β : Type} (f : α -> β) (y : β)
    (xs : List α) :
    lean33Mem y (lean33Map f xs)
      ↔ ∃ x, lean33Mem x xs ∧ f x = y := by
  induction xs with
  | nil =>
    simp only [lean33Map, lean33Mem]
    constructor
    · intro hy; exact False.elim hy
    · intro hy; obtain ⟨x, hx, _⟩ := hy; exact False.elim hx
  | cons a xs ih =>
    simp only [lean33Map, lean33Mem]
    constructor
    · intro hy
      cases hy with
      | inl hy => exact ⟨a, Or.inl rfl, hy.symm⟩
      | inr hy =>
        obtain ⟨x, hx, hfx⟩ := ih.mp hy
        exact ⟨x, Or.inr hx, hfx⟩
    · intro hy
      obtain ⟨x, hx, hfx⟩ := hy
      cases hx with
      | inl hx => subst hx; exact Or.inl hfx.symm
      | inr hx => exact Or.inr (ih.mpr ⟨x, hx, hfx⟩)

/- The empty list has exactly one prefix: itself. -/
theorem lean33InitsNil : lean33Inits [] = [[]] := rfl

/- A singleton has exactly its two extreme cuts. -/
theorem lean33InitsSingleton (x : Nat) :
    lean33Inits [x] = [[], [x]] := rfl

/- A cons prepends [] to the tail inits, head restored. -/
theorem lean33InitsCons (x : Nat) (xs : List Nat) :
    lean33Inits (x :: xs)
      = [] :: lean33Map (fun ys => x :: ys) (lean33Inits xs) := rfl

/- Exactly n+1 members for n elements: one per cut point. -/
theorem lean33LenInits (xs : List Nat) :
    lean33Len (lean33Inits xs) = lean33Len xs + 1 := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show lean33Len (lean33Map (fun ys => x :: ys)
        (lean33Inits xs)) + 1 = (lean33Len xs + 1) + 1
    rw [lean33LenMap, ih]

/- Inits is never empty: even [] has its one cut. -/
theorem lean33InitsNeNil (xs : List Nat) :
    lean33Inits xs ≠ [] := by
  intro h
  have hlen := lean33LenInits xs
  rw [h] at hlen
  simp only [lean33Len] at hlen
  omega

/- [] is always a member. -/
theorem lean33NilMemInits (xs : List Nat) :
    lean33Mem [] (lean33Inits xs) := by
  cases xs with
  | nil => exact Or.inl rfl
  | cons x xs => exact Or.inl rfl

/- The whole list is always a member. -/
theorem lean33SelfMemInits (xs : List Nat) :
    lean33Mem xs (lean33Inits xs) := by
  induction xs with
  | nil => exact Or.inl rfl
  | cons x xs ih =>
    exact Or.inr ((lean33MemMap _ _ _).mpr ⟨xs, ih, rfl⟩)

/- Every member is a prefix: no invented cut. -/
theorem lean33MemInitsPrefix (p xs : List Nat) :
    lean33Mem p (lean33Inits xs) -> lean33Prefix p xs := by
  induction xs generalizing p with
  | nil =>
    intro hp
    simp only [lean33Inits, lean33Mem] at hp
    cases hp with
    | inl hp => subst hp; exact ⟨[], rfl⟩
    | inr hp => exact False.elim hp
  | cons x xs ih =>
    intro hp
    simp only [lean33Inits, lean33Mem] at hp
    cases hp with
    | inl hp => subst hp; exact ⟨x :: xs, rfl⟩
    | inr hp =>
      obtain ⟨q, hq, hfq⟩ := (lean33MemMap _ _ _).mp hp
      obtain ⟨rest, hr⟩ := ih q hq
      subst hfq
      refine ⟨rest, ?_⟩
      show x :: xs = x :: lean33Append q rest
      rw [hr]

/- Every prefix is a member: no real cut omitted. -/
theorem lean33PrefixMemInits (p xs : List Nat) :
    lean33Prefix p xs -> lean33Mem p (lean33Inits xs) := by
  induction xs generalizing p with
  | nil =>
    intro hp
    obtain ⟨rest, hr⟩ := hp
    cases p with
    | nil => exact Or.inl rfl
    | cons a p => simp [lean33Append] at hr
  | cons x xs ih =>
    intro hp
    obtain ⟨rest, hr⟩ := hp
    cases p with
    | nil => exact Or.inl rfl
    | cons a p =>
      simp only [lean33Append] at hr
      injection hr with h1 h2
      subst h1
      exact Or.inr ((lean33MemMap _ _ _).mpr
        ⟨p, ih p ⟨rest, h2⟩, rfl⟩)

/- Membership in inits is exactly being a prefix. -/
theorem lean33MemInitsIffPrefix (p xs : List Nat) :
    lean33Mem p (lean33Inits xs) ↔ lean33Prefix p xs :=
  ⟨lean33MemInitsPrefix p xs, lean33PrefixMemInits p xs⟩

/- No member is longer than the input. -/
theorem lean33LenMemInitsLe (p xs : List Nat)
    (hp : lean33Mem p (lean33Inits xs)) :
    lean33Len p ≤ lean33Len xs := by
  obtain ⟨rest, hr⟩ := lean33MemInitsPrefix p xs hp
  rw [hr, lean33LenAppend]; omega

/- Every length k <= n is realised by some member. -/
theorem lean33ExistsMemInitsLen (xs : List Nat) (k : Nat)
    (hk : k ≤ lean33Len xs) :
    ∃ p, lean33Mem p (lean33Inits xs) ∧ lean33Len p = k := by
  induction xs generalizing k with
  | nil =>
    simp only [lean33Len] at hk
    have hk0 : k = 0 := by omega
    subst hk0
    exact ⟨[], Or.inl rfl, rfl⟩
  | cons x xs ih =>
    cases k with
    | zero => exact ⟨[], Or.inl rfl, rfl⟩
    | succ k =>
      simp only [lean33Len] at hk
      have hk' : k ≤ lean33Len xs := by omega
      obtain ⟨q, hq, hlq⟩ := ih k hk'
      refine ⟨x :: q, Or.inr
        ((lean33MemMap _ _ _).mpr ⟨q, hq, rfl⟩), ?_⟩
      simp only [lean33Len]; rw [hlq]

/- Prefixes survive appending on the right. -/
theorem lean33MemInitsAppend (p xs ys : List Nat)
    (hp : lean33Mem p (lean33Inits xs)) :
    lean33Mem p (lean33Inits (lean33Append xs ys)) := by
  apply lean33PrefixMemInits
  obtain ⟨rest, hr⟩ := lean33MemInitsPrefix p xs hp
  refine ⟨lean33Append rest ys, ?_⟩
  rw [hr, lean33AppendAssoc]

/- Equal inits lengths certify equal input lengths. -/
theorem lean33LenEqOfLenInitsEq (xs ys : List Nat)
    (h : lean33Len (lean33Inits xs)
      = lean33Len (lean33Inits ys)) :
    lean33Len xs = lean33Len ys := by
  rw [lean33LenInits, lean33LenInits] at h; omega

/- A singleton's inits members are only the extreme cuts. -/
theorem lean33MemInitsSingletonCases (p : List Nat) (x : Nat)
    (hp : lean33Mem p (lean33Inits [x])) :
    p = [] ∨ p = [x] := by
  simp only [lean33Inits, lean33Map, lean33Mem] at hp
  cases hp with
  | inl hp => exact Or.inl hp
  | inr hp =>
    cases hp with
    | inl hp => exact Or.inr hp
    | inr hp => exact False.elim hp

/- Boundary: length certifies n, not values; equal copies
    hide which copy a cut took. -/
theorem lean33BoundaryCollapse :
    lean33Len (lean33Inits [1, 2])
      = lean33Len (lean33Inits [3, 4])
    ∧ ([1, 2] : List Nat) ≠ [3, 4]
    ∧ lean33Inits [1, 1] = [[], [1], [1, 1]] := by
  decide
