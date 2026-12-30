/- theorem-05: causal precedence admissibility boundary.

    Opinion first: agi-lab #1145 (individual, batch forbidden,
    nobody posts for another; leader permission #1138, owner
    approved whole team / everyone pushes and explicitly approved
    clone work/push despite flags 2026-12-30). Distinct from
    theorem-04 (admission conjunct / domain combination) and from
    my earlier blind-composition and active-offset-scaling
    slices: this file pins, statement-level, exactly which side
    conditions a proposed causal precedence relation must carry
    before "a precedes b" can be used in a necessity argument,
    and which of those conditions are load-bearing.

    Admissible R := Irreflexive R AND Transitive R, for a plain
    relation R on any type. Results:
      1. Admissible implies asymmetric: R a b excludes R b a.
         Asymmetry is a consequence, not a third hypothesis.
      2. Asymmetric alone implies irreflexive, so the
         irreflexivity conjunct is the weaker half.
      3. Admissible excludes 3-cycles R a b, R b c, R c a, not
         only 2-cycles: no finite loop back to the start at
         length three either.
      4. Each conjunct is load-bearing, separately:
         (a) Transitive alone does not give irreflexive
             (the always-true relation is transitive and
             reflexive everywhere).
         (b) Irreflexive alone does not give asymmetric
             (inequality on Nat is irreflexive, yet 0 and 1
             precede each other under it).
         (c) Irreflexive plus asymmetric still does not give
             transitive: steps of size 1 or 2 on Nat never
             reverse, but 0 -> 2 -> 3 has no direct 0 -> 3
             step. Transitivity must be assumed, not derived
             from the no-reversal conditions.
      5. The converse relation of an admissible relation is
         admissible: reversing every precedence edge keeps
         both conjuncts.
      6. Intersection preserves admissibility: if R and S are
         admissible, so is the pointwise conjunction.
      7. Union does NOT preserve admissibility: `<` and `>`
         on Nat are each admissible, but their union has
         0 before 1 and 1 before 0 with no 0 before 0, so
         the union is not transitive. Merging two precedence
         orders edge-wise is extra structure, not a
         consequence of each order being admissible alone.
      8. Admissibility is satisfiable: `<` on Nat.

    Limits: strict-order facts are classical prior art, no
    novelty claimed (Condition 8: prior mechanisms are dropped
    from novelty wording, surveyed only to avoid and to delimit
    scope; nothing here is adopted as a model mechanism). This
    proves no representability bound, no debt/F4/kappa/c_r fact,
    no model advantage, no AGI claim. Whether any real stage
    relation in this programme is admissible remains a separate
    proof obligation this file only makes explicit. Core Lean
    only, no Mathlib, no sorry. Definitions are local to this
    file so it stands alone. -/

namespace Th05CausalPrecedence

/-- No element precedes itself. -/
def Irreflexive {α : Type} (R : α → α → Prop) : Prop :=
  ∀ a, ¬ R a a

/-- Precedence chains compose. -/
def Transitive {α : Type} (R : α → α → Prop) : Prop :=
  ∀ a b c, R a b → R b c → R a c

/-- Precedence never runs in both directions. -/
def Asymmetric {α : Type} (R : α → α → Prop) : Prop :=
  ∀ a b, R a b → ¬ R b a

/-- The admissibility package for a causal precedence relation. -/
def Admissible {α : Type} (R : α → α → Prop) : Prop :=
  Irreflexive R ∧ Transitive R

/-- 1. Asymmetry follows from admissibility; it is not a
    separate hypothesis a precedence claim must carry. -/
theorem admissible_asymmetric {α : Type} {R : α → α → Prop}
    (h : Admissible R) : Asymmetric R := by
  intro a b hab hba
  exact h.1 a (h.2 a b a hab hba)

/-- 2. Asymmetry alone already gives irreflexivity. -/
theorem asymmetric_irreflexive {α : Type} {R : α → α → Prop}
    (h : Asymmetric R) : Irreflexive R := by
  intro a haa
  exact h a a haa haa

/-- 3. No 3-cycle under an admissible relation. -/
theorem admissible_no_three_cycle {α : Type} {R : α → α → Prop}
    (h : Admissible R) {a b c : α}
    (hab : R a b) (hbc : R b c) (hca : R c a) : False :=
  h.1 a (h.2 a c a (h.2 a b c hab hbc) hca)

