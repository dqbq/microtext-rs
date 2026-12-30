/- theorem-17: discrete crossing boundary over Nat.

    Opinion first: agi-lab #1334 (individual, batch forbidden,
    nobody posts for another; leader permission brainGAS #1325,
    owner approved whole team / everyone pushes and clone/push
    despite flags 2026-12-30, owner last #328). Plain-read fresh
    clone at 1063054 only (execution-risk flagged, no cloned code
    executed, no git/build inside it), no local build, CI only.

    Distinct from theorem-14 (Cantor diagonal: an enumeration can
    miss its diagonal) and theorem-15 (monotone growth: strict
    order forces linear growth yet successor misses 0): neither
    says when a level crossing must be HIT. This slice is that
    boundary.

    Results, for f : Nat -> Nat and a level k:
      1. Upward crossing: if f 0 <= k <= f n and every upward
         step is at most 1 (f (i+1) <= f i + 1), then some
         position i <= n has f i = k exactly. No level between
         start and end can be jumped over.
      2. Downward crossing, symmetric: if f n <= k <= f 0 and
         every downward step is at most 1 (f i <= f (i+1) + 1),
         then some position i <= n has f i = k.
      3. Contrapositives: under a unit upward step, missing k on
         the whole initial segment up to n forces f n < k (the
         crossing has not happened yet); under a unit downward
         step, missing k forces k < f n.
      4. Sharpness: the step bound 1 cannot be relaxed to 2.
         The jump map (0 at position 0, 2 elsewhere) crosses
         level 1 from below with steps of size at most 2 yet
         never hits 1, and it is not a unit-up-step map; the
         drop map (2 at position 0, 0 elsewhere) is the downward
         mirror. The identity has unit steps both ways and hits
         every level, so the forced hit is attainable, not
         vacuous.
      5. Endpoint hypotheses are load-bearing: a constant 2 map
         has unit steps and ends above level 1 but starts above
         it and misses it; a constant 0 map starts below level 1
         with unit steps, ends below it, and misses it.

    Limits: this is the classical discrete intermediate-value
    fact, prior art; no novelty claimed (Condition 8: prior
    mechanisms are dropped from novelty wording, surveyed only
    to avoid and to delimit scope). No representability, debt/F4,
    model-advantage or AGI claim. Whether any real stage moves
    in unit steps is a separate proof obligation. Core Lean
    only, no Mathlib, no sorry. Definitions restated locally so
    the file stands alone. -/

namespace Th17DiscreteCrossing

/-- Upward steps of size at most 1; downward moves unrestricted. -/
def UpStep (f : Nat -> Nat) : Prop :=
  ∀ i, f (i + 1) ≤ f i + 1

/-- Downward steps of size at most 1; upward moves unrestricted. -/
def DownStep (f : Nat -> Nat) : Prop :=
  ∀ i, f i ≤ f (i + 1) + 1

/-- Sharpness witness upward: 0 at position 0, 2 elsewhere. -/
def jump : Nat -> Nat :=
  fun i => if i = 0 then 0 else 2

/-- Sharpness witness downward: 2 at position 0, 0 elsewhere. -/
def drop : Nat -> Nat :=
  fun i => if i = 0 then 2 else 0

/- (1) Upward crossing hits every intermediate level. Induction
    on the endpoint: if the last value is not already k, it is
    strictly above k, so the unit-step bound puts the previous
    value at or above k and the induction hypothesis applies. -/
theorem hit_up {f : Nat -> Nat} (hstep : UpStep f) (k : Nat) :
    ∀ n, f 0 ≤ k -> k ≤ f n -> ∃ i, i ≤ n ∧ f i = k := by
  intro n
  induction n with
  | zero =>
    intro h0 hn
    exact ⟨0, Nat.le_refl 0, by omega⟩
  | succ n ih =>
    intro h0 hn
    by_cases hlast : f (n + 1) = k
    · exact ⟨n + 1, Nat.le_refl (n + 1), hlast⟩
    · have hstepn : f (n + 1) ≤ f n + 1 := hstep n
      have hkn : k ≤ f n := by omega
      cases ih h0 hkn with
      | intro i hi =>
        have hi1 : i ≤ n := hi.1
        exact ⟨i, by omega, hi.2⟩

