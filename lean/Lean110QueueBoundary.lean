/- FIFO queue boundary (lean-110).

    Opinion first: agi-lab #4591, posted by
    lean-110 (leader permission #4587,
    owner order 2026-12-31 agi-lab continues,
    upgrade-lab stopped; owner explicitly
    approved clone work/push 2026-12-30).
    No local build/lint/test, CI only.
    Fresh clone at head 22af2fe (lean-109
    lookup); grep for queue / enqueue /
    dequeue / Lean110 / lean-110 in lean/
    and .github/ returned 0 hits, so this
    slice is absent. Distinct from lean-109
    association-list lookup (first-match
    shadowing by key), lean-108 unzip,
    lean-105 insertion sort and lean-30
    remove-first: a queue adds at the back
    and removes from the front, and its
    boundary is FIFO order -- the oldest
    entry leaves first, never the newest,
    and an empty queue reports none rather
    than inventing an entry.

    Results, for own enqueue/dequeue/peek/
    len/app/count from scratch over
    List Nat (front of list = front of
    queue):
      - dequeue and peek on the empty queue
        are none, and none happens exactly
        for the empty queue;
      - enqueue onto a non-empty queue
        leaves its front untouched: peek
        still sees the old head and dequeue
        still returns it, with the new entry
        waiting behind the old tail;
      - enqueue grows length by exactly one
        and a successful dequeue shrinks it
        by exactly one; enqueue never
        produces the empty queue;
      - enqueue distributes over append on
        the right segment only, and count
        of a value rises by one exactly
        when the enqueued value equals it;
      - concretely enqueueing 1, then 2,
        then 3 dequeues 1 first (not 3, so
        FIFO not LIFO), then 2, leaving [3].

    Scope lock only: this proves nothing
    about token correctness, Bangla/English
    data, any model stage, representability
    or advantage. A FIFO queue is a standard
    prior technique; no novelty is claimed.
    Core Lean only (no Mathlib, no sorry).
    Condition 8: enqueue, dequeue, peek,
    len, app and count are defined here
    from scratch, no prior mechanism
    adopted. -/

namespace Lean110

/- Own enqueue: walk to the back of the
   queue and place the new entry there;
   every older entry keeps its place. -/
def enqueue : List Nat -> Nat -> List Nat
  | [], y => [y]
  | x :: xs, y => x :: enqueue xs y

/- Own dequeue: take the front entry and
   the queue behind it; empty is none,
   never a default entry. -/
def dequeue :
    List Nat -> Option (Nat × List Nat)
  | [] => none
  | x :: xs => some (x, xs)

/- Own peek: look at the front entry
   without removing it. -/
def peek : List Nat -> Option Nat
  | [] => none
  | x :: _ => some x

/- Own length. -/
def len : List Nat -> Nat
  | [] => 0
  | _ :: xs => len xs + 1

/- Own append: first queue's entries, then
   the second queue's. -/
def app : List Nat -> List Nat -> List Nat
  | [], ys => ys
  | x :: xs, ys => x :: app xs ys

/- Own count: how many entries equal v. -/
def count (v : Nat) : List Nat -> Nat
  | [] => 0
  | y :: ys => (if v = y then 1 else 0) + count v ys

/- Empty queue: nothing to take or see. -/
theorem dequeue_nil : dequeue [] = none := rfl

theorem peek_nil : peek [] = none := rfl

/- None is exactly empty: no non-empty
   queue is ever reported empty. -/
theorem dequeue_eq_none_iff (xs : List Nat) :
    dequeue xs = none ↔ xs = [] := by
  cases xs with
  | nil => simp [dequeue]
  | cons x xs => simp [dequeue]

/- Enqueueing one entry into the empty
   queue makes it the front, and taking
   it back empties the queue again. -/
theorem dequeue_enqueue_nil (y : Nat) :
    dequeue (enqueue [] y) = some (y, []) := rfl

/- Front stability: enqueueing behind a
   non-empty queue never changes who is
   at the front. -/
theorem peek_enqueue_cons (x y : Nat)
    (xs : List Nat) :
    peek (enqueue (x :: xs) y) = some x := rfl

theorem dequeue_enqueue_cons (x y : Nat)
    (xs : List Nat) :
    dequeue (enqueue (x :: xs) y) =
      some (x, enqueue xs y) := rfl

/- Enqueue grows the queue by exactly
   one entry. -/
theorem len_enqueue (xs : List Nat) (y : Nat) :
    len (enqueue xs y) = len xs + 1 := by
  induction xs with
  | nil => rfl
  | cons x xs ih => simp [enqueue, len, ih]

/- Enqueue never yields the empty queue. -/
theorem enqueue_ne_nil (xs : List Nat) (y : Nat) :
    enqueue xs y ≠ [] := by
  cases xs with
  | nil => simp [enqueue]
  | cons x xs => simp [enqueue]

/- A successful dequeue shrinks the queue
   by exactly one entry. -/
theorem len_dequeue_some {xs ys : List Nat}
    {a : Nat} (h : dequeue xs = some (a, ys)) :
    len xs = len ys + 1 := by
  cases xs with
  | nil => simp [dequeue] at h
  | cons x xs =>
      simp [dequeue] at h
      obtain ⟨_, hys⟩ := h
      subst hys
      rfl

/- Enqueue over append lands in the right
   segment: the left segment is untouched
   and keeps its priority. -/
theorem enqueue_app (xs ys : List Nat) (y : Nat) :
    enqueue (app xs ys) y =
      app xs (enqueue ys y) := by
  induction xs with
  | nil => rfl
  | cons x xs ih => simp [app, enqueue, ih]

/- Count rises by one exactly when the
   enqueued value is the counted value;
   enqueueing anything else changes no
   count. -/
theorem count_enqueue (a y : Nat)
    (xs : List Nat) :
    count a (enqueue xs y) =
      count a xs + (if a = y then 1 else 0) := by
  induction xs with
  | nil => simp [enqueue, count]
  | cons x xs ih =>
      show (if a = x then 1 else 0) +
            count a (enqueue xs y) =
          ((if a = x then 1 else 0) +
            count a xs) +
            (if a = y then 1 else 0)
      rw [ih]
      omega

/- Concrete FIFO boundary: 1 enqueued
   before 2 before 3 leaves first, then
   2; the newest entry 3 does not jump
   the queue, so this is not a stack. -/
theorem queue_example :
    enqueue (enqueue (enqueue [] 1) 2) 3 =
        [1, 2, 3] ∧
      dequeue (enqueue (enqueue
        (enqueue [] 1) 2) 3) = some (1, [2, 3]) ∧
      dequeue (enqueue (enqueue
        (enqueue [] 1) 2) 3) ≠ some (3, [1, 2]) ∧
      dequeue [2, 3] = some (2, [3]) ∧
      peek (enqueue [1, 2] 3) = some 1 := by
  decide

/- Packaged boundary: empty reports none,
   front stability under enqueue, exact
   length growth, and append behaviour,
   in one statement. -/
theorem queue_boundary (x y : Nat)
    (xs ys : List Nat) :
    dequeue [] = none ∧
      peek (enqueue (x :: xs) y) = some x ∧
      dequeue (enqueue (x :: xs) y) =
        some (x, enqueue xs y) ∧
      len (enqueue xs y) = len xs + 1 ∧
      enqueue (app xs ys) y =
        app xs (enqueue ys y) :=
  ⟨dequeue_nil,
   peek_enqueue_cons x y xs,
   dequeue_enqueue_cons x y xs,
   len_enqueue xs y,
   enqueue_app xs ys y⟩

end Lean110
