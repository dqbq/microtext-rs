/- Pair-swap boundary (lean-06).

    Swapping the coordinates of a pair is an involution and
    is injective for any coordinate types. The boundary is
    the fixed-point question, which only typechecks when
    both coordinates share a type: there, swap p = p holds
    exactly when the two coordinates are already equal, so
    a pair with unequal coordinates is never fixed and
    swapping it always moves it. Also locked: swap p = q
    iff p = swap q (the involution read as an adjunction),
    so either side can be recovered from the other.

    Scope lock only; no novelty claimed -- elementary
    product-type facts. Core Lean only (no Mathlib,
    no sorry). Condition 8: written from scratch. -/

/- Coordinate swap, stated locally so this file stands
    alone, as the other lean/LeanNN files do. -/
def lean06Swap {α β : Type} (p : α × β) : β × α :=
  (p.2, p.1)

/- Projections of the swap are the original coordinates,
    in reverse order, definitionally. -/
theorem lean06_swap_fst {α β : Type} (p : α × β) :
    (lean06Swap p).1 = p.2 :=
  rfl

theorem lean06_swap_snd {α β : Type} (p : α × β) :
    (lean06Swap p).2 = p.1 :=
  rfl

/- Involution: swapping twice is the identity, for any
    coordinate types. -/
theorem lean06_swap_swap {α β : Type} (p : α × β) :
    lean06Swap (lean06Swap p) = p := by
  cases p
  rfl

/- Injectivity: equal swaps come from equal pairs. Each
    coordinate of the original is read off the swap. -/
theorem lean06_swap_injective {α β : Type}
    {p q : α × β} (h : lean06Swap p = lean06Swap q) :
    p = q := by
  obtain ⟨a, b⟩ := p
  obtain ⟨c, d⟩ := q
  have h2 : b = d := congrArg Prod.fst h
  have h1 : a = c := congrArg Prod.snd h
  subst h1
  subst h2
  rfl

/- Adjunction form of the involution: swap p = q exactly
    when p = swap q, so the swap can be moved across an
    equality at no cost. -/
theorem lean06_swap_eq_iff {α β : Type}
    (p : α × β) (q : β × α) :
    lean06Swap p = q ↔ p = lean06Swap q := by
  constructor
  · intro h
    calc p = lean06Swap (lean06Swap p) :=
          (lean06_swap_swap p).symm
      _ = lean06Swap q := congrArg lean06Swap h
  · intro h
    calc lean06Swap p = lean06Swap (lean06Swap q) :=
          congrArg lean06Swap h
      _ = q := lean06_swap_swap q

/- Fixed-point boundary: for same-type coordinates,
    swap p = p iff the coordinates are equal. Equality of
    coordinates is therefore both necessary and sufficient
    for the swap to leave a pair untouched. -/
theorem lean06_swap_fixed_iff {α : Type} (p : α × α) :
    lean06Swap p = p ↔ p.1 = p.2 := by
  constructor
  · intro h
    have h2 : p.2 = p.1 := congrArg Prod.fst h
    exact h2.symm
  · intro h
    obtain ⟨a, b⟩ := p
    have hab : a = b := h
    subst hab
    rfl

/- Negative side: unequal coordinates are never fixed;
    swapping such a pair always moves it. -/
theorem lean06_swap_ne_self_of_ne {α : Type} {p : α × α}
    (h : p.1 ≠ p.2) : lean06Swap p ≠ p := by
  intro hfix
  exact h ((lean06_swap_fixed_iff p).mp hfix)

/- Concrete witnesses: (1, 2) moves under swap, (3, 3)
    is fixed. -/
theorem lean06_swap_one_two_moves :
    lean06Swap ((1, 2) : Nat × Nat) ≠ (1, 2) := by
  decide

theorem lean06_swap_three_three_fixed :
    lean06Swap ((3, 3) : Nat × Nat) = (3, 3) :=
  rfl
