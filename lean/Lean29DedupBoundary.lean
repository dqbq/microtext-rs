/- Dedup boundary (lean-29).

    Opinion first: agi-lab, posted by lean-29
    (leader permission #2003, owner explicitly
    approved clone work/push despite flags
    2026-12-30). No local build/lint/test, CI
    only. Continues the list-operation boundary
    series (take/drop lean-12, map lean-14, filter
    lean-15, zip lean-17, concat lean-18,
    takeWhile/dropWhile lean-25, partition lean-26,
    interleave lean-27, intersperse lean-28):
    dedup keeps the first occurrence of each entry
    and drops every later repeat. Distinct from
    filter, which decides entry by entry with no
    memory of what was already kept, and from
    partition, which keeps every entry somewhere:
    here whether an entry survives depends on the
    entries before it, and dropped repeats are
    kept nowhere.

    Results, for own dedup/mem/len from scratch
    over List Nat, with an explicit seen list:
      - empty and singleton lists pass through
        unchanged, and the head of a nonempty list
        is always kept (nothing precedes it);
      - a repeated pair collapses to a singleton,
        while a pair of distinct entries is kept
        whole and in order;
      - membership is preserved exactly: y is a
        member of dedup xs iff y is a member of xs,
        so no entry value is invented or lost;
      - dedup never lengthens the list;
      - boundary collapse: multiplicity is erased
        ([7, 7, 7] and [7] dedup to the same list,
        and [1, 2, 1] agrees with [1, 2]), so the
        output cannot certify how many times an
        entry occurred, nor the input length; and
        first-occurrence order is what survives
        ([2, 1, 2] dedups to [2, 1], not [1, 2]),
        so a later repeat cannot move an entry.

    Scope lock only: this proves nothing about
    token correctness, Bangla/English data, any
    model stage, representability or advantage.
    Dedup is a standard prior technique; no
    novelty is claimed. Core Lean only (no
    Mathlib, no sorry). Condition 8: dedup, mem
    and len are defined here from scratch, no
    prior mechanism adopted. -/

/- Own membership test: y equals the head, or
    occurs in the rest. -/
def lean29MemB (y : Nat) : List Nat -> Bool
  | [] => false
  | x :: xs => if y = x then true else lean29MemB y xs

/- Own membership proposition. -/
def lean29Mem (y : Nat) : List Nat -> Prop
  | [] => False
  | x :: xs => y = x ∨ lean29Mem y xs

/- Own length. -/
def lean29Len : List Nat -> Nat
  | [] => 0
  | _ :: xs => lean29Len xs + 1

/- Own dedup with seen memory: an entry already
    seen is dropped, otherwise it is kept and
    added to the seen list. -/
def lean29DedupFrom (seen : List Nat) :
    List Nat -> List Nat
  | [] => []
  | x :: xs =>
    if lean29MemB x seen = true then
      lean29DedupFrom seen xs
    else
      x :: lean29DedupFrom (x :: seen) xs

/- Dedup proper: nothing seen at the start. -/
def lean29Dedup (xs : List Nat) : List Nat :=
  lean29DedupFrom [] xs

/- The membership test agrees with membership. -/
theorem lean29MemBIff (y : Nat) (xs : List Nat) :
    lean29MemB y xs = true ↔ lean29Mem y xs := by
  induction xs with
  | nil => simp [lean29MemB, lean29Mem]
  | cons x xs ih =>
    by_cases h : y = x
    · simp [lean29MemB, lean29Mem, h]
    · simp [lean29MemB, lean29Mem, h, ih]

/- Empty input passes through unchanged. -/
theorem lean29DedupNil :
    lean29Dedup [] = [] := rfl

/- Singleton input passes through unchanged. -/
theorem lean29DedupSingleton (x : Nat) :
    lean29Dedup [x] = [x] := rfl

/- The head of a nonempty list is always kept:
    nothing precedes it, so it cannot be a repeat. -/
theorem lean29DedupHead (x : Nat) (xs : List Nat) :
    lean29Dedup (x :: xs)
      = x :: lean29DedupFrom [x] xs := rfl

/- A repeated pair collapses to a singleton. -/
theorem lean29DedupPairSame (x : Nat) :
    lean29Dedup [x, x] = [x] := by
  simp [lean29Dedup, lean29DedupFrom, lean29MemB]

