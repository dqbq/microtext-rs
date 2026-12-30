/- TakeWhile/dropWhile boundary (lean-25).

    Opinion first: agi-lab #1865 (leader permission
    #1862, owner approved clone work/push despite
    flags 2026-12-30). No local build/lint/test, CI
    only. Distinct from lean-12..24 (take/drop,
    reverse, map, filter, foldl, zip, concat,
    replicate, range, sum, product, all/any, find):
    this file is about the predicate-gated prefix
    split and exactly where each half collapses
    information. Unlike filter (lean-15), a later
    passing entry after the first failure is not
    kept by takeWhile; unlike numeric take/drop
    (lean-12), the cut point is decided by the
    first failure, not by a count.

    Results, for own takeWhile/dropWhile/append/
    mem/len from scratch over a Bool predicate p
    on List Nat:
      - reconstruction: append (takeWhile p xs)
        (dropWhile p xs) = xs exactly, so the pair
        together loses nothing;
      - every member of takeWhile p xs passes p;
      - if dropWhile p xs = z :: zs then p z =
        false: the remainder, when nonempty, starts
        exactly at a failure;
      - neither half is longer than xs;
      - boundary collapse: takeWhile alone hides
        everything from the first failure on,
        including later passing entries ([1, 2, 1]
        and [1, 3] agree under x == 1); dropWhile
        alone erases how long the passing prefix
        was ([1, 2] and [1, 1, 2] agree); a head
        failure makes takeWhile empty and dropWhile
        the whole list whatever the tail holds.

    Scope lock only: this proves nothing about token
    correctness, Bangla/English data, any model
    stage, representability or advantage. TakeWhile
    and dropWhile are standard prior techniques; no
    novelty is claimed. Core Lean only (no Mathlib,
    no sorry). Condition 8: takeWhile, dropWhile,
    append, mem and len are defined here from
    scratch, no prior mechanism adopted. -/

/- Own takeWhile: the longest passing prefix. -/
def lean25TakeWhile (p : Nat -> Bool) :
    List Nat -> List Nat
  | [] => []
  | x :: xs =>
    if p x then x :: lean25TakeWhile p xs else []

/- Own dropWhile: what remains after that prefix. -/
def lean25DropWhile (p : Nat -> Bool) :
    List Nat -> List Nat
  | [] => []
  | x :: xs =>
    if p x then lean25DropWhile p xs else x :: xs

/- Own append: entries of the first list, then the
    second. -/
def lean25Append : List Nat -> List Nat -> List Nat
  | [], ys => ys
  | x :: xs, ys => x :: lean25Append xs ys

/- Own membership: y occurs at the head, or in the
    rest. -/
def lean25Mem (y : Nat) : List Nat -> Prop
  | [] => False
  | x :: xs => y = x ∨ lean25Mem y xs

/- Own length. -/
def lean25Len : List Nat -> Nat
  | [] => 0
  | _ :: xs => lean25Len xs + 1

theorem lean25TakeNil (p : Nat -> Bool) :
    lean25TakeWhile p [] = [] := rfl

theorem lean25DropNil (p : Nat -> Bool) :
    lean25DropWhile p [] = [] := rfl

/- The pair together reconstructs the input. -/
theorem lean25TakeAppendDrop (p : Nat -> Bool)
    (xs : List Nat) :
    lean25Append (lean25TakeWhile p xs)
        (lean25DropWhile p xs) = xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    cases hp : p x <;>
      simp [lean25TakeWhile, lean25DropWhile,
        lean25Append, hp, ih]

/- Every member of the taken prefix passes. -/
theorem lean25TakeAllPass (p : Nat -> Bool)
    (xs : List Nat) :
    ∀ y : Nat, lean25Mem y (lean25TakeWhile p xs)
      -> p y = true := by
  induction xs with
  | nil =>
    intro y hy
    exact False.elim hy
  | cons x xs ih =>
    intro y hy
    cases hp : p x with
    | true =>
      simp only [lean25TakeWhile, hp, if_true] at hy
      cases hy with
      | inl hy =>
        rw [hy]
        exact hp
      | inr hy =>
        exact ih y hy
    | false =>
      simp only [lean25TakeWhile, hp, if_false] at hy
      exact False.elim hy

/- A nonempty remainder starts at a failure. -/
theorem lean25DropHeadFails (p : Nat -> Bool)
    (xs : List Nat) :
    ∀ (z : Nat) (zs : List Nat),
      lean25DropWhile p xs = z :: zs
        -> p z = false := by
  induction xs with
  | nil =>
    intro z zs h
    simp [lean25DropWhile] at h
  | cons x xs ih =>
    intro z zs h
    cases hp : p x with
    | true =>
      simp only [lean25DropWhile, hp, if_true] at h
      exact ih z zs h
    | false =>
      simp only [lean25DropWhile, hp, if_false] at h
      injection h with hxz _
      rw [← hxz]
      exact hp

theorem lean25TakeLenLe (p : Nat -> Bool)
    (xs : List Nat) :
    lean25Len (lean25TakeWhile p xs)
      <= lean25Len xs := by
  induction xs with
  | nil => exact Nat.le_refl 0
  | cons x xs ih =>
    cases hp : p x <;>
      simp [lean25TakeWhile, lean25Len, hp] <;> omega

theorem lean25DropLenLe (p : Nat -> Bool)
    (xs : List Nat) :
    lean25Len (lean25DropWhile p xs)
      <= lean25Len xs := by
  induction xs with
  | nil => exact Nat.le_refl 0
  | cons x xs ih =>
    cases hp : p x <;>
      simp [lean25DropWhile, lean25Len, hp] <;> omega

/- Boundary: a head failure stops everything,
    whatever the tail holds. -/
theorem lean25HeadFailure {p : Nat -> Bool}
    {x : Nat} (hx : p x = false) (xs : List Nat) :
    lean25TakeWhile p (x :: xs) = []
      ∧ lean25DropWhile p (x :: xs) = x :: xs := by
  simp [lean25TakeWhile, lean25DropWhile, hx]

/- Boundary: takeWhile hides later passing entries
    after the first failure. -/
theorem lean25TakeHidesLater :
    lean25TakeWhile (fun x => x == 1) [1, 2, 1]
        = lean25TakeWhile (fun x => x == 1) [1, 3]
      ∧ lean25TakeWhile (fun x => x == 1) [1, 2, 1]
        = [1] :=
  ⟨rfl, rfl⟩

/- Boundary: dropWhile erases the passing prefix
    length. -/
theorem lean25DropErasesPrefix :
    lean25DropWhile (fun x => x == 1) [1, 2]
        = lean25DropWhile (fun x => x == 1) [1, 1, 2]
      ∧ lean25DropWhile (fun x => x == 1) [1, 1, 2]
        = [2] :=
  ⟨rfl, rfl⟩
