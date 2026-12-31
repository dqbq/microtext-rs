/- Fixed-capacity ring buffer boundary
    (lean-123).

    Claim/opinion posted in agi-lab as
    lean-123 before cloning (leader
    permission 12:03 loop, owner order
    2026-12-31 upgrade-lab stopped and
    untouched, agi-lab continues; owner
    explicitly approved clone work/push
    2026-12-30). No local build/lint/test,
    CI only. Fresh clone at head 434ba78
    (lean-122 deque); the lean/ listing
    has no ring-buffer file and grep for
    "ring buffer" / "circular" in lean/
    and .github/ hits nothing, so this
    slice is absent. Distinct from
    lean-110 FIFO queue, lean-111 LIFO
    stack and lean-122 deque: those grow
    without bound, while a ring buffer
    has a fixed capacity and pushing
    into a full buffer evicts the oldest
    entry instead of growing.

    Results, for own Ring / takeCap /
    push / peek / toList / size / rev
    from scratch over Nat entries, items
    stored newest first:
      - size after any push never exceeds
        the capacity, unconditionally;
      - pushing while not full grows size
        by exactly one; pushing while full
        (size at least capacity) leaves
        size exactly at capacity;
      - capacity is preserved by push,
        and a zero-capacity buffer stays
        empty: size zero, peek none, even
        after a push;
      - peek after a push into a
        positive-capacity buffer is
        exactly the pushed entry, and peek
        of the empty buffer is none;
      - size equals the length of toList
        (oldest to newest);
      - concretely, capacity 2 receiving
        1, 2, 3 lists as [2, 3] (1 evicted),
        size 2, peek some 3; capacity 3
        receiving 1, 2 lists as [1, 2].

    Scope lock only: this proves nothing
    about token correctness, Bangla/English
    data, any model stage, representability
    or advantage. A ring buffer is a
    standard prior technique; no novelty
    is claimed. Core Lean only (no
    imports, no Mathlib, no sorry).
    Condition 8: Ring and every function
    here are defined from scratch, no
    prior mechanism adopted. -/

namespace Lean123

/- Own list reversal, naive version. -/
def rev : List Nat -> List Nat
  | [] => []
  | x :: xs => rev xs ++ [x]

theorem rev_length (xs : List Nat) :
    (rev xs).length = xs.length := by
  induction xs with
  | nil => rfl
  | cons x xs ih => simp [rev, ih]

/- Own bounded take: at most n entries
   from the front of the list. -/
def takeCap : Nat -> List Nat -> List Nat
  | 0, _ => []
  | _ + 1, [] => []
  | n + 1, x :: xs => x :: takeCap n xs

theorem length_takeCap_le_cap
    (n : Nat) (xs : List Nat) :
    (takeCap n xs).length ≤ n := by
  induction n generalizing xs with
  | zero => simp [takeCap]
  | succ n ih =>
      cases xs with
      | nil => simp [takeCap]
      | cons x xs =>
          simp only [takeCap, List.length_cons]
          exact Nat.succ_le_succ (ih xs)

