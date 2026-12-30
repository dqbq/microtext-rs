/- theorem-08: equality-proposition boundary for position-blind
    maps over Nat.

    Opinion first: agi-lab #1213 (individual, batch forbidden,
    nobody posts for another; leader permission #1204, owner
    last #328 no new order, owner approved whole team /
    everyone pushes and explicitly approved clone work/push
    despite flags 2026-12-30). Not duplicating the recent
    equivalence-class (theorem-06), monus (theorem-07), count
    (lean-04), blind-row (theorem-04) or causal-precedence
    (theorem-05) slices: those map relations, saturated
    arithmetic, occurrence counts, row determination and
    precedence. The unmapped gap here is the equality TEST
    itself as a Prop-valued channel: a test can be blind while
    both sides leak, and whether blindness of the test recovers
    blindness of the tested map depends on the truth value,
    not on the test's blindness alone.

    Results, blind = constant across positions:
      1. Blind f and blind g make the equality proposition
         (f i = g i) blind as a Prop; likewise (f i = c).
      2. Position equality leaks: (i = 0) is not blind, and
         the identity map itself is not blind.
      3. Masking: for ANY f, (f i = f i) is blind -- in
         particular the diagonal (i = i) is blind while the
         identity leaks. An equality test between a channel
         and itself erases the channel entirely.
      4. All-or-nothing: if (f i = c) is blind, it is either
         true at every position or false at every position.
         The truth value cannot depend on position.
      5. Recovery in the true case: blind (f i = c) plus one
         true witness forces f i = c everywhere, so f is
         blind (constant). One witness suffices; no separate
         check at other positions is needed.
      6. No recovery in the false case: the step map
         (1 at i = 0, 2 elsewhere) has blind (step i = 0),
         false everywhere, yet step is not blind. Blindness
         of an equality test alone certifies nothing about
         the tested map; the load-bearing extra datum is a
         true witness, exactly as (5) uses.

    Limits: elementary facts about equality and functions,
    classical prior art, no novelty claimed (Condition 8:
    prior = drop from novelty wording, surveyed only to avoid
    and to delimit scope). This proves no representability
    bound, no debt/F4 fact, no model advantage, no AGI claim.
    Whether any real stage output is blind, or passes an
    equality test at a witness position, remains a separate
    proof obligation. Core Lean only, no Mathlib, no sorry.
    Definitions restated locally so the file stands alone;
    drift risk vs other blind definitions is noted. -/

namespace Th08EqProp

/-- Position-blind plain map: output does not read the index. -/
def Blind (f : Nat -> Nat) : Prop :=
  ∀ i j, f i = f j

/-- Position-blind Prop-valued map (an equality test channel). -/
def BlindProp (p : Nat -> Prop) : Prop :=
  ∀ i j, p i = p j

/-- Non-blind step witness for (6): 1 at position 0, 2 elsewhere.
    Never 0, so its equality-to-0 test is false everywhere. -/
def step : Nat -> Nat :=
  fun i => if i = 0 then 1 else 2

/- (1a) Equality proposition of two blind maps is blind. -/
theorem eq_prop_blind_of_blind
    {f g : Nat -> Nat} (hf : Blind f) (hg : Blind g) :
    BlindProp (fun i => f i = g i) := by
  intro i j
  show (f i = g i) = (f j = g j)
  rw [hf i j, hg i j]

/- (1b) Equality-to-constant proposition of a blind map is blind. -/
theorem eq_const_prop_blind_of_blind
    {f : Nat -> Nat} (hf : Blind f) (c : Nat) :
    BlindProp (fun i => f i = c) := by
  intro i j
  show (f i = c) = (f j = c)
  rw [hf i j]

/- (2a) The identity map leaks position. -/
theorem identity_not_blind : ¬ Blind (fun i => i) := by
  intro h
  have h01 : (0 : Nat) = 1 := h 0 1
  omega

