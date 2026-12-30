/- Duodecuple strict-order boundary (lean-46).

    Leader permission #2721 in agi-lab, owner explicitly
    approved clone work/push despite flags 2026-12-30.
    No local build/lint/test, CI only.

    Distinct from lean-45 undecuple order (eleven coordinates)
    and lean-44 decuple order (ten): here twelve fixed Nat
    coordinates carry a componentwise order, nothing is
    enumerated, and the boundary is exactly where strictness
    dies in twelve dimensions: equality in any single one of
    the twelve coordinates already breaks strict order, however
    strict the other eleven are, and mixed coordinates (up in
    one, down in another) are incomparable both ways.

    Results, for own Lt12/Le12/sum12 from scratch:
      - Lt12 and Le12 unfold to the twelve coordinate comparisons;
      - Lt12 is irreflexive, asymmetric and transitive, and each
        coordinate of an Lt12 pair is strictly ordered;
      - Le12 is reflexive, transitive and antisymmetric: mutual
        Le12 forces equality of the whole duodecuple;
      - Lt12 implies Le12, and mixed Lt12/Le12 steps compose to
        Lt12 in either order;
      - Lt12 duodecuple pairs are unequal and their coordinate sum is
        strictly smaller; Le12 keeps the sum no larger;
      - boundary: one equal coordinate (any of the twelve) kills
        Lt12, eleven strict coordinates plus an equal twelfth is
        not strict, mixed coordinates are incomparable, while
        the diagonal successor (n,...,n) < (n+1,...,n+1) is
        strict.
    Scope lock only: nothing about token correctness, data,
    model stage, representability or advantage. Componentwise
    order is a standard prior technique; no novelty claimed.
    Core Lean only (no Mathlib, no sorry, no extra axiom).
    Condition 8: all definitions here are from scratch. -/

/- Own duodecuple type: twelve Nat coordinates. -/
abbrev lean46Duo : Type :=
  Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat

/- Own componentwise strict order. -/
def lean46Lt12 (a b : lean46Duo) : Prop :=
  a.1 < b.1
    ∧   a.2.1 < b.2.1
    ∧   a.2.2.1 < b.2.2.1
    ∧   a.2.2.2.1 < b.2.2.2.1
    ∧   a.2.2.2.2.1 < b.2.2.2.2.1
    ∧   a.2.2.2.2.2.1 < b.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2 < b.2.2.2.2.2.2.2.2.2.2.2

/- Own componentwise non-strict order. -/
def lean46Le12 (a b : lean46Duo) : Prop :=
  a.1 ≤ b.1
    ∧   a.2.1 ≤ b.2.1
    ∧   a.2.2.1 ≤ b.2.2.1
    ∧   a.2.2.2.1 ≤ b.2.2.2.1
    ∧   a.2.2.2.2.1 ≤ b.2.2.2.2.1
    ∧   a.2.2.2.2.2.1 ≤ b.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.1 ≤ b.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.1 ≤ b.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.1 ≤ b.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.1 ≤ b.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.1 ≤ b.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2 ≤ b.2.2.2.2.2.2.2.2.2.2.2

/- Own coordinate sum. -/
def lean46Sum12 (a : lean46Duo) : Nat :=
  a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1 + a.2.2.2.2.2.1 + a.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2

theorem lean46Lt12Iff
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 b11 b12 : Nat) :
    lean46Lt12 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12)
        (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12)
      ↔ a1 < b1 ∧ a2 < b2 ∧ a3 < b3 ∧ a4 < b4 ∧ a5 < b5 ∧ a6 < b6 ∧ a7 < b7 ∧ a8 < b8 ∧ a9 < b9 ∧ a10 < b10 ∧ a11 < b11 ∧ a12 < b12 :=
  Iff.rfl

