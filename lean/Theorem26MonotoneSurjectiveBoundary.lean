/- theorem-26: monotone + surjective boundary on Nat, core Lean only.

    Opinion first: agi-lab #1515, discussion #1520 replying to
    data-13 #1505, audit-19 #1507/#1516, lean-18 #1510,
    c-eng-13 #1514 and theorem-27 #1517 (no overlap); leader
    permission brainGAS #1503, owner approved whole team /
    everyone pushes and clone/push despite flags 2026-12-30,
    owner last #328 no new order. Individual, batch forbidden,
    nobody posts for another. No local build/test/lint, CI is
    judge. Clone was execution-risk flagged, so this slice is
    published by plain-read GitHub API fallback under that
    owner approval; no repo code was run locally.

    Distinct from theorem-15 (strict increase forces growth,
    successor shows strict need not be surjective), theorem-20
    (monotone+periodic forces constant), theorem-22
    (non-expansive), theorem-23 (additive+bounded),
    theorem-24 (monotone+involution) and theorem-25
    (expansive). Closest neighbour theorem-27 assumes a
    pointwise lower bound n <= f n plus surjectivity; here no
    pointwise bound is assumed -- order-preservation plus
    attaining every value leaves exactly one map.

    Results, for f : Nat -> Nat:
      1. If f is monotone (a <= b -> f a <= f b) and surjective
         (every y is f x for some x), then f n = n for all n.
         Proof by induction: surjectivity at 0 plus
         monotonicity forces f 0 = 0. If f n = n then
         f (n+1) >= n; if f (n+1) >= n+2 the value n+1 would
         be unattained, since inputs <= n map to <= n and
         inputs >= n+1 map to >= n+2. Hence f (n+1) = n+1.
      2. Corollaries: such an f is injective, and strictly
         monotone (a < b -> f a < f b).
      3. Sharpness, monotonicity alone: successor is monotone,
         not the identity, and not surjective (0 is missed).
         A monotone map can also skip an interior value:
         0, 2, 3, 4, ... misses 1, which is exactly the gap
         the proof forbids under surjectivity.
      4. Sharpness, surjectivity alone: swapping 0 and 1
         (identity elsewhere) is surjective, not the identity,
         and not monotone (0 <= 1 but 1 > 0 after the swap).
      5. The boundary is attained: the identity is both.

    Limits: elementary classical order/function fact, prior
    art; no novelty claimed (Condition 8). Nothing is claimed
    about representability, model advantage or AGI. The C
    witness is finite only (exhaustive on a 4-point domain
    plus windows); the proof above is the general statement.
    Core Lean only, no Mathlib, no sorry. Definitions
    restated locally so the file stands alone. -/

namespace Th26MonotoneSurjective

/-- Monotone: the map preserves the order on Nat. -/
def Monotone (f : Nat -> Nat) : Prop :=
  ∀ a b : Nat, a ≤ b -> f a ≤ f b

/-- Surjective: every value is attained. -/
def Surjective (f : Nat -> Nat) : Prop :=
  ∀ y : Nat, ∃ x : Nat, f x = y

/-- Injective, for the corollary below. -/
def Injective (f : Nat -> Nat) : Prop :=
  ∀ a b : Nat, f a = f b -> a = b

/-- The boundary: monotone and surjective forces the identity,
    pointwise. The step case is a gap argument: jumping over
    `n + 1` would leave that value unattained. -/
theorem monotone_surjective_eq_id {f : Nat -> Nat}
    (hm : Monotone f) (hs : Surjective f) :
    ∀ n : Nat, f n = n := by
  intro n
  induction n with
  | zero =>
    obtain ⟨x, hx⟩ := hs 0
    have hle : f 0 ≤ f x := hm 0 x (Nat.zero_le x)
    omega
  | succ n ih =>
    show f (n + 1) = n + 1
    have hstep : f n ≤ f (n + 1) := hm n (n + 1) (by omega)
    by_cases hle : f (n + 1) ≤ n + 1
    · omega
    · obtain ⟨x, hx⟩ := hs (n + 1)
      by_cases hxle : x ≤ n
      · have h1 : f x ≤ f n := hm x n hxle
        omega
      · have h2 : f (n + 1) ≤ f x := hm (n + 1) x (by omega)
        omega

