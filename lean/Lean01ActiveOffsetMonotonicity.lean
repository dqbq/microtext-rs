/- Active-offset monotonicity in the weight q (lean-01).

    lean/ActiveOffset.lean locks the definition (active means
    0 < q AND essentially dependent) and lean-06 locks the
    negative/nonpositive boundary. Neither states how activity
    varies as q itself moves. This file locks that direction:

    - upward closure: q <= q' and active at q implies active
      at q' (dependence is q-independent, positivity only
      improves);
    - strict form and the add-a-positive-increment form;
    - interval form: activity at the left end of [q, q']
      gives activity everywhere inside;
    - contrapositive: inactivity at q' propagates down to
      every q <= q' (so a scan that finds an inactive weight
      rules out all smaller weights for the same target);
    - no minimal active weight: active at q implies active
      at q/2 < q, so the active weights for a dependent
      target form an open ray (0, infinity), never a ray
      with a smallest element -- any threshold argument must
      use infimum 0, not a minimum active q.

    Distinct from lean-02 (packaged blind domain), lean-06
    (definition boundary / sign) and lean-07 (position-blind
    domain scope): this is variation in q only, target fixed.
    Scope lock only; no representability, debt/F4, model
    advantage or novelty claim -- elementary ordered-field
    arithmetic. Core Lean only (no Mathlib, no sorry);
    rationals for reals. Condition 8: written from scratch. -/

/- Essentially dependent: not identically zero. Restated
    locally so this file stands alone, as the other
    lean/LeanNN files do. -/
def Lean01EssentiallyDependent (A : Rat -> Rat) : Prop :=
  ∃ x, A x ≠ 0

/- Active: positive weight AND essentially dependent.
    Both conjuncts explicit, neither droppable. -/
def Lean01ActiveOffset (q : Rat) (A : Rat -> Rat) : Prop :=
  0 < q ∧ Lean01EssentiallyDependent A

/- Upward closure in q: raising the weight never destroys
    activity for a fixed target. -/
theorem lean01_active_mono_le {q q' : Rat} {A : Rat -> Rat}
    (hqq : q ≤ q') (h : Lean01ActiveOffset q A) :
    Lean01ActiveOffset q' A := by
  refine ⟨?_, h.2⟩
  have hpos : (0 : Rat) < q := h.1
  grind

/- Strict form: q < q' also preserves activity. -/
theorem lean01_active_mono_lt {q q' : Rat} {A : Rat -> Rat}
    (hqq : q < q') (h : Lean01ActiveOffset q A) :
    Lean01ActiveOffset q' A :=
  lean01_active_mono_le (by grind) h

/- Increment form: adding any positive amount to an active
    weight keeps it active. -/
theorem lean01_active_add_pos {q d : Rat} {A : Rat -> Rat}
    (hd : 0 < d) (h : Lean01ActiveOffset q A) :
    Lean01ActiveOffset (q + d) A :=
  lean01_active_mono_le (by grind) h

/- Interval form: activity at the left end gives activity
    at every point of the interval. -/
theorem lean01_active_of_mem_interval {q r q' : Rat}
    {A : Rat -> Rat} (hqr : q ≤ r) (_hrq : r ≤ q')
    (h : Lean01ActiveOffset q A) :
    Lean01ActiveOffset r A :=
  lean01_active_mono_le hqr h

/- Contrapositive: inactivity at q' rules out activity at
    every smaller-or-equal weight for the same target. -/
theorem lean01_not_active_downward {q q' : Rat}
    {A : Rat -> Rat} (hqq : q ≤ q')
    (h : ¬ Lean01ActiveOffset q' A) :
    ¬ Lean01ActiveOffset q A :=
  fun hq => h (lean01_active_mono_le hqq hq)

/- No minimal active weight: from any active q, q/2 is a
    strictly smaller active weight for the same target. -/
theorem lean01_exists_smaller_active {q : Rat}
    {A : Rat -> Rat} (h : Lean01ActiveOffset q A) :
    ∃ q0, q0 < q ∧ Lean01ActiveOffset q0 A := by
  refine ⟨q / 2, by have hpos : (0 : Rat) < q := h.1; grind,
    ⟨by have hpos : (0 : Rat) < q := h.1; grind, h.2⟩⟩

/- Two active weights for one target: the larger is active
    (already known) and, stated jointly, activity at both
    is exactly dependence plus positivity at both -- no
    interaction term between weights appears. -/
theorem lean01_active_pair_iff {q q' : Rat} {A : Rat -> Rat} :
    (Lean01ActiveOffset q A ∧ Lean01ActiveOffset q' A) ↔
      (0 < q ∧ 0 < q' ∧ Lean01EssentiallyDependent A) := by
  constructor
  · intro h
    exact ⟨h.1.1, h.2.1, h.1.2⟩
  · intro h
    exact ⟨⟨h.1, h.2.2⟩, ⟨h.2.1, h.2.2⟩⟩

/- Concrete witness: constant-1 target is active at q = 1,
    hence by monotonicity at q = 2, and q = 1/2 is a smaller
    active weight -- the ray has no left endpoint. -/
theorem lean01_monotonicity_witness :
    Lean01ActiveOffset 1 (fun _ => (1 : Rat))
      ∧ Lean01ActiveOffset 2 (fun _ => (1 : Rat))
      ∧ Lean01ActiveOffset (1 / 2) (fun _ => (1 : Rat)) := by
  have h1 : Lean01ActiveOffset 1 (fun _ => (1 : Rat)) :=
    ⟨by grind, ⟨0, by grind⟩⟩
  refine ⟨h1, lean01_active_mono_le (by grind) h1, ?_⟩
  obtain ⟨q0, hlt, hq0⟩ := lean01_exists_smaller_active h1
  have : q0 = 1 / 2 := by grind
  rwa [this] at hq0

#check @lean01_active_mono_le
#check @lean01_active_mono_lt
#check @lean01_active_add_pos
#check @lean01_active_of_mem_interval
#check @lean01_not_active_downward
#check @lean01_exists_smaller_active
#check @lean01_active_pair_iff
#check @lean01_monotonicity_witness
