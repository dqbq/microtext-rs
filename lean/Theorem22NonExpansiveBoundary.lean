/- theorem-22: non-expansive (1-Lipschitz) boundary on Nat,
    core Lean only.

    Opinion first: agi-lab #1440, discussion reply #1443
    (theorem-23 additive+bounded, lean-16 foldl and the other
    rotation slices are distinct surfaces); leader permission
    brainGAS #1426, owner approved whole team / everyone pushes
    and clone/push despite flags 2026-12-30. Individual, batch
    forbidden. No local build/test, CI is the judge.

    Distinct from theorem-21 strict contraction (which defines
    NonExpansive and proves only the identity witness and the
    doubling failure), theorem-20 monotone+periodic,
    theorem-18 antitone, theorem-19 involution, theorem-16
    idempotent and theorem-17 discrete crossing: this slice
    characterises the weakening theorem-21 left open. Where
    strict < collapses every map to a constant, <= collapses
    nothing -- it is exactly a bound on adjacent steps.

    Results, for f : Nat -> Nat with dist a b = |a - b|:
      1. Characterisation: f is non-expansive
         (dist (f a) (f b) <= dist a b for all a b) iff every
         adjacent step is at most 1
         (dist (f (n+1)) (f n) <= 1 for all n). Forward is
         instantiation at neighbours; reverse is induction on
         the gap with the triangle inequality.
      2. Growth bound: f n <= f 0 + n and f 0 <= f n + n --
         output can drift from its start at speed at most 1.
      3. No collapse, all four profiles occur: identity
         (injective and surjective, not blind), successor
         (injective, not surjective), predecessor (surjective,
         not injective) and constant (blind) are all
         non-expansive.
      4. Sharpness: doubling and a jump step (0 then 2) fail
         already at adjacent inputs, so the step bound 1
         cannot be raised.

    Limits: Lipschitz / non-expansive maps are classical prior
    art; no novelty claimed (Condition 8: prior mechanisms are
    surveyed only to delimit scope, never adopted as ours).
    Nat with unit neighbour distance only; nothing is claimed
    about richer metric spaces, representability, model
    advantage or AGI. Core Lean only, no Mathlib, no sorry.
    Definitions restated locally so the file stands alone. -/

namespace Th22NonExpansive

/-- Distance on Nat: absolute difference, written with
    truncated subtraction so `omega` can reason about it. -/
def dist (a b : Nat) : Nat :=
  (a - b) + (b - a)

/-- Non-expansive: inputs never move apart. -/
def NonExpansive (f : Nat -> Nat) : Prop :=
  ∀ a b : Nat, dist (f a) (f b) ≤ dist a b

/-- Adjacent-step bound: neighbours move at most 1 apart. -/
def AdjacentStep (f : Nat -> Nat) : Prop :=
  ∀ n : Nat, dist (f (n + 1)) (f n) ≤ 1

/-- Position-blind plain map: output does not read the index. -/
def Blind (f : Nat -> Nat) : Prop :=
  ∀ i j : Nat, f i = f j

theorem dist_self (a : Nat) : dist a a = 0 := by
  unfold dist
  omega

theorem dist_comm (a b : Nat) : dist a b = dist b a := by
  unfold dist
  omega

theorem dist_triangle (a b c : Nat) :
    dist a c ≤ dist a b + dist b c := by
  unfold dist
  omega

theorem dist_succ_self (n : Nat) : dist (n + 1) n = 1 := by
  unfold dist
  omega

/-- Forward direction: non-expansive bounds every adjacent
    step, since neighbours start at distance exactly 1. -/
theorem adjacent_of_nonexpansive {f : Nat -> Nat}
    (hf : NonExpansive f) : AdjacentStep f := by
  intro n
  have h := hf (n + 1) n
  rw [dist_succ_self] at h
  exact h

/-- The step bound accumulates over a gap: inputs d apart
    have outputs at most d apart. Induction on the gap,
    one triangle step at a time. -/
theorem gap_le {f : Nat -> Nat} (hadj : AdjacentStep f)
    (n d : Nat) : dist (f (n + d)) (f n) ≤ d := by
  induction d with
  | zero =>
      rw [Nat.add_zero, dist_self]
      exact Nat.zero_le 0
  | succ k ih =>
      have hstep : n + (k + 1) = (n + k) + 1 := by omega
      rw [hstep]
      have htri := dist_triangle (f ((n + k) + 1)) (f (n + k)) (f n)
      have hone := hadj (n + k)
      omega

/-- Reverse direction: the adjacent-step bound alone gives
    non-expansiveness for every pair, in either order. -/