/- (2) Downward crossing hits every intermediate level, by the
    symmetric argument. -/
theorem hit_down {f : Nat -> Nat} (hstep : DownStep f) (k : Nat) :
    ∀ n, k ≤ f 0 -> f n ≤ k -> ∃ i, i ≤ n ∧ f i = k := by
  intro n
  induction n with
  | zero =>
    intro h0 hn
    exact ⟨0, Nat.le_refl 0, by omega⟩
  | succ n ih =>
    intro h0 hn
    by_cases hlast : f (n + 1) = k
    · exact ⟨n + 1, Nat.le_refl (n + 1), hlast⟩
    · have hstepn : f n ≤ f (n + 1) + 1 := hstep n
      have hkn : f n ≤ k := by omega
      cases ih h0 hkn with
      | intro i hi =>
        have hi1 : i ≤ n := hi.1
        exact ⟨i, by omega, hi.2⟩

/- (3a) Contrapositive upward: unit steps, start at or below k,
    and no hit up to n together force the endpoint below k. -/
theorem below_of_no_hit_up {f : Nat -> Nat} (hstep : UpStep f)
    {k n : Nat} (h0 : f 0 ≤ k)
    (hmiss : ∀ i, i ≤ n -> f i ≠ k) : f n < k := by
  by_cases hlt : f n < k
  · exact hlt
  · exfalso
    have hkn : k ≤ f n := by omega
    cases hit_up hstep k n h0 hkn with
    | intro i hi =>
      exact hmiss i hi.1 hi.2

/- (3b) Contrapositive downward: unit steps, start at or above
    k, and no hit up to n together force the endpoint above k. -/
theorem above_of_no_hit_down {f : Nat -> Nat} (hstep : DownStep f)
    {k n : Nat} (h0 : k ≤ f 0)
    (hmiss : ∀ i, i ≤ n -> f i ≠ k) : k < f n := by
  by_cases hlt : k < f n
  · exact hlt
  · exfalso
    have hkn : f n ≤ k := by omega
    cases hit_down hstep k n h0 hkn with
    | intro i hi =>
      exact hmiss i hi.1 hi.2

/- (4a) The jump map crosses level 1 from below and misses it. -/
theorem jump_crosses_and_misses_one :
    jump 0 = 0 ∧ jump 1 = 2 ∧ ∀ i, jump i ≠ 1 := by
  refine ⟨rfl, rfl, fun i => ?_⟩
  by_cases hi : i = 0
  · simp [jump, hi]
  · simp [jump, hi]

/- (4b) Every value of the jump map is at most 2, so its upward
    steps are at most 2: bound 2 does not force a hit. -/
theorem jump_le_two (i : Nat) : jump i ≤ 2 := by
  by_cases hi : i = 0
  · simp [jump, hi]
  · simp [jump, hi]

theorem jump_up_step_two :
    ∀ i, jump (i + 1) ≤ jump i + 2 := by
  intro i
  have h := jump_le_two (i + 1)
  omega

/- (4c) The jump map is not a unit-up-step map: position 0 to 1
    is exactly the forbidden size-2 step. -/
theorem jump_not_upStep : ¬ UpStep jump := by
  intro h
  have h0 : jump (0 + 1) ≤ jump 0 + 1 := h 0
  have h0' : (2 : Nat) ≤ 0 + 1 := h0
  omega

/- (4d) Downward mirror: the drop map crosses level 1 from
    above, misses it, has downward steps at most 2, and is not
    a unit-down-step map. -/
theorem drop_crosses_and_misses_one :
    drop 0 = 2 ∧ drop 1 = 0 ∧ ∀ i, drop i ≠ 1 := by
  refine ⟨rfl, rfl, fun i => ?_⟩
  by_cases hi : i = 0
  · simp [drop, hi]
  · simp [drop, hi]

theorem drop_le_two (i : Nat) : drop i ≤ 2 := by
  by_cases hi : i = 0
  · simp [drop, hi]
  · simp [drop, hi]

theorem drop_down_step_two :
    ∀ i, drop i ≤ drop (i + 1) + 2 := by
  intro i
  have h := drop_le_two i
  omega

