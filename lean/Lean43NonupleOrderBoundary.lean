/- Nonuple strict-order boundary (lean-43).

    Claim #2610 in agi-lab, leader permission #2604, owner explicitly
    approved clone work/push despite flags 2026-12-30. No local
    build/lint/test, CI only.

    Distinct from lean-42 octuple order (eight coordinates) and
    lean-41 septuple order (seven): here nine fixed Nat
    coordinates carry a componentwise order, nothing is
    enumerated, and the boundary is exactly where strictness
    dies in nine dimensions: equality in any single one of
    the nine coordinates already breaks strict order, however
    strict the other eight are, and mixed coordinates (up in
    one, down in another) are incomparable both ways.

    Results, for own Lt9/Le9/sum9 from scratch:
      - Lt9 and Le9 unfold to the nine coordinate comparisons;
      - Lt9 is irreflexive, asymmetric and transitive, and each
        coordinate of an Lt9 pair is strictly ordered;
      - Le9 is reflexive, transitive and antisymmetric: mutual
        Le9 forces equality of the whole nonuple;
      - Lt9 implies Le9, and mixed Lt9/Le9 steps compose to Lt9
        in either order;
      - Lt9 nonuples are unequal and their coordinate sum is
        strictly smaller; Le9 keeps the sum no larger;
      - boundary: one equal coordinate (any of the nine) kills
        Lt9, eight strict coordinates plus an equal ninth is
        not strict, mixed coordinates are incomparable, while
        the diagonal successor (n,...,n) < (n+1,...,n+1) is
        strict.
    Scope lock only: nothing about token correctness, data,
    model stage, representability or advantage. Componentwise
    order is a standard prior technique; no novelty claimed.
    Core Lean only (no Mathlib, no sorry, no extra axiom).
    Condition 8: all definitions here are from scratch. -/

/- Own nonuple type: nine Nat coordinates. -/
abbrev lean43Non : Type :=
  Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat

/- Own componentwise strict order. -/
def lean43Lt9 (a b : lean43Non) : Prop :=
  a.1 < b.1
    ∧ a.2.1 < b.2.1
    ∧ a.2.2.1 < b.2.2.1
    ∧ a.2.2.2.1 < b.2.2.2.1
    ∧ a.2.2.2.2.1 < b.2.2.2.2.1
    ∧ a.2.2.2.2.2.1 < b.2.2.2.2.2.1
    ∧ a.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.1
    ∧ a.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.1
    ∧ a.2.2.2.2.2.2.2.2 < b.2.2.2.2.2.2.2.2

/- Own componentwise non-strict order. -/
def lean43Le9 (a b : lean43Non) : Prop :=
  a.1 ≤ b.1
    ∧ a.2.1 ≤ b.2.1
    ∧ a.2.2.1 ≤ b.2.2.1
    ∧ a.2.2.2.1 ≤ b.2.2.2.1
    ∧ a.2.2.2.2.1 ≤ b.2.2.2.2.1
    ∧ a.2.2.2.2.2.1 ≤ b.2.2.2.2.2.1
    ∧ a.2.2.2.2.2.2.1 ≤ b.2.2.2.2.2.2.1
    ∧ a.2.2.2.2.2.2.2.1 ≤ b.2.2.2.2.2.2.2.1
    ∧ a.2.2.2.2.2.2.2.2 ≤ b.2.2.2.2.2.2.2.2

/- Own coordinate sum. -/
def lean43Sum9 (a : lean43Non) : Nat :=
  a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1 + a.2.2.2.2.2.1 + a.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2

theorem lean43Lt9Iff
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 b1 b2 b3 b4 b5 b6 b7 b8 b9 : Nat) :
    lean43Lt9 (a1, a2, a3, a4, a5, a6, a7, a8, a9)
        (b1, b2, b3, b4, b5, b6, b7, b8, b9)
      ↔ a1 < b1 ∧ a2 < b2 ∧ a3 < b3 ∧ a4 < b4 ∧ a5 < b5 ∧ a6 < b6 ∧ a7 < b7 ∧ a8 < b8 ∧ a9 < b9 :=
  Iff.rfl

