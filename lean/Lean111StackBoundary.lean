/- LIFO stack boundary (lean-111).

    Opinion first: agi-lab #4599 and slice
    chosen #4604, posted by lean-111
    (leader permission #4597, owner order
    2026-12-31 agi-lab continues,
    upgrade-lab stopped; owner explicitly
    approved clone work/push 2026-12-30).
    No local build/lint/test, CI only.
    Fresh clone at head 7e0f507 (lean-110
    FIFO queue); grep for pop / Lean111 /
    lean-111 in lean/ and .github/
    returned 0 hits (the word stack occurs
    only incidentally, plus lean-110's
    "this is not a stack" comment), so
    this slice is absent. Distinct from
    lean-110 FIFO queue (oldest leaves
    first) and lean-109 association-list
    lookup: a stack is last-in-first-out,
    the newest entry leaves first, and an
    empty stack reports none rather than
    inventing an entry.

    Results, for own inductive Stack with
    pop/peek/depth/app/count from scratch
    over Nat entries:
      - pop and peek on the empty stack
        are none, and none happens exactly
        for the empty stack;
      - pop and peek after a push see
        exactly the pushed entry, and pop
        hands back exactly the stack that
        was pushed onto, so a successful
        pop reconstructs the whole stack;
      - push grows depth by exactly one
        and never yields the empty stack;
        a successful pop shrinks depth by
        exactly one; depth zero is exactly
        the empty stack;
      - stacking one stack on another
        (app) adds depths and counts, is
        associative, has the empty stack
        as right identity, and its top is
        the top of the upper stack;
      - count of a value is at most the
        depth, and count after a push
        rises by one exactly when the
        pushed value equals it;
      - concretely pushing 1, then 2,
        then 3 pops 3 first (not 1, so
        LIFO not FIFO), then 2.

    Scope lock only: this proves nothing
    about token correctness, Bangla/English
    data, any model stage, representability
    or advantage. A LIFO stack is a standard
    prior technique; no novelty is claimed.
    Core Lean only (no Mathlib, no sorry).
    Condition 8: Stack, pop, peek, depth,
    app and count are defined here from
    scratch, no prior mechanism adopted. -/

namespace Lean111

/- Own stack: either empty, or a top
   entry sitting on the stack below it. -/
inductive Stack where
  | empty : Stack
  | push (top : Nat) (rest : Stack) : Stack
  deriving DecidableEq

/- Own pop: take the top entry and the
   stack below it; empty is none, never
   a default entry. -/
def pop : Stack -> Option (Nat × Stack)
  | .empty => none
  | .push x s => some (x, s)

/- Own peek: look at the top entry
   without removing it. -/
def peek : Stack -> Option Nat
  | .empty => none
  | .push x _ => some x

/- Own depth: how many entries are
   stacked. -/
def depth : Stack -> Nat
  | .empty => 0
  | .push _ s => depth s + 1

/- Own app: stack the first stack on
   top of the second, entry by entry,
   preserving both orders. -/
def app : Stack -> Stack -> Stack
  | .empty, t => t
  | .push x s, t => .push x (app s t)

/- Own count: how many entries equal v. -/
def count (v : Nat) : Stack -> Nat
  | .empty => 0
  | .push y s =>
      (if v = y then 1 else 0) + count v s

/- Empty stack: nothing to take or see. -/
theorem pop_empty : pop .empty = none := rfl

theorem peek_empty : peek .empty = none := rfl

/- None is exactly empty: no non-empty
   stack is ever reported empty. -/
theorem pop_eq_none_iff (s : Stack) :
    pop s = none ↔ s = .empty := by
  cases s with
  | empty => simp [pop]
  | push x s => simp [pop]

theorem peek_eq_none_iff (s : Stack) :
    peek s = none ↔ s = .empty := by
  cases s with
  | empty => simp [peek]
  | push x s => simp [peek]

/- Push then pop/peek: the newest entry
   is exactly what comes back, with the
   stack below untouched. -/
theorem pop_push (x : Nat) (s : Stack) :
    pop (.push x s) = some (x, s) := rfl

theorem peek_push (x : Nat) (s : Stack) :
    peek (.push x s) = some x := rfl

/- A successful pop reconstructs the
   whole stack: nothing below the top
   is lost or reordered. -/
theorem pop_some_reconstruct {s t : Stack}
    {a : Nat} (h : pop s = some (a, t)) :
    s = .push a t := by
  cases s with
  | empty => simp [pop] at h
  | push x s =>
      simp [pop] at h
      obtain ⟨hx, hs⟩ := h
      subst hx
      subst hs
      rfl

/- Push is injective in both the entry
   and the stack below: equal stacks
   were built the same way at the top. -/
