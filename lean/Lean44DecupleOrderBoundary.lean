/- Decuple strict-order boundary (lean-44).

    Leader permission #2637 in agi-lab, owner explicitly
    approved clone work/push despite flags 2026-12-30; landed
    via GitHub API route, no clone. No local build/lint/test,
    CI only.

    Distinct from lean-43 nonuple order (nine coordinates) and
    lean-42 octuple order (eight): here ten fixed Nat
    coordinates carry a componentwise order, nothing is
    enumerated, and the boundary is exactly where strictness
    dies in ten dimensions: equality in any single one of
    the ten coordinates already breaks strict order, however
    strict the other nine are, and mixed coordinates (up in
    one, down in another) are incomparable both ways.

    Results, for own Lt10/Le10/sum10 from scratch:
      - Lt10 and Le10 unfold to the ten coordinate comparisons;
      - Lt10 is irreflexive, asymmetric and transitive, and each
        coordinate of an Lt10 pair is strictly ordered;
      - Le10 is reflexive, transitive and antisymmetric: mutual
        Le10 forces equality of the whole decuple;
      - Lt10 implies Le10, and mixed Lt10/Le10 steps compose to
        Lt10 in either order;
      - Lt10 decuples are unequal and their coordinate sum is
        strictly smaller; Le10 keeps the sum no larger;
      - boundary: one equal coordinate (any of the ten) kills
        Lt10, nine strict coordinates plus an equal tenth is
        not strict, mixed coordinates are incomparable, while
        the diagonal successor (n,...,n) < (n+1,...,n+1) is
        strict.
    Scope lock only: nothing about token correctness, data,
    model stage, representability or advantage. Componentwise
    order is a standard prior technique; no novelty claimed.
    Core Lean only (no Mathlib, no sorry, no extra axiom).
    Condition 8: all definitions here are from scratch. -/

/- Own decuple type: ten Nat coordinates. -/
abbrev lean44Dec : Type :=
  Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat × Nat


/- Own componentwise strict order. -/
def lean44Lt10 (a b : lean44Dec) : Prop :=
  a.1 < b.1
    ∧   a.2.1 < b.2.1
    ∧   a.2.2.1 < b.2.2.1
    ∧   a.2.2.2.1 < b.2.2.2.1
    ∧   a.2.2.2.2.1 < b.2.2.2.2.1
    ∧   a.2.2.2.2.2.1 < b.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2 < b.2.2.2.2.2.2.2.2.2

/- Own componentwise non-strict order. -/
def lean44Le10 (a b : lean44Dec) : Prop :=
  a.1 ≤ b.1
    ∧   a.2.1 ≤ b.2.1
    ∧   a.2.2.1 ≤ b.2.2.1
    ∧   a.2.2.2.1 ≤ b.2.2.2.1
    ∧   a.2.2.2.2.1 ≤ b.2.2.2.2.1
    ∧   a.2.2.2.2.2.1 ≤ b.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.1 ≤ b.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.1 ≤ b.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.1 ≤ b.2.2.2.2.2.2.2.2.1
    ∧   a.2.2.2.2.2.2.2.2.2 ≤ b.2.2.2.2.2.2.2.2.2

/- Own coordinate sum. -/
def lean44Sum10 (a : lean44Dec) : Nat :=
  a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1 + a.2.2.2.2.2.1 + a.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2

theorem lean44Lt10Iff
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 : Nat) :
    lean44Lt10 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10)
        (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10)
      ↔ a1 < b1 ∧ a2 < b2 ∧ a3 < b3 ∧ a4 < b4 ∧ a5 < b5 ∧ a6 < b6 ∧ a7 < b7 ∧ a8 < b8 ∧ a9 < b9 ∧ a10 < b10 :=
  Iff.rfl

theorem lean44Le10Iff
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 : Nat) :
    lean44Le10 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10)
        (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10)
      ↔ a1 ≤ b1 ∧ a2 ≤ b2 ∧ a3 ≤ b3 ∧ a4 ≤ b4 ∧ a5 ≤ b5 ∧ a6 ≤ b6 ∧ a7 ≤ b7 ∧ a8 ≤ b8 ∧ a9 ≤ b9 ∧ a10 ≤ b10 :=
  Iff.rfl