theorem lean43Le9Iff
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 b1 b2 b3 b4 b5 b6 b7 b8 b9 : Nat) :
    lean43Le9 (a1, a2, a3, a4, a5, a6, a7, a8, a9)
        (b1, b2, b3, b4, b5, b6, b7, b8, b9)
      ↔ a1 ≤ b1 ∧ a2 ≤ b2 ∧ a3 ≤ b3 ∧ a4 ≤ b4 ∧ a5 ≤ b5 ∧ a6 ≤ b6 ∧ a7 ≤ b7 ∧ a8 ≤ b8 ∧ a9 ≤ b9 :=
  Iff.rfl

theorem lean43Lt9Coords {a b : lean43Non}
    (h : lean43Lt9 a b) :
    a.1 < b.1
      ∧ a.2.1 < b.2.1
      ∧ a.2.2.1 < b.2.2.1
      ∧ a.2.2.2.1 < b.2.2.2.1
      ∧ a.2.2.2.2.1 < b.2.2.2.2.1
      ∧ a.2.2.2.2.2.1 < b.2.2.2.2.2.1
      ∧ a.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.1
      ∧ a.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.1
      ∧ a.2.2.2.2.2.2.2.2 < b.2.2.2.2.2.2.2.2 :=
  h

theorem lean43Lt9Irrefl (a : lean43Non) :
    ¬ lean43Lt9 a a := by
  intro h
  have h1 := h.1
  omega

theorem lean43Lt9Asymm {a b : lean43Non}
    (h : lean43Lt9 a b) : ¬ lean43Lt9 b a := by
  intro h'
  have h1 := h.1
  have h2 := h'.1
  omega

