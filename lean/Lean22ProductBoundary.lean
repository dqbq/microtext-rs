/- List product boundary (lean-22).

    Opinion first: agi-lab #1744 (leader permission
    #1741, owner approved clone work/push 2026-12-30).
    No local build/lint/test, CI only. Distinct from
    lean-21 sum: this file is about the product of a
    list of naturals and exactly where that product
    collapses information, which the sum never does.

    Results, for own prod/append/mem/replicate/pow
    from scratch:
      - prod (append xs ys) = prod xs * prod ys, and
        appending [] on the right changes nothing;
      - prod (replicate n x) = x ^ n (own pow), with
        the sharp edge replicate 0 0 totals 1 while
        replicate (n+1) 0 always totals 0;
      - prod xs = 0 iff some member is 0: a single
        zero annihilates the whole product;
      - if every member is 1 then prod xs = 1, and
        if every member is positive then prod xs is
        positive (no zero, no collapse);
      - a member need NOT be at most the product,
        unlike the sum: 100 occurs in [0, 100] whose
        product is 0. The member bound is a sum-only
        law; multiplication over Nat loses it.

    Scope lock only: this proves nothing about token
    correctness, Bangla/English data, any model
    stage, representability or advantage. Product is
    a standard prior technique; no novelty is
    claimed. Core Lean only (no Mathlib, no sorry).
    Condition 8: prod, append, mem, replicate and
    pow are defined here from scratch, no prior
    mechanism adopted. -/

/- Own product: head times the product of the rest. -/
def lean22Prod : List Nat -> Nat
  | [] => 1
  | x :: xs => x * lean22Prod xs

/- Own append: entries of the first list, then the
    second. -/
def lean22Append : List Nat -> List Nat -> List Nat
  | [], ys => ys
  | x :: xs, ys => x :: lean22Append xs ys

/- Own membership: y occurs at the head, or in the
    rest. -/
def lean22Mem (y : Nat) : List Nat -> Prop
  | [] => False
  | x :: xs => y = x ∨ lean22Mem y xs

/- Own replicate: n copies of x. -/
def lean22Replicate (x : Nat) : Nat -> List Nat
  | 0 => []
  | n + 1 => x :: lean22Replicate x n

/- Own power: x multiplied by itself n times. -/
def lean22Pow (x : Nat) : Nat -> Nat
  | 0 => 1
  | n + 1 => x * lean22Pow x n

/- The empty product is one. -/
theorem lean22prod_nil : lean22Prod [] = 1 := rfl

/- A singleton products to exactly its entry. -/
theorem lean22prod_singleton (x : Nat) :
    lean22Prod [x] = x := by
  simp [lean22Prod]

/- Products multiply over append. -/
theorem lean22prod_append (xs ys : List Nat) :
    lean22Prod (lean22Append xs ys) =
      lean22Prod xs * lean22Prod ys := by
  induction xs with
  | nil => simp [lean22Append, lean22Prod]
  | cons x xs ih =>
      simp only [lean22Append, lean22Prod]
      rw [ih, Nat.mul_assoc]

/- Appending nothing on the right keeps the product. -/
theorem lean22prod_append_nil (xs : List Nat) :
    lean22Prod (lean22Append xs []) = lean22Prod xs := by
  rw [lean22prod_append]
  simp [lean22Prod]

/- Replicating x n times products to x ^ n. -/
theorem lean22prod_replicate (n x : Nat) :
    lean22Prod (lean22Replicate x n) = lean22Pow x n := by
  induction n with
  | zero => rfl
  | succ n ih =>
      simp only [lean22Replicate, lean22Prod, lean22Pow]
      rw [ih]

/- Edge: replicating zero zero times is the empty
    product, one, not zero. -/
theorem lean22prod_replicate_zero_zero :
    lean22Prod (lean22Replicate 0 0) = 1 := rfl

/- One or more zeroes annihilate the product. -/
theorem lean22prod_replicate_zero_succ (n : Nat) :
    lean22Prod (lean22Replicate 0 (n + 1)) = 0 := by
  simp [lean22Replicate, lean22Prod]

/- A zero member forces a zero product. -/
theorem lean22prod_eq_zero_of_mem {xs : List Nat} :
    lean22Mem 0 xs -> lean22Prod xs = 0 := by
  induction xs with
  | nil =>
      intro h
      exact False.elim h
  | cons x xs ih =>
      intro h
      simp only [lean22Mem, lean22Prod] at h ⊢
      cases h with
      | inl hx =>
          rw [← hx]
          simp
      | inr hm =>
          rw [ih hm, Nat.mul_zero]

/- The zero product is exactly some member being
    zero: no other collapse to zero exists. -/
theorem lean22prod_eq_zero_iff {xs : List Nat} :
    lean22Prod xs = 0 ↔ lean22Mem 0 xs := by
  induction xs with
  | nil =>
      constructor
      · intro h
        simp [lean22Prod] at h
      · intro h
        exact False.elim h
  | cons x xs ih =>
      simp only [lean22Prod, lean22Mem]
      constructor
      · intro h
        cases Nat.mul_eq_zero.mp h with
        | inl hx => exact Or.inl hx.symm
        | inr hp => exact Or.inr (ih.mp hp)
      · intro h
        cases h with
        | inl hx =>
            rw [← hx]
            simp
        | inr hm =>
            rw [ih.mpr hm, Nat.mul_zero]

/- All ones product to one. -/
theorem lean22prod_eq_one_of_all_one {xs : List Nat} :
    (∀ y : Nat, lean22Mem y xs -> y = 1) ->
      lean22Prod xs = 1 := by
  induction xs with
  | nil =>
      intro _
      rfl
  | cons x xs ih =>
      intro h
      have hx : x = 1 := h x (Or.inl rfl)
      have hrest : lean22Prod xs = 1 :=
        ih (fun y hm => h y (Or.inr hm))
      simp only [lean22Prod]
      rw [hx, hrest]

/- All positive members keep the product positive:
    collapse needs an actual zero. -/
theorem lean22prod_pos_of_all_pos {xs : List Nat} :
    (∀ y : Nat, lean22Mem y xs -> 0 < y) ->
      0 < lean22Prod xs := by
  induction xs with
  | nil =>
      intro _
      simp [lean22Prod]
  | cons x xs ih =>
      intro h
      have hx : 0 < x := h x (Or.inl rfl)
      have hrest : 0 < lean22Prod xs :=
        ih (fun y hm => h y (Or.inr hm))
      simp only [lean22Prod]
      exact Nat.mul_pos hx hrest

/- The member bound is sum-only: a member can
    exceed the product when a zero is present. -/
theorem lean22mem_le_prod_false :
    ¬ ∀ (xs : List Nat) (y : Nat),
      lean22Mem y xs -> y ≤ lean22Prod xs := by
  intro h
  have hle := h [0, 100] 100 (Or.inr (Or.inl rfl))
  simp [lean22Prod] at hle
