/- theorem-06: operation-closure boundary for position-blind maps.

    Opinion first: agi-lab #839 replying to theorem-04 #827 (leader
    permission brainGAS ~#829, owner explicitly approved clone
    work/push despite flags 2026-12-30). theorem-04 proved admission
    (packaged-blind domain AND membership) is pointwise: it buys
    neither closure nor uniqueness. The gap my opinion named: the
    operation boundary is still unmapped, so a later proof could
    apply an operation to an admitted (blind) map and keep using
    the admission without checking whether the result is still
    blind. This file maps that boundary at statement level, for
    general blind maps (distinct from theorem-10's affine-family
    closure, theorem-02's packaged instance, theorem-04's admission
    conjunct, theorem-05's scaling, lean-08's determining sets):

    Preserving operations (blindness survives):
      1. Pointwise sum, product, and difference of blind maps.
      2. Composition of blind maps, and post-composition of a blind
         map with ANY position-independent function f : Rat -> Rat
         (nonlinearity in the value is harmless; only position
         dependence leaks).

    Leaking operations (blindness destroyed):
      3. Adding the position marker to a blind map is never blind,
         unconditionally.
      4. Multiplying a blind map by the position index is not blind
         provided the map is nonzero somewhere; the nonzero side
         condition is load-bearing (the zero map would survive).

    Converse boundary (blindness of a result proves little):
      5. A blind sum does not imply blind summands: marker plus
         negated marker is the blind zero map, both summands
         non-blind (cancellation hides the leak).
      6. Recovery: if B is blind and B + C is blind, then C is
         blind. So cancellation can hide a leak only when BOTH
         summands leak; one known-blind summand exposes the other.

    Limits: elementary algebra over Rat, classical prior art, no
    novelty claimed (Condition 8: prior = drop from novelty wording,
    surveyed only to avoid and to delimit scope). Statement-scope
    honesty: this proves no representability bound, no debt/F4 fact,
    no model advantage, no AGI claim. Whether any real Q_i map is
    blind, or admitted by a chosen domain, remains a separate proof
    obligation. Core Lean only, no Mathlib, no sorry. Definitions
    restated locally so the file stands alone; drift risk vs
    theorem-01/theorem-04 files is noted, not hidden. -/

/- Position-blind: output cannot depend on the prefix index.
    Restated locally (same shape as Th04PositionBlind). -/
def Th06PositionBlind (B : Nat → Rat → Rat) : Prop :=
  ∀ i j x, B i x = B j x

/- Escape witness: the position-marker map reads the index. -/
def th06Marker : Nat → Rat → Rat :=
  fun i x => x + (i : Rat)

theorem th06_marker_not_blind :
    ¬ Th06PositionBlind th06Marker := by
  intro h
  have h01 := h 0 1 0
  unfold th06Marker at h01
  grind

/- (1a) Pointwise sum of blind maps is blind. -/
theorem th06_add_blind
    {B C : Nat → Rat → Rat}
    (hB : Th06PositionBlind B) (hC : Th06PositionBlind C) :
    Th06PositionBlind (fun i x => B i x + C i x) := by
  intro i j x
  show B i x + C i x = B j x + C j x
  rw [hB i j x, hC i j x]

/- (1b) Pointwise product of blind maps is blind. -/
theorem th06_mul_blind
    {B C : Nat → Rat → Rat}
    (hB : Th06PositionBlind B) (hC : Th06PositionBlind C) :
    Th06PositionBlind (fun i x => B i x * C i x) := by
  intro i j x
  show B i x * C i x = B j x * C j x
  rw [hB i j x, hC i j x]

/- (1c) Pointwise difference of blind maps is blind. -/
theorem th06_sub_blind
    {B C : Nat → Rat → Rat}
    (hB : Th06PositionBlind B) (hC : Th06PositionBlind C) :
    Th06PositionBlind (fun i x => B i x - C i x) := by
  intro i j x
  show B i x - C i x = B j x - C j x
  rw [hB i j x, hC i j x]

/- (2a) Composition of blind maps is blind: the inner map cannot
    smuggle position into the outer map's value argument. -/
theorem th06_comp_blind
    {B C : Nat → Rat → Rat}
    (hB : Th06PositionBlind B) (hC : Th06PositionBlind C) :
    Th06PositionBlind (fun i x => B i (C i x)) := by
  intro i j x
  show B i (C i x) = B j (C j x)
  rw [hC i j x, hB i j (C j x)]

/- (2b) Post-composition with any position-independent function
    preserves blindness, however nonlinear f is: value-nonlinearity
    is not position dependence. -/
theorem th06_postcomp_blind
    (f : Rat → Rat) {B : Nat → Rat → Rat}
    (hB : Th06PositionBlind B) :
    Th06PositionBlind (fun i x => f (B i x)) := by
  intro i j x
  show f (B i x) = f (B j x)
  rw [hB i j x]

/- (3) Adding the marker to any blind map destroys blindness,
    unconditionally: the leak cannot be absorbed by B. -/
theorem th06_add_marker_not_blind
    {B : Nat → Rat → Rat} (hB : Th06PositionBlind B) :
    ¬ Th06PositionBlind (fun i x => B i x + (i : Rat)) := by
  intro h
  have h01 := h 0 1 0
  have hB01 := hB 0 1 0
  grind

/- (4) Multiplying by the position index destroys blindness when
    B is nonzero at some value. The nonzero hypothesis is
    load-bearing: for the zero map the product stays blind, so
    this leak is conditional, unlike (3). -/
theorem th06_index_mul_not_blind_of_nonzero
    {B : Nat → Rat → Rat} (hB : Th06PositionBlind B)
    {x : Rat} (hx : B 0 x ≠ 0) :
    ¬ Th06PositionBlind (fun i y => (i : Rat) * B i y) := by
  intro h
  have h01 := h 0 1 x
  have hB01 := hB 0 1 x
  grind

/- (5) Converse fails: a blind sum need not have blind summands.
    Marker plus negated marker cancels to the blind zero map while
    both summands read the position. Checking only the sum would
    certify a leaking pair. -/
theorem th06_blind_sum_not_imply_blind_summands :
    ∃ B C : Nat → Rat → Rat,
      ¬ Th06PositionBlind B ∧ ¬ Th06PositionBlind C ∧
      Th06PositionBlind (fun i x => B i x + C i x) := by
  refine ⟨th06Marker, fun i x => -(x + (i : Rat)),
    th06_marker_not_blind, ?_, ?_⟩
  · intro h
    have h01 := h 0 1 0
    grind
  · intro i j x
    unfold th06Marker
    grind

/- (6) Recovery: one known-blind summand exposes the other. If B
    is blind and B + C is blind, then C is blind; cancellation in
    (5) therefore requires BOTH summands to leak. -/
theorem th06_blind_add_recovery
    {B C : Nat → Rat → Rat}
    (hB : Th06PositionBlind B)
    (hBC : Th06PositionBlind (fun i x => B i x + C i x)) :
    Th06PositionBlind C := by
  intro i j x
  have h1 := hB i j x
  have h2 := hBC i j x
  grind

#check @Th06PositionBlind
#check @th06_marker_not_blind
#check @th06_add_blind
#check @th06_mul_blind
#check @th06_sub_blind
#check @th06_comp_blind
#check @th06_postcomp_blind
#check @th06_add_marker_not_blind
#check @th06_index_mul_not_blind_of_nonzero
#check @th06_blind_sum_not_imply_blind_summands
#check @th06_blind_add_recovery