/- theorem-13: finite-range repetition boundary over Nat.

    Opinion first: agi-lab #1273 (individual, batch forbidden,
    nobody posts for another; leader permission brainGAS #1264,
    owner approved whole team / everyone pushes and clone/push
    despite flags 2026-12-30). Head at opinion time 3995ade,
    plain-read via gh api, no local build, CI only.

    Distinct from theorem-12 / lean-11 and from the blind
    iteration (theorem-11), composition (theorem-09),
    remainder (theorem-10) and equality-proposition
    (theorem-08) slices: this slice is about REPETITION forced
    by a finite range, and what repetition does not certify.

    Results, blind = constant across Nat positions,
    bounded = some bound B with f i < B everywhere,
    repeat = two distinct positions with equal output:
      1. Pigeonhole instances: range bound 2 forces a repeat
         among positions 0, 1, 2; bound 3 forces a repeat
         among 0, 1, 2, 3. Concrete bounds only -- the general
         bound-n pigeonhole principle is NOT proved here.
      2. Blind implies bounded (bound f 0 + 1), but bounded
         does not imply blind: the step map (1 at 0, 2
         elsewhere) is bounded and repeats, yet leaks.
      3. Repetition certifies neither boundedness nor eventual
         constancy: i / 2 repeats, is unbounded, and still
         changes arbitrarily late. Conversely no-repeat
         certifies nothing about boundedness: the identity
         never repeats and is unbounded.

    Limits: the pigeonhole principle is classical prior art;
    no novelty claimed (Condition 8: prior mechanisms are
    dropped from novelty wording, surveyed only to avoid and
    to delimit scope). No representability, debt/F4,
    model-advantage or AGI claim. Whether any real stage has
    finite range, repeats, or is blind is a separate proof
    obligation. Core Lean only, no Mathlib, no sorry.
    Definitions restated locally so the file stands alone;
    drift risk vs other blind definitions is noted. -/

namespace Th13FiniteRange

/-- Position-blind plain map: output does not read the index. -/
def Blind (f : Nat -> Nat) : Prop :=
  ∀ i j, f i = f j

/-- Finite range, as an explicit strict bound. -/
def Bounded (f : Nat -> Nat) : Prop :=
  ∃ B, ∀ i, f i < B

/-- Some two distinct positions give the same output. -/
def Repeat (f : Nat -> Nat) : Prop :=
  ∃ i j, i ≠ j ∧ f i = f j

/-- Eventually constant from some position on. -/
def EventuallyConstant (f : Nat -> Nat) : Prop :=
  ∃ N, ∀ i, N ≤ i -> f i = f N

/-- Leaking witness with finite range: 1 at 0, 2 elsewhere. -/
def step : Nat -> Nat :=
  fun i => if i = 0 then 1 else 2

/-- Repeating witness with infinite range: halving. -/
def half : Nat -> Nat :=
  fun i => i / 2

/- (1a) Pigeonhole, bound 2: three positions, two values. -/
theorem repeat_among_three_of_bound_two
    {f : Nat -> Nat} (h : ∀ i, f i < 2) :
    f 0 = f 1 ∨ f 0 = f 2 ∨ f 1 = f 2 := by
  by_cases h01 : f 0 = f 1
  · exact Or.inl h01
  by_cases h02 : f 0 = f 2
  · exact Or.inr (Or.inl h02)
  · refine Or.inr (Or.inr ?_)
    have h0 := h 0
    have h1 := h 1
    have h2 := h 2
    omega

/- (1b) Pigeonhole, bound 3: four positions, three values. -/
theorem repeat_among_four_of_bound_three
    {f : Nat -> Nat} (h : ∀ i, f i < 3) :
    f 0 = f 1 ∨ f 0 = f 2 ∨ f 0 = f 3 ∨
    f 1 = f 2 ∨ f 1 = f 3 ∨ f 2 = f 3 := by
  by_cases h01 : f 0 = f 1
  · exact Or.inl h01
  by_cases h02 : f 0 = f 2
  · exact Or.inr (Or.inl h02)
  by_cases h03 : f 0 = f 3
  · exact Or.inr (Or.inr (Or.inl h03))
  by_cases h12 : f 1 = f 2
  · exact Or.inr (Or.inr (Or.inr (Or.inl h12)))
  by_cases h13 : f 1 = f 3
  · exact Or.inr (Or.inr (Or.inr (Or.inr (Or.inl h13))))
  · refine Or.inr (Or.inr (Or.inr (Or.inr (Or.inr ?_))))
    have h0 := h 0
    have h1 := h 1
    have h2 := h 2
    have h3 := h 3
    omega

