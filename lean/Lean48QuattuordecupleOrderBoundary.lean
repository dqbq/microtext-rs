/- Quattuordecuple strict-order boundary (lean-48).

    Leader permission in agi-lab, owner explicitly
    approved clone work/push despite flags 2026-12-30.
    No local build/lint/test, CI only.

    Distinct from lean-47 tredecuple order (thirteen coordinates)
    and lean-46 duodecuple order (twelve): here fourteen fixed Nat
    coordinates carry a componentwise order, nothing is
    enumerated, and the boundary is exactly where strictness
    dies in fourteen dimensions: equality in any single one of
    the fourteen coordinates already breaks strict order, however
    strict the other thirteen are, and mixed coordinates (up in
    one, down in another) are incomparable both ways.

    Results, for own Lt14/Le14/sum14 from scratch:
      - Lt14 and Le14 unfold to the fourteen coordinate comparisons;
      - Lt14 is irreflexive, asymmetric and transitive, and each
        coordinate of an Lt14 pair is strictly ordered;
      - Le14 is reflexive, transitive and antisymmetric: mutual
        Le14 forces equality of the whole quattuordecuple;
      - Lt14 implies Le14, and mixed Lt14/Le14 steps compose to
        Lt14 in either order;
      - Lt14 pairs are unequal and their coordinate sum is
        strictly smaller; Le14 keeps the sum no larger;
      - boundary: one equal coordinate (any of the fourteen) kills
        Lt14, thirteen strict coordinates plus an equal fourteenth is
        not strict, mixed coordinates are incomparable, while
        the diagonal successor (n,...,n) < (n+1,...,n+1) is
        strict.
    Scope lock only: nothing about token correctness, data,
    model stage, representability or advantage. Componentwise
    order is a standard prior technique; no novelty claimed.
    Core Lean only (no Mathlib, no sorry, no extra axiom).
    Condition 8: all definitions here are from scratch. -/

/- Own quattuordecuple type: fourteen Nat coordinates. -/
abbrev lean48Qua : Type :=
  Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat

/- Own componentwise strict order. -/
def lean48Lt14 (a b : lean48Qua) : Prop :=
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
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2 < b.2.2.2.2.2.2.2.2.2.2.2.2.2

/- Own componentwise non-strict order. -/
def lean48Le14 (a b : lean48Qua) : Prop :=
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
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.1 ≤ b.2.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.1 ≤ b.2.2.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2 ≤ b.2.2.2.2.2.2.2.2.2.2.2.2.2

/- Own coordinate sum. -/
def lean48Sum14 (a : lean48Qua) : Nat :=
  a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1 + a.2.2.2.2.2.1 + a.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2

theorem lean48Lt14Iff
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 a13 a14 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 b11 b12 b13 b14 : Nat) :
    lean48Lt14 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14)
        (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14)
      ↔ a1 < b1 ∧ a2 < b2 ∧ a3 < b3 ∧ a4 < b4 ∧ a5 < b5 ∧ a6 < b6 ∧ a7 < b7 ∧ a8 < b8 ∧ a9 < b9 ∧ a10 < b10 ∧ a11 < b11 ∧ a12 < b12 ∧ a13 < b13 ∧ a14 < b14 :=
  Iff.rfl

theorem lean48Le14Iff
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 a13 a14 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 b11 b12 b13 b14 : Nat) :
    lean48Le14 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14)
        (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14)
      ↔ a1 ≤ b1 ∧ a2 ≤ b2 ∧ a3 ≤ b3 ∧ a4 ≤ b4 ∧ a5 ≤ b5 ∧ a6 ≤ b6 ∧ a7 ≤ b7 ∧ a8 ≤ b8 ∧ a9 ≤ b9 ∧ a10 ≤ b10 ∧ a11 ≤ b11 ∧ a12 ≤ b12 ∧ a13 ≤ b13 ∧ a14 ≤ b14 :=
  Iff.rfl

theorem lean48Lt14Coords {a b : lean48Qua}
    (h : lean48Lt14 a b) :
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
      ∧     a.2.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.2.1
      ∧     a.2.2.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.2.2.1
      ∧     a.2.2.2.2.2.2.2.2.2.2.2.2.2 < b.2.2.2.2.2.2.2.2.2.2.2.2.2 :=
  h

theorem lean48Lt14Irrefl (a : lean48Qua) :
    ¬ lean48Lt14 a a := by
  intro h
  have h1 := h.1
  omega

theorem lean48Lt14Asymm {a b : lean48Qua}
    (h : lean48Lt14 a b) : ¬ lean48Lt14 b a := by
  intro h'
  have h1 := h.1
  have h2 := h'.1
  omega

theorem lean48Lt14Trans {a b c : lean48Qua}
    (h : lean48Lt14 a b) (h' : lean48Lt14 b c) :
    lean48Lt14 a c :=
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
    Nat.lt_trans h.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2.2.2.2.2.2⟩

theorem lean48Le14Refl (a : lean48Qua) : lean48Le14 a a :=
  ⟨Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _⟩

theorem lean48Le14Trans {a b c : lean48Qua}
    (h : lean48Le14 a b) (h' : lean48Le14 b c) :
    lean48Le14 a c :=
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
    Nat.le_trans h.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2.2.2.2.2.2⟩

theorem lean48Le14Antisymm
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 a13 a14 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 b11 b12 b13 b14 : Nat)
    (h : lean48Le14 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14)
      (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14))
    (h' : lean48Le14 (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14)
      (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14)) :
    (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14)
      = (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14) := by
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
  have e12 : a12 = b12 := Nat.le_antisymm h.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.1
  have e13 : a13 = b13 := Nat.le_antisymm h.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.1
  have e14 : a14 = b14 := Nat.le_antisymm h.2.2.2.2.2.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2.2.2.2.2.2
  rw [e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14]

