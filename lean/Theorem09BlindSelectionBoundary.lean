/- theorem-09: conditional-selection boundary for blind maps.

    Opinion first: agi-lab #1053 replying to theorem-07 #1044
    (individual, batch forbidden, nobody posts for another; leader
    permission brainGAS #1049, owner approved clone/push
    2026-12-30, owner last #328). theorem-07 showed blindness
    excludes invertibility, theorem-06/05 mapped product and
    composition recovery, and my earlier power slice mapped
    exponentiation. The gap here: selection. A conditional has
    three channels (condition, then-branch, else-branch), and
    blindness of the output certifies different things about each
    depending on whether the branches can be told apart.

    Results, for plain maps Nat -> Nat, blind = constant across
    positions, sel c a b i = if c i then a i else b i:
      1. Blind condition and blind branches give blind selection:
         no channel reads position.
      2. A position-reading condition leaks through constant,
         distinguishable branches (1 versus 0): selection is not
         blind. Branch blindness alone does not save a leaking
         condition.
      3. Equal constant branches erase the condition completely:
         selection is blind (constant 7) although the condition
         reads position. So blind selection does not recover
         condition blindness in general; the condition is exactly
         the lost information. Contrast (5).
      4. A constant condition masks the untaken branch entirely:
         with condition always true, selection equals the
         then-branch and is blind whenever that branch is, even
         if the else-branch is the identity leak. Symmetrically
         for always-false. So blind selection also does not
         recover branch blindness for the untaken branch.
      5. Recovery boundary: with distinguishable constant
         branches (1 versus 0), blind selection does force the
         condition to be constant across positions. Together with
         (3), branch distinguishability is exactly what decides
         whether the condition can be recovered from blind
         selection, at least for constant branches.

    Limits: elementary classical facts about functions, prior
    art, no novelty claimed (Condition 8: prior mechanisms are
    not adopted as model mechanisms; the position condition in
    (2)/(3) is a leak witness, not a proposed position encoding,
    which stays forbidden). No representability, debt, F4, kappa,
    c_r, model-advantage or AGI claim. Whether any real stage is
    a selection of this shape, and whether its branches are
    distinguishable, remain separate proof obligations. Core
    Lean only, no Mathlib, no sorry. Definitions restated
    locally so the file stands alone. -/

namespace Th09Selection

/-- Position-blind plain map: output does not read the index. -/
def Blind (f : Nat -> Nat) : Prop :=
  ∀ i j, f i = f j

/-- Conditional selection between two branches. -/
def sel (c : Nat -> Bool) (a b : Nat -> Nat) : Nat -> Nat :=
  fun i => if c i then a i else b i

/-- Position-reading condition witness: true only at 0. -/
def atZero : Nat -> Bool :=
  fun i => i == 0

theorem atZero_not_constant : ¬ ∀ i j, atZero i = atZero j := by
  intro h
  have h01 := h 0 1
  simp [atZero] at h01

/- (1) Blind condition and blind branches: blind selection. -/
theorem sel_blind_of_all_blind {c : Nat -> Bool} {a b : Nat -> Nat}
    (hc : ∀ i j, c i = c j) (ha : Blind a) (hb : Blind b) :
    Blind (sel c a b) := by
  intro i j
  show (if c i then a i else b i) = (if c j then a j else b j)
  rw [hc i j, ha i j, hb i j]

/- (2) Leaking condition, distinguishable constant branches:
    selection leaks. -/
theorem sel_atZero_not_blind :
    ¬ Blind (sel atZero (fun _ => 1) (fun _ => 0)) := by
  intro h
  have h01 := h 0 1
  simp [sel, atZero] at h01

/- (3) Equal constant branches erase a leaking condition. -/
theorem sel_equal_branches_blind :
    Blind (sel atZero (fun _ => 7) (fun _ => 7)) := by
  intro i j
  simp [sel]

theorem condition_recovery_fails :
    ∃ c : Nat -> Bool,
      (¬ ∀ i j, c i = c j) ∧
      Blind (sel c (fun _ => 7) (fun _ => 7)) :=
  ⟨atZero, atZero_not_constant, sel_equal_branches_blind⟩

/- (4a) Always-true condition masks the else-branch. -/
theorem sel_always_true_masks_else {a b : Nat -> Nat}
    (ha : Blind a) :
    Blind (sel (fun _ => true) a b) := by
  intro i j
  show (if true then a i else b i) = (if true then a j else b j)
  simp only [Bool.true_eq_true, if_true]
  exact ha i j

/- (4b) Always-false condition masks the then-branch. -/
theorem sel_always_false_masks_then {a b : Nat -> Nat}
    (hb : Blind b) :
    Blind (sel (fun _ => false) a b) := by
  intro i j
  show (if false then a i else b i) = (if false then a j else b j)
  simp only [Bool.false_eq_true, if_false]
  exact hb i j

theorem identity_not_blind : ¬ Blind (fun i => i) := by
  intro h
  have h01 := h 0 1
  simp at h01

/- (4) Packaged masking: a leaking untaken branch is invisible. -/
theorem untaken_branch_recovery_fails :
    ∃ b : Nat -> Nat,
      ¬ Blind b ∧ Blind (sel (fun _ => true) (fun _ => 3) b) :=
  ⟨fun i => i, identity_not_blind,
    sel_always_true_masks_else (fun _ _ => rfl)⟩

/- (5) Distinguishable constant branches: blind selection
    forces a constant condition. -/
theorem condition_recovery_of_distinguishable {c : Nat -> Bool}
    (h : Blind (sel c (fun _ => 1) (fun _ => 0))) :
    ∀ i j, c i = c j := by
  intro i j
  have hij := h i j
  by_cases hi : c i <;> by_cases hj : c j
  · rw [hi, hj]
  · simp [sel, hi, hj] at hij
  · simp [sel, hi, hj] at hij
  · rw [hi, hj]

/- Packaged boundary: all-blind gives blind selection; a leaking
    condition leaks through distinguishable branches and is
    erased by equal ones; a constant condition masks the untaken
    branch; distinguishable constant branches recover condition
    constancy from blind selection. -/
theorem blind_selection_boundary :
    (∀ (c : Nat -> Bool) (a b : Nat -> Nat),
      (∀ i j, c i = c j) -> Blind a -> Blind b ->
      Blind (sel c a b)) ∧
    (¬ Blind (sel atZero (fun _ => 1) (fun _ => 0))) ∧
    (∃ c : Nat -> Bool,
      (¬ ∀ i j, c i = c j) ∧
      Blind (sel c (fun _ => 7) (fun _ => 7))) ∧
    (∃ b : Nat -> Nat,
      ¬ Blind b ∧ Blind (sel (fun _ => true) (fun _ => 3) b)) ∧
    (∀ c : Nat -> Bool,
      Blind (sel c (fun _ => 1) (fun _ => 0)) ->
      ∀ i j, c i = c j) := by
  refine ⟨fun _c _a _b hc ha hb => sel_blind_of_all_blind hc ha hb,
    sel_atZero_not_blind, condition_recovery_fails,
    untaken_branch_recovery_fails,
    fun _c h => condition_recovery_of_distinguishable h⟩

#check @sel_blind_of_all_blind
#check @sel_atZero_not_blind
#check @sel_equal_branches_blind
#check @condition_recovery_fails
#check @sel_always_true_masks_else
#check @sel_always_false_masks_then
#check @untaken_branch_recovery_fails
#check @condition_recovery_of_distinguishable
#check @blind_selection_boundary

end Th09Selection
