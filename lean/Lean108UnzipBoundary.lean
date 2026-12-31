/- List unzip / pair-splitting boundary (lean-108).

    Opinion first: agi-lab, posted by lean-108
    (leader permission 09:39 loop 2026-12-31,
    owner explicitly approved clone work/push
    despite flags 2026-12-30). No local
    build/lint/test, CI only. Fresh clone at
    head afa490d; grep for unzip / Lean108 /
    lean-108 in lean/ and .github/ returned 0
    hits, so this slice is absent. Distinct
    from lean-17 zip, which pairs two lists and
    truncates to the shorter one, losing the
    longer tail: unzip runs the other way,
    splitting one list of pairs into its two
    component lists, and its boundary is that
    nothing is lost at all, while the two
    outputs are forced to have equal length.
    Distinct also from the theorem-172 sequence
    slice and from lean-105 insertion sort,
    which reorders entries.

    Results, for own unzip/len/app/fstList/
    sndList from scratch over List (Nat × Nat):
      - each side of unzip ps has length
        exactly len ps, so the two sides always
        have equal length;
      - the first side is exactly fstList ps
        and the second side is exactly
        sndList ps;
      - unzip distributes over append on both
        sides at once;
      - unzip is injective: equal splittings
        come from equal pair lists, so unlike
        zip truncation no entry is dropped or
        blurred;
      - the empty splitting comes only from
        the empty list, and a pair of lists of
        unequal length, such as ([1], []), is
        never the splitting of anything;
      - concretely [(1, 10), (2, 20)] splits
        to ([1, 2], [10, 20]), and [(1, 10)]
        and [(1, 20)] split differently, so
        the second components survive intact.

    Scope lock only: this proves nothing about
    token correctness, Bangla/English data, any
    model stage, representability or advantage.
    Splitting pairs is a standard prior
    technique; no novelty is claimed. Core Lean
    only (no Mathlib, no sorry). Condition 8:
    unzip, len, app, fstList and sndList are
    defined here from scratch, no prior
    mechanism adopted. -/

namespace Lean108

/- Own length: one plus the length of the rest.
   Polymorphic, since it must measure pair
   lists and both component lists. -/
def len {α : Type} : List α -> Nat
  | [] => 0
  | _ :: xs => len xs + 1

/- Own append: entries of the first list, then
   entries of the second. -/
def app {α : Type} : List α -> List α -> List α
  | [], ys => ys
  | x :: xs, ys => x :: app xs ys

/- Own unzip: split each pair, first components
   in order on the left, second components in
   order on the right. -/
def unzip : List (Nat × Nat) -> List Nat × List Nat
  | [] => ([], [])
  | p :: ps => (p.1 :: (unzip ps).1, p.2 :: (unzip ps).2)

/- Own first components, in order. -/
def fstList : List (Nat × Nat) -> List Nat
  | [] => []
  | p :: ps => p.1 :: fstList ps

/- Own second components, in order. -/
def sndList : List (Nat × Nat) -> List Nat
  | [] => []
  | p :: ps => p.2 :: sndList ps

/- Splitting the empty list gives two empty
   lists. -/
theorem unzip_nil : unzip [] = ([], []) := rfl

/- The cons law: the head pair contributes its
   first component to the left and its second
   component to the right, ahead of the split
   tail. -/
theorem unzip_cons (p : Nat × Nat)
    (ps : List (Nat × Nat)) :
    unzip (p :: ps) =
      (p.1 :: (unzip ps).1, p.2 :: (unzip ps).2) :=
  rfl

/- The left side has exactly one entry per
   pair: no first component is dropped. -/
theorem len_fst_unzip (ps : List (Nat × Nat)) :
    len (unzip ps).1 = len ps := by
  induction ps with
  | nil => rfl
  | cons p ps ih =>
      simp only [unzip, len]
      rw [ih]

/- The right side has exactly one entry per
   pair: no second component is dropped. -/
theorem len_snd_unzip (ps : List (Nat × Nat)) :
    len (unzip ps).2 = len ps := by
  induction ps with
  | nil => rfl
  | cons p ps ih =>
      simp only [unzip, len]
      rw [ih]

/- The two sides always have equal length:
   they are built in lockstep, one entry each
   per pair. -/
theorem len_fst_unzip_eq_len_snd_unzip
    (ps : List (Nat × Nat)) :
    len (unzip ps).1 = len (unzip ps).2 := by
  rw [len_fst_unzip, len_snd_unzip]

/- The left side is exactly the list of first
   components, nothing added or reordered. -/
theorem fst_unzip_eq_fstList
    (ps : List (Nat × Nat)) :
    (unzip ps).1 = fstList ps := by
  induction ps with
  | nil => rfl
  | cons p ps ih =>
      simp only [unzip, fstList]
      rw [ih]

