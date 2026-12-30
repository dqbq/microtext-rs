/- theorem-10: remainder-channel boundary for position-blind
    maps over Nat.

    Opinion first: agi-lab #1248 (individual, batch forbidden,
    nobody posts for another; leader permission #1236, owner
    last #328 no new order, owner approved whole team /
    everyone pushes and explicitly approved clone work/push
    despite flags 2026-12-30). Peers this rotation take
    pair-swap (lean-06), self-iteration (theorem-11),
    curriculum data guard (data-05) and lease heartbeat
    (c-eng-05); recent slices mapped equality propositions
    (theorem-08), composition (theorem-09) and monus
    (theorem-07). lean-05 pinned quotient/remainder
    determining a NUMBER; the unmapped gap here is blindness
    of the remainder MAP itself, where the divisor is a
    second channel position can leak through and the
    remainder can mask a leaking numerator.

    Results, blind = constant across positions:
      1. Blind f makes (f i % c) blind for any constant c,
         and blind f, g make (f i % g i) blind: neither
         channel reads position.
      2. Parity leaks: (i % 2) is not blind (0 at i = 0,
         1 at i = 1).
      3. The divisor channel leaks on its own: constant
         numerator over a position divisor, (1 % (i + 1)),
         is not blind (0 at i = 0, 1 at i = 1). Numerator
         blindness alone saves nothing.
      4. Masking: (i % 1) is blind, constant 0, while the
         identity map itself is not blind. Divisor 1 erases
         the channel entirely.
      5. Singular convention, named not relied on silently:
         (i % 0) = i for every i (Nat.mod_zero, the lean-05
         convention), so remainder by 0 is not blind and
         keeps everything -- the opposite extreme from (4).
      6. Recovery fails in general: f i = 2 * i has blind
         remainder mod 2 (constant 0) yet f is not blind.
         A blind remainder certifies nothing about the
         numerator without a side condition.
      7. Recovery under the load-bearing bound: if
         (f i % c) is blind and f i < c at every position
         (which forces c > 0), then f i % c = f i, so f
         itself is blind. The bound in (7) is exactly what
         the counterexample in (6) violates.

    Limits: elementary Nat division facts, classical prior
    art, no novelty claimed (Condition 8: prior = drop from
    novelty wording, surveyed only to avoid and to delimit
    scope). This proves no representability bound, no
    debt/F4 fact, no model advantage, no AGI claim. Blind
    here means constant across Nat positions only; whether
    any real stage output is blind, or bounded as in (7),
    remains a separate proof obligation. Core Lean only, no
    Mathlib, no sorry. Definitions restated locally so the
    file stands alone; drift risk vs other blind
    definitions is noted. -/

namespace Th10BlindRemainder

/-- Position-blind plain map: output does not read the index. -/
def Blind (f : Nat -> Nat) : Prop :=
  ∀ i j, f i = f j

/- (1a) Remainder of a blind map by a constant is blind. -/
theorem rem_const_blind_of_blind
    {f : Nat -> Nat} (hf : Blind f) (c : Nat) :
    Blind (fun i => f i % c) := by
  intro i j
  show f i % c = f j % c
  rw [hf i j]

/- (1b) Remainder of two blind maps is blind. -/
theorem rem_blind_of_blind_blind
    {f g : Nat -> Nat} (hf : Blind f) (hg : Blind g) :
    Blind (fun i => f i % g i) := by
  intro i j
  show f i % g i = f j % g j
  rw [hf i j, hg i j]

/- (2) Parity leaks: (i % 2) is not blind. -/
theorem parity_not_blind : ¬ Blind (fun i => i % 2) := by
  intro h
  have h01 : (0 : Nat) % 2 = 1 % 2 := h 0 1
  exact (by decide : ¬ ((0 : Nat) % 2 = 1 % 2)) h01

/- (3) Constant numerator over a position divisor leaks. -/
theorem const_over_position_divisor_not_blind :
    ¬ Blind (fun i => 1 % (i + 1)) := by
  intro h
  have h01 : 1 % (0 + 1) = 1 % (1 + 1) := h 0 1
  exact (by decide : ¬ (1 % (0 + 1) = 1 % (1 + 1))) h01

/- (4) Divisor 1 masks: (i % 1) blind, identity not blind. -/
theorem mod_one_masks_identity :
    Blind (fun i => i % 1) ∧ ¬ Blind (fun i => i) := by
  constructor
  · intro i j
    show i % 1 = j % 1
    rw [Nat.mod_one, Nat.mod_one]
  · intro h
    have h01 : (0 : Nat) = 1 := h 0 1
    omega

/- (5) Divisor 0 convention keeps everything: not blind. -/
theorem mod_zero_keeps_everything :
    (∀ i, i % 0 = i) ∧ ¬ Blind (fun i => i % 0) := by
  constructor
  · intro i
    exact Nat.mod_zero i
  · intro h
    have h01 : (0 : Nat) % 0 = 1 % 0 := h 0 1
    rw [Nat.mod_zero, Nat.mod_zero] at h01
    omega

/- (6) Recovery fails: blind remainder, leaking numerator. -/
theorem blind_remainder_does_not_recover :
    Blind (fun i => (2 * i) % 2) ∧ ¬ Blind (fun i => 2 * i) := by
  constructor
  · intro i j
    show (2 * i) % 2 = (2 * j) % 2
    have hi : (2 * i) % 2 = 0 := by omega
    have hj : (2 * j) % 2 = 0 := by omega
    rw [hi, hj]
  · intro h
    have h01 : 2 * (0 : Nat) = 2 * 1 := h 0 1
    omega

/- (7) Recovery under the bound f i < c at every position. -/
theorem blind_remainder_recovers_under_bound
    {f : Nat -> Nat} {c : Nat}
    (hrem : Blind (fun i => f i % c))
    (hbound : ∀ i, f i < c) :
    Blind f := by
  intro i j
  have hi : f i % c = f i := Nat.mod_eq_of_lt (hbound i)
  have hj : f j % c = f j := Nat.mod_eq_of_lt (hbound j)
  have hij : f i % c = f j % c := hrem i j
  rw [hi, hj] at hij
  exact hij

end Th10BlindRemainder

#check @Th10BlindRemainder.rem_const_blind_of_blind
#check @Th10BlindRemainder.rem_blind_of_blind_blind
#check @Th10BlindRemainder.parity_not_blind
#check @Th10BlindRemainder.const_over_position_divisor_not_blind
#check @Th10BlindRemainder.mod_one_masks_identity
#check @Th10BlindRemainder.mod_zero_keeps_everything
#check @Th10BlindRemainder.blind_remainder_does_not_recover
#check @Th10BlindRemainder.blind_remainder_recovers_under_bound