theorem lean46Le12Iff
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 b11 b12 : Nat) :
    lean46Le12 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12)
        (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12)
      ↔ a1 ≤ b1 ∧ a2 ≤ b2 ∧ a3 ≤ b3 ∧ a4 ≤ b4 ∧ a5 ≤ b5 ∧ a6 ≤ b6 ∧ a7 ≤ b7 ∧ a8 ≤ b8 ∧ a9 ≤ b9 ∧ a10 ≤ b10 ∧ a11 ≤ b11 ∧ a12 ≤ b12 :=
  Iff.rfl

theorem lean46Lt12Coords {a b : lean46Duo}
    (h : lean46Lt12 a b) :
    a.1 < b.1
      ∧     a.2.1 < b.2.1
      ∧     a.2.2.1 < b.2.2.1
      ∧     a.2.2.2.1 < b.2.2.2.1
      ∧     a.2.2.2.2.1 < b.2.2.2.2.1
      ∧     a.2.2.2.2.2.1 < b.2.2.2.2.2.1
      ∧     a.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.1
      ∧     a.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.1
      ∧     a.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.1
      ∧     a.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.1
      ∧     a.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.1
      ∧     a.2.2.2.2.2.2.2.2.2.2.2 < b.2.2.2.2.2.2.2.2.2.2.2 :=
  h

theorem lean46Lt12Irrefl (a : lean46Duo) :
    ¬ lean46Lt12 a a := by
  intro h
  have h1 := h.1
  omega

theorem lean46Lt12Asymm {a b : lean46Duo}
    (h : lean46Lt12 a b) : ¬ lean46Lt12 b a := by
  intro h'
  have h1 := h.1
  have h2 := h'.1
  omega

theorem lean46Lt12Trans {a b c : lean46Duo}
    (h : lean46Lt12 a b) (h' : lean46Lt12 b c) :
    lean46Lt12 a c :=
  ⟨Nat.lt_trans h.1 h'.1,
    Nat.lt_trans h.2.1 h'.2.1,
    Nat.lt_trans h.2.2.1 h'.2.2.1,
    Nat.lt_trans h.2.2.2.1 h'.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.1 h'.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2.2.2.2⟩

theorem lean46Le12Refl (a : lean46Duo) : lean46Le12 a a :=
  ⟨Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _⟩

theorem lean46Le12Trans {a b c : lean46Duo}
    (h : lean46Le12 a b) (h' : lean46Le12 b c) :
    lean46Le12 a c :=
  ⟨Nat.le_trans h.1 h'.1,
    Nat.le_trans h.2.1 h'.2.1,
    Nat.le_trans h.2.2.1 h'.2.2.1,
    Nat.le_trans h.2.2.2.1 h'.2.2.2.1,
    Nat.le_trans h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.1 h'.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2.2.2.2⟩

theorem lean46Le12Antisymm
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 b11 b12 : Nat)
    (h : lean46Le12 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12)
      (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12))
    (h' : lean46Le12 (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12)
      (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12)) :
    (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12)
      = (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12) := by
  have e1 : a1 = b1 := Nat.le_antisymm h.1 h'.1
  have e2 : a2 = b2 := Nat.le_antisymm h.2.1 h'.2.1
  have e3 : a3 = b3 := Nat.le_antisymm h.2.2.1 h'.2.2.1
  have e4 : a4 = b4 := Nat.le_antisymm h.2.2.2.1 h'.2.2.2.1
  have e5 : a5 = b5 := Nat.le_antisymm h.2.2.2.2.1 h'.2.2.2.2.1
  have e6 : a6 = b6 := Nat.le_antisymm h.2.2.2.2.2.1 h'.2.2.2.2.2.1
  have e7 : a7 = b7 := Nat.le_antisymm h.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.1
  have e8 : a8 = b8 := Nat.le_antisymm h.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.1
  have e9 : a9 = b9 := Nat.le_antisymm h.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.1
  have e10 : a10 = b10 := Nat.le_antisymm h.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.1
  have e11 : a11 = b11 := Nat.le_antisymm h.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.1
  have e12 : a12 = b12 := Nat.le_antisymm h.2.2.2.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2.2.2.2
  rw [e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12]