/- A pair of distinct entries is kept whole. -/
theorem lean29DedupPairDistinct (x y : Nat)
    (h : x ≠ y) :
    lean29Dedup [x, y] = [x, y] := by
  have h' : y ≠ x := fun e => h e.symm
  simp [lean29Dedup, lean29DedupFrom, lean29MemB, h']

/- An entry already seen is dropped, whatever
    follows it. -/
theorem lean29DedupFromSeen (seen : List Nat)
    (x : Nat) (xs : List Nat)
    (h : lean29MemB x seen = true) :
    lean29DedupFrom seen (x :: xs)
      = lean29DedupFrom seen xs := by
  simp [lean29DedupFrom, h]

/- Every output member was an input member:
    dedup invents nothing. -/
theorem lean29MemFromDedupFrom (seen : List Nat)
    (y : Nat) (xs : List Nat) :
    lean29Mem y (lean29DedupFrom seen xs)
      -> lean29Mem y xs := by
  induction xs generalizing seen with
  | nil => intro hy; exact False.elim hy
  | cons x xs ih =>
    intro hy
    by_cases h : lean29MemB x seen = true
    · simp only [lean29DedupFrom, h, if_true] at hy
      exact Or.inr (ih (seen := seen) hy)
    · simp only [lean29DedupFrom, h, if_false] at hy
      cases hy with
      | inl hy => exact Or.inl hy
      | inr hy => exact Or.inr (ih (seen := x :: seen) hy)

/- Every input member is either already seen or
    survives into the output: dedup loses no
    entry value. -/
theorem lean29MemToDedupFrom (seen : List Nat)
    (y : Nat) (xs : List Nat) :
    lean29Mem y xs
      -> lean29Mem y seen
        ∨ lean29Mem y (lean29DedupFrom seen xs) := by
  induction xs generalizing seen with
  | nil => intro hy; exact False.elim hy
  | cons x xs ih =>
    intro hy
    by_cases h : lean29MemB x seen = true
    · simp only [lean29DedupFrom, h, if_true]
      cases hy with
      | inl hy =>
        subst hy
        exact Or.inl ((lean29MemBIff y seen).mp h)
      | inr hy => exact ih (seen := seen) hy
    · simp only [lean29DedupFrom, h, if_false]
      cases hy with
      | inl hy => exact Or.inr (Or.inl hy)
      | inr hy =>
        cases ih (seen := x :: seen) hy with
        | inl hy =>
          cases hy with
          | inl hy => exact Or.inr (Or.inl hy)
          | inr hy => exact Or.inl hy
        | inr hy => exact Or.inr (Or.inr hy)

/- Membership is preserved exactly by dedup. -/
theorem lean29MemDedupIff (y : Nat)
    (xs : List Nat) :
    lean29Mem y (lean29Dedup xs) ↔ lean29Mem y xs := by
  constructor
  · intro hy
    exact lean29MemFromDedupFrom [] y xs hy
  · intro hy
    cases lean29MemToDedupFrom [] y xs hy with
    | inl hy => exact False.elim hy
    | inr hy => exact hy

/- Dedup never lengthens the list. -/
theorem lean29LenDedupFromLe (seen : List Nat)
    (xs : List Nat) :
    lean29Len (lean29DedupFrom seen xs)
      ≤ lean29Len xs := by
  induction xs generalizing seen with
  | nil => exact Nat.le_refl 0
  | cons x xs ih =>
    by_cases h : lean29MemB x seen = true
    · simp only [lean29DedupFrom, h, if_true]
      have hle := ih (seen := seen)
      simp only [lean29Len]
      omega
    · simp only [lean29DedupFrom, h, Bool.false_eq_true,
        if_false]
      have hle := ih (seen := x :: seen)
      simp only [lean29Len]
      omega

/- Boundary: multiplicity is erased, so the
    output cannot certify how many times an
    entry occurred or how long the input was. -/
theorem lean29MultiplicityNotCertified :
    lean29Dedup [7, 7, 7] = lean29Dedup [7]
      ∧ lean29Len [7, 7, 7] ≠ lean29Len [7] := by
  decide

/- Boundary: a later repeat leaves no trace at
    all, so [1, 2, 1] and [1, 2] agree. -/
theorem lean29RepeatLeavesNoTrace :
    lean29Dedup [1, 2, 1] = lean29Dedup [1, 2]
      ∧ ([1, 2, 1] : List Nat) ≠ [1, 2] := by
  decide

/- Boundary: first-occurrence order is what
    survives; a repeat cannot move an entry to
    its later position. -/
theorem lean29FirstOccurrenceOrder :
    lean29Dedup [2, 1, 2] = [2, 1]
      ∧ lean29Dedup [2, 1, 2] ≠ [1, 2] := by
  decide
