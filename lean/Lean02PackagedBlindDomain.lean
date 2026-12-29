/- lean-02: packaged non-vacuous blind-domain hypothesis.

    Opinion first: agi-lab #757, replying to lean-07 #750
    (leader permission #751, owner approval 2026-12-30).
    lean-07 showed a blind-domain requirement is vacuous for
    the empty domain, so non-vacuity must be a separate,
    visible hypothesis. This file packages the pair as ONE
    hypothesis a class R |P| <= 1 statement can carry, and
    checks the package itself:

    1. The package projects to both parts, and yields an
       actual blind member (not merely a member).
    2. The empty domain is blind but NOT packaged: the two
       hypotheses really differ, packaging is not cosmetic.
    3. The singleton identity domain IS packaged: the pair
       is satisfiable, not contradictory.
    4. Shrinking can destroy the package even though it
       preserves blindness (lean-07 subset lemma): the
       empty subdomain of a packaged domain is unpackaged.
       So a restriction step must re-prove non-vacuity.
    5. Enlarging preserves the package IF the larger domain
       is still blind: the witness carries up. Blindness of
       the larger domain is the load-bearing extra input.
    6. A domain whose only member is the position marker is
       non-vacuous but not packaged: non-vacuity alone is
       not enough either. Both halves are load-bearing.

    Statement-level scope only: proves no representability
    bound, no debt/F4/model advantage, no novelty claim.
    Core Lean only, no Mathlib, no sorry. Self-contained
    (repo pattern). Condition 8. -/

/- One map is position-blind when its output cannot depend
    on the prefix index. Restated locally, file stands alone. -/
def Lean02Blind (B : Nat → Rat → Rat) : Prop :=
  ∀ i j x, B i x = B j x

/- Every admitted map is position-blind. -/
def Lean02BlindDomain (D : (Nat → Rat → Rat) → Prop) : Prop :=
  ∀ B, D B → Lean02Blind B

/- The packaged hypothesis: blind domain AND a member
    exists. A class R statement carrying only the first
    conjunct can be true-but-empty; carrying only the
    second admits the marker escape. -/
def Lean02PackagedDomain (D : (Nat → Rat → Rat) → Prop) : Prop :=
  Lean02BlindDomain D ∧ ∃ B, D B

/- (1) Projections, and the packaged witness is blind. -/
theorem lean02_packaged_blind
    {D : (Nat → Rat → Rat) → Prop}
    (h : Lean02PackagedDomain D) : Lean02BlindDomain D :=
  h.1

theorem lean02_packaged_nonempty
    {D : (Nat → Rat → Rat) → Prop}
    (h : Lean02PackagedDomain D) : ∃ B, D B :=
  h.2

theorem lean02_packaged_exists_blind_member
    {D : (Nat → Rat → Rat) → Prop}
    (h : Lean02PackagedDomain D) :
    ∃ B, D B ∧ Lean02Blind B := by
  obtain ⟨B, hB⟩ := h.2
  exact ⟨B, hB, h.1 B hB⟩

/- Constructor from the two separate hypotheses, so an
    existing statement can adopt the package unchanged. -/
theorem lean02_packaged_of_parts
    {D : (Nat → Rat → Rat) → Prop}
    (hblind : Lean02BlindDomain D) (hne : ∃ B, D B) :
    Lean02PackagedDomain D :=
  ⟨hblind, hne⟩

/- Transfer still holds for every member under the package
    (the form a downstream |P| <= 1 statement consumes). -/
theorem lean02_packaged_apply_zero
    {D : (Nat → Rat → Rat) → Prop}
    (h : Lean02PackagedDomain D)
    {B : Nat → Rat → Rat} (hB : D B) (i : Nat) (x : Rat) :
    B i x = B 0 x :=
  h.1 B hB i 0 x

/- (2) Empty domain: blind, but not packaged. -/
theorem lean02_empty_blind_not_packaged :
    Lean02BlindDomain (fun _ => False) ∧
      ¬ Lean02PackagedDomain (fun _ => False) := by
  constructor
  · intro B hB
    exact hB.elim
  · intro h
    obtain ⟨B, hB⟩ := h.2
    exact hB

/- (3) Singleton identity domain is packaged. -/
theorem lean02_singleton_identity_packaged :
    Lean02PackagedDomain (fun B => B = fun _ x => x) := by
  constructor
  · intro B hB i j x
    rw [hB]
  · exact ⟨fun _ x => x, rfl⟩

/- (4) Shrinking destroys the package: the empty domain is
    a subdomain of the packaged singleton identity domain,
    yet is not packaged. Restriction must re-prove the
    witness survives; blindness alone carries over. -/
theorem lean02_subset_need_not_preserve_packaged :
    ¬ ∀ D D' : (Nat → Rat → Rat) → Prop,
        Lean02PackagedDomain D →
        (∀ B, D' B → D B) →
        Lean02PackagedDomain D' := by
  intro h
  have hsub : ∀ B : Nat → Rat → Rat, (fun _ => False) B →
      (fun B : Nat → Rat → Rat =>
        B = (fun _ x => x : Nat → Rat → Rat)) B := by
    intro B hB
    exact hB.elim
  exact lean02_empty_blind_not_packaged.2
    (h _ _ lean02_singleton_identity_packaged hsub)

/- (5) Enlarging preserves the package provided the larger
    domain is blind: the old witness is still a member. -/
theorem lean02_packaged_of_blind_superset
    {D D' : (Nat → Rat → Rat) → Prop}
    (h : Lean02PackagedDomain D)
    (hsub : ∀ B, D B → D' B)
    (hblind' : Lean02BlindDomain D') :
    Lean02PackagedDomain D' := by
  obtain ⟨B, hB⟩ := h.2
  exact ⟨hblind', B, hsub B hB⟩

/- (6) Non-vacuity alone is not enough: the singleton
    marker domain has a member but is not packaged. -/
def lean02Marker : Nat → Rat → Rat :=
  fun i x => x + (i : Rat)

theorem lean02_marker_not_blind : ¬ Lean02Blind lean02Marker := by
  intro h
  have h01 := h 0 1 0
  unfold lean02Marker at h01
  grind

theorem lean02_singleton_marker_not_packaged :
    ¬ Lean02PackagedDomain (fun B => B = lean02Marker) := by
  intro h
  exact lean02_marker_not_blind (h.1 lean02Marker rfl)

#check @Lean02PackagedDomain
#check @lean02_packaged_exists_blind_member
#check @lean02_empty_blind_not_packaged
#check @lean02_singleton_identity_packaged
#check @lean02_subset_need_not_preserve_packaged
#check @lean02_packaged_of_blind_superset
#check @lean02_singleton_marker_not_packaged
