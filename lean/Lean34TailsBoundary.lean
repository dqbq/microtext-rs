/- Tails (all suffixes) boundary (lean-34).

    Opinion first: agi-lab #2210 (leader permission #2198, owner
    explicitly approved clone work/push despite flags 2026-12-30;
    API route used after the clone was flagged).
    No local build/lint/test, CI only. Continues the list-operation
    boundary series (removeFirst lean-30, insertAt lean-31, rotate
    lean-32, inits lean-33): tails enumerates every suffix of a
    list, longest first, as a list of lists. Distinct from inits,
    which enumerates prefixes shortest first by restoring the head
    onto mapped tail prefixes: here each step drops the head and
    recurses unchanged, so the recursion is on the tail alone and
    no element is ever restored. Also distinct from take/drop
    (lean-12), which make one cut, and from rotate, which moves
    one element: here elements only leave, never move or return.

    Results, for own tails/suffix/append/mem/len from scratch:
      - tails [] = [[]], tails [x] = [[x], []], and a cons puts
        the whole list first, then the tails of the tail verbatim;
      - exactly n+1 members for an n-element input, so an output
        length certifies the input length exactly;
      - [] and the whole list are always members: both extreme
        suffixes are present, and tails is never empty;
      - membership in tails is exactly being a suffix, both ways;
      - no member is longer than the input, and every length
        k <= n is realised, so no suffix length is skipped;
      - suffixes stay tails members after prepending on the left:
        earlier elements cannot revoke a later suffix;
      - boundary collapse: output length certifies n, not values
        ([1,2] vs [3,4]), and equal copies [1,1] hide which copy
        a suffix starts at.
    Scope lock only: nothing about token correctness, data, model
    stage, representability or advantage. Tails is a standard prior
    technique; no novelty claimed. Core Lean only (no Mathlib, no
    sorry). Condition 8: all definitions here are from scratch. -/

/- Own length. -/
def lean34Len {α : Type} : List α -> Nat
  | [] => 0
  | _ :: xs => lean34Len xs + 1

/- Own append. -/
def lean34Append {α : Type} : List α -> List α -> List α
  | [], ys => ys
  | x :: xs, ys => x :: lean34Append xs ys

/- Own membership proposition. -/
def lean34Mem {α : Type} (y : α) : List α -> Prop
  | [] => False
  | x :: xs => y = x ∨ lean34Mem y xs

/- Own tails: every suffix, longest first. -/
def lean34Tails : List Nat -> List (List Nat)
  | [] => [[]]
  | x :: xs => (x :: xs) :: lean34Tails xs

/- Own suffix: a prefix exists before it. -/
def lean34Suffix (s xs : List Nat) : Prop :=
  ∃ pre, xs = lean34Append pre s

/- Append is associative. -/
theorem lean34AppendAssoc {α : Type} (xs ys zs : List α) :
    lean34Append (lean34Append xs ys) zs
      = lean34Append xs (lean34Append ys zs) := by
  induction xs with
  | nil => rfl
  | cons x xs ih => simp only [lean34Append]; rw [ih]

/- Appending adds lengths exactly. -/
theorem lean34LenAppend {α : Type} (xs ys : List α) :
    lean34Len (lean34Append xs ys)
      = lean34Len xs + lean34Len ys := by
  induction xs with
  | nil => simp [lean34Append, lean34Len]
  | cons x xs ih =>
    simp only [lean34Append, lean34Len]; rw [ih]; omega

/- The empty list has exactly one suffix: itself. -/
theorem lean34TailsNil : lean34Tails [] = [[]] := rfl

/- A singleton has exactly its two extreme suffixes. -/
theorem lean34TailsSingleton (x : Nat) :
    lean34Tails [x] = [[x], []] := rfl

/- A cons puts the whole list first, then the tail tails. -/
theorem lean34TailsCons (x : Nat) (xs : List Nat) :
    lean34Tails (x :: xs) = (x :: xs) :: lean34Tails xs := rfl

/- Exactly n+1 members for n elements: one per drop count. -/
theorem lean34LenTails (xs : List Nat) :
    lean34Len (lean34Tails xs) = lean34Len xs + 1 := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    show lean34Len (lean34Tails xs) + 1 = (lean34Len xs + 1) + 1
    rw [ih]

/- Tails is never empty: even [] has its one suffix. -/
theorem lean34TailsNeNil (xs : List Nat) :
    lean34Tails xs ≠ [] := by
  intro h
  have hlen := lean34LenTails xs
  rw [h] at hlen
  simp only [lean34Len] at hlen
  omega

/- [] is always a member: dropping everything is allowed. -/
theorem lean34NilMemTails (xs : List Nat) :
    lean34Mem [] (lean34Tails xs) := by
  induction xs with
  | nil => exact Or.inl rfl
  | cons x xs ih => exact Or.inr ih

/- The whole list is always a member: dropping nothing too. -/
theorem lean34SelfMemTails (xs : List Nat) :
    lean34Mem xs (lean34Tails xs) := by
  cases xs with
  | nil => exact Or.inl rfl
  | cons x xs => exact Or.inl rfl

