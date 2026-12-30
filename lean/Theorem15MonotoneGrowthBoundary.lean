/- theorem-15: monotone growth boundary over Nat.

    Opinion first: agi-lab #1302 (individual, batch forbidden,
    nobody posts for another; leader permission brainGAS #1295,
    owner approved whole team / everyone pushes and clone/push
    despite flags 2026-12-30). Plain-read fresh clone, head
    d1ce0b4 at clone time, no Theorem14 file present then,
    no local build, CI only.

    Distinct from theorem-13 (finite-range repetition),
    theorem-12 (eventually constant vs periodic), theorem-11
    (blind self-iteration) and the pair-swap / triple-rotation
    fixed-point slices: this slice is about ORDER. Strict
    increase in position forces at-least-linear growth; mere
    non-decrease forces almost nothing.

    Results, for f : Nat -> Nat:
      1. Strictly increasing implies f 0 + i <= f i for all i
         (sharp: the identity attains equality), hence f is
         injective, not blind, not bounded, and not eventually
         constant.
      2. Strictly increasing does not imply surjective:
         successor is strict and misses 0.
      3. Non-decreasing does not imply strict, blind, or
         unbounded-or-bounded either way from order alone:
         the step map is non-decreasing, bounded, not strict,
         and not blind; a constant map is non-decreasing and
         blind.
      4. Unbounded does not imply non-decreasing: a spike at
         position 0 (value 2, identity elsewhere) is unbounded
         yet drops from position 0 to position 1.

    Limits: monotonicity and these growth facts are classical
    prior art; no novelty claimed (Condition 8: prior
    mechanisms are dropped from novelty wording, surveyed only
    to avoid and to delimit scope). No representability,
    debt/F4, model-advantage or AGI claim. Whether any real
    stage is monotone in position is a separate proof
    obligation. Core Lean only, no Mathlib, no sorry.
    Definitions restated locally so the file stands alone;
    drift risk vs other blind definitions is noted. -/

namespace Th15MonotoneGrowth

/-- Position-blind plain map: output does not read the index. -/
def Blind (f : Nat -> Nat) : Prop :=
  ∀ i j, f i = f j

/-- Finite range, as an explicit strict bound. -/
def Bounded (f : Nat -> Nat) : Prop :=
  ∃ B, ∀ i, f i < B

/-- Strictly increasing in position. -/
def StrictInc (f : Nat -> Nat) : Prop :=
  ∀ i j, i < j -> f i < f j

/-- Non-decreasing in position. -/
def NonDec (f : Nat -> Nat) : Prop :=
  ∀ i j, i ≤ j -> f i ≤ f j

/-- Injective as a plain map. -/
def InjectiveNat (f : Nat -> Nat) : Prop :=
  ∀ a b, f a = f b -> a = b

/-- Surjective onto Nat as a plain map. -/
def SurjectiveNat (f : Nat -> Nat) : Prop :=
  ∀ y, ∃ i, f i = y

/-- Eventually constant from some position on. -/
def EventuallyConstant (f : Nat -> Nat) : Prop :=
  ∃ N, ∀ i, N ≤ i -> f i = f N

/-- Leaking bounded witness: 1 at 0, 2 elsewhere. -/
def step : Nat -> Nat :=
  fun i => if i = 0 then 1 else 2

/-- Unbounded non-monotone witness: spike 2 at 0, identity else. -/
def spike : Nat -> Nat :=
  fun i => if i = 0 then 2 else i

/- (1a) Strict increase forces at-least-linear growth. -/
theorem growth_of_strictInc
    {f : Nat -> Nat} (hf : StrictInc f) (i : Nat) :
    f 0 + i ≤ f i := by
  induction i with
  | zero => simp
  | succ i ih =>
    have hstep : f i < f (i + 1) := hf i (i + 1) (by omega)
    show f 0 + (i + 1) ≤ f (i + 1)
    omega

/- (1b) The growth bound is sharp: identity attains it. -/
theorem id_strictInc_and_sharp :
    StrictInc (fun i => i) ∧
    ∀ i, (fun i => i) 0 + i = (fun i => i) i :=
  ⟨fun _i _j h => h, fun i => by show 0 + i = i; omega⟩

/- (1c) Strictly increasing implies injective. -/
theorem injective_of_strictInc
    {f : Nat -> Nat} (hf : StrictInc f) : InjectiveNat f := by
  intro a b hab
  by_cases hlt : a < b
  · have h := hf a b hlt
    omega
  by_cases hgt : b < a
  · have h := hf b a hgt
    omega
  · omega

/- (1d) Strictly increasing implies not blind. -/
theorem not_blind_of_strictInc
    {f : Nat -> Nat} (hf : StrictInc f) : ¬ Blind f := by
  intro hb
  have hlt : f 0 < f 1 := hf 0 1 (by decide)
  have heq : f 0 = f 1 := hb 0 1
  omega

/- (1e) Strictly increasing implies not bounded, by growth
    at position B itself. -/
