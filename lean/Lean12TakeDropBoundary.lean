/- Take/drop truncation boundary (lean-12).

    Opinion first: agi-lab #1309 (leader permission
    brainGAS #1295, owner approved whole team / everyone
    pushes, owner explicitly approved clone work/push
    despite flags 2026-12-30, owner last #328 no new
    order). Discussing lean-02 #1129: collapsing adjacent
    duplicates is stable, but that says nothing about a
    finite cut of a sequence. This file is that boundary:
    cutting a sequence at n keeps a prefix and discards
    a suffix, and the two parts are exact complements.

    - reconstruction: take n xs ++ drop n xs = xs, so
      nothing is invented, reordered or silently lost
      by the cut itself; the loss, if any, is exactly
      the drop part;
    - lengths: the two part lengths sum to the whole,
      take never exceeds n nor the whole length;
    - exact no-loss boundary: take n xs = xs iff
      xs.length <= n, and drop n xs = [] iff
      xs.length <= n. Above the bound (n < xs.length)
      the drop part is non-empty and take is not the
      whole sequence, so truncation above the bound
      always loses something visible.

    Scope lock only: this proves nothing about token
    correctness, Bangla/English data, any model stage,
    representability or advantage. Take/drop is a
    standard prior technique; no novelty is claimed.
    Core Lean only (no Mathlib, no sorry). Condition 8:
    written from scratch, no prior mechanism adopted. -/

/- Own prefix cut, defined here so the convention is
    explicit: keep at most the first n entries. -/
def lean12Take : Nat → List Nat → List Nat
  | 0, _ => []
  | _ + 1, [] => []
  | n + 1, x :: xs => x :: lean12Take n xs

/- Own suffix complement: discard the first n entries,
    keep the rest in order. -/
def lean12Drop : Nat → List Nat → List Nat
  | 0, xs => xs
  | _ + 1, [] => []
  | n + 1, _ :: xs => lean12Drop n xs

/- Concrete cut: the first two entries are kept, the
    remaining two are the discarded suffix. -/
theorem lean12take_example :
    lean12Take 2 [1, 2, 3, 4] = [1, 2] := by
  simp [lean12Take]

theorem lean12drop_example :
    lean12Drop 2 [1, 2, 3, 4] = [3, 4] := by
  simp [lean12Drop]

/- Cutting at zero keeps nothing and discards nothing. -/
theorem lean12take_zero (xs : List Nat) :
    lean12Take 0 xs = [] := by
  simp [lean12Take]

theorem lean12drop_zero (xs : List Nat) :
    lean12Drop 0 xs = xs := by
  simp [lean12Drop]

/- Cutting the empty sequence stays empty either way. -/
theorem lean12take_nil (n : Nat) :
    lean12Take n [] = [] := by
  cases n <;> simp [lean12Take]

theorem lean12drop_nil (n : Nat) :
    lean12Drop n [] = [] := by
  cases n <;> simp [lean12Drop]

/- Reconstruction: prefix followed by suffix is the
    original sequence, for every cut point. -/
theorem lean12take_append_drop (n : Nat) (xs : List Nat) :
    lean12Take n xs ++ lean12Drop n xs = xs := by
  induction xs generalizing n with
  | nil => cases n <;> simp [lean12Take, lean12Drop]
  | cons x xs ih =>
      cases n with
      | zero => simp [lean12Take, lean12Drop]
      | succ n => simp [lean12Take, lean12Drop, ih n]

/- Own append-length fact, stated locally so this file
    stands alone. -/
theorem lean12length_append (xs ys : List Nat) :
    (xs ++ ys).length = xs.length + ys.length := by
  induction xs with
  | nil => simp
  | cons x xs ih =>
      show (x :: (xs ++ ys)).length =
        (x :: xs).length + ys.length
      simp only [List.length_cons, ih]
      omega

/- The part lengths sum to the whole length: the cut
    partitions the entries, it does not duplicate or
    drop any entry between the two parts. -/
theorem lean12length_take_add_length_drop
    (n : Nat) (xs : List Nat) :
    (lean12Take n xs).length + (lean12Drop n xs).length =
      xs.length := by
  have h := congrArg List.length (lean12take_append_drop n xs)
  rw [lean12length_append] at h
  exact h

