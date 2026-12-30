/- Sublists (all subsequences) boundary (lean-35).

    Opinion first: agi-lab #2267 (leader permission #2262, owner
    explicitly approved clone work/push despite flags 2026-12-30;
    staged after #2238/#2231, blocked by GitHub rate limit, now
    integrated via fresh clone).
    No local build/lint/test, CI only. Continues the list-operation
    boundary series (inits lean-33, tails lean-34): sublists
    enumerates every subsequence of a list, keeping or dropping
    each element in order. Distinct from inits/tails, which cut
    once at one end and yield n+1 members: here every element is
    an independent keep/drop choice, so the count doubles per
    element (2^n) and members may skip interior elements, which
    no prefix or suffix can. Also distinct from partition
    (lean-26), which splits into two lists by a predicate, and
    from filter (lean-15), which makes one predicate-chosen
    subsequence: here all 2^n choices are enumerated at once.

    Results, for own sublists/subseq/append/map/mem/len/pow2
    from scratch:
      - sublists [] = [[]], sublists [x] = [[], [x]], and a cons
        is the tail sublists followed by the same with x restored
        onto each;
      - exactly 2^n members for an n-element input: the count
        doubles with each added element;
      - [] and the whole list are always members (drop all /
        keep all), and sublists is never empty;
      - membership in sublists is exactly being a subsequence,
        both ways, for an own inductive subsequence relation;
      - no member is longer than the input, and every length
        k <= n is realised, so no subsequence length is skipped;
      - boundary collapse: the count certifies 2^n, not values
        ([1,2] vs [3,4]), and equal copies [1,1] produce the
        member [1] twice, hiding which copy was kept.
    Scope lock only: nothing about token correctness, data, model
    stage, representability or advantage. Sublists is a standard
    prior technique; no novelty claimed. Core Lean only (no
    Mathlib, no sorry). Condition 8: all definitions here are
    from scratch. -/

/- Own length. -/
def lean35Len {α : Type} : List α -> Nat
  | [] => 0
  | _ :: xs => lean35Len xs + 1

/- Own append. -/
def lean35Append {α : Type} : List α -> List α -> List α
  | [], ys => ys
  | x :: xs, ys => x :: lean35Append xs ys

/- Own membership proposition. -/
def lean35Mem {α : Type} (y : α) : List α -> Prop
  | [] => False
  | x :: xs => y = x ∨ lean35Mem y xs

/- Own map over lists of naturals. -/
def lean35Map (f : List Nat -> List Nat) :
    List (List Nat) -> List (List Nat)
  | [] => []
  | xs :: xss => f xs :: lean35Map f xss

/- Own power of two, by doubling. -/
def lean35Pow2 : Nat -> Nat
  | 0 => 1
  | n + 1 => lean35Pow2 n + lean35Pow2 n

/- Own sublists: every subsequence, drop-branch first. -/
def lean35Sublists : List Nat -> List (List Nat)
  | [] => [[]]
  | x :: xs =>
    lean35Append (lean35Sublists xs)
      (lean35Map (x :: ·) (lean35Sublists xs))

/- Own subsequence: skip or take each element, in order. -/
inductive lean35Subseq : List Nat -> List Nat -> Prop where
  | nil : lean35Subseq [] []
  | skip (x : Nat) {s xs : List Nat} :
      lean35Subseq s xs -> lean35Subseq s (x :: xs)
  | take (x : Nat) {s xs : List Nat} :
      lean35Subseq s xs -> lean35Subseq (x :: s) (x :: xs)

/- Appending adds lengths exactly. -/
theorem lean35LenAppend {α : Type} (xs ys : List α) :
    lean35Len (lean35Append xs ys)
      = lean35Len xs + lean35Len ys := by
  induction xs with
  | nil => simp [lean35Append, lean35Len]
  | cons x xs ih =>
    simp only [lean35Append, lean35Len]; rw [ih]; omega

/- Mapping preserves length exactly. -/
theorem lean35LenMap (f : List Nat -> List Nat)
    (xss : List (List Nat)) :
    lean35Len (lean35Map f xss) = lean35Len xss := by
  induction xss with
  | nil => rfl
  | cons xs xss ih =>
    show lean35Len (lean35Map f xss) + 1 = lean35Len xss + 1
    rw [ih]

/- A member of the left part is a member of the append. -/
theorem lean35MemAppendLeft {α : Type} (y : α)
    (xs ys : List α) (hs : lean35Mem y xs) :
    lean35Mem y (lean35Append xs ys) := by
  induction xs with
  | nil => exact False.elim hs
  | cons x xs ih =>
    simp only [lean35Mem] at hs
    cases hs with
    | inl hs => exact Or.inl hs
    | inr hs => exact Or.inr (ih hs)

/- A member of the right part is a member of the append. -/
theorem lean35MemAppendRight {α : Type} (y : α)
    (xs ys : List α) (hs : lean35Mem y ys) :
    lean35Mem y (lean35Append xs ys) := by
  induction xs with
  | nil => exact hs
  | cons x xs ih => exact Or.inr (ih hs)

