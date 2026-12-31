/- List scanr / suffix-accumulation boundary
    (lean-104).

    Opinion first: agi-lab, posted by lean-104
    (leader permission already posted in-room
    08:51 loop, owner explicitly approved clone
    work/push despite flags 2026-12-30). No
    local build/lint/test, CI only. Fresh clone
    at head 21546e3; grep for scanr / Lean104 /
    lean-104 in lean/ and .github/ returned 0
    hits, so this slice is absent. Distinct from
    lean-102 scanl, which emits prefix
    accumulators left to right starting from the
    initial value, and from lean-103 foldr,
    which collapses a list into the single
    right-fold value: scanr emits every suffix
    fold, so the head entry is the foldr result
    and the last entry is the initial value.

    Results, for own scanr/headOr/foldr/len/map/
    app from scratch over List Nat:
      - length (scanr f a xs) = length xs + 1:
        one entry per suffix plus the initial
        value, so the output is never empty and
        always longer than the input;
      - the head entry is exactly foldr f a xs:
        scanr starts where foldr ends, but also
        records every shorter suffix fold behind
        it, ending in the initial value a;
      - scanning a mapped list is scanning with
        the step precomposed with the map, so
        mapping first creates and loses no suffix
        position;
      - under (+) scanr separates [1, 2], [2, 1]
        and [3] into [3, 2, 0], [3, 1, 0] and
        [3, 0], the very triple foldr collapsed
        to the single value 3: the suffix
        trajectory remembers count and order that
        the final fold forgets, and under decimal
        encoding scanr reads [1, 2, 3] as the
        suffix encodings [321, 32, 3, 0].

    Scope lock only: this proves nothing about
    token correctness, Bangla/English data, any
    model stage, representability or advantage.
    scanr is a standard prior technique; no
    novelty is claimed. Core Lean only (no
    Mathlib, no sorry). Condition 8: scanr,
    headOr, foldr, len, map and app are defined
    here from scratch, no prior mechanism
    adopted. -/

namespace Lean104

/- Own length: one plus the length of the rest. -/
def len : List Nat -> Nat
  | [] => 0
  | _ :: xs => len xs + 1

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

/- Own head with default: the first entry, or
   the default for the empty list. -/
def headOr (a : Nat) : List Nat -> Nat
  | [] => a
  | y :: _ => y

/- Own scanr: emit the fold of every suffix,
   longest first; each entry combines its head
   with the head of the scan of its tail, and
   the initial value closes the trajectory. -/
def scanr (f : Nat -> Nat -> Nat) (a : Nat) :
    List Nat -> List Nat
  | [] => [a]
  | x :: xs =>
      f x (headOr a (scanr f a xs)) ::
        scanr f a xs

/- Empty input emits just the initial value. -/
theorem scanr_nil (f : Nat -> Nat -> Nat)
    (a : Nat) : scanr f a [] = [a] := rfl

/- The cons law: combine the head with the
   first suffix fold of the tail, then emit
   the whole scan of the tail behind it. -/
theorem scanr_cons (f : Nat -> Nat -> Nat)
    (a x : Nat) (xs : List Nat) :
    scanr f a (x :: xs) =
      f x (headOr a (scanr f a xs)) ::
        scanr f a xs := rfl

/- The head of a cons is its first entry; the
   default only fires on the empty list. -/
theorem headOr_cons (a y : Nat) (ys : List Nat) :
    headOr a (y :: ys) = y := rfl

/- The head of a scan is the fold of the whole
   list: the default is never reached, because
   a scan always emits at least the initial
   value. -/
theorem headOr_scanr (f : Nat -> Nat -> Nat)
    (a : Nat) (xs : List Nat) :
    headOr a (scanr f a xs) = foldr f a xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
      simp [scanr, headOr_cons, foldr, ih]

/- The length law: one entry per suffix plus
   the initial value. -/
theorem len_scanr (f : Nat -> Nat -> Nat)
    (a : Nat) (xs : List Nat) :
    len (scanr f a xs) = len xs + 1 := by
  induction xs with
  | nil => rfl
  | cons x xs ih => simp [scanr, len, ih]

/- The trajectory is never empty: even empty
   input emits the initial value. -/