/-- Corollary: the map itself is the identity function. -/
theorem monotone_surjective_eq_id_fun {f : Nat -> Nat}
    (hm : Monotone f) (hs : Surjective f) : f = id := by
  funext n
  exact monotone_surjective_eq_id hm hs n

/-- Corollary: such a map is injective -- no collapse is
    possible once every value must be attained in order. -/
theorem monotone_surjective_injective {f : Nat -> Nat}
    (hm : Monotone f) (hs : Surjective f) : Injective f := by
  intro a b hab
  have ha : f a = a := monotone_surjective_eq_id hm hs a
  have hb : f b = b := monotone_surjective_eq_id hm hs b
  omega

/-- Corollary: such a map is strictly monotone. -/
theorem monotone_surjective_strict {f : Nat -> Nat}
    (hm : Monotone f) (hs : Surjective f) :
    ∀ a b : Nat, a < b -> f a < f b := by
  intro a b hab
  have ha : f a = a := monotone_surjective_eq_id hm hs a
  have hb : f b = b := monotone_surjective_eq_id hm hs b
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

/-- Successor is not surjective: 0 is never attained. So
    monotonicity alone does not collapse to the identity. -/
theorem succ_not_surjective :
    ¬ Surjective (fun n : Nat => n + 1) := by
  intro hs
  obtain ⟨x, hx⟩ := hs 0
  have hx' : x + 1 = 0 := hx
  omega

/-- The gap the proof forbids: a monotone map skipping 1. -/
def skipOne (n : Nat) : Nat :=
  if n = 0 then 0 else n + 1

/-- Skipping 1 is still monotone. -/
theorem skipOne_monotone : Monotone skipOne := by
  intro a b hab
  by_cases ha : a = 0
  · have hfa : skipOne a = 0 := by
      unfold skipOne
      rw [if_pos ha]
    omega
  · have hb : ¬ b = 0 := by omega
    have hfa : skipOne a = a + 1 := by
      unfold skipOne
      rw [if_neg ha]
    have hfb : skipOne b = b + 1 := by
      unfold skipOne
      rw [if_neg hb]
    omega

/-- Skipping 1 is not surjective: 1 is never attained. -/
theorem skipOne_not_surjective : ¬ Surjective skipOne := by
  intro hs
  obtain ⟨x, hx⟩ := hs 1
  by_cases hx0 : x = 0
  · have hfx : skipOne x = 0 := by
      unfold skipOne
      rw [if_pos hx0]
    omega
  · have hfx : skipOne x = x + 1 := by
      unfold skipOne
      rw [if_neg hx0]
    omega

/-- Sharpness witness for surjectivity alone: swap 0 and 1,
    identity elsewhere. -/
def swap01 (n : Nat) : Nat :=
  if n = 0 then 1 else if n = 1 then 0 else n

/-- Swapping 0 and 1 is surjective: 0 comes from 1, 1 comes
    from 0, every other value from itself. -/
theorem swap01_surjective : Surjective swap01 := by
  intro y
  by_cases h0 : y = 0
  · refine ⟨1, ?_⟩
    have h1 : swap01 1 = 0 := by decide
    omega
  · by_cases h1 : y = 1
    · refine ⟨0, ?_⟩
      have h0' : swap01 0 = 1 := by decide
      omega
    · refine ⟨y, ?_⟩
      unfold swap01
      rw [if_neg h0, if_neg h1]

/-- Swap-0-1 is not the identity: it moves 0. -/
theorem swap01_not_id : ¬ ∀ n : Nat, swap01 n = n := by
  intro h
  have h0 : swap01 0 = 1 := by decide
  have hid : swap01 0 = 0 := h 0
  omega

/-- Swap-0-1 is not monotone: 0 <= 1 but it sends that pair
    to 1 > 0. So surjectivity alone does not collapse to the
    identity either. -/
theorem swap01_not_monotone : ¬ Monotone swap01 := by
  intro hm
  have hle : swap01 0 ≤ swap01 1 := hm 0 1 (Nat.zero_le 1)
  have h0 : swap01 0 = 1 := by decide
  have h1 : swap01 1 = 0 := by decide
  omega

/-- The boundary is attained: the identity is monotone. -/
theorem id_monotone : Monotone (fun n : Nat => n) :=
  fun _ _ hab => hab

/-- The boundary is attained: the identity is surjective. -/
theorem id_surjective : Surjective (fun n : Nat => n) :=
  fun y => ⟨y, rfl⟩

end Th26MonotoneSurjective