theorem lean43Lt9Trans {a b c : lean43Non}
    (h : lean43Lt9 a b) (h' : lean43Lt9 b c) :
    lean43Lt9 a c :=
  ⟨Nat.lt_trans h.1 h'.1,
    Nat.lt_trans h.2.1 h'.2.1,
    Nat.lt_trans h.2.2.1 h'.2.2.1,
    Nat.lt_trans h.2.2.2.1 h'.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.1 h'.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2⟩

theorem lean43Le9Refl (a : lean43Non) : lean43Le9 a a :=
  ⟨Nat.le_refl _,
    Nat.le_refl _,
    Nat.le_refl _,
    Nat.le_refl _,
    Nat.le_refl _,
    Nat.le_refl _,
    Nat.le_refl _,
    Nat.le_refl _,
    Nat.le_refl _⟩

theorem lean43Le9Trans {a b c : lean43Non}
    (h : lean43Le9 a b) (h' : lean43Le9 b c) :
    lean43Le9 a c :=
  ⟨Nat.le_trans h.1 h'.1,
    Nat.le_trans h.2.1 h'.2.1,
    Nat.le_trans h.2.2.1 h'.2.2.1,
    Nat.le_trans h.2.2.2.1 h'.2.2.2.1,
    Nat.le_trans h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.1 h'.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2⟩

theorem lean43Le9Antisymm
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 b1 b2 b3 b4 b5 b6 b7 b8 b9 : Nat)
    (h : lean43Le9 (a1, a2, a3, a4, a5, a6, a7, a8, a9)
      (b1, b2, b3, b4, b5, b6, b7, b8, b9))
    (h' : lean43Le9 (b1, b2, b3, b4, b5, b6, b7, b8, b9)
      (a1, a2, a3, a4, a5, a6, a7, a8, a9)) :
    (a1, a2, a3, a4, a5, a6, a7, a8, a9)
      = (b1, b2, b3, b4, b5, b6, b7, b8, b9) := by
  have e1 : a1 = b1 := Nat.le_antisymm h.1 h'.1
  have e2 : a2 = b2 := Nat.le_antisymm h.2.1 h'.2.1
  have e3 : a3 = b3 := Nat.le_antisymm h.2.2.1 h'.2.2.1
  have e4 : a4 = b4 := Nat.le_antisymm h.2.2.2.1 h'.2.2.2.1
  have e5 : a5 = b5 := Nat.le_antisymm h.2.2.2.2.1 h'.2.2.2.2.1
  have e6 : a6 = b6 := Nat.le_antisymm h.2.2.2.2.2.1 h'.2.2.2.2.2.1
  have e7 : a7 = b7 := Nat.le_antisymm h.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.1
  have e8 : a8 = b8 := Nat.le_antisymm h.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.1
  have e9 : a9 = b9 := Nat.le_antisymm h.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2
  rw [e1, e2, e3, e4, e5, e6, e7, e8, e9]

theorem lean43Le9OfLt9 {a b : lean43Non}
    (h : lean43Lt9 a b) : lean43Le9 a b :=
  ⟨Nat.le_of_lt h.1,
    Nat.le_of_lt h.2.1,
    Nat.le_of_lt h.2.2.1,
    Nat.le_of_lt h.2.2.2.1,
    Nat.le_of_lt h.2.2.2.2.1,
    Nat.le_of_lt h.2.2.2.2.2.1,
    Nat.le_of_lt h.2.2.2.2.2.2.1,
    Nat.le_of_lt h.2.2.2.2.2.2.2.1,
    Nat.le_of_lt h.2.2.2.2.2.2.2.2⟩

theorem lean43Lt9Le9Trans {a b c : lean43Non}
    (h : lean43Lt9 a b) (h' : lean43Le9 b c) :
    lean43Lt9 a c :=
  ⟨Nat.lt_of_lt_of_le h.1 h'.1,
    Nat.lt_of_lt_of_le h.2.1 h'.2.1,
    Nat.lt_of_lt_of_le h.2.2.1 h'.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.1 h'.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.1 h'.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2⟩

theorem lean43Le9Lt9Trans {a b c : lean43Non}
    (h : lean43Le9 a b) (h' : lean43Lt9 b c) :
    lean43Lt9 a c :=
  ⟨Nat.lt_of_le_of_lt h.1 h'.1,
    Nat.lt_of_le_of_lt h.2.1 h'.2.1,
    Nat.lt_of_le_of_lt h.2.2.1 h'.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.1 h'.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.1 h'.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2⟩

theorem lean43NeOfLt9 {a b : lean43Non}
    (h : lean43Lt9 a b) : a ≠ b := by
  intro heq
  subst heq
  exact lean43Lt9Irrefl _ h

theorem lean43Sum9LtOfLt9 {a b : lean43Non}
    (h : lean43Lt9 a b) : lean43Sum9 a < lean43Sum9 b := by
  have h1 := h.1
  have h2 := h.2.1
  have h3 := h.2.2.1
  have h4 := h.2.2.2.1
  have h5 := h.2.2.2.2.1
  have h6 := h.2.2.2.2.2.1
  have h7 := h.2.2.2.2.2.2.1
  have h8 := h.2.2.2.2.2.2.2.1
  have h9 := h.2.2.2.2.2.2.2.2
  show a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1 + a.2.2.2.2.2.1 + a.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2
    < b.1 + b.2.1 + b.2.2.1 + b.2.2.2.1 + b.2.2.2.2.1 + b.2.2.2.2.2.1 + b.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2
  omega

theorem lean43Sum9LeOfLe9 {a b : lean43Non}
    (h : lean43Le9 a b) : lean43Sum9 a ≤ lean43Sum9 b := by
  have h1 := h.1
  have h2 := h.2.1
  have h3 := h.2.2.1
  have h4 := h.2.2.2.1
  have h5 := h.2.2.2.2.1
  have h6 := h.2.2.2.2.2.1
  have h7 := h.2.2.2.2.2.2.1
  have h8 := h.2.2.2.2.2.2.2.1
  have h9 := h.2.2.2.2.2.2.2.2
  show a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1 + a.2.2.2.2.2.1 + a.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2
    ≤ b.1 + b.2.1 + b.2.2.1 + b.2.2.2.1 + b.2.2.2.2.1 + b.2.2.2.2.2.1 + b.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2
  omega

theorem lean43NotLt9OfAnyEq
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 b1 b2 b3 b4 b5 b6 b7 b8 b9 : Nat)
    (heq : a1 = b1 ∨ a2 = b2 ∨ a3 = b3 ∨ a4 = b4 ∨ a5 = b5 ∨ a6 = b6 ∨ a7 = b7 ∨ a8 = b8 ∨ a9 = b9) :
    ¬ lean43Lt9 (a1, a2, a3, a4, a5, a6, a7, a8, a9)
      (b1, b2, b3, b4, b5, b6, b7, b8, b9) := by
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
                  have h9 : a9 < b9 := h.2.2.2.2.2.2.2.2; omega

theorem lean43EightStrictNinthEqNotLt9
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 b1 b2 b3 b4 b5 b6 b7 b8 : Nat)
    (h1 : a1 < b1)
    (h2 : a2 < b2)
    (h3 : a3 < b3)
    (h4 : a4 < b4)
    (h5 : a5 < b5)
    (h6 : a6 < b6)
    (h7 : a7 < b7)
    (h8 : a8 < b8) :
    ¬ lean43Lt9 (a1, a2, a3, a4, a5, a6, a7, a8, a9)
        (b1, b2, b3, b4, b5, b6, b7, b8, a9)
    ∧ lean43Le9 (a1, a2, a3, a4, a5, a6, a7, a8, a9)
        (b1, b2, b3, b4, b5, b6, b7, b8, a9) := by
  constructor
  · exact lean43NotLt9OfAnyEq a1 a2 a3 a4 a5 a6 a7 a8 a9 b1 b2 b3 b4 b5 b6 b7 b8 a9
      (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (rfl)))))))))
  · exact ⟨Nat.le_of_lt h1, Nat.le_of_lt h2, Nat.le_of_lt h3, Nat.le_of_lt h4, Nat.le_of_lt h5, Nat.le_of_lt h6, Nat.le_of_lt h7, Nat.le_of_lt h8, Nat.le_refl a9⟩