/- A member of an append comes from one of the parts. -/
theorem lean35MemAppendCases {α : Type} (y : α)
    (xs ys : List α) (hs : lean35Mem y (lean35Append xs ys)) :
    lean35Mem y xs ∨ lean35Mem y ys := by
  induction xs with
  | nil => exact Or.inr hs
  | cons x xs ih =>
    simp only [lean35Append, lean35Mem] at hs
    cases hs with
    | inl hs => exact Or.inl (Or.inl hs)
    | inr hs =>
      cases ih hs with
      | inl h => exact Or.inl (Or.inr h)
      | inr h => exact Or.inr h

/- Restoring x onto a member gives a mapped member. -/
theorem lean35MemMapCons (x : Nat) (t : List Nat)
    (xss : List (List Nat)) (hs : lean35Mem t xss) :
    lean35Mem (x :: t) (lean35Map (x :: ·) xss) := by
  induction xss with
  | nil => exact False.elim hs
  | cons a xss ih =>
    simp only [lean35Mem] at hs
    cases hs with
    | inl hs => subst hs; exact Or.inl rfl
    | inr hs => exact Or.inr (ih hs)

/- A mapped member is x restored onto some member. -/
theorem lean35MemMapConsInv (x : Nat) (s : List Nat)
    (xss : List (List Nat))
    (hs : lean35Mem s (lean35Map (x :: ·) xss)) :
    ∃ t, s = x :: t ∧ lean35Mem t xss := by
  induction xss with
  | nil => exact False.elim hs
  | cons a xss ih =>
    simp only [lean35Map, lean35Mem] at hs
    cases hs with
    | inl hs => exact ⟨a, hs, Or.inl rfl⟩
    | inr hs =>
      obtain ⟨t, hst, ht⟩ := ih hs
      exact ⟨t, hst, Or.inr ht⟩

/- The empty list has exactly one subsequence: itself. -/
theorem lean35SublistsNil : lean35Sublists [] = [[]] := rfl

/- A singleton has exactly drop-it and keep-it. -/
theorem lean35SublistsSingleton (x : Nat) :
    lean35Sublists [x] = [[], [x]] := rfl

/- A cons is drop-branch then keep-branch, verbatim. -/
theorem lean35SublistsCons (x : Nat) (xs : List Nat) :
    lean35Sublists (x :: xs)
      = lean35Append (lean35Sublists xs)
          (lean35Map (x :: ·) (lean35Sublists xs)) := rfl

/- Exactly 2^n members for n elements: one per keep/drop
    choice pattern. -/
theorem lean35LenSublists (xs : List Nat) :
    lean35Len (lean35Sublists xs)
      = lean35Pow2 (lean35Len xs) := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show lean35Len (lean35Append (lean35Sublists xs)
        (lean35Map (x :: ·) (lean35Sublists xs)))
      = lean35Pow2 (lean35Len xs + 1)
    rw [lean35LenAppend, lean35LenMap, ih]
    have hpow : lean35Pow2 (lean35Len xs + 1)
        = lean35Pow2 (lean35Len xs)
          + lean35Pow2 (lean35Len xs) := rfl
    rw [hpow]

/- The count doubles with each added element. -/
theorem lean35LenSublistsCons (x : Nat) (xs : List Nat) :
    lean35Len (lean35Sublists (x :: xs))
      = lean35Len (lean35Sublists xs)
        + lean35Len (lean35Sublists xs) := by
  rw [lean35SublistsCons, lean35LenAppend, lean35LenMap]

/- Powers of two are positive. -/
theorem lean35Pow2Pos (n : Nat) : 0 < lean35Pow2 n := by
  induction n with
  | zero => exact Nat.one_pos
  | succ n ih =>
    have h : lean35Pow2 (n + 1)
        = lean35Pow2 n + lean35Pow2 n := rfl
    omega

/- Sublists is never empty: even [] has its one subsequence. -/
theorem lean35SublistsNeNil (xs : List Nat) :
    lean35Sublists xs ≠ [] := by
  intro h
  have hlen := lean35LenSublists xs
  rw [h] at hlen
  simp only [lean35Len] at hlen
  have hpos := lean35Pow2Pos (lean35Len xs)
  omega

/- [] is a subsequence of everything: drop all. -/
theorem lean35NilSubseq (xs : List Nat) :
    lean35Subseq [] xs := by
  induction xs with
  | nil => exact lean35Subseq.nil
  | cons x xs ih => exact lean35Subseq.skip x ih

/- A subsequence is never longer than its source. -/
theorem lean35SubseqLenLe {s xs : List Nat}
    (h : lean35Subseq s xs) :
    lean35Len s ≤ lean35Len xs := by
  induction h with
  | nil => exact Nat.le_refl 0
  | skip x _ ih =>
    show lean35Len _ ≤ lean35Len _ + 1; omega
  | take x _ ih =>
    show lean35Len _ + 1 ≤ lean35Len _ + 1; omega

