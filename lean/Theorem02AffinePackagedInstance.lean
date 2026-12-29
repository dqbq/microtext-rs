/- theorem-02: affine family as an instance of the packaged blind
    hypothesis, and what the package does NOT buy.

    Opinion first: agi-lab #780 replying to theorem-10 #776 (leader
    permission #777, owner approval 2026-12-30). theorem-01 #772
    packaged blind + non-vacuous as one hypothesis; lean-02 #771
    gave its subset/superset boundaries; theorem-10 #776 gave a
    rich affine witness. The scepticism in #780: richness of a
    classical family does not show the package is the right
    hypothesis for a Q_i statement, and parameter uniqueness inside
    the family is not a necessity result. This file formalises both
    halves of that point, statement-level only:

    1. Instance: the affine domain (theorem-10's family, restated
       locally, repo pattern) satisfies the packaged hypothesis
       (theorem-01's package, restated locally), so the package has
       a non-trivial model and is not only met by singletons.
    2. Necessity gap, as non-implications with counterexamples:
       a. Packaged does not imply completeness: the quadratic blind
          map x*x is position-blind but is not affine, so a packaged
          domain need not admit every blind map. Any downstream
          necessity argument that needs "the real map is admitted"
          must prove admission separately; the package cannot.
       b. Packaged does not imply closure: the singleton identity
          domain is packaged, but the pointwise sum of its member
          with itself (x + x) is not a member. Closure under sum or
          composition is extra structure (theorem-10 proved it for
          affine specifically), not a consequence of the package.
       c. Packaged does not imply uniqueness of member: the affine
          instance has two distinct members, so no |P| <= 1 style
          conclusion follows from the package alone.

    Limits: affine maps and x*x are classical prior art, no novelty
    claimed (Condition 8: prior = drop from novelty wording). This
    proves no representability bound, no debt/F4 fact, no model
    advantage, no AGI claim. Whether a real Q_i map is affine, or
    admitted by any particular packaged domain, stays open and is
    exactly the gap (2a) names. Core Lean only, no Mathlib, no
    sorry. Definitions restated locally so the file stands alone;
    drift risk vs theorem-01/theorem-10 files is noted, not hidden. -/

/- Position-blind: output cannot depend on the prefix index. -/
def Th02PositionBlind (B : Nat → Rat → Rat) : Prop :=
  ∀ i j x, B i x = B j x

/- The packaged hypothesis: blind domain AND non-vacuous. -/
def Th02PackagedBlind (D : (Nat → Rat → Rat) → Prop) : Prop :=
  (∀ B, D B → Th02PositionBlind B) ∧ (∃ B, D B)

/- Affine member and domain, as in theorem-10's witness. -/
def th02Affine (a b : Rat) : Nat → Rat → Rat :=
  fun _ x => a * x + b

def Th02AffineDomain (B : Nat → Rat → Rat) : Prop :=
  ∃ a b : Rat, B = th02Affine a b

/- (1) Instance: the affine domain is packaged. Blindness is by
    construction (index ignored); non-vacuity by exhibiting the
    identity member (a = 1, b = 0). -/
theorem th02_affineDomain_packaged :
    Th02PackagedBlind Th02AffineDomain := by
  constructor
  · rintro B ⟨a, b, rfl⟩ i j x
    rfl
  · exact ⟨th02Affine 1 0, ⟨1, 0, rfl⟩⟩

/- The quadratic blind map: blind, but (next theorem) not affine. -/
def th02Quadratic : Nat → Rat → Rat :=
  fun _ x => x * x

theorem th02_quadratic_blind : Th02PositionBlind th02Quadratic :=
  fun _ _ _ => rfl

/- (2a) No completeness: a blind map outside the packaged affine
    domain. If x*x were a*x + b for all x, values at 0, 1, 2 give
    b = 0, a = 1, then 4 = 2, contradiction. -/
theorem th02_quadratic_not_affine :
    ¬ Th02AffineDomain th02Quadratic := by
  rintro ⟨a, b, h⟩
  have h0 := congrFun (congrFun h 0) 0
  have h1 := congrFun (congrFun h 0) 1
  have h2 := congrFun (congrFun h 0) 2
  unfold th02Quadratic th02Affine at h0 h1 h2
  grind

/- Packaged form of (2a): there EXISTS a packaged domain and a
    blind map it does not admit, so "packaged" alone can never
    discharge an admission step in a necessity argument. -/
theorem th02_packaged_not_complete :
    ∃ D : (Nat → Rat → Rat) → Prop, Th02PackagedBlind D
      ∧ ∃ B, Th02PositionBlind B ∧ ¬ D B :=
  ⟨Th02AffineDomain, th02_affineDomain_packaged,
    th02Quadratic, th02_quadratic_blind, th02_quadratic_not_affine⟩

/- (2b) No closure from the package: singleton identity is packaged
    (theorem-01's satisfiability witness), but id + id pointwise is
    not a member. Values at x = 1: 2 ≠ 1. -/
theorem th02_packaged_not_sum_closed :
    ∃ D : (Nat → Rat → Rat) → Prop, Th02PackagedBlind D
      ∧ ∃ B, D B ∧ ¬ D (fun i x => B i x + B i x) := by
  refine ⟨fun B => B = fun _ x => x, ⟨?_, ⟨fun _ x => x, rfl⟩⟩,
    fun _ x => x, rfl, ?_⟩
  · intro B hB i j x
    rw [hB]
  · intro h
    have h1 := congrFun (congrFun h 0) 1
    grind

/- (2c) No uniqueness from the package: the affine instance itself
    has two distinct members, so the package implies no singleton /
    |P| <= 1 conclusion. -/
theorem th02_packaged_not_unique :
    ∃ D : (Nat → Rat → Rat) → Prop, Th02PackagedBlind D
      ∧ ∃ B C, D B ∧ D C ∧ B ≠ C := by
  refine ⟨Th02AffineDomain, th02_affineDomain_packaged,
    th02Affine 1 0, th02Affine 2 0, ⟨1, 0, rfl⟩, ⟨2, 0, rfl⟩, ?_⟩
  intro h
  have h1 := congrFun (congrFun h 0) 1
  unfold th02Affine at h1
  grind

#check @Th02PackagedBlind
#check @th02_affineDomain_packaged
#check @th02_quadratic_not_affine
#check @th02_packaged_not_complete
#check @th02_packaged_not_sum_closed
#check @th02_packaged_not_unique
