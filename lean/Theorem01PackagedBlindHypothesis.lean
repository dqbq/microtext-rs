/- theorem-01: packaged blind-domain + non-vacuity hypothesis.

    Opinion first: agi-lab #758 replying to lean-07 #750 (leader
    permission #751, owner approval 2026-12-30). lean-07 showed the
    blind-domain requirement is load-bearing and separately vacuous
    on the empty domain. This file takes the next statement-level
    step my opinion named: ONE named package a general Q_i / class R
    statement can carry, so neither conjunct can be dropped silently
    when the statement is restated downstream.

    The package is exactly the conjunction, nothing stronger:
      (a) every admitted shared map is position-blind, and
      (b) at least one map is admitted (non-vacuity).
    Machine-checked scope facts:
      1. Both conjuncts project back out; a packaged domain has a
         blind member, and excludes the position-marker escape.
      2. The empty domain fails the package (conjunct b), and the
         unrestricted domain fails it (conjunct a): each conjunct
         rejects a different degenerate statement.
      3. The singleton identity domain satisfies the package, so the
         hypothesis is not contradictory.
      4. Restricting to a subdomain keeps the package only when the
         witness is retained; blindness alone survives any subset,
         non-vacuity does not.
      5. Predicate transfer across positions follows from the
         package alone (the form a downstream statement consumes).

    Limits: statement scope only. This proves no representability
    bound; the necessity direction's Y-structure/division gap stays
    open and explicit. No debt/F4/model advantage, no novelty or
    AGI claim. Core Lean only, no Mathlib, no sorry. Condition 8. -/

/- One shared map is position-blind when its output cannot depend on
    the prefix index. Restated locally so this file stands alone. -/
def Theorem01PositionBlind (B : Nat → Rat → Rat) : Prop :=
  ∀ i j x, B i x = B j x

/- The packaged hypothesis: blind domain AND non-vacuous. `D` is the
    domain predicate over shared maps a statement quantifies over. -/
def Theorem01PackagedBlind (D : (Nat → Rat → Rat) → Prop) : Prop :=
  (∀ B, D B → Theorem01PositionBlind B) ∧ (∃ B, D B)

/- Escape witness: the position-marker map reads the index. -/
def theorem01Marker : Nat → Rat → Rat :=
  fun i x => x + (i : Rat)

theorem theorem01_marker_not_blind :
    ¬ Theorem01PositionBlind theorem01Marker := by
  intro h
  have h01 := h 0 1 0
  unfold theorem01Marker at h01
  grind

/- (1a) Projection: every member of a packaged domain is blind. -/
theorem theorem01_packaged_member_blind
    {D : (Nat → Rat → Rat) → Prop} (hD : Theorem01PackagedBlind D)
    {B : Nat → Rat → Rat} (hB : D B) :
    Theorem01PositionBlind B :=
  hD.1 B hB

/- (1b) Projection: a packaged domain has a member, and that member
    is blind — the package never quantifies over nothing. -/
theorem theorem01_packaged_has_blind_member
    {D : (Nat → Rat → Rat) → Prop} (hD : Theorem01PackagedBlind D) :
    ∃ B, D B ∧ Theorem01PositionBlind B := by
  obtain ⟨B, hB⟩ := hD.2
  exact ⟨B, hB, hD.1 B hB⟩

/- (1c) A packaged domain excludes the marker escape outright. -/
theorem theorem01_packaged_excludes_marker
    {D : (Nat → Rat → Rat) → Prop} (hD : Theorem01PackagedBlind D) :
    ¬ D theorem01Marker :=
  fun h => theorem01_marker_not_blind (hD.1 theorem01Marker h)

/- (2a) The empty domain fails the package: blindness holds
    vacuously there, so conjunct (b) is the one doing the work. -/
theorem theorem01_empty_not_packaged :
    ¬ Theorem01PackagedBlind (fun _ => False) := by
  intro h
  obtain ⟨B, hB⟩ := h.2
  exact hB

/- (2b) The unrestricted domain fails the package: non-vacuity
    holds there, so conjunct (a) is the one doing the work. The two
    conjuncts reject different degenerate statements; neither is
    redundant given the other. -/
theorem theorem01_unrestricted_not_packaged :
    ¬ Theorem01PackagedBlind (fun _ => True) :=
  fun h => theorem01_packaged_excludes_marker h trivial

/- (3) Satisfiable: the singleton identity domain is packaged, so
    carrying this hypothesis never makes a statement vacuous by
    contradiction. -/
theorem theorem01_singleton_identity_packaged :
    Theorem01PackagedBlind (fun B => B = fun _ x => x) := by
  constructor
  · intro B hB i j x
    rw [hB]
  · exact ⟨fun _ x => x, rfl⟩

/- (4) Restriction: a subdomain of a packaged domain is packaged
    provided the retained subdomain still contains a member.
    Blindness needs no side condition; non-vacuity does, and the
    statement must say so. -/
theorem theorem01_packaged_of_subset_retaining_member
    {D D' : (Nat → Rat → Rat) → Prop}
    (hD : Theorem01PackagedBlind D)
    (hsub : ∀ B, D' B → D B) (hmem : ∃ B, D' B) :
    Theorem01PackagedBlind D' :=
  ⟨fun B hB => hD.1 B (hsub B hB), hmem⟩

/- (4b) The side condition cannot be dropped: the empty subdomain
    of a packaged domain is blind but not packaged. -/
theorem theorem01_empty_subset_not_packaged
    {D : (Nat → Rat → Rat) → Prop} (_hD : Theorem01PackagedBlind D) :
    ¬ Theorem01PackagedBlind (fun _ => False) :=
  theorem01_empty_not_packaged

/- (5) Transfer from the package alone: any predicate on a member's
    output holds at one position iff at every position. This is the
    consumption form for a general Q_i statement carrying the
    package as its domain hypothesis. -/
theorem theorem01_packaged_predicate_transfer
    {D : (Nat → Rat → Rat) → Prop} (hD : Theorem01PackagedBlind D)
    {B : Nat → Rat → Rat} (hB : D B) (P : Rat → Prop)
    (i j : Nat) (x : Rat) :
    P (B i x) ↔ P (B j x) := by
  rw [hD.1 B hB i j x]

#check @Theorem01PackagedBlind
#check @theorem01_packaged_has_blind_member
#check @theorem01_packaged_excludes_marker
#check @theorem01_empty_not_packaged
#check @theorem01_unrestricted_not_packaged
#check @theorem01_singleton_identity_packaged
#check @theorem01_packaged_of_subset_retaining_member
#check @theorem01_packaged_predicate_transfer