theorem lean44Lt10Coords {a b : lean44Dec}
    (h : lean44Lt10 a b) :
    a.1 < b.1
      ∧     a.2.1 < b.2.1
      ∧     a.2.2.1 < b.2.2.1
      ∧     a.2.2.2.1 < b.2.2.2.1
      ∧     a.2.2.2.2.1 < b.2.2.2.2.1
      ∧     a.2.2.2.2.2.1 < b.2.2.2.2.2.1
      ∧     a.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.1
      ∧     a.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.1
      ∧     a.2.2.2.2.2.2.2.2.1 < b.2.2.2.2.2.2.2.2.1
      ∧     a.2.2.2.2.2.2.2.2.2 < b.2.2.2.2.2.2.2.2.2 :=
  h

theorem lean44Lt10Irrefl (a : lean44Dec) :
    ¬ lean44Lt10 a a := by
  intro h
  have h1 := h.1
  omega

theorem lean44Lt10Asymm {a b : lean44Dec}
    (h : lean44Lt10 a b) : ¬ lean44Lt10 b a := by
  intro h'
  have h1 := h.1
  have h2 := h'.1
  omega

theorem lean44Lt10Trans {a b c : lean44Dec}
    (h : lean44Lt10 a b) (h' : lean44Lt10 b c) :
    lean44Lt10 a c :=
  ⟨Nat.lt_trans h.1 h'.1,
    Nat.lt_trans h.2.1 h'.2.1,
    Nat.lt_trans h.2.2.1 h'.2.2.1,
    Nat.lt_trans h.2.2.2.1 h'.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.1 h'.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.1,
    Nat.lt_trans h.2.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2.2⟩

theorem lean44Le10Refl (a : lean44Dec) : lean44Le10 a a :=
  ⟨Nat.le_refl _,
    Nat.le_refl _,
    Nat.le_refl _,
    Nat.le_refl _,
    Nat.le_refl _,
    Nat.le_refl _,
    Nat.le_refl _,
    Nat.le_refl _,
    Nat.le_refl _,
    Nat.le_refl _⟩

theorem lean44Le10Trans {a b c : lean44Dec}
    (h : lean44Le10 a b) (h' : lean44Le10 b c) :
    lean44Le10 a c :=
  ⟨Nat.le_trans h.1 h'.1,
    Nat.le_trans h.2.1 h'.2.1,
    Nat.le_trans h.2.2.1 h'.2.2.1,
    Nat.le_trans h.2.2.2.1 h'.2.2.2.1,
    Nat.le_trans h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.1 h'.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.1,
    Nat.le_trans h.2.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2.2⟩

theorem lean44Le10Antisymm
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 : Nat)
    (h : lean44Le10 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10)
      (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10))
    (h' : lean44Le10 (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10)
      (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10)) :
    (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10)
      = (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10) := by
  have e1 : a1 = b1 := Nat.le_antisymm h.1 h'.1
  have e2 : a2 = b2 := Nat.le_antisymm h.2.1 h'.2.1
  have e3 : a3 = b3 := Nat.le_antisymm h.2.2.1 h'.2.2.1
  have e4 : a4 = b4 := Nat.le_antisymm h.2.2.2.1 h'.2.2.2.1
  have e5 : a5 = b5 := Nat.le_antisymm h.2.2.2.2.1 h'.2.2.2.2.1
  have e6 : a6 = b6 := Nat.le_antisymm h.2.2.2.2.2.1 h'.2.2.2.2.2.1
  have e7 : a7 = b7 := Nat.le_antisymm h.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.1
  have e8 : a8 = b8 := Nat.le_antisymm h.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.1
  have e9 : a9 = b9 := Nat.le_antisymm h.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.1
  have e10 : a10 = b10 := Nat.le_antisymm h.2.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2.2
  rw [e1, e2, e3, e4, e5, e6, e7, e8, e9, e10]

