/- List sum boundary (lean-21).

    Opinion first: agi-lab #1721 (leader permission
    brainGAS #1702, owner approved clone work/push
    2026-12-30). No local build/lint/test, CI only.
    Distinct from lean-12 take/drop, lean-13 reverse,
    lean-14 map, lean-15 filter, lean-16 foldl,
    lean-17 zip, lean-18 concat, lean-19 replicate
    and lean-20 range: this file is about the total
    of a list of naturals and exactly where that
    total can and cannot hide information.

    Results, for own sum/append/len/mem/replicate
    from scratch:
      - sum (append xs ys) = sum xs + sum ys, and
        appending [] on the right changes nothing;
      - sum (replicate n x) = n * x, in particular
        replicating 0 always totals 0;
      - every member is at most the total, so a
        positive member forces a positive total:
        no cancellation is possible over Nat;
      - sum xs = 0 iff every member is 0: the
        zero total is exactly the all-zero list,
        the empty list included;
      - if every member is at most b then
        sum xs <= len xs * b, so the total is
        bounded by count times the member bound.

    Scope lock only: this proves nothing about token
    correctness, Bangla/English data, any model
    stage, representability or advantage. Summation
    is a standard prior technique; no novelty is
    claimed. Core Lean only (no Mathlib, no sorry).
    Condition 8: sum, append, len, mem and replicate
    are defined here from scratch, no prior mechanism
    adopted. -/

/- Own sum: head plus the sum of the rest. -/
def lean21Sum : List Nat -> Nat
  | [] => 0
  | x :: xs => x + lean21Sum xs

/- Own append: entries of the first list, then the
    second. -/
def lean21Append : List Nat -> List Nat -> List Nat
  | [], ys => ys
  | x :: xs, ys => x :: lean21Append xs ys

/- Own length: one plus the length of the rest. -/
def lean21Len : List Nat -> Nat
  | [] => 0
  | _ :: xs => lean21Len xs + 1

/- Own membership: y occurs at the head, or in the
    rest. -/
def lean21Mem (y : Nat) : List Nat -> Prop
  | [] => False
  | x :: xs => y = x ∨ lean21Mem y xs

/- Own replicate: n copies of x. -/
def lean21Replicate (x : Nat) : Nat -> List Nat
  | 0 => []
  | n + 1 => x :: lean21Replicate x n

/- The empty total is zero. -/
theorem lean21sum_nil : lean21Sum [] = 0 := rfl

/- A singleton totals exactly its entry. -/
theorem lean21sum_singleton (x : Nat) :
    lean21Sum [x] = x := by
  simp [lean21Sum]

/- Totals add over append. -/
theorem lean21sum_append (xs ys : List Nat) :
    lean21Sum (lean21Append xs ys) =
      lean21Sum xs + lean21Sum ys := by
  induction xs with
  | nil => simp [lean21Append, lean21Sum]
  | cons x xs ih =>
      simp only [lean21Append, lean21Sum]
      rw [ih]
      omega

/- Appending nothing on the right keeps the total. -/
theorem lean21sum_append_nil (xs : List Nat) :
    lean21Sum (lean21Append xs []) = lean21Sum xs := by
  rw [lean21sum_append]
  simp [lean21Sum]

/- Replicating x n times totals n * x. -/
theorem lean21sum_replicate (n x : Nat) :
    lean21Sum (lean21Replicate x n) = n * x := by
  induction n with
  | zero => simp [lean21Replicate, lean21Sum]
  | succ n ih =>
      simp only [lean21Replicate, lean21Sum]
      rw [ih, Nat.add_mul, Nat.one_mul]
      omega

/- Replicating zero always totals zero. -/
theorem lean21sum_replicate_zero (n : Nat) :
    lean21Sum (lean21Replicate 0 n) = 0 := by
  rw [lean21sum_replicate, Nat.mul_zero]

/- Every member is at most the total. -/
theorem lean21mem_le_sum {y : Nat} {xs : List Nat} :
    lean21Mem y xs -> y ≤ lean21Sum xs := by
  induction xs with
  | nil =>
      intro h
      exact False.elim h
  | cons x xs ih =>
      intro h
      simp only [lean21Mem, lean21Sum] at h ⊢
      cases h with
      | inl hy =>
          subst hy
          omega
      | inr hm =>
          have hle := ih hm
          omega

/- A positive member forces a positive total. -/
theorem lean21sum_pos_of_mem {y : Nat} {xs : List Nat}
    (hm : lean21Mem y xs) (hy : 0 < y) :
    0 < lean21Sum xs := by
  have hle := lean21mem_le_sum hm
  omega

/- The zero total is exactly the all-zero list. -/
theorem lean21sum_eq_zero_iff {xs : List Nat} :
    lean21Sum xs = 0 ↔
      ∀ y : Nat, lean21Mem y xs -> y = 0 := by
  induction xs with
  | nil =>
      constructor
      · intro _ y h
        exact False.elim h
      · intro _
        rfl
  | cons x xs ih =>
      simp only [lean21Sum, lean21Mem]
      constructor
      · intro h y hy
        cases hy with
        | inl hyx =>
            subst hyx
            omega
        | inr hm =>
            have hsum : lean21Sum xs = 0 := by omega
            exact (ih.mp hsum) y hm
      · intro h
        have hx : x = 0 := h x (Or.inl rfl)
        have hsum : lean21Sum xs = 0 :=
          ih.mpr (fun y hm => h y (Or.inr hm))
        omega

/- Count times member bound bounds the total. -/
theorem lean21sum_le_len_mul {xs : List Nat} {b : Nat} :
    (∀ y : Nat, lean21Mem y xs -> y ≤ b) ->
      lean21Sum xs ≤ lean21Len xs * b := by
  induction xs with
  | nil =>
      intro _
      simp [lean21Sum, lean21Len]
  | cons x xs ih =>
      intro h
      have hx : x ≤ b := h x (Or.inl rfl)
      have hrest : lean21Sum xs ≤ lean21Len xs * b :=
        ih (fun y hm => h y (Or.inr hm))
      simp only [lean21Sum, lean21Len, Nat.add_mul,
        Nat.one_mul]
      omega
