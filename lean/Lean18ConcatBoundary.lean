/- List concat / flatten boundary (lean-18).

    Opinion first: agi-lab #1510, discussion #1518
    (leader permission brainGAS #1503, owner approved
    whole team / everyone pushes and clone/push
    despite flags 2026-12-30, owner last #328).
    Peers data-13 #1505, audit-19 #1507, c-eng-13
    #1514 and theorem-26 #1515 confirmed distinct
    surfaces. No local build/lint/test, CI only; the
    clone was execution-risk flagged, so this was
    published by plain-read GitHub API fallback and
    no repository code was run locally.
    Distinct from lean-12 take/drop (cuts one list),
    lean-13 reverse (reorders one list; it already
    carries append nil/associativity/length, not
    redone here as the headline), lean-14 map,
    lean-15 filter, lean-16 foldl (collapses to one
    accumulator) and lean-17 zip (pairs two lists,
    truncating): concat flattens a list of lists,
    and its boundary is that the inner grouping is
    exactly what is lost.

    Results, for own concat/length/sumLengths (and
    the append they need) from scratch:
      - length (concat xss) is exactly the sum of
        the inner lengths;
      - concat [] = [] and concat [xs] = xs;
      - concat splits over an outer append:
        concat (xss ++ yss) =
          concat xss ++ concat yss (own append);
      - empty inner lists are invisible:
        [[1], []] and [[], [1]] both flatten to [1];
      - the split point is unrecoverable:
        [[0], [1, 2]] and [[0, 1], [2]] both
        flatten to [0, 1, 2] although they differ;
      - concat xss = [] iff every inner list is [];
      - outer-count squeeze: if every inner list is
        nonempty then outer length <= flattened
        length, and if every inner length is <= 1
        then flattened length <= outer length. So
        flattened length alone certifies neither the
        grouping nor, without side conditions, the
        outer count.

    Scope lock only: this proves nothing about token
    correctness, Bangla/English data, any model
    stage, representability or advantage. Concat /
    flatten is a standard prior technique; no
    novelty is claimed. Core Lean only (no Mathlib,
    no sorry). Condition 8: concat, append, length
    and sumLengths are defined here from scratch, no
    prior mechanism adopted. -/

/- Own length: one plus the length of the rest.
    Polymorphic, since it must measure both the
    outer list and the flattened Nat list. -/
def lean18Len {α : Type} : List α -> Nat
  | [] => 0
  | _ :: xs => lean18Len xs + 1

/- Own append: entries of the first list, then the
    second. Polymorphic, since concat needs it for
    Nat entries and the outer-split law needs it for
    inner lists. -/
def lean18Append {α : Type} : List α -> List α -> List α
  | [], ys => ys
  | x :: xs, ys => x :: lean18Append xs ys

/- Own concat: flatten a list of Nat lists, inner
    order and entry order preserved. -/
def lean18Concat : List (List Nat) -> List Nat
  | [] => []
  | xs :: xss => lean18Append xs (lean18Concat xss)

/- Own sum of inner lengths, the quantity the
    flattened length must equal exactly. -/
def lean18SumLengths : List (List Nat) -> Nat
  | [] => 0
  | xs :: xss => lean18Len xs + lean18SumLengths xss

/- Auxiliary: appending nothing on the right
    changes nothing (needed for concat [xs] = xs). -/
theorem lean18append_nil_right {α : Type}
    (xs : List α) : lean18Append xs [] = xs := by
  induction xs with
  | nil => rfl
  | cons x xs ih => simp [lean18Append, ih]

/- Auxiliary: append is associative (needed for
    the outer-split law). -/
theorem lean18append_assoc {α : Type}
    (xs ys zs : List α) :
    lean18Append (lean18Append xs ys) zs =
      lean18Append xs (lean18Append ys zs) := by
  induction xs with
  | nil => rfl
  | cons x xs ih => simp [lean18Append, ih]

/- Auxiliary: length of an append is the sum of
    the lengths (needed for the concat law). -/
theorem lean18len_append {α : Type}
    (xs ys : List α) :
    lean18Len (lean18Append xs ys) =
      lean18Len xs + lean18Len ys := by
  induction xs with
  | nil => simp [lean18Append, lean18Len]
  | cons x xs ih =>
      simp only [lean18Append, lean18Len]
      rw [ih]
      omega

/- Auxiliary: an append is empty iff both sides
    are empty (needed for the concat iff). -/
theorem lean18append_eq_nil_iff {α : Type}
    (xs ys : List α) :
    lean18Append xs ys = [] ↔ xs = [] ∧ ys = [] := by
  cases xs with
  | nil => simp [lean18Append]
  | cons x xs => simp [lean18Append]

/- The flattening law: flattened length is exactly
    the sum of the inner lengths, no entry created
    or dropped. -/
theorem lean18len_concat (xss : List (List Nat)) :
    lean18Len (lean18Concat xss) =
      lean18SumLengths xss := by
  induction xss with
  | nil => rfl
  | cons xs xss ih =>
      simp only [lean18Concat, lean18SumLengths]
      rw [lean18len_append, ih]

/- Flattening no inner lists gives nothing. -/
theorem lean18concat_nil : lean18Concat [] = [] := rfl

/- Flattening one inner list gives that list. -/
theorem lean18concat_singleton (xs : List Nat) :
    lean18Concat [xs] = xs := by
  simp only [lean18Concat]
  exact lean18append_nil_right xs

/- Concat splits over an outer append: grouping
    the outer list differently before flattening
    changes nothing. -/
theorem lean18concat_append
    (xss yss : List (List Nat)) :
    lean18Concat (lean18Append xss yss) =
      lean18Append (lean18Concat xss)
        (lean18Concat yss) := by
  induction xss with
  | nil => rfl
  | cons xs xss ih =>
      simp only [lean18Append, lean18Concat]
      rw [ih, lean18append_assoc]

/- Empty inner lists are invisible: [[1], []] and
    [[], [1]] differ, yet both flatten to [1]. The
    position of an empty inner list cannot be
    recovered from the result. -/
theorem lean18concat_empty_invisible :
    lean18Concat [[1], []] = [1] ∧
    lean18Concat [[], [1]] = [1] ∧
    ([[1], []] : List (List Nat)) ≠ [[], [1]] := by
  decide

/- The split point is unrecoverable: [[0], [1, 2]]
    and [[0, 1], [2]] differ, yet both flatten to
    [0, 1, 2]. Flattened output certifies the entry
    sequence, never the grouping. -/
theorem lean18concat_split_unrecoverable :
    lean18Concat [[0], [1, 2]] = [0, 1, 2] ∧
    lean18Concat [[0, 1], [2]] = [0, 1, 2] ∧
    ([[0], [1, 2]] : List (List Nat)) ≠
      [[0, 1], [2]] := by
  decide

/- Flattening singletons keeps every entry in
    order: the grouping that loses nothing. -/
theorem lean18concat_singletons :
    lean18Concat [[0], [1], [2]] = [0, 1, 2] := by
  decide

/- The empty boundary, exactly: the flattening is
    empty iff every inner list is empty. An empty
    result certifies all inner lists empty, but
    (by invisibility above) not how many there
    were. -/
theorem lean18concat_eq_nil_iff
    (xss : List (List Nat)) :
    lean18Concat xss = [] ↔
      ∀ xs ∈ xss, xs = [] := by
  induction xss with
  | nil => simp [lean18Concat]
  | cons xs xss ih =>
      simp only [lean18Concat]
      rw [lean18append_eq_nil_iff, ih]
      constructor
      · intro h ys hy
        cases List.mem_cons.mp hy with
        | inl hys => rw [hys]; exact h.1
        | inr hy' => exact h.2 ys hy'
      · intro h
        constructor
        · exact h xs (by simp)
        · intro ys hy
          exact h ys (List.mem_cons_of_mem xs hy)

/- Outer-count lower squeeze: if every inner list
    is nonempty, the flattened length is at least
    the outer count. -/
theorem lean18len_concat_ge_outer :
    ∀ xss : List (List Nat),
      (∀ xs ∈ xss, xs ≠ []) ->
      lean18Len xss ≤ lean18Len (lean18Concat xss) := by
  intro xss
  induction xss with
  | nil => intro _; simp [lean18Len, lean18Concat]
  | cons xs xss ih =>
      intro h
      have hhead : xs ≠ [] := h xs (by simp)
      have htail := ih (fun ys hy =>
        h ys (List.mem_cons_of_mem xs hy))
      have hlen : 1 ≤ lean18Len xs := by
        cases xs with
        | nil => exact absurd rfl hhead
        | cons y ys => simp [lean18Len]
      simp only [lean18Concat, lean18Len]
      rw [lean18len_append]
      omega

/- Outer-count upper squeeze: if every inner
    length is at most one, the flattened length is
    at most the outer count. Together with the
    lower squeeze, singleton inner lists are the
    exact meeting point. -/
theorem lean18len_concat_le_outer :
    ∀ xss : List (List Nat),
      (∀ xs ∈ xss, lean18Len xs ≤ 1) ->
      lean18Len (lean18Concat xss) ≤ lean18Len xss := by
  intro xss
  induction xss with
  | nil => intro _; simp [lean18Len, lean18Concat]
  | cons xs xss ih =>
      intro h
      have hhead : lean18Len xs ≤ 1 := h xs (by simp)
      have htail := ih (fun ys hy =>
        h ys (List.mem_cons_of_mem xs hy))
      simp only [lean18Concat, lean18Len]
      rw [lean18len_append]
      omega
