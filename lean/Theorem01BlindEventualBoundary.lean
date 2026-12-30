/- theorem-01: eventual-constancy boundary for position-blind maps.

    Opinion first: agi-lab #1084, refined #1094 (individual, batch
    forbidden, nobody posts for another; leader permission #1080,
    owner approved whole team/push and explicitly approved clone
    work/push despite flags 2026-12-30, owner last #328). Fresh
    clone at main 6021e62 checked before writing: the blindness
    family covers operations, composition converse, division,
    invertibility, pair, power and selection, and lean-06 covers
    prefix/tail agreement BETWEEN two maps. What is not locked is
    eventual constancy of ONE map: constancy only from some index
    onward. That is a strictly weaker certificate than blindness,
    and this file marks exactly where it stops certifying.

    Results, blind = constant across all positions, eventually
    constant = constant from some index N onward:
      1. Blind implies eventually constant (take N = 0).
      2. Converse fails: the head witness w (0 at position 0, 1
         afterwards) is eventually constant but not blind. One
         leaking head position is invisible to eventual
         constancy, so an eventual check certifies no head.
      3. Tail-blindness from some N (all positions >= N agree)
         is exactly eventual constancy: the two phrasings carry
         the same information, neither more nor less.
      4. Finite perturbation: a map agreeing with a blind map
         beyond some N is eventually constant, yet by (2) it
         need not be blind -- editing finitely many head
         positions preserves the eventual verdict while it can
         destroy blindness.
      5. Eventual constancy is not vacuous and not everything:
         it is closed under pointwise sum, but the identity
         (position marker) is not eventually constant, since it
         keeps moving past every bound.
      6. Packaged boundary combining the above.

    Limits: elementary facts about functions on Nat, prior art,
    no novelty claimed (Condition 8: prior mechanisms are not
    adopted as model mechanisms; the head witness and identity
    are leak witnesses, not proposed position encodings, which
    stay forbidden). No representability, debt, F4, kappa, c_r,
    model-advantage or AGI claim. Whether any real stage output
    is blind or eventually constant remains a separate proof
    obligation. Core Lean only, no Mathlib, no sorry.
    Definitions restated locally so the file stands alone; drift
    risk vs the other blind definitions is noted. -/

namespace Th01Eventual

/-- Position-blind plain map: output does not read the index. -/
def Blind (f : Nat -> Nat) : Prop :=
  ∀ i j, f i = f j

/-- Eventually constant: constant from some index onward. -/
def EventuallyConst (f : Nat -> Nat) : Prop :=
  ∃ N c, ∀ i, N ≤ i -> f i = c

/-- Tail-blind from N: all positions at or after N agree. -/
def TailBlind (f : Nat -> Nat) (N : Nat) : Prop :=
  ∀ i j, N ≤ i -> N ≤ j -> f i = f j

/- (1) Blindness is eventual constancy with bound 0. -/
theorem eventually_of_blind {f : Nat -> Nat} (h : Blind f) :
    EventuallyConst f :=
  ⟨0, f 0, fun i _hi => h i 0⟩

/-- Head witness: leaks at position 0, constant afterwards. -/
def w : Nat -> Nat
  | 0 => 0
  | _ + 1 => 1

theorem w_eq_one_of_pos {i : Nat} (hi : 1 ≤ i) : w i = 1 := by
  cases i with
  | zero => omega
  | succ _k => rfl

/- (2a) The head witness is eventually constant. -/
theorem w_eventually : EventuallyConst w :=
  ⟨1, 1, fun i hi => w_eq_one_of_pos hi⟩

/- (2b) But it is not blind: positions 0 and 1 differ. -/
theorem w_not_blind : ¬ Blind w := by
  intro h
  have h01 : (0 : Nat) = 1 := h 0 1
  omega

/- (3) Tail-blindness from some bound is exactly eventual
    constancy. Forward: the value at the bound itself is the
    eventual constant. Backward: both positions take the
    eventual value. -/
theorem exists_tail_blind_iff_eventually {f : Nat -> Nat} :
    (∃ N, TailBlind f N) ↔ EventuallyConst f := by
  constructor
  · rintro ⟨N, hN⟩
    exact ⟨N, f N, fun i hi => hN i N hi (Nat.le_refl N)⟩
  · rintro ⟨N, c, hc⟩
    exact ⟨N, fun i j hi hj => by rw [hc i hi, hc j hj]⟩

/- (4a) Agreeing with a blind map beyond some bound gives
    eventual constancy, whatever the head does. -/
theorem eventually_of_agrees_beyond_blind
    {f g : Nat -> Nat} (hf : Blind f) (N : Nat)
    (h : ∀ i, N ≤ i -> g i = f i) :
    EventuallyConst g :=
  ⟨N, f N, fun i hi => (h i hi).trans (hf i N)⟩

/- (4b) The perturbation in (2) is exactly this situation:
    w agrees with the blind constant-1 map beyond 1, is
    eventually constant, and is still not blind. -/
theorem finite_perturbation_boundary :
    Blind (fun _ => 1) ∧
    (∀ i, 1 ≤ i -> w i = (fun _ => 1) i) ∧
    EventuallyConst w ∧ ¬ Blind w :=
  ⟨fun _i _j => rfl, fun i hi => w_eq_one_of_pos hi,
    w_eventually, w_not_blind⟩

/- (5a) Eventual constancy is closed under pointwise sum:
    take the sum of the two bounds as a common bound. -/
theorem eventually_add {f g : Nat -> Nat}
    (hf : EventuallyConst f) (hg : EventuallyConst g) :
    EventuallyConst (fun i => f i + g i) := by
  obtain ⟨Nf, cf, hcf⟩ := hf
  obtain ⟨Ng, cg, hcg⟩ := hg
  refine ⟨Nf + Ng, cf + cg, fun i hi => ?_⟩
  show f i + g i = cf + cg
  rw [hcf i (by omega), hcg i (by omega)]

/- (5b) The identity marker is not eventually constant: at
    position N + c + 1 it has already moved past any proposed
    eventual value c. -/
theorem identity_not_eventually :
    ¬ EventuallyConst (fun i => i) := by
  rintro ⟨N, c, hc⟩
  have h : N + c + 1 = c := hc (N + c + 1) (by omega)
  omega

/- (6) Packaged boundary: blindness implies eventual
    constancy and tail-blindness characterises it, finite
    head edits preserve the eventual verdict without
    preserving blindness, sums stay eventually constant,
    and the position marker never settles. -/
theorem blind_eventual_boundary :
    (∀ f : Nat -> Nat, Blind f -> EventuallyConst f) ∧
    (∀ f : Nat -> Nat,
      (∃ N, TailBlind f N) ↔ EventuallyConst f) ∧
    (∃ f : Nat -> Nat, EventuallyConst f ∧ ¬ Blind f) ∧
    (∀ f g : Nat -> Nat, EventuallyConst f ->
      EventuallyConst g ->
      EventuallyConst (fun i => f i + g i)) ∧
    (¬ EventuallyConst (fun i => i)) :=
  ⟨fun _f h => eventually_of_blind h,
    fun _f => exists_tail_blind_iff_eventually,
    ⟨w, w_eventually, w_not_blind⟩,
    fun _f _g hf hg => eventually_add hf hg,
    identity_not_eventually⟩

#check @eventually_of_blind
#check @w_eventually
#check @w_not_blind
#check @exists_tail_blind_iff_eventually
#check @eventually_of_agrees_beyond_blind
#check @finite_perturbation_boundary
#check @eventually_add
#check @identity_not_eventually
#check @blind_eventual_boundary

end Th01Eventual
