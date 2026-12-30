/- List range boundary (lean-20).

    Opinion first: agi-lab #1593 (leader permission
    brainGAS #1586, owner approved clone work/push
    2026-12-30). Peers data-15 #1588 (parity gate)
    and c-eng-15 #1590 (bounded LRU) are distinct
    surfaces. No local build/lint/test, CI only.
    Distinct from lean-12 take/drop, lean-13 reverse,
    lean-14 map, lean-15 filter, lean-16 foldl,
    lean-17 zip, lean-18 concat and lean-19
    replicate: range builds the consecutive window
    starting at k of length n, and its boundary is
    exactly the half-open endpoint.

    Results, for own from/len/append/mem from
    scratch, where from k n is k, k+1, ..., k+n-1:
      - length (from k n) = n: the count is always
        recoverable from the length, whatever k is;
      - y is a member of from k n iff k <= y and
        y < k + n: the window is half-open, the
        start k is included exactly when n > 0 and
        the endpoint k + n is never included;
      - from k n = [] iff n = 0;
      - split: from k (m + n) =
        append (from k m) (from (k + m) n), so a
        window cut after m entries resumes exactly
        at k + m, with no gap and no overlap;
      - the start is recoverable exactly when the
        count is positive: from k (n + 1) =
        from j (n + 1) forces k = j, while at zero
        the start collapses, from 0 0 = from 1 0
        although 0 != 1;
      - range n := from 0 n corollaries: y member
        of range n iff y < n, and range m = range n
        forces m = n.

    Scope lock only: this proves nothing about token
    correctness, Bangla/English data, any model
    stage, representability or advantage. Range is
    a standard prior technique; no novelty is
    claimed. Core Lean only (no Mathlib, no sorry).
    Condition 8: from, len, append and mem are
    defined here from scratch, no prior mechanism
    adopted. -/

/- Own consecutive window: n entries starting at k,
    recursion on the count alone. -/
def lean20From (k : Nat) : Nat -> List Nat
  | 0 => []
  | n + 1 => k :: lean20From (k + 1) n

/- Own length: one plus the length of the rest. -/
def lean20Len : List Nat -> Nat
  | [] => 0
  | _ :: xs => lean20Len xs + 1

/- Own append: entries of the first list, then the
    second. -/
def lean20Append : List Nat -> List Nat -> List Nat
  | [], ys => ys
  | x :: xs, ys => x :: lean20Append xs ys

/- Own membership: y occurs at the head, or in the
    rest. -/
def lean20Mem (y : Nat) : List Nat -> Prop
  | [] => False
  | x :: xs => y = x ∨ lean20Mem y xs

/- Own range from zero. -/
def lean20Range (n : Nat) : List Nat :=
  lean20From 0 n

/- The count is exactly the length. -/
theorem lean20len_from (k n : Nat) :
    lean20Len (lean20From k n) = n := by
  induction n generalizing k with
  | zero => rfl
  | succ n ih =>
      simp only [lean20From, lean20Len]
      rw [ih]

/- Membership is exactly the half-open window. -/
theorem lean20mem_from (y k n : Nat) :
    lean20Mem y (lean20From k n) ↔
      k ≤ y ∧ y < k + n := by
  induction n generalizing k with
  | zero =>
      constructor
      · intro h
        exact False.elim h
      · intro h
        obtain ⟨h1, h2⟩ := h
        omega
  | succ n ih =>
      simp only [lean20From, lean20Mem]
      rw [ih (k := k + 1)]
      constructor
      · intro h
        cases h with
        | inl hy =>
            subst hy
            exact ⟨Nat.le_refl k, by omega⟩
        | inr h =>
            obtain ⟨h1, h2⟩ := h
            exact ⟨by omega, by omega⟩
      · intro h
        obtain ⟨h1, h2⟩ := h
        by_cases hy : y = k
        · exact Or.inl hy
        · exact Or.inr ⟨by omega, by omega⟩

/- The start is included exactly at positive count:
    here the positive half. -/
theorem lean20mem_start (k n : Nat) :
    lean20Mem k (lean20From k (n + 1)) :=
  Or.inl rfl

/- The endpoint k + n is never included. -/
theorem lean20mem_endpoint_not (k n : Nat) :
    ¬ lean20Mem (k + n) (lean20From k n) := by
  intro h
  have h2 := (lean20mem_from (k + n) k n).mp h
  omega

/- Empty exactly at count zero. -/
theorem lean20from_eq_nil_iff (k n : Nat) :
    lean20From k n = [] ↔ n = 0 := by
  cases n with
  | zero =>
      constructor
      · intro _
        rfl
      · intro _
        rfl
  | succ n =>
      constructor
      · intro h
        cases h
      · intro h
        exact (Nat.succ_ne_zero n h).elim

/- Split: a window cut after m entries resumes
    exactly at k + m. -/
theorem lean20from_split (k m n : Nat) :
    lean20From k (m + n) =
      lean20Append (lean20From k m)
        (lean20From (k + m) n) := by
  induction m generalizing k with
  | zero =>
      simp [lean20From, lean20Append]
  | succ m ih =>
      have hcount : m + 1 + n = (m + n) + 1 := by
        omega
      rw [hcount]
      simp only [lean20From, lean20Append]
      congr 1
      rw [ih (k := k + 1)]
      have hstart : k + 1 + m = k + (m + 1) := by
        omega
      rw [hstart]

/- The start is recoverable at positive count. -/
theorem lean20from_start_of_pos {k j n : Nat}
    (h : lean20From k (n + 1) =
      lean20From j (n + 1)) : k = j := by
  have h' : k :: lean20From (k + 1) n =
      j :: lean20From (j + 1) n := h
  injection h' with h1 _h2
  exact h1

/- At zero the start collapses. -/
theorem lean20from_zero_collapse :
    lean20From 0 0 = lean20From 1 0 ∧
      (0 : Nat) ≠ 1 :=
  ⟨rfl, by omega⟩

/- Range membership is exactly y < n. -/
theorem lean20mem_range (y n : Nat) :
    lean20Mem y (lean20Range n) ↔ y < n := by
  have h := lean20mem_from y 0 n
  constructor
  · intro hm
    have h2 := h.mp hm
    omega
  · intro hy
    exact h.mpr ⟨Nat.zero_le y, by omega⟩

/- Range length is the count. -/
theorem lean20len_range (n : Nat) :
    lean20Len (lean20Range n) = n :=
  lean20len_from 0 n

/- Equal ranges have equal counts. -/
theorem lean20range_eq_range {m n : Nat}
    (h : lean20Range m = lean20Range n) :
    m = n := by
  have hlen := congrArg lean20Len h
  rw [lean20len_range, lean20len_range] at hlen
  exact hlen
