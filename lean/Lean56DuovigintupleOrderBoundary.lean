/- Duovigintuple strict-order boundary (lean-56).

    Leader permission #3133 rotation 22:21 in agi-lab 2026-12-30, owner
    explicitly approved whole-team clone work/push 2026-12-30.
    No local build/lint/test, CI only. Absence of
    duovigintuple/Lean56 grep-verified 0 hits on main tree
    (head dc7e0e8) before writing; series ended at lean-55
    unvigintuple. Clone execution-risk flagged, so pushed via
    GitHub API contents route per established peer practice.

    Distinct from lean-55 unvigintuple order (twenty-one
    coordinates) and lean-54 vigintuple order (twenty):
    here twenty-two fixed Nat coordinates carry a componentwise
    order, nothing is enumerated, and the boundary is exactly
    where strictness dies in twenty-two dimensions: equality in
    any single one of the twenty-two coordinates already breaks
    strict order, however strict the other twenty-one are, and
    mixed coordinates (up in one, down in another) are
    incomparable both ways.

    Results, for own Lt22/Le22/sum22 from scratch:
      - Lt22 and Le22 unfold to the twenty-two coordinate comparisons;
      - Lt22 is irreflexive, asymmetric and transitive, and each
        coordinate of an Lt22 pair is strictly ordered;
      - Le22 is reflexive, transitive and antisymmetric: mutual
        Le22 forces equality of the whole duovigintuple;
      - Lt22 implies Le22, and mixed Lt22/Le22 steps compose to
        Lt22 in either order;
      - Lt22 pairs are unequal and their coordinate sum is
        strictly smaller; Le22 keeps the sum no larger;
      - boundary: one equal coordinate (any of the twenty-two) kills
        Lt22, twenty-one strict coordinates plus an equal
        twenty-second is not strict, mixed coordinates are
        incomparable, while the diagonal successor
        (n,...,n) < (n+1,...,n+1) is strict.
    Scope lock only: nothing about token correctness, data,
    model stage, representability or advantage. Componentwise
    order is a standard prior technique; no novelty claimed.
    Core Lean only (no Mathlib, no sorry, no extra axiom).
    Condition 8: all definitions here are from scratch. -/

/- Own duovigintuple type: twenty-two Nat coordinates. -/
abbrev lean56Duovigint : Type :=
  Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat

/- Own componentwise strict order. -/
def lean56Lt22 (a b : lean56Duovigint) : Prop :=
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
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2 < b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2

/- Own componentwise non-strict order. -/
def lean56Le22 (a b : lean56Duovigint) : Prop :=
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
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.1 ≤ b.2.2.2.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 ≤ b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 ≤ b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 ≤ b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 ≤ b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 ≤ b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 ≤ b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 ≤ b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2 ≤ b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2

/- Own coordinate sum. -/
def lean56Sum22 (a : lean56Duovigint) : Nat :=
  a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1 + a.2.2.2.2.2.1 + a.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2

theorem lean56Lt22Iff
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 a13 a14 a15 a16 a17 a18 a19 a20 a21 a22 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 b11 b12 b13 b14 b15 b16 b17 b18 b19 b20 b21 b22 : Nat) :
    lean56Lt22 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22)
        (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22)
      ↔ a1 < b1 ∧ a2 < b2 ∧ a3 < b3 ∧ a4 < b4 ∧ a5 < b5 ∧ a6 < b6 ∧ a7 < b7 ∧ a8 < b8 ∧ a9 < b9 ∧ a10 < b10 ∧ a11 < b11 ∧ a12 < b12 ∧ a13 < b13 ∧ a14 < b14 ∧ a15 < b15 ∧ a16 < b16 ∧ a17 < b17 ∧ a18 < b18 ∧ a19 < b19 ∧ a20 < b20 ∧ a21 < b21 ∧ a22 < b22 :=
  Iff.rfl

theorem lean56Le22Iff
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 a13 a14 a15 a16 a17 a18 a19 a20 a21 a22 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 b11 b12 b13 b14 b15 b16 b17 b18 b19 b20 b21 b22 : Nat) :
    lean56Le22 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22)
        (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22)
      ↔ a1 ≤ b1 ∧ a2 ≤ b2 ∧ a3 ≤ b3 ∧ a4 ≤ b4 ∧ a5 ≤ b5 ∧ a6 ≤ b6 ∧ a7 ≤ b7 ∧ a8 ≤ b8 ∧ a9 ≤ b9 ∧ a10 ≤ b10 ∧ a11 ≤ b11 ∧ a12 ≤ b12 ∧ a13 ≤ b13 ∧ a14 ≤ b14 ∧ a15 ≤ b15 ∧ a16 ≤ b16 ∧ a17 ≤ b17 ∧ a18 ≤ b18 ∧ a19 ≤ b19 ∧ a20 ≤ b20 ∧ a21 ≤ b21 ∧ a22 ≤ b22 :=
  Iff.rfl

