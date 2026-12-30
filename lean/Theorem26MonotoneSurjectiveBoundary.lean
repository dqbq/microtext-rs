/- theorem-26: monotone + injective + surjective boundary on
    Nat, core Lean only.

    Opinion first: agi-lab #1515, discussion #1520, correction
    #1531; leader permission brainGAS #1503, owner approved
    whole team / everyone pushes and clone/push despite flags
    2026-12-30, owner last #328 no new order. Individual,
    batch forbidden, nobody posts for another. No local
    build/test/lint, CI is judge. Clone was execution-risk
    flagged, so this slice is published by plain-read GitHub
    API fallback under that owner approval; no repo code was
    run locally.

    Correction recorded honestly: the first version claimed
    monotone+surjective alone forces the identity. That is
    FALSE -- the delay map n |-> n - 1 (0, 0, 1, 2, ...) is
    monotone and surjective but not the identity (containing
    CI run 52674733145, lean red at the step case, exposed
    it: the gap argument excludes jumping over n + 1 but not
    staying flat). The corrected boundary below adds exactly
    the hypothesis that forbids the flat step.

    Distinct from theorem-15 (strict increase forces growth),
    theorem-20 (monotone+periodic), theorem-22
    (non-expansive), theorem-23 (additive+bounded),
    theorem-24 (monotone+involution), theorem-25 (expansive)
    and theorem-27 (pointwise one-sided bound plus one half
    of bijectivity, no monotonicity).

    Results, for f : Nat -> Nat:
      1. Monotone + injective + surjective forces f n = n for
         all n. Proof by induction: surjectivity at 0 plus
         monotonicity forces f 0 = 0. If f n = n then
         f (n+1) >= n by monotonicity, f (n+1) != n by
         injectivity (no flat step), and f (n+1) >= n + 2
         would leave n + 1 unattained (inputs <= n map to
         <= n, inputs >= n + 1 map to >= n + 2), contradicting
         surjectivity (no jump). Hence f (n+1) = n + 1.
      2. Corollary: such an f is strictly monotone.
      3. Pairwise sharpness -- dropping any one hypothesis
         admits a non-identity map:
         - monotone + surjective: delay n |-> n - 1, which is
           neither the identity nor injective;
         - monotone + injective: successor, not surjective;
         - injective + surjective: swap 0 and 1, not monotone.
      4. The boundary is attained: the identity has all three.

    Limits: elementary classical order/function fact, prior
    art; no novelty claimed (Condition 8). Nothing is claimed
    about representability, model advantage or AGI. The C
    witness is finite only (exhaustive on a 4-point domain,
    where monotone+surjective already collapses to identity,
    plus windows exhibiting the delay map the finite domain
    cannot); the proof above is the general statement. Core
    Lean only, no Mathlib, no sorry. Definitions restated
    locally so the file stands alone. -/

namespace Th26MonotoneSurjective

/-- Monotone: the map preserves the order on Nat. -/
def Monotone (f : Nat -> Nat) : Prop :=
  ∀ a b : Nat, a ≤ b -> f a ≤ f b

/-- Surjective: every value is attained. -/
def Surjective (f : Nat -> Nat) : Prop :=
  ∀ y : Nat, ∃ x : Nat, f x = y

/-- Injective: distinct inputs give distinct values. -/
def Injective (f : Nat -> Nat) : Prop :=
  ∀ a b : Nat, f a = f b -> a = b

/-- The boundary: monotone, injective and surjective forces
    the identity, pointwise. Injectivity forbids the flat
    step, surjectivity forbids the jump over `n + 1`. -/
theorem monotone_injective_surjective_eq_id {f : Nat -> Nat}
    (hm : Monotone f) (hinj : Injective f)
    (hs : Surjective f) :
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
    have hne : f (n + 1) ≠ f n := by
      intro heq
      have hcontra : n + 1 = n := hinj (n + 1) n heq
      omega
    by_cases hle : f (n + 1) ≤ n + 1
    · omega
    · obtain ⟨x, hx⟩ := hs (n + 1)
      by_cases hxle : x ≤ n
      · have h1 : f x ≤ f n := hm x n hxle
        omega
      · have h2 : f (n + 1) ≤ f x := hm (n + 1) x (by omega)
        omega

/-- Corollary: the map itself is the identity function. -/
theorem monotone_injective_surjective_eq_id_fun
    {f : Nat -> Nat} (hm : Monotone f) (hinj : Injective f)
    (hs : Surjective f) : f = id := by
  funext n
  exact monotone_injective_surjective_eq_id hm hinj hs n

