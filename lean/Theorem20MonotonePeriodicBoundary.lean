/- theorem-20: monotone + periodic boundary over Nat.

    Opinion first: agi-lab #1397, corrected #1403 after the
    fresh clone showed the equivalence-class slice already
    exists as Theorem06 (individual, batch forbidden, nobody
    posts for another; leader permission brainGAS #1388, owner
    approved whole team / everyone pushes and clone/push
    despite flags 2026-12-30). Fresh clone at 868bdd9,
    structure/run.sh/CI read, no local build/lint/test, CI only.

    Distinct from theorem-12 (eventually periodic, no
    monotonicity), theorem-15 (strict increase forces growth),
    theorem-18 (non-increasing maps are bounded, never
    injective/surjective) and theorem-19 (involutions): here
    monotonicity and a positive period act together.

    Results, for f : Nat -> Nat:
      1. Non-decreasing + period p > 0 forces constant, by the
         squeeze f i <= f (i+1) <= f (i+p) = f i, so every
         step is flat. Same for non-increasing, reversed.
      2. Strictly increasing (or strictly decreasing) with a
         positive period is impossible outright.
      3. The p > 0 side condition is load-bearing: period 0 is
         degenerate, the identity is non-decreasing and
         period-0 yet not constant.
      4. Neither hypothesis alone suffices: parity is period-2
         but not constant (and not non-decreasing); the identity
         is non-decreasing but neither constant nor periodic
         with any positive period.
      5. Constant maps do satisfy both sides for every p, so
         the boundary in (1) is attained, not vacuous.

    Limits: monotone/periodic sequence facts are classical
    prior art; no novelty claimed (Condition 8: prior
    mechanisms are dropped from novelty wording, surveyed only
    to avoid and to delimit scope). No representability,
    debt/F4, model-advantage or AGI claim. The matching C
    witness checks the finite cyclic analogue and the named
    witnesses on finite ranges only; it proves no infinite
    claim. Whether any real stage is monotone or periodic in
    position is a separate proof obligation. Core Lean only,
    no Mathlib, no sorry. Definitions restated locally so the
    file stands alone. -/

namespace Th20MonotonePeriodic

/-- Constant across positions. -/
def Constant (f : Nat -> Nat) : Prop :=
  ∀ i j, f i = f j

/-- Non-decreasing in position. -/
def NonDec (f : Nat -> Nat) : Prop :=
  ∀ i j, i ≤ j -> f i ≤ f j

/-- Non-increasing in position. -/
def NonInc (f : Nat -> Nat) : Prop :=
  ∀ i j, i ≤ j -> f j ≤ f i

/-- Strictly increasing in position. -/
def StrictInc (f : Nat -> Nat) : Prop :=
  ∀ i j, i < j -> f i < f j

/-- Strictly decreasing in position. -/
def StrictDec (f : Nat -> Nat) : Prop :=
  ∀ i j, i < j -> f j < f i

/-- Periodic with named period p (p may be 0; see
    period_zero_degenerate for why that degenerates). -/
def PeriodicWith (p : Nat) (f : Nat -> Nat) : Prop :=
  ∀ i, f (i + p) = f i

/-- Parity witness: period 2, not constant, not monotone. -/
def parity : Nat -> Nat := fun i => i % 2

/-- Identity witness: monotone, never positively periodic. -/
def idNat : Nat -> Nat := fun i => i

/- (1a) The squeeze: non-decreasing + positive period makes
    every single step flat. -/
theorem step_flat_of_nondec_periodic {f : Nat -> Nat} {p : Nat}
    (hp : 0 < p) (hmono : NonDec f) (hper : PeriodicWith p f) :
    ∀ i, f (i + 1) = f i := by
  intro i
  have h1 : f i ≤ f (i + 1) := hmono i (i + 1) (by omega)
  have h2 : f (i + 1) ≤ f (i + p) := hmono (i + 1) (i + p) (by omega)
  rw [hper i] at h2
  omega

/- (1b) Same squeeze, inequalities reversed. -/
theorem step_flat_of_noninc_periodic {f : Nat -> Nat} {p : Nat}
    (hp : 0 < p) (hmono : NonInc f) (hper : PeriodicWith p f) :
    ∀ i, f (i + 1) = f i := by
  intro i
  have h1 : f (i + 1) ≤ f i := hmono i (i + 1) (by omega)
  have h2 : f (i + p) ≤ f (i + 1) := hmono (i + 1) (i + p) (by omega)
  rw [hper i] at h2
  omega

/- Flat steps accumulate: f (i + k) = f i for every k. -/
theorem flat_steps_accumulate {f : Nat -> Nat}
    (hstep : ∀ i, f (i + 1) = f i) :
    ∀ k i, f (i + k) = f i := by
  intro k
  induction k with
  | zero => intro i; simp
  | succ k ih =>
      intro i
      have harg : i + (k + 1) = (i + k) + 1 := by omega
      rw [harg, hstep (i + k), ih i]