theorem lean48Le14OfLt14 {a b : lean48Qua}
    (h : lean48Lt14 a b) : lean48Le14 a b :=
  ⟨Nat.le_of_lt h.1, Nat.le_of_lt h.2.1, Nat.le_of_lt h.2.2.1, Nat.le_of_lt h.2.2.2.1, Nat.le_of_lt h.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.2⟩

theorem lean48Lt14Le14Trans {a b c : lean48Qua}
    (h : lean48Lt14 a b) (h' : lean48Le14 b c) :
    lean48Lt14 a c :=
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
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2.2.2.2.2.2⟩

theorem lean48Le14Lt14Trans {a b c : lean48Qua}
    (h : lean48Le14 a b) (h' : lean48Lt14 b c) :
    lean48Lt14 a c :=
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
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2.2.2.2.2.2⟩

theorem lean48NeOfLt14 {a b : lean48Qua}
    (h : lean48Lt14 a b) : a ≠ b := by
  intro heq
  subst heq
  exact lean48Lt14Irrefl _ h

theorem lean48Sum14LtOfLt14 {a b : lean48Qua}
    (h : lean48Lt14 a b) : lean48Sum14 a < lean48Sum14 b := by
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
  have h12 := h.2.2.2.2.2.2.2.2.2.2.2.1
  have h13 := h.2.2.2.2.2.2.2.2.2.2.2.2.1
  have h14 := h.2.2.2.2.2.2.2.2.2.2.2.2.2
  show a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1 + a.2.2.2.2.2.1 + a.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2
    < b.1 + b.2.1 + b.2.2.1 + b.2.2.2.1 + b.2.2.2.2.1 + b.2.2.2.2.2.1 + b.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.2
  omega

theorem lean48Sum14LeOfLe14 {a b : lean48Qua}
    (h : lean48Le14 a b) : lean48Sum14 a ≤ lean48Sum14 b := by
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
  have h12 := h.2.2.2.2.2.2.2.2.2.2.2.1
  have h13 := h.2.2.2.2.2.2.2.2.2.2.2.2.1
  have h14 := h.2.2.2.2.2.2.2.2.2.2.2.2.2
  show a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1 + a.2.2.2.2.2.1 + a.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2
    ≤ b.1 + b.2.1 + b.2.2.1 + b.2.2.2.1 + b.2.2.2.2.1 + b.2.2.2.2.2.1 + b.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.2
  omega

theorem lean48NotLt14OfAnyEq
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 a13 a14 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 b11 b12 b13 b14 : Nat)
    (heq : a1 = b1 ∨ a2 = b2 ∨ a3 = b3 ∨ a4 = b4 ∨ a5 = b5 ∨ a6 = b6 ∨ a7 = b7 ∨ a8 = b8 ∨ a9 = b9 ∨ a10 = b10 ∨ a11 = b11 ∨ a12 = b12 ∨ a13 = b13 ∨ a14 = b14) :
    ¬ lean48Lt14 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14)
      (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14) := by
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
                        cases heq with
                        | inl e => have h12 : a12 < b12 := h.2.2.2.2.2.2.2.2.2.2.2.1; omega
                        | inr heq =>
                          cases heq with
                          | inl e => have h13 : a13 < b13 := h.2.2.2.2.2.2.2.2.2.2.2.2.1; omega
                          | inr heq =>
                            have h14 : a14 < b14 := h.2.2.2.2.2.2.2.2.2.2.2.2.2; omega

theorem lean48ThirteenStrictFourteenthEqNotLt14
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 a13 a14 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 b11 b12 b13 : Nat)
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
    (h12 : a12 < b12)
    (h13 : a13 < b13)
 :
    ¬ lean48Lt14 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14)
        (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, a14)
    ∧ lean48Le14 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14)
        (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, a14) := by
  constructor
  · exact lean48NotLt14OfAnyEq a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 a13 a14 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 b11 b12 b13 a14
      (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (rfl))))))))))))))
  · exact ⟨Nat.le_of_lt h1, Nat.le_of_lt h2, Nat.le_of_lt h3, Nat.le_of_lt h4, Nat.le_of_lt h5, Nat.le_of_lt h6, Nat.le_of_lt h7, Nat.le_of_lt h8, Nat.le_of_lt h9, Nat.le_of_lt h10, Nat.le_of_lt h11, Nat.le_of_lt h12, Nat.le_of_lt h13, Nat.le_refl a14⟩

theorem lean48DiagSuccLt14 (n : Nat) :
    lean48Lt14 (n, n, n, n, n, n, n, n, n, n, n, n, n, n)
      (n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1) :=
  ⟨Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n⟩

theorem lean48BoundaryCollapse :
    ¬ lean48Lt14 (1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    ∧ ¬ lean48Lt14 (0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    ∧ ¬ lean48Le14 (1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    ∧ ¬ lean48Le14 (0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    ∧ lean48Le14 (0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0)
    ∧ ¬ lean48Lt14 (0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0)
    ∧ lean48Lt14 (0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1) := by
  refine ⟨?_, ?_, ?_, ?_, ?_, ?_, ?_⟩
  · intro h; have h1 : (1 : Nat) < 0 := h.1; omega
  · intro h; have h2 : (1 : Nat) < 0 := h.2.1; omega
  · intro h; have h1 : (1 : Nat) ≤ 0 := h.1; omega
  · intro h; have h2 : (1 : Nat) ≤ 0 := h.2.1; omega
  · exact ⟨Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.le_refl 0⟩
  · intro h
    have h14 : (0 : Nat) < 0 := h.2.2.2.2.2.2.2.2.2.2.2.2.2; omega
  · exact ⟨Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one⟩
