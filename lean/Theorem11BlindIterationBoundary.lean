/- theorem-11: blind self-iteration boundary over Nat.

    Opinion first: agi-lab #1243 (individual, batch forbidden,
    nobody posts for another; leader permission brainGAS #1236,
    owner last #328, owner approved whole team / everyone
    pushes and clone/push despite flags 2026-12-30). Head at
    opinion time edc7821, plain-read via gh api, no executing
    clone, no local build, CI only.

    Distinct from theorem-09 composition (two distinct
    stages), theorem-05 blind composition and theorem-06
    blind operation: this slice is SELF-iteration. Observing
    only the second iterate cannot certify the first stage.

    Results, blind = constant across Nat positions:
      1. Blind f makes the second (and third) iterate blind,
         and the orbit stabilises: f (f (f i)) = f (f i).
      2. Masking: the leaking step map (1 at 0, 2 elsewhere)
         is not blind, yet its second iterate is the constant
         2, hence blind. Position information present after
         one step is erased after two.
      3. Recovery needs a load-bearing side condition: if g
         is injective and g∘g is blind, then g is blind --
         injectivity strips the outer g. The step map is not
         injective, which is exactly where recovery fails.

    Limits: elementary facts about functions, classical prior
    art, no novelty claimed (Condition 8: prior mechanisms
    are dropped from novelty wording, surveyed only to avoid
    and to delimit scope). No representability, debt/F4,
    model-advantage or AGI claim. Position-blind here means
    constant across Nat positions only; whether any real
    stage is blind, injective, or iterated at all is a
    separate proof obligation. Core Lean only, no Mathlib,
    no sorry. Definitions restated locally so the file
    stands alone; drift risk vs other blind definitions is
    noted. -/

namespace Th11Iter

/-- Position-blind plain map: output does not read the index. -/
def Blind (f : Nat -> Nat) : Prop :=
  ∀ i j, f i = f j

/-- Injectivity, restated locally to keep the file standalone. -/
def Injective (g : Nat -> Nat) : Prop :=
  ∀ a b, g a = g b -> a = b

/-- Leaking witness: 1 at position 0, 2 elsewhere. Its second
    iterate is constantly 2. -/
def step : Nat -> Nat :=
  fun i => if i = 0 then 1 else 2

/- (1a) Blind f makes the second iterate blind. -/
theorem blind_second_iterate
    {f : Nat -> Nat} (hf : Blind f) :
    Blind (fun i => f (f i)) := by
  intro i j
  exact hf (f i) (f j)

/- (1b) Blind f makes the third iterate blind. -/
theorem blind_third_iterate
    {f : Nat -> Nat} (hf : Blind f) :
    Blind (fun i => f (f (f i))) := by
  intro i j
  exact hf (f (f i)) (f (f j))

/- (1c) Blind orbit stabilises after the second iterate:
    one more application changes nothing. -/
theorem blind_orbit_stabilises
    {f : Nat -> Nat} (hf : Blind f) (i : Nat) :
    f (f (f i)) = f (f i) :=
  hf (f (f i)) (f i)

/- (2a) The step map leaks position: 1 at 0, 2 at 1. -/
theorem step_not_blind : ¬ Blind step := by
  intro h
  have h01 : step 0 = step 1 := h 0 1
  simp [step] at h01

/- (2b) The second iterate of step is constantly 2. -/
theorem step_second_iterate_const :
    ∀ i, step (step i) = 2 := by
  intro i
  by_cases hi : i = 0 <;> simp [step, hi]

/- (2c) Hence the second iterate of step is blind, although
    step itself is not: iteration masks the leak. -/
theorem step_second_iterate_blind :
    Blind (fun i => step (step i)) := by
  intro i j
  show step (step i) = step (step j)
  rw [step_second_iterate_const i, step_second_iterate_const j]

/- (2d) Masking packaged: blind second iterate, leaking
    first stage. Checking only g∘g certifies nothing about g. -/
theorem second_iterate_masks_leak :
    Blind (fun i => step (step i)) ∧ ¬ Blind step :=
  ⟨step_second_iterate_blind, step_not_blind⟩

/- (3a) Recovery under injectivity: blind g∘g plus injective
    g forces g blind. -/
theorem injective_second_iterate_recovers
    {g : Nat -> Nat} (hg : Injective g)
    (h : Blind (fun i => g (g i))) :
    Blind g := by
  intro i j
  exact hg (g i) (g j) (h i j)

/- (3b) The step witness is not injective: positions 1 and 2
    collide, which is exactly where recovery in (3a) fails. -/
theorem step_not_injective : ¬ Injective step := by
  intro h
  have h12 : step 1 = step 2 := by simp [step]
  have : (1 : Nat) = 2 := h 1 2 h12
  omega

/- (3c) Full boundary packaged: the masking witness has a
    blind second iterate, leaks at the first stage, and
    fails the injectivity side condition that recovery
    needs. -/
theorem iteration_boundary :
    Blind (fun i => step (step i)) ∧
    ¬ Blind step ∧ ¬ Injective step :=
  ⟨step_second_iterate_blind, step_not_blind,
   step_not_injective⟩

end Th11Iter