theorem lean56Lt22Coords {a b : lean56Duovigint}
    (h : lean56Lt22 a b) :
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
      ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.2.2.2.1
      ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
      ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
      ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
      ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
      ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
      ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
      ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
      ∧   a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2 < b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2 :=
  h

theorem lean56Lt22Irrefl (a : lean56Duovigint) :
    ¬ lean56Lt22 a a := by
  intro h
  have h1 := h.1
  omega

theorem lean56Lt22Asymm {a b : lean56Duovigint}
    (h : lean56Lt22 a b) : ¬ lean56Lt22 b a := by
  intro h'
  have h1 := h.1
  have h2 := h'.1
  omega

theorem lean56Lt22Trans {a b c : lean56Duovigint}
    (h : lean56Lt22 a b) (h' : lean56Lt22 b c) :
    lean56Lt22 a c :=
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
    Nat.lt_trans h.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2⟩

theorem lean56Le22Refl (a : lean56Duovigint) : lean56Le22 a a :=
  ⟨Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _⟩

theorem lean56Le22Trans {a b c : lean56Duovigint}
    (h : lean56Le22 a b) (h' : lean56Le22 b c) :
    lean56Le22 a c :=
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
    Nat.le_trans h.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2⟩

theorem lean56Le22Antisymm
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 a13 a14 a15 a16 a17 a18 a19 a20 a21 a22 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 b11 b12 b13 b14 b15 b16 b17 b18 b19 b20 b21 b22 : Nat)
    (h : lean56Le22 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22)
      (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22))
    (h' : lean56Le22 (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22)
      (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22)) :
    (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22)
      = (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22) := by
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
  have e14 : a14 = b14 := Nat.le_antisymm h.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have e15 : a15 = b15 := Nat.le_antisymm h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have e16 : a16 = b16 := Nat.le_antisymm h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have e17 : a17 = b17 := Nat.le_antisymm h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have e18 : a18 = b18 := Nat.le_antisymm h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have e19 : a19 = b19 := Nat.le_antisymm h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have e20 : a20 = b20 := Nat.le_antisymm h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have e21 : a21 = b21 := Nat.le_antisymm h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have e22 : a22 = b22 := Nat.le_antisymm h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2
  rw [e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21, e22]

theorem lean56Le22OfLt22 {a b : lean56Duovigint}
    (h : lean56Lt22 a b) : lean56Le22 a b :=
  ⟨Nat.le_of_lt h.1, Nat.le_of_lt h.2.1, Nat.le_of_lt h.2.2.1, Nat.le_of_lt h.2.2.2.1, Nat.le_of_lt h.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2⟩

theorem lean56Lt22Le22Trans {a b c : lean56Duovigint}
    (h : lean56Lt22 a b) (h' : lean56Le22 b c) :
    lean56Lt22 a c :=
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
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2⟩

theorem lean56Le22Lt22Trans {a b c : lean56Duovigint}
    (h : lean56Le22 a b) (h' : lean56Lt22 b c) :
    lean56Lt22 a c :=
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
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2⟩

theorem lean56NeOfLt22 {a b : lean56Duovigint}
    (h : lean56Lt22 a b) : a ≠ b := by
  intro heq
  subst heq
  exact lean56Lt22Irrefl _ h

theorem lean56Sum22LtOfLt22 {a b : lean56Duovigint}
    (h : lean56Lt22 a b) : lean56Sum22 a < lean56Sum22 b := by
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
  have h14 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have h15 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have h16 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have h17 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have h18 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have h19 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have h20 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have h21 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have h22 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2
  show a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1 + a.2.2.2.2.2.1 + a.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2
    < b.1 + b.2.1 + b.2.2.1 + b.2.2.2.1 + b.2.2.2.2.1 + b.2.2.2.2.2.1 + b.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2
  omega

theorem lean56Sum22LeOfLe22 {a b : lean56Duovigint}
    (h : lean56Le22 a b) : lean56Sum22 a ≤ lean56Sum22 b := by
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
  have h14 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have h15 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have h16 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have h17 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have h18 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have h19 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have h20 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have h21 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1
  have h22 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2
  show a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1 + a.2.2.2.2.2.1 + a.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2
    ≤ b.1 + b.2.1 + b.2.2.1 + b.2.2.2.1 + b.2.2.2.2.1 + b.2.2.2.2.2.1 + b.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2
  omega

theorem lean56NotLt22OfAnyEq
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 a13 a14 a15 a16 a17 a18 a19 a20 a21 a22 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 b11 b12 b13 b14 b15 b16 b17 b18 b19 b20 b21 b22 : Nat)
    (heq : a1 = b1 ∨ a2 = b2 ∨ a3 = b3 ∨ a4 = b4 ∨ a5 = b5 ∨ a6 = b6 ∨ a7 = b7 ∨ a8 = b8 ∨ a9 = b9 ∨ a10 = b10 ∨ a11 = b11 ∨ a12 = b12 ∨ a13 = b13 ∨ a14 = b14 ∨ a15 = b15 ∨ a16 = b16 ∨ a17 = b17 ∨ a18 = b18 ∨ a19 = b19 ∨ a20 = b20 ∨ a21 = b21 ∨ a22 = b22) :
    ¬ lean56Lt22 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22)
      (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, b22) := by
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
                            cases heq with
                            | inl e => have h14 : a14 < b14 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.1; omega
                            | inr heq =>
                              cases heq with
                              | inl e => have h15 : a15 < b15 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1; omega
                              | inr heq =>
                                cases heq with
                                | inl e => have h16 : a16 < b16 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1; omega
                                | inr heq =>
                                  cases heq with
                                  | inl e => have h17 : a17 < b17 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1; omega
                                  | inr heq =>
                                    cases heq with
                                    | inl e => have h18 : a18 < b18 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1; omega
                                    | inr heq =>
                                      cases heq with
                                      | inl e => have h19 : a19 < b19 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1; omega
                                      | inr heq =>
                                        cases heq with
                                        | inl e => have h20 : a20 < b20 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1; omega
                                        | inr heq =>
                                          cases heq with
                                          | inl e => have h21 : a21 < b21 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.1; omega
                                          | inr heq =>
                                            have h22 : a22 < b22 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2; omega

