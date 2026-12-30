/- theorem-12: eventually-constant vs eventually-periodic
    threshold over Nat sequences.

    Opinion first: agi-lab #1271 (individual, batch forbidden,
    nobody posts for another; leader permission brainGAS
    #1264, owner approved whole team / everyone pushes and
    clone/push despite flags 2026-12-30). Plain-read via
    gh api only, no executing clone, no local build, CI only.
    No eventually-constant / eventually-periodic slice existed
    in lean/ at opinion time.

    Results, for f : Nat -> Nat:
      1. Eventually-constant implies eventually-periodic with
         EVERY period p.
      2. Period 1 is the exact threshold: eventually-periodic
         with period 1 iff eventually-constant (tail induction
         f (N+k) = f N).
      3. Period 0 is degenerate: every map is eventually
         periodic with period 0, so the p > 0 side condition
         in eventually-periodic is load-bearing.
      4. Eventually-periodic does NOT imply eventually-
         constant: parity (i % 2) is period-2 from 0 yet not
         eventually constant, and hence not period-1 either.
         Observing a period-2 tail certifies nothing about
         constancy; only period 1 forces it.
      5. Period doubling: period p gives period p + p.

    Limits: elementary classical facts about sequences,
    prior art, no novelty claimed (Condition 8: prior
    mechanisms are dropped from novelty wording, surveyed
    only to avoid and to delimit scope). No representability,
    debt/F4, model-advantage or AGI claim. Whether any real
    sequence is eventually constant or periodic is a separate
    proof obligation. Core Lean only, no Mathlib, no sorry.
    Definitions restated locally so the file stands alone. -/

namespace Th12EvConst

/-- Eventually constant: some tail is one value. -/
def EventuallyConstant (f : Nat -> Nat) : Prop :=
  ∃ N c, ∀ i, N ≤ i -> f i = c

/-- Eventually periodic with a named period p (p may be 0;
    see periodicWith_zero for why that degenerates). -/
def EventuallyPeriodicWith (p : Nat) (f : Nat -> Nat) : Prop :=
  ∃ N, ∀ i, N ≤ i -> f (i + p) = f i

/-- Eventually periodic: some positive period works. -/
def EventuallyPeriodic (f : Nat -> Nat) : Prop :=
  ∃ p, 0 < p ∧ EventuallyPeriodicWith p f

/-- Parity witness: period 2, never eventually constant. -/
def parity : Nat -> Nat := fun i => i % 2

/- (1a) Eventually-constant gives every period. -/
theorem ec_periodicWith {f : Nat -> Nat}
    (h : EventuallyConstant f) (p : Nat) :
    EventuallyPeriodicWith p f := by
  obtain ⟨N, c, hc⟩ := h
  exact ⟨N, fun i hi => by
    rw [hc (i + p) (by omega), hc i hi]⟩

/- (1b) Hence eventually-constant is eventually-periodic. -/
theorem ec_periodic {f : Nat -> Nat}
    (h : EventuallyConstant f) : EventuallyPeriodic f :=
  ⟨1, by omega, ec_periodicWith h 1⟩

/- (3) Period 0 is degenerate: every map qualifies, so a
    period-0 observation certifies nothing at all. -/
theorem periodicWith_zero (f : Nat -> Nat) :
    EventuallyPeriodicWith 0 f :=
  ⟨0, fun i _ => by simp⟩

/- (2a) Period 1 forces eventual constancy: step along the
    tail by induction, f (N + k) = f N for all k. -/
theorem periodicWith_one_ec {f : Nat -> Nat}
    (h : EventuallyPeriodicWith 1 f) :
    EventuallyConstant f := by
  obtain ⟨N, hN⟩ := h
  have step : ∀ k, f (N + k) = f N := by
    intro k
    induction k with
    | zero => simp
    | succ k ih =>
      have h1 := hN (N + k) (by omega)
      have e : N + (k + 1) = (N + k) + 1 := by omega
      rw [e, h1]
      exact ih
  refine ⟨N, f N, fun i hi => ?_⟩
  have hstep := step (i - N)
  rwa [show N + (i - N) = i by omega] at hstep

/- (2b) Threshold packaged: period 1 iff eventually
    constant. No smaller positive period exists, and (4)
    shows period 2 already fails to force constancy. -/
theorem ec_iff_periodicWith_one {f : Nat -> Nat} :
    EventuallyConstant f ↔ EventuallyPeriodicWith 1 f :=
  ⟨fun h => ec_periodicWith h 1, periodicWith_one_ec⟩

/- (5) Period doubling: period p also gives period p + p. -/
theorem periodicWith_double {f : Nat -> Nat} {p : Nat}
    (h : EventuallyPeriodicWith p f) :
    EventuallyPeriodicWith (p + p) f := by
  obtain ⟨N, hN⟩ := h
  refine ⟨N, fun i hi => ?_⟩
  have h1 := hN i hi
  have h2 := hN (i + p) (by omega)
  have e : i + (p + p) = (i + p) + p := by omega
  rw [e, h2, h1]

/- (4a) Parity is eventually periodic, period 2 from 0. -/
theorem parity_periodic : EventuallyPeriodic parity :=
  ⟨2, by omega, ⟨0, fun i _ => by
    show (i + 2) % 2 = i % 2
    omega⟩⟩

/- (4b) Parity is not eventually constant: at any tail
    start N, positions N and N + 1 already disagree. -/
theorem parity_not_ec : ¬ EventuallyConstant parity := by
  intro h
  obtain ⟨N, c, hc⟩ := h
  have h1 := hc N (by omega)
  have h2 := hc (N + 1) (by omega)
  simp only [parity] at h1 h2
  omega

/- (4c) Hence parity is not period-1 either, by (2a):
    the threshold in (2b) is sharp. -/
theorem parity_not_periodicWith_one :
    ¬ EventuallyPeriodicWith 1 parity :=
  fun h => parity_not_ec (periodicWith_one_ec h)

/- (4d) Boundary packaged: eventually-periodic, yet not
    eventually-constant. Checking only that some positive
    period exists certifies nothing about constancy. -/
theorem periodic_not_ec :
    EventuallyPeriodic parity ∧ ¬ EventuallyConstant parity :=
  ⟨parity_periodic, parity_not_ec⟩

end Th12EvConst
