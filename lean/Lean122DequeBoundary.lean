/- Two-list deque boundary (lean-122).

    Claim posted in agi-lab as lean-122
    (msg #4706) before cloning (leader
    permission 11:55 loop post-#4698,
    owner order 2026-12-31 10:01
    upgrade-lab stopped, agi-lab
    continues confirmed 10:07; owner
    explicitly approved clone work/push
    2026-12-30). No local build/lint/test,
    CI only. Fresh clone at head 002e341
    (lean-120 tree traversal); the lean/
    listing has no deque file and grep
    for the word deque in lean/ and
    .github/ hits only peer mentions in
    comments, so this slice is absent.
    lean-121 stopped and landed nothing.
    Distinct from lean-110 FIFO queue
    (entries leave at the front only),
    lean-111 LIFO stack (one end only)
    and lean-120 tree traversal: a deque
    pushes and pops at BOTH ends, here
    as two lists, front in order and
    back stored reversed so its head is
    the last entry.

    Results, for own Deque / rev /
    pushFront / pushBack / popFront /
    popBack / peekFront / peekBack /
    toList / size from scratch over Nat
    entries:
      - toList after pushFront is the
        entry consed on the old list, and
        toList after pushBack is the old
        list with the entry appended;
      - each push grows size by exactly
        one and never yields size zero;
      - size always equals the length of
        toList, so an empty toList means
        size zero;
      - popFront after pushFront and
        popBack after pushBack return
        exactly the pushed entry and the
        original deque, and the matching
        peeks see exactly that entry;
      - pop and peek at either end of
        the empty deque are none, never
        a default entry;
      - the two-list representation is
        not unique: different deques can
        have the same toList;
      - concretely a back-only deque
        pops its oldest entry from the
        front, a front-only deque pops
        its newest entry from the back,
        and pushing 1 at the front and 3
        at the back of singleton 2 lists
        as [1, 2, 3].

    Scope lock only: this proves nothing
    about token correctness, Bangla/English
    data, any model stage, representability
    or advantage. A two-list deque is a
    standard prior technique; no novelty
    is claimed. Core Lean only (no
    imports, no Mathlib, no sorry).
    Condition 8: Deque and every function
    here are defined from scratch, no
    prior mechanism adopted. -/

namespace Lean122

/- Own list reversal, naive version:
   reverse the tail, then put the head
   last. -/
def rev : List Nat -> List Nat
  | [] => []
  | x :: xs => rev xs ++ [x]

theorem rev_length (xs : List Nat) :
    (rev xs).length = xs.length := by
  induction xs with
  | nil => rfl
  | cons x xs ih => simp [rev, ih]

/- Own deque: front list in order,
   back list reversed, so the head of
   back is the last entry. -/
structure Deque where
  front : List Nat
  back : List Nat
deriving DecidableEq, Repr

/- Own empty deque. -/
def empty : Deque := ⟨[], []⟩

/- Own one-entry deque. -/
def singleton (x : Nat) : Deque := ⟨[x], []⟩

/- Own push at the front end. -/
def pushFront (x : Nat) (d : Deque) : Deque :=
  ⟨x :: d.front, d.back⟩

/- Own push at the back end: consing
   onto the reversed back list. -/
def pushBack (x : Nat) (d : Deque) : Deque :=
  ⟨d.front, x :: d.back⟩

/- Own entry list, front to back. -/
def toList (d : Deque) : List Nat :=
  d.front ++ rev d.back

/- Own size: entries in both lists. -/
def size (d : Deque) : Nat :=
  d.front.length + d.back.length

/- Own pop from the front: if the front
   list is empty, the back list is
   reversed to reach the oldest entry;
   a wholly empty deque is none. -/
def popFront : Deque -> Option (Nat × Deque)
  | ⟨x :: xs, b⟩ => some (x, ⟨xs, b⟩)
  | ⟨[], b⟩ =>
      match rev b with
      | [] => none
      | x :: xs => some (x, ⟨xs, []⟩)

/- Own pop from the back, symmetric:
   if the back list is empty, the front
   list is reversed to reach the newest
   entry; empty is none. -/
def popBack : Deque -> Option (Nat × Deque)
  | ⟨f, x :: xs⟩ => some (x, ⟨f, xs⟩)
  | ⟨f, []⟩ =>
      match rev f with
      | [] => none
      | x :: xs => some (x, ⟨[], xs⟩)

/- Own peek at the front entry without
   removing it; empty is none. -/
def peekFront : Deque -> Option Nat
  | ⟨x :: _, _⟩ => some x
  | ⟨[], b⟩ =>
      match rev b with
      | [] => none
      | x :: _ => some x

