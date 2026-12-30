/- Insert-at-position boundary (lean-31).

    Opinion first: agi-lab #2096 (leader
    permission #2088, owner explicitly approved
    clone work/push despite flags 2026-12-30).
    No local build/lint/test, CI only.
    Continues the list-operation boundary
    series (dedup lean-29, removeFirst
    lean-30): insertAt n x xs inserts exactly
    one copy of x at position n, clamping past
    the end of the list, and keeps every
    original element in order. Distinct from
    removeFirst, which drops the first
    occurrence of a chosen value, from concat,
    which joins two lists, and from
    intersperse, which inserts between every
    pair: here one element is added at one
    chosen position and nothing is dropped.

    Results, for own insertAt/mem/len from
    scratch over List Nat:
      - position zero puts x at the head, a
        successor position on the empty list
        still yields [x], and a successor
        position on a cons keeps the head and
        inserts into the tail;
      - the length grows by exactly one, never
        more and never less;
      - the inserted value is a member of the
        output, and every original member
        survives, so nothing is lost;
      - every member of the output is either x
        or an original member, so nothing else
        is invented;
      - boundary collapse: positions past the
        end clamp (insertAt 5 9 [1, 2] and
        insertAt 2 9 [1, 2] both give [1, 2, 9]),
        so the output cannot certify the exact
        requested position, and an inserted copy
        is indistinguishable from an existing
        equal value (insertAt 0 1 [1, 2] and
        insertAt 1 1 [1, 2] both give [1, 1, 2]),
        so the output alone cannot certify which
        copy was inserted or where it went in.

    Scope lock only: this proves nothing about
    token correctness, Bangla/English data, any
    model stage, representability or advantage.
    Insert-at-position is a standard prior
    technique; no novelty is claimed. Core Lean
    only (no Mathlib, no sorry). Condition 8:
    insertAt, mem and len are defined here from
    scratch, no prior mechanism adopted. -/

/- Own membership proposition. -/
def lean31Mem (y : Nat) : List Nat -> Prop
  | [] => False
  | x :: xs => y = x ∨ lean31Mem y xs

/- Own length. -/
def lean31Len : List Nat -> Nat
  | [] => 0
  | _ :: xs => lean31Len xs + 1

/- Own insert-at-position: position zero puts x
    at the head; a successor position on the
    empty list still yields [x] (clamping); a
    successor position on a cons keeps the head
    and inserts into the tail. -/
def lean31InsertAt : Nat -> Nat -> List Nat -> List Nat
  | 0, x, xs => x :: xs
  | _ + 1, x, [] => [x]
  | n + 1, x, y :: ys => y :: lean31InsertAt n x ys

/- Position zero puts x at the head. -/
theorem lean31InsertAtZero (x : Nat)
    (xs : List Nat) :
    lean31InsertAt 0 x xs = x :: xs := rfl

/- A successor position on the empty list still
    yields the singleton: the position clamps. -/
theorem lean31InsertAtNilSucc (n x : Nat) :
    lean31InsertAt (n + 1) x [] = [x] := rfl

/- A successor position on a cons keeps the head
    and inserts into the tail. -/
theorem lean31InsertAtConsSucc (n x y : Nat)
    (ys : List Nat) :
    lean31InsertAt (n + 1) x (y :: ys)
      = y :: lean31InsertAt n x ys := rfl

/- Inserting grows the length by exactly one:
    one element is added, never more. -/
theorem lean31LenInsertAt (n x : Nat)
    (xs : List Nat) :
    lean31Len (lean31InsertAt n x xs)
      = lean31Len xs + 1 := by
  induction xs generalizing n with
  | nil =>
    cases n with
    | zero => simp [lean31InsertAt, lean31Len]
    | succ n =>
      rw [lean31InsertAtNilSucc]
      simp [lean31Len]
  | cons y ys ih =>
    cases n with
    | zero =>
      rw [lean31InsertAtZero]
      simp [lean31Len]
    | succ n =>
      rw [lean31InsertAtConsSucc]
      simp only [lean31Len]
      rw [ih]
      omega

/- The inserted value is a member of the output,
    wherever it lands. -/
theorem lean31MemInsertAtSelf (n x : Nat)
    (xs : List Nat) :
    lean31Mem x (lean31InsertAt n x xs) := by
  induction xs generalizing n with
  | nil =>
    cases n with
    | zero =>
      rw [lean31InsertAtZero]
      exact Or.inl rfl
    | succ n =>
      rw [lean31InsertAtNilSucc]
      exact Or.inl rfl
  | cons y ys ih =>
    cases n with
    | zero =>
      rw [lean31InsertAtZero]
      exact Or.inl rfl
    | succ n =>
      rw [lean31InsertAtConsSucc]
      exact Or.inr ih

/- Every original member survives insertion:
    nothing is lost. -/
theorem lean31MemPreserved (n x y : Nat)
    (xs : List Nat) :
    lean31Mem y xs
      -> lean31Mem y (lean31InsertAt n x xs) := by
  induction xs generalizing n with
  | nil => intro hy; exact False.elim hy
  | cons z zs ih =>
    intro hy
    cases n with
    | zero =>
      rw [lean31InsertAtZero]
      exact Or.inr hy
    | succ n =>
      rw [lean31InsertAtConsSucc]
      cases hy with
      | inl hy => exact Or.inl hy
      | inr hy => exact Or.inr (ih hy)

/- Every output member is either the inserted
    value or an original member: inserting
    invents nothing else. -/
theorem lean31MemFromInsertAt (n x y : Nat)
    (xs : List Nat) :
    lean31Mem y (lean31InsertAt n x xs)
      -> y = x ∨ lean31Mem y xs := by
  induction xs generalizing n with
  | nil =>
    intro hy
    cases n with
    | zero =>
      rw [lean31InsertAtZero] at hy
      cases hy with
      | inl hy => exact Or.inl hy
      | inr hy => exact False.elim hy
    | succ n =>
      rw [lean31InsertAtNilSucc] at hy
      cases hy with
      | inl hy => exact Or.inl hy
      | inr hy => exact False.elim hy
  | cons z zs ih =>
    intro hy
    cases n with
    | zero =>
      rw [lean31InsertAtZero] at hy
      cases hy with
      | inl hy => exact Or.inl hy
      | inr hy => exact Or.inr hy
    | succ n =>
      rw [lean31InsertAtConsSucc] at hy
      cases hy with
      | inl hy => exact Or.inr (Or.inl hy)
      | inr hy =>
        cases ih hy with
        | inl h => exact Or.inl h
        | inr h => exact Or.inr (Or.inr h)

/- Boundary: positions past the end clamp, so
    requesting position 5 and position 2 on a
    two-element list agree; the output cannot
    certify the exact requested position. -/
theorem lean31PositionClamped :
    lean31InsertAt 5 9 [1, 2]
      = lean31InsertAt 2 9 [1, 2]
      ∧ (5 : Nat) ≠ 2 := by
  decide

/- Boundary: an inserted copy is
    indistinguishable from an existing equal
    value. Inserting 1 at position 0 and at
    position 1 in [1, 2] both give [1, 1, 2], so
    the output alone cannot certify which copy
    was inserted or where it went in. -/
theorem lean31InsertedCopyNotCertified :
    lean31InsertAt 0 1 [1, 2]
      = lean31InsertAt 1 1 [1, 2]
      ∧ (0 : Nat) ≠ 1 := by
  decide