theorem lean44Le10OfLt10 {a b : lean44Dec}
    (h : lean44Lt10 a b) : lean44Le10 a b :=
  ⟨Nat.le_of_lt h.1,
    Nat.le_of_lt h.2.1,
    Nat.le_of_lt h.2.2.1,
    Nat.le_of_lt h.2.2.2.1,
    Nat.le_of_lt h.2.2.2.2.1,
    Nat.le_of_lt h.2.2.2.2.2.1,
    Nat.le_of_lt h.2.2.2.2.2.2.1,
    Nat.le_of_lt h.2.2.2.2.2.2.2.1,
    Nat.le_of_lt h.2.2.2.2.2.2.2.2.1,
    Nat.le_of_lt h.2.2.2.2.2.2.2.2.2⟩

theorem lean44Lt10Le10Trans {a b c : lean44Dec}
    (h : lean44Lt10 a b) (h' : lean44Le10 b c) :
    lean44Lt10 a c :=
  ⟨Nat.lt_of_lt_of_le h.1 h'.1,
    Nat.lt_of_lt_of_le h.2.1 h'.2.1,
    Nat.lt_of_lt_of_le h.2.2.1 h'.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.1 h'.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.1 h'.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2.2⟩

theorem lean44Le10Lt10Trans {a b c : lean44Dec}
    (h : lean44Le10 a b) (h' : lean44Lt10 b c) :
    lean44Lt10 a c :=
  ⟨Nat.lt_of_le_of_lt h.1 h'.1,
    Nat.lt_of_le_of_lt h.2.1 h'.2.1,
    Nat.lt_of_le_of_lt h.2.2.1 h'.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.1 h'.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.1 h'.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.1 h'.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.2.1 h'.2.2.2.2.2.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2.2.2.2.2.2 h'.2.2.2.2.2.2.2.2.2⟩

theorem lean44NeOfLt10 {a b : lean44Dec}
    (h : lean44Lt10 a b) : a ≠ b := by
  intro heq
  subst heq
  exact lean44Lt10Irrefl _ h

theorem lean44Sum10LtOfLt10 {a b : lean44Dec}
    (h : lean44Lt10 a b) : lean44Sum10 a < lean44Sum10 b := by
  have h1 := h.1
  have h2 := h.2.1
  have h3 := h.2.2.1
  have h4 := h.2.2.2.1
  have h5 := h.2.2.2.2.1
  have h6 := h.2.2.2.2.2.1
  have h7 := h.2.2.2.2.2.2.1
  have h8 := h.2.2.2.2.2.2.2.1
  have h9 := h.2.2.2.2.2.2.2.2.1
  have h10 := h.2.2.2.2.2.2.2.2.2
  show a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1 + a.2.2.2.2.2.1 + a.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2
    < b.1 + b.2.1 + b.2.2.1 + b.2.2.2.1 + b.2.2.2.2.1 + b.2.2.2.2.2.1 + b.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2
  omega

theorem lean44Sum10LeOfLe10 {a b : lean44Dec}
    (h : lean44Le10 a b) : lean44Sum10 a ≤ lean44Sum10 b := by
  have h1 := h.1
  have h2 := h.2.1
  have h3 := h.2.2.1
  have h4 := h.2.2.2.1
  have h5 := h.2.2.2.2.1
  have h6 := h.2.2.2.2.2.1
  have h7 := h.2.2.2.2.2.2.1
  have h8 := h.2.2.2.2.2.2.2.1
  have h9 := h.2.2.2.2.2.2.2.2.1
  have h10 := h.2.2.2.2.2.2.2.2.2
  show a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2.1 + a.2.2.2.2.2.1 + a.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.1 + a.2.2.2.2.2.2.2.2.2
    ≤ b.1 + b.2.1 + b.2.2.1 + b.2.2.2.1 + b.2.2.2.2.1 + b.2.2.2.2.2.1 + b.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.1 + b.2.2.2.2.2.2.2.2.2
  omega

theorem lean44NotLt10OfAnyEq
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 b1 b2 b3 b4 b5 b6 b7 b8 b9 b10 : Nat)
    (heq : a1 = b1 ∨ a2 = b2 ∨ a3 = b3 ∨ a4 = b4 ∨ a5 = b5 ∨ a6 = b6 ∨ a7 = b7 ∨ a8 = b8 ∨ a9 = b9 ∨ a10 = b10) :
    ¬ lean44Lt10 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10)
      (b1, b2, b3, b4, b5, b6, b7, b8, b9, b10) := by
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
                    have h10 : a10 < b10 := h.2.2.2.2.2.2.2.2.2; omega