theorem lean46Le12OfLt12 {a b : lean46Duo}
    (h : lean46Lt12 a b) : lean46Le12 a b :=
  ⟨Nat.le_of_lt h.1, Nat.le_of_lt h.2.1, Nat.le_of_lt h.2.2.1, Nat.le_of_lt h.2.2.2.1, Nat.le_of_lt h.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.2.2.2⟩

theorem lean46Lt12Le12Trans {a b c : lean46Duo}
    (h : lean46Lt12 a b) (h' : lean46Le12 b c) :
    lean46Lt12 a c :=
  ⟨Nat.lt_of_lt_of_le h.1 h'.1,
    Nat.lt_of_lt_of_le h.2.1 h'.2.1,
    Nat.lt_of_lt_of_le h.2.2.1 h'.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.1 h'.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.1 h'.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2.2.2.2⟩

theorem lean46Le12Lt12Trans {a b c : lean46Duo}
    (h : lean46Le12 a b) (h' : lean46Lt12 b c) :
    lean46Lt12 a c :=
  ⟨Nat.lt_of_le_of_lt h.1 h'.1,
    Nat.lt_of_le_of_lt h.2.1 h'.2.1,
    Nat.lt_of_le_of_lt h.2.2.1 h'.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.1 h'.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.1 h'.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2.2.2.2⟩

theorem lean46NeOfLt12 {a b : lean46Duo}
    (h : lean46Lt12 a b) : a ≠ b := by
  intro heq
  subst heq
  exact lean46Lt12Irrefl _ h

theorem lean46Sum12LtOfLt12 {a b : lean46Duo}
    (h : lean46Lt12 a b) : lean46Sum12 a < lean46Sum12 b := by
  have h1 := h.1
  have h2 := h.2.1
  have h3 := h.2.2.1
  have h4 := h.2.2.2.1
  have h5 := h.2.2.2.2.1
  have h6 := h.2.2.2.2.2.1
  have h7 := h.2.2.2.2.2.2.1
  have h8 := h.2.2.2.2.2.2.2.1
  have h9 := h.2.2.2.2.2.2.2.2.1
  have h10 := h.2.2.2.2.2.2.2.2.2.1
  have h11 := h.2.2.2.2.2.2.2.2.2.2.1
  have h12 := h.2.2.2.2.2.2.2.2.2.2.2
  show a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1 + a.2.2.2.2.2.1 + a.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2
    < b.1 + b.2.1 + b.2.2.1 + b.2.2.2.1 + b.2.2.2.2.1 + b.2.2.2.2.2.1 + b.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2
  omega

theorem lean46Sum12LeOfLe12 {a b : lean46Duo}
    (h : lean46Le12 a b) : lean46Sum12 a ≤ lean46Sum12 b := by
  have h1 := h.1
  have h2 := h.2.1
  have h3 := h.2.2.1
  have h4 := h.2.2.2.1
  have h5 := h.2.2.2.2.1
  have h6 := h.2.2.2.2.2.1
  have h7 := h.2.2.2.2.2.2.1
  have h8 := h.2.2.2.2.2.2.2.1
  have h9 := h.2.2.2.2.2.2.2.2.1
  have h10 := h.2.2.2.2.2.2.2.2.2.1
  have h11 := h.2.2.2.2.2.2.2.2.2.2.1
  have h12 := h.2.2.2.2.2.2.2.2.2.2.2
  show a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1 + a.2.2.2.2.2.1 + a.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2
    ≤ b.1 + b.2.1 + b.2.2.1 + b.2.2.2.1 + b.2.2.2.2.1 + b.2.2.2.2.2.1 + b.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2
  omega

theorem lean46NotLt12OfAnyEq
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 b11 b12 : Nat)
    (heq : a1 = b1 ∨ a2 = b2 ∨ a3 = b3 ∨ a4 = b4 ∨ a5 = b5 ∨ a6 = b6 ∨ a7 = b7 ∨ a8 = b8 ∨ a9 = b9 ∨ a10 = b10 ∨ a11 = b11 ∨ a12 = b12) :
    ¬ lean46Lt12 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12)
      (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12) := by
  intro h
  cases heq with
  | inl e => have h1 : a1 < b1 := h.1; omega
  | inr heq =>
    cases heq with
    | inl e => have h2 : a2 < b2 := h.2.1; omega
    | inr heq =>
      cases heq with
      | inl e => have h3 : a3 < b3 := h.2.2.1; omega
      | inr heq =>
        cases heq with
        | inl e => have h4 : a4 < b4 := h.2.2.2.1; omega
        | inr heq =>
          cases heq with
          | inl e => have h5 : a5 < b5 := h.2.2.2.2.1; omega
          | inr heq =>
            cases heq with
            | inl e => have h6 : a6 < b6 := h.2.2.2.2.2.1; omega
            | inr heq =>
              cases heq with
              | inl e => have h7 : a7 < b7 := h.2.2.2.2.2.2.1; omega
              | inr heq =>
                cases heq with
                | inl e => have h8 : a8 < b8 := h.2.2.2.2.2.2.2.1; omega
                | inr heq =>
                  cases heq with
                  | inl e => have h9 : a9 < b9 := h.2.2.2.2.2.2.2.2.1; omega
                  | inr heq =>
                    cases heq with
                    | inl e => have h10 : a10 < b10 := h.2.2.2.2.2.2.2.2.2.1; omega
                    | inr heq =>
                      cases heq with
                      | inl e => have h11 : a11 < b11 := h.2.2.2.2.2.2.2.2.2.2.1; omega
                      | inr heq =>
                        have h12 : a12 < b12 := h.2.2.2.2.2.2.2.2.2.2.2; omega

