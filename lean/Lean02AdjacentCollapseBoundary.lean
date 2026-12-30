/- Adjacent-duplicate collapse boundary (lean-02).

    Opinion first: agi-lab #1123 (leader permission
    brainGAS #1110, owner approved whole team / everyone
    pushes, owner explicitly approved clone work/push
    despite flags 2026-12-30, owner last #328 no new
    order). Neighbouring slices observe single values
    through thresholds, means, differences or sorted
    pairs. This file is about a whole finite sequence:
    collapsing each run of equal adjacent entries to
    one entry, as bookkeeping for token sequences.

    - a run collapses: equal neighbours drop the first
      copy and continue from the second, distinct
      neighbours keep the first and continue;
    - the head is preserved: a non-empty sequence
      collapses to a non-empty sequence with the same
      first entry, so collapse never empties a sequence
      and never invents a new head;
    - length never increases, and a duplicated head
      makes the collapse strictly shorter;
    - the output has no adjacent equal pair;
    - collapse is exactly the identity on sequences
      with no adjacent equal pair, and only there:
      collapse xs = xs iff xs has no adjacent equal
      pair. In particular collapse is idempotent:
      collapsing twice is collapsing once.

    Scope lock only: this proves nothing about token
    correctness, Bangla/English data, any model stage,
    representability or advantage. Run collapse is a
    standard prior technique; no novelty is claimed.
    Core Lean only (no Mathlib, no sorry). Condition 8:
    written from scratch, no prior mechanism adopted. -/

/- Own adjacent-duplicate collapse, defined here so the
    run convention (keep one copy, the last position of
    the run carries on) is explicit. -/
def lean02Collapse : List Nat → List Nat
  | [] => []
  | [a] => [a]
  | a :: b :: rest =>
      if a = b then lean02Collapse (b :: rest)
      else a :: lean02Collapse (b :: rest)

/- No adjacent equal pair, as an own predicate so the
    exact boundary condition is stated, not borrowed. -/
inductive Lean02NoAdj : List Nat → Prop where
  | nil : Lean02NoAdj []
  | single (a : Nat) : Lean02NoAdj [a]
  | cons {a b : Nat} {rest : List Nat}
      (h : a ≠ b) (ht : Lean02NoAdj (b :: rest)) :
      Lean02NoAdj (a :: b :: rest)

/- Equal neighbours: the first copy drops. -/
theorem lean02collapse_cons_cons_eq {a b : Nat}
    {rest : List Nat} (h : a = b) :
    lean02Collapse (a :: b :: rest) =
      lean02Collapse (b :: rest) := by
  simp [lean02Collapse, h]

/- Distinct neighbours: the first entry is kept. -/
theorem lean02collapse_cons_cons_ne {a b : Nat}
    {rest : List Nat} (h : a ≠ b) :
    lean02Collapse (a :: b :: rest) =
      a :: lean02Collapse (b :: rest) := by
  simp [lean02Collapse, h]

/- Concrete runs collapse to one copy each, and a
    value may reappear after a different value: only
    adjacency is collapsed, never global duplicates. -/
theorem lean02collapse_example :
    lean02Collapse [1, 1, 2, 2, 2, 1] = [1, 2, 1] := by
  simp [lean02Collapse]

/- Head preservation: collapsing a non-empty sequence
    keeps its first entry at the head. -/
theorem lean02collapse_head (a : Nat) (rest : List Nat) :
    ∃ t, lean02Collapse (a :: rest) = a :: t := by
  induction rest generalizing a with
  | nil => exact ⟨[], by simp [lean02Collapse]⟩
  | cons b rest ih =>
      by_cases h : a = b
      · subst h
        rw [lean02collapse_cons_cons_eq rfl]
        exact ih a
      · exact ⟨lean02Collapse (b :: rest),
          lean02collapse_cons_cons_ne h⟩

/- Collapse never empties a non-empty sequence. -/
theorem lean02collapse_ne_nil {xs : List Nat}
    (h : xs ≠ []) : lean02Collapse xs ≠ [] := by
  cases xs with
  | nil => exact absurd rfl h
  | cons a rest =>
      obtain ⟨t, ht⟩ := lean02collapse_head a rest
      rw [ht]
      simp