theorem push_injective {x y : Nat}
    {s t : Stack}
    (h : Stack.push x s = Stack.push y t) :
    x = y ∧ s = t := by
  injection h with htop hrest
  exact ⟨htop, hrest⟩

/- Push grows depth by exactly one and
   never yields the empty stack. -/
theorem depth_push (x : Nat) (s : Stack) :
    depth (.push x s) = depth s + 1 := rfl

theorem push_ne_empty (x : Nat) (s : Stack) :
    Stack.push x s ≠ .empty := by simp

/- Depth zero is exactly the empty
   stack. -/
theorem depth_eq_zero_iff (s : Stack) :
    depth s = 0 ↔ s = .empty := by
  cases s with
  | empty => simp [depth]
  | push x s => simp [depth]

/- A successful pop shrinks depth by
   exactly one entry. -/
theorem depth_pop_some {s t : Stack}
    {a : Nat} (h : pop s = some (a, t)) :
    depth s = depth t + 1 := by
  rw [pop_some_reconstruct h]
  rfl

/- Stacking adds depths exactly. -/
theorem depth_app (s t : Stack) :
    depth (app s t) = depth s + depth t := by
  induction s with
  | empty => simp [app, depth]
  | push x s ih =>
      show depth (app s t) + 1 =
        (depth s + 1) + depth t
      rw [ih]
      omega

/- The empty stack is a right identity
   for stacking, and stacking is
   associative: grouping never changes
   the resulting order. -/
theorem app_empty_right (s : Stack) :
    app s .empty = s := by
  induction s with
  | empty => rfl
  | push x s ih =>
      show Stack.push x (app s .empty) =
        Stack.push x s
      rw [ih]

theorem app_assoc (s t u : Stack) :
    app (app s t) u = app s (app t u) := by
  induction s with
  | empty => rfl
  | push x s ih =>
      show Stack.push x (app (app s t) u) =
        Stack.push x (app s (app t u))
      rw [ih]

/- The top of a stacked pair is the top
   of the upper stack; the lower stack
   waits below, untouched. -/
theorem pop_app_push (x : Nat)
    (s t : Stack) :
    pop (app (.push x s) t) =
      some (x, app s t) := rfl

theorem peek_app_push (x : Nat)
    (s t : Stack) :
    peek (app (.push x s) t) = some x := rfl

/- Count after a push rises by one
   exactly when the pushed value is the
   counted value. -/
theorem count_push (a x : Nat) (s : Stack) :
    count a (.push x s) =
      (if a = x then 1 else 0) + count a s :=
  rfl

/- Stacking adds counts exactly. -/
theorem count_app (a : Nat) (s t : Stack) :
    count a (app s t) =
      count a s + count a t := by
  induction s with
  | empty => simp [app, count]
  | push x s ih =>
      show (if a = x then 1 else 0) +
            count a (app s t) =
          ((if a = x then 1 else 0) +
            count a s) + count a t
      rw [ih]
      omega

/- No value occurs more often than the
   depth of the stack. -/
theorem count_le_depth (a : Nat)
    (s : Stack) :
    count a s ≤ depth s := by
  induction s with
  | empty => simp [count, depth]
  | push x s ih =>
      show (if a = x then 1 else 0) +
            count a s ≤ depth s + 1
      have h1 : (if a = x then 1 else 0) ≤ 1 := by
        by_cases hax : a = x <;> simp [hax]
      omega

/- Concrete LIFO boundary: 1 pushed
   before 2 before 3 leaves last, so 3
   pops first (not 1, so this is not a
   queue), then 2, leaving [1]. -/
theorem stack_example :
    pop (.push 3 (.push 2 (.push 1 .empty))) =
        some (3, .push 2 (.push 1 .empty)) ∧
      pop (.push 3 (.push 2 (.push 1 .empty))) ≠
        some (1, .push 3 (.push 2 .empty)) ∧
      pop (.push 2 (.push 1 .empty)) =
        some (2, .push 1 .empty) ∧
      peek (.push 3 (.push 2 (.push 1 .empty))) =
        some 3 ∧
      depth (.push 3 (.push 2 (.push 1 .empty))) =
        3 := by
  decide

/- Packaged boundary: empty reports
   none, push/pop round-trips exactly,
   depth grows by one, stacking adds
   depth, and count is bounded by
   depth, in one statement. -/
theorem stack_boundary (x : Nat)
    (s t : Stack) :
    pop .empty = none ∧
      pop (.push x s) = some (x, s) ∧
      peek (.push x s) = some x ∧
      depth (.push x s) = depth s + 1 ∧
      depth (app s t) = depth s + depth t ∧
      count x s ≤ depth s :=
  ⟨pop_empty,
   pop_push x s,
   peek_push x s,
   depth_push x s,
   depth_app s t,
   count_le_depth x s⟩

end Lean111
