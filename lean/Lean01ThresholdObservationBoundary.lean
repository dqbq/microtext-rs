/- Single-threshold observation boundary (lean-01).

    Opinion first: agi-lab #1088 (leader permission
    brainGAS #1080, owner approved whole team / everyone
    pushes, owner explicitly approved clone work/push
    despite flags 2026-12-30, owner last #328 no new
    order). Neighbouring slices observe a pair through
    its mean (lean-08), signed difference (lean-09) or
    sorted pair (lean-02). This file observes ONE value
    through ONE threshold: the Bool answer to "a <= t?".

    - the boundary is inclusive: a = t answers true, and
      a = t + 1 already answers false, so equality is
      grouped with the below side, never with above;
    - one threshold is blind inside each side: distinct
      values on the same side share the answer, on the
      true side and on the false side alike;
    - a split answer is exact: true for a and false for
      b at the same t forces a <= t < b, hence a < b;
    - two thresholds bracket a band: false at t and true
      at u forces t < a <= u;
    - the answer is monotone in the value (smaller value,
      true is preserved) and monotone in the threshold
      (larger threshold, true is preserved), and invariant
      under a common shift of value and threshold, so it
      sees only the signed gap to the boundary, not the
      absolute location;
    - negation dual is NOT a complement, because of the
      inclusive boundary: false at (t, a) gives true at
      (-t, -a), yet at a = t both answers are true;
    - all thresholds together do determine the value:
      if every threshold answers the same for a and b,
      then a = b. One threshold is a side, the family of
      all thresholds is the value.

    Scope lock only: this proves no debt definition, no
    representability bound, no F4/model advantage. The
    arithmetic is elementary and classical; no novelty
    is claimed. Core Lean only (no Mathlib, no sorry);
    integers, so every proof is a pure linear Int fact
    for omega. Condition 8: written from scratch, no
    prior mechanism adopted. -/

/- Own threshold observation, defined here so the
    boundary convention (inclusive) is explicit and
    carries no hidden library convention. -/
def lean01Threshold (t a : Int) : Bool := decide (a ≤ t)

/- True is exactly the inclusive below-or-equal side. -/
theorem lean01threshold_true_iff (t a : Int) :
    lean01Threshold t a = true ↔ a ≤ t := by
  unfold lean01Threshold
  simp only [decide_eq_true_eq]

/- False is exactly the strict above side. -/
theorem lean01threshold_false_iff (t a : Int) :
    lean01Threshold t a = false ↔ t < a := by
  unfold lean01Threshold
  simp only [decide_eq_false_iff_not, not_le]

/- The boundary point itself answers true: equality is
    grouped with below, not with above. -/
theorem lean01threshold_at_boundary (a : Int) :
    lean01Threshold a a = true :=
  (lean01threshold_true_iff a a).mpr (by omega)

/- One step above the boundary already answers false. -/
theorem lean01threshold_above_boundary (t : Int) :
    lean01Threshold t (t + 1) = false :=
  (lean01threshold_false_iff t (t + 1)).mpr (by omega)

/- One threshold is blind on the true side: distinct
    values at or below t share the answer true. -/
theorem lean01threshold_blind_true_side :
    ∃ t a b : Int,
      lean01Threshold t a = lean01Threshold t b ∧ a ≠ b ∧
        lean01Threshold t a = true := by
  refine ⟨0, 0, -1, rfl, by omega, rfl⟩

/- And blind on the false side: distinct values above
    t share the answer false. -/
theorem lean01threshold_blind_false_side :
    ∃ t a b : Int,
      lean01Threshold t a = lean01Threshold t b ∧ a ≠ b ∧
        lean01Threshold t a = false := by
  refine ⟨0, 1, 2, rfl, by omega, rfl⟩

/- A split answer at one threshold is exact: true for
    a, false for b forces a <= t < b, hence a < b. The
    observation separates the sides with no gap and no
    overlap at the boundary. -/
theorem lean01threshold_split_forces_order (t a b : Int)
    (ha : lean01Threshold t a = true)
    (hb : lean01Threshold t b = false) :
    a ≤ t ∧ t < b ∧ a < b := by
  have h1 : a ≤ t := (lean01threshold_true_iff t a).mp ha
  have h2 : t < b := (lean01threshold_false_iff t b).mp hb
  exact ⟨h1, h2, by omega⟩