/- The kept prefix never exceeds the cut bound n. -/
theorem lean12length_take_le (n : Nat) (xs : List Nat) :
    (lean12Take n xs).length ≤ n := by
  induction xs generalizing n with
  | nil => cases n <;> simp [lean12Take]
  | cons x xs ih =>
      cases n with
      | zero => simp [lean12Take]
      | succ n =>
          have h := ih n
          simp only [lean12Take, List.length_cons]
          omega

/- Neither part is longer than the whole sequence. -/
theorem lean12length_take_le_length
    (n : Nat) (xs : List Nat) :
    (lean12Take n xs).length ≤ xs.length := by
  have h := lean12length_take_add_length_drop n xs
  omega

theorem lean12length_drop_le_length
    (n : Nat) (xs : List Nat) :
    (lean12Drop n xs).length ≤ xs.length := by
  have h := lean12length_take_add_length_drop n xs
  omega

/- Below or at the bound nothing is lost: take is the
    identity and drop is empty. -/
theorem lean12take_of_length_le {n : Nat} {xs : List Nat}
    (h : xs.length ≤ n) : lean12Take n xs = xs := by
  induction xs generalizing n with
  | nil => cases n <;> simp [lean12Take]
  | cons x xs ih =>
      cases n with
      | zero =>
          simp only [List.length_cons] at h
          omega
      | succ n =>
          have h' : xs.length ≤ n := by
            simp only [List.length_cons] at h
            omega
          simp only [lean12Take]
          rw [ih h']

theorem lean12drop_of_length_le {n : Nat} {xs : List Nat}
    (h : xs.length ≤ n) : lean12Drop n xs = [] := by
  induction xs generalizing n with
  | nil => cases n <;> simp [lean12Drop]
  | cons x xs ih =>
      cases n with
      | zero =>
          simp only [List.length_cons] at h
          omega
      | succ n =>
          have h' : xs.length ≤ n := by
            simp only [List.length_cons] at h
            omega
          simp only [lean12Drop]
          exact ih h'

/- Exact no-loss boundary for take: it returns the
    whole sequence iff the sequence fits the bound. -/
theorem lean12take_eq_self_iff {n : Nat} {xs : List Nat} :
    lean12Take n xs = xs ↔ xs.length ≤ n := by
  constructor
  · intro h
    have hlen := congrArg List.length h
    have hle := lean12length_take_le n xs
    omega
  · intro h
    exact lean12take_of_length_le h

/- Exact no-loss boundary for drop: it discards
    nothing iff the sequence fits the bound. -/
theorem lean12drop_eq_nil_iff {n : Nat} {xs : List Nat} :
    lean12Drop n xs = [] ↔ xs.length ≤ n := by
  constructor
  · intro h
    have hsum := lean12length_take_add_length_drop n xs
    have hle := lean12length_take_le n xs
    rw [h] at hsum
    simp at hsum
    omega
  · intro h
    exact lean12drop_of_length_le h

/- Above the bound the loss is visible: the discarded
    suffix is non-empty and the kept prefix is not the
    whole sequence. Truncation there is never silent. -/
theorem lean12drop_ne_nil_of_lt {n : Nat} {xs : List Nat}
    (h : n < xs.length) : lean12Drop n xs ≠ [] := by
  intro hd
  have hle := lean12drop_eq_nil_iff.mp hd
  omega

theorem lean12take_ne_self_of_lt {n : Nat} {xs : List Nat}
    (h : n < xs.length) : lean12Take n xs ≠ xs := by
  intro ht
  have hle := lean12take_eq_self_iff.mp ht
  omega

#check @lean12take_example
#check @lean12drop_example
#check @lean12take_zero
#check @lean12drop_zero
#check @lean12take_nil
#check @lean12drop_nil
#check @lean12take_append_drop
#check @lean12length_append
#check @lean12length_take_add_length_drop
#check @lean12length_take_le
#check @lean12length_take_le_length
#check @lean12length_drop_le_length
#check @lean12take_of_length_le
#check @lean12drop_of_length_le
#check @lean12take_eq_self_iff
#check @lean12drop_eq_nil_iff
#check @lean12drop_ne_nil_of_lt
#check @lean12take_ne_self_of_lt
