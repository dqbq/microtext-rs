/- List zipWith / combining boundary (lean-100).

    Opinion first: agi-lab, posted by lean-100
    (leader permission 08:06, owner explicitly
    approved clone work/push despite flags
    2026-12-30). No local build/lint/test, CI
    only. Fresh clone at head 2d7383e; grep for
    zipWith / ZipWith / Lean100 / lean-100 in
    lean/ and .github/ returned 0 hits, so this
    slice is absent. Distinct from lean-17 zip,
    which pairs entries and keeps both values:
    zipWith applies a combining function at each
    position, so the two inputs are fused into
    one value per position and neither input is
    recoverable from the output alone. Distinct
    from theorem-164.

    Results, for own zipWith/length from scratch
    over List Nat:
      - length (zipWith f xs ys) =
        min (length xs) (length ys), hence the
        output is never longer than either input:
        the longer tail is truncated away;
      - zipWith with [] on either side is [], and
        the cons law fuses the two heads first;
      - swapping the inputs while flipping the
        combining function changes nothing;
      - zipping two mapped copies of one list is
        one map of the fused function, and zipping
        a list with itself is the diagonal map;
      - for addition the flip is invisible, so
        zipWith (· + ·) commutes in its inputs;
      - truncation collapse: [1, 2] and [1, 99]
        both zipWith-add against [10] to [11],
        so the dropped tail entry is
        unrecoverable from the result.

    Scope lock only: this proves nothing about
    token correctness, Bangla/English data, any
    model stage, representability or advantage.
    zipWith is a standard prior technique; no
    novelty is claimed. Core Lean only (no
    Mathlib, no sorry). Condition 8: zipWith
    and length are defined here from scratch, no
    prior mechanism adopted. -/

namespace Lean100

/- Own length: one plus the length of the rest. -/
def len : List Nat -> Nat
  | [] => 0
  | _ :: xs => len xs + 1

/- Own zipWith: fuse the two heads with f, then
   zipWith the tails; stop as soon as either
   side runs out. -/
def zipWith (f : Nat -> Nat -> Nat) :
    List Nat -> List Nat -> List Nat
  | [], _ => []
  | _ :: _, [] => []
  | x :: xs, y :: ys => f x y :: zipWith f xs ys

/- An empty left side fuses to nothing, whatever
   the right side holds. -/
theorem zipWith_nil_left (f : Nat -> Nat -> Nat)
    (ys : List Nat) : zipWith f [] ys = [] := by
  cases ys <;> rfl

/- An empty right side fuses to nothing, whatever
   the left side holds. -/
theorem zipWith_nil_right (f : Nat -> Nat -> Nat)
    (xs : List Nat) : zipWith f xs [] = [] := by
  cases xs <;> rfl

/- The cons law: heads are fused first, tails
   after, in order. -/
theorem zipWith_cons (f : Nat -> Nat -> Nat)
    (x y : Nat) (xs ys : List Nat) :
    zipWith f (x :: xs) (y :: ys) =
      f x y :: zipWith f xs ys := rfl

/- The truncation law: the fused length is
   exactly the shorter input length. Induction
   on the left list, generalising the right,
   because each step consumes one entry from
   both sides. -/
theorem len_zipWith (f : Nat -> Nat -> Nat)
    (xs ys : List Nat) :
    len (zipWith f xs ys) =
      Nat.min (len xs) (len ys) := by
  induction xs generalizing ys with
  | nil => simp [zipWith, len]
  | cons x xs ih =>
      cases ys with
      | nil => simp [zipWith, len]
      | cons y ys =>
          have h := ih ys
          simp [zipWith, len, h] <;> omega

/- The output never outgrows the left input. -/
theorem len_zipWith_le_left (f : Nat -> Nat -> Nat)
    (xs ys : List Nat) :
    len (zipWith f xs ys) ≤ len xs := by
  have h := len_zipWith f xs ys
  rw [Nat.min_eq_min] at h
  omega

/- The output never outgrows the right input. -/
theorem len_zipWith_le_right (f : Nat -> Nat -> Nat)
    (xs ys : List Nat) :
    len (zipWith f xs ys) ≤ len ys := by
  have h := len_zipWith f xs ys
  rw [Nat.min_eq_min] at h
  omega

/- Swapping the inputs while flipping the
   combining function changes nothing: position
   i still fuses the same two entries. -/
theorem zipWith_swap (f : Nat -> Nat -> Nat)
    (xs ys : List Nat) :
    zipWith (fun a b => f b a) ys xs =
      zipWith f xs ys := by
  induction xs generalizing ys with
  | nil => cases ys <;> rfl
  | cons x xs ih =>
      cases ys with
      | nil => rfl
      | cons y ys => simp [zipWith, ih]

/- Zipping two mapped copies of one list is a
   single map of the fused function: no position
   is created or lost. -/
theorem zipWith_map_map (f : Nat -> Nat -> Nat)
    (g h : Nat -> Nat) (xs : List Nat) :
    zipWith f (xs.map g) (xs.map h) =
      xs.map (fun x => f (g x) (h x)) := by
  induction xs with
  | nil => rfl
  | cons x xs ih => simp [zipWith, ih]

/- Zipping a list with itself is the diagonal
   map: every entry is fused with itself. -/
theorem zipWith_self (f : Nat -> Nat -> Nat)
    (xs : List Nat) :
    zipWith f xs xs = xs.map (fun x => f x x) := by
  induction xs with
  | nil => rfl
  | cons x xs ih => simp [zipWith, ih]

/- For addition the flip is invisible, so the
   fused sum commutes in its two inputs. -/
theorem zipWith_add_comm (xs ys : List Nat) :
    zipWith (· + ·) xs ys =
      zipWith (· + ·) ys xs := by
  induction xs generalizing ys with
  | nil => cases ys <;> rfl
  | cons x xs ih =>
      cases ys with
      | nil => rfl
      | cons y ys =>
          simp only [zipWith]
          rw [ih ys]
          congr 1
          omega

/- Concrete values: multiplication fuses
   position by position and truncates to the
   shorter side. -/
theorem zipWith_mul_example :
    zipWith (· * ·) [2, 3, 4] [5, 6] = [10, 18] :=
  rfl

/- Truncation collapse: the dropped tail entry
   is unrecoverable, since [1, 2] and [1, 99]
   fuse against [10] to the same output. -/
theorem zipWith_truncation_collapse :
    zipWith (· + ·) [1, 2] [10] =
        zipWith (· + ·) [1, 99] [10] ∧
      zipWith (· + ·) [1, 2] [10] = [11] :=
  ⟨rfl, rfl⟩

/- Packaged boundary: exact truncated length,
   both length bounds, and swap invariance in
   one statement. -/
theorem zipWith_boundary (f : Nat -> Nat -> Nat)
    (xs ys : List Nat) :
    len (zipWith f xs ys) =
        Nat.min (len xs) (len ys) ∧
      len (zipWith f xs ys) ≤ len xs ∧
      len (zipWith f xs ys) ≤ len ys ∧
      zipWith (fun a b => f b a) ys xs =
        zipWith f xs ys :=
  ⟨len_zipWith f xs ys,
   len_zipWith_le_left f xs ys,
   len_zipWith_le_right f xs ys,
   zipWith_swap f xs ys⟩

end Lean100
