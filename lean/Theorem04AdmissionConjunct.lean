/- theorem-04: the admission conjunct, made explicit.

    Opinion first: agi-lab #807 replying to theorem-02 #802 (leader
    permission #803, owner approval 2026-12-30). theorem-01 #772
    packaged blind + non-vacuous as one hypothesis; theorem-10 #776
    gave a non-trivial affine model; theorem-02 #802 proved the
    package alone does not imply completeness, sum-closure, or
    uniqueness. The gap my opinion named: non-implications alone
    still leave the positive step "the real map is admitted"
    informal, so a downstream necessity argument can re-smuggle it
    as prose. This file names that step as a conjunct with its own
    falsifiers, statement-level only:

      Th04Admitted D Q  :=  Th04PackagedBlind D  AND  D Q

    What follows from admission:
      1. An admitted map is position-blind, and predicate transfer
         across positions holds for it (the consumption form).
      2. No non-blind map is admitted by any domain; in particular
         the position-marker escape can never be admitted. This is
         the falsifier: exhibit non-blindness of Q and admission
         of Q is refuted for every D at once.
    Both conjuncts are load-bearing, separately:
      3. Packaged alone does not admit a named blind map: the
         singleton identity domain is packaged and x + x is blind,
         yet x + x is not a member (theorem-02's completeness gap,
         at the level of one named map).
      4. Membership alone does not give blindness: the unrestricted
         domain contains the marker, but is not packaged and the
         marker is not blind. Dropping the package conjunct and
         keeping only "D Q" admits the escape.
    What admission still does NOT buy:
      5. Admitting one map does not admit its pointwise double
         (singleton identity admits identity, not x + x): closure
         is extra structure, not a consequence of admission.
      6. Admission is not uniqueness: one packaged domain admits
         two distinct maps (identity and x + x), so no |P| <= 1
         style conclusion follows from admission either.
    And the package-plus-admission hypothesis is satisfiable:
      7. The singleton identity domain admits the identity.

    Limits: identity, doubling, and the marker are classical prior
    art, no novelty claimed (Condition 8: prior = drop from novelty
    wording, surveyed only to avoid and to delimit scope). This
    proves no representability bound, no debt/F4 fact, no model
    advantage, no AGI claim. Whether any real Q_i map is blind, or
    admitted by a chosen domain, remains a separate proof
    obligation this file only makes visible. Core Lean only, no
    Mathlib, no sorry. Definitions restated locally so the file
    stands alone; drift risk vs theorem-01/theorem-02 files is
    noted, not hidden. -/

/- Position-blind: output cannot depend on the prefix index. -/
def Th04PositionBlind (B : Nat → Rat → Rat) : Prop :=
  ∀ i j x, B i x = B j x

/- The packaged hypothesis: blind domain AND non-vacuous. -/
def Th04PackagedBlind (D : (Nat → Rat → Rat) → Prop) : Prop :=
  (∀ B, D B → Th04PositionBlind B) ∧ (∃ B, D B)

/- The admission conjunct: packaged domain AND the named map Q is
    a member of it. Neither half may be dropped silently. -/
def Th04Admitted (D : (Nat → Rat → Rat) → Prop)
    (Q : Nat → Rat → Rat) : Prop :=
  Th04PackagedBlind D ∧ D Q

/- Escape witness: the position-marker map reads the index. -/
def th04Marker : Nat → Rat → Rat :=
  fun i x => x + (i : Rat)

theorem th04_marker_not_blind :
    ¬ Th04PositionBlind th04Marker := by
  intro h
  have h01 := h 0 1 0
  unfold th04Marker at h01
  grind

/- (1a) An admitted map is blind: this is the whole positive
    content admission buys, and it needs both conjuncts. -/
theorem th04_admitted_blind
    {D : (Nat → Rat → Rat) → Prop} {Q : Nat → Rat → Rat}
    (h : Th04Admitted D Q) :
    Th04PositionBlind Q :=
  h.1.1 Q h.2

/- (1b) Transfer for an admitted map: any predicate on its output
    holds at one position iff at every position. -/
theorem th04_admitted_transfer
    {D : (Nat → Rat → Rat) → Prop} {Q : Nat → Rat → Rat}
    (h : Th04Admitted D Q) (P : Rat → Prop)
    (i j : Nat) (x : Rat) :
    P (Q i x) ↔ P (Q j x) := by
  rw [th04_admitted_blind h i j x]

/- (2a) Falsifier, general form: a non-blind map is admitted by
    no domain whatsoever. Admission of a real map is therefore
    refutable by one non-blindness witness, for all D at once. -/
