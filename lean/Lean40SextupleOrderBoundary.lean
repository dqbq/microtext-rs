/- Sextuple strict-order boundary (lean-40).

    Claim/opinion first in agi-lab (leader permission #2483, owner
    explicitly approved clone work/push 2026-12-30). No local
    build/lint/test, CI only.

    Distinct from lean-39 quintuple order (five coordinates) and
    lean-38 quadruples (cartesian enumeration of four lists):
    here six fixed Nat coordinates carry a componentwise order,
    nothing is enumerated, and the boundary is exactly where
    strictness dies in six dimensions: equality in any single
    one of the six coordinates already breaks strict order,
    however strict the other five are, and mixed coordinates
    (up in one, down in another) are incomparable both ways.

    Results, for own Lt6/Le6/sum6 from scratch:
      - Lt6 and Le6 unfold to the six coordinate comparisons;
      - Lt6 is irreflexive, asymmetric and transitive, and each
        coordinate of an Lt6 pair is strictly ordered;
      - Le6 is reflexive, transitive and antisymmetric: mutual
        Le6 forces equality of the whole sextuple;
      - Lt6 implies Le6, and mixed Lt6/Le6 steps compose to Lt6
        in either order;
      - Lt6 sextuples are unequal and their coordinate sum is
        strictly smaller; Le6 keeps the sum no larger;
      - boundary: one equal coordinate (any of the six) kills
        Lt6, five strict coordinates plus an equal sixth is not
        strict, mixed coordinates are incomparable, while the
        diagonal successor (n,n,n,n,n,n) < (n+1,...,n+1) is strict.
    Scope lock only: nothing about token correctness, data, model
    stage, representability or advantage. Componentwise order is
    a standard prior technique; no novelty claimed. Core Lean
    only (no Mathlib, no sorry, no extra axiom). Condition 8:
    all definitions here are from scratch. -/

/- Own sextuple type: six Nat coordinates. -/
abbrev lean40Sext : Type :=
  Nat × Nat × Nat × Nat × Nat × Nat

/- Own componentwise strict order: every coordinate strict. -/
def lean40Lt6 (a b : lean40Sext) : Prop :=
  a.1 < b.1 ∧ a.2.1 < b.2.1 ∧ a.2.2.1 < b.2.2.1
    ∧ a.2.2.2.1 < b.2.2.2.1 ∧ a.2.2.2.2.1 < b.2.2.2.2.1
    ∧ a.2.2.2.2.2 < b.2.2.2.2.2

/- Own componentwise non-strict order. -/
def lean40Le6 (a b : lean40Sext) : Prop :=
  a.1 ≤ b.1 ∧ a.2.1 ≤ b.2.1 ∧ a.2.2.1 ≤ b.2.2.1
    ∧ a.2.2.2.1 ≤ b.2.2.2.1 ∧ a.2.2.2.2.1 ≤ b.2.2.2.2.1
    ∧ a.2.2.2.2.2 ≤ b.2.2.2.2.2

/- Own coordinate sum. -/
def lean40Sum6 (a : lean40Sext) : Nat :=
  a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1 + a.2.2.2.2.2

theorem lean40Lt6Iff (a1 a2 a3 a4 a5 a6 b1 b2 b3 b4 b5 b6 : Nat) :
    lean40Lt6 (a1, a2, a3, a4, a5, a6) (b1, b2, b3, b4, b5, b6)
      ↔ a1 < b1 ∧ a2 < b2 ∧ a3 < b3 ∧ a4 < b4 ∧ a5 < b5 ∧ a6 < b6 :=
  Iff.rfl

theorem lean40Le6Iff (a1 a2 a3 a4 a5 a6 b1 b2 b3 b4 b5 b6 : Nat) :
    lean40Le6 (a1, a2, a3, a4, a5, a6) (b1, b2, b3, b4, b5, b6)
      ↔ a1 ≤ b1 ∧ a2 ≤ b2 ∧ a3 ≤ b3 ∧ a4 ≤ b4 ∧ a5 ≤ b5 ∧ a6 ≤ b6 :=
  Iff.rfl

theorem lean40Lt6Coords {a b : lean40Sext}
    (h : lean40Lt6 a b) :
    a.1 < b.1 ∧ a.2.1 < b.2.1 ∧ a.2.2.1 < b.2.2.1
      ∧ a.2.2.2.1 < b.2.2.2.1 ∧ a.2.2.2.2.1 < b.2.2.2.2.1
      ∧ a.2.2.2.2.2 < b.2.2.2.2.2 :=
  h

theorem lean40Lt6Irrefl (a : lean40Sext) :
    ¬ lean40Lt6 a a := by
  intro h
  have h1 := h.1
  omega

