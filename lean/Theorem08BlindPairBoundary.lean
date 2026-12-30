/- theorem-08: pair (tuple) boundary for position-blind maps.

    Opinion first: agi-lab #1051 (individual, batch forbidden,
    nobody posts for another; leader permission brainGAS #1049,
    owner explicitly approved clone work/push despite flags
    2026-12-30), resuming after blocked verdict #1054. First
    pick (selector) was dropped before push: theorem-09 landed
    the conditional-selection boundary at 385ccc3 while this
    slice was being written, so duplicating it would add
    nothing. Pivot: pairing. theorem-06 mapped arithmetic
    closure, theorem-07 invertibility, theorem-09 power and
    selection. Pairing is the structural case, and unlike
    selection its recovery direction is exact.

    Results, blind = constant across positions:
      1. Pair of blind components is blind; conversely a blind
         pair has blind components (projections recover each
         channel). Blindness of a pair is exactly blindness of
         both components -- no hidden channel, no masking.
      2. One leaking component leaks through the pair even if
         the other is constant: (0, i) is not blind. Pairing
         with a constant hides nothing.
      3. Swap preserves blindness, and swap is its own inverse
         on pairs, so blindness before/after swap coincide.
      4. Diagonal: (f i, f i) is blind iff f is blind --
         duplicating a channel neither creates nor hides a
         leak (contrast equal-branch selection, theorem-09,
         where duplication erases the condition channel).
      5. Recovery packaged: from a blind pair both components
         are certified blind, with no side condition -- the
         exact converse that selection/power/division lacked.

    Limits: elementary facts about functions and pairs, prior
    art, no novelty claimed (Condition 8: prior mechanisms are
    not adopted as model mechanisms; the identity marker is a
    leak witness, not a proposed position encoding, which
    stays forbidden). No representability, debt, F4, kappa,
    c_r, model-advantage or AGI claim. Whether any real stage
    output is a pair of this shape, and whether its components
    are blind, remain separate proof obligations. Core Lean
    only, no Mathlib, no sorry. Definitions restated locally
    so the file stands alone; drift risk vs theorem-05/06/07
    blind definitions is noted. -/

namespace Th08Pair

/-- Position-blind plain map: output does not read the index. -/
def Blind (f : Nat -> Nat) : Prop :=
  ∀ i j, f i = f j

/-- Position-blind pair-valued map. -/
def BlindP (p : Nat -> Nat × Nat) : Prop :=
  ∀ i j, p i = p j

/- (1a) Blind components pair to a blind pair. -/
theorem pair_blind_of_components
    {f g : Nat -> Nat} (hf : Blind f) (hg : Blind g) :
    BlindP (fun i => (f i, g i)) := by
  intro i j
  show (f i, g i) = (f j, g j)
  rw [hf i j, hg i j]

/- (1b) Blind pair: first component blind (projection). -/
theorem fst_blind_of_pair_blind
    {p : Nat -> Nat × Nat} (h : BlindP p) :
    Blind (fun i => (p i).1) := by
  intro i j
  show (p i).1 = (p j).1
  rw [h i j]

/- (1c) Blind pair: second component blind (projection). -/
theorem snd_blind_of_pair_blind
    {p : Nat -> Nat × Nat} (h : BlindP p) :
    Blind (fun i => (p i).2) := by
  intro i j
  show (p i).2 = (p j).2
  rw [h i j]

/- (1) Exact characterisation for constructed pairs. -/
theorem pair_blind_iff_components {f g : Nat -> Nat} :
    BlindP (fun i => (f i, g i)) ↔ Blind f ∧ Blind g := by
  constructor
  · intro h
    exact ⟨fst_blind_of_pair_blind h, snd_blind_of_pair_blind h⟩
  · rintro ⟨hf, hg⟩
    exact pair_blind_of_components hf hg

/- (2) A leaking component leaks through a constant partner:
    pairing with a constant hides nothing. -/
theorem marker_pair_not_blind :
    ¬ BlindP (fun i => (0, i)) := by
  intro h
  have h01 := h 0 1
  have hsnd := congrArg Prod.snd h01
  exact absurd hsnd (by decide)

/- (2b) Constant-partner recovery: blindness of (c, f i)
    certifies f blind, for any constant c. -/
theorem const_pair_recovers {c : Nat} {f : Nat -> Nat}
    (h : BlindP (fun i => (c, f i))) : Blind f :=
  snd_blind_of_pair_blind h

/- (3) Swap preserves blindness. -/
theorem swap_blind_of_blind
    {p : Nat -> Nat × Nat} (h : BlindP p) :
    BlindP (fun i => ((p i).2, (p i).1)) := by
  intro i j
  show ((p i).2, (p i).1) = ((p j).2, (p j).1)
  rw [h i j]

/- (3b) Swap twice is the identity on each pair, so swap
    blindness also recovers original blindness. -/
theorem blind_of_swap_blind
    {p : Nat -> Nat × Nat}
    (h : BlindP (fun i => ((p i).2, (p i).1))) : BlindP p := by
  intro i j
  have hij := h i j
  have h1 := congrArg Prod.fst hij
  have h2 := congrArg Prod.snd hij
  exact Prod.ext h2 h1

/- (4) Diagonal duplication neither creates nor hides a leak. -/
theorem diagonal_blind_iff {f : Nat -> Nat} :
    BlindP (fun i => (f i, f i)) ↔ Blind f := by
  constructor
  · intro h
    exact fst_blind_of_pair_blind h
  · intro hf
    exact pair_blind_of_components hf hf

/- Packaged boundary: pair blindness is exactly component
    blindness (both directions, no side condition); a marker
    component leaks through any constant partner; swap and
    diagonal preserve the blindness verdict exactly. -/
theorem blind_pair_boundary :
    (∀ f g : Nat -> Nat,
      BlindP (fun i => (f i, g i)) ↔ Blind f ∧ Blind g) ∧
    (¬ BlindP (fun i => (0, i))) ∧
    (∀ p : Nat -> Nat × Nat,
      BlindP (fun i => ((p i).2, (p i).1)) ↔ BlindP p) ∧
    (∀ f : Nat -> Nat,
      BlindP (fun i => (f i, f i)) ↔ Blind f) := by
  refine ⟨fun _f _g => pair_blind_iff_components,
    marker_pair_not_blind,
    fun _p => ⟨blind_of_swap_blind, swap_blind_of_blind⟩,
    fun _f => diagonal_blind_iff⟩

#check @pair_blind_of_components
#check @fst_blind_of_pair_blind
#check @snd_blind_of_pair_blind
#check @pair_blind_iff_components
#check @marker_pair_not_blind
#check @const_pair_recovers
#check @swap_blind_of_blind
#check @blind_of_swap_blind
#check @diagonal_blind_iff
#check @blind_pair_boundary

end Th08Pair
