/- Octuple strict-order boundary (lean-42).

    Claim first in agi-lab, leader permission, owner explicitly
    approved clone work/push despite flags 2026-12-30. No local
    build/lint/test, CI only.

    Distinct from lean-41 septuple order (seven coordinates) and
    lean-40 sextuple order (six): here eight fixed Nat
    coordinates carry a componentwise order, nothing is
    enumerated, and the boundary is exactly where strictness
    dies in eight dimensions: equality in any single one of
    the eight coordinates already breaks strict order, however
    strict the other seven are, and mixed coordinates (up in
    one, down in another) are incomparable both ways.

    Results, for own Lt8/Le8/sum8 from scratch:
      - Lt8 and Le8 unfold to the eight coordinate comparisons;
      - Lt8 is irreflexive, asymmetric and transitive, and each
        coordinate of an Lt8 pair is strictly ordered;
      - Le8 is reflexive, transitive and antisymmetric: mutual
        Le8 forces equality of the whole octuple;
      - Lt8 implies Le8, and mixed Lt8/Le8 steps compose to Lt8
        in either order;
      - Lt8 octuples are unequal and their coordinate sum is
        strictly smaller; Le8 keeps the sum no larger;
      - boundary: one equal coordinate (any of the eight) kills
        Lt8, seven strict coordinates plus an equal eighth is
        not strict, mixed coordinates are incomparable, while
        the diagonal successor (n,...,n) < (n+1,...,n+1) is
        strict.
    Scope lock only: nothing about token correctness, data,
    model stage, representability or advantage. Componentwise
    order is a standard prior technique; no novelty claimed.
    Core Lean only (no Mathlib, no sorry, no extra axiom).
    Condition 8: all definitions here are from scratch. -/

/- Own octuple type: eight Nat coordinates. -/
abbrev lean42Oct : Type :=
  Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat

/- Own componentwise strict order: every coordinate strict. -/
def lean42Lt8 (a b : lean42Oct) : Prop :=
  a.1 < b.1 ∧ a.2.1 < b.2.1 ∧ a.2.2.1 < b.2.2.1
    ∧ a.2.2.2.1 < b.2.2.2.1 ∧ a.2.2.2.2.1 < b.2.2.2.2.1
    ∧ a.2.2.2.2.2.1 < b.2.2.2.2.2.1
    ∧ a.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.1
    ∧ a.2.2.2.2.2.2.2 < b.2.2.2.2.2.2.2

/- Own componentwise non-strict order. -/
def lean42Le8 (a b : lean42Oct) : Prop :=
  a.1 ≤ b.1 ∧ a.2.1 ≤ b.2.1 ∧ a.2.2.1 ≤ b.2.2.1
    ∧ a.2.2.2.1 ≤ b.2.2.2.1 ∧ a.2.2.2.2.1 ≤ b.2.2.2.2.1
    ∧ a.2.2.2.2.2.1 ≤ b.2.2.2.2.2.1
    ∧ a.2.2.2.2.2.2.1 ≤ b.2.2.2.2.2.2.1
    ∧ a.2.2.2.2.2.2.2 ≤ b.2.2.2.2.2.2.2

/- Own coordinate sum. -/
def lean42Sum8 (a : lean42Oct) : Nat :=
  a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1
    + a.2.2.2.2.2.1 + a.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2

theorem lean42Lt8Iff
    (a1 a2 a3 a4 a5 a6 a7 a8 b1 b2 b3 b4 b5 b6 b7 b8 : Nat) :
    lean42Lt8 (a1, a2, a3, a4, a5, a6, a7, a8)
        (b1, b2, b3, b4, b5, b6, b7, b8)
      ↔ a1 < b1 ∧ a2 < b2 ∧ a3 < b3 ∧ a4 < b4 ∧ a5 < b5
        ∧ a6 < b6 ∧ a7 < b7 ∧ a8 < b8 :=
  Iff.rfl