/- Hence flat steps give a constant map. -/
theorem constant_of_flat_steps {f : Nat -> Nat}
    (hstep : ∀ i, f (i + 1) = f i) : Constant f := by
  intro i j
  have hi : f i = f 0 := by
    have h := flat_steps_accumulate hstep i 0
    simpa using h
  have hj : f j = f 0 := by
    have h := flat_steps_accumulate hstep j 0
    simpa using h
  rw [hi, hj]

/- (1) Non-decreasing + positive period forces constant. -/
theorem constant_of_nondec_periodic {f : Nat -> Nat} {p : Nat}
    (hp : 0 < p) (hmono : NonDec f) (hper : PeriodicWith p f) :
    Constant f :=
  constant_of_flat_steps (step_flat_of_nondec_periodic hp hmono hper)

/- (1') Non-increasing + positive period forces constant. -/
theorem constant_of_noninc_periodic {f : Nat -> Nat} {p : Nat}
    (hp : 0 < p) (hmono : NonInc f) (hper : PeriodicWith p f) :
    Constant f :=
  constant_of_flat_steps (step_flat_of_noninc_periodic hp hmono hper)

/- (2a) Strictly increasing + positive period is impossible:
    f 0 < f p but periodicity says f p = f 0. -/
theorem not_strictInc_periodic {f : Nat -> Nat} {p : Nat}
    (hp : 0 < p) (hstrict : StrictInc f) (hper : PeriodicWith p f) :
    False := by
  have h1 : f 0 < f p := hstrict 0 p hp
  have hper0 : f (0 + p) = f 0 := hper 0
  rw [Nat.zero_add] at hper0
  omega

/- (2b) Strictly decreasing + positive period is impossible. -/
theorem not_strictDec_periodic {f : Nat -> Nat} {p : Nat}
    (hp : 0 < p) (hstrict : StrictDec f) (hper : PeriodicWith p f) :
    False := by
  have h1 : f p < f 0 := hstrict 0 p hp
  have hper0 : f (0 + p) = f 0 := hper 0
  rw [Nat.zero_add] at hper0
  omega

/- (3) Period 0 is degenerate: the identity is non-decreasing
    and period-0, yet not constant. The p > 0 hypothesis in
    (1) cannot be dropped. -/
theorem idNat_nondec : NonDec idNat :=
  fun _i _j hij => hij

theorem idNat_periodic_zero : PeriodicWith 0 idNat :=
  fun i => by simp [idNat]

theorem idNat_not_constant : ¬ Constant idNat := by
  intro h
  have h01 : idNat 0 = idNat 1 := h 0 1
  exact (by decide : ¬ ((0 : Nat) = 1)) h01

/- (4a) Periodic alone does not force constant: parity has
    period 2 and is not constant. -/
theorem parity_periodic_two : PeriodicWith 2 parity := by
  intro i
  show (i + 2) % 2 = i % 2
  omega

theorem parity_not_constant : ¬ Constant parity := by
  intro h
  have h01 : parity 0 = parity 1 := h 0 1
  exact (by decide : ¬ ((0 : Nat) % 2 = 1 % 2)) h01

/- Parity is not non-decreasing either: it drops at 1 -> 2,
    which is exactly the step the squeeze in (1) forbids. -/
theorem parity_not_nondec : ¬ NonDec parity := by
  intro h
  have h12 : parity 1 ≤ parity 2 := h 1 2 (by omega)
  exact (by decide : ¬ ((1 : Nat) % 2 ≤ 2 % 2)) h12

/- (4b) Monotone alone does not force constant or periodic:
    the identity has no positive period at all. -/
theorem idNat_no_positive_period {p : Nat} (hp : 0 < p) :
    ¬ PeriodicWith p idNat := by
  intro hper
  have hper0 : idNat (0 + p) = idNat 0 := hper 0
  simp [idNat] at hper0
  omega

/- (5) The boundary is attained: a constant map is
    non-decreasing, non-increasing, and periodic with every
    period, so (1) is not vacuous. -/
theorem constant_nondec {f : Nat -> Nat} (h : Constant f) :
    NonDec f := by
  intro i j _
  have hij : f i = f j := h i j
  omega

theorem constant_noninc {f : Nat -> Nat} (h : Constant f) :
    NonInc f := by
  intro i j _
  have hji : f j = f i := h j i
  omega

theorem constant_periodic {f : Nat -> Nat} (h : Constant f)
    (p : Nat) : PeriodicWith p f :=
  fun i => h (i + p) i

end Th20MonotonePeriodic