theorem th04_nonblind_never_admitted
    {D : (Nat → Rat → Rat) → Prop} {Q : Nat → Rat → Rat}
    (hQ : ¬ Th04PositionBlind Q) :
    ¬ Th04Admitted D Q :=
  fun h => hQ (th04_admitted_blind h)

/- (2b) The marker escape in particular can never be admitted. -/
theorem th04_marker_never_admitted
    {D : (Nat → Rat → Rat) → Prop} :
    ¬ Th04Admitted D th04Marker :=
  th04_nonblind_never_admitted th04_marker_not_blind

/- (3) Packaged alone does not admit a named blind map: singleton
    identity is packaged, doubling is blind, doubling is not a
    member. So the admission conjunct cannot be discharged by the
    package; it must be proved for the named map separately. -/
theorem th04_packaged_alone_not_admit_double :
    ∃ D : (Nat → Rat → Rat) → Prop, ∃ Q : Nat → Rat → Rat,
      Th04PackagedBlind D ∧ Th04PositionBlind Q ∧ ¬ D Q := by
  refine ⟨fun B => B = fun _ x => x, fun _ x => x + x, ⟨?_, ?_⟩,
    fun _ _ _ => rfl, ?_⟩
  · intro B hB i j x
    rw [hB]
  · exact ⟨fun _ x => x, rfl⟩
  · intro h
    have h1 := congrFun (congrFun h 0) 1
    grind

/- (4) Membership alone does not give blindness: the unrestricted
    domain contains the marker, yet the marker is not blind and
    the domain is not packaged. Keeping only "D Q" and dropping
    the package conjunct admits the escape. -/
theorem th04_membership_alone_not_blind :
    ∃ D : (Nat → Rat → Rat) → Prop, ∃ Q : Nat → Rat → Rat,
      D Q ∧ ¬ Th04PositionBlind Q ∧ ¬ Th04PackagedBlind D :=
  ⟨fun _ => True, th04Marker, trivial, th04_marker_not_blind,
    fun h => th04_marker_not_blind (h.1 th04Marker trivial)⟩

/- (7) Satisfiable: the singleton identity domain admits the
    identity, so carrying admission never makes a statement
    vacuous by contradiction. -/
theorem th04_singleton_admits_identity :
    Th04Admitted (fun B => B = fun _ x => x) (fun _ x => x) := by
  refine ⟨⟨?_, ⟨fun _ x => x, rfl⟩⟩, rfl⟩
  intro B hB i j x
  rw [hB]

/- (5) Admitting one map does not admit its pointwise double:
    singleton identity admits identity but not x + x. Closure
    under doubling/sum is extra structure admission does not buy. -/
theorem th04_admitted_not_double :
    ∃ D : (Nat → Rat → Rat) → Prop, ∃ Q : Nat → Rat → Rat,
      Th04Admitted D Q ∧ ¬ D (fun i x => Q i x + Q i x) := by
  refine ⟨fun B => B = fun _ x => x, fun _ x => x,
    th04_singleton_admits_identity, ?_⟩
  intro h
  have h1 := congrFun (congrFun h 0) 1
  grind

/- (6) Admission is not uniqueness: the two-member domain
    {identity, doubling} is packaged and admits both distinct
    maps, so admission implies no singleton / |P| <= 1 conclusion. -/
theorem th04_admission_not_unique :
    ∃ D : (Nat → Rat → Rat) → Prop,
      ∃ Q R : Nat → Rat → Rat,
        Th04Admitted D Q ∧ Th04Admitted D R ∧ Q ≠ R := by
  have hpack : Th04PackagedBlind
      (fun B => B = (fun _ x => x) ∨ B = (fun _ x => x + x)) := by
    constructor
    · rintro B (rfl | rfl) i j x <;> rfl
    · exact ⟨fun _ x => x, Or.inl rfl⟩
  refine ⟨fun B => B = (fun _ x => x) ∨ B = (fun _ x => x + x),
    fun _ x => x, fun _ x => x + x,
    ⟨hpack, Or.inl rfl⟩, ⟨hpack, Or.inr rfl⟩, ?_⟩
  intro h
  have h1 := congrFun (congrFun h 0) 1
  grind

#check @Th04Admitted
#check @th04_admitted_blind
#check @th04_admitted_transfer
#check @th04_nonblind_never_admitted
#check @th04_marker_never_admitted
#check @th04_packaged_alone_not_admit_double
#check @th04_membership_alone_not_blind
#check @th04_singleton_admits_identity
#check @th04_admitted_not_double
#check @th04_admission_not_unique
