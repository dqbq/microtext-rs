/- Active-offset definition boundary (lean-06).

    lean/ActiveOffset.lean already locks the projections
    (active -> q > 0, active -> essentially dependent,
    active -> q != 0), the q = 0 boundary, and the
    not-essentially-dependent boundary. What it does not
    state is the negative side: a strictly negative weight
    is inactive even when the target is essentially
    dependent, so essential dependence alone never makes a
    slot active. This file locks that side, plus the two
    one-hypothesis forms a caller actually consumes:

    - q < 0  -> not active, whatever the target;
    - q <= 0 -> not active (the unified nonpositive form);
    - given essential dependence, active iff 0 < q
      (positivity is then the whole question);
    - given 0 < q, active iff essentially dependent
      (dependence is then the whole question);
    - concrete witness: q = -1 with the constant-1 target
      is essentially dependent yet not active.

    Distinct from lean-04 (three-offset kernel
    parametrisation) and lean-05 (three-offset kernel sign
    scope): this is definition boundary only, no kernel or
    sign claim. Scope lock only; no novelty claimed --
    elementary ordered-field arithmetic. Core Lean only
    (no Mathlib, no sorry); rationals for reals.
    Condition 8: written from scratch. -/

/- Essentially dependent: not identically zero. Restated
    locally so this file stands alone, as the other
    lean/LeanNN files do. -/
def Lean06EssentiallyDependent (A : Rat -> Rat) : Prop :=
  ∃ x, A x ≠ 0

/- Active: positive weight AND essentially dependent.
    Both conjuncts explicit, neither droppable. -/
def Lean06ActiveOffset (q : Rat) (A : Rat -> Rat) : Prop :=
  0 < q ∧ Lean06EssentiallyDependent A

/- Constructor form: the two hypotheses together are
    sufficient, stated as a named lemma so callers do not
    unfold the definition. -/
theorem lean06_active_of_pos_of_dep {q : Rat} {A : Rat -> Rat}
    (hq : 0 < q) (hA : Lean06EssentiallyDependent A) :
    Lean06ActiveOffset q A :=
  ⟨hq, hA⟩

/- Negative boundary: q < 0 is never active, whatever the
    target. Essential dependence cannot rescue a negative
    weight. -/
theorem lean06_not_active_of_q_neg {q : Rat} (A : Rat -> Rat)
    (hq : q < 0) : ¬ Lean06ActiveOffset q A := by
  intro h
  have hpos : (0 : Rat) < q := h.1
  grind

/- Unified nonpositive boundary: q <= 0 is never active.
    Subsumes the q = 0 case of ActiveOffset.lean and the
    negative case above in one statement. -/
theorem lean06_not_active_of_q_nonpos {q : Rat} (A : Rat -> Rat)
    (hq : q ≤ 0) : ¬ Lean06ActiveOffset q A := by
  intro h
  have hpos : (0 : Rat) < q := h.1
  grind

/- Contrapositive form: an active slot's weight is not
    nonpositive -- the exact negation the boundary needs. -/
theorem lean06_active_not_nonpos {q : Rat} {A : Rat -> Rat}
    (h : Lean06ActiveOffset q A) : ¬ q ≤ 0 := by
  have hpos : (0 : Rat) < q := h.1
  grind

/- One-hypothesis form, dependence given: activity is
    then exactly positivity of the weight. -/
theorem lean06_active_iff_pos_of_dep {q : Rat} {A : Rat -> Rat}
    (hA : Lean06EssentiallyDependent A) :
    Lean06ActiveOffset q A ↔ 0 < q := by
  constructor
  · intro h
    exact h.1
  · intro hq
    exact ⟨hq, hA⟩

/- One-hypothesis form, positivity given: activity is
    then exactly essential dependence of the target. -/
theorem lean06_active_iff_dep_of_pos {q : Rat} {A : Rat -> Rat}
    (hq : 0 < q) :
    Lean06ActiveOffset q A ↔ Lean06EssentiallyDependent A := by
  constructor
  · intro h
    exact h.2
  · intro hA
    exact ⟨hq, hA⟩

/- Concrete witness that dependence alone is not enough:
    the constant-1 target is essentially dependent, yet at
    q = -1 the slot is not active. -/
theorem lean06_dep_alone_not_active :
    Lean06EssentiallyDependent (fun _ => (1 : Rat))
      ∧ ¬ Lean06ActiveOffset (-1) (fun _ => (1 : Rat)) := by
  refine ⟨⟨0, by grind⟩, ?_⟩
  exact lean06_not_active_of_q_neg _ (by grind)

#check @lean06_active_of_pos_of_dep
#check @lean06_not_active_of_q_neg
#check @lean06_not_active_of_q_nonpos
#check @lean06_active_not_nonpos
#check @lean06_active_iff_pos_of_dep
#check @lean06_active_iff_dep_of_pos
#check @lean06_dep_alone_not_active