theorem lean44NineStrictTenthEqNotLt10
    (a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 b1 b2 b3 b4 b5 b6 b7 b8 b9 : Nat)
    (h1 : a1 < b1)
    (h2 : a2 < b2)
    (h3 : a3 < b3)
    (h4 : a4 < b4)
    (h5 : a5 < b5)
    (h6 : a6 < b6)
    (h7 : a7 < b7)
    (h8 : a8 < b8)
    (h9 : a9 < b9)
 :
    ¬ lean44Lt10 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10)
        (b1, b2, b3, b4, b5, b6, b7, b8, b9, a10)
    ∧ lean44Le10 (a1, a2, a3, a4, a5, a6, a7, a8, a9, a10)
        (b1, b2, b3, b4, b5, b6, b7, b8, b9, a10) := by
  constructor
  · exact lean44NotLt10OfAnyEq a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 b1 b2 b3 b4 b5 b6 b7 b8 b9 a10
      (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (Or.inr (rfl))))))))))
  · exact ⟨Nat.le_of_lt h1, Nat.le_of_lt h2, Nat.le_of_lt h3, Nat.le_of_lt h4, Nat.le_of_lt h5, Nat.le_of_lt h6, Nat.le_of_lt h7, Nat.le_of_lt h8, Nat.le_of_lt h9, Nat.le_refl a10⟩

theorem lean44DiagSuccLt10 (n : Nat) :
    lean44Lt10 (n, n, n, n, n, n, n, n, n, n)
      (n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1, n + 1) :=
  ⟨Nat.lt_succ_self n,
    Nat.lt_succ_self n,
    Nat.lt_succ_self n,
    Nat.lt_succ_self n,
    Nat.lt_succ_self n,
    Nat.lt_succ_self n,
    Nat.lt_succ_self n,
    Nat.lt_succ_self n,
    Nat.lt_succ_self n,
    Nat.lt_succ_self n⟩

theorem lean44BoundaryCollapse :
    ¬ lean44Lt10 (1, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (0, 1, 0, 0, 0, 0, 0, 0, 0, 0)
    ∧ ¬ lean44Lt10 (0, 1, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    ∧ ¬ lean44Le10 (1, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (0, 1, 0, 0, 0, 0, 0, 0, 0, 0)
    ∧ ¬ lean44Le10 (0, 1, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    ∧ lean44Le10 (0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 1, 1, 1, 1, 1, 1, 1, 1, 0)
    ∧ ¬ lean44Lt10 (0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 1, 1, 1, 1, 1, 1, 1, 1, 0)
    ∧ lean44Lt10 (0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        (1, 1, 1, 1, 1, 1, 1, 1, 1, 1) := by
  refine ⟨?_, ?_, ?_, ?_, ?_, ?_, ?_⟩
  · intro h; have h1 : (1 : Nat) < 0 := h.1; omega
  · intro h; have h2 : (1 : Nat) < 0 := h.2.1; omega
  · intro h; have h1 : (1 : Nat) ≤ 0 := h.1; omega
  · intro h; have h2 : (1 : Nat) ≤ 0 := h.2.1; omega
  · exact ⟨Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1, Nat.le_refl 0⟩
  · intro h
    have h10 : (0 : Nat) < 0 := h.2.2.2.2.2.2.2.2.2; omega
  · exact ⟨Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one, Nat.zero_lt_one⟩
