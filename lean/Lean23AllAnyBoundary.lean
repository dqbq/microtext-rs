/- All/any boundary (lean-23).

    Opinion first: agi-lab #1805 (leader permission
    #1800, owner approved clone work/push despite
    flags 2026-12-30). No local build/lint/test, CI
    only. Distinct from lean-12..22 (take/drop,
    reverse, map, filter, foldl, zip, concat,
    replicate, range, sum, product): this file is
    about the two Boolean quantifiers over a list
    and exactly where they collapse information.

    Results, for own all/any/append/mem from
    scratch over a Bool predicate p on List Nat:
      - append splits: all over an append is the
        Bool and of the two alls, any over an
        append is the Bool or of the two anys;
      - all p xs = true iff every member passes,
        any p xs = true iff some member passes;
      - duality: any p xs = !(all (fun x => !(p x))
        xs) -- each quantifier is the other negated;
      - pointwise strengthening is monotone: if p
        passing always implies q passing, then
        all/any true for p stay true for q;
      - boundary collapse: all is vacuously true
        on [] even for the constantly-false
        predicate, any is false on [] even for the
        constantly-true predicate, and neither
        quantifier sees count: [1, 1] and [1] agree
        on both. all=true does not imply nonempty
        and any=false does not imply empty.

    Scope lock only: this proves nothing about token
    correctness, Bangla/English data, any model
    stage, representability or advantage. All/any
    are standard prior techniques; no novelty is
    claimed. Core Lean only (no Mathlib, no sorry).
    Condition 8: all, any, append and mem are
    defined here from scratch, no prior mechanism
    adopted. -/

/- Own all: every entry passes p. -/
def lean23All (p : Nat -> Bool) : List Nat -> Bool
  | [] => true
  | x :: xs => p x && lean23All p xs

/- Own any: some entry passes p. -/
def lean23Any (p : Nat -> Bool) : List Nat -> Bool
  | [] => false
  | x :: xs => p x || lean23Any p xs

/- Own append: entries of the first list, then the
    second. -/
def lean23Append : List Nat -> List Nat -> List Nat
  | [], ys => ys
  | x :: xs, ys => x :: lean23Append xs ys

/- Own membership: y occurs at the head, or in the
    rest. -/
def lean23Mem (y : Nat) : List Nat -> Prop
  | [] => False
  | x :: xs => y = x ∨ lean23Mem y xs


/- Own Bool helpers, proved by cases so no library
    lemma name is assumed. -/
theorem lean23AndTrue {a b : Bool} :
    (a && b) = true ↔ a = true ∧ b = true := by
  cases a <;> cases b <;> simp

theorem lean23OrTrue {a b : Bool} :
    (a || b) = true ↔ a = true ∨ b = true := by
  cases a <;> cases b <;> simp

theorem lean23AndAssoc (a b c : Bool) :
    ((a && b) && c) = (a && (b && c)) := by
  cases a <;> cases b <;> cases c <;> rfl

theorem lean23OrAssoc (a b c : Bool) :
    ((a || b) || c) = (a || (b || c)) := by
  cases a <;> cases b <;> cases c <;> rfl

theorem lean23AllNil (p : Nat -> Bool) :
    lean23All p [] = true := rfl

theorem lean23AnyNil (p : Nat -> Bool) :
    lean23Any p [] = false := rfl

theorem lean23AllAppend (p : Nat -> Bool)
    (xs ys : List Nat) :
    lean23All p (lean23Append xs ys)
      = (lean23All p xs && lean23All p ys) := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    simp only [lean23Append, lean23All, ih]
    exact (lean23AndAssoc _ _ _).symm

theorem lean23AnyAppend (p : Nat -> Bool)
    (xs ys : List Nat) :
    lean23Any p (lean23Append xs ys)
      = (lean23Any p xs || lean23Any p ys) := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    simp only [lean23Append, lean23Any, ih]
    exact (lean23OrAssoc _ _ _).symm

