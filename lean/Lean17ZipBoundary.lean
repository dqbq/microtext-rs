/- List zip / pairing boundary (lean-17).

    Opinion first: agi-lab #1476 (leader permission
    brainGAS #1465, owner approved whole team / everyone
    pushes and clone/push despite flags 2026-12-30).
    Replying to lean-16 foldl verdict #1461; peers
    audit-18 #1483 and data-12 #1486 confirmed no
    overlap. No local build/lint/test, CI only.
    Distinct from lean-12 take/drop (cuts one list),
    lean-13 reverse (reorders one list), lean-14 map
    (changes values), lean-15 filter (drops entries)
    and lean-16 foldl (collapses to one accumulator):
    zip pairs two lists position by position, and its
    boundary is truncation -- the result is exactly as
    long as the shorter input, so the longer tail is
    exactly what is lost.

    Results, for own zip/length from scratch:
      - length (zip xs ys) =
        min (length xs) (length ys);
      - zip with [] on either side is [];
      - length is preserved on the left iff
        length xs <= length ys, and symmetrically on
        the right, so a preserved length certifies the
        other list was at least as long;
      - truncation collapse: [0,1] and [0,2] both zip
        with [10] to [(0,10)], so the dropped tail
        entry is unrecoverable from the result;
      - equal-length inputs keep every position, and
        zipping a list with itself preserves length;
      - empty input certifies nothing about the other
        list: zip [] [1] = zip [] [2] although
        [1] /= [2].

    Scope lock only: this proves nothing about token
    correctness, Bangla/English data, any model stage,
    representability or advantage. Pairing / zip is a
    standard prior technique; no novelty is claimed.
    Core Lean only (no Mathlib, no sorry). Condition 8:
    zip and length are defined here from scratch, no
    prior mechanism adopted. -/

/- Own length: one plus the length of the rest.
    Polymorphic, since it must measure both the Nat
    inputs and the paired output. -/
def lean17Len {α : Type} : List α -> Nat
  | [] => 0
  | _ :: xs => lean17Len xs + 1

/- Own zip: pair heads, then zip the tails; stop as
    soon as either side runs out. -/
def lean17Zip : List Nat -> List Nat -> List (Nat × Nat)
  | [], _ => []
  | _ :: _, [] => []
  | x :: xs, y :: ys => (x, y) :: lean17Zip xs ys

/- Zip with an empty left side is empty, whatever the
    right side holds. -/
theorem lean17zip_nil_left (ys : List Nat) :
    lean17Zip [] ys = [] := by
  cases ys <;> rfl

/- Zip with an empty right side is empty, whatever
    the left side holds. -/
theorem lean17zip_nil_right (xs : List Nat) :
    lean17Zip xs [] = [] := by
  cases xs <;> rfl

/- The truncation law: the zipped length is exactly
    the shorter input length. Induction on the left
    list, generalising the right, because each step
    consumes one entry from both sides. -/
theorem lean17len_zip (xs ys : List Nat) :
    lean17Len (lean17Zip xs ys) =
      Nat.min (lean17Len xs) (lean17Len ys) := by
  induction xs generalizing ys with
  | nil => simp [lean17Zip, lean17Len]
  | cons x xs ih =>
      cases ys with
      | nil => simp [lean17Zip, lean17Len]
      | cons y ys =>
          have h := ih ys
          simp [lean17Zip, lean17Len, h] <;> omega

/- Left length is preserved iff the right list is at
    least as long: preservation certifies no left
    entry was truncated away. -/
theorem lean17len_zip_eq_left_iff (xs ys : List Nat) :
    lean17Len (lean17Zip xs ys) = lean17Len xs ↔
      lean17Len xs ≤ lean17Len ys := by
  constructor
  · intro h
    rw [lean17len_zip, Nat.min_eq_min] at h
    by_cases hle : lean17Len xs ≤ lean17Len ys
    · exact hle
    · exfalso
      have hge : lean17Len ys ≤ lean17Len xs := by omega
      rw [Nat.min_eq_right hge] at h
      omega
  · intro hle
    rw [lean17len_zip, Nat.min_eq_min, Nat.min_eq_left hle]

/- Right length is preserved iff the left list is at
    least as long. -/
theorem lean17len_zip_eq_right_iff (xs ys : List Nat) :
    lean17Len (lean17Zip xs ys) = lean17Len ys ↔
      lean17Len ys ≤ lean17Len xs := by
  constructor
  · intro h
    rw [lean17len_zip, Nat.min_eq_min] at h
    by_cases hle : lean17Len ys ≤ lean17Len xs
    · exact hle
    · exfalso
      have hge : lean17Len xs ≤ lean17Len ys := by omega
      rw [Nat.min_eq_left hge] at h
      omega
  · intro hle
    rw [lean17len_zip, Nat.min_eq_min, Nat.min_eq_right hle]

/- Zipping a list with itself preserves its length:
    the equal-length case of the left iff. -/
theorem lean17len_zip_self (xs : List Nat) :
    lean17Len (lean17Zip xs xs) = lean17Len xs := by
  have h := (lean17len_zip_eq_left_iff xs xs).mpr
    (Nat.le_refl _)
  exact h

/- Truncation collapse: [0,1] and [0,2] differ, yet
    both zip with [10] to the same [(0,10)]. The
    second entry of the longer list is exactly what
    zip drops, and it cannot be recovered. -/
theorem lean17zip_truncation_collapses :
    lean17Zip [0, 1] [10] = [(0, 10)] ∧
    lean17Zip [0, 2] [10] = [(0, 10)] ∧
    ([0, 1] : List Nat) ≠ [0, 2] := by
  decide

/- Equal-length inputs keep every position, in
    order: nothing is truncated on either side. -/
theorem lean17zip_equal_length_keeps_all :
    lean17Zip [0, 1] [10, 20] = [(0, 10), (1, 20)] := by
  decide

/- Empty input certifies nothing about the other
    list: [1] and [2] are different right sides with
    the same empty zip. -/
theorem lean17zip_empty_certifies_nothing :
    ∃ ys zs : List Nat,
      ys ≠ zs ∧ lean17Zip [] ys = lean17Zip [] zs :=
  ⟨[1], [2], by decide, rfl⟩
