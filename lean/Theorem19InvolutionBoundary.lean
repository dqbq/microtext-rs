/- theorem-19: involution boundary over Nat.

    Opinion first: agi-lab #1359, slice chosen #1373
    (individual, batch forbidden, nobody posts for another;
    leader permission brainGAS #1355, owner approved whole
    team / everyone pushes and clone/push despite flags
    2026-12-30). Fresh clone, head 59f66e0 at clone time,
    no local build/lint/test, CI only.

    Distinct from theorem-18 (finite interaction/order law,
    agi-lab #1365), theorem-17 (discrete crossing),
    theorem-16 (idempotent f (f i) = f i), theorem-15
    (monotone growth), lean-06 (pair swap on pairs) and
    lean-13 (list reversal): this slice is the plain Nat
    map that undoes itself, f (f i) = i.

    Results, for f : Nat -> Nat an involution:
      1. f is injective and surjective, hence not blind and
         not bounded: self-undoing loses no information and
         misses no value. Every orbit has period dividing
         two: f (f (f i)) = f i.
      2. Two collapses to the identity: involution plus
         idempotent (f (f i) = f i, theorem-16's law), and
         involution plus monotone non-decreasing. So a
         non-identity involution is neither idempotent nor
         monotone.
      3. Sharpness: swap01 (0 and 1 exchanged, identity
         elsewhere) is an involution that is not the
         identity, not blind and not idempotent, yet has a
         fixed point (2); pairSwap (even i to i+1, odd i
         to i-1) is an involution with no fixed point at
         all. Fixed points are therefore neither forced
         nor forbidden.
      4. One-sided hypotheses do not suffice: successor is
         injective but not surjective and not an
         involution; predecessor is surjective but not
         injective and not an involution; a constant map
         is blind and not an involution. This also
         separates involution from blindness in both
         directions together with (1).

    Limits: involutions are classical prior art; no
    novelty claimed (Condition 8: prior mechanisms are
    dropped from novelty wording, surveyed only to avoid
    and to delimit scope). No representability, debt/F4,
    model-advantage or AGI claim. Whether any real stage
    is an involution is a separate proof obligation.
    Core Lean only, no Mathlib, no sorry. Definitions
    restated locally so the file stands alone; drift risk
    vs other blind definitions is noted. -/

namespace Th19Involution

/-- Position-blind plain map: output does not read the index. -/
def Blind (f : Nat -> Nat) : Prop :=
  ∀ i j, f i = f j

/-- Finite range, as an explicit strict bound. -/
def Bounded (f : Nat -> Nat) : Prop :=
  ∃ B, ∀ i, f i < B

/-- Injective as a plain map. -/
def InjectiveNat (f : Nat -> Nat) : Prop :=
  ∀ a b, f a = f b -> a = b

/-- Surjective onto Nat as a plain map. -/
def SurjectiveNat (f : Nat -> Nat) : Prop :=
  ∀ y, ∃ i, f i = y

/-- Idempotent: re-applying the map changes nothing. -/
def Idempotent (f : Nat -> Nat) : Prop :=
  ∀ i, f (f i) = f i

/-- Monotone non-decreasing as a plain map. -/
def MonotoneNat (f : Nat -> Nat) : Prop :=
  ∀ a b, a <= b -> f a <= f b

/-- Involution: applying the map twice restores the input. -/
def Involution (f : Nat -> Nat) : Prop :=
  ∀ i, f (f i) = i

/-- Witness with a fixed point: 0 and 1 exchanged. -/
def swap01 : Nat -> Nat :=
  fun i => if i = 0 then 1 else if i = 1 then 0 else i

/-- Witness without a fixed point: adjacent pairs exchanged. -/
def pairSwap : Nat -> Nat :=
  fun i => if i % 2 = 0 then i + 1 else i - 1

/- (1a) An involution is injective: apply f to both sides
    of f a = f b and use self-undoing at a and at b. -/
theorem injective_of_involution {f : Nat -> Nat}
    (hf : Involution f) : InjectiveNat f := by
  intro a b h
  have h2 : f (f a) = f (f b) := by rw [h]
  rw [hf a, hf b] at h2
  exact h2

/- (1b) An involution is surjective: y is attained at f y. -/
theorem surjective_of_involution {f : Nat -> Nat}
    (hf : Involution f) : SurjectiveNat f :=
  fun y => ⟨f y, hf y⟩

/- (1c) An involution is not blind: blindness plus
    injectivity would identify 0 and 1. -/
theorem not_blind_of_involution {f : Nat -> Nat}
    (hf : Involution f) : ¬ Blind f := by
  intro hb
  have heq : (0 : Nat) = 1 :=
    injective_of_involution hf 0 1 (hb 0 1)
  omega

/- (1d) An involution is not bounded: surjectivity attains
    any proposed bound B itself. -/
theorem not_bounded_of_involution {f : Nat -> Nat}
    (hf : Involution f) : ¬ Bounded f := by
  intro h
  cases h with
  | intro B hB =>
    cases surjective_of_involution hf B with
    | intro i hi =>
      have hlt := hB i
      omega

/- (1e) Every orbit has period dividing two: three
    applications equal one. -/
theorem period_two {f : Nat -> Nat} (hf : Involution f)
    (i : Nat) : f (f (f i)) = f i :=
  hf (f i)

/- (2a) Involution plus idempotent collapses to the
    identity: f i and i both equal f (f i). -/
theorem identity_of_involution_idempotent {f : Nat -> Nat}
    (hf : Involution f) (hid : Idempotent f) :
    ∀ i, f i = i := by
  intro i
  have h1 : f (f i) = i := hf i
  have h2 : f (f i) = f i := hid i
  omega

/- (2b) Involution plus monotone non-decreasing collapses
    to the identity: f i above i would push f (f i) above
    i, and f i below i would pull f (f i) below i. -/
theorem identity_of_involution_monotone {f : Nat -> Nat}
    (hf : Involution f) (hm : MonotoneNat f) :
    ∀ i, f i = i := by
  intro i
  by_cases hle : i <= f i
  · have h1 : f i <= f (f i) := hm i (f i) hle
    rw [hf i] at h1
    omega
  · have hge : f i <= i := by omega
    have h1 : f (f i) <= f i := hm (f i) i hge
    rw [hf i] at h1
    omega

/- (3a) swap01 is an involution. -/
theorem swap01_involution : Involution swap01 := by
  intro i
  by_cases hi0 : i = 0
  · subst hi0
    rfl
  · by_cases hi1 : i = 1
    · subst hi1
      rfl
    · have h : swap01 i = i := by
        unfold swap01
        rw [if_neg hi0, if_neg hi1]
      rw [h]
      exact h

/- (3b) swap01 is not the identity, not blind and not
    idempotent, yet 2 is a fixed point: a non-identity
    involution can still fix values. -/
theorem swap01_boundary :
    ¬ (∀ i, swap01 i = i) ∧ ¬ Blind swap01 ∧
    ¬ Idempotent swap01 ∧ swap01 2 = 2 := by
  refine ⟨?_, ?_, ?_, rfl⟩
  · intro h
    have heq : (1 : Nat) = 0 := h 0
    omega
  · exact not_blind_of_involution swap01_involution
  · intro h
    have heq : (0 : Nat) = 1 := h 0
    omega

/- (3c) pairSwap is an involution: an even i goes to the
    odd i + 1 and back; an odd i goes to the even i - 1
    and back. -/
theorem pairSwap_involution : Involution pairSwap := by
  intro i
  unfold pairSwap
  by_cases h : i % 2 = 0
  · rw [if_pos h]
    have h2 : ¬ (i + 1) % 2 = 0 := by omega
    rw [if_neg h2]
    omega
  · rw [if_neg h]
    have h2 : (i - 1) % 2 = 0 := by omega
    rw [if_pos h2]
    omega

/- (3d) pairSwap has no fixed point: even i moves up,
    odd i moves down. Fixed points are not forced. -/
theorem pairSwap_no_fixed : ∀ i, pairSwap i ≠ i := by
  intro i h
  unfold pairSwap at h
  by_cases he : i % 2 = 0
  · rw [if_pos he] at h
    omega
  · rw [if_neg he] at h
    omega

/- (4a) Successor is injective, not surjective and not an
    involution: injectivity alone does not suffice. -/
theorem succ_boundary :
    InjectiveNat (fun i => i + 1) ∧
    ¬ SurjectiveNat (fun i => i + 1) ∧
    ¬ Involution (fun i => i + 1) := by
  refine ⟨?_, ?_, ?_⟩
  · intro a b h
    have h' : a + 1 = b + 1 := h
    omega
  · intro h
    cases h 0 with
    | intro i hi =>
      have hi' : i + 1 = 0 := hi
      omega
  · intro h
    have heq : (2 : Nat) = 0 := h 0
    omega

/- (4b) Predecessor is surjective, not injective and not
    an involution: surjectivity alone does not suffice. -/
theorem pred_boundary :
    SurjectiveNat (fun i => i - 1) ∧
    ¬ InjectiveNat (fun i => i - 1) ∧
    ¬ Involution (fun i => i - 1) := by
  refine ⟨?_, ?_, ?_⟩
  · intro y
    exact ⟨y + 1, by show y + 1 - 1 = y; omega⟩
  · intro h
    have heq : (0 : Nat) = 1 := h 0 1 rfl
    omega
  · intro h
    have heq : (0 : Nat) = 1 := h 1
    omega

/- (4c) A constant map is blind and not an involution:
    blindness does not imply involution, matching (1c). -/
theorem const_boundary (c : Nat) :
    Blind (fun _i => c) ∧ ¬ Involution (fun _i => c) := by
  refine ⟨fun _i _j => rfl, ?_⟩
  intro h
  have h0 : c = 0 := h 0
  have h1 : c = 1 := h 1
  omega

/- Full boundary packaged: an involution is injective,
    surjective, not blind, not bounded and period-two;
    adding idempotence or monotonicity collapses it to
    the identity; swap01 and pairSwap show fixed points
    are neither forbidden nor forced; and successor,
    predecessor and constant maps show injectivity,
    surjectivity and blindness alone do not suffice. -/
theorem involution_boundary :
    (∀ f : Nat -> Nat, Involution f ->
      InjectiveNat f ∧ SurjectiveNat f ∧ ¬ Blind f ∧
      ¬ Bounded f ∧ ∀ i, f (f (f i)) = f i) ∧
    (∀ f : Nat -> Nat, Involution f -> Idempotent f ->
      ∀ i, f i = i) ∧
    (∀ f : Nat -> Nat, Involution f -> MonotoneNat f ->
      ∀ i, f i = i) ∧
    (Involution swap01 ∧ ¬ (∀ i, swap01 i = i) ∧
      ¬ Idempotent swap01 ∧ swap01 2 = 2) ∧
    (Involution pairSwap ∧ ∀ i, pairSwap i ≠ i) ∧
    (InjectiveNat (fun i => i + 1) ∧
      ¬ Involution (fun i => i + 1)) ∧
    (SurjectiveNat (fun i => i - 1) ∧
      ¬ Involution (fun i => i - 1)) ∧
    (∀ c : Nat, Blind (fun _i => c) ∧
      ¬ Involution (fun _i => c)) :=
  ⟨fun _f hf => ⟨injective_of_involution hf,
      surjective_of_involution hf,
      not_blind_of_involution hf,
      not_bounded_of_involution hf,
      period_two hf⟩,
   fun _f hf hid => identity_of_involution_idempotent hf hid,
   fun _f hf hm => identity_of_involution_monotone hf hm,
   ⟨swap01_involution, swap01_boundary.1,
     swap01_boundary.2.2.1, swap01_boundary.2.2.2⟩,
   ⟨pairSwap_involution, pairSwap_no_fixed⟩,
   ⟨succ_boundary.1, succ_boundary.2.2⟩,
   ⟨pred_boundary.1, pred_boundary.2.2⟩,
   const_boundary⟩

#check @injective_of_involution
#check @surjective_of_involution
#check @not_blind_of_involution
#check @not_bounded_of_involution
#check @period_two
#check @identity_of_involution_idempotent
#check @identity_of_involution_monotone
#check @swap01_involution
#check @pairSwap_involution
#check @pairSwap_no_fixed
#check @involution_boundary

end Th19Involution
