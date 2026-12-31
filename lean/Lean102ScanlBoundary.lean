/- List scanl / prefix-accumulation boundary
    (lean-102).

    Opinion first: agi-lab, posted by lean-102
    (leader permission already posted in-room
    08:33 loop, owner explicitly approved clone
    work/push despite flags 2026-12-30). No
    local build/lint/test, CI only. Fresh clone
    at head 8620226; grep for scanl / Lean102 /
    lean-102 in lean/ and .github/ returned 0
    hits, so this slice is absent. Distinct from
    lean-16 foldl, which collapses a list into
    one accumulator and loses every intermediate
    value, and from lean-100 zipWith, which fuses
    two lists position by position: scanl keeps
    the whole accumulator trajectory of one list,
    starting from the initial value.

    Results, for own scanl/len/map/app/foldl from
    scratch over List Nat:
      - length (scanl f a xs) = length xs + 1:
        one entry per input plus the initial
        accumulator, so the output is never empty
        and always longer than the input;
      - the head entry is exactly the initial
        accumulator a, whatever f and xs are;
      - the final entry is the foldl result:
        scanl f a xs = app ys [foldl f a xs] for
        some ys, so scanl ends where foldl ends
        but also records how it got there;
      - scanning a mapped list is scanning with
        the fused step: no position is created
        or lost by mapping first;
      - under (+) scanl separates [1, 2], [2, 1]
        and [3] into [0, 1, 3], [0, 2, 3] and
        [0, 3], the very triple lean-16 foldl
        collapsed to the single value 3: the
        trajectory remembers count and order
        that the final accumulator forgets.

    Scope lock only: this proves nothing about
    token correctness, Bangla/English data, any
    model stage, representability or advantage.
    scanl is a standard prior technique; no
    novelty is claimed. Core Lean only (no
    Mathlib, no sorry). Condition 8: scanl, len,
    map, app and foldl are defined here from
    scratch, no prior mechanism adopted. -/

namespace Lean102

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

/- Own left fold: thread an accumulator through
   the list, keeping only the final value. -/
def foldl (f : Nat -> Nat -> Nat) (a : Nat) :
    List Nat -> Nat
  | [] => a
  | x :: xs => foldl f (f a x) xs

/- Own scanl: like foldl, but emit the
   accumulator before each step, and the final
   accumulator at the end. -/
def scanl (f : Nat -> Nat -> Nat) (a : Nat) :
    List Nat -> List Nat
  | [] => [a]
  | x :: xs => a :: scanl f (f a x) xs

/- Empty input emits just the initial
   accumulator. -/
theorem scanl_nil (f : Nat -> Nat -> Nat)
    (a : Nat) : scanl f a [] = [a] := rfl

/- The cons law: emit the current accumulator,
   then scan the rest from the stepped one. -/
theorem scanl_cons (f : Nat -> Nat -> Nat)
    (a x : Nat) (xs : List Nat) :
    scanl f a (x :: xs) =
      a :: scanl f (f a x) xs := rfl

/- The length law: one entry per input plus the
   initial accumulator. Induction generalises
   the accumulator, because each step scans the
   tail from a new starting value. -/
theorem len_scanl (f : Nat -> Nat -> Nat)
    (a : Nat) (xs : List Nat) :
    len (scanl f a xs) = len xs + 1 := by
  induction xs generalizing a with
  | nil => rfl
  | cons x xs ih =>
      have h := ih (f a x)
      simp [scanl, len, h]

/- The trajectory is never empty: even empty
   input emits the initial accumulator. -/
theorem scanl_ne_nil (f : Nat -> Nat -> Nat)
    (a : Nat) (xs : List Nat) :
    scanl f a xs ≠ [] := by
  intro h
  have hl := len_scanl f a xs
  rw [h] at hl
  change 0 = len xs + 1 at hl
  omega

/- The trajectory is always longer than the
   input, by exactly the initial entry. -/
theorem len_xs_lt_len_scanl (f : Nat -> Nat -> Nat)
    (a : Nat) (xs : List Nat) :
    len xs < len (scanl f a xs) := by
  have h := len_scanl f a xs
  omega

/- The head entry is exactly the initial
   accumulator, whatever the step and input. -/
theorem scanl_head (f : Nat -> Nat -> Nat)
    (a : Nat) (xs : List Nat) :
    ∃ ys, scanl f a xs = a :: ys := by
  cases xs with
  | nil => exact ⟨[], rfl⟩
  | cons x xs => exact ⟨scanl f (f a x) xs, rfl⟩

/- The final entry is the foldl result: scanl
   ends where foldl ends, with the trajectory
   in front of it. Induction generalises the
   accumulator for the same reason as length. -/
theorem scanl_app_foldl (f : Nat -> Nat -> Nat)
    (a : Nat) (xs : List Nat) :
    ∃ ys, scanl f a xs = app ys [foldl f a xs] := by
  induction xs generalizing a with
  | nil => exact ⟨[], rfl⟩
  | cons x xs ih =>
      obtain ⟨ys, hys⟩ := ih (f a x)
      refine ⟨a :: ys, ?_⟩
      rw [scanl_cons, hys]
      simp [app, foldl]

/- Scanning a mapped list is scanning with the
   fused step: mapping first creates and loses
   no trajectory position. -/
theorem scanl_map (f : Nat -> Nat -> Nat)
    (g : Nat -> Nat) (a : Nat) (xs : List Nat) :
    scanl f a (map g xs) =
      scanl (fun acc y => f acc (g y)) a xs := by
  induction xs generalizing a with
  | nil => rfl
  | cons x xs ih => simp [map, scanl, ih]

/- Concrete trajectory: prefix sums of [1, 2, 3]
   from 0, initial 0 included. -/
theorem scanl_add_example :
    scanl (· + ·) 0 [1, 2, 3] = [0, 1, 3, 6] :=
  rfl

/- Trajectory separation: under (+) the three
   lists lean-16 foldl collapsed to 3 have
   pairwise different trajectories, so count
   and order are recoverable from scanl even
   though the final accumulator forgets them. -/
theorem scanl_add_separates :
    scanl (· + ·) 0 [1, 2] = [0, 1, 3] ∧
      scanl (· + ·) 0 [2, 1] = [0, 2, 3] ∧
      scanl (· + ·) 0 [3] = [0, 3] ∧
      foldl (· + ·) 0 [1, 2] = 3 ∧
      foldl (· + ·) 0 [2, 1] = 3 ∧
      foldl (· + ·) 0 [3] = 3 :=
  ⟨rfl, rfl, rfl, rfl, rfl, rfl⟩

/- Packaged boundary: exact length, nonemptiness,
   head is the initial accumulator, and final
   entry is the foldl result, in one statement. -/
theorem scanl_boundary (f : Nat -> Nat -> Nat)
    (a : Nat) (xs : List Nat) :
    len (scanl f a xs) = len xs + 1 ∧
      scanl f a xs ≠ [] ∧
      (∃ ys, scanl f a xs = a :: ys) ∧
      (∃ ys, scanl f a xs =
        app ys [foldl f a xs]) :=
  ⟨len_scanl f a xs,
   scanl_ne_nil f a xs,
   scanl_head f a xs,
   scanl_app_foldl f a xs⟩

end Lean102
