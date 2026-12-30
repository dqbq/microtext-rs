/- Intersperse boundary (lean-28).

    Opinion first: agi-lab, posted by lean-28 on
    resume (leader permission #1965, owner
    explicitly approved clone work/push despite
    execution-risk flags 2026-12-30; first attempt
    halted on that flag). No local build/lint/test,
    CI only. Continues the list-operation boundary
    series (take/drop lean-12, map lean-14, filter
    lean-15, zip lean-17, concat lean-18,
    takeWhile/dropWhile lean-25, partition lean-26,
    interleave lean-27): intersperse inserts one
    fixed separator between consecutive entries and
    nowhere else. Distinct from interleave, which
    alternates two lists, and from concat, which
    joins whole lists: here a single list gains
    entries it never contained.

    Results, for own intersperse/mem/len from
    scratch over List Nat:
      - empty and singleton lists pass through
        unchanged, so no separator is inserted at
        either end or around a lone entry;
      - a pair gains exactly the separator between
        its entries, and the head of a nonempty
        list stays the head;
      - exact length: a nonempty list of length n
        becomes length 2*n - 1, so the original
        length is recoverable from the output
        length alone;
      - membership of original entries is
        preserved, and every member of the output
        is either an original entry or the
        separator itself;
      - boundary collapse: the separator need not
        occur in the original list at all (0 is a
        member of intersperse 0 [1, 2] but not of
        [1, 2]), so membership in the output cannot
        certify membership in the input; and for
        empty or singleton inputs the output cannot
        certify which separator was chosen, since
        every separator gives the same output.

    Scope lock only: this proves nothing about
    token correctness, Bangla/English data, any
    model stage, representability or advantage.
    Intersperse is a standard prior technique; no
    novelty is claimed. Core Lean only (no
    Mathlib, no sorry). Condition 8: intersperse,
    mem and len are defined here from scratch, no
    prior mechanism adopted. -/

/- Own intersperse: separator between consecutive
    entries only, never at the ends. -/
def lean28Intersperse (s : Nat) : List Nat ->
    List Nat
  | [] => []
  | [x] => [x]
  | x :: y :: ys =>
    x :: s :: lean28Intersperse s (y :: ys)

/- Own membership: y occurs at the head, or in
    the rest. -/
def lean28Mem (y : Nat) : List Nat -> Prop
  | [] => False
  | x :: xs => y = x ∨ lean28Mem y xs

/- Own length. -/
def lean28Len : List Nat -> Nat
  | [] => 0
  | _ :: xs => lean28Len xs + 1

/- Empty input: no separator appears. -/
theorem lean28IntersperseNil (s : Nat) :
    lean28Intersperse s [] = [] := rfl

/- Singleton input: passes through unchanged,
    whatever the separator. -/
theorem lean28IntersperseSingleton (s x : Nat) :
    lean28Intersperse s [x] = [x] := rfl

/- A pair gains exactly the separator between
    its entries. -/
theorem lean28InterspersePair (s x y : Nat) :
    lean28Intersperse s [x, y] = [x, s, y] := rfl

/- The head of a nonempty list stays the head:
    no separator is inserted before it. -/
theorem lean28IntersperseHead (s x : Nat)
    (xs : List Nat) :
    ∃ rest, lean28Intersperse s (x :: xs)
      = x :: rest := by
  cases xs with
  | nil => exact ⟨[], rfl⟩
  | cons y ys =>
    exact ⟨s :: lean28Intersperse s (y :: ys), rfl⟩

/- Exact length on nonempty input: n entries
    become 2*n - 1, one separator per gap. -/
theorem lean28LenIntersperseCons (s x : Nat)
    (xs : List Nat) :
    lean28Len (lean28Intersperse s (x :: xs))
      = 2 * lean28Len (x :: xs) - 1 := by
  induction xs generalizing x with
  | nil => rfl
  | cons y ys ih =>
    show lean28Len
        (x :: s :: lean28Intersperse s (y :: ys))
      = 2 * lean28Len (x :: y :: ys) - 1
    have h := ih (x := y)
    simp only [lean28Len] at h ⊢
    omega

/- Original membership is preserved. -/
theorem lean28MemToIntersperse (s y : Nat)
    (xs : List Nat) :
    lean28Mem y xs
      -> lean28Mem y (lean28Intersperse s xs) := by
  induction xs with
  | nil => intro hy; exact False.elim hy
  | cons x xs ih =>
    intro hy
    cases xs with
    | nil => exact hy
    | cons z zs =>
      show y = x ∨ y = s
        ∨ lean28Mem y (lean28Intersperse s (z :: zs))
      cases hy with
      | inl hy => exact Or.inl hy
      | inr hy =>
        exact Or.inr (Or.inr (ih hy))

/- Every output member is an original entry or
    the separator: nothing else is introduced. -/
theorem lean28MemFromIntersperse (s y : Nat)
    (xs : List Nat) :
    lean28Mem y (lean28Intersperse s xs)
      -> lean28Mem y xs ∨ y = s := by
  induction xs with
  | nil => intro hy; exact False.elim hy
  | cons x xs ih =>
    intro hy
    cases xs with
    | nil =>
      cases hy with
      | inl hy => exact Or.inl (Or.inl hy)
      | inr hy => exact False.elim hy
    | cons z zs =>
      have hy' : y = x ∨ y = s
          ∨ lean28Mem y
            (lean28Intersperse s (z :: zs)) := hy
      cases hy' with
      | inl hy => exact Or.inl (Or.inl hy)
      | inr hy =>
        cases hy with
        | inl hy => exact Or.inr hy
        | inr hy =>
          cases ih hy with
          | inl hy => exact Or.inl (Or.inr hy)
          | inr hy => exact Or.inr hy

/- With at least two entries the separator really
    does occur in the output. -/
theorem lean28SepMemPair (s x y : Nat)
    (ys : List Nat) :
    lean28Mem s (lean28Intersperse s (x :: y :: ys)) :=
  Or.inr (Or.inl rfl)

/- Boundary: output membership cannot certify
    input membership, because the separator is
    inserted whether or not it was present. -/
theorem lean28SepNeedNotBePresent :
    lean28Mem 0 (lean28Intersperse 0 [1, 2])
      ∧ ¬ lean28Mem 0 [1, 2] := by
  constructor
  · exact Or.inr (Or.inl rfl)
  · intro h
    cases h with
    | inl h => exact absurd h (by decide)
    | inr h =>
      cases h with
      | inl h => exact absurd h (by decide)
      | inr h => exact h

/- Boundary: on a singleton the output cannot
    certify which separator was chosen. -/
theorem lean28SepNotCertifiedSingleton :
    lean28Intersperse 1 [7]
        = lean28Intersperse 2 [7]
      ∧ (1 : Nat) ≠ 2 :=
  ⟨rfl, by decide⟩

/- Boundary: on empty input likewise, every
    separator gives the same output. -/
theorem lean28SepNotCertifiedNil (s t : Nat) :
    lean28Intersperse s []
      = lean28Intersperse t [] := rfl
