/- List foldl / accumulator boundary (lean-16).

    Opinion first: agi-lab #1429 (leader permission
    brainGAS #1426, owner approved whole team / everyone
    pushes and clone/push despite flags 2026-12-30).
    Fresh own clone at 4635e28, no local build/lint/test,
    CI only. Distinct from lean-15 filter (keeps/drops
    entries), lean-14 map (changes values) and lean-13
    reverse (changes order): a left fold collapses a
    whole list into one accumulator, and its induction
    only goes through when the accumulator is
    generalised -- the fixed-accumulator statement is
    not inductive.

    Results, for own foldl/sum/append from scratch:
      - foldl (+) acc xs = acc + sum xs for every acc
        (the generalised accumulator invariant), hence
        foldl (+) 0 xs = sum xs;
      - foldl f acc (append xs ys) =
        foldl f (foldl f acc xs) ys for every step f:
        a fold can be split at any append boundary and
        resumed from the intermediate accumulator;
      - collapse is a property of the step, not the
        fold: (+) sends [1,2], [2,1] and [3] all to 3,
        so count, order and the entries themselves are
        unrecoverable from the result, while the digit
        step (acc * 10 + x) separates [1,2] from [2,1];
      - empty input certifies nothing about the step:
        (+) and (fun acc _ => acc + 1) agree on [] for
        every accumulator yet differ on [0].

    Scope lock only: this proves nothing about token
    correctness, Bangla/English data, any model stage,
    representability or advantage. Folding / accumulation
    is a standard prior technique; no novelty is claimed.
    Core Lean only (no Mathlib, no sorry). Condition 8:
    foldl, sum and append are defined here from scratch,
    no prior mechanism adopted. -/

/- Own left fold: thread an accumulator through the
    list from the left, one step per entry. -/
def lean16Foldl (f : Nat -> Nat -> Nat) (acc : Nat) :
    List Nat -> Nat
  | [] => acc
  | x :: xs => lean16Foldl f (f acc x) xs

/- Own sum: head plus sum of the rest (the rightward
    recursion the left fold must agree with). -/
def lean16Sum : List Nat -> Nat
  | [] => 0
  | x :: xs => x + lean16Sum xs

/- Own append: entries of the first list, then the
    second. -/
def lean16App : List Nat -> List Nat -> List Nat
  | [], ys => ys
  | x :: xs, ys => x :: lean16App xs ys

/- The generalised accumulator invariant: folding (+)
    from any starting accumulator adds exactly the sum.
    Induction must generalise acc; with acc fixed at 0
    the cons step needs the statement at acc + x. -/
theorem lean16foldl_add_acc (acc : Nat)
    (xs : List Nat) :
    lean16Foldl (fun a b => a + b) acc xs =
      acc + lean16Sum xs := by
  induction xs generalizing acc with
  | nil => rfl
  | cons x xs ih =>
      have h := ih (acc + x)
      simp [lean16Foldl, lean16Sum, h]
      omega

/- Starting from 0, the left fold is the sum. -/
theorem lean16foldl_add_zero (xs : List Nat) :
    lean16Foldl (fun a b => a + b) 0 xs =
      lean16Sum xs := by
  have h := lean16foldl_add_acc 0 xs
  simpa using h

/- A fold splits at any append boundary, for every
    step function: fold the first part, resume from
    that accumulator on the second. Induction again
    generalises the accumulator. -/
theorem lean16foldl_app (f : Nat -> Nat -> Nat)
    (acc : Nat) (xs ys : List Nat) :
    lean16Foldl f acc (lean16App xs ys) =
      lean16Foldl f (lean16Foldl f acc xs) ys := by
  induction xs generalizing acc with
  | nil => rfl
  | cons x xs ih =>
      simp [lean16App, lean16Foldl, ih]

/- Collapse under (+): [1,2], [2,1] and [3] all fold
    to 3 although they are pairwise different lists, so
    neither count, order nor entries can be recovered
    from the folded value. -/
theorem lean16foldl_add_collapses :
    lean16Foldl (fun a b => a + b) 0 [1, 2] = 3 ∧
    lean16Foldl (fun a b => a + b) 0 [2, 1] = 3 ∧
    lean16Foldl (fun a b => a + b) 0 [3] = 3 ∧
    ([1, 2] : List Nat) ≠ [2, 1] ∧
    ([1, 2] : List Nat) ≠ [3] := by
  decide

/- The fold itself is order-sensitive: the digit step
    separates [1,2] (12) from [2,1] (21), the very pair
    (+) collapsed above. Information loss belongs to
    the step function, not to folding. -/
theorem lean16foldl_digit_separates :
    lean16Foldl (fun a b => a * 10 + b) 0 [1, 2] = 12 ∧
    lean16Foldl (fun a b => a * 10 + b) 0 [2, 1] = 21 := by
  decide

/- Empty input certifies nothing about the step: (+)
    and "ignore the entry, add one" agree on [] at
    every accumulator, yet differ already on [0]. -/
theorem lean16foldl_empty_certifies_nothing :
    ∃ f g : Nat -> Nat -> Nat,
      (∀ acc, lean16Foldl f acc [] =
        lean16Foldl g acc []) ∧
      lean16Foldl f 0 [0] ≠ lean16Foldl g 0 [0] :=
  ⟨fun a b => a + b, fun a _ => a + 1,
    fun _ => rfl, by decide⟩