/- Every member is a subsequence: no invented subsequence. -/
theorem lean35MemSublistsSubseq (s xs : List Nat) :
    lean35Mem s (lean35Sublists xs) -> lean35Subseq s xs := by
  induction xs generalizing s with
  | nil =>
    intro hs
    simp only [lean35Sublists, lean35Mem] at hs
    cases hs with
    | inl hs => subst hs; exact lean35Subseq.nil
    | inr hs => exact False.elim hs
  | cons x xs ih =>
    intro hs
    have hs' : lean35Mem s
        (lean35Append (lean35Sublists xs)
          (lean35Map (x :: ·) (lean35Sublists xs))) := hs
    cases lean35MemAppendCases s _ _ hs' with
    | inl h => exact lean35Subseq.skip x (ih s h)
    | inr h =>
      obtain ⟨t, hst, ht⟩ := lean35MemMapConsInv x s _ h
      subst hst
      exact lean35Subseq.take x (ih t ht)

/- Every subsequence is a member: no real one omitted. -/
theorem lean35SubseqMemSublists {s xs : List Nat} :
    lean35Subseq s xs -> lean35Mem s (lean35Sublists xs) := by
  intro h
  induction h with
  | nil => exact Or.inl rfl
  | skip x _ ih =>
    show lean35Mem _ (lean35Append (lean35Sublists _)
      (lean35Map (x :: ·) (lean35Sublists _)))
    exact lean35MemAppendLeft _ _ _ ih
  | take x _ ih =>
    show lean35Mem (x :: _) (lean35Append (lean35Sublists _)
      (lean35Map (x :: ·) (lean35Sublists _)))
    exact lean35MemAppendRight _ _ _
      (lean35MemMapCons x _ _ ih)

/- Membership in sublists is exactly being a subsequence. -/
theorem lean35MemSublistsIffSubseq (s xs : List Nat) :
    lean35Mem s (lean35Sublists xs) ↔ lean35Subseq s xs :=
  ⟨lean35MemSublistsSubseq s xs, lean35SubseqMemSublists⟩

/- [] is always a member: dropping everything is allowed. -/
theorem lean35NilMemSublists (xs : List Nat) :
    lean35Mem [] (lean35Sublists xs) :=
  lean35SubseqMemSublists (lean35NilSubseq xs)

/- The whole list is always a member: keeping all too. -/
theorem lean35SelfMemSublists (xs : List Nat) :
    lean35Mem xs (lean35Sublists xs) := by
  induction xs with
  | nil => exact Or.inl rfl
  | cons x xs ih =>
    show lean35Mem (x :: xs)
      (lean35Append (lean35Sublists xs)
        (lean35Map (x :: ·) (lean35Sublists xs)))
    exact lean35MemAppendRight _ _ _
      (lean35MemMapCons x xs _ ih)

/- No member is longer than the input. -/
theorem lean35LenMemSublistsLe (s xs : List Nat)
    (hs : lean35Mem s (lean35Sublists xs)) :
    lean35Len s ≤ lean35Len xs :=
  lean35SubseqLenLe (lean35MemSublistsSubseq s xs hs)

/- Every length k <= n is realised by some member. -/
theorem lean35ExistsMemSublistsLen (xs : List Nat) (k : Nat)
    (hk : k ≤ lean35Len xs) :
    ∃ s, lean35Mem s (lean35Sublists xs) ∧ lean35Len s = k := by
  induction xs generalizing k with
  | nil =>
    simp only [lean35Len] at hk
    have hk0 : k = 0 := by omega
    subst hk0
    exact ⟨[], Or.inl rfl, rfl⟩
  | cons x xs ih =>
    by_cases hk2 : k ≤ lean35Len xs
    · obtain ⟨s, hs, hls⟩ := ih k hk2
      refine ⟨s, ?_, hls⟩
      show lean35Mem s (lean35Append (lean35Sublists xs)
        (lean35Map (x :: ·) (lean35Sublists xs)))
      exact lean35MemAppendLeft s _ _ hs
    · have hlen : lean35Len (x :: xs) = lean35Len xs + 1 := rfl
      have hkeq : k = lean35Len xs + 1 := by omega
      exact ⟨x :: xs, lean35SelfMemSublists (x :: xs), by
        rw [hlen]; omega⟩

/- Boundary: the count certifies 2^n, not values; equal
    copies make [1] appear twice, hiding which copy was
    kept. -/
theorem lean35BoundaryCollapse :
    lean35Len (lean35Sublists [1, 2])
      = lean35Len (lean35Sublists [3, 4])
    ∧ ([1, 2] : List Nat) ≠ [3, 4]
    ∧ lean35Sublists [1, 1] = [[], [1], [1], [1, 1]] := by
  decide
