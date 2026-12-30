/- Quintuple strict-order boundary (lean-39).

    Opinion/claim first: agi-lab #2449, confirmed after inspection
    in agi-lab (leader permission #2437, owner explicitly approved
    clone work/push 2026-12-30). No local build/lint/test, CI only.

    Distinct from lean-38 quadruples, which enumerates a cartesian
    product of four lists: here nothing is enumerated. Five fixed
    Nat coordinates carry a componentwise order, and the boundary
    is exactly where strictness dies: equality in any single one
    of the five coordinates already breaks strict order, however
    strict the other four are, and mixed coordinates (up in one,
    down in another) are incomparable in both directions. Also
    distinct from the theorem-71/72 recurrence-sequence claims in
    the same rotation.

    Results, for own Lt5/Le5/sum5 from scratch:
      - Lt5 and Le5 unfold to the five coordinate comparisons;
      - Lt5 is irreflexive, asymmetric and transitive, and each
        coordinate of an Lt5 pair is strictly ordered;
      - Le5 is reflexive, transitive and antisymmetric: mutual
        Le5 forces equality of the whole quintuple;
      - Lt5 implies Le5, and mixed Lt5/Le5 steps compose to Lt5
        in either order;
      - Lt5 quintuples are unequal and their coordinate sum is
        strictly smaller; Le5 keeps the sum no larger;
      - boundary: one equal coordinate (any of the five) kills
        Lt5, four strict coordinates plus an equal fifth is not
        strict, mixed coordinates are incomparable, while the
        diagonal successor (n,n,n,n,n) < (n+1,n+1,n+1,n+1,n+1)
        is strict.
    Scope lock only: nothing about token correctness, data, model
    stage, representability or advantage. Componentwise order is
    a standard prior technique; no novelty claimed. Core Lean
    only (no Mathlib, no sorry, no extra axiom). Condition 8:
    all definitions here are from scratch. -/

/- Own quintuple type: five Nat coordinates. -/
abbrev lean39Quint : Type :=
  Nat × Nat × Nat × Nat × Nat

/- Own componentwise strict order: every coordinate strict. -/
def lean39Lt5 (a b : lean39Quint) : Prop :=
  a.1 < b.1 ∧ a.2.1 < b.2.1 ∧ a.2.2.1 < b.2.2.1
    ∧ a.2.2.2.1 < b.2.2.2.1 ∧ a.2.2.2.2 < b.2.2.2.2

/- Own componentwise non-strict order. -/
def lean39Le5 (a b : lean39Quint) : Prop :=
  a.1 ≤ b.1 ∧ a.2.1 ≤ b.2.1 ∧ a.2.2.1 ≤ b.2.2.1
    ∧ a.2.2.2.1 ≤ b.2.2.2.1 ∧ a.2.2.2.2 ≤ b.2.2.2.2

/- Own coordinate sum. -/
def lean39Sum5 (a : lean39Quint) : Nat :=
  a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2

/- Lt5 on explicit coordinates is the five strict comparisons. -/
theorem lean39Lt5Iff (a1 a2 a3 a4 a5 b1 b2 b3 b4 b5 : Nat) :
    lean39Lt5 (a1, a2, a3, a4, a5) (b1, b2, b3, b4, b5)
      ↔ a1 < b1 ∧ a2 < b2 ∧ a3 < b3 ∧ a4 < b4 ∧ a5 < b5 :=
  Iff.rfl

/- Le5 on explicit coordinates is the five non-strict ones. -/
theorem lean39Le5Iff (a1 a2 a3 a4 a5 b1 b2 b3 b4 b5 : Nat) :
    lean39Le5 (a1, a2, a3, a4, a5) (b1, b2, b3, b4, b5)
      ↔ a1 ≤ b1 ∧ a2 ≤ b2 ∧ a3 ≤ b3 ∧ a4 ≤ b4 ∧ a5 ≤ b5 :=
  Iff.rfl

/- Every coordinate of an Lt5 pair is strictly ordered. -/
theorem lean39Lt5Coords {a b : lean39Quint}
    (h : lean39Lt5 a b) :
    a.1 < b.1 ∧ a.2.1 < b.2.1 ∧ a.2.2.1 < b.2.2.1
      ∧ a.2.2.2.1 < b.2.2.2.1 ∧ a.2.2.2.2 < b.2.2.2.2 :=
  h

/- Lt5 is irreflexive: no quintuple is strictly below itself. -/
theorem lean39Lt5Irrefl (a : lean39Quint) :
    ¬ lean39Lt5 a a := by
  intro h
  have h1 := h.1
  omega

/- Lt5 is asymmetric: it never holds in both directions. -/
theorem lean39Lt5Asymm {a b : lean39Quint}
    (h : lean39Lt5 a b) : ¬ lean39Lt5 b a := by
  intro h'
  have h1 := h.1
  have h2 := h'.1
  omega