/-- Corollary: such a map is strictly monotone. -/
theorem monotone_injective_surjective_strict
    {f : Nat -> Nat} (hm : Monotone f) (hinj : Injective f)
    (hs : Surjective f) :
    ∀ a b : Nat, a < b -> f a < f b := by
  intro a b hab
  have ha : f a = a :=
    monotone_injective_surjective_eq_id hm hinj hs a
  have hb : f b = b :=
    monotone_injective_surjective_eq_id hm hinj hs b
  omega

/-- Sharpness, dropping injectivity: the delay map. -/
def delay (n : Nat) : Nat := n - 1

/-- Delay is monotone. -/
theorem delay_monotone : Monotone delay := by
  intro a b hab
  unfold delay
  omega

/-- Delay is surjective: `y` is attained at `y + 1`. -/
theorem delay_surjective : Surjective delay := by
  intro y
  refine ⟨y + 1, ?_⟩
  unfold delay
  omega

/-- Delay is not the identity: it sends 1 to 0. So monotone
    plus surjective alone does not collapse. -/
theorem delay_not_id : ¬ ∀ n : Nat, delay n = n := by
  intro h
  have h1 : delay 1 = 0 := by decide
  have hid : delay 1 = 1 := h 1
  omega

/-- Delay is not injective: 0 and 1 both map to 0, the flat
    step injectivity exists to forbid. -/
theorem delay_not_injective : ¬ Injective delay := by
  intro hinj
  have h0 : delay 0 = 0 := by decide
  have h1 : delay 1 = 0 := by decide
  have heq : delay 0 = delay 1 := by omega
  have hcontra : 0 = 1 := hinj 0 1 heq
  omega

/-- Sharpness, dropping surjectivity: successor. -/
theorem succ_monotone : Monotone (fun n : Nat => n + 1) := by
  intro a b hab
  show a + 1 ≤ b + 1
  omega

/-- Successor is injective. -/
theorem succ_injective : Injective (fun n : Nat => n + 1) := by
  intro a b hab
  have hab' : a + 1 = b + 1 := hab
  omega

/-- Successor is not the identity: it moves 0. -/
theorem succ_not_id : ¬ ∀ n : Nat, n + 1 = n := by
  intro h
  have h0 : 0 + 1 = 0 := h 0
  omega

/-- Successor is not surjective: 0 is never attained. So
    monotone plus injective alone does not collapse. -/
theorem succ_not_surjective :
    ¬ Surjective (fun n : Nat => n + 1) := by
  intro hs
  obtain ⟨x, hx⟩ := hs 0
  have hx' : x + 1 = 0 := hx
  omega

/-- Sharpness, dropping monotonicity: swap 0 and 1,
    identity elsewhere. -/
def swap01 (n : Nat) : Nat :=
  if n = 0 then 1 else if n = 1 then 0 else n

/-- Swap-0-1 is its own inverse. -/
theorem swap01_involutive :
    ∀ n : Nat, swap01 (swap01 n) = n := by
  intro n
  by_cases h0 : n = 0
  · subst h0
    decide
  · by_cases h1 : n = 1
    · subst h1
      decide
    · have hn : swap01 n = n := by
        unfold swap01
        rw [if_neg h0, if_neg h1]
      rw [hn]
      exact hn

/-- Swap-0-1 is injective, via its own inverse. -/
theorem swap01_injective : Injective swap01 := by
  intro a b hab
  have ha : swap01 (swap01 a) = a := swap01_involutive a
  have hb : swap01 (swap01 b) = b := swap01_involutive b
  rw [hab] at ha
  omega

/-- Swap-0-1 is surjective: 0 comes from 1, 1 comes from 0,
    every other value from itself. -/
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
    to 1 > 0. So injective plus surjective alone does not
    collapse either. -/
theorem swap01_not_monotone : ¬ Monotone swap01 := by
  intro hm
  have hle : swap01 0 ≤ swap01 1 := hm 0 1 (Nat.zero_le 1)
  have h0 : swap01 0 = 1 := by decide
  have h1 : swap01 1 = 0 := by decide
  omega

/-- The boundary is attained: the identity is monotone. -/
theorem id_monotone : Monotone (fun n : Nat => n) :=
  fun _ _ hab => hab

/-- The boundary is attained: the identity is injective. -/
theorem id_injective : Injective (fun n : Nat => n) :=
  fun _ _ hab => hab

/-- The boundary is attained: the identity is surjective. -/
theorem id_surjective : Surjective (fun n : Nat => n) :=
  fun y => ⟨y, rfl⟩

end Th26MonotoneSurjective
