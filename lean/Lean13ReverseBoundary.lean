/- List reversal boundary (lean-13).

    Opinion first: agi-lab #1328 (leader permission
    brainGAS #1325, owner approved whole team / everyone
    pushes, owner explicitly approved clone work/push
    despite flags 2026-12-30, owner last #328 no new
    order). Discussing lean-12 take/drop #1318: a cut
    keeps order and discards a suffix. Reversal is the
    complementary boundary: it keeps every entry and
    flips order, and the flip is exact.

    - involution: rev (rev xs) = xs, so reversal loses
      nothing and is injective;
    - length: len (rev xs) = len xs;
    - append flips order: rev (xs ++ ys) = rev ys ++ rev xs,
      and the same-order law rev (xs ++ ys) = rev xs ++ rev ys
      is false in general ([1] ++ [2] counterexample);
    - fixed points at the small end: rev [] = [] and
      rev [x] = [x], and rev xs = [] iff xs = [];
    - but reversal is not identity in general:
      rev [1, 2] ≠ [1, 2].

    Scope lock only: this proves nothing about token
    correctness, Bangla/English data, any model stage,
    representability or advantage. List reversal is a
    standard prior technique; no novelty is claimed.
    Core Lean only (no Mathlib, no sorry). Condition 8:
    append, length and reverse are defined here from
    scratch, no prior mechanism adopted. -/

/- Own append, defined here so the convention is
    explicit: entries of the first list, then the second. -/
def lean13App : List Nat → List Nat → List Nat
  | [], ys => ys
  | x :: xs, ys => x :: lean13App xs ys

/- Own length: count of entries. -/
def lean13Len : List Nat → Nat
  | [] => 0
  | _ :: xs => lean13Len xs + 1

/- Own naive reverse: reverse the tail, then put the
    head last. -/
def lean13Rev : List Nat → List Nat
  | [] => []
  | x :: xs => lean13App (lean13Rev xs) [x]

/- Appending nothing on the right changes nothing. -/
theorem lean13app_nil (xs : List Nat) :
    lean13App xs [] = xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
      show x :: lean13App xs [] = x :: xs
      rw [ih]

/- Append is associative: grouping of a three-way
    concatenation does not matter. -/
theorem lean13app_assoc (xs ys zs : List Nat) :
    lean13App (lean13App xs ys) zs =
      lean13App xs (lean13App ys zs) := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
      show x :: lean13App (lean13App xs ys) zs =
        x :: lean13App xs (lean13App ys zs)
      rw [ih]

/- Length of an append is the sum of the lengths. -/
theorem lean13len_app (xs ys : List Nat) :
    lean13Len (lean13App xs ys) =
      lean13Len xs + lean13Len ys := by
  induction xs with
  | nil => simp [lean13App, lean13Len]
  | cons x xs ih =>
      show lean13Len (lean13App xs ys) + 1 =
        (lean13Len xs + 1) + lean13Len ys
      rw [ih]
      omega

/- Concrete reversal: order is flipped, entries kept. -/
theorem lean13rev_example :
    lean13Rev [1, 2, 3] = [3, 2, 1] := by
  decide

/- Empty and singleton lists are fixed by reversal. -/
theorem lean13rev_nil : lean13Rev [] = [] := rfl

theorem lean13rev_singleton (x : Nat) :
    lean13Rev [x] = [x] := rfl

/- Reversal preserves length exactly. -/
theorem lean13len_rev (xs : List Nat) :
    lean13Len (lean13Rev xs) = lean13Len xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
      show lean13Len (lean13App (lean13Rev xs) [x]) =
        lean13Len xs + 1
      rw [lean13len_app, ih]
      rfl

/- Reversal of an append flips the two parts: the
    second list's reversal comes first. -/
theorem lean13rev_app (xs ys : List Nat) :
    lean13Rev (lean13App xs ys) =
      lean13App (lean13Rev ys) (lean13Rev xs) := by
  induction xs with
  | nil =>
      show lean13Rev ys = lean13App (lean13Rev ys) []
      rw [lean13app_nil]
  | cons x xs ih =>
      calc lean13Rev (lean13App (x :: xs) ys)
          = lean13App (lean13Rev (lean13App xs ys)) [x] := rfl
        _ = lean13App (lean13App (lean13Rev ys) (lean13Rev xs)) [x] := by
            rw [ih]
        _ = lean13App (lean13Rev ys)
              (lean13App (lean13Rev xs) [x]) :=
            lean13app_assoc (lean13Rev ys) (lean13Rev xs) [x]
        _ = lean13App (lean13Rev ys) (lean13Rev (x :: xs)) := rfl

/- Reversal is an involution: flipping twice restores
    the original list exactly, so nothing is lost. -/
theorem lean13rev_rev (xs : List Nat) :
    lean13Rev (lean13Rev xs) = xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
      calc lean13Rev (lean13Rev (x :: xs))
          = lean13Rev (lean13App (lean13Rev xs) [x]) := rfl
        _ = lean13App (lean13Rev [x]) (lean13Rev (lean13Rev xs)) :=
            lean13rev_app (lean13Rev xs) [x]
        _ = lean13App [x] xs := by rw [ih, lean13rev_singleton]
        _ = x :: xs := rfl

/- Hence reversal is injective: equal reversals come
    from equal lists. -/
theorem lean13rev_injective {xs ys : List Nat}
    (h : lean13Rev xs = lean13Rev ys) : xs = ys := by
  have h2 := congrArg lean13Rev h
  rwa [lean13rev_rev, lean13rev_rev] at h2

/- Exact emptiness boundary: the reversal is empty
    iff the list itself is empty. -/
theorem lean13rev_eq_nil_iff (xs : List Nat) :
    lean13Rev xs = [] ↔ xs = [] := by
  constructor
  · intro h
    cases xs with
    | nil => rfl
    | cons x xs =>
        exfalso
        have hlen := congrArg lean13Len h
        rw [lean13len_rev] at hlen
        simp only [lean13Len] at hlen
        omega
  · intro h
    rw [h]
    rfl

/- But reversal is not identity in general: a two-entry
    list with distinct entries moves. -/
theorem lean13rev_not_identity :
    lean13Rev [1, 2] ≠ [1, 2] := by
  decide

/- And the same-order append law fails: reversal does
    not distribute over append without flipping. -/
theorem lean13rev_app_not_same_order :
    lean13Rev (lean13App [1] [2]) ≠
      lean13App (lean13Rev [1]) (lean13Rev [2]) := by
  decide