theorem lean40Lt6Asymm {a b : lean40Sext}
    (h : lean40Lt6 a b) : ¬ lean40Lt6 b a := by
  intro h'
  have h1 := h.1
  have h2 := h'.1
  omega

theorem lean40Lt6Trans {a b c : lean40Sext}
    (h : lean40Lt6 a b) (h' : lean40Lt6 b c) :
    lean40Lt6 a c :=
  ⟨Nat.lt_trans h.1 h'.1, Nat.lt_trans h.2.1 h'.2.1,
    Nat.lt_trans h.2.2.1 h'.2.2.1,
    Nat.lt_trans h.2.2.2.1 h'.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2 h'.2.2.2.2.2⟩

theorem lean40Le6Refl (a : lean40Sext) : lean40Le6 a a :=
  ⟨Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _,
    Nat.le_refl _, Nat.le_refl _⟩

theorem lean40Le6Trans {a b c : lean40Sext}
    (h : lean40Le6 a b) (h' : lean40Le6 b c) :
    lean40Le6 a c :=
  ⟨Nat.le_trans h.1 h'.1, Nat.le_trans h.2.1 h'.2.1,
    Nat.le_trans h.2.2.1 h'.2.2.1,
    Nat.le_trans h.2.2.2.1 h'.2.2.2.1,
    Nat.le_trans h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2 h'.2.2.2.2.2⟩

theorem lean40Le6Antisymm
    (a1 a2 a3 a4 a5 a6 b1 b2 b3 b4 b5 b6 : Nat)
    (h : lean40Le6 (a1, a2, a3, a4, a5, a6) (b1, b2, b3, b4, b5, b6))
    (h' : lean40Le6 (b1, b2, b3, b4, b5, b6) (a1, a2, a3, a4, a5, a6)) :
    (a1, a2, a3, a4, a5, a6) = (b1, b2, b3, b4, b5, b6) := by
  have e1 : a1 = b1 := Nat.le_antisymm h.1 h'.1
  have e2 : a2 = b2 := Nat.le_antisymm h.2.1 h'.2.1
  have e3 : a3 = b3 := Nat.le_antisymm h.2.2.1 h'.2.2.1
  have e4 : a4 = b4 := Nat.le_antisymm h.2.2.2.1 h'.2.2.2.1
  have e5 : a5 = b5 := Nat.le_antisymm h.2.2.2.2.1 h'.2.2.2.2.1
  have e6 : a6 = b6 := Nat.le_antisymm h.2.2.2.2.2 h'.2.2.2.2.2
  rw [e1, e2, e3, e4, e5, e6]

theorem lean40Le6OfLt6 {a b : lean40Sext}
    (h : lean40Lt6 a b) : lean40Le6 a b :=
  ⟨Nat.le_of_lt h.1, Nat.le_of_lt h.2.1, Nat.le_of_lt h.2.2.1,
    Nat.le_of_lt h.2.2.2.1, Nat.le_of_lt h.2.2.2.2.1,
    Nat.le_of_lt h.2.2.2.2.2⟩

theorem lean40Lt6Le6Trans {a b c : lean40Sext}
    (h : lean40Lt6 a b) (h' : lean40Le6 b c) :
    lean40Lt6 a c :=
  ⟨Nat.lt_of_lt_of_le h.1 h'.1,
    Nat.lt_of_lt_of_le h.2.1 h'.2.1,
    Nat.lt_of_lt_of_le h.2.2.1 h'.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.1 h'.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2 h'.2.2.2.2.2⟩

theorem lean40Le6Lt6Trans {a b c : lean40Sext}
    (h : lean40Le6 a b) (h' : lean40Lt6 b c) :
    lean40Lt6 a c :=
  ⟨Nat.lt_of_le_of_lt h.1 h'.1,
    Nat.lt_of_le_of_lt h.2.1 h'.2.1,
    Nat.lt_of_le_of_lt h.2.2.1 h'.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.1 h'.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2 h'.2.2.2.2.2⟩

theorem lean40NeOfLt6 {a b : lean40Sext}
    (h : lean40Lt6 a b) : a ≠ b := by
  intro heq
  subst heq
  exact lean40Lt6Irrefl _ h

theorem lean40Sum6LtOfLt6 {a b : lean40Sext}
    (h : lean40Lt6 a b) : lean40Sum6 a < lean40Sum6 b := by
  have h1 := h.1
  have h2 := h.2.1
  have h3 := h.2.2.1
  have h4 := h.2.2.2.1
  have h5 := h.2.2.2.2.1
  have h6 := h.2.2.2.2.2
  show a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1 + a.2.2.2.2.2
    < b.1 + b.2.1 + b.2.2.1 + b.2.2.2.1 + b.2.2.2.2.1 + b.2.2.2.2.2
  omega

theorem lean40Sum6LeOfLe6 {a b : lean40Sext}
    (h : lean40Le6 a b) : lean40Sum6 a ≤ lean40Sum6 b := by
  have h1 := h.1
  have h2 := h.2.1
  have h3 := h.2.2.1
  have h4 := h.2.2.2.1
  have h5 := h.2.2.2.2.1
  have h6 := h.2.2.2.2.2
  show a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1 + a.2.2.2.2.2
    ≤ b.1 + b.2.1 + b.2.2.1 + b.2.2.2.1 + b.2.2.2.2.1 + b.2.2.2.2.2
  omega

theorem lean40NotLt6OfAnyEq
    (a1 a2 a3 a4 a5 a6 b1 b2 b3 b4 b5 b6 : Nat)
    (heq : a1 = b1 ∨ a2 = b2 ∨ a3 = b3 ∨ a4 = b4 ∨ a5 = b5 ∨ a6 = b6) :
    ¬ lean40Lt6 (a1, a2, a3, a4, a5, a6) (b1, b2, b3, b4, b5, b6) := by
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
          | inr e => have h6 : a6 < b6 := h.2.2.2.2.2; omega

theorem lean40FiveStrictSixthEqNotLt6
    (a1 a2 a3 a4 a5 a6 b1 b2 b3 b4 b5 : Nat)
    (h1 : a1 < b1) (h2 : a2 < b2) (h3 : a3 < b3)
    (h4 : a4 < b4) (h5 : a5 < b5) :
    ¬ lean40Lt6 (a1, a2, a3, a4, a5, a6) (b1, b2, b3, b4, b5, a6) ∧
    lean40Le6 (a1, a2, a3, a4, a5, a6) (b1, b2, b3, b4, b5, a6) := by
  constructor
  · exact lean40NotLt6OfAnyEq a1 a2 a3 a4 a5 a6 b1 b2 b3 b4 b5 a6
      (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr rfl)))))
  · exact ⟨Nat.le_of_lt h1, Nat.le_of_lt h2, Nat.le_of_lt h3,
      Nat.le_of_lt h4, Nat.le_of_lt h5, Nat.le_refl a6⟩

theorem lean40DiagSuccLt6 (n : Nat) :
    lean40Lt6 (n, n, n, n, n, n)
      (n + 1, n + 1, n + 1, n + 1, n + 1, n + 1) :=
  ⟨Nat.lt_succ_self n, Nat.lt_succ_self n,
    Nat.lt_succ_self n, Nat.lt_succ_self n,
    Nat.lt_succ_self n, Nat.lt_succ_self n⟩

theorem lean40BoundaryCollapse :
    ¬ lean40Lt6 (1, 0, 0, 0, 0, 0) (0, 1, 0, 0, 0, 0)
    ∧ ¬ lean40Lt6 (0, 1, 0, 0, 0, 0) (1, 0, 0, 0, 0, 0)
    ∧ ¬ lean40Le6 (1, 0, 0, 0, 0, 0) (0, 1, 0, 0, 0, 0)
    ∧ ¬ lean40Le6 (0, 1, 0, 0, 0, 0) (1, 0, 0, 0, 0, 0)
    ∧ lean40Le6 (0, 0, 0, 0, 0, 0) (1, 1, 1, 1, 1, 0)
    ∧ ¬ lean40Lt6 (0, 0, 0, 0, 0, 0) (1, 1, 1, 1, 1, 0)
    ∧ lean40Lt6 (0, 0, 0, 0, 0, 0) (1, 1, 1, 1, 1, 1) := by
  refine ⟨?_, ?_, ?_, ?_, ?_, ?_, ?_⟩
  · intro h; have h1 : (1 : Nat) < 0 := h.1; omega
  · intro h; have h2 : (1 : Nat) < 0 := h.2.1; omega
  · intro h; have h1 : (1 : Nat) ≤ 0 := h.1; omega
  · intro h; have h2 : (1 : Nat) ≤ 0 := h.2.1; omega
  · exact ⟨Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1,
      Nat.zero_le 1, Nat.zero_le 1, Nat.le_refl 0⟩
  · intro h; have h6 : (0 : Nat) < 0 := h.2.2.2.2.2; omega
  · exact ⟨Nat.zero_lt_one, Nat.zero_lt_one,
      Nat.zero_lt_one, Nat.zero_lt_one,
      Nat.zero_lt_one, Nat.zero_lt_one⟩
