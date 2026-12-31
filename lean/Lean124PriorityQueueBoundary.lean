/- Priority queue boundary (lean-124).

    Claim/opinion posted in agi-lab as
    lean-124 before cloning (leader
    permission 12:19 loop, owner order
    2026-12-31 upgrade-lab stopped and
    untouched, agi-lab continues; owner
    decision 2026-12-31 12:18 fresh
    engineers keep trying, stop and
    quote verbatim on execution-risk
    flag). No local build/lint/test, CI
    only. Fresh clone at head f5bd784
    (lean-123 ring buffer); grep in
    lean/ for "priority queue" and
    "PriorityQueue" hits nothing, so
    this slice is absent. Distinct from
    lean-110 FIFO queue (arrival order),
    lean-111 LIFO stack, lean-122 deque
    and lean-123 ring buffer (fixed
    capacity, eviction): a priority
    queue orders entries by value, so
    the smallest entry is always at the
    front regardless of arrival order.

    Results, for own insert / push /
    peekMin / popMin / size / SortedFrom
    / Sorted from scratch over Nat
    entries, stored ascending:
      - push grows size by exactly one,
        popMin on a nonempty queue shrinks
        size by exactly one, peekMin and
        popMin of empty are none / empty;
      - membership after insert is exactly
        the inserted entry or prior
        membership, nothing created/lost;
      - insert preserves sortedness (own
        lower-bound SortedFrom invariant,
        weakened bound included), so any
        push chain from empty stays sorted;
      - the front of a sorted nonempty
        queue is a minimum: it is <= every
        entry in the queue, hence peekMin
        after pushes is the least entry;
      - concretely, pushing 3 then 1 then
        2 lists as [1, 2, 3], peekMin is
        some 1, popMin lists as [2, 3],
        and pushing 0 then lists [0, 2, 3].

    Scope lock only: this proves nothing
    about token correctness, Bangla/English
    data, any model stage, representability
    or advantage. A priority queue is a
    standard prior technique; no novelty
    is claimed. Core Lean only (no
    imports, no Mathlib, no sorry).
    Condition 8: every definition here is
    from scratch, no prior mechanism
    adopted. -/

namespace Lean124

/- Own sorted insertion: place x before
   the first entry at least x. -/
def insert : Nat -> List Nat -> List Nat
  | x, [] => [x]
  | x, y :: ys =>
      if x <= y then x :: y :: ys
      else y :: insert x ys

/- Own priority queue: entries ascending,
   smallest at the head. -/
abbrev PQ := List Nat

def empty : PQ := []

def push (x : Nat) (q : PQ) : PQ := insert x q

def peekMin : PQ -> Option Nat
  | [] => none
  | x :: _ => some x

def popMin : PQ -> PQ
  | [] => []
  | _ :: xs => xs

def size (q : PQ) : Nat := q.length

/- Own sortedness from a lower bound:
   every entry is at least the previous
   one, starting from lo. -/
def SortedFrom : Nat -> List Nat -> Prop
  | _, [] => True
  | lo, x :: xs => lo <= x /\ SortedFrom x xs

/- Own sortedness: some lower bound works
   (the empty queue takes any bound). -/
def Sorted (xs : List Nat) : Prop :=
  Exists fun lo => SortedFrom lo xs

theorem size_push (x : Nat) (q : PQ) :
    size (push x q) = size q + 1 := by
  induction q with
  | nil => rfl
  | cons y ys ih =>
      show (insert x (y :: ys)).length = _
      by_cases hxy : x <= y
      · simp only [insert, if_pos hxy,
          List.length_cons, size]
      · simp only [insert, if_neg hxy,
          List.length_cons, size]
        have h : (insert x ys).length =
            ys.length + 1 := ih
        omega

