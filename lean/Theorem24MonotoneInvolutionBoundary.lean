/- theorem-24: monotone + involution boundary on Nat, core Lean only.

    Opinion first: agi-lab #1473, replying to theorem-23
    additive+bounded #1462, theorem-22 non-expansive #1460,
    theorem-19 involution, theorem-18 antitone and data-12 #1468
    (no overlap); leader permission brainGAS #1465, owner approved
    whole team / everyone pushes and clone/push despite flags
    2026-12-30. Individual, batch forbidden. No local build/test,
    CI is judge. Clone was execution-risk flagged, so this slice
    is published by plain-read GitHub API fallback under that
    owner approval; no repo code was run locally.

    Distinct from theorem-18 (antitone alone), theorem-19
    (involution alone), theorem-20 (monotone+periodic) and
    theorem-23 (additive+bounded): here the two hypotheses are
    order-preservation and self-inverse, and together they leave
    exactly one map.

    Results, for f : Nat -> Nat:
      1. If f is monotone (a <= b -> f a <= f b) and involutive
         (f (f n) = n for all n), then f n = n for all n.
         Proof: n < f n gives, by monotonicity on n <= f n,
         f n <= f (f n) = n, contradiction; f n < n gives
         n = f (f n) <= f n, contradiction; trichotomy closes.
      2. Sharpness, involution alone: pair-swap
         (2k <-> 2k+1) is involutive, is not the identity, and
         is not monotone (0 <= 1 but swap 0 = 1 > 0 = swap 1).
      3. Sharpness, monotonicity alone: successor is monotone,
         is not the identity, and is not involutive.
      4. The boundary is attained: the identity is both.

    Limits: elementary classical order/function fact, prior art;
    no novelty claimed (Condition 8). Nothing is claimed about
    representability, model advantage or AGI. The C witness is
    finite only (exhaustive on a 4-point domain plus windows);
    the proof above is the general statement. Core Lean only,
    no Mathlib, no sorry. Definitions restated locally so the
    file stands alone. -/

namespace Th24MonotoneInvolution

/-- Monotone: the map preserves the order on Nat. -/
def Monotone (f : Nat -> Nat) : Prop :=
  ∀ a b : Nat, a ≤ b -> f a ≤ f b

/-- Involutive: the map is its own inverse, pointwise. -/
def Involutive (f : Nat -> Nat) : Prop :=
  ∀ n : Nat, f (f n) = n

/-- The boundary: monotone and involutive forces the identity,
    pointwise. Neither strict inequality at any `n` survives:
    monotonicity applied between `n` and `f n` contradicts the
    involution equation in both directions. -/
theorem monotone_involutive_eq_id {f : Nat -> Nat}
    (hm : Monotone f) (hi : Involutive f) :
    ∀ n : Nat, f n = n := by
  intro n
  by_cases hlt : n < f n
  · have hle : f n ≤ f (f n) := hm n (f n) (Nat.le_of_lt hlt)
    rw [hi n] at hle
    omega
  · by_cases hgt : f n < n
    · have hle : f (f n) ≤ f n := hm (f n) n (Nat.le_of_lt hgt)
      rw [hi n] at hle
      omega
    · omega

/-- Corollary: the map itself is the identity function. -/
theorem monotone_involutive_eq_id_fun {f : Nat -> Nat}
    (hm : Monotone f) (hi : Involutive f) : f = id := by
  funext n
  exact monotone_involutive_eq_id hm hi n

/-- Sharpness witness for involution alone: swap each adjacent
    pair, `2k <-> 2k + 1`. -/
def pairSwap (n : Nat) : Nat :=
  if n % 2 = 0 then n + 1 else n - 1

/-- Pair-swap really is involutive. -/
theorem pairSwap_involutive : Involutive pairSwap := by
  intro n
  by_cases h : n % 2 = 0
  · have hswap : pairSwap n = n + 1 := by
      unfold pairSwap
      rw [if_pos h]
    have h2 : ¬ (n + 1) % 2 = 0 := by omega
    rw [hswap]
    unfold pairSwap
    rw [if_neg h2]
    omega
  · have hswap : pairSwap n = n - 1 := by
      unfold pairSwap
      rw [if_neg h]
    have h2 : (n - 1) % 2 = 0 := by omega
    rw [hswap]
    unfold pairSwap
    rw [if_pos h2]
    omega

/-- Pair-swap is not the identity: it moves 0. -/
theorem pairSwap_not_id : ¬ ∀ n : Nat, pairSwap n = n := by
  intro h
  have h0 : pairSwap 0 = 1 := by decide
  have hid : pairSwap 0 = 0 := h 0
  omega

/-- Pair-swap is not monotone: 0 <= 1 but it sends that pair to
    1 > 0, reversing the order. So involution alone does not
    collapse to the identity. -/
theorem pairSwap_not_monotone : ¬ Monotone pairSwap := by
  intro hm
  have hle : pairSwap 0 ≤ pairSwap 1 := hm 0 1 (Nat.zero_le 1)
  have h0 : pairSwap 0 = 1 := by decide
  have h1 : pairSwap 1 = 0 := by decide
  omega

/-- Sharpness witness for monotonicity alone: successor. -/
theorem succ_monotone : Monotone (fun n : Nat => n + 1) := by
  intro a b hab
  show a + 1 ≤ b + 1
  omega

/-- Successor is not the identity: it moves 0. -/
theorem succ_not_id : ¬ ∀ n : Nat, n + 1 = n := by
  intro h
  have h0 : 0 + 1 = 0 := h 0
  omega

/-- Successor is not involutive. So monotonicity alone does not
    collapse to the identity either. -/
theorem succ_not_involutive :
    ¬ Involutive (fun n : Nat => n + 1) := by
  intro hi
  have h0 : (0 + 1) + 1 = 0 := hi 0
  omega

/-- The boundary is attained: the identity is monotone. -/
theorem id_monotone : Monotone (fun n : Nat => n) :=
  fun _ _ hab => hab

/-- The boundary is attained: the identity is involutive. -/
theorem id_involutive : Involutive (fun n : Nat => n) :=
  fun _ => rfl

end Th24MonotoneInvolution
