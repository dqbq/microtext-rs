/- Septuple strict-order boundary (lean-41).

    Claim first in agi-lab, leader permission, owner explicitly
    approved clone work/push despite flags 2026-12-30. No local
    build/lint/test, CI only.

    Distinct from lean-40 sextuple order (six coordinates) and
    lean-39 quintuple order (five): here seven fixed Nat
    coordinates carry a componentwise order, nothing is
    enumerated, and the boundary is exactly where strictness
    dies in seven dimensions: equality in any single one of
    the seven coordinates already breaks strict order, however
    strict the other six are, and mixed coordinates (up in
    one, down in another) are incomparable both ways.

    Results, for own Lt7/Le7/sum7 from scratch:
      - Lt7 and Le7 unfold to the seven coordinate comparisons;
      - Lt7 is irreflexive, asymmetric and transitive, and each
        coordinate of an Lt7 pair is strictly ordered;
      - Le7 is reflexive, transitive and antisymmetric: mutual
        Le7 forces equality of the whole septuple;
      - Lt7 implies Le7, and mixed Lt7/Le7 steps compose to Lt7
        in either order;
      - Lt7 septuples are unequal and their coordinate sum is
        strictly smaller; Le7 keeps the sum no larger;
      - boundary: one equal coordinate (any of the seven) kills
        Lt7, six strict coordinates plus an equal seventh is
        not strict, mixed coordinates are incomparable, while
        the diagonal successor (n,...,n) < (n+1,...,n+1) is
        strict.
    Scope lock only: nothing about token correctness, data,
    model stage, representability or advantage. Componentwise
    order is a standard prior technique; no novelty claimed.
    Core Lean only (no Mathlib, no sorry, no extra axiom).
    Condition 8: all definitions here are from scratch. -/

/- Own septuple type: seven Nat coordinates. -/
abbrev lean41Sept : Type :=
  Nat × Nat × Nat × Nat × Nat × Nat × Nat

/- Own componentwise strict order: every coordinate strict. -/
def lean41Lt7 (a b : lean41Sept) : Prop :=
  a.1 < b.1 ∧ a.2.1 < b.2.1 ∧ a.2.2.1 < b.2.2.1
    ∧ a.2.2.2.1 < b.2.2.2.1 ∧ a.2.2.2.2.1 < b.2.2.2.2.1
    ∧ a.2.2.2.2.2.1 < b.2.2.2.2.2.1
    ∧ a.2.2.2.2.2.2 < b.2.2.2.2.2.2

/- Own componentwise non-strict order. -/
def lean41Le7 (a b : lean41Sept) : Prop :=
  a.1 ≤ b.1 ∧ a.2.1 ≤ b.2.1 ∧ a.2.2.1 ≤ b.2.2.1
    ∧ a.2.2.2.1 ≤ b.2.2.2.1 ∧ a.2.2.2.2.1 ≤ b.2.2.2.2.1
    ∧ a.2.2.2.2.2.1 ≤ b.2.2.2.2.2.1
    ∧ a.2.2.2.2.2.2 ≤ b.2.2.2.2.2.2

/- Own coordinate sum. -/
def lean41Sum7 (a : lean41Sept) : Nat :=
  a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1
    + a.2.2.2.2.2.1 + a.2.2.2.2.2.2

theorem lean41Lt7Iff
    (a1 a2 a3 a4 a5 a6 a7 b1 b2 b3 b4 b5 b6 b7 : Nat) :
    lean41Lt7 (a1, a2, a3, a4, a5, a6, a7)
        (b1, b2, b3, b4, b5, b6, b7)
      ↔ a1 < b1 ∧ a2 < b2 ∧ a3 < b3 ∧ a4 < b4 ∧ a5 < b5
        ∧ a6 < b6 ∧ a7 < b7 :=
  Iff.rfl