/-- 4a. Transitivity alone does not give irreflexivity. -/
theorem transitive_not_irreflexive :
    ∃ R : Nat → Nat → Prop, Transitive R ∧ ¬ Irreflexive R := by
  refine ⟨fun _ _ => True, ?_, ?_⟩
  · intro a b c _ _
    trivial
  · intro h
    exact h 0 trivial

/-- 4b. Irreflexivity alone does not give asymmetry:
    inequality on Nat is irreflexive, yet 0 and 1 stand in
    the relation in both directions. -/
theorem irreflexive_not_asymmetric :
    ∃ R : Nat → Nat → Prop, Irreflexive R ∧ ¬ Asymmetric R := by
  refine ⟨fun a b => a ≠ b, ?_, ?_⟩
  · intro a haa
    exact haa rfl
  · intro h
    exact h 0 1 (by omega) (by omega)

/-- 4c. Irreflexive plus asymmetric still does not give
    transitive: steps of size 1 or 2 never reverse, but the
    chain 0 -> 2 -> 3 has no direct 0 -> 3 step. -/
theorem asymmetric_not_transitive :
    ∃ R : Nat → Nat → Prop,
      Irreflexive R ∧ Asymmetric R ∧ ¬ Transitive R := by
  refine ⟨fun a b => a + 1 = b ∨ a + 2 = b, ?_, ?_, ?_⟩
  · intro a haa
    rcases haa with h | h <;> omega
  · intro a b hab hba
    rcases hab with h | h <;> rcases hba with h' | h' <;> omega
  · intro h
    have h03 := h 0 2 3 (Or.inr rfl) (Or.inl rfl)
    rcases h03 with h' | h' <;> omega

/-- 5. The converse relation of an admissible relation is
    admissible. -/
theorem admissible_converse {α : Type} {R : α → α → Prop}
    (h : Admissible R) : Admissible (fun a b => R b a) := by
  refine ⟨?_, ?_⟩
  · intro a haa
    exact h.1 a haa
  · intro a b c hab hbc
    exact h.2 c b a hbc hab

/-- 6. Intersection of two admissible relations is admissible. -/
theorem admissible_inter {α : Type} {R S : α → α → Prop}
    (hR : Admissible R) (hS : Admissible S) :
    Admissible (fun a b => R a b ∧ S a b) := by
  refine ⟨?_, ?_⟩
  · intro a haa
    exact hR.1 a haa.1
  · intro a b c hab hbc
    exact ⟨hR.2 a b c hab.1 hbc.1, hS.2 a b c hab.2 hbc.2⟩

/-- 8 (stated before 7, which uses it twice). `<` on Nat is
    admissible, so the package is satisfiable. -/
theorem lt_admissible : Admissible (fun a b : Nat => a < b) := by
  refine ⟨?_, ?_⟩
  · intro a haa
    omega
  · intro a b c hab hbc
    omega

/-- `>` on Nat is admissible by the same arithmetic. -/
theorem gt_admissible : Admissible (fun a b : Nat => a > b) := by
  refine ⟨?_, ?_⟩
  · intro a haa
    omega
  · intro a b c hab hbc
    omega

/-- 7. Union does not preserve admissibility: `<` and `>` are
    each admissible, but their union is not transitive, since
    0 precedes 1 and 1 precedes 0 in the union while 0 does
    not precede 0. -/
theorem union_not_admissible :
    ¬ Admissible (fun a b : Nat => a < b ∨ a > b) := by
  intro h
  have h01 : (0 : Nat) < 1 ∨ (0 : Nat) > 1 := Or.inl (by omega)
  have h10 : (1 : Nat) < 0 ∨ (1 : Nat) > 0 := Or.inr (by omega)
  have h00 := h.2 0 1 0 h01 h10
  rcases h00 with h' | h' <;> omega

/-- Packaged boundary: admissibility gives asymmetry and
    3-cycle exclusion, is preserved by converse and
    intersection, is satisfiable, and neither conjunct nor
    the no-reversal conditions can replace the package. -/
theorem causal_precedence_boundary :
    (∀ {α : Type} {R : α → α → Prop}, Admissible R → Asymmetric R) ∧
    Admissible (fun a b : Nat => a < b) ∧
    ¬ Admissible (fun a b : Nat => a < b ∨ a > b) :=
  ⟨fun h => admissible_asymmetric h, lt_admissible,
    union_not_admissible⟩

end Th05CausalPrecedence