/- Lt5 is transitive through a middle quintuple. -/
theorem lean39Lt5Trans {a b c : lean39Quint}
    (h : lean39Lt5 a b) (h' : lean39Lt5 b c) :
    lean39Lt5 a c :=
  ⟨Nat.lt_trans h.1 h'.1, Nat.lt_trans h.2.1 h'.2.1,
    Nat.lt_trans h.2.2.1 h'.2.2.1,
    Nat.lt_trans h.2.2.2.1 h'.2.2.2.1,
    Nat.lt_trans h.2.2.2.2 h'.2.2.2.2⟩

/- Le5 is reflexive. -/
theorem lean39Le5Refl (a : lean39Quint) : lean39Le5 a a :=
  ⟨Nat.le_refl _, Nat.le_refl _, Nat.le_refl _, Nat.le_refl _,
    Nat.le_refl _⟩

/- Le5 is transitive. -/
theorem lean39Le5Trans {a b c : lean39Quint}
    (h : lean39Le5 a b) (h' : lean39Le5 b c) :
    lean39Le5 a c :=
  ⟨Nat.le_trans h.1 h'.1, Nat.le_trans h.2.1 h'.2.1,
    Nat.le_trans h.2.2.1 h'.2.2.1,
    Nat.le_trans h.2.2.2.1 h'.2.2.2.1,
    Nat.le_trans h.2.2.2.2 h'.2.2.2.2⟩

/- Le5 is antisymmetric on explicit coordinates: mutual Le5
    forces all five coordinates, hence the quintuple, equal. -/
theorem lean39Le5Antisymm
    (a1 a2 a3 a4 a5 b1 b2 b3 b4 b5 : Nat)
    (h : lean39Le5 (a1, a2, a3, a4, a5) (b1, b2, b3, b4, b5))
    (h' : lean39Le5 (b1, b2, b3, b4, b5) (a1, a2, a3, a4, a5)) :
    (a1, a2, a3, a4, a5) = (b1, b2, b3, b4, b5) := by
  have e1 : a1 = b1 := Nat.le_antisymm h.1 h'.1
  have e2 : a2 = b2 := Nat.le_antisymm h.2.1 h'.2.1
  have e3 : a3 = b3 := Nat.le_antisymm h.2.2.1 h'.2.2.1
  have e4 : a4 = b4 := Nat.le_antisymm h.2.2.2.1 h'.2.2.2.1
  have e5 : a5 = b5 := Nat.le_antisymm h.2.2.2.2 h'.2.2.2.2
  rw [e1, e2, e3, e4, e5]

/- Strict order implies non-strict order. -/
theorem lean39Le5OfLt5 {a b : lean39Quint}
    (h : lean39Lt5 a b) : lean39Le5 a b :=
  ⟨Nat.le_of_lt h.1, Nat.le_of_lt h.2.1, Nat.le_of_lt h.2.2.1,
    Nat.le_of_lt h.2.2.2.1, Nat.le_of_lt h.2.2.2.2⟩

/- A strict step followed by a non-strict step stays strict. -/
theorem lean39Lt5Le5Trans {a b c : lean39Quint}
    (h : lean39Lt5 a b) (h' : lean39Le5 b c) :
    lean39Lt5 a c :=
  ⟨Nat.lt_of_lt_of_le h.1 h'.1,
    Nat.lt_of_lt_of_le h.2.1 h'.2.1,
    Nat.lt_of_lt_of_le h.2.2.1 h'.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.1 h'.2.2.2.1,
    Nat.lt_of_lt_of_le h.2.2.2.2 h'.2.2.2.2⟩

/- A non-strict step followed by a strict step stays strict. -/
theorem lean39Le5Lt5Trans {a b c : lean39Quint}
    (h : lean39Le5 a b) (h' : lean39Lt5 b c) :
    lean39Lt5 a c :=
  ⟨Nat.lt_of_le_of_lt h.1 h'.1,
    Nat.lt_of_le_of_lt h.2.1 h'.2.1,
    Nat.lt_of_le_of_lt h.2.2.1 h'.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.1 h'.2.2.2.1,
    Nat.lt_of_le_of_lt h.2.2.2.2 h'.2.2.2.2⟩

/- Strictly ordered quintuples are unequal. -/
theorem lean39NeOfLt5 {a b : lean39Quint}
    (h : lean39Lt5 a b) : a ≠ b := by
  intro heq
  subst heq
  exact lean39Lt5Irrefl _ h

/- The coordinate sum is strictly smaller under Lt5. -/
theorem lean39Sum5LtOfLt5 {a b : lean39Quint}
    (h : lean39Lt5 a b) : lean39Sum5 a < lean39Sum5 b := by
  have h1 := h.1
  have h2 := h.2.1
  have h3 := h.2.2.1
  have h4 := h.2.2.2.1
  have h5 := h.2.2.2.2
  show a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2
    < b.1 + b.2.1 + b.2.2.1 + b.2.2.2.1 + b.2.2.2.2
  omega

/- The coordinate sum is no larger under Le5. -/
theorem lean39Sum5LeOfLe5 {a b : lean39Quint}
    (h : lean39Le5 a b) : lean39Sum5 a ≤ lean39Sum5 b := by
  have h1 := h.1
  have h2 := h.2.1
  have h3 := h.2.2.1
  have h4 := h.2.2.2.1
  have h5 := h.2.2.2.2
  show a.1 + a.2.1 + a.2.2.1 + a.2.2.2.1 + a.2.2.2.2
    ≤ b.1 + b.2.1 + b.2.2.1 + b.2.2.2.1 + b.2.2.2.2
  omega

/- Boundary: equality in any one of the five coordinates
    already kills strict order, whatever the others do. -/
theorem lean39NotLt5OfAnyEq
    (a1 a2 a3 a4 a5 b1 b2 b3 b4 b5 : Nat)
    (heq : a1 = b1 ∨ a2 = b2 ∨ a3 = b3 ∨ a4 = b4 ∨ a5 = b5) :
    ¬ lean39Lt5 (a1, a2, a3, a4, a5) (b1, b2, b3, b4, b5) := by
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
        | inl e =>
          have h4 : a4 < b4 := h.2.2.2.1; omega
        | inr e =>
          have h5 : a5 < b5 := h.2.2.2.2; omega

/- Boundary: four strict coordinates plus an equal fifth is
    still not strict. -/
theorem lean39FourStrictFifthEqNotLt5
    (a1 a2 a3 a4 a5 b1 b2 b3 b4 : Nat)
    (h1 : a1 < b1) (h2 : a2 < b2) (h3 : a3 < b3)
    (h4 : a4 < b4) :
    ¬ lean39Lt5 (a1, a2, a3, a4, a5) (b1, b2, b3, b4, a5) ∧
    lean39Le5 (a1, a2, a3, a4, a5) (b1, b2, b3, b4, a5) := by
  constructor
  · exact lean39NotLt5OfAnyEq a1 a2 a3 a4 a5 b1 b2 b3 b4 a5
      (Or.inr (Or.inr (Or.inr (Or.inr rfl))))
  · exact ⟨Nat.le_of_lt h1, Nat.le_of_lt h2, Nat.le_of_lt h3,
      Nat.le_of_lt h4, Nat.le_refl a5⟩

/- The diagonal successor is strict in all five coordinates. -/
theorem lean39DiagSuccLt5 (n : Nat) :
    lean39Lt5 (n, n, n, n, n) (n + 1, n + 1, n + 1, n + 1, n + 1) :=
  ⟨Nat.lt_succ_self n, Nat.lt_succ_self n,
    Nat.lt_succ_self n, Nat.lt_succ_self n,
    Nat.lt_succ_self n⟩

/- Boundary collapse: mixed coordinates are incomparable in
    both directions, strict and non-strict alike; strictness
    in four coordinates with equality in the fifth certifies
    Le5 only, never Lt5. -/
theorem lean39BoundaryCollapse :
    ¬ lean39Lt5 (1, 0, 0, 0, 0) (0, 1, 0, 0, 0)
    ∧ ¬ lean39Lt5 (0, 1, 0, 0, 0) (1, 0, 0, 0, 0)
    ∧ ¬ lean39Le5 (1, 0, 0, 0, 0) (0, 1, 0, 0, 0)
    ∧ ¬ lean39Le5 (0, 1, 0, 0, 0) (1, 0, 0, 0, 0)
    ∧ lean39Le5 (0, 0, 0, 0, 0) (1, 1, 1, 1, 0)
    ∧ ¬ lean39Lt5 (0, 0, 0, 0, 0) (1, 1, 1, 1, 0)
    ∧ lean39Lt5 (0, 0, 0, 0, 0) (1, 1, 1, 1, 1) := by
  refine ⟨?_, ?_, ?_, ?_, ?_, ?_, ?_⟩
  · intro h; have h1 : (1 : Nat) < 0 := h.1; omega
  · intro h; have h2 : (1 : Nat) < 0 := h.2.1; omega
  · intro h; have h1 : (1 : Nat) ≤ 0 := h.1; omega
  · intro h; have h2 : (1 : Nat) ≤ 0 := h.2.1; omega
  · exact ⟨Nat.zero_le 1, Nat.zero_le 1, Nat.zero_le 1,
      Nat.zero_le 1, Nat.le_refl 0⟩
  · intro h; have h5 : (0 : Nat) < 0 := h.2.2.2.2; omega
  · exact ⟨Nat.zero_lt_one, Nat.zero_lt_one,
      Nat.zero_lt_one, Nat.zero_lt_one,
      Nat.zero_lt_one⟩
