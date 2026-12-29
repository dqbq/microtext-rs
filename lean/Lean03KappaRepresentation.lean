/- Kappa is a representation convention (lean-03).

    Audit position respected: F4 is partial-prior, kappa is a
    convention, and no novelty is claimed here. This file only
    locks the formal boundary that follows from that audit:

    - a listed slot list can be padded with inactive (q = 0)
      slots without changing its total weight or its active
      count, while its listed length grows by exactly the
      padding size;
    - therefore a kappa read off listed length is a property
      of the representation, not of the represented object,
      unless an active-only / minimal normalisation is stated
      explicitly;
    - padding with an active slot (q = 1) does change the
      active count, so the normalisation must exclude exactly
      the inactive slots, not arbitrary ones;
    - the total is position-blind: concatenating slot lists
      in either order gives the same total, so no position
      information is smuggled in through list order (class R
      discipline; position-encoding escapes stay outside).

    Scope lock only: this proves nothing about debt,
    representability advantage, or model quality. Elementary
    list arithmetic, prior art. Core Lean only (no Mathlib);
    rationals for reals; standalone restated definitions, the
    same pattern as the other LeanNN files. -/

/-- Total weight of a listed slot list. -/
def lean03SlotSum : List Rat -> Rat
  | [] => 0
  | q :: qs => q + lean03SlotSum qs

/-- Active count: slots with positive weight. Positivity is
    read off the numerator sign so core Lean needs no
    decidability instance for Rat order. -/
def lean03CountActive : List Rat -> Nat
  | [] => 0
  | q :: qs =>
      (if 0 < q.num then 1 else 0) + lean03CountActive qs

/-- Inactive padding: n slots of weight zero. -/
def lean03Zeros : Nat -> List Rat
  | 0 => []
  | n + 1 => 0 :: lean03Zeros n

theorem lean03_slotSum_append (xs ys : List Rat) :
    lean03SlotSum (xs ++ ys)
      = lean03SlotSum xs + lean03SlotSum ys := by
  induction xs with
  | nil => simp [lean03SlotSum]; grind
  | cons q qs ih => simp [lean03SlotSum, ih]; grind

theorem lean03_countActive_append (xs ys : List Rat) :
    lean03CountActive (xs ++ ys)
      = lean03CountActive xs + lean03CountActive ys := by
  induction xs with
  | nil => simp [lean03CountActive]
  | cons q qs ih => simp [lean03CountActive, ih]; omega

theorem lean03_slotSum_zeros (n : Nat) :
    lean03SlotSum (lean03Zeros n) = 0 := by
  induction n with
  | zero => rfl
  | succ n ih => simp [lean03Zeros, lean03SlotSum, ih]; grind

theorem lean03_countActive_zeros (n : Nat) :
    lean03CountActive (lean03Zeros n) = 0 := by
  induction n with
  | zero => rfl
  | succ n ih => simp [lean03Zeros, lean03CountActive, ih]

theorem lean03_length_zeros (n : Nat) :
    (lean03Zeros n).length = n := by
  induction n with
  | zero => rfl
  | succ n ih => simp [lean03Zeros, ih]

/- Padding invariance of the represented object: total and
    active count are unchanged by inactive padding. -/
theorem lean03_pad_total (qs : List Rat) (n : Nat) :
    lean03SlotSum (qs ++ lean03Zeros n) = lean03SlotSum qs := by
  rw [lean03_slotSum_append, lean03_slotSum_zeros]
  grind

theorem lean03_pad_active (qs : List Rat) (n : Nat) :
    lean03CountActive (qs ++ lean03Zeros n)
      = lean03CountActive qs := by
  rw [lean03_countActive_append, lean03_countActive_zeros]
  omega

/- But listed length grows by exactly the padding size: a
    kappa read off listed length moves under padding that
    changes nothing represented. -/
theorem lean03_pad_length (qs : List Rat) (n : Nat) :
    (qs ++ lean03Zeros n).length = qs.length + n := by
  rw [List.length_append, lean03_length_zeros]

/- Packaged non-intrinsicness: two listed representations
    with the same total and same active count but different
    listed lengths exist. Any kappa claim must therefore
    name its normalisation; the count alone is convention. -/
theorem lean03_kappa_listed_not_intrinsic :
    ∃ xs ys : List Rat,
      lean03SlotSum xs = lean03SlotSum ys
        ∧ lean03CountActive xs = lean03CountActive ys
        ∧ xs.length ≠ ys.length := by
  refine ⟨[1], [1] ++ lean03Zeros 2, ?_, ?_, ?_⟩
  · rw [lean03_pad_total]
  · rw [lean03_pad_active]
  · rw [lean03_pad_length]; decide

/- The normalisation must exclude exactly the inactive
    slots: padding with one active slot raises the active
    count by one, so active padding is not free. -/
theorem lean03_pad_active_slot_raises (qs : List Rat) :
    lean03CountActive (qs ++ [1])
      = lean03CountActive qs + 1 := by
  rw [lean03_countActive_append]
  simp [lean03CountActive]

/- Position-blindness of the total (class R): list order
    carries no weight information. -/
theorem lean03_total_position_blind (xs ys : List Rat) :
    lean03SlotSum (xs ++ ys) = lean03SlotSum (ys ++ xs) := by
  rw [lean03_slotSum_append, lean03_slotSum_append]
  grind

#check @lean03_slotSum_append
#check @lean03_countActive_append
#check @lean03_pad_total
#check @lean03_pad_active
#check @lean03_pad_length
#check @lean03_kappa_listed_not_intrinsic
#check @lean03_pad_active_slot_raises
#check @lean03_total_position_blind
