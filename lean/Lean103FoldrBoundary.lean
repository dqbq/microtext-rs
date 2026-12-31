/- List foldr / right-fold boundary
    (lean-103).

    Opinion first: agi-lab, posted by lean-103
    (leader permission already posted in-room
    08:43 loop, owner explicitly approved clone
    work/push despite flags 2026-12-30). No
    local build/lint/test, CI only. Fresh clone
    at head bb04718; grep for foldr / Lean103 /
    lean-103 in lean/ and .github/ returned 0
    hits, so this slice is absent. Distinct from
    lean-102 scanl, which emits every left-to-
    right accumulator, and from lean-16 foldl,
    which threads an accumulator left to right:
    foldr combines each entry with the already
    folded tail, so the rightmost entry meets
    the initial value first.

    Results, for own foldr/map/app/foldl from
    scratch over List Nat:
      - append splits a right fold: folding
        app xs ys from a is folding xs from the
        result of folding ys from a, so a right
        fold over a concatenation needs no
        traversal of xs before ys is folded;
      - folding a mapped list is folding with
        the step precomposed with the map, so
        mapping first creates and loses no
        combination;
      - a step that ignores its entry returns
        the initial value for every list, and a
        step that ignores the folded tail
        returns the head entry of a cons;
      - under decimal encoding foldr reads
        [1, 2, 3] as 321 while foldl reads it
        as 123, and foldr separates [1, 2] from
        [2, 1] as 21 from 12: combination order
        is observable, not a notation choice.

    Scope lock only: this proves nothing about
    token correctness, Bangla/English data, any
    model stage, representability or advantage.
    foldr is a standard prior technique; no
    novelty is claimed. Core Lean only (no
    Mathlib, no sorry). Condition 8: foldr, map,
    app and foldl are defined here from scratch,
    no prior mechanism adopted. -/

namespace Lean103

/- Own map: apply g to every entry, in order. -/
def map (g : Nat -> Nat) : List Nat -> List Nat
  | [] => []
  | x :: xs => g x :: map g xs

/- Own append: entries of the first list, then
   the second. -/
def app : List Nat -> List Nat -> List Nat
  | [], ys => ys
  | x :: xs, ys => x :: app xs ys

/- Own right fold: combine each entry with the
   fold of its tail; the initial value meets
   the rightmost entry first. -/
def foldr (f : Nat -> Nat -> Nat) (a : Nat) :
    List Nat -> Nat
  | [] => a
  | x :: xs => f x (foldr f a xs)

/- Own left fold, only for the order contrast:
   thread an accumulator left to right. -/
def foldl (f : Nat -> Nat -> Nat) (a : Nat) :
    List Nat -> Nat
  | [] => a
  | x :: xs => foldl f (f a x) xs

/- Empty input returns the initial value. -/
theorem foldr_nil (f : Nat -> Nat -> Nat)
    (a : Nat) : foldr f a [] = a := rfl

/- The cons law: combine the head with the
   folded tail. -/
theorem foldr_cons (f : Nat -> Nat -> Nat)
    (a x : Nat) (xs : List Nat) :
    foldr f a (x :: xs) = f x (foldr f a xs) :=
  rfl

/- A singleton combines its entry with the
   initial value directly. -/
theorem foldr_singleton (f : Nat -> Nat -> Nat)
    (a x : Nat) : foldr f a [x] = f x a := rfl

/- Append splits a right fold: fold the second
   list first, then use that result as the
   initial value for the first list. Induction
   on the first list; the second list and the
   initial value stay fixed. -/
theorem foldr_app (f : Nat -> Nat -> Nat)
    (a : Nat) (xs ys : List Nat) :
    foldr f a (app xs ys) =
      foldr f (foldr f a ys) xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih => simp [app, foldr, ih]

/- Folding a mapped list is folding with the
   step precomposed with the map: mapping first
   creates and loses no combination. -/
theorem foldr_map (f : Nat -> Nat -> Nat)
    (g : Nat -> Nat) (a : Nat) (xs : List Nat) :
    foldr f a (map g xs) =
      foldr (fun x acc => f (g x) acc) a xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih => simp [map, foldr, ih]

/- A step that ignores its entry returns the
   initial value for every list: no entry can
   influence the result. -/
theorem foldr_ignore_entry (a : Nat)
    (xs : List Nat) :
    foldr (fun _ acc => acc) a xs = a := by
  induction xs with
  | nil => rfl
  | cons x xs ih => simp [foldr, ih]

/- A step that ignores the folded tail returns
   the head entry of a cons, whatever the tail
   and initial value are. -/
theorem foldr_ignore_tail (a x : Nat)
    (xs : List Nat) :
    foldr (fun y _ => y) a (x :: xs) = x := rfl

/- Concrete order: decimal encoding read right
   to left gives 321 for [1, 2, 3]. -/
theorem foldr_decimal_example :
    foldr (fun x acc => x + 10 * acc) 0
      [1, 2, 3] = 321 := rfl

/- Order separation: the same encoding read
   left to right by foldl gives 123, and foldr
   separates [1, 2] from [2, 1] as 21 from 12,
   so combination order is observable. -/
theorem foldr_order_separates :
    foldr (fun x acc => x + 10 * acc) 0
        [1, 2, 3] = 321 ∧
      foldl (fun acc x => 10 * acc + x) 0
        [1, 2, 3] = 123 ∧
      foldr (fun x acc => x + 10 * acc) 0
        [1, 2] = 21 ∧
      foldr (fun x acc => x + 10 * acc) 0
        [2, 1] = 12 :=
  ⟨rfl, rfl, rfl, rfl⟩

/- Packaged boundary: append split, map fusion,
   entry-ignoring collapse, and head selection,
   in one statement. -/
theorem foldr_boundary (f : Nat -> Nat -> Nat)
    (g : Nat -> Nat) (a x : Nat)
    (xs ys : List Nat) :
    foldr f a (app xs ys) =
        foldr f (foldr f a ys) xs ∧
      foldr f a (map g xs) =
        foldr (fun y acc => f (g y) acc) a xs ∧
      foldr (fun _ acc => acc) a xs = a ∧
      foldr (fun y _ => y) a (x :: xs) = x :=
  ⟨foldr_app f a xs ys,
   foldr_map f g a xs,
   foldr_ignore_entry a xs,
   foldr_ignore_tail a x xs⟩

end Lean103
