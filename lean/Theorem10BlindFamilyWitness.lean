/- theorem-10: a concrete non-trivial position-blind family.

    Opinion first: agi-lab #755 (replying to lean-07 #750, leader
    permission #751, owner approval 2026-12-30). lean-07 proved the
    blind-domain requirement is not contradictory (singleton identity
    domain) and not vacuous-only (empty domain satisfies it, so
    non-vacuity is a separate hypothesis). The limit I raised in
    #755: those two witnesses leave open whether any *rich* domain
    satisfies blind + non-vacuous together, or whether the packaged
    hypothesis is only ever met by trivial domains. This file closes
    that scope question with one explicit family.

    The family: affine maps B(i, x) = a * x + b, parameters (a, b)
    ranging over all of Rat x Rat, index i ignored by construction.

    1. Every member is position-blind, so the domain meets the
       blind-domain requirement in lean-07's sense (restated locally;
       statement files compile alone, repo pattern).
    2. The domain is non-vacuous and not a singleton: it contains
       pairwise distinct members, so blind + non-vacuous together
       do not force triviality.
    3. Parameters are recoverable from two values (at x = 0 and
       x = 1) and therefore unique: distinct parameter pairs give
       distinct members, so the family is genuinely two-parameter,
       not a relabelling of one map.
    4. The domain is closed under pointwise composition and
       pointwise sum of members, with explicit parameter laws, so
       it is a family one can compute inside, not a bare set.
    5. The position-marker escape map is NOT a member: richness did
       not smuggle the index back in.

    Limits, stated plainly: affine maps are classical, prior art;
    nothing here is a new mechanism and no novelty is claimed
    (Condition 8: prior = drop from novelty wording). This proves
    no representability bound, no |P| <= 1 statement, no debt/F4
    fact and no model advantage. It only witnesses that the
    blind + non-vacuous hypothesis package has a non-trivial
    model, so a future class R statement carrying that package is
    not quantifying over an empty or singleton world. Whether the
    maps a real statement needs are affine is a separate question
    this file does not touch. Core Lean only, no Mathlib, no sorry. -/

/- One map is position-blind when its output cannot depend on the
    prefix index. Restated locally so this file stands alone. -/
def Th10PositionBlind (B : Nat → Rat → Rat) : Prop :=
  ∀ i j x, B i x = B j x

/- The affine member with parameters (a, b): index ignored. -/
def th10Affine (a b : Rat) : Nat → Rat → Rat :=
  fun _ x => a * x + b

/- The domain: every affine member, all parameter pairs admitted. -/
def Th10AffineDomain (B : Nat → Rat → Rat) : Prop :=
  ∃ a b : Rat, B = th10Affine a b

/- (1) Every member is position-blind: the blind-domain
    requirement holds for this domain. -/
theorem th10_affineDomain_blind :
    ∀ B, Th10AffineDomain B → Th10PositionBlind B := by
  rintro B ⟨a, b, rfl⟩ i j x
  rfl

/- Membership is by exhibiting parameters; no side condition. -/
theorem th10_affine_mem (a b : Rat) :
    Th10AffineDomain (th10Affine a b) :=
  ⟨a, b, rfl⟩

/- (3a) Parameter recovery: b is the value at x = 0, and a + b is
    the value at x = 1, at any index. Two values determine a
    member completely. -/
theorem th10_affine_apply_zero (a b : Rat) (i : Nat) :
    th10Affine a b i 0 = b := by
  unfold th10Affine
  grind

theorem th10_affine_apply_one (a b : Rat) (i : Nat) :
    th10Affine a b i 1 = a + b := by
  unfold th10Affine
  grind

/- (3b) Parameters are unique: equal members have equal parameter
    pairs. So the parametrisation is injective and the family has
    as many members as Rat x Rat has pairs. -/
theorem th10_affine_params_unique {a b a' b' : Rat}
    (h : th10Affine a b = th10Affine a' b') :
    a = a' ∧ b = b' := by
  have h0 := congrFun (congrFun h 0) 0
  have h1 := congrFun (congrFun h 0) 1
  unfold th10Affine at h0 h1
  constructor <;> grind

/- (2) Non-triviality, packaged the way a class R statement would
    consume it: blind domain, a member exists, and the domain is
    not a singleton (two distinct members named explicitly). -/
theorem th10_affineDomain_nontrivial :
    (∀ B, Th10AffineDomain B → Th10PositionBlind B)
      ∧ ∃ B C, Th10AffineDomain B ∧ Th10AffineDomain C ∧ B ≠ C := by
  refine ⟨th10_affineDomain_blind, th10Affine 1 0, th10Affine 2 0,
    th10_affine_mem 1 0, th10_affine_mem 2 0, ?_⟩
  intro h
  have h1 := congrFun (congrFun h 0) 1
  unfold th10Affine at h1
  grind

/- (4a) Closure under pointwise composition, with the parameter
    law (a, b) after (a', b') = (a * a', a * b' + b). Composing
    blind members stays inside the family and stays blind. -/
theorem th10_affine_comp (a b a' b' : Rat) :
    (fun i x => th10Affine a b i (th10Affine a' b' i x))
      = th10Affine (a * a') (a * b' + b) := by
  funext i x
  unfold th10Affine
  grind

theorem th10_affineDomain_comp_closed
    {B C : Nat → Rat → Rat}
    (hB : Th10AffineDomain B) (hC : Th10AffineDomain C) :
    Th10AffineDomain (fun i x => B i (C i x)) := by
  obtain ⟨a, b, rfl⟩ := hB
  obtain ⟨a', b', rfl⟩ := hC
  exact ⟨a * a', a * b' + b, th10_affine_comp a b a' b'⟩

/- (4b) Closure under pointwise sum, parameter law componentwise.
    Together with composition this is enough structure to compute
    inside the family without leaving the blind domain. -/
theorem th10_affine_add (a b a' b' : Rat) :
    (fun i x => th10Affine a b i x + th10Affine a' b' i x)
      = th10Affine (a + a') (b + b') := by
  funext i x
  unfold th10Affine
  grind

theorem th10_affineDomain_add_closed
    {B C : Nat → Rat → Rat}
    (hB : Th10AffineDomain B) (hC : Th10AffineDomain C) :
    Th10AffineDomain (fun i x => B i x + C i x) := by
  obtain ⟨a, b, rfl⟩ := hB
  obtain ⟨a', b', rfl⟩ := hC
  exact ⟨a + a', b + b', th10_affine_add a b a' b'⟩

/- (5) The position-marker escape map is not a member: richness
    of the family did not readmit the index. If it were affine,
    its values at x = 0 would agree across indices; they do not. -/
theorem th10_marker_not_mem :
    ¬ Th10AffineDomain (fun i x => x + (i : Rat)) := by
  rintro ⟨a, b, h⟩
  have h0 := congrFun (congrFun h 0) 0
  have h1 := congrFun (congrFun h 1) 0
  unfold th10Affine at h0 h1
  grind

#check @Th10AffineDomain
#check @th10_affineDomain_blind
#check @th10_affine_params_unique
#check @th10_affineDomain_nontrivial
#check @th10_affineDomain_comp_closed
#check @th10_affineDomain_add_closed
#check @th10_marker_not_mem