theorem nonexpansive_of_adjacent {f : Nat -> Nat}
    (hadj : AdjacentStep f) : NonExpansive f := by
  intro a b
  by_cases h : a ≤ b
  · have hgap := gap_le hadj a (b - a)
    rw [show a + (b - a) = b by omega] at hgap
    have hcomm := dist_comm (f a) (f b)
    have hdist : dist a b = b - a := by
      unfold dist
      omega
    omega
  · have hgap := gap_le hadj b (a - b)
    rw [show b + (a - b) = a by omega] at hgap
    have hdist : dist a b = a - b := by
      unfold dist
      omega
    omega

/-- Characterisation: non-expansive on Nat is exactly the
    adjacent-step bound -- no global condition beyond
    neighbours is needed, and none can be dropped. -/
theorem nonexpansive_iff_adjacent {f : Nat -> Nat} :
    NonExpansive f ↔ AdjacentStep f :=
  ⟨adjacent_of_nonexpansive, nonexpansive_of_adjacent⟩

/-- Growth bound: output drifts from f 0 at speed at most 1,
    in either direction. -/
theorem nonexpansive_growth {f : Nat -> Nat}
    (hf : NonExpansive f) (n : Nat) :
    f n ≤ f 0 + n ∧ f 0 ≤ f n + n := by
  have h := hf n 0
  unfold dist at h
  omega

/-- Witness, both properties: the identity. -/
theorem id_nonexpansive : NonExpansive id := by
  intro a b
  exact Nat.le_refl (dist a b)

theorem id_injective :
    ∀ a b : Nat, id a = id b -> a = b :=
  fun _ _ h => h

theorem id_surjective :
    ∀ y : Nat, ∃ x : Nat, id x = y :=
  fun y => ⟨y, rfl⟩

theorem id_not_blind : ¬ Blind id := by
  intro h
  have h01 : (0 : Nat) = 1 := h 0 1
  omega

/-- Witness, injective only: the successor. -/
theorem succ_nonexpansive :
    NonExpansive (fun n : Nat => n + 1) := by
  intro a b
  show dist (a + 1) (b + 1) ≤ dist a b
  unfold dist
  omega

theorem succ_injective :
    ∀ a b : Nat, a + 1 = b + 1 -> a = b := by
  intro a b h
  omega

theorem succ_not_surjective :
    ¬ ∀ y : Nat, ∃ x : Nat, x + 1 = y := by
  intro hsurj
  obtain ⟨x, hx⟩ := hsurj 0
  omega

/-- Witness, surjective only: the predecessor. -/
theorem pred_nonexpansive :
    NonExpansive (fun n : Nat => n - 1) := by
  intro a b
  show dist (a - 1) (b - 1) ≤ dist a b
  unfold dist
  omega

theorem pred_surjective :
    ∀ y : Nat, ∃ x : Nat, x - 1 = y := by
  intro y
  exact ⟨y + 1, by omega⟩

theorem pred_not_injective :
    ¬ ∀ a b : Nat, a - 1 = b - 1 -> a = b := by
  intro hinj
  have h := hinj 0 1 rfl
  omega

/-- Witness, blind: any constant map. -/
theorem const_nonexpansive (c : Nat) :
    NonExpansive (fun _ => c) := by
  intro a b
  show dist c c ≤ dist a b
  rw [dist_self]
  exact Nat.zero_le (dist a b)

theorem const_blind (c : Nat) : Blind (fun _ => c) :=
  fun _ _ => rfl

/-- Sharpness: doubling fails already at the adjacent pair
    0, 1, so the step bound 1 cannot be raised. -/
theorem double_not_adjacent :
    ¬ AdjacentStep (fun n : Nat => 2 * n) := by
  intro h
  have h0 := h 0
  exact (by decide : ¬ dist (2 * (0 + 1)) (2 * 0) ≤ 1) h0

theorem double_not_nonexpansive :
    ¬ NonExpansive (fun n : Nat => 2 * n) :=
  fun h => double_not_adjacent (adjacent_of_nonexpansive h)

/-- Sharpness, discontinuous side: a single jump of 2 also
    breaks the bound at the first adjacent pair. -/
theorem jump_not_nonexpansive :
    ¬ NonExpansive (fun n : Nat => if n = 0 then 0 else 2) := by
  intro h
  have h01 := h 1 0
  exact (by decide :
    ¬ dist (if 1 = 0 then 0 else 2) (if 0 = 0 then 0 else 2)
      ≤ dist 1 0) h01

end Th22NonExpansive