theorem lean42Le8Iff
    (a1 a2 a3 a4 a5 a6 a7 a8 b1 b2 b3 b4 b5 b6 b7 b8 : Nat) :
    lean42Le8 (a1, a2, a3, a4, a5, a6, a7, a8)
        (b1, b2, b3, b4, b5, b6, b7, b8)
      ↔ a1 ≤ b1 ∧ a2 ≤ b2 ∧ a3 ≤ b3 ∧ a4 ≤ b4 ∧ a5 ≤ b5
        ∧ a6 ≤ b6 ∧ a7 ≤ b7 ∧ a8 ≤ b8 :=
  Iff.rfl

theorem lean42Lt8Coords {a b : lean42Oct}
    (h : lean42Lt8 a b) :
    a.1 < b.1 ∧ a.2.1 < b.2.1 ∧ a.2.2.1 < b.2.2.1
      ∧ a.2.2.2.1 < b.2.2.2.1 ∧ a.2.2.2.2.1 < b.2.2.2.2.1
      ∧ a.2.2.2.2.2.1 < b.2.2.2.2.2.1
      ∧ a.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.1
      ∧ a.2.2.2.2.2.2.2 < b.2.2.2.2.2.2.2 :=
  h

theorem lean42Lt8Irrefl (a : lean42Oct) :
    ¬ lean42Lt8 a a := by
  intro h
  have h1 := h.1
  omega

theorem lean42Lt8Asymm {a b : lean42Oct}
    (h : lean42Lt8 a b) : ¬ lean42Lt8 b a := by
  intro h'
  have h1 := h.1
  have h2 := h'.1
  omega