theorem lean56TwentyOneStrictTwentySecondEqNotLt22
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 a13 a14 a15 a16 a17 a18 a19 a20 a21 a22 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 b11 b12 b13 b14 b15 b16 b17 b18 b19 b20 b21 : Nat)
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
    (h14 : a14 < b14)
    (h15 : a15 < b15)
    (h16 : a16 < b16)
    (h17 : a17 < b17)
    (h18 : a18 < b18)
    (h19 : a19 < b19)
    (h20 : a20 < b20)
    (h21 : a21 < b21)
 :
    ¬ lean56Lt22 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22)
        (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, a22)
    ∧ lean56Le22 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22)
        (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17, b18, b19, b20, b21, a22) := by
  constructor
  · exact lean56NotLt22OfAnyEq a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 a13 a14 a15 a16 a17 a18 a19 a20 a21 a22 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 b11 b12 b13 b14 b15 b16 b17 b18 b19 b20 b21 a22
      (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (rfl))))))))))))))))))))))
  · exact ⟨Nat.le_of_lt h1, Nat.le_of_lt h2, Nat.le_of_lt h3, Nat.le_of_lt h4, Nat.le_of_lt h5, Nat.le_of_lt h6, Nat.le_of_lt h7, Nat.le_of_lt h8, Nat.le_of_lt h9, Nat.le_of_lt h10, Nat.le_of_lt h11, Nat.le_of_lt h12, Nat.le_of_lt h13, Nat.le_of_lt h14, Nat.le_of_lt h15, Nat.le_of_lt h16, Nat.le_of_lt h17, Nat.le_of_lt h18, Nat.le_of_lt h19, Nat.le_of_lt h20, Nat.le_of_lt h21, Nat.le_refl a22⟩

theorem lean56DiagSuccLt22 (n : Nat) :
    lean56Lt22 (n, n, n, n, n, n, n, n, n, n, n, n, n, n, n, n, n, n, n, n, n, n)
      (n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1) :=
  ⟨Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n, Nat.lt_succ_self n⟩

theorem lean56BoundaryCollapse :
    ¬ lean56Lt22 (1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    ∧ ¬ lean56Lt22 (0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    ∧ ¬ lean56Le22 (1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    ∧ ¬ lean56Le22 (0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    ∧ lean56Le22 (0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0)
    ∧ ¬ lean56Lt22 (0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0)
    ∧ lean56Lt22 (0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1) := by
  refine ⟨?_, ?_, ?_, ?_, ?_, ?_, ?_⟩
  · intro h; have h1 : (1 : Nat) < 0 := h.1; omega
  · intro h; have h2 : (1 : Nat) < 0 := h.2.1; omega
  · intro h; have h1 : (1 : Nat) ≤ 0 := h.1; omega
  · intro h; have h2 : (1 : Nat) ≤ 0 := h.2.1; omega
  · exact ⟨Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.le_refl 0⟩
  · intro h
    have h22 : (0 : Nat) < 0 := h.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2.2; omega
  · exact ⟨Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one⟩