/- (2b) Position equality leaks: (i = 0) is true at 0, false at 1,
    so the test proposition itself reads position. -/
theorem position_eq_not_blind :
    ¬ BlindProp (fun i => i = 0) := by
  intro h
  have h01 : ((0 : Nat) = 0) = ((1 : Nat) = 0) := h 0 1
  have h0 : (0 : Nat) = 0 := rfl
  rw [h01] at h0
  omega

/- (3a) Masking, general form: (f i = f i) is blind for any f,
    however badly f leaks. -/
theorem self_eq_prop_blind (f : Nat -> Nat) :
    BlindProp (fun i => f i = f i) := by
  intro i j
  show (f i = f i) = (f j = f j)
  exact propext ⟨fun _ => rfl, fun _ => rfl⟩

/- (3b) Diagonal masking packaged: (i = i) blind, identity not. -/
theorem diagonal_masks_identity :
    BlindProp (fun i => i = i) ∧ ¬ Blind (fun i => i) :=
  ⟨self_eq_prop_blind (fun i => i), identity_not_blind⟩

/- (5) Recovery in the true case: blind equality-to-constant
    plus one true witness forces the constant everywhere,
    hence f blind. -/
theorem eq_const_blind_true_witness_recovers
    {f : Nat -> Nat} {c k : Nat}
    (h : BlindProp (fun i => f i = c)) (hk : f k = c) :
    Blind f ∧ ∀ i, f i = c := by
  have hall : ∀ i, f i = c := by
    intro i
    have hik : (f i = c) = (f k = c) := h i k
    exact Eq.mpr hik.symm hk
  refine ⟨?_, hall⟩
  intro i j
  rw [hall i, hall j]

/- (6a) False case propagates: blind equality-to-constant that
    fails at one witness fails everywhere. -/
theorem eq_const_blind_false_witness_everywhere
    {f : Nat -> Nat} {c k : Nat}
    (h : BlindProp (fun i => f i = c)) (hk : ¬ f k = c) :
    ∀ i, ¬ f i = c := by
  intro i hi
  have hki : (f k = c) = (f i = c) := h k i
  exact hk (Eq.mpr hki.symm hi)

/- (4) All-or-nothing: a blind equality-to-constant test is
    true everywhere or false everywhere; its truth value
    cannot read position. -/
theorem eq_const_blind_all_or_nothing
    {f : Nat -> Nat} {c : Nat}
    (h : BlindProp (fun i => f i = c)) :
    (∀ i, f i = c) ∨ (∀ i, ¬ f i = c) :=
  match Classical.em (f 0 = c) with
  | Or.inl h0 =>
      Or.inl (eq_const_blind_true_witness_recovers h h0).2
  | Or.inr h0 =>
      Or.inr (eq_const_blind_false_witness_everywhere h h0)

/- (6b) The step witness never equals 0. -/
theorem step_ne_zero : ∀ i, ¬ step i = 0 := by
  intro i hi
  by_cases hi0 : i = 0 <;> simp [step, hi0] at hi

/- (6c) The step map is not blind: 1 at position 0, 2 at 1. -/
theorem step_not_blind : ¬ Blind step := by
  intro h
  have h01 : step 0 = step 1 := h 0 1
  simp [step] at h01

/- (6) No recovery in the false case, packaged: the equality
    test is blind and false everywhere, yet the tested map
    leaks. Test blindness alone certifies nothing; the true
    witness in (5) is load-bearing. -/
theorem false_test_does_not_recover :
    BlindProp (fun i => step i = 0) ∧
    (∀ i, ¬ step i = 0) ∧
    ¬ Blind step := by
  refine ⟨?_, step_ne_zero, step_not_blind⟩
  intro i j
  show (step i = 0) = (step j = 0)
  exact propext
    ⟨fun hi => False.elim (step_ne_zero i hi),
     fun hj => False.elim (step_ne_zero j hj)⟩

end Th08EqProp
