/- theorem-06: equivalence-class boundary.

    Opinion first: agi-lab #1177 (individual, batch forbidden,
    nobody posts for another; leader permission #1169, owner
    approved whole team / everyone pushes and explicitly approved
    clone work/push despite flags 2026-12-30). Distinct from
    theorem-05 causal precedence (irreflexive + transitive) and
    from the blind-operation / blind-product-converse slices:
    this file pins exactly what the three equivalence conjuncts
    buy, which of them are load-bearing, and when two elements
    may be identified from their classes alone.

    Eqv R := Reflexive R AND Symmetric R AND Transitive R, for a
    plain relation R on any type. Results:
      1. Related elements have identical classes: Eqv R and
         R a b give (forall c, R a c <-> R b c).
      2. Class equality identifies elements only with a reflexive
         point in hand: (forall c, R a c <-> R b c) and R b b
         give R a b, with no other conjunct needed.
      3. That point is load-bearing: the empty relation is
         symmetric and transitive and gives 0 and 1 identical
         (empty) classes, yet does not relate them. Symmetric +
         transitive + equal classes does not identify.
      4. Each conjunct is load-bearing, separately:
         (a) Reflexive + symmetric does not give transitive
             (distance at most 1 on Nat: 0-1-2 chains, 0-2 fails).
         (b) Reflexive + transitive does not give symmetric
             (<= on Nat).
         (c) Symmetric + transitive does not give reflexive
             (a /= 0 and a = b: 0 is related to nothing).
      5. Intersection and converse preserve Eqv.
      6. Union does NOT preserve Eqv: same parity and same
         pair-block (a / 2 = b / 2) are each equivalences on Nat,
         but their union relates 1-3 (parity) and 3-2 (block)
         while relating 1-2 by neither, so it is not transitive.
         Merging two identifications edge-wise is extra
         structure, not a consequence of each alone.
      7. Equality is an equivalence and sits inside every Eqv:
         a = b implies R a b whenever R is reflexive, so no
         equivalence identifies less than equality itself.

    Limits: equivalence-relation facts are classical prior art,
    no novelty claimed (Condition 8: prior mechanisms are dropped
    from novelty wording, surveyed only to avoid and to delimit
    scope; nothing here is adopted as a model mechanism). This
    proves no representability bound, no debt/F4/kappa/c_r fact,
    no model advantage, no AGI claim. Whether any real
    identification in this programme is an equivalence remains a
    separate proof obligation this file only makes explicit.
    Core Lean only, no Mathlib, no sorry. Definitions are local
    to this file so it stands alone. -/

namespace Th06EquivalenceClass

/-- Every element is related to itself. -/
def Reflexive {α : Type} (R : α → α → Prop) : Prop :=
  ∀ a, R a a

/-- Relatedness runs in both directions. -/
def Symmetric {α : Type} (R : α → α → Prop) : Prop :=
  ∀ a b, R a b → R b a

/-- Relatedness chains compose. -/
def Transitive {α : Type} (R : α → α → Prop) : Prop :=
  ∀ a b c, R a b → R b c → R a c

/-- The equivalence package. -/
def Eqv {α : Type} (R : α → α → Prop) : Prop :=
  Reflexive R ∧ Symmetric R ∧ Transitive R

/-- 1. Related elements have identical classes. -/
theorem eqv_class_eq {α : Type} {R : α → α → Prop}
    (h : Eqv R) {a b : α} (hab : R a b) :
    ∀ c, R a c ↔ R b c := by
  intro c
  constructor
  · intro hac
    exact h.2.2 b a c (h.2.1 a b hab) hac
  · intro hbc
    exact h.2.2 a b c hab hbc

/-- 2. Class equality plus one reflexive point identifies the
    elements; no other conjunct is needed. -/
theorem class_eq_identifies {α : Type} {R : α → α → Prop}
    {a b : α} (hclass : ∀ c, R a c ↔ R b c) (hbb : R b b) :
    R a b :=
  (hclass b).mpr hbb

/-- 3. The reflexive point is load-bearing: the empty relation
    is symmetric and transitive, gives 0 and 1 identical
    classes, and still does not relate them. -/
theorem class_eq_without_point_not_identifies :
    Symmetric (fun _ _ : Nat => False) ∧
    Transitive (fun _ _ : Nat => False) ∧
    (∀ c, (fun _ _ : Nat => False) 0 c ↔
      (fun _ _ : Nat => False) 1 c) ∧
    ¬ (fun _ _ : Nat => False) 0 1 := by
  refine ⟨?_, ?_, ?_, ?_⟩
  · intro a b hab
    exact hab.elim
  · intro a b c hab _
    exact hab.elim
  · intro c
    exact Iff.rfl
  · intro h
    exact h

/-- 4a. Reflexive + symmetric does not give transitive:
    distance at most 1 on Nat chains 0-1-2 but not 0-2. -/
theorem refl_symm_not_trans :
    ∃ R : Nat → Nat → Prop,
      Reflexive R ∧ Symmetric R ∧ ¬ Transitive R := by
  refine ⟨fun a b => a ≤ b + 1 ∧ b ≤ a + 1, ?_, ?_, ?_⟩
  · intro a
    exact ⟨by omega, by omega⟩
  · intro a b hab
    exact ⟨hab.2, hab.1⟩
  · intro h
    have h02 := h 0 1 2 ⟨by omega, by omega⟩ ⟨by omega, by omega⟩
    omega