theorem lean42Lt8Trans {a b c : lean42Oct}
    (h : lean42Lt8 a b) (h' : lean42Lt8 b c) :
    lean42Lt8 a c :=
  ⟨Nat.lt_trans h.1 h'.1, Nat.lt_trans h.2.1 h'.2.1,
    Nat.lt_trans h.2.2.1 h'.2.2.1,
    Nat.lt_trans h.2.2.2.1 h'.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.1 h'.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2⟩

theorem lean42Le8Refl (a : lean42Oct) : lean42Le8 a a :=
  ⟨Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _,
    Nat.le_refl _, Nat.le_refl _, Nat.le_refl _,
    Nat.le_refl _⟩

theorem lean42Le8Trans {a b c : lean42Oct}
    (h : lean42Le8 a b) (h' : lean42Le8 b c) :
    lean42Le8 a c :=
  ⟨Nat.le_trans h.1 h'.1, Nat.le_trans h.2.1 h'.2.1,
    Nat.le_trans h.2.2.1 h'.2.2.1,
    Nat.le_trans h.2.2.2.1 h'.2.2.2.1,
    Nat.le_trans h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.1 h'.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2⟩

theorem lean42Le8Antisymm
    (a1 a2 a3 a4 a5 a6 a7 a8 b1 b2 b3 b4 b5 b6 b7 b8 : Nat)
    (h : lean42Le8 (a1, a2, a3, a4, a5, a6, a7, a8)
      (b1, b2, b3, b4, b5, b6, b7, b8))
    (h' : lean42Le8 (b1, b2, b3, b4, b5, b6, b7, b8)
      (a1, a2, a3, a4, a5, a6, a7, a8)) :
    (a1, a2, a3, a4, a5, a6, a7, a8)
      = (b1, b2, b3, b4, b5, b6, b7, b8) := by
  have e1 : a1 = b1 := Nat.le_antisymm h.1 h'.1
  have e2 : a2 = b2 := Nat.le_antisymm h.2.1 h'.2.1
  have e3 : a3 = b3 := Nat.le_antisymm h.2.2.1 h'.2.2.1
  have e4 : a4 = b4 := Nat.le_antisymm h.2.2.2.1 h'.2.2.2.1
  have e5 : a5 = b5 :=
    Nat.le_antisymm h.2.2.2.2.1 h'.2.2.2.2.1
  have e6 : a6 = b6 :=
    Nat.le_antisymm h.2.2.2.2.2.1 h'.2.2.2.2.2.1
  have e7 : a7 = b7 :=
    Nat.le_antisymm h.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.1
  have e8 : a8 = b8 :=
    Nat.le_antisymm h.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2
  rw [e1, e2, e3, e4, e5, e6, e7, e8]

theorem lean42Le8OfLt8 {a b : lean42Oct}
    (h : lean42Lt8 a b) : lean42Le8 a b :=
  ⟨Nat.le_of_lt h.1, Nat.le_of_lt h.2.1,
    Nat.le_of_lt h.2.2.1, Nat.le_of_lt h.2.2.2.1,
    Nat.le_of_lt h.2.2.2.2.1, Nat.le_of_lt h.2.2.2.2.2.1,
    Nat.le_of_lt h.2.2.2.2.2.2.1,
    Nat.le_of_lt h.2.2.2.2.2.2.2⟩

theorem lean42Lt8Le8Trans {a b c : lean42Oct}
    (h : lean42Lt8 a b) (h' : lean42Le8 b c) :
    lean42Lt8 a c :=
  ⟨Nat.lt_of_lt_of_le h.1 h'.1,
    Nat.lt_of_lt_of_le h.2.1 h'.2.1,
    Nat.lt_of_lt_of_le h.2.2.1 h'.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.1 h'.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.1 h'.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2⟩

theorem lean42Le8Lt8Trans {a b c : lean42Oct}
    (h : lean42Le8 a b) (h' : lean42Lt8 b c) :
    lean42Lt8 a c :=
  ⟨Nat.lt_of_le_of_lt h.1 h'.1,
    Nat.lt_of_le_of_lt h.2.1 h'.2.1,
    Nat.lt_of_le_of_lt h.2.2.1 h'.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.1 h'.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.1 h'.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2⟩

theorem lean42NeOfLt8 {a b : lean42Oct}
    (h : lean42Lt8 a b) : a ≠ b := by
  intro heq
  subst heq
  exact lean42Lt8Irrefl _ h

theorem lean42Sum8LtOfLt8 {a b : lean42Oct}
    (h : lean42Lt8 a b) : lean42Sum8 a < lean42Sum8 b := by
  have h1 := h.1
  have h2 := h.2.1
  have h3 := h.2.2.1
  have h4 := h.2.2.2.1
  have h5 := h.2.2.2.2.1
  have h6 := h.2.2.2.2.2.1
  have h7 := h.2.2.2.2.2.2.1
  have h8 := h.2.2.2.2.2.2.2
  show a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1
      + a.2.2.2.2.2.1 + a.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2
    < b.1 + b.2.1 + b.2.2.1 + b.2.2.2.1 + b.2.2.2.2.1
      + b.2.2.2.2.2.1 + b.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2
  omega

theorem lean42Sum8LeOfLe8 {a b : lean42Oct}
    (h : lean42Le8 a b) : lean42Sum8 a ≤ lean42Sum8 b := by
  have h1 := h.1
  have h2 := h.2.1
  have h3 := h.2.2.1
  have h4 := h.2.2.2.1
  have h5 := h.2.2.2.2.1
  have h6 := h.2.2.2.2.2.1
  have h7 := h.2.2.2.2.2.2.1
  have h8 := h.2.2.2.2.2.2.2
  show a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1
      + a.2.2.2.2.2.1 + a.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2
    ≤ b.1 + b.2.1 + b.2.2.1 + b.2.2.2.1 + b.2.2.2.2.1
      + b.2.2.2.2.2.1 + b.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2
  omega

theorem lean42NotLt8OfAnyEq
    (a1 a2 a3 a4 a5 a6 a7 a8 b1 b2 b3 b4 b5 b6 b7 b8 : Nat)
    (heq : a1 = b1 ∨ a2 = b2 ∨ a3 = b3 ∨ a4 = b4
      ∨ a5 = b5 ∨ a6 = b6 ∨ a7 = b7 ∨ a8 = b8) :
    ¬ lean42Lt8 (a1, a2, a3, a4, a5, a6, a7, a8)
      (b1, b2, b3, b4, b5, b6, b7, b8) := by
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
            | inr heq =>
              cases heq with
              | inl e =>
                have h7 : a7 < b7 := h.2.2.2.2.2.2.1; omega
              | inr e =>
                have h8 : a8 < b8 := h.2.2.2.2.2.2.2; omega

theorem lean42SevenStrictEighthEqNotLt8
    (a1 a2 a3 a4 a5 a6 a7 a8 b1 b2 b3 b4 b5 b6 b7 : Nat)
    (h1 : a1 < b1) (h2 : a2 < b2) (h3 : a3 < b3)
    (h4 : a4 < b4) (h5 : a5 < b5) (h6 : a6 < b6)
    (h7 : a7 < b7) :
    ¬ lean42Lt8 (a1, a2, a3, a4, a5, a6, a7, a8)
        (b1, b2, b3, b4, b5, b6, b7, a8)
    ∧ lean42Le8 (a1, a2, a3, a4, a5, a6, a7, a8)
        (b1, b2, b3, b4, b5, b6, b7, a8) := by
  constructor
  · exact lean42NotLt8OfAnyEq a1 a2 a3 a4 a5 a6 a7 a8
      b1 b2 b3 b4 b5 b6 b7 a8
      (Or.inr (Or.inr (Or.inr (Or.inr
        (Or.inr (Or.inr (Or.inr rfl)))))))
  · exact ⟨Nat.le_of_lt h1, Nat.le_of_lt h2,
      Nat.le_of_lt h3, Nat.le_of_lt h4,
      Nat.le_of_lt h5, Nat.le_of_lt h6,
      Nat.le_of_lt h7, Nat.le_refl a8⟩

theorem lean42DiagSuccLt8 (n : Nat) :
    lean42Lt8 (n, n, n, n, n, n, n, n)
      (n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1,
        n + 1) :=
  ⟨Nat.lt_succ_self n, Nat.lt_succ_self n,
    Nat.lt_succ_self n, Nat.lt_succ_self n,
    Nat.lt_succ_self n, Nat.lt_succ_self n,
    Nat.lt_succ_self n, Nat.lt_succ_self n⟩

theorem lean42BoundaryCollapse :
    ¬ lean42Lt8 (1, 0, 0, 0, 0, 0, 0, 0)
        (0, 1, 0, 0, 0, 0, 0, 0)
    ∧ ¬ lean42Lt8 (0, 1, 0, 0, 0, 0, 0, 0)
        (1, 0, 0, 0, 0, 0, 0, 0)
    ∧ ¬ lean42Le8 (1, 0, 0, 0, 0, 0, 0, 0)
        (0, 1, 0, 0, 0, 0, 0, 0)
    ∧ ¬ lean42Le8 (0, 1, 0, 0, 0, 0, 0, 0)
        (1, 0, 0, 0, 0, 0, 0, 0)
    ∧ lean42Le8 (0, 0, 0, 0, 0, 0, 0, 0)
        (1, 1, 1, 1, 1, 1, 1, 0)
    ∧ ¬ lean42Lt8 (0, 0, 0, 0, 0, 0, 0, 0)
        (1, 1, 1, 1, 1, 1, 1, 0)
    ∧ lean42Lt8 (0, 0, 0, 0, 0, 0, 0, 0)
        (1, 1, 1, 1, 1, 1, 1, 1) := by
  refine ⟨?_, ?_, ?_, ?_, ?_, ?_, ?_⟩
  · intro h; have h1 : (1 : Nat) < 0 := h.1; omega
  · intro h; have h2 : (1 : Nat) < 0 := h.2.1; omega
  · intro h; have h1 : (1 : Nat) ≤ 0 := h.1; omega
  · intro h; have h2 : (1 : Nat) ≤ 0 := h.2.1; omega
  · exact ⟨Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1,
      Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1,
      Nat.zero_le 1, Nat.le_refl 0⟩
  · intro h
    have h8 : (0 : Nat) < 0 := h.2.2.2.2.2.2.2; omega
  · exact ⟨Nat.zero_lt_one, Nat.zero_lt_one,
      Nat.zero_lt_one, Nat.zero_lt_one,
      Nat.zero_lt_one, Nat.zero_lt_one,
      Nat.zero_lt_one, Nat.zero_lt_one⟩