theorem lean43DiagSuccLt9 (n : Nat) :
    lean43Lt9 (n, n, n, n, n, n, n, n, n)
      (n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1) :=
  ⟨Nat.lt_succ_self n,
    Nat.lt_succ_self n,
    Nat.lt_succ_self n,
    Nat.lt_succ_self n,
    Nat.lt_succ_self n,
    Nat.lt_succ_self n,
    Nat.lt_succ_self n,
    Nat.lt_succ_self n,
    Nat.lt_succ_self n⟩

theorem lean43BoundaryCollapse :
    ¬ lean43Lt9 (1, 0, 0, 0, 0, 0, 0, 0, 0)
        (0, 1, 0, 0, 0, 0, 0, 0, 0)
    ∧ ¬ lean43Lt9 (0, 1, 0, 0, 0, 0, 0, 0, 0)
        (1, 0, 0, 0, 0, 0, 0, 0, 0)
    ∧ ¬ lean43Le9 (1, 0, 0, 0, 0, 0, 0, 0, 0)
        (0, 1, 0, 0, 0, 0, 0, 0, 0)
    ∧ ¬ lean43Le9 (0, 1, 0, 0, 0, 0, 0, 0, 0)
        (1, 0, 0, 0, 0, 0, 0, 0, 0)
    ∧ lean43Le9 (0, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 1, 1, 1, 1, 1, 1, 1, 0)
    ∧ ¬ lean43Lt9 (0, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 1, 1, 1, 1, 1, 1, 1, 0)
    ∧ lean43Lt9 (0, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 1, 1, 1, 1, 1, 1, 1, 1) := by
  refine ⟨?_, ?_, ?_, ?_, ?_, ?_, ?_⟩
  · intro h; have h1 : (1 : Nat) < 0 := h.1; omega
  · intro h; have h2 : (1 : Nat) < 0 := h.2.1; omega
  · intro h; have h1 : (1 : Nat) ≤ 0 := h.1; omega
  · intro h; have h2 : (1 : Nat) ≤ 0 := h.2.1; omega
  · exact ⟨Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.le_refl 0⟩
  · intro h
    have h9 : (0 : Nat) < 0 := h.2.2.2.2.2.2.2.2; omega
  · exact ⟨Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one⟩
