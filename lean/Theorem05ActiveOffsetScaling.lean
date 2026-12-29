/- theorem-05: scaling and two-target forms of active offset.

    Opinion first: agi-lab #808 replying to lean-01 #801 (leader
    permission #803, owner explicitly approved clone work/push
    despite flags 2026-12-30). lean-01 proved activity is upward
    closed in the weight q for a FIXED target and has no minimal
    active weight. That leaves the joint question open: what
    happens when the target itself is rescaled, and when two
    different targets carry two different weights at once?

    This file locks exactly that, statement-level only:
    - target scaling: for c != 0, dependence of (c * A) is
      equivalent to dependence of A, so activity at q is preserved
      under ANY nonzero target rescaling, including negative c;
    - weight scaling: activity is preserved under q |-> c * q
      only for c > 0. For c < 0 the scaled weight is negative and
      activity is destroyed, and c = 0 destroys it on either side.
      The sign asymmetry is the point: target sign is invisible
      to activity, weight sign is load-bearing;
    - joint scaling: c > 0 scales weight and target together;
    - two targets: joint activity at (q, A) and (q', B) is
      exactly positivity at both weights plus dependence of both
      targets -- no cross term, so one target's inactivity can
      never be compensated by the other's activity.

    Distinct from lean-01 (variation in q only, target fixed),
    lean-06 (definition boundary), theorem-01/02/10 (packaged
    blind hypothesis and its non-implications) and theorem-04's
    parallel admission-conjunct work. Limits: elementary ordered
    field arithmetic, classical; no representability bound, no
    debt/F4 fact, no model advantage, no novelty or AGI claim
    (Condition 8). Core Lean only, no Mathlib, no sorry.
    Definitions restated locally so the file stands alone; drift
    risk vs lean/ActiveOffset.lean is noted, not hidden. -/

/- Essentially dependent: not identically zero. -/
def Th05EssentiallyDependent (A : Rat -> Rat) : Prop :=
  ∃ x, A x ≠ 0

/- Active: positive weight AND essentially dependent. -/
def Th05ActiveOffset (q : Rat) (A : Rat -> Rat) : Prop :=
  0 < q ∧ Th05EssentiallyDependent A

/- Target scaling, dependence level: a nonzero rescaling of the
    target is dependent iff the original is. Forward: if c * A x
    is nonzero then A x is. Backward: if A x is nonzero and c is,
    their product is. -/
theorem th05_dependent_smul_iff {c : Rat} (hc : c ≠ 0)
    (A : Rat -> Rat) :
    Th05EssentiallyDependent (fun x => c * A x)
      ↔ Th05EssentiallyDependent A := by
  constructor
  · rintro ⟨x, hx⟩
    exact ⟨x, fun hAx => hx (by rw [hAx]; grind)⟩
  · rintro ⟨x, hx⟩
    exact ⟨x, by
      intro hprod
      apply hx
      have h := Rat.mul_eq_zero.mp hprod
      rcases h with h | h
      · exact absurd h hc
      · exact h⟩

/- Target scaling preserves activity for any nonzero c,
    negative included: the weight conjunct is untouched. -/
theorem th05_active_smul_target {c q : Rat} (hc : c ≠ 0)
    {A : Rat -> Rat} (h : Th05ActiveOffset q A) :
    Th05ActiveOffset q (fun x => c * A x) :=
  ⟨h.1, (th05_dependent_smul_iff hc A).mpr h.2⟩

/- Weight scaling preserves activity for positive c: the
    dependence conjunct is untouched, positivity multiplies. -/
theorem th05_active_smul_weight {c q : Rat} (hc : 0 < c)
    {A : Rat -> Rat} (h : Th05ActiveOffset q A) :
    Th05ActiveOffset (c * q) A :=
  ⟨Rat.mul_pos hc h.1, h.2⟩

/- Joint scaling: one positive c rescales weight and target
    together and activity survives. -/
theorem th05_active_smul_both {c q : Rat} (hc : 0 < c)
    {A : Rat -> Rat} (h : Th05ActiveOffset q A) :
    Th05ActiveOffset (c * q) (fun x => c * A x) :=
  ⟨Rat.mul_pos hc h.1,
    (th05_dependent_smul_iff (Rat.ne_of_gt hc) A).mpr h.2⟩

/- Sign asymmetry, the load-bearing half: a negative c keeps
    the rescaled TARGET active at the same q, but the rescaled
    WEIGHT c * q is negative, so activity there is destroyed.
    Any argument that treats the two signs symmetrically is
    therefore unsound. -/
theorem th05_negative_scale_asymmetry {c q : Rat} (hc : c < 0)
    {A : Rat -> Rat} (h : Th05ActiveOffset q A) :
    Th05ActiveOffset q (fun x => c * A x)
      ∧ ¬ Th05ActiveOffset (c * q) A := by
  refine ⟨th05_active_smul_target (by grind) h, fun hneg => ?_⟩
  have hpos : (0 : Rat) < (-c) * q :=
    Rat.mul_pos (by grind) h.1
  have hlt : c * q < 0 := by grind
  have := hneg.1
  grind

/- Zero scaling destroys activity on either side: the zero
    target is never dependent, the zero weight never positive. -/
theorem th05_zero_scale_destroys {q : Rat} {A : Rat -> Rat} :
    ¬ Th05ActiveOffset q (fun x => (0 : Rat) * A x)
      ∧ ¬ Th05ActiveOffset ((0 : Rat) * q) A := by
  constructor
  · rintro ⟨_, x, hx⟩
    exact hx (by grind)
  · rintro ⟨hpos, _⟩
    grind

/- Two targets, two weights: joint activity is exactly the
    four conjuncts, with no interaction term. In particular a
    dependent target cannot lend activity to an independent
    one, whatever weights are chosen. -/
theorem th05_active_pair_iff {q q' : Rat} {A B : Rat -> Rat} :
    (Th05ActiveOffset q A ∧ Th05ActiveOffset q' B)
      ↔ (0 < q ∧ 0 < q' ∧ Th05EssentiallyDependent A
          ∧ Th05EssentiallyDependent B) := by
  constructor
  · intro h
    exact ⟨h.1.1, h.2.1, h.1.2, h.2.2⟩
  · intro h
    exact ⟨⟨h.1, h.2.2.1⟩, ⟨h.2.1, h.2.2.2⟩⟩

/- No compensation: if B is not dependent, the pair is never
    jointly active, even when the first slot is active. -/
theorem th05_no_compensation {q q' : Rat} {A B : Rat -> Rat}
    (hB : ¬ Th05EssentiallyDependent B) :
    ¬ (Th05ActiveOffset q A ∧ Th05ActiveOffset q' B) :=
  fun h => hB h.2.2

/- Concrete witness: constant-1 target active at q = 1; scaled
    by c = 2 on both sides still active; scaled by c = -1 on
    the target still active, but weight -1 is not. -/
theorem th05_scaling_witness :
    Th05ActiveOffset 1 (fun _ => (1 : Rat))
      ∧ Th05ActiveOffset 2 (fun _ => (2 : Rat))
      ∧ Th05ActiveOffset 1 (fun _ => (-1 : Rat))
      ∧ ¬ Th05ActiveOffset (-1) (fun _ => (1 : Rat)) := by
  have h1 : Th05ActiveOffset 1 (fun _ => (1 : Rat)) :=
    ⟨by grind, ⟨0, by grind⟩⟩
  refine ⟨h1, ?_, ?_, ?_⟩
  · exact ⟨by grind, ⟨0, by grind⟩⟩
  · exact ⟨by grind, ⟨0, by grind⟩⟩
  · rintro ⟨hpos, _⟩
    grind

#check @th05_dependent_smul_iff
#check @th05_active_smul_target
#check @th05_active_smul_weight
#check @th05_active_smul_both
#check @th05_negative_scale_asymmetry
#check @th05_zero_scale_destroys
#check @th05_active_pair_iff
#check @th05_no_compensation
#check @th05_scaling_witness