theorem scanr_ne_nil (f : Nat -> Nat -> Nat)
    (a : Nat) (xs : List Nat) :
    scanr f a xs ≠ [] := by
  intro h
  have hl := len_scanr f a xs
  rw [h] at hl
  change 0 = len xs + 1 at hl
  omega

/- The trajectory is always longer than the
   input, by exactly the initial entry. -/
theorem len_xs_lt_len_scanr (f : Nat -> Nat -> Nat)
    (a : Nat) (xs : List Nat) :
    len xs < len (scanr f a xs) := by
  have h := len_scanr f a xs
  omega

/- The head entry is exactly the foldr result:
   scanr starts where foldr ends, with every
   shorter suffix fold behind it. -/
theorem scanr_head_foldr (f : Nat -> Nat -> Nat)
    (a : Nat) (xs : List Nat) :
    ∃ ys, scanr f a xs = foldr f a xs :: ys := by
  cases xs with
  | nil => exact ⟨[], rfl⟩
  | cons x xs =>
      exact ⟨scanr f a xs,
        by simp [scanr, foldr, headOr_scanr]⟩

/- The final entry is the initial value: the
   empty suffix folds to a, and it closes the
   trajectory. -/
theorem scanr_app_initial (f : Nat -> Nat -> Nat)
    (a : Nat) (xs : List Nat) :
    ∃ ys, scanr f a xs = app ys [a] := by
  induction xs with
  | nil => exact ⟨[], rfl⟩
  | cons x xs ih =>
      obtain ⟨ys, hys⟩ := ih
      refine ⟨f x (headOr a (scanr f a xs)) :: ys, ?_⟩
      simp [scanr, app, hys]

/- Scanning a mapped list is scanning with the
   step precomposed with the map: mapping first
   creates and loses no suffix position. -/
theorem scanr_map (f : Nat -> Nat -> Nat)
    (g : Nat -> Nat) (a : Nat) (xs : List Nat) :
    scanr f a (map g xs) =
      scanr (fun y acc => f (g y) acc) a xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih => simp [map, scanr, ih]

/- Concrete trajectory: suffix sums of [1, 2, 3]
   from 0, initial 0 included last. -/
theorem scanr_add_example :
    scanr (· + ·) 0 [1, 2, 3] = [6, 5, 3, 0] :=
  rfl

/- Trajectory separation: under (+) the three
   lists foldr collapsed to 3 have pairwise
   different suffix trajectories, and decimal
   encoding exposes every suffix of [1, 2, 3]
   as 321, 32, 3, 0, so count and order are
   recoverable from scanr even though the
   final fold forgets them. -/
theorem scanr_add_separates :
    scanr (· + ·) 0 [1, 2] = [3, 2, 0] ∧
      scanr (· + ·) 0 [2, 1] = [3, 1, 0] ∧
      scanr (· + ·) 0 [3] = [3, 0] ∧
      foldr (· + ·) 0 [1, 2] = 3 ∧
      foldr (· + ·) 0 [2, 1] = 3 ∧
      foldr (· + ·) 0 [3] = 3 ∧
      scanr (fun x acc => x + 10 * acc) 0
        [1, 2, 3] = [321, 32, 3, 0] :=
  ⟨rfl, rfl, rfl, rfl, rfl, rfl, rfl⟩

/- Packaged boundary: exact length, nonemptiness,
   head is the foldr result, final entry is the
   initial value, and map fusion, in one
   statement. -/
theorem scanr_boundary (f : Nat -> Nat -> Nat)
    (g : Nat -> Nat) (a : Nat) (xs : List Nat) :
    len (scanr f a xs) = len xs + 1 ∧
      scanr f a xs ≠ [] ∧
      (∃ ys, scanr f a xs = foldr f a xs :: ys) ∧
      (∃ ys, scanr f a xs = app ys [a]) ∧
      scanr f a (map g xs) =
        scanr (fun y acc => f (g y) acc) a xs :=
  ⟨len_scanr f a xs,
   scanr_ne_nil f a xs,
   scanr_head_foldr f a xs,
   scanr_app_initial f a xs,
   scanr_map f g a xs⟩

end Lean104
