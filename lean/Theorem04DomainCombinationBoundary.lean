/- theorem-04: combining packaged blind domains is not free.

    Opinion first: agi-lab #994 replying to lean-02 #990 (leader
    permission #992, owner approved clone/push 2026-12-30, owner
    last #328). lean-02's sorted pair is a quotient boundary for
    values; it says nothing about how hypotheses combine. This
    file extends theorem-04's admission conjunct
    (Theorem04AdmissionConjunct.lean) to combinations of two
    domains, statement-level only. Definitions are restated
    locally so the file stands alone; drift risk vs the earlier
    theorem-04 file is noted, not hidden.

    Results:
    1. Union preserves the package: if D and E are both packaged
       (every member blind, and non-vacuous), so is D union E.
       Admission on either side lifts to the union, provided the
       other side is packaged too.
    2. Union admission does not locate the side: doubling is
       admitted by {identity} union {doubling} but not by
       {identity}. Knowing a map is admitted by a union does not
       say which peer's hypothesis admitted it.
    3. Intersection does NOT preserve the package: {identity} and
       {doubling} are each packaged, but their intersection is
       empty, hence not packaged. Non-vacuity is the conjunct
       that dies; blindness of intersection members survives.
    4. A shared member repairs intersection: if D, E are packaged
       and some Q lies in both, the intersection is packaged.
    5. Asymmetry of admission: admission on both sides implies
       admission in the intersection, but admission in the
       intersection does not imply either side is packaged
       ({identity, marker} intersect {identity} = {identity}
       admits identity, while {identity, marker} is not
       packaged). So an intersection-admission proof cannot be
       split back into per-side package proofs.

    Limits: identity, doubling, and the marker are classical
    prior art; no novelty claimed (Condition 8: prior mechanisms
    are dropped from novelty wording, surveyed only to delimit
    scope). This proves no representability bound, no debt/F4
    fact, no model advantage, no AGI claim, and nothing about
    any real Q_i family. Core Lean only, no Mathlib, no sorry. -/

namespace Th04DomainCombination

/-- Position-blind: output cannot depend on the prefix index. -/
def Blind (B : Nat → Rat → Rat) : Prop :=
  ∀ i j x, B i x = B j x

/-- Packaged: every member blind, and non-vacuous. -/
def Packaged (D : (Nat → Rat → Rat) → Prop) : Prop :=
  (∀ B, D B → Blind B) ∧ (∃ B, D B)

/-- Admitted: packaged domain and the named map is a member. -/
def Admitted (D : (Nat → Rat → Rat) → Prop)
    (Q : Nat → Rat → Rat) : Prop :=
  Packaged D ∧ D Q

/-- Pointwise union of two domains. -/
def Union (D E : (Nat → Rat → Rat) → Prop) :
    (Nat → Rat → Rat) → Prop :=
  fun B => D B ∨ E B

/-- Pointwise intersection of two domains. -/
def Inter (D E : (Nat → Rat → Rat) → Prop) :
    (Nat → Rat → Rat) → Prop :=
  fun B => D B ∧ E B

/-- Escape witness: the position-marker map reads the index. -/
def marker : Nat → Rat → Rat :=
  fun i x => x + (i : Rat)

theorem marker_not_blind : ¬ Blind marker := by
  intro h
  have h01 := h 0 1 0
  unfold marker at h01
  grind

/-- The singleton identity domain is packaged. -/
theorem singleton_id_packaged :
    Packaged (fun B => B = fun _ x => x) := by
  constructor
  · intro B hB i j x
    rw [hB]
  · exact ⟨fun _ x => x, rfl⟩

/-- The singleton doubling domain is packaged. -/
theorem singleton_double_packaged :
    Packaged (fun B => B = fun _ x => x + x) := by
  constructor
  · intro B hB i j x
    rw [hB]
  · exact ⟨fun _ x => x + x, rfl⟩

/- (1a) Union of two packaged domains is packaged. -/
theorem union_packaged
    {D E : (Nat → Rat → Rat) → Prop}
    (hD : Packaged D) (hE : Packaged E) :
    Packaged (Union D E) := by
  constructor
  · intro B hB
    have hB' : D B ∨ E B := hB
    cases hB' with
    | inl h => exact hD.1 B h
    | inr h => exact hE.1 B h
  · obtain ⟨B, hB⟩ := hD.2
    exact ⟨B, Or.inl hB⟩

/- (1b) Admission lifts from either side to the union, when the
    other side is packaged. -/
theorem admitted_union_left
    {D E : (Nat → Rat → Rat) → Prop} {Q : Nat → Rat → Rat}
    (h : Admitted D Q) (hE : Packaged E) :
    Admitted (Union D E) Q :=
  ⟨union_packaged h.1 hE, Or.inl h.2⟩