/- Own peek at the back entry without
   removing it; empty is none. -/
def peekBack : Deque -> Option Nat
  | ⟨_, x :: _⟩ => some x
  | ⟨f, []⟩ =>
      match rev f with
      | [] => none
      | x :: _ => some x

theorem toList_empty : toList empty = [] := rfl

theorem toList_singleton (x : Nat) :
    toList (singleton x) = [x] := rfl

theorem size_empty : size empty = 0 := rfl

theorem size_singleton (x : Nat) :
    size (singleton x) = 1 := rfl

theorem toList_pushFront (x : Nat) (d : Deque) :
    toList (pushFront x d) = x :: toList d := by
  cases d with
  | mk f b => simp [toList, pushFront]

theorem toList_pushBack (x : Nat) (d : Deque) :
    toList (pushBack x d) = toList d ++ [x] := by
  cases d with
  | mk f b =>
      simp [toList, pushBack, rev, List.append_assoc]

theorem toList_pushFront_pushBack
    (x y : Nat) (d : Deque) :
    toList (pushBack y (pushFront x d)) =
      x :: (toList d ++ [y]) := by
  simp [toList_pushBack, toList_pushFront]

theorem size_pushFront (x : Nat) (d : Deque) :
    size (pushFront x d) = size d + 1 := by
  cases d with
  | mk f b =>
      simp only [size, pushFront, List.length_cons]
      omega

theorem size_pushBack (x : Nat) (d : Deque) :
    size (pushBack x d) = size d + 1 := by
  cases d with
  | mk f b =>
      simp only [size, pushBack, List.length_cons]
      omega

theorem size_pushFront_ne_zero
    (x : Nat) (d : Deque) :
    size (pushFront x d) ≠ 0 := by
  rw [size_pushFront]
  exact Nat.succ_ne_zero _

theorem size_pushBack_ne_zero
    (x : Nat) (d : Deque) :
    size (pushBack x d) ≠ 0 := by
  rw [size_pushBack]
  exact Nat.succ_ne_zero _

theorem size_eq_length_toList (d : Deque) :
    size d = (toList d).length := by
  cases d with
  | mk f b => simp [size, toList, rev_length]

theorem size_eq_zero_of_toList_eq_nil
    (d : Deque) (h : toList d = []) :
    size d = 0 := by
  rw [size_eq_length_toList, h]
  rfl

theorem popFront_pushFront (x : Nat) (d : Deque) :
    popFront (pushFront x d) = some (x, d) := by
  cases d with
  | mk f b => simp [pushFront, popFront]

theorem popBack_pushBack (x : Nat) (d : Deque) :
    popBack (pushBack x d) = some (x, d) := by
  cases d with
  | mk f b => simp [pushBack, popBack]

theorem peekFront_pushFront (x : Nat) (d : Deque) :
    peekFront (pushFront x d) = some x := by
  cases d with
  | mk f b => simp [pushFront, peekFront]

theorem peekBack_pushBack (x : Nat) (d : Deque) :
    peekBack (pushBack x d) = some x := by
  cases d with
  | mk f b => simp [pushBack, peekBack]

theorem popFront_empty :
    popFront empty = none := rfl

theorem popBack_empty :
    popBack empty = none := rfl

theorem peekFront_empty :
    peekFront empty = none := rfl

theorem peekBack_empty :
    peekBack empty = none := rfl

/- The split between the two lists is
   representation, not content: the
   same entry list has different
   deques. -/
theorem toList_not_injective :
    ∃ a b : Deque, a ≠ b ∧ toList a = toList b :=
  ⟨⟨[1, 2], []⟩, ⟨[1], [2]⟩, by decide, rfl⟩

/- A back-only deque still pops the
   oldest entry (1) from the front. -/
theorem popFront_back_only :
    popFront ⟨[], [3, 2, 1]⟩ =
      some (1, ⟨[2, 3], []⟩) := by decide

/- A front-only deque still pops the
   newest entry (3) from the back. -/
theorem popBack_front_only :
    popBack ⟨[1, 2, 3], []⟩ =
      some (3, ⟨[], [2, 1]⟩) := by decide

theorem peekFront_back_only :
    peekFront ⟨[], [3, 2, 1]⟩ = some 1 := by decide

theorem peekBack_front_only :
    peekBack ⟨[1, 2, 3], []⟩ = some 3 := by decide

/- Both ends at once: 1 pushed at the
   front, 3 at the back, around 2. -/
theorem build_example :
    toList (pushBack 3 (pushFront 1 (singleton 2))) =
      [1, 2, 3] := by decide

end Lean122
