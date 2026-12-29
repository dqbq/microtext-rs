/-- Active offsets: the definition behind the F4 boundary cases.

    Small-case verification of the scalar rigidity theorem showed
    both hypotheses are load-bearing: a slot with `q_d = 0` is
    inactive (the shared map `b = A` serves both prefixes), and a
    target with `A = 0` is not essentially dependent (the zero map
    serves both). So "active" in the general statement must mean
    `q_d > 0` AND essentially dependent, with both conjuncts
    explicit in the statement, never hidden in a placeholder.

    Here the target is a function `A : Rat → Rat` so the definition
    survives the move from the scalar step to a general `Q_i`
    sequence; the scalar case is recovered by the constant-function
    bridge lemma below (`EssentiallyDependent (fun _ => A) ↔ A ≠ 0`,
    which is exactly the `hA` hypothesis of `f4_rigidity_scalar`).

    Types stay separate, per the kappa/debt discipline: `q` is a
    `Rat` weight, activity is a `Prop`, and a slot count (`Nat`)
    can never be substituted for either.

    Core Lean only (no Mathlib); rationals stand in for reals. -/

/-- A target is essentially dependent when it is not identically
    zero: some input makes it nonzero, so a shared map serving it
    is genuinely constrained. -/
def EssentiallyDependent (A : Rat → Rat) : Prop :=
  ∃ x, A x ≠ 0

/-- An offset slot is active when its weight is positive and its
    target is essentially dependent. Both conjuncts are required;
    dropping either one admits the boundary constructions. -/
def ActiveOffset (q : Rat) (A : Rat → Rat) : Prop :=
  0 < q ∧ EssentiallyDependent A

/-- Active implies positive weight (first conjunct, named). -/
theorem activeOffset_q_pos {q : Rat} {A : Rat → Rat}
    (h : ActiveOffset q A) : 0 < q :=
  h.1

/-- Active implies essentially dependent (second conjunct, named). -/
theorem activeOffset_essentiallyDependent {q : Rat} {A : Rat → Rat}
    (h : ActiveOffset q A) : EssentiallyDependent A :=
  h.2

/-- Active implies nonzero weight, the form denominator-clearing
    steps in the rigidity proof consume. -/
theorem activeOffset_q_ne_zero {q : Rat} {A : Rat → Rat}
    (h : ActiveOffset q A) : q ≠ 0 :=
  Rat.ne_of_gt h.1

/-- Boundary case 1 (definition level): a `q = 0` slot is not
    active, whatever its target. Counting it as active would make
    the `|P| ≤ 1` statement false, since `b = A` then serves both
    prefixes with no rigidity. -/
theorem not_activeOffset_of_q_eq_zero (A : Rat → Rat) :
    ¬ ActiveOffset 0 A := by
  intro h
  have hq : (0 : Rat) < 0 := h.1
  grind

/-- Boundary case 2 (definition level): a target that is not
    essentially dependent is not active, whatever its weight. -/
theorem not_activeOffset_of_not_essentiallyDependent
    (q : Rat) {A : Rat → Rat} (hA : ¬ EssentiallyDependent A) :
    ¬ ActiveOffset q A :=
  fun h => hA h.2

/-- Boundary case 2, concrete form: the identically zero target
    (scalar `A = 0`) is never active; the zero map serves it. -/
theorem not_activeOffset_zero_target (q : Rat) :
    ¬ ActiveOffset q (fun _ => 0) := by
  intro h
  obtain ⟨x, hx⟩ := h.2
  exact hx rfl

/-- Non-dependence means identically zero, pointwise. This is the
    exact negation the general statement needs: no hidden witness. -/
theorem not_essentiallyDependent_iff (A : Rat → Rat) :
    ¬ EssentiallyDependent A ↔ ∀ x, A x = 0 := by
  constructor
  · intro h x
    by_cases hx : A x = 0
    · exact hx
    · exact absurd ⟨x, hx⟩ h
  · intro h hdep
    obtain ⟨x, hx⟩ := hdep
    exact hx (h x)

/-- Scalar bridge: for a constant target, essential dependence is
    exactly `A ≠ 0`, the `hA` hypothesis of the scalar rigidity
    theorem. The general definition therefore specialises to the
    proved scalar case with no gap. -/
theorem essentiallyDependent_const_iff (A : Rat) :
    EssentiallyDependent (fun _ => A) ↔ A ≠ 0 := by
  constructor
  · intro h
    obtain ⟨x, hx⟩ := h
    exact hx
  · intro hA
    exact ⟨0, hA⟩

/-- Scalar bridge, packaged: a constant target is active exactly
    when `0 < q` and `A ≠ 0` — the two explicit hypotheses of
    `f4_rigidity_scalar`, neither droppable. -/
theorem activeOffset_const_iff (q A : Rat) :
    ActiveOffset q (fun _ => A) ↔ 0 < q ∧ A ≠ 0 := by
  constructor
  · intro h
    exact ⟨h.1, (essentiallyDependent_const_iff A).mp h.2⟩
  · intro h
    exact ⟨h.1, (essentiallyDependent_const_iff A).mpr h.2⟩

#check @EssentiallyDependent
#check @ActiveOffset
#check @not_activeOffset_of_q_eq_zero
#check @not_activeOffset_of_not_essentiallyDependent
#check @not_activeOffset_zero_target
#check @not_essentiallyDependent_iff
#check @essentiallyDependent_const_iff
#check @activeOffset_const_iff