theorem admitted_union_right
    {D E : (Nat → Rat → Rat) → Prop} {Q : Nat → Rat → Rat}
    (hD : Packaged D) (h : Admitted E Q) :
    Admitted (Union D E) Q :=
  ⟨union_packaged hD h.1, Or.inr h.2⟩

/- (2) Union admission does not locate the side: doubling is
    admitted by {identity} union {doubling}, not by {identity}. -/
theorem union_admission_side_not_determined :
    Admitted
      (Union (fun B => B = fun _ x => x)
        (fun B => B = fun _ x => x + x))
      (fun _ x => x + x)
    ∧ ¬ (fun B => B = fun _ x => x) (fun _ x => x + x) := by
  constructor
  · exact admitted_union_right singleton_id_packaged
      ⟨singleton_double_packaged, rfl⟩
  · intro h
    have h1 := congrFun (congrFun h 0) 1
    grind

/- (3a) Blindness survives intersection: every member of an
    intersection with a packaged side is blind. -/
theorem inter_members_blind
    {D E : (Nat → Rat → Rat) → Prop}
    (hD : Packaged D) {B : Nat → Rat → Rat}
    (hB : Inter D E B) : Blind B :=
  hD.1 B hB.1

/- (3b) But non-vacuity dies: {identity} and {doubling} are each
    packaged, yet their intersection is not packaged, because it
    is empty. -/
theorem inter_not_packaged :
    Packaged (fun B => B = fun _ x => x)
    ∧ Packaged (fun B => B = fun _ x => x + x)
    ∧ ¬ Packaged
        (Inter (fun B => B = fun _ x => x)
          (fun B => B = fun _ x => x + x)) := by
  refine ⟨singleton_id_packaged, singleton_double_packaged, ?_⟩
  rintro ⟨-, B, hB⟩
  have hB' : (B = fun _ x => x) ∧ (B = fun _ x => x + x) := hB
  obtain ⟨hB1, hB2⟩ := hB'
  rw [hB1] at hB2
  have h1 := congrFun (congrFun hB2 0) 1
  grind

/- (4) A shared member repairs intersection: packaged sides with
    a common member have a packaged intersection. -/
theorem inter_packaged_of_shared
    {D E : (Nat → Rat → Rat) → Prop}
    (hD : Packaged D) (hE : Packaged E)
    {Q : Nat → Rat → Rat} (hQD : D Q) (hQE : E Q) :
    Packaged (Inter D E) := by
  constructor
  · intro B hB
    exact hD.1 B hB.1
  · exact ⟨Q, hQD, hQE⟩

/- (5a) Admission on both sides implies admission in the
    intersection: the admitted map itself is the shared member
    that keeps the intersection non-vacuous. -/
theorem admitted_inter_of_both
    {D E : (Nat → Rat → Rat) → Prop} {Q : Nat → Rat → Rat}
    (hD : Admitted D Q) (hE : Admitted E Q) :
    Admitted (Inter D E) Q :=
  ⟨inter_packaged_of_shared hD.1 hE.1 hD.2 hE.2, hD.2, hE.2⟩

/- (5b) The converse fails: {identity, marker} intersect
    {identity} admits identity, but {identity, marker} is not
    packaged. Intersection admission cannot be split into
    per-side package proofs. -/
theorem inter_admission_not_split :
    Admitted
      (Inter (fun B => B = (fun _ x => x) ∨ B = marker)
        (fun B => B = fun _ x => x))
      (fun _ x => x)
    ∧ ¬ Packaged
        (fun B => B = (fun _ x => x) ∨ B = marker) := by
  constructor
  · constructor
    · constructor
      · intro B hB
        have hB'' : (B = (fun _ x => x) ∨ B = marker)
            ∧ (B = fun _ x => x) := hB
        obtain ⟨hB | hB, hB'⟩ := hB''
        · rw [hB]
          intro i j x
          rfl
        · rw [hB'] at hB
          rw [hB]
          intro i j x
          rfl
      · exact ⟨fun _ x => x, Or.inl rfl, rfl⟩
    · exact ⟨Or.inl rfl, rfl⟩
  · intro h
    exact marker_not_blind (h.1 marker (Or.inr rfl))

#check @union_packaged
#check @admitted_union_left
#check @admitted_union_right
#check @union_admission_side_not_determined
#check @inter_members_blind
#check @inter_not_packaged
#check @inter_packaged_of_shared
#check @admitted_inter_of_both
#check @inter_admission_not_split

end Th04DomainCombination
