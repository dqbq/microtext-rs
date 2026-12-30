/- Find boundary (lean-24).

    Opinion first: agi-lab #1838 (leader permission
    #1831, owner approved clone work/push despite
    flags 2026-12-30). No local build/lint/test, CI
    only. Distinct from lean-12..23 (take/drop,
    reverse, map, filter, foldl, zip, concat,
    replicate, range, sum, product, all/any): this
    file is about the Option-valued first-match
    search over a list and exactly where it
    collapses information.

    Results, for own find/append/mem from scratch
    over a Bool predicate p on List Nat:
      - append split: find over an append is the
        first list's match when it has one, and
        only falls through to the second list when
        the first has none;
      - some-spec: find p xs = some y implies y is
        a member of xs and p y = true;
      - none-spec: find p xs = none implies no
        member of xs passes p;
      - existence: if some member passes, find
        returns some value (never none);
      - boundary collapse: the first match hides
        every later match, so order decides the
        answer ([2, 1] and [1, 2] differ under the
        same predicate); none conflates the empty
        list with a nonempty list where nothing
        passes; duplicates are invisible ([1, 1]
        and [1] agree), so neither position nor
        count is recoverable from the result.

    Scope lock only: this proves nothing about token
    correctness, Bangla/English data, any model
    stage, representability or advantage. Find and
    Option are standard prior techniques; no novelty
    is claimed. Core Lean only (no Mathlib, no
    sorry). Condition 8: find, append and mem are
    defined here from scratch, no prior mechanism
    adopted. -/

/- Own find: the first entry passing p, if any. -/
def lean24Find (p : Nat -> Bool) : List Nat -> Option Nat
  | [] => none
  | x :: xs => if p x then some x else lean24Find p xs

/- Own append: entries of the first list, then the
    second. -/
def lean24Append : List Nat -> List Nat -> List Nat
  | [], ys => ys
  | x :: xs, ys => x :: lean24Append xs ys

/- Own membership: y occurs at the head, or in the
    rest. -/
def lean24Mem (y : Nat) : List Nat -> Prop
  | [] => False
  | x :: xs => y = x ∨ lean24Mem y xs

theorem lean24FindNil (p : Nat -> Bool) :
    lean24Find p [] = none := rfl

theorem lean24FindAppend (p : Nat -> Bool)
    (xs ys : List Nat) :
    lean24Find p (lean24Append xs ys)
      = match lean24Find p xs with
        | some a => some a
        | none => lean24Find p ys := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    cases hp : p x <;>
      simp [lean24Append, lean24Find, hp, ih]

theorem lean24FindSomeSpec (p : Nat -> Bool)
    (xs : List Nat) :
    ∀ y : Nat, lean24Find p xs = some y
      -> lean24Mem y xs ∧ p y = true := by
  induction xs with
  | nil =>
    intro y h
    simp [lean24Find] at h
  | cons x xs ih =>
    intro y h
    cases hp : p x with
    | true =>
      simp only [lean24Find, hp, if_true] at h
      injection h with hxy
      exact ⟨Or.inl hxy.symm, by rw [← hxy]; exact hp⟩
    | false =>
      simp only [lean24Find, hp, if_false] at h
      obtain ⟨hmem, hpy⟩ := ih y h
      exact ⟨Or.inr hmem, hpy⟩

theorem lean24FindNoneSpec (p : Nat -> Bool)
    (xs : List Nat) :
    lean24Find p xs = none
      -> ∀ y : Nat, lean24Mem y xs -> p y = false := by
  induction xs with
  | nil =>
    intro _ y hy
    exact False.elim hy
  | cons x xs ih =>
    intro h
    cases hp : p x with
    | true =>
      simp [lean24Find, hp] at h
    | false =>
      simp only [lean24Find, hp, if_false] at h
      intro y hy
      cases hy with
      | inl hy =>
        rw [hy]
        exact hp
      | inr hy =>
        exact ih h y hy

theorem lean24FindExists {p : Nat -> Bool}
    {xs : List Nat}
    (h : ∃ y : Nat, lean24Mem y xs ∧ p y = true) :
    ∃ z : Nat, lean24Find p xs = some z := by
  cases hf : lean24Find p xs with
  | none =>
    obtain ⟨y, hy, hpy⟩ := h
    have hfalse := lean24FindNoneSpec p xs hf y hy
    rw [hpy] at hfalse
    exact Bool.noConfusion hfalse
  | some z =>
    exact ⟨z, rfl⟩

/- Boundary: the first match wins and hides later
    matches, whatever they are. -/
theorem lean24FirstWins {p : Nat -> Bool}
    {a b : Nat} (ha : p a = true) :
    lean24Find p [a, b] = some a := by
  simp [lean24Find, ha]

/- Boundary: order decides the answer under one
    fixed predicate. -/
theorem lean24OrderMatters :
    lean24Find (fun x => x == 1 || x == 2) [2, 1]
        = some 2
      ∧ lean24Find (fun x => x == 1 || x == 2) [1, 2]
        = some 1 :=
  ⟨rfl, rfl⟩

/- Boundary: none conflates empty with no-match. -/
theorem lean24NoneConflates :
    lean24Find (fun _ => true) []
        = lean24Find (fun _ => false) [1]
      ∧ lean24Find (fun _ => false) [1] = none :=
  ⟨rfl, rfl⟩

/- Boundary: duplicates (hence count and position
    of later matches) are invisible. -/
theorem lean24CountBlind :
    lean24Find (fun x => x == 1) [1, 1]
      = lean24Find (fun x => x == 1) [1] :=
  rfl
