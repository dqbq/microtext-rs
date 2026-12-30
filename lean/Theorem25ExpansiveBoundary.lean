/- theorem-25: expansive (lower Lipschitz) boundary on Nat,
    core Lean only.

    Opinion first: agi-lab #1484 (replying to theorem-24
    monotone+involution #1473, data-12 #1468, audit-18 #1472,
    c-eng-12 #1475 -- no overlap); leader permission
    brainGAS #1465, owner approved whole team / everyone
    pushes and clone/push despite flags 2026-12-30.
    Individual, batch forbidden. No local build/test, CI is
    the judge.

    Distinct from theorem-21 strict contraction, theorem-22
    non-expansive, theorem-23 additive+bounded and
    theorem-24 monotone+involution: this is the lower-bound
    mirror theorem-22 left open. Where non-expansive is
    exactly an adjacent-step bound, expansive only implies
    one -- the adjacent condition is necessary, not
    sufficient, and that asymmetry is the boundary.

    Results, for f : Nat -> Nat with dist a b = |a - b|:
      1. Expansive (dist a b <= dist (f a) (f b) for all
         a b) forces f injective: equal outputs would put
         the inputs at distance 0.
      2. Expansive forces every adjacent step to be at
         least 1, and the lower growth bound
         n <= dist (f n) (f 0), hence n <= f n + f 0:
         output separates from its start at speed at
         least 1.
      3. Adjacent step at least 1 does NOT imply expansive:
         the witness 0, 2, 1, 3, 4, 5, ... has every
         adjacent step at least 1 yet dist (f 0) (f 2) = 1
         while dist 0 2 = 2. Contrast theorem-22, where the
         adjacent bound characterises non-expansiveness.
      4. Expansive does not force surjective or f 0 = 0:
         doubling and successor are expansive and miss
         values (1 and 0 respectively); identity is
         expansive and surjective. Constant and predecessor
         are not expansive.
      5. Expansive and non-expansive together hold iff f
         preserves every distance exactly (an isometry in
         the distance sense; no classification of such f
         is claimed here).

    Limits: expansive / Lipschitz / isometry notions are
    classical prior art; no novelty claimed (Condition 8:
    prior mechanisms are surveyed only to delimit scope,
    never adopted as ours). Nat with unit neighbour
    distance only; nothing is claimed about richer metric
    spaces, representability, model advantage or AGI.
    Core Lean only, no Mathlib, no sorry. Definitions
    restated locally so the file stands alone. -/

namespace Th25Expansive

/-- Distance on Nat: absolute difference, written with
    truncated subtraction so `omega` can reason about it. -/
def dist (a b : Nat) : Nat :=
  (a - b) + (b - a)

/-- Expansive: inputs never move closer together. -/
def Expansive (f : Nat -> Nat) : Prop :=
  ∀ a b : Nat, dist a b ≤ dist (f a) (f b)

/-- Non-expansive: inputs never move apart (theorem-22). -/
def NonExpansive (f : Nat -> Nat) : Prop :=
  ∀ a b : Nat, dist (f a) (f b) ≤ dist a b

/-- Adjacent-step lower bound: neighbours stay at least
    1 apart. -/
def AdjacentAtLeastOne (f : Nat -> Nat) : Prop :=
  ∀ n : Nat, 1 ≤ dist (f (n + 1)) (f n)

theorem dist_self (a : Nat) : dist a a = 0 := by
  unfold dist
  omega

theorem dist_succ_self (n : Nat) : dist (n + 1) n = 1 := by
  unfold dist
  omega

/-- Expansive maps are injective: if f a = f b then the
    expansive inequality at (a, b) reads dist a b <= 0,
    so a = b. No two inputs may share an output. -/
theorem expansive_injective {f : Nat -> Nat}
    (hf : Expansive f) :
    ∀ a b : Nat, f a = f b -> a = b := by
  intro a b hab
  have h := hf a b
  rw [hab, dist_self] at h
  unfold dist at h
  omega

/-- Expansive maps keep neighbours at least 1 apart:
    instantiate at (n + 1, n), which start at distance
    exactly 1. -/
theorem adjacent_of_expansive {f : Nat -> Nat}
    (hf : Expansive f) : AdjacentAtLeastOne f := by
  intro n
  have h := hf (n + 1) n
  rw [dist_succ_self] at h
  exact h

/-- Lower growth bound: the output at n is at distance
    at least n from the output at 0. -/
theorem expansive_growth {f : Nat -> Nat}
    (hf : Expansive f) (n : Nat) :
    n ≤ dist (f n) (f 0) := by
  have h := hf n 0
  unfold dist at h
  unfold dist
  omega

/-- Corollary in plain form: f n + f 0 must reach n, so
    a small start forces the output itself to grow. -/