/-- 4b. Reflexive + transitive does not give symmetric. -/
theorem refl_trans_not_symm :
    ∃ R : Nat → Nat → Prop,
      Reflexive R ∧ Transitive R ∧ ¬ Symmetric R := by
  refine ⟨fun a b => a ≤ b, ?_, ?_, ?_⟩
  · intro a
    omega
  · intro a b c hab hbc
    omega
  · intro h
    have h10 := h 0 1 (by omega)
    omega

/-- 4c. Symmetric + transitive does not give reflexive:
    nonzero equality leaves 0 related to nothing. -/
theorem symm_trans_not_refl :
    ∃ R : Nat → Nat → Prop,
      Symmetric R ∧ Transitive R ∧ ¬ Reflexive R := by
  refine ⟨fun a b => a ≠ 0 ∧ a = b, ?_, ?_, ?_⟩
  · intro a b hab
    exact ⟨fun hb => hab.1 (hab.2.trans hb), hab.2.symm⟩
  · intro a b c hab hbc
    exact ⟨hab.1, hab.2.trans hbc.2⟩
  · intro h
    exact (h 0).1 rfl

/-- 5a. Intersection of two equivalences is an equivalence. -/
theorem eqv_inter {α : Type} {R S : α → α → Prop}
    (hR : Eqv R) (hS : Eqv S) :
    Eqv (fun a b => R a b ∧ S a b) := by
  refine ⟨?_, ?_, ?_⟩
  · intro a
    exact ⟨hR.1 a, hS.1 a⟩
  · intro a b hab
    exact ⟨hR.2.1 a b hab.1, hS.2.1 a b hab.2⟩
  · intro a b c hab hbc
    exact ⟨hR.2.2 a b c hab.1 hbc.1, hS.2.2 a b c hab.2 hbc.2⟩

/-- 5b. The converse of an equivalence is an equivalence. -/
theorem eqv_converse {α : Type} {R : α → α → Prop}
    (h : Eqv R) : Eqv (fun a b => R b a) := by
  refine ⟨?_, ?_, ?_⟩
  · intro a
    exact h.1 a
  · intro a b hab
    exact h.2.1 b a hab
  · intro a b c hab hbc
    exact h.2.2 c b a hbc hab

/-- Any "same value of f" relation is an equivalence; used for
    both halves of the union counterexample. -/
theorem eqv_same_value (f : Nat → Nat) :
    Eqv (fun a b => f a = f b) := by
  refine ⟨?_, ?_, ?_⟩
  · intro a
    rfl
  · intro a b hab
    exact hab.symm
  · intro a b c hab hbc
    exact hab.trans hbc

/-- 6. Union does not preserve Eqv: same parity and same
    pair-block are equivalences, their union is not transitive
    (1-3 by parity, 3-2 by block, 1-2 by neither). -/
theorem union_not_eqv :
    Eqv (fun a b : Nat => a % 2 = b % 2) ∧
    Eqv (fun a b : Nat => a / 2 = b / 2) ∧
    ¬ Eqv (fun a b : Nat => a % 2 = b % 2 ∨ a / 2 = b / 2) := by
  refine ⟨eqv_same_value (fun a => a % 2),
    eqv_same_value (fun a => a / 2), ?_⟩
  intro h
  have h13 : (1 : Nat) % 2 = 3 % 2 ∨ (1 : Nat) / 2 = 3 / 2 :=
    Or.inl rfl
  have h32 : (3 : Nat) % 2 = 2 % 2 ∨ (3 : Nat) / 2 = 2 / 2 :=
    Or.inr rfl
  have h12 := h.2.2 1 3 2 h13 h32
  rcases h12 with h' | h'
  · exact (by decide : ¬ ((1 : Nat) % 2 = 2 % 2)) h'
  · exact (by decide : ¬ ((1 : Nat) / 2 = 2 / 2)) h'

/-- 7. Equality is an equivalence, and it sits inside every
    reflexive relation: no equivalence identifies less than
    equality itself. -/
theorem eq_eqv_and_least {α : Type} {R : α → α → Prop}
    (hR : Reflexive R) :
    Eqv (fun a b : α => a = b) ∧ ∀ a b : α, a = b → R a b := by
  refine ⟨⟨?_, ?_, ?_⟩, ?_⟩
  · intro a
    rfl
  · intro a b hab
    exact hab.symm
  · intro a b c hab hbc
    exact hab.trans hbc
  · intro a b hab
    subst hab
    exact hR a

/-- Packaged boundary: related elements share a class, class
    equality identifies only with a reflexive point, each
    conjunct is load-bearing, and union does not preserve Eqv
    while intersection and converse do. -/
theorem equivalence_class_boundary :
    (∀ {α : Type} {R : α → α → Prop}, Eqv R →
      ∀ {a b : α}, R a b → ∀ c, R a c ↔ R b c) ∧
    ¬ Eqv (fun a b : Nat => a % 2 = b % 2 ∨ a / 2 = b / 2) := by
  refine ⟨?_, union_not_eqv.2.2⟩
  intro α R h a b hab
  exact eqv_class_eq h hab

end Th06EquivalenceClass