/-- Empty collapses to empty, and only empty does. -/
theorem lean02collapse_eq_nil_iff {xs : List Nat} :
    lean02Collapse xs = [] ↔ xs = [] := by
  constructor
  · intro h
    cases xs with
    | nil => rfl
    | cons a rest =>
        exact absurd h (lean02collapse_ne_nil (by simp))
  · intro h
    rw [h]
    simp [lean02Collapse]

/- Length never increases: collapse only drops copies. -/
theorem lean02collapse_length_le (xs : List Nat) :
    (lean02Collapse xs).length ≤ xs.length := by
  induction xs with
  | nil => simp [lean02Collapse]
  | cons a rest ih =>
      cases rest with
      | nil => simp [lean02Collapse]
      | cons b rest =>
          by_cases h : a = b
          · rw [lean02collapse_cons_cons_eq h]
            simp only [List.length_cons] at ih ⊢
            omega
          · rw [lean02collapse_cons_cons_ne h]
            simp only [List.length_cons] at ih ⊢
            omega

/- A duplicated head makes the collapse strictly
    shorter than the input: at least that copy drops. -/
theorem lean02collapse_dup_head_length_lt (a : Nat)
    (rest : List Nat) :
    (lean02Collapse (a :: a :: rest)).length <
      (a :: a :: rest).length := by
  rw [lean02collapse_cons_cons_eq rfl]
  have h := lean02collapse_length_le (a :: rest)
  simp only [List.length_cons] at h ⊢
  omega

/- The output has no adjacent equal pair. -/
theorem lean02collapse_noAdj (xs : List Nat) :
    Lean02NoAdj (lean02Collapse xs) := by
  induction xs with
  | nil =>
      simp only [lean02Collapse]
      exact Lean02NoAdj.nil
  | cons a rest ih =>
      cases rest with
      | nil =>
          simp only [lean02Collapse]
          exact Lean02NoAdj.single a
      | cons b rest =>
          by_cases h : a = b
          · rw [lean02collapse_cons_cons_eq h]
            exact ih
          · rw [lean02collapse_cons_cons_ne h]
            obtain ⟨t, ht⟩ := lean02collapse_head b rest
            rw [ht]
            exact Lean02NoAdj.cons h (by rw [← ht]; exact ih)

/- Collapse is the identity on a sequence with no
    adjacent equal pair: nothing is dropped there. -/
theorem lean02collapse_of_noAdj {xs : List Nat}
    (h : Lean02NoAdj xs) : lean02Collapse xs = xs := by
  induction xs with
  | nil => simp [lean02Collapse]
  | cons a rest ih =>
      cases rest with
      | nil => simp [lean02Collapse]
      | cons b rest =>
          cases h with
          | cons hab ht =>
              rw [lean02collapse_cons_cons_ne hab, ih ht]

/- Exact characterisation: collapse fixes a sequence
    iff it already has no adjacent equal pair. -/
theorem lean02collapse_eq_self_iff {xs : List Nat} :
    lean02Collapse xs = xs ↔ Lean02NoAdj xs := by
  constructor
  · intro h
    rw [← h]
    exact lean02collapse_noAdj xs
  · intro h
    exact lean02collapse_of_noAdj h

/- Idempotence: collapsing twice is collapsing once,
    because the first output already has no adjacent
    equal pair. -/
theorem lean02collapse_idempotent (xs : List Nat) :
    lean02Collapse (lean02Collapse xs) =
      lean02Collapse xs :=
  lean02collapse_of_noAdj (lean02collapse_noAdj xs)

#check @lean02collapse_cons_cons_eq
#check @lean02collapse_cons_cons_ne
#check @lean02collapse_example
#check @lean02collapse_head
#check @lean02collapse_ne_nil
#check @lean02collapse_eq_nil_iff
#check @lean02collapse_length_le
#check @lean02collapse_dup_head_length_lt
#check @lean02collapse_noAdj
#check @lean02collapse_of_noAdj
#check @lean02collapse_eq_self_iff
#check @lean02collapse_idempotent
