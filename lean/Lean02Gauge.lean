/- Gauge freedom of q in the one-offset regime (lean-02).

   Theorem-10's order-complexity verdict: in a regime with a
   single active offset, the weight q is pure gauge -- the
   charged 2R slot count has a factor-2 slack because q can be
   gauge-fixed to 1 and only the amplitude b stored. This file
   formalises exactly that claim, with its boundary:

   * one offset, q /= 0: output b * (q / q) = b, so rescaling
     q -> c * q (c /= 0) changes nothing, and (b, q = 1) is a
     canonical representative with unique amplitude;
   * q = 0 is NOT gauge: the cross-multiplied equation
     b * q = A * q then holds for every b and A and carries no
     information, while for q /= 0 it forces b = A;
   * two offsets: rescaling only q1 DOES change the output
     (concrete witness), so the gauge slack is one-offset only.

   Core Lean only, no Mathlib, no sorry. Division is handled
   by clearing denominators (Rat.div_mul_cancel), the pattern
   proven in PrefixRigidity.lean; Rat.div_self / field_simp
   do not exist in core Lean. -/

/-- One-offset output equals the amplitude, for any nonzero q.
    Proof by clearing the denominator: x * q = b * q, then
    cancel q /= 0. -/
theorem lean02_one_offset_output (b q : Rat) (hq : q ≠ 0) :
    b * (q / q) = b := by
  have hx : (b * (q / q)) * q = b * q := by
    rw [Rat.mul_assoc, Rat.div_mul_cancel hq]
  have hsub : (b * (q / q) - b) * q = 0 := by grind
  cases Rat.mul_eq_zero.mp hsub with
  | inl h => grind
  | inr h => exact absurd h hq

/-- Pure gauge: the one-offset output does not depend on the
    nonzero weight at all. Any two nonzero weights give the
    same output for the same amplitude. -/
theorem lean02_q_pure_gauge (b q1 q2 : Rat)
    (h1 : q1 ≠ 0) (h2 : q2 ≠ 0) :
    b * (q1 / q1) = b * (q2 / q2) := by
  rw [lean02_one_offset_output b q1 h1,
    lean02_one_offset_output b q2 h2]

/-- Rescaling form: q -> c * q with c /= 0 leaves the
    one-offset output unchanged. -/
theorem lean02_rescale_invariant (b q c : Rat)
    (hq : q ≠ 0) (hc : c ≠ 0) :
    b * ((c * q) / (c * q)) = b * (q / q) := by
  have hcq : c * q ≠ 0 := by
    intro h
    cases Rat.mul_eq_zero.mp h with
    | inl h' => exact hc h'
    | inr h' => exact hq h'
  exact lean02_q_pure_gauge b (c * q) q hcq hq

/-- Gauge fixing: every one-offset regime with q /= 0 has a
    canonical representative with q = 1 and the same output,
    namely the same amplitude b. Only b needs storing. -/
theorem lean02_gauge_fix_exists (b q : Rat) (hq : q ≠ 0) :
    ∃ b' : Rat, b' * ((1 : Rat) / 1) = b * (q / q) := by
  refine ⟨b, ?_⟩
  rw [lean02_one_offset_output b 1 (by decide),
    lean02_one_offset_output b q hq]

/-- The gauge-fixed amplitude is unique: if two amplitudes
    agree at q = 1 they are equal. So the canonical
    representative stores exactly one scalar, no hidden
    second degree of freedom. -/
theorem lean02_gauge_fix_unique (b1 b2 : Rat)
    (h : b1 * ((1 : Rat) / 1) = b2 * ((1 : Rat) / 1)) :
    b1 = b2 := by
  rw [lean02_one_offset_output b1 1 (by decide),
    lean02_one_offset_output b2 1 (by decide)] at h
  exact h

/-- Boundary, q /= 0 side: the cross-multiplied equation
    b * q = A * q determines the amplitude, b = A. -/
theorem lean02_cancel_nonzero (b A q : Rat) (hq : q ≠ 0)
    (h : b * q = A * q) : b = A := by
  have hsub : (b - A) * q = 0 := by grind
  cases Rat.mul_eq_zero.mp hsub with
  | inl h' => grind
  | inr h' => exact absurd h' hq

/-- Boundary, q = 0 side: b * 0 = A * 0 for ALL b and A, so
    q = 0 carries no information and is not a gauge choice;
    it must stay a separate boundary case, never gauge-fixed
    away to q = 1. -/
theorem lean02_zero_q_no_information (b A : Rat) :
    b * (0 : Rat) = A * (0 : Rat) := by grind

/-- Two offsets break the gauge: rescaling only q1 changes
    the output. Concrete witness b = 1, q1 = q2 = 1, c = 2:
    2 / (2 + 1) /= 1 / (1 + 1). The factor-2 slack in the
    2R slot count is therefore one-offset only; with two
    active offsets q1 is a real degree of freedom. -/
theorem lean02_two_offset_not_gauge :
    (1 : Rat) * ((2 * 1) / (2 * 1 + 1)) ≠
      (1 : Rat) * ((1 : Rat) / (1 + 1)) := by
  intro h
  -- `decide` cannot reduce Rat division in core Lean, so
  -- clear denominators instead: equality would give
  -- 2 = 3 * (1 / (1 + 1)) together with (1 / (1 + 1)) * 2 = 1,
  -- a linear contradiction in the atom 1 / (1 + 1).
  have hd : (1 : Rat) / (1 + 1) * (1 + 1) = 1 :=
    Rat.div_mul_cancel (Rat.ne_of_gt (by grind : (0 : Rat) < 1 + 1))
  have h3 : ((1 : Rat) * ((2 * 1) / (2 * 1 + 1))) * (2 * 1 + 1)
      = ((1 : Rat) * ((1 : Rat) / (1 + 1))) * (2 * 1 + 1) :=
    congrArg (fun x => x * (2 * 1 + 1)) h
  rw [Rat.mul_assoc,
    Rat.div_mul_cancel
      (Rat.ne_of_gt (by grind : (0 : Rat) < 2 * 1 + 1))] at h3
  grind

/-- Slot accounting corollary: R gauge-fixed one-offset
    regimes store R amplitudes, at most the charged 2R
    slots, strictly fewer when R > 0. -/
theorem lean02_gauge_fixed_slots (R : Nat) : R ≤ 2 * R := by
  omega

theorem lean02_gauge_fixed_slots_strict (R : Nat) (hR : 0 < R) :
    R < 2 * R := by
  omega

#check @lean02_one_offset_output
#check @lean02_q_pure_gauge
#check @lean02_rescale_invariant
#check @lean02_gauge_fix_exists
#check @lean02_gauge_fix_unique
#check @lean02_cancel_nonzero
#check @lean02_zero_q_no_information
#check @lean02_two_offset_not_gauge
#check @lean02_gauge_fixed_slots_strict