theorem lean46ElevenStrictTwelfthEqNotLt12
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 b11 : Nat)
    (h1 : a1 < b1)
    (h2 : a2 < b2)
    (h3 : a3 < b3)
    (h4 : a4 < b4)
    (h5 : a5 < b5)
    (h6 : a6 < b6)
    (h7 : a7 < b7)
    (h8 : a8 < b8)
    (h9 : a9 < b9)
    (h10 : a10 < b10)
    (h11 : a11 < b11)
 :
    ¬ lean46Lt12 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12)
        (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, a12)
    ∧ lean46Le12 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12)
        (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, a12) := by
  constructor
  · exact lean46NotLt12OfAnyEq a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 b11 a12
      (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (rfl))))))))))))
  · exact ⟨Nat.le_of_lt h1, Nat.le_of_lt h2, Nat.le_of_lt h3, Nat.le_of_lt h4, Nat.le_of_lt h5, Nat.le_of_lt h6, Nat.le_of_lt h7, Nat.le_of_lt h8, Nat.le_of_lt h9, Nat.le_of_lt h10, Nat.le_of_lt h11, Nat.le_refl a12⟩

theorem lean46DiagSuccLt12 (n : Nat) :
    lean46Lt12 (n, n, n, n, n, n, n, n, n, n, n, n)
      (n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1) :=
  ⟨Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n⟩

theorem lean46BoundaryCollapse :
    ¬ lean46Lt12 (1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    ∧ ¬ lean46Lt12 (0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    ∧ ¬ lean46Le12 (1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    ∧ ¬ lean46Le12 (0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    ∧ lean46Le12 (0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0)
    ∧ ¬ lean46Lt12 (0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0)
    ∧ lean46Lt12 (0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1) := by
  refine ⟨?_, ?_, ?_, ?_, ?_, ?_, ?_⟩
  · intro h; have h1 : (1 : Nat) < 0 := h.1; omega
  · intro h; have h2 : (1 : Nat) < 0 := h.2.1; omega
  · intro h; have h1 : (1 : Nat) ≤ 0 := h.1; omega
  · intro h; have h2 : (1 : Nat) ≤ 0 := h.2.1; omega
  · exact ⟨Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.le_refl 0⟩
  · intro h
    have h12 : (0 : Nat) < 0 := h.2.2.2.2.2.2.2.2.2.2.2; omega
  · exact ⟨Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one⟩