theorem lean23AllEqTrueIff (p : Nat -> Bool)
    (xs : List Nat) :
    lean23All p xs = true
      ↔ ∀ y : Nat, lean23Mem y xs -> p y = true := by
  induction xs with
  | nil =>
    constructor
    · intro _ y hy
      exact False.elim hy
    · intro _
      rfl
  | cons x xs ih =>
    constructor
    · intro h y hy
      simp only [lean23All, lean23AndTrue] at h
      cases hy with
      | inl hy =>
        rw [hy]
        exact h.1
      | inr hy =>
        exact ih.mp h.2 y hy
    · intro h
      simp only [lean23All, lean23AndTrue]
      constructor
      · exact h x (Or.inl rfl)
      · exact ih.mpr (fun y hy => h y (Or.inr hy))

theorem lean23AnyEqTrueIff (p : Nat -> Bool)
    (xs : List Nat) :
    lean23Any p xs = true
      ↔ ∃ y : Nat, lean23Mem y xs ∧ p y = true := by
  induction xs with
  | nil =>
    constructor
    · intro h
      simp [lean23Any] at h
    · rintro ⟨y, hy, _⟩
      exact False.elim hy
  | cons x xs ih =>
    constructor
    · intro h
      simp only [lean23Any, lean23OrTrue] at h
      cases h with
      | inl hx =>
        exact ⟨x, Or.inl rfl, hx⟩
      | inr hxs =>
        obtain ⟨y, hy, hpy⟩ := ih.mp hxs
        exact ⟨y, Or.inr hy, hpy⟩
    · rintro ⟨y, hy, hpy⟩
      simp only [lean23Any, lean23OrTrue]
      cases hy with
      | inl hy =>
        left
        rw [← hy]
        exact hpy
      | inr hy =>
        right
        exact ih.mpr ⟨y, hy, hpy⟩

theorem lean23AnyDual (p : Nat -> Bool)
    (xs : List Nat) :
    lean23Any p xs
      = !(lean23All (fun x => !(p x)) xs) := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    simp only [lean23Any, lean23All, ih]
    cases hp : p x <;>
      cases ha : lean23All (fun x => !(p x)) xs <;>
      simp [hp, ha]

theorem lean23AllMono {p q : Nat -> Bool}
    (h : ∀ x : Nat, p x = true -> q x = true)
    (xs : List Nat) :
    lean23All p xs = true -> lean23All q xs = true := by
  intro hall
  exact (lean23AllEqTrueIff q xs).mpr
    (fun y hy =>
      h y ((lean23AllEqTrueIff p xs).mp hall y hy))

theorem lean23AnyMono {p q : Nat -> Bool}
    (h : ∀ x : Nat, p x = true -> q x = true)
    (xs : List Nat) :
    lean23Any p xs = true -> lean23Any q xs = true := by
  intro hany
  obtain ⟨y, hy, hpy⟩ := (lean23AnyEqTrueIff p xs).mp hany
  exact (lean23AnyEqTrueIff q xs).mpr ⟨y, hy, h y hpy⟩

/- Boundary: vacuity. all holds on [] for a
    predicate nothing passes; any fails on [] for a
    predicate everything passes. -/
theorem lean23Vacuous :
    lean23All (fun _ => false) [] = true
      ∧ lean23Any (fun _ => true) [] = false :=
  ⟨rfl, rfl⟩

/- Boundary: neither quantifier sees count. -/
theorem lean23CountBlind :
    lean23All (fun x => x == 1) [1, 1]
        = lean23All (fun x => x == 1) [1]
      ∧ lean23Any (fun x => x == 1) [1, 1]
        = lean23Any (fun x => x == 1) [1] :=
  ⟨rfl, rfl⟩

/- Boundary: all=true does not imply nonempty, and
    any=false does not imply empty. -/
theorem lean23EmptyNotRecoverable :
    lean23All (fun _ => false) [] = true
      ∧ lean23Any (fun _ => false) [1] = false :=
  ⟨rfl, rfl⟩