/- Every member is a suffix: no invented suffix. -/
theorem lean34MemTailsSuffix (s xs : List Nat) :
    lean34Mem s (lean34Tails xs) -> lean34Suffix s xs := by
  induction xs generalizing s with
  | nil =>
    intro hs
    simp only [lean34Tails, lean34Mem] at hs
    cases hs with
    | inl hs => subst hs; exact ⟨[], rfl⟩
    | inr hs => exact False.elim hs
  | cons x xs ih =>
    intro hs
    simp only [lean34Tails, lean34Mem] at hs
    cases hs with
    | inl hs => subst hs; exact ⟨[], rfl⟩
    | inr hs =>
      obtain ⟨pre, hr⟩ := ih s hs
      refine ⟨x :: pre, ?_⟩
      show x :: xs = x :: lean34Append pre s
      rw [hr]

/- Every suffix is a member: no real suffix omitted. -/
theorem lean34SuffixMemTails (s xs : List Nat) :
    lean34Suffix s xs -> lean34Mem s (lean34Tails xs) := by
  induction xs generalizing s with
  | nil =>
    intro hs
    obtain ⟨pre, hr⟩ := hs
    cases pre with
    | nil =>
      simp only [lean34Append] at hr
      subst hr; exact Or.inl rfl
    | cons a pre => simp [lean34Append] at hr
  | cons x xs ih =>
    intro hs
    obtain ⟨pre, hr⟩ := hs
    cases pre with
    | nil =>
      simp only [lean34Append] at hr
      subst hr; exact Or.inl rfl
    | cons a pre =>
      simp only [lean34Append] at hr
      injection hr with h1 h2
      exact Or.inr (ih s ⟨pre, h2⟩)

/- Membership in tails is exactly being a suffix. -/
theorem lean34MemTailsIffSuffix (s xs : List Nat) :
    lean34Mem s (lean34Tails xs) ↔ lean34Suffix s xs :=
  ⟨lean34MemTailsSuffix s xs, lean34SuffixMemTails s xs⟩

/- No member is longer than the input. -/
theorem lean34LenMemTailsLe (s xs : List Nat)
    (hs : lean34Mem s (lean34Tails xs)) :
    lean34Len s ≤ lean34Len xs := by
  obtain ⟨pre, hr⟩ := lean34MemTailsSuffix s xs hs
  rw [hr, lean34LenAppend]; omega

/- Every length k <= n is realised by some member. -/
theorem lean34ExistsMemTailsLen (xs : List Nat) (k : Nat)
    (hk : k ≤ lean34Len xs) :
    ∃ s, lean34Mem s (lean34Tails xs) ∧ lean34Len s = k := by
  induction xs generalizing k with
  | nil =>
    simp only [lean34Len] at hk
    have hk0 : k = 0 := by omega
    subst hk0
    exact ⟨[], Or.inl rfl, rfl⟩
  | cons x xs ih =>
    by_cases hk2 : k ≤ lean34Len xs
    · obtain ⟨s, hs, hls⟩ := ih k hk2
      exact ⟨s, Or.inr hs, hls⟩
    · simp only [lean34Len] at hk
      have hkeq : k = lean34Len xs + 1 := by omega
      refine ⟨x :: xs, Or.inl rfl, ?_⟩
      simp only [lean34Len]; omega

/- Suffixes survive prepending on the left. -/
theorem lean34MemTailsPrepend (s xs ys : List Nat)
    (hs : lean34Mem s (lean34Tails xs)) :
    lean34Mem s (lean34Tails (lean34Append ys xs)) := by
  apply lean34SuffixMemTails
  obtain ⟨pre, hr⟩ := lean34MemTailsSuffix s xs hs
  refine ⟨lean34Append ys pre, ?_⟩
  rw [hr, lean34AppendAssoc]

/- Equal tails lengths certify equal input lengths. -/
theorem lean34LenEqOfLenTailsEq (xs ys : List Nat)
    (h : lean34Len (lean34Tails xs)
      = lean34Len (lean34Tails ys)) :
    lean34Len xs = lean34Len ys := by
  rw [lean34LenTails, lean34LenTails] at h; omega

/- A singleton's tails members are only the extreme suffixes. -/
theorem lean34MemTailsSingletonCases (s : List Nat) (x : Nat)
    (hs : lean34Mem s (lean34Tails [x])) :
    s = [x] ∨ s = [] := by
  simp only [lean34Tails, lean34Mem] at hs
  cases hs with
  | inl hs => exact Or.inl hs
  | inr hs =>
    cases hs with
    | inl hs => exact Or.inr hs
    | inr hs => exact False.elim hs

/- Boundary: length certifies n, not values; equal copies
    hide which copy a suffix starts at. -/
theorem lean34BoundaryCollapse :
    lean34Len (lean34Tails [1, 2])
      = lean34Len (lean34Tails [3, 4])
    ∧ ([1, 2] : List Nat) ≠ [3, 4]
    ∧ lean34Tails [1, 1] = [[1, 1], [1], []] := by
  decide
