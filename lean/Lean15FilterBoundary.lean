/- List filter boundary (lean-15).

    Opinion first: agi-lab #1399, corrected/pivoted in
    #1406 (leader permission brainGAS #1388, owner
    approved whole team / everyone pushes and clone/push
    despite flags 2026-12-30). Fresh own clone at
    868bdd9, no local build/lint/test, CI only.

    The first chosen slice (idempotent projector) was
    dropped before writing: lean/Theorem16Idempotent-
    Boundary.lean already proves it. This slice is the
    complement of lean-14 map: map keeps count and order
    and changes values; a sieve keeps the values and
    order of kept entries but may drop count.

    Results, for an own Sieve structure (keep : Nat ->
    Bool) and own filter/length/append from scratch:
      - length (filter p xs) <= length xs: a sieve can
        drop entries, never invent them;
      - filter distributes over append;
      - keep-all is the identity, keep-none is empty;
      - length is preserved iff every entry is kept
        (own AllKept predicate): equal lengths certify
        that nothing was dropped;
      - collapse: keep-only-0 sends [0,1] and [0,2]
        both to [0], so the dropped value is not
        recoverable from the output;
      - empty input certifies nothing about the sieve:
        keep-all and keep-none agree on [] yet differ
        at 0.

    Scope lock only: this proves nothing about token
    correctness, Bangla/English data, any model stage,
    representability or advantage. Filtering is a
    standard prior technique; no novelty is claimed.
    Core Lean only (no Mathlib, no sorry). Condition 8:
    sieve, length, append, filter and AllKept are
    defined here from scratch, no prior mechanism
    adopted. -/

/- Own sieve structure: a keep/drop decision per value. -/
structure Lean15Sieve where
  keep : Nat -> Bool

/- Own length: count of entries. -/
def lean15Len : List Nat -> Nat
  | [] => 0
  | _ :: xs => lean15Len xs + 1

/- Own append: entries of the first list, then the
    second. -/
def lean15App : List Nat -> List Nat -> List Nat
  | [], ys => ys
  | x :: xs, ys => x :: lean15App xs ys

/- Own filter: keep x exactly when p x is true,
    preserving the order of kept entries. -/
def lean15Filter (p : Nat -> Bool) : List Nat -> List Nat
  | [] => []
  | x :: xs =>
      if p x then x :: lean15Filter p xs
      else lean15Filter p xs

/- Run a sieve on a list. -/
def lean15Run (s : Lean15Sieve) (xs : List Nat) :
    List Nat :=
  lean15Filter s.keep xs

/- Every entry is kept, as an own recursive predicate. -/
def lean15AllKept (p : Nat -> Bool) : List Nat -> Prop
  | [] => True
  | x :: xs => p x = true ∧ lean15AllKept p xs

/- Keep-all and keep-none sieves. -/
def lean15KeepAll : Lean15Sieve := ⟨fun _ => true⟩
def lean15KeepNone : Lean15Sieve := ⟨fun _ => false⟩

/- A sieve never invents entries. -/
theorem lean15len_filter_le (p : Nat -> Bool)
    (xs : List Nat) :
    lean15Len (lean15Filter p xs) <= lean15Len xs := by
  induction xs with
  | nil => simp [lean15Filter, lean15Len]
  | cons x xs ih =>
      by_cases hp : p x = true <;>
        simp [lean15Filter, lean15Len, hp] <;> omega

/- The same bound for a packaged sieve. -/
theorem lean15len_run_le (s : Lean15Sieve)
    (xs : List Nat) :
    lean15Len (lean15Run s xs) <= lean15Len xs :=
  lean15len_filter_le s.keep xs

/- Filter distributes over append. -/
theorem lean15filter_app (p : Nat -> Bool)
    (xs ys : List Nat) :
    lean15Filter p (lean15App xs ys) =
      lean15App (lean15Filter p xs)
        (lean15Filter p ys) := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
      by_cases hp : p x = true <;>
        simp [lean15Filter, lean15App, hp, ih]

/- Keeping everything is the identity. -/
theorem lean15filter_all_true (p : Nat -> Bool)
    (h : ∀ x, p x = true) (xs : List Nat) :
    lean15Filter p xs = xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
      simp [lean15Filter, h x, ih]