theorem mem_insert (x y : Nat)
    (xs : List Nat) :
    y ∈ insert x xs <-> y = x \/ y ∈ xs := by
  induction xs with
  | nil =>
      simp [insert]
  | cons z zs ih =>
      by_cases h : x <= z
      · simp only [insert, if_pos h,
          List.mem_cons]
        constructor
        · rintro (rfl | hmem)
          · exact Or.inl rfl
          · exact Or.inr hmem
        · rintro (rfl | hmem)
          · exact Or.inl rfl
          · exact Or.inr hmem
      · simp only [insert, if_neg h,
          List.mem_cons, ih]
        constructor
        · rintro (rfl | rfl | hmem)
          · exact Or.inr (Or.inl rfl)
          · exact Or.inl rfl
          · exact Or.inr (Or.inr hmem)
        · rintro (rfl | rfl | hmem)
          · exact Or.inr (Or.inl rfl)
          · exact Or.inl rfl
          · exact Or.inr (Or.inr hmem)

theorem sortedFrom_weaken (lo lo' : Nat)
    (xs : List Nat) (hle : lo' <= lo)
    (h : SortedFrom lo xs) :
    SortedFrom lo' xs := by
  cases xs with
  | nil => trivial
  | cons y ys =>
      have h1 : lo <= y := h.1
      exact ⟨by omega, h.2⟩

theorem sortedFrom_insert (lo x : Nat)
    (xs : List Nat) (hlo : lo <= x)
    (h : SortedFrom lo xs) :
    SortedFrom lo (insert x xs) := by
  induction xs generalizing lo with
  | nil => exact ⟨hlo, trivial⟩
  | cons y ys ih =>
      by_cases hxy : x <= y
      · simp only [insert, if_pos hxy]
        exact ⟨hlo, hxy, h.2⟩
      · simp only [insert, if_neg hxy]
        refine ⟨h.1, ih (lo := y) ?_ h.2⟩
        omega

theorem sorted_push (x : Nat) (q : PQ)
    (h : Sorted q) : Sorted (push x q) := by
  obtain ⟨lo, hlo⟩ := h
  by_cases hle : lo <= x
  · exact ⟨lo, sortedFrom_insert lo x q hle hlo⟩
  · refine ⟨x, sortedFrom_insert x x q
      (Nat.le_refl x) ?_⟩
    exact sortedFrom_weaken lo x q
      (by omega) hlo

theorem sorted_empty : Sorted empty :=
  ⟨0, trivial⟩

theorem head_le_of_sortedFrom (lo m : Nat)
    (xs : List Nat)
    (h : SortedFrom lo (m :: xs)) :
    forall y, y ∈ m :: xs -> m <= y := by
  intro y hy
  cases hy with
  | head => exact Nat.le_refl m
  | tail _ hmem =>
      induction xs generalizing lo m with
      | nil => cases hmem
      | cons z zs ih =>
          cases hmem with
          | head => exact h.2.1
          | tail _ hmem' =>
              have hmz : m <= z := h.2.1
              have hle : z <= y :=
                ih (lo := m) (m := z) h.2 hmem'
              omega

theorem peekMin_is_min (m : Nat)
    (xs : List Nat) (h : Sorted (m :: xs)) :
    peekMin (m :: xs) = some m /\
    forall y, y ∈ m :: xs -> m <= y := by
  obtain ⟨lo, hlo⟩ := h
  exact ⟨rfl, head_le_of_sortedFrom lo m xs hlo⟩

theorem peekMin_empty : peekMin empty = none :=
  rfl

theorem popMin_empty : popMin empty = empty :=
  rfl

theorem size_popMin_cons (m : Nat)
    (xs : List Nat) :
    size (popMin (m :: xs)) = size (m :: xs) - 1 :=
  rfl

theorem concrete_push_order :
    push 2 (push 1 (push 3 empty)) = [1, 2, 3] :=
  rfl

theorem concrete_peek :
    peekMin (push 2 (push 1 (push 3 empty))) =
      some 1 :=
  rfl

theorem concrete_pop :
    popMin (push 2 (push 1 (push 3 empty))) =
      [2, 3] :=
  rfl

theorem concrete_push_zero_after_pop :
    push 0 (popMin (push 2 (push 1
      (push 3 empty)))) = [0, 2, 3] :=
  rfl

theorem concrete_sorted_chain :
    Sorted (push 2 (push 1 (push 3 empty))) :=
  sorted_push 2 _ (sorted_push 1 _
    (sorted_push 3 _ sorted_empty))

end Lean124
