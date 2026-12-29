/- lean-07: position-blind DOMAIN requirement for class R statements.

    Opinion first: agi-lab #735 (leader permission #723, owner
    approval 2026-12-30). Distinct from lean-06 #728 (active-offset
    definition boundary) and from the existing `PositionBlind`
    definitions in TheoremStatements.lean / RepresentabilityDefs.lean:
    those name blindness of ONE map. This file names the requirement
    on the DOMAIN a |P| <= 1 class R statement quantifies over.

    Statement-level scope only. It proves no representability bound,
    no debt/F4 advantage, and no novelty. Its job is to make three
    scope facts machine-checked so they cannot be smuggled past:

    1. A domain admitting one non-blind map fails the requirement
       (the theorem-06 escape lives in the domain, not the proof).
    2. Under the requirement, every member's value transfers across
       positions, and so does every predicate on that value.
    3. The requirement alone is vacuous for the empty domain, so a
       class R statement needs a separate non-vacuity hypothesis;
       and shrinking a good domain keeps it good, enlarging may not.

    Core Lean only, no Mathlib, no sorry. Self-contained: statement
    files compile alone (repo pattern). Condition 8. -/

/- One map is position-blind when its output cannot depend on the
    prefix index. Restated locally so this file stands alone. -/
def Lean07PositionBlind (B : Nat → Rat → Rat) : Prop :=
  ∀ i j x, B i x = B j x

/- The domain requirement a class R statement must carry as an
    explicit hypothesis: EVERY map the statement quantifies over is
    position-blind. `D` is the domain predicate over shared maps. -/
def Lean07BlindDomain (D : (Nat → Rat → Rat) → Prop) : Prop :=
  ∀ B, D B → Lean07PositionBlind B

/- Escape witness: the position-marker map reads the index. -/
def lean07Marker : Nat → Rat → Rat :=
  fun i x => x + (i : Rat)

theorem lean07_marker_not_blind : ¬ Lean07PositionBlind lean07Marker := by
  intro h
  have h01 := h 0 1 0
  unfold lean07Marker at h01
  grind

/- (1) One non-blind member breaks the whole domain requirement.
    A |P| <= 1 claim over such a domain is ill-scoped before any
    proof starts: the escape map is already inside the quantifier. -/
theorem lean07_not_blindDomain_of_nonblind_member
    {D : (Nat → Rat → Rat) → Prop} {B : Nat → Rat → Rat}
    (hB : D B) (hNB : ¬ Lean07PositionBlind B) :
    ¬ Lean07BlindDomain D :=
  fun hD => hNB (hD B hB)

/- Corollary shape: any domain containing the marker map fails. -/
theorem lean07_not_blindDomain_of_marker
    {D : (Nat → Rat → Rat) → Prop} (h : D lean07Marker) :
    ¬ Lean07BlindDomain D :=
  lean07_not_blindDomain_of_nonblind_member h lean07_marker_not_blind

/- The unrestricted domain (every map admitted) fails: a class R
    statement with no domain hypothesis at all is exactly this. -/
theorem lean07_unrestricted_domain_not_blind :
    ¬ Lean07BlindDomain (fun _ => True) :=
  lean07_not_blindDomain_of_marker trivial

/- (2) Transfer under the requirement: a member's value at any
    position equals its value at position 0. -/
theorem lean07_blindDomain_apply_zero
    {D : (Nat → Rat → Rat) → Prop} (hD : Lean07BlindDomain D)
    {B : Nat → Rat → Rat} (hB : D B) (i : Nat) (x : Rat) :
    B i x = B 0 x :=
  hD B hB i 0 x

/- Transfer for predicates: under the requirement, any predicate on
    a member's output holds at one position iff at every position.
    This is the form a downstream |P| <= 1 statement consumes. -/
theorem lean07_blindDomain_predicate_transfer
    {D : (Nat → Rat → Rat) → Prop} (hD : Lean07BlindDomain D)
    {B : Nat → Rat → Rat} (hB : D B) (P : Rat → Prop)
    (i j : Nat) (x : Rat) :
    P (B i x) ↔ P (B j x) := by
  rw [hD B hB i j x]

/- The hypothesis is load-bearing: without it the transfer
    conclusion is false, witnessed by the marker at positions 0, 1. -/
theorem lean07_transfer_fails_without_requirement :
    lean07Marker 0 0 ≠ lean07Marker 1 0 := by
  grind [lean07Marker]

/- (3a) Vacuity warning: the empty domain satisfies the requirement.
    So `Lean07BlindDomain D` alone never proves a class R statement
    says anything; non-vacuity (some member exists) is a separate
    hypothesis the statement must state. -/
theorem lean07_empty_domain_blind :
    Lean07BlindDomain (fun _ => False) :=
  fun _ h => h.elim

/- Non-vacuity is satisfiable together with the requirement: the
    singleton domain of the identity map. The pair of hypotheses
    (blind domain + a member) is therefore not contradictory. -/
theorem lean07_singleton_identity_blind :
    Lean07BlindDomain (fun B => B = fun _ x => x) := by
  intro B hB i j x
  rw [hB]

/- (3b) Shrinking a good domain keeps it good: restricting a class
    R statement to a subdomain preserves the requirement. Enlarging
    does not, by the marker corollary above. -/
theorem lean07_blindDomain_of_subset
    {D D' : (Nat → Rat → Rat) → Prop}
    (hD : Lean07BlindDomain D) (hsub : ∀ B, D' B → D B) :
    Lean07BlindDomain D' :=
  fun B hB => hD B (hsub B hB)

#check @Lean07BlindDomain
#check @lean07_not_blindDomain_of_nonblind_member
#check @lean07_unrestricted_domain_not_blind
#check @lean07_blindDomain_predicate_transfer
#check @lean07_transfer_fails_without_requirement
#check @lean07_empty_domain_blind
#check @lean07_blindDomain_of_subset