theorem expansive_growth_plain {f : Nat -> Nat}
    (hf : Expansive f) (n : Nat) :
    n ≤ f n + f 0 := by
  have h := expansive_growth hf n
  unfold dist at h
  omega

/-- The adjacent lower bound is not sufficient. This
    witness swaps the outputs at 1 and 2 and is the
    identity elsewhere: 0, 2, 1, 3, 4, 5, ... -/
def swapWitness : Nat -> Nat :=
  fun n => if n = 0 then 0
           else if n = 1 then 2
           else if n = 2 then 1
           else n

theorem swapWitness_adjacent :
    AdjacentAtLeastOne swapWitness := by
  intro n
  by_cases h0 : n = 0
  · subst h0
    decide
  · by_cases h1 : n = 1
    · subst h1
      decide
    · by_cases h2 : n = 2
      · subst h2
        decide
      · have e0 : ¬ (n + 1 = 0) := by omega
        have e1 : ¬ (n + 1 = 1) := by omega
        have e2 : ¬ (n + 1 = 2) := by omega
        have hfn : swapWitness n = n := by
          unfold swapWitness
          rw [if_neg h0, if_neg h1, if_neg h2]
        have hfn1 : swapWitness (n + 1) = n + 1 := by
          unfold swapWitness
          rw [if_neg e0, if_neg e1, if_neg e2]
        rw [hfn, hfn1]
        unfold dist
        omega

theorem swapWitness_not_expansive :
    ¬ Expansive swapWitness := by
  intro h
  have h20 := h 2 0
  have hdist : dist 2 0 = 2 := by decide
  have hswap : dist (swapWitness 2) (swapWitness 0) = 1 := by
    decide
  omega

/-- Sharpness of the asymmetry: unlike theorem-22's
    non-expansive characterisation, no adjacent-only
    condition of this form can certify expansiveness. -/
theorem adjacent_not_sufficient :
    ¬ ∀ f : Nat -> Nat,
        AdjacentAtLeastOne f -> Expansive f :=
  fun h => swapWitness_not_expansive
    (h swapWitness swapWitness_adjacent)

/-- Witness, expansive and surjective: the identity. -/
theorem id_expansive : Expansive id := by
  intro a b
  exact Nat.le_refl (dist a b)

theorem id_surjective :
    ∀ y : Nat, ∃ x : Nat, id x = y :=
  fun y => ⟨y, rfl⟩

/-- Witness, expansive with f 0 ≠ 0 and not surjective:
    the successor preserves every distance. -/
theorem succ_expansive :
    Expansive (fun n : Nat => n + 1) := by
  intro a b
  show dist a b ≤ dist (a + 1) (b + 1)
  unfold dist
  omega

theorem succ_not_surjective :
    ¬ ∀ y : Nat, ∃ x : Nat, x + 1 = y := by
  intro hsurj
  obtain ⟨x, hx⟩ := hsurj 0
  omega

/-- Witness, expansive and not surjective even with
    f 0 = 0: doubling stretches every distance, so the
    odd value 1 is never hit. Expansiveness therefore
    forces injectivity but not surjectivity. -/
theorem double_expansive :
    Expansive (fun n : Nat => 2 * n) := by
  intro a b
  show dist a b ≤ dist (2 * a) (2 * b)
  unfold dist
  omega

theorem double_not_surjective :
    ¬ ∀ y : Nat, ∃ x : Nat, 2 * x = y := by
  intro hsurj
  obtain ⟨x, hx⟩ := hsurj 1
  omega

/-- Non-witnesses: a constant map collapses distance 1
    to 0, and so does the predecessor at (1, 0). -/
theorem const_not_expansive (c : Nat) :
    ¬ Expansive (fun _ => c) := by
  intro h
  have h10 : dist 1 0 ≤ dist c c := h 1 0
  rw [dist_self] at h10
  unfold dist at h10
  omega

theorem pred_not_expansive :
    ¬ Expansive (fun n : Nat => n - 1) := by
  intro h
  have h10 := h 1 0
  exact (by decide :
    ¬ dist 1 0 ≤ dist (1 - 1) (0 - 1)) h10

/-- Both bounds together: expansive and non-expansive
    hold iff every distance is preserved exactly. This
    states the equality boundary only; classifying all
    such f on Nat is a separate question not claimed
    here. -/
theorem expansive_and_nonexpansive_iff {f : Nat -> Nat} :
    (Expansive f ∧ NonExpansive f) ↔
      ∀ a b : Nat, dist (f a) (f b) = dist a b := by
  constructor
  · intro h a b
    have hle := h.1 a b
    have hge := h.2 a b
    omega
  · intro h
    constructor
    · intro a b
      rw [h a b]
      exact Nat.le_refl (dist a b)
    · intro a b
      rw [h a b]
      exact Nat.le_refl (dist a b)

end Th25Expansive
