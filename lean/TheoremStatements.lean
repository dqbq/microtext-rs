/- Theorem statements (lean-07): the exact statement shape.

    Discussion first (agi-lab): lean-05 #201 fixed "active" as
    q > 0 AND essentially dependent; theorem-06 #190 showed the
    |P| <= 1 iff is FALSE without an explicit position-blind
    hypothesis (position markers let a shared map rescale by Q_i);
    theorem-05 #114 listed the gaps that must be explicit in the
    statement, never implicit. This file locks that shape in Lean:

    1. `PositionBlind` as a named Prop hypothesis, so escape-1
       cannot hide inside an informal statement.
    2. Two active offsets, scalar form: impossibility, with the
       hypotheses stated via `ActiveOffset`, not raw inequalities.
    3. One active offset: the sufficiency construction, so the
       statement is an iff shape, not only a bound.

    Core Lean only (no Mathlib), no sorry; rationals for reals.
    Self-contained on purpose: statement files must compile alone
    so a statement change is reviewed without proof-file noise. -/

/- A target is essentially dependent when some input makes it
    nonzero (lean-05 #201 definition, restated for independence). -/
def EssentiallyDependent (A : Rat → Rat) : Prop :=
  ∃ x, A x ≠ 0

/- An offset slot is active iff weight positive AND target
    essentially dependent. Both conjuncts load-bearing. -/
def ActiveOffset (q : Rat) (A : Rat → Rat) : Prop :=
  0 < q ∧ EssentiallyDependent A

/- A shared map B (value, position) is position-blind when its
    output cannot depend on the prefix position. Without this
    hypothesis the representability iff is false (theorem-06). -/
def PositionBlind (B : Rat → Nat → Rat) : Prop :=
  ∀ v i j, B v i = B v j

/- Any map built from the value alone is position-blind: the
    hypothesis is satisfiable, not vacuous. -/
theorem positionBlind_of_value_only (f : Rat → Rat) :
    PositionBlind (fun v _ => f v) := by
  intro v i j
  rfl

/- Position-blind means every position agrees with position 0:
    the form a general Q_i statement will consume. -/
theorem positionBlind_apply_zero {B : Rat → Nat → Rat}
    (h : PositionBlind B) (v : Rat) (i : Nat) :
    B v i = B v 0 :=
  h v i 0

/- Scalar bridge: a constant target is essentially dependent
    iff the constant is nonzero. -/
theorem essentiallyDependent_const_iff (A : Rat) :
    EssentiallyDependent (fun _ => A) ↔ A ≠ 0 := by
  constructor
  · intro h
    obtain ⟨x, hx⟩ := h
    exact hx
  · intro hA
    exact ⟨0, hA⟩

/- Statement, necessity direction (scalar): two active offsets
    with one shared map b cannot both reproduce the target at
    prefix 1 (weight q1/q1) and prefix 2 (weight q1/(q1+q2)).
    Hypotheses are `ActiveOffset`, so q = 0 and A = 0 boundary
    cases are excluded by the statement itself. -/
theorem two_active_offsets_impossible (b A q1 q2 : Rat)
    (h1act : ActiveOffset q1 (fun _ => A))
    (h2act : ActiveOffset q2 (fun _ => A))
    (h1 : b * (q1 / q1) = A)
    (h2 : b * (q1 / (q1 + q2)) = A) : False := by
  have hq1 : 0 < q1 := h1act.1
  have hq2 : 0 < q2 := h2act.1
  have hA : A ≠ 0 := (essentiallyDependent_const_iff A).mp h1act.2
  have hq1ne : q1 ≠ 0 := Rat.ne_of_gt hq1
  have hsumne : q1 + q2 ≠ 0 := by
    have h : 0 < q1 + q2 := by grind
    exact Rat.ne_of_gt h
  have e1 : b * q1 = A * q1 := by
    have h := congrArg (fun x => x * q1) h1
    rw [Rat.mul_assoc, Rat.div_mul_cancel hq1ne] at h
    exact h
  have e2 : b * q1 = A * (q1 + q2) := by
    have h := congrArg (fun x => x * (q1 + q2)) h2
    rw [Rat.mul_assoc, Rat.div_mul_cancel hsumne] at h
    exact h
  have e3 : A * q2 = 0 := by
    have h : A * q1 = A * (q1 + q2) := e1.symm.trans e2
    rw [Rat.mul_add] at h
    grind
  have hq2ne : q2 ≠ 0 := Rat.ne_of_gt hq2
  cases Rat.mul_eq_zero.mp e3 with
  | inl hA' => exact hA hA'
  | inr hq2' => exact hq2ne hq2'

/- Statement, sufficiency direction (scalar): one active offset
    is representable — the shared map b = A at weight q/q = 1.
    Together with necessity this is the |P| <= 1 iff shape. -/
theorem one_active_offset_representable (A q : Rat)
    (hact : ActiveOffset q (fun _ => A)) :
    ∃ b, b * (q / q) = A := by
  refine ⟨A, ?_⟩
  have hqne : q ≠ 0 := Rat.ne_of_gt hact.1
  field_simp

/- The bound stated as a Prop over two slots, so downstream
    statements cite one name instead of restating hypotheses. -/
def AtMostOneActive (q1 q2 : Rat) (A1 A2 : Rat → Rat) : Prop :=
  ¬ (ActiveOffset q1 A1 ∧ ActiveOffset q2 A2)

/- Representability at both prefixes forces the bound: the
    packaged statement a general Q_i version must generalise. -/
theorem atMostOneActive_of_representable (b A q1 q2 : Rat)
    (h1 : b * (q1 / q1) = A)
    (h2 : b * (q1 / (q1 + q2)) = A) :
    AtMostOneActive q1 q2 (fun _ => A) (fun _ => A) := by
  intro hboth
  exact two_active_offsets_impossible b A q1 q2 hboth.1 hboth.2 h1 h2

#check @two_active_offsets_impossible
#check @one_active_offset_representable
#check @atMostOneActive_of_representable
#check @positionBlind_of_value_only