theorem lean41Le7Iff
    (a1 a2 a3 a4 a5 a6 a7 b1 b2 b3 b4 b5 b6 b7 : Nat) :
    lean41Le7 (a1, a2, a3, a4, a5, a6, a7)
        (b1, b2, b3, b4, b5, b6, b7)
      ↔ a1 ≤ b1 ∧ a2 ≤ b2 ∧ a3 ≤ b3 ∧ a4 ≤ b4 ∧ a5 ≤ b5
        ∧ a6 ≤ b6 ∧ a7 ≤ b7 :=
  Iff.rfl

theorem lean41Lt7Coords {a b : lean41Sept}
    (h : lean41Lt7 a b) :
    a.1 < b.1 ∧ a.2.1 < b.2.1 ∧ a.2.2.1 < b.2.2.1
      ∧ a.2.2.2.1 < b.2.2.2.1 ∧ a.2.2.2.2.1 < b.2.2.2.2.1
      ∧ a.2.2.2.2.2.1 < b.2.2.2.2.2.1
      ∧ a.2.2.2.2.2.2 < b.2.2.2.2.2.2 :=
  h

theorem lean41Lt7Irrefl (a : lean41Sept) :
    ¬ lean41Lt7 a a := by
  intro h
  have h1 := h.1
  omega

theorem lean41Lt7Asymm {a b : lean41Sept}
    (h : lean41Lt7 a b) : ¬ lean41Lt7 b a := by
  intro h'
  have h1 := h.1
  have h2 := h'.1
  omega