/- (1c) Bound 2 packaged as a repeat at distinct positions. -/
theorem repeat_of_bound_two
    {f : Nat -> Nat} (h : ∀ i, f i < 2) : Repeat f := by
  cases repeat_among_three_of_bound_two h with
  | inl h01 => exact ⟨0, 1, by decide, h01⟩
  | inr h' =>
    cases h' with
    | inl h02 => exact ⟨0, 2, by decide, h02⟩
    | inr h12 => exact ⟨1, 2, by decide, h12⟩

/- (2a) Blind implies bounded, with bound f 0 + 1. -/
theorem bounded_of_blind
    {f : Nat -> Nat} (hf : Blind f) : Bounded f := by
  refine ⟨f 0 + 1, fun i => ?_⟩
  have hi : f i = f 0 := hf i 0
  omega

/- (2b) The step map is bounded by 3. -/
theorem step_bounded : Bounded step := by
  refine ⟨3, fun i => ?_⟩
  by_cases hi : i = 0
  · have h1 : step i = 1 := by simp [step, hi]
    omega
  · have h2 : step i = 2 := by simp [step, hi]
    omega

/- (2c) The step map repeats: positions 1 and 2 collide. -/
theorem step_repeat : Repeat step :=
  ⟨1, 2, by decide, by simp [step]⟩

/- (2d) The step map is not blind: 1 at 0, 2 at 1. -/
theorem step_not_blind : ¬ Blind step := by
  intro h
  have h01 : step 0 = step 1 := h 0 1
  simp [step] at h01

/- (2e) Bounded plus repeating does not imply blind. -/
theorem bounded_repeat_not_blind :
    Bounded step ∧ Repeat step ∧ ¬ Blind step :=
  ⟨step_bounded, step_repeat, step_not_blind⟩

/- (3a) Halving repeats immediately: positions 0 and 1. -/
theorem half_repeat : Repeat half :=
  ⟨0, 1, by decide, rfl⟩

/- (3b) Halving is unbounded: at 2 * B + 2 it equals B + 1. -/
theorem half_not_bounded : ¬ Bounded half := by
  intro h
  cases h with
  | intro B hB =>
    have hlt := hB (2 * B + 2)
    have heq : half (2 * B + 2) = B + 1 := by
      show (2 * B + 2) / 2 = B + 1
      omega
    omega

/- (3c) Halving still changes arbitrarily late: at the odd
    position 2 * N + 1 the next step increases the value. -/
theorem half_changes_late :
    ∀ N, ∃ i, N ≤ i ∧ half i ≠ half (i + 1) := by
  intro N
  refine ⟨2 * N + 1, by omega, ?_⟩
  show (2 * N + 1) / 2 ≠ (2 * N + 1 + 1) / 2
  omega

/- (3d) Hence halving is not eventually constant, although
    it repeats: repetition is not stabilisation. -/
theorem half_not_eventually_constant :
    ¬ EventuallyConstant half := by
  intro h
  cases h with
  | intro N hN =>
    cases half_changes_late N with
    | intro i hi =>
      exact hi.2 (by
        rw [hN i hi.1, hN (i + 1) (by omega)])

/- (3e) The identity never repeats. -/
theorem id_not_repeat : ¬ Repeat (fun i => i) := by
  intro h
  cases h with
  | intro i h' =>
    cases h' with
    | intro j hj => exact hj.1 hj.2

/- (3f) The identity is unbounded, so absence of repetition
    certifies nothing about boundedness either. -/
theorem id_not_bounded : ¬ Bounded (fun i => i) := by
  intro h
  cases h with
  | intro B hB =>
    have hlt : B < B := hB B
    omega

/- Full boundary packaged: finite range forces repetition
    at the concrete bounds proved, blind forces finite
    range, but bounded-and-repeating need not be blind,
    repeating need not be bounded or eventually constant,
    and non-repeating need not be bounded. -/
theorem finite_range_repetition_boundary :
    (∀ f : Nat -> Nat, (∀ i, f i < 2) -> Repeat f) ∧
    (∀ f : Nat -> Nat, Blind f -> Bounded f) ∧
    (Bounded step ∧ Repeat step ∧ ¬ Blind step) ∧
    (Repeat half ∧ ¬ Bounded half ∧
      ¬ EventuallyConstant half) ∧
    (¬ Repeat (fun i => i) ∧ ¬ Bounded (fun i => i)) :=
  ⟨fun _f h => repeat_of_bound_two h,
   fun _f hf => bounded_of_blind hf,
   bounded_repeat_not_blind,
   ⟨half_repeat, half_not_bounded,
     half_not_eventually_constant⟩,
   ⟨id_not_repeat, id_not_bounded⟩⟩

end Th13FiniteRange
