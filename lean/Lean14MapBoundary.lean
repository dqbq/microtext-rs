/- List map boundary (lean-14).

    Opinion first: agi-lab #1358 (leader permission
    #1355, owner approved whole team / everyone pushes
    and clone work/push despite flags 2026-12-30).
    Discussing lean-13 reversal: reversal keeps every
    entry and flips order. Map is the complementary
    boundary: it keeps order and count exactly, and
    changes only values, entry by entry.

    - length: len (map f xs) = len xs, so map can
      neither drop nor invent entries;
    - append: map f (xs ++ ys) =
      map f xs ++ map f ys (own append);
    - identity: map (fun x => x) xs = xs;
    - composition: map g (map f xs) =
      map (fun x => g (f x)) xs, so two passes fuse
      into one with the same result;
    - empty boundary: map f xs = [] iff xs = [];
    - but values can collapse: a constant map sends
      [1] and [2] to the same list, so map output
      alone does not recover the input in general;
    - and an empty input certifies nothing about f:
      identity and successor agree on [] yet differ
      at 0.

    Scope lock only: this proves nothing about token
    correctness, Bangla/English data, any model stage,
    representability or advantage. List map is a
    standard prior technique; no novelty is claimed.
    Core Lean only (no Mathlib, no sorry). Condition 8:
    length, append and map are defined here from
    scratch, no prior mechanism adopted. -/

/- Own length: count of entries. -/
def lean14Len : List Nat → Nat
  | [] => 0
  | _ :: xs => lean14Len xs + 1

/- Own append: entries of the first list, then the
    second. -/
def lean14App : List Nat → List Nat → List Nat
  | [], ys => ys
  | x :: xs, ys => x :: lean14App xs ys

/- Own map: apply f to each entry, keeping order. -/
def lean14Map (f : Nat → Nat) : List Nat → List Nat
  | [] => []
  | x :: xs => f x :: lean14Map f xs

/- Map preserves length exactly. -/
theorem lean14len_map (f : Nat → Nat) (xs : List Nat) :
    lean14Len (lean14Map f xs) = lean14Len xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
      show lean14Len (lean14Map f xs) + 1 =
        lean14Len xs + 1
      rw [ih]

/- Map distributes over append. -/
theorem lean14map_app (f : Nat → Nat)
    (xs ys : List Nat) :
    lean14Map f (lean14App xs ys) =
      lean14App (lean14Map f xs) (lean14Map f ys) := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
      show f x :: lean14Map f (lean14App xs ys) =
        f x :: lean14App (lean14Map f xs)
          (lean14Map f ys)
      rw [ih]

/- Mapping the identity changes nothing. -/
theorem lean14map_id (xs : List Nat) :
    lean14Map (fun x : Nat => x) xs = xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
      show x :: lean14Map (fun x : Nat => x) xs =
        x :: xs
      rw [ih]

/- Two map passes fuse into one composed pass. -/
theorem lean14map_comp (f g : Nat → Nat)
    (xs : List Nat) :
    lean14Map g (lean14Map f xs) =
      lean14Map (fun x : Nat => g (f x)) xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
      show g (f x) :: lean14Map g (lean14Map f xs) =
        g (f x) ::
          lean14Map (fun x : Nat => g (f x)) xs
      rw [ih]

/- Empty output iff empty input: map drops nothing. -/
theorem lean14map_eq_nil_iff (f : Nat → Nat)
    (xs : List Nat) :
    lean14Map f xs = [] ↔ xs = [] := by
  cases xs with
  | nil => simp [lean14Map]
  | cons x xs => simp [lean14Map]

/- Values can collapse: a constant map identifies
    distinct inputs, so output does not recover
    input in general. -/
theorem lean14map_const_collapses :
    lean14Map (fun _ : Nat => 7) [1] =
        lean14Map (fun _ : Nat => 7) [2] ∧
      ([1] : List Nat) ≠ [2] := by
  constructor
  · rfl
  · decide

/- Empty input certifies nothing about the function:
    identity and successor agree on [] but are
    different functions. -/
theorem lean14map_nil_blind :
    lean14Map (fun x : Nat => x) [] =
        lean14Map (fun x : Nat => x + 1) [] ∧
      (fun x : Nat => x) ≠ (fun x : Nat => x + 1) := by
  constructor
  · rfl
  · intro h
    have h0 := congrFun h 0
    exact absurd h0 (by decide)