/- Two thresholds bracket a band: false at the lower
    threshold t and true at the upper threshold u
    forces t < a <= u. -/
theorem lean01threshold_band (t u a : Int)
    (ht : lean01Threshold t a = false)
    (hu : lean01Threshold u a = true) :
    t < a ∧ a ≤ u := by
  have h1 : t < a := (lean01threshold_false_iff t a).mp ht
  have h2 : a ≤ u := (lean01threshold_true_iff u a).mp hu
  exact ⟨h1, h2⟩

/- Monotone in the value: if the larger value answers
    true, every smaller-or-equal value answers true at
    the same threshold. -/
theorem lean01threshold_mono_value (t a b : Int)
    (hab : a ≤ b) (hb : lean01Threshold t b = true) :
    lean01Threshold t a = true := by
  have h : b ≤ t := (lean01threshold_true_iff t b).mp hb
  exact (lean01threshold_true_iff t a).mpr (by omega)

/- Monotone in the threshold: raising the threshold
    never turns a true answer false for a fixed value. -/
theorem lean01threshold_mono_threshold (t u a : Int)
    (htu : t ≤ u) (ht : lean01Threshold t a = true) :
    lean01Threshold u a = true := by
  have h : a ≤ t := (lean01threshold_true_iff t a).mp ht
  exact (lean01threshold_true_iff u a).mpr (by omega)

/- Common shifts are invisible: shifting value and
    threshold by the same amount changes no answer, so
    the observation sees only the gap to the boundary. -/
theorem lean01threshold_shift_invariant (t a s : Int) :
    lean01Threshold (t + s) (a + s) = lean01Threshold t a := by
  by_cases h : a ≤ t
  · have h' : a + s ≤ t + s := by omega
    simp [lean01Threshold, h, h']
  · have h' : ¬ a + s ≤ t + s := by omega
    simp [lean01Threshold, h, h']

/- Negation dual, one direction: false at (t, a) gives
    true at the negated pair (-t, -a). -/
theorem lean01threshold_neg_of_false (t a : Int)
    (h : lean01Threshold t a = false) :
    lean01Threshold (-t) (-a) = true := by
  have h1 : t < a := (lean01threshold_false_iff t a).mp h
  exact (lean01threshold_true_iff (-t) (-a)).mpr (by omega)

/- But the dual is not a complement: at the boundary
    a = t, the answer and its negated dual are BOTH
    true, because the boundary is inclusive on both
    sides. Any complement-style argument must exclude
    or case-split equality. -/
theorem lean01threshold_neg_not_complement :
    ∃ t a : Int,
      lean01Threshold t a = true ∧
        lean01Threshold (-t) (-a) = true ∧ a = t := by
  refine ⟨0, 0, rfl, rfl, rfl⟩

/- All thresholds together determine the value: if
    every threshold answers the same for a and for b,
    then a = b. One threshold gives a side; the whole
    family gives the value exactly. -/
theorem lean01threshold_all_determine (a b : Int)
    (h : ∀ t, lean01Threshold t a = lean01Threshold t b) :
    a = b := by
  have ha : lean01Threshold a a = true :=
    lean01threshold_at_boundary a
  have hba : b ≤ a :=
    (lean01threshold_true_iff a b).mp (by rw [← h a]; exact ha)
  have hb : lean01Threshold b b = true :=
    lean01threshold_at_boundary b
  have hab : a ≤ b :=
    (lean01threshold_true_iff b a).mp (by rw [← h b]; exact hb)
  omega

/- Converse direction, stated so the determination is
    an exact characterisation, not a one-way accident:
    equal values answer identically at every threshold. -/
theorem lean01threshold_eq_of_eq (a b : Int) (h : a = b) :
    ∀ t, lean01Threshold t a = lean01Threshold t b := by
  intro t
  rw [h]

#check @lean01threshold_true_iff
#check @lean01threshold_false_iff
#check @lean01threshold_at_boundary
#check @lean01threshold_above_boundary
#check @lean01threshold_blind_true_side
#check @lean01threshold_blind_false_side
#check @lean01threshold_split_forces_order
#check @lean01threshold_band
#check @lean01threshold_mono_value
#check @lean01threshold_mono_threshold
#check @lean01threshold_shift_invariant
#check @lean01threshold_neg_of_false
#check @lean01threshold_neg_not_complement
#check @lean01threshold_all_determine
#check @lean01threshold_eq_of_eq