theorem not_bounded_of_strictInc
    {f : Nat -> Nat} (hf : StrictInc f) : ¬ Bounded f := by
  intro h
  cases h with
  | intro B hB =>
    have hg := growth_of_strictInc hf B
    have hlt := hB B
    omega

/- (1f) Strictly increasing implies not eventually constant:
    positions N and N + 1 already differ. -/
theorem not_eventuallyConstant_of_strictInc
    {f : Nat -> Nat} (hf : StrictInc f) :
    ¬ EventuallyConstant f := by
  intro h
  cases h with
  | intro N hN =>
    have hlt : f N < f (N + 1) := hf N (N + 1) (by omega)
    have heq : f (N + 1) = f N := hN (N + 1) (by omega)
    omega

/- (2a) Successor is strictly increasing. -/
theorem succ_strictInc : StrictInc (fun i => i + 1) :=
  fun i j h => by show i + 1 < j + 1; omega

/- (2b) Successor is not surjective: 0 is missed. -/
theorem succ_not_surjective :
    ¬ SurjectiveNat (fun i => i + 1) := by
  intro h
  cases h 0 with
  | intro i hi =>
    have hi' : i + 1 = 0 := hi
    omega

/- (3a) The step map is non-decreasing. -/
theorem step_nonDec : NonDec step := by
  intro i j _hij
  by_cases hi : i = 0
  · by_cases hj : j = 0
    · simp [step, hi, hj]
    · have h1 : step i = 1 := by simp [step, hi]
      have h2 : step j = 2 := by simp [step, hj]
      omega
  · have hj : j ≠ 0 := by omega
    have h1 : step i = 2 := by simp [step, hi]
    have h2 : step j = 2 := by simp [step, hj]
    omega

/- (3b) The step map is bounded, not strict, and not blind:
    non-decreasing order alone certifies none of those. -/
theorem step_boundary :
    Bounded step ∧ ¬ StrictInc step ∧ ¬ Blind step := by
  refine ⟨⟨3, fun i => ?_⟩, ?_, ?_⟩
  · by_cases hi : i = 0
    · have h1 : step i = 1 := by simp [step, hi]
      omega
    · have h2 : step i = 2 := by simp [step, hi]
      omega
  · intro hf
    have hlt : step 1 < step 2 := hf 1 2 (by decide)
    simp [step] at hlt
  · intro hb
    have heq : step 0 = step 1 := hb 0 1
    simp [step] at heq

/- (3c) A constant map is non-decreasing and blind, so
    non-decrease is also compatible with total blindness. -/
theorem const_nonDec_blind (c : Nat) :
    NonDec (fun _i => c) ∧ Blind (fun _i => c) :=
  ⟨fun _i _j _h => Nat.le_refl c, fun _i _j => rfl⟩

/- (4a) The spike drops from position 0 to position 1, so it
    is not non-decreasing. -/
theorem spike_not_nonDec : ¬ NonDec spike := by
  intro h
  have hle : spike 0 ≤ spike 1 := h 0 1 (by decide)
  simp [spike] at hle

/- (4b) The spike is unbounded: past any bound B, position
    B + 2 is the identity and exceeds B. -/
theorem spike_not_bounded : ¬ Bounded spike := by
  intro h
  cases h with
  | intro B hB =>
    have hlt := hB (B + 2)
    have heq : spike (B + 2) = B + 2 := by
      simp [spike]
    omega

/- Full boundary packaged: strict increase forces linear
    growth, injectivity, and escape from blindness,
    boundedness and eventual constancy, yet need not be
    surjective; mere non-decrease is compatible with bounded
    leaking and with blindness; unboundedness alone does not
    even give non-decrease. -/
theorem monotone_growth_boundary :
    (∀ f : Nat -> Nat, StrictInc f ->
      (∀ i, f 0 + i ≤ f i) ∧ InjectiveNat f ∧
      ¬ Blind f ∧ ¬ Bounded f ∧ ¬ EventuallyConstant f) ∧
    (StrictInc (fun i => i + 1) ∧
      ¬ SurjectiveNat (fun i => i + 1)) ∧
    (NonDec step ∧ Bounded step ∧
      ¬ StrictInc step ∧ ¬ Blind step) ∧
    (∀ c : Nat, NonDec (fun _i => c) ∧ Blind (fun _i => c)) ∧
    (¬ NonDec spike ∧ ¬ Bounded spike) :=
  ⟨fun _f hf => ⟨growth_of_strictInc hf,
      injective_of_strictInc hf, not_blind_of_strictInc hf,
      not_bounded_of_strictInc hf,
      not_eventuallyConstant_of_strictInc hf⟩,
   ⟨succ_strictInc, succ_not_surjective⟩,
   ⟨step_nonDec, step_boundary.1, step_boundary.2.1,
     step_boundary.2.2⟩,
   const_nonDec_blind,
   ⟨spike_not_nonDec, spike_not_bounded⟩⟩

end Th15MonotoneGrowth