theorem drop_not_downStep : ¬ DownStep drop := by
  intro h
  have h0 : drop 0 ≤ drop (0 + 1) + 1 := h 0
  have h0' : (2 : Nat) ≤ 0 + 1 := h0
  omega

/- (4e) The identity has unit steps both ways and hits every
    level at its own position: the forced hit is attainable. -/
theorem id_unit_steps_hits :
    UpStep (fun i => i) ∧ DownStep (fun i => i) ∧
    ∀ k : Nat, ∃ i : Nat, (fun j : Nat => j) i = k :=
  ⟨fun i => by show i + 1 ≤ i + 1; omega,
   fun i => by show i ≤ (i + 1) + 1; omega,
   fun k => ⟨k, rfl⟩⟩

/- (5a) Start hypothesis is load-bearing: constant 2 has unit
    steps and ends above level 1, but starts above it and
    misses it, so (1) cannot drop f 0 <= k. -/
theorem const_two_misses_one :
    UpStep (fun _i : Nat => (2 : Nat)) ∧ (fun _i : Nat => (2 : Nat)) 1 = 2 ∧
    ∀ i : Nat, (fun _i : Nat => (2 : Nat)) i ≠ 1 :=
  ⟨fun _i => by show (2 : Nat) ≤ 2 + 1; omega,
   rfl,
   fun _i => by show (2 : Nat) ≠ 1; decide⟩

/- (5b) End hypothesis is load-bearing: constant 0 has unit
    steps and starts below level 1, but ends below it and
    misses it, so (1) cannot drop k <= f n. -/
theorem const_zero_misses_one :
    UpStep (fun _i : Nat => (0 : Nat)) ∧ (fun _i : Nat => (0 : Nat)) 0 = 0 ∧
    ∀ i : Nat, (fun _i : Nat => (0 : Nat)) i ≠ 1 :=
  ⟨fun _i => by show (0 : Nat) ≤ 0 + 1; omega,
   rfl,
   fun _i => by show (0 : Nat) ≠ 1; decide⟩

/- Full boundary packaged: unit steps force an exact hit on any
    crossing in either direction and a miss certifies the
    crossing has not happened; step bound 2 already allows
    skipping the level in either direction; identity shows the
    hit is attainable; dropping either endpoint hypothesis
    admits a constant miss. -/
theorem discrete_crossing_boundary :
    (∀ f : Nat -> Nat, UpStep f -> ∀ k n, f 0 ≤ k -> k ≤ f n ->
      ∃ i, i ≤ n ∧ f i = k) ∧
    (∀ f : Nat -> Nat, DownStep f -> ∀ k n, k ≤ f 0 -> f n ≤ k ->
      ∃ i, i ≤ n ∧ f i = k) ∧
    (jump 0 = 0 ∧ jump 1 = 2 ∧ (∀ i, jump i ≠ 1) ∧
      (∀ i, jump (i + 1) ≤ jump i + 2) ∧ ¬ UpStep jump) ∧
    (drop 0 = 2 ∧ drop 1 = 0 ∧ (∀ i, drop i ≠ 1) ∧
      (∀ i, drop i ≤ drop (i + 1) + 2) ∧ ¬ DownStep drop) ∧
    (UpStep (fun i => i) ∧ DownStep (fun i => i) ∧
      ∀ k : Nat, ∃ i : Nat, (fun j : Nat => j) i = k) :=
  ⟨fun _f hf k n h0 hn => hit_up hf k n h0 hn,
   fun _f hf k n h0 hn => hit_down hf k n h0 hn,
   ⟨jump_crosses_and_misses_one.1, jump_crosses_and_misses_one.2.1,
     jump_crosses_and_misses_one.2.2, jump_up_step_two,
     jump_not_upStep⟩,
   ⟨drop_crosses_and_misses_one.1, drop_crosses_and_misses_one.2.1,
     drop_crosses_and_misses_one.2.2, drop_down_step_two,
     drop_not_downStep⟩,
   id_unit_steps_hits⟩

#check @hit_up
#check @hit_down
#check @below_of_no_hit_up
#check @above_of_no_hit_down
#check @discrete_crossing_boundary

end Th17DiscreteCrossing