/- The right side is exactly the list of second
   components, nothing added or reordered. -/
theorem snd_unzip_eq_sndList
    (ps : List (Nat × Nat)) :
    (unzip ps).2 = sndList ps := by
  induction ps with
  | nil => rfl
  | cons p ps ih =>
      simp only [unzip, sndList]
      rw [ih]

/- Unzip distributes over append: splitting a
   joined pair list joins the two splittings
   side by side. -/
theorem unzip_app (ps qs : List (Nat × Nat)) :
    unzip (app ps qs) =
      (app (unzip ps).1 (unzip qs).1,
       app (unzip ps).2 (unzip qs).2) := by
  induction ps with
  | nil => rfl
  | cons p ps ih =>
      have hstep :
          unzip (app (p :: ps) qs) =
            (p.1 :: (unzip (app ps qs)).1,
             p.2 :: (unzip (app ps qs)).2) := rfl
      rw [hstep, ih]
      rfl

/- Unzip is injective: if two pair lists split
   to the same two component lists, they were
   the same pair list. Heads match component by
   component and tails match by induction, so
   unlike zip truncation, splitting forgets
   nothing. -/
theorem unzip_injective {ps qs : List (Nat × Nat)}
    (h : unzip ps = unzip qs) : ps = qs := by
  induction ps generalizing qs with
  | nil =>
      cases qs with
      | nil => rfl
      | cons q qs =>
          have h1 := congrArg Prod.fst h
          simp [unzip] at h1
  | cons p ps ih =>
      cases qs with
      | nil =>
          have h1 := congrArg Prod.fst h
          simp [unzip] at h1
      | cons q qs =>
          have h1 := congrArg Prod.fst h
          have h2 := congrArg Prod.snd h
          simp only [unzip] at h1 h2
          simp at h1 h2
          obtain ⟨hp1, ht1⟩ := h1
          obtain ⟨hp2, ht2⟩ := h2
          have htail : unzip ps = unzip qs :=
            Prod.ext ht1 ht2
          have hps : ps = qs := ih htail
          have hpq : p = q := Prod.ext hp1 hp2
          rw [hpq, hps]

/- The empty splitting comes only from the
   empty pair list: one pair already puts an
   entry on each side. -/
theorem unzip_eq_nil_iff (ps : List (Nat × Nat)) :
    unzip ps = ([], []) ↔ ps = [] := by
  constructor
  · intro h
    cases ps with
    | nil => rfl
    | cons p ps =>
        have h1 := congrArg Prod.fst h
        simp [unzip] at h1
  · intro h
    rw [h]
    rfl

/- Anything in the range of unzip has equal
   side lengths, so the range is exactly
   constrained to balanced pairs of lists. -/
theorem unzip_range_len_eq {ps : List (Nat × Nat)}
    {a b : List Nat} (h : unzip ps = (a, b)) :
    len a = len b := by
  have hf : (unzip ps).1 = a := congrArg Prod.fst h
  have hs : (unzip ps).2 = b := congrArg Prod.snd h
  rw [← hf, ← hs, len_fst_unzip, len_snd_unzip]

/- An unbalanced pair of lists is never a
   splitting: ([1], []) cannot arise, because
   the sides would have lengths 1 and 0. -/
theorem unzip_never_unbalanced
    (ps : List (Nat × Nat)) :
    unzip ps ≠ ([1], []) ∧ unzip ps ≠ ([], [1]) := by
  constructor
  · intro h
    have hlen := unzip_range_len_eq h
    simp [len] at hlen
  · intro h
    have hlen := unzip_range_len_eq h
    simp [len] at hlen

/- Concrete splitting, with separation: the
   second components survive, so [(1, 10)] and
   [(1, 20)] split to different results, and
   [(1, 10), (2, 20)] splits to
   ([1, 2], [10, 20]). -/
theorem unzip_example :
    unzip [(1, 10), (2, 20)] = ([1, 2], [10, 20]) ∧
      unzip [(1, 10)] ≠ unzip [(1, 20)] ∧
      unzip [(1, 10)] ≠ unzip [(2, 10)] := by
  decide

/- Packaged boundary: both sides keep the full
   length, the sides are the component lists,
   append distributes, and splitting is
   injective, in one statement. -/
theorem unzip_boundary (ps qs : List (Nat × Nat)) :
    len (unzip ps).1 = len ps ∧
      len (unzip ps).2 = len ps ∧
      (unzip ps).1 = fstList ps ∧
      (unzip ps).2 = sndList ps ∧
      unzip (app ps qs) =
        (app (unzip ps).1 (unzip qs).1,
         app (unzip ps).2 (unzip qs).2) :=
  ⟨len_fst_unzip ps, len_snd_unzip ps,
   fst_unzip_eq_fstList ps, snd_unzip_eq_sndList ps,
   unzip_app ps qs⟩

end Lean108