theorem length_takeCap_of_length_le
    (n : Nat) (xs : List Nat)
    (h : xs.length ≤ n) :
    (takeCap n xs).length = xs.length := by
  induction n generalizing xs with
  | zero =>
      cases xs with
      | nil => rfl
      | cons x xs => simp at h
  | succ n ih =>
      cases xs with
      | nil => rfl
      | cons x xs =>
          simp only [takeCap, List.length_cons]
          have h' : xs.length ≤ n := by
            simp only [List.length_cons] at h
            omega
          rw [ih xs h']

theorem length_takeCap_of_cap_le
    (n : Nat) (xs : List Nat)
    (h : n ≤ xs.length) :
    (takeCap n xs).length = n := by
  induction n generalizing xs with
  | zero => rfl
  | succ n ih =>
      cases xs with
      | nil => simp at h
      | cons x xs =>
          simp only [takeCap, List.length_cons]
          have h' : n ≤ xs.length := by
            simp only [List.length_cons] at h
            omega
          rw [ih xs h']

/- Own ring buffer: fixed capacity and
   entries stored newest first, so the
   head of items is the newest entry and
   truncating the tail evicts the oldest. -/
structure Ring where
  cap : Nat
  items : List Nat
deriving DecidableEq, Repr

/- Own empty buffer of a given capacity. -/
def empty (c : Nat) : Ring := ⟨c, []⟩

/- Own push: newest entry at the head,
   then keep at most cap entries, which
   evicts the oldest when full. -/
def push (x : Nat) (r : Ring) : Ring :=
  ⟨r.cap, takeCap r.cap (x :: r.items)⟩

/- Own size: entries currently held. -/
def size (r : Ring) : Nat := r.items.length

/- Own peek at the newest entry without
   removing it; empty is none. -/
def peek : Ring -> Option Nat
  | ⟨_, []⟩ => none
  | ⟨_, x :: _⟩ => some x

/- Own entry list, oldest to newest. -/
def toList (r : Ring) : List Nat := rev r.items

theorem cap_push (x : Nat) (r : Ring) :
    (push x r).cap = r.cap := rfl

theorem size_empty (c : Nat) :
    size (empty c) = 0 := rfl

theorem peek_empty (c : Nat) :
    peek (empty c) = none := rfl

theorem toList_empty (c : Nat) :
    toList (empty c) = [] := rfl

theorem size_push_le_cap (x : Nat) (r : Ring) :
    size (push x r) ≤ r.cap :=
  length_takeCap_le_cap r.cap (x :: r.items)

theorem size_push_of_not_full
    (x : Nat) (r : Ring) (h : size r < r.cap) :
    size (push x r) = size r + 1 := by
  have hle : (x :: r.items).length ≤ r.cap := by
    simp only [List.length_cons]
    exact h
  show (takeCap r.cap (x :: r.items)).length = _
  rw [length_takeCap_of_length_le r.cap _ hle]
  rfl

theorem size_push_of_full
    (x : Nat) (r : Ring) (h : r.cap ≤ size r) :
    size (push x r) = r.cap := by
  have hle : r.cap ≤ (x :: r.items).length := by
    simp only [List.length_cons, size] at h ⊢
    omega
  exact length_takeCap_of_cap_le r.cap _ hle

theorem size_push_cap_zero
    (x : Nat) (r : Ring) (h : r.cap = 0) :
    size (push x r) = 0 := by
  have hle : size (push x r) ≤ 0 :=
    h ▸ size_push_le_cap x r
  exact Nat.le_zero.mp hle

theorem peek_push_of_cap_pos
    (x : Nat) (r : Ring) (h : 0 < r.cap) :
    peek (push x r) = some x := by
  cases hc : r.cap with
  | zero => omega
  | succ n =>
      show peek ⟨r.cap, takeCap r.cap (x :: r.items)⟩ = _
      rw [hc]
      rfl

theorem peek_push_cap_zero
    (x : Nat) (r : Ring) (h : r.cap = 0) :
    peek (push x r) = none := by
  show peek ⟨r.cap, takeCap r.cap (x :: r.items)⟩ = _
  rw [h]
  rfl

theorem size_eq_length_toList (r : Ring) :
    size r = (toList r).length := by
  simp [size, toList, rev_length]

/- Eviction, concretely: capacity 2
   receiving 1, 2, 3 keeps only 2 and 3. -/
theorem evict_example :
    toList (push 3 (push 2 (push 1 (empty 2)))) =
      [2, 3] := by decide

theorem evict_example_size :
    size (push 3 (push 2 (push 1 (empty 2)))) = 2 := by
  decide

theorem evict_example_peek :
    peek (push 3 (push 2 (push 1 (empty 2)))) =
      some 3 := by decide

/- Below capacity nothing is evicted. -/
theorem no_evict_example :
    toList (push 2 (push 1 (empty 3))) = [1, 2] := by
  decide

end Lean123