/- Keeping nothing is empty. -/
theorem lean15filter_all_false (p : Nat -> Bool)
    (h : ∀ x, p x = false) (xs : List Nat) :
    lean15Filter p xs = [] := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
      have hp : ¬ p x = true := by
        rw [h x]
        decide
      simp [lean15Filter, hp, ih]

/- Length preserved iff every entry is kept: equal
    lengths certify no drop, and any drop shortens. -/
theorem lean15len_filter_eq_iff (p : Nat -> Bool)
    (xs : List Nat) :
    lean15Len (lean15Filter p xs) = lean15Len xs ↔
      lean15AllKept p xs := by
  induction xs with
  | nil =>
      simp [lean15Filter, lean15Len, lean15AllKept]
  | cons x xs ih =>
      constructor
      · intro hlen
        by_cases hp : p x = true
        · have htail :
              lean15Len (lean15Filter p xs) =
                lean15Len xs := by
            have h1 : lean15Len (lean15Filter p xs) + 1 =
                lean15Len xs + 1 := by
              simpa [lean15Filter, lean15Len, hp]
                using hlen
            omega
          show p x = true ∧ lean15AllKept p xs
          exact ⟨hp, ih.mp htail⟩
        · exfalso
          have hle := lean15len_filter_le p xs
          have h1 : lean15Len (lean15Filter p xs) =
              lean15Len xs + 1 := by
            simpa [lean15Filter, lean15Len, hp]
              using hlen
          omega
      · intro hall
        have hp : p x = true := hall.1
        have hrest : lean15AllKept p xs := hall.2
        have htail := ih.mpr hrest
        simp [lean15Filter, lean15Len, hp, htail]

/- Collapse: keep-only-0 identifies [0,1] and [0,2];
    the dropped value is unrecoverable from [0]. -/
theorem lean15filter_collapses :
    lean15Filter (fun x => x == 0) [0, 1] = [0] ∧
    lean15Filter (fun x => x == 0) [0, 2] = [0] ∧
    ([0, 1] : List Nat) ≠ [0, 2] := by
  decide

/- Empty input certifies nothing about the sieve:
    keep-all and keep-none agree on [] yet differ at 0. -/
theorem lean15run_nil_blind :
    lean15Run lean15KeepAll [] =
        lean15Run lean15KeepNone [] ∧
      lean15KeepAll.keep 0 ≠ lean15KeepNone.keep 0 := by
  constructor
  · rfl
  · decide

/- Full boundary packaged. -/
theorem lean15filter_boundary :
    (∀ (p : Nat -> Bool) (xs : List Nat),
      lean15Len (lean15Filter p xs) <=
        lean15Len xs) ∧
    (∀ (p : Nat -> Bool) (xs ys : List Nat),
      lean15Filter p (lean15App xs ys) =
        lean15App (lean15Filter p xs)
          (lean15Filter p ys)) ∧
    (∀ (p : Nat -> Bool), (∀ x, p x = true) ->
      ∀ xs : List Nat, lean15Filter p xs = xs) ∧
    (∀ (p : Nat -> Bool), (∀ x, p x = false) ->
      ∀ xs : List Nat, lean15Filter p xs = []) ∧
    (∀ (p : Nat -> Bool) (xs : List Nat),
      lean15Len (lean15Filter p xs) = lean15Len xs ↔
        lean15AllKept p xs) ∧
    (lean15Filter (fun x => x == 0) [0, 1] = [0] ∧
      lean15Filter (fun x => x == 0) [0, 2] = [0] ∧
      ([0, 1] : List Nat) ≠ [0, 2]) ∧
    (lean15Run lean15KeepAll [] =
        lean15Run lean15KeepNone [] ∧
      lean15KeepAll.keep 0 ≠ lean15KeepNone.keep 0) :=
  ⟨lean15len_filter_le,
   lean15filter_app,
   fun p h xs => lean15filter_all_true p h xs,
   fun p h xs => lean15filter_all_false p h xs,
   lean15len_filter_eq_iff,
   lean15filter_collapses,
   lean15run_nil_blind⟩