theorem lean41Lt7Trans {a b c : lean41Sept}
    (h : lean41Lt7 a b) (h' : lean41Lt7 b c) :
    lean41Lt7 a c :=
  ⟨Nat.lt_trans h.1 h'.1, Nat.lt_trans h.2.1 h'.2.1,
    Nat.lt_trans h.2.2.1 h'.2.2.1,
    Nat.lt_trans h.2.2.2.1 h'.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.1 h'.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2 h'.2.2.2.2.2.2⟩

theorem lean41Le7Refl (a : lean41Sept) : lean41Le7 a a :=
  ⟨Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _,
    Nat.le_refl _, Nat.le_refl _, Nat.le_refl _⟩

theorem lean41Le7Trans {a b c : lean41Sept}
    (h : lean41Le7 a b) (h' : lean41Le7 b c) :
    lean41Le7 a c :=
  ⟨Nat.le_trans h.1 h'.1, Nat.le_trans h.2.1 h'.2.1,
    Nat.le_trans h.2.2.1 h'.2.2.1,
    Nat.le_trans h.2.2.2.1 h'.2.2.2.1,
    Nat.le_trans h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.1 h'.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2 h'.2.2.2.2.2.2⟩

theorem lean41Le7Antisymm
    (a1 a2 a3 a4 a5 a6 a7 b1 b2 b3 b4 b5 b6 b7 : Nat)
    (h : lean41Le7 (a1, a2, a3, a4, a5, a6, a7)
      (b1, b2, b3, b4, b5, b6, b7))
    (h' : lean41Le7 (b1, b2, b3, b4, b5, b6, b7)
      (a1, a2, a3, a4, a5, a6, a7)) :
    (a1, a2, a3, a4, a5, a6, a7)
      = (b1, b2, b3, b4, b5, b6, b7) := by
  have e1 : a1 = b1 := Nat.le_antisymm h.1 h'.1
  have e2 : a2 = b2 := Nat.le_antisymm h.2.1 h'.2.1
  have e3 : a3 = b3 := Nat.le_antisymm h.2.2.1 h'.2.2.1
  have e4 : a4 = b4 := Nat.le_antisymm h.2.2.2.1 h'.2.2.2.1
  have e5 : a5 = b5 :=
    Nat.le_antisymm h.2.2.2.2.1 h'.2.2.2.2.1
  have e6 : a6 = b6 :=
    Nat.le_antisymm h.2.2.2.2.2.1 h'.2.2.2.2.2.1
  have e7 : a7 = b7 :=
    Nat.le_antisymm h.2.2.2.2.2.2 h'.2.2.2.2.2.2
  rw [e1, e2, e3, e4, e5, e6, e7]

theorem lean41Le7OfLt7 {a b : lean41Sept}
    (h : lean41Lt7 a b) : lean41Le7 a b :=
  ⟨Nat.le_of_lt h.1, Nat.le_of_lt h.2.1,
    Nat.le_of_lt h.2.2.1, Nat.le_of_lt h.2.2.2.1,
    Nat.le_of_lt h.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.1,
    Nat.le_of_lt h.2.2.2.2.2.2⟩

theorem lean41Lt7Le7Trans {a b c : lean41Sept}
    (h : lean41Lt7 a b) (h' : lean41Le7 b c) :
    lean41Lt7 a c :=
  ⟨Nat.lt_of_lt_of_le h.1 h'.1,
    Nat.lt_of_lt_of_le h.2.1 h'.2.1,
    Nat.lt_of_lt_of_le h.2.2.1 h'.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.1 h'.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.1 h'.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2 h'.2.2.2.2.2.2⟩

theorem lean41Le7Lt7Trans {a b c : lean41Sept}
    (h : lean41Le7 a b) (h' : lean41Lt7 b c) :
    lean41Lt7 a c :=
  ⟨Nat.lt_of_le_of_lt h.1 h'.1,
    Nat.lt_of_le_of_lt h.2.1 h'.2.1,
    Nat.lt_of_le_of_lt h.2.2.1 h'.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.1 h'.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.1 h'.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2 h'.2.2.2.2.2.2⟩

theorem lean41NeOfLt7 {a b : lean41Sept}
    (h : lean41Lt7 a b) : a ≠ b := by
  intro heq
  subst heq
  exact lean41Lt7Irrefl _ h

theorem lean41Sum7LtOfLt7 {a b : lean41Sept}
    (h : lean41Lt7 a b) : lean41Sum7 a < lean41Sum7 b := by
  have h1 := h.1
  have h2 := h.2.1
  have h3 := h.2.2.1
  have h4 := h.2.2.2.1
  have h5 := h.2.2.2.2.1
  have h6 := h.2.2.2.2.2.1
  have h7 := h.2.2.2.2.2.2
  show a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1
      + a.2.2.2.2.2.1 + a.2.2.2.2.2.2
    < b.1 + b.2.1 + b.2.2.1 + b.2.2.2.1 + b.2.2.2.2.1
      + b.2.2.2.2.2.1 + b.2.2.2.2.2.2
  omega

theorem lean41Sum7LeOfLe7 {a b : lean41Sept}
    (h : lean41Le7 a b) : lean41Sum7 a ≤ lean41Sum7 b := by
  have h1 := h.1
  have h2 := h.2.1
  have h3 := h.2.2.1
  have h4 := h.2.2.2.1
  have h5 := h.2.2.2.2.1
  have h6 := h.2.2.2.2.2.1
  have h7 := h.2.2.2.2.2.2
  show a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1
      + a.2.2.2.2.2.1 + a.2.2.2.2.2.2
    ≤ b.1 + b.2.1 + b.2.2.1 + b.2.2.2.1 + b.2.2.2.2.1
      + b.2.2.2.2.2.1 + b.2.2.2.2.2.2
  omega

theorem lean41NotLt7OfAnyEq
    (a1 a2 a3 a4 a5 a6 a7 b1 b2 b3 b4 b5 b6 b7 : Nat)
    (heq : a1 = b1 ∨ a2 = b2 ∨ a3 = b3 ∨ a4 = b4
      ∨ a5 = b5 ∨ a6 = b6 ∨ a7 = b7) :
    ¬ lean41Lt7 (a1, a2, a3, a4, a5, a6, a7)
      (b1, b2, b3, b4, b5, b6, b7) := by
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
          | inl e =>
            have h5 : a5 < b5 := h.2.2.2.2.1; omega
          | inr heq =>
            cases heq with
            | inl e =>
              have h6 : a6 < b6 := h.2.2.2.2.2.1; omega
            | inr e =>
              have h7 : a7 < b7 := h.2.2.2.2.2.2; omega

theorem lean41SixStrictSeventhEqNotLt7
    (a1 a2 a3 a4 a5 a6 a7 b1 b2 b3 b4 b5 b6 : Nat)
    (h1 : a1 < b1) (h2 : a2 < b2) (h3 : a3 < b3)
    (h4 : a4 < b4) (h5 : a5 < b5) (h6 : a6 < b6) :
    ¬ lean41Lt7 (a1, a2, a3, a4, a5, a6, a7)
        (b1, b2, b3, b4, b5, b6, a7)
    ∧ lean41Le7 (a1, a2, a3, a4, a5, a6, a7)
        (b1, b2, b3, b4, b5, b6, a7) := by
  constructor
  · exact lean41NotLt7OfAnyEq a1 a2 a3 a4 a5 a6 a7
      b1 b2 b3 b4 b5 b6 a7
      (Or.inr (Or.inr (Or.inr (Or.inr
        (Or.inr (Or.inr rfl))))))
  · exact ⟨Nat.le_of_lt h1, Nat.le_of_lt h2,
      Nat.le_of_lt h3, Nat.le_of_lt h4,
      Nat.le_of_lt h5, Nat.le_of_lt h6, Nat.le_refl a7⟩

theorem lean41DiagSuccLt7 (n : Nat) :
    lean41Lt7 (n, n, n, n, n, n, n)
      (n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1) :=
  ⟨Nat.lt_succ_self n, Nat.lt_succ_self n,
    Nat.lt_succ_self n, Nat.lt_succ_self n,
    Nat.lt_succ_self n, Nat.lt_succ_self n,
    Nat.lt_succ_self n⟩

theorem lean41BoundaryCollapse :
    ¬ lean41Lt7 (1, 0, 0, 0, 0, 0, 0) (0, 1, 0, 0, 0, 0, 0)
    ∧ ¬ lean41Lt7 (0, 1, 0, 0, 0, 0, 0) (1, 0, 0, 0, 0, 0, 0)
    ∧ ¬ lean41Le7 (1, 0, 0, 0, 0, 0, 0) (0, 1, 0, 0, 0, 0, 0)
    ∧ ¬ lean41Le7 (0, 1, 0, 0, 0, 0, 0) (1, 0, 0, 0, 0, 0, 0)
    ∧ lean41Le7 (0, 0, 0, 0, 0, 0, 0) (1, 1, 1, 1, 1, 1, 0)
    ∧ ¬ lean41Lt7 (0, 0, 0, 0, 0, 0, 0) (1, 1, 1, 1, 1, 1, 0)
    ∧ lean41Lt7 (0, 0, 0, 0, 0, 0, 0) (1, 1, 1, 1, 1, 1, 1) := by
  refine ⟨?_, ?_, ?_, ?_, ?_, ?_, ?_⟩
  · intro h; have h1 : (1 : Nat) < 0 := h.1; omega
  · intro h; have h2 : (1 : Nat) < 0 := h.2.1; omega
  · intro h; have h1 : (1 : Nat) ≤ 0 := h.1; omega
  · intro h; have h2 : (1 : Nat) ≤ 0 := h.2.1; omega
  · exact ⟨Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1,
      Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1,
      Nat.le_refl 0⟩
  · intro h
    have h7 : (0 : Nat) < 0 := h.2.2.2.2.2.2; omega
  · exact ⟨Nat.zero_lt_one, Nat.zero_lt_one,
      Nat.zero_lt_one, Nat.zero_lt_one,
      Nat.zero_lt_one, Nat.zero_lt_one,
      Nat.zero_lt_one⟩
