/- Triple-rotation boundary (lean-11).

    Distinct from Lean06PairSwapBoundary: swapping a pair
    has order two, but cyclically rotating a triple
    (a, b, c) -> (b, c, a) has order exactly three.
    Rotating three times is the identity, rotating once
    or twice moves (1, 2, 3), the rotation is injective,
    and its square is its inverse: rot p = q exactly when
    p = rot (rot q). The fixed-point question only
    typechecks when all three coordinates share a type;
    there rot p = p holds exactly when a = b and b = c,
    so any triple whose first two coordinates differ is
    never fixed.

    Scope lock only; no novelty claimed -- elementary
    product-type facts. Core Lean only (no Mathlib,
    no sorry). Condition 8: written from scratch. -/

/- Cyclic rotation, stated locally so this file stands
    alone, as the other lean/LeanNN files do. -/
def lean11Rot {α β γ : Type} (p : α × β × γ) : β × γ × α :=
  (p.2.1, p.2.2, p.1)

/- Projections of the rotation are the original
    coordinates, cyclically shifted, definitionally. -/
theorem lean11_rot_fst {α β γ : Type} (p : α × β × γ) :
    (lean11Rot p).1 = p.2.1 :=
  rfl

theorem lean11_rot_snd_fst {α β γ : Type} (p : α × β × γ) :
    (lean11Rot p).2.1 = p.2.2 :=
  rfl

theorem lean11_rot_snd_snd {α β γ : Type} (p : α × β × γ) :
    (lean11Rot p).2.2 = p.1 :=
  rfl

/- Order divides three: rotating three times is the
    identity, for any coordinate types. -/
theorem lean11_rot_rot_rot {α β γ : Type} (p : α × β × γ) :
    lean11Rot (lean11Rot (lean11Rot p)) = p := by
  obtain ⟨a, b, c⟩ := p
  rfl

/- Injectivity: equal rotations come from equal triples.
    Each coordinate of the original is read off the
    rotation. -/
theorem lean11_rot_injective {α β γ : Type}
    {p q : α × β × γ} (h : lean11Rot p = lean11Rot q) :
    p = q := by
  obtain ⟨a, b, c⟩ := p
  obtain ⟨d, e, f⟩ := q
  have h1 : b = e := congrArg Prod.fst h
  have h2 : c = f := congrArg (fun t => t.2.1) h
  have h3 : a = d := congrArg (fun t => t.2.2) h
  subst h3
  subst h1
  subst h2
  rfl

/- The square is the inverse: rot p = q exactly when
    p = rot (rot q), so a rotation can be moved across
    an equality at the cost of two rotations. -/
theorem lean11_rot_eq_iff {α β γ : Type}
    (p : α × β × γ) (q : β × γ × α) :
    lean11Rot p = q ↔ p = lean11Rot (lean11Rot q) := by
  constructor
  · intro h
    calc p = lean11Rot (lean11Rot (lean11Rot p)) :=
          (lean11_rot_rot_rot p).symm
      _ = lean11Rot (lean11Rot q) :=
          congrArg (fun t => lean11Rot (lean11Rot t)) h
  · intro h
    calc lean11Rot p
        = lean11Rot (lean11Rot (lean11Rot q)) :=
          congrArg lean11Rot h
      _ = q := lean11_rot_rot_rot q

/- Fixed-point boundary: for same-type coordinates,
    rot p = p iff the first two coordinates agree and
    the last two agree (hence all three are equal).
    Both agreements are necessary and together
    sufficient for the rotation to leave a triple
    untouched. -/
theorem lean11_rot_fixed_iff {α : Type} (p : α × α × α) :
    lean11Rot p = p ↔ p.1 = p.2.1 ∧ p.2.1 = p.2.2 := by
  constructor
  · intro h
    have h1 : p.2.1 = p.1 := congrArg Prod.fst h
    have h2 : p.2.2 = p.2.1 := congrArg (fun t => t.2.1) h
    exact ⟨h1.symm, h2.symm⟩
  · intro h
    obtain ⟨a, b, c⟩ := p
    have hab : a = b := h.1
    have hbc : b = c := h.2
    subst hab
    subst hbc
    rfl

/- Negative side: if the first two coordinates differ,
    the triple is never fixed; rotating it always
    moves it. -/
theorem lean11_rot_ne_self_of_ne {α : Type} {p : α × α × α}
    (h : p.1 ≠ p.2.1) : lean11Rot p ≠ p := by
  intro hfix
  exact h ((lean11_rot_fixed_iff p).mp hfix).1

/- Concrete witnesses: (1, 2, 3) moves under one and
    under two rotations but returns after three, so the
    order is exactly three, not a divisor of it;
    (4, 4, 4) is fixed. -/
theorem lean11_rot_one_two_three_moves :
    lean11Rot ((1, 2, 3) : Nat × Nat × Nat) ≠ (1, 2, 3) := by
  decide

theorem lean11_rot_rot_one_two_three_moves :
    lean11Rot (lean11Rot ((1, 2, 3) : Nat × Nat × Nat))
      ≠ (1, 2, 3) := by
  decide

theorem lean11_rot_rot_rot_one_two_three :
    lean11Rot (lean11Rot (lean11Rot
      ((1, 2, 3) : Nat × Nat × Nat))) = (1, 2, 3) :=
  rfl

theorem lean11_rot_four_four_four_fixed :
    lean11Rot ((4, 4, 4) : Nat × Nat × Nat) = (4, 4, 4) :=
  rfl
