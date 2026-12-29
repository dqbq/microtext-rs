/- Structure of the determining-set family (lean-09).

    Opinion first: agi-lab #834 replying to lean-08 #828
    (leader permission latest brainGAS ~#829, owner approval
    2026-12-30). lean-08 named a determining set S as the
    explicit extra hypothesis uniqueness needs for a packaged
    blind domain, and showed determining is monotone in S.
    This file asks what shape the family of determining sets
    has, and the answer limits how that hypothesis may be
    used:

    - agreement on a union is agreement on both parts, and a
      union with any set preserves determining (the family is
      upward closed, as lean-08's monotonicity already said);
    - but the family is NOT closed under intersection, even
      for a packaged domain: for {constant 0, identity} every
      singleton {a} with a != 0 determines, yet {1} and {2}
      intersect in the empty condition, which does not;
    - consequently there is no least determining set in
      general: a least one would sit inside both {1} and {2},
      hence be empty, and empty agreement cannot separate
      the two members. Any uniqueness claim for a real Q_i
      family must exhibit a determining set; it cannot appeal
      to "the" minimal one, because minimal ones ({1}, {2},
      each proved minimal below) are incomparable.

    Distinct from lean-01 (active-offset monotonicity),
    lean-08 (determining-set basics, one/two-point agreement
    counterexamples), theorem-04 (admission conjunct) and
    theorem-05 (active-offset scaling): this is the lattice
    shape of the determining family itself. Statement-scope
    only: the counterexample domain is classical, prior art,
    no novelty claimed (Condition 8: prior mechanisms only
    to avoid). This proves no representability bound, no
    debt/F4 fact, no model advantage, no AGI claim. Whether
    any real Q_i family has a small determining set stays
    open. Core Lean only, no Mathlib, no sorry. Definitions
    restated locally so the file stands alone; drift risk vs
    lean-08 / theorem-01 files is noted, not hidden. -/

/- Position-blind: output cannot depend on the prefix index. -/
def Lean09DetBlind (B : Nat -> Rat -> Rat) : Prop :=
  ∀ i j x, B i x = B j x

/- The packaged hypothesis: blind domain AND non-vacuous. -/
def Lean09DetPackaged (D : (Nat -> Rat -> Rat) -> Prop) : Prop :=
  (∀ B, D B -> Lean09DetBlind B) ∧ (∃ B, D B)

/- Agreement of two maps on a set S of inputs, at index 0. -/
def Lean09DetAgreeOn (B C : Nat -> Rat -> Rat) (S : Rat -> Prop) :
    Prop :=
  ∀ x, S x -> B 0 x = C 0 x

/- S determines D: members of D agreeing on S are equal. -/
def Lean09DetDetermining (D : (Nat -> Rat -> Rat) -> Prop)
    (S : Rat -> Prop) : Prop :=
  ∀ B C, D B -> D C -> Lean09DetAgreeOn B C S -> B = C

/- The counterexample domain: constant 0 and identity. Both
    are blind, so the domain is packaged; its members differ
    at every nonzero input and agree only at x = 0. -/
def Lean09DetZeroId (B : Nat -> Rat -> Rat) : Prop :=
  B = (fun _ _ => 0) ∨ B = (fun _ x => x)

theorem lean09det_zero_id_packaged :
    Lean09DetPackaged Lean09DetZeroId := by
  constructor
  · intro B hB
    have hB' : B = (fun _ _ => 0) ∨ B = (fun _ x => x) := hB
    rcases hB' with rfl | rfl <;> intro i j x <;> rfl
  · exact ⟨fun _ _ => 0, Or.inl rfl⟩

/- Agreement on a union splits into agreement on each part,
    and conversely. This is the only lattice fact about
    agreement itself; everything below is about which sets
    determine. -/
theorem lean09det_agreeOn_union_iff {B C : Nat -> Rat -> Rat}
    {S T : Rat -> Prop} :
    Lean09DetAgreeOn B C (fun x => S x ∨ T x) ↔
      Lean09DetAgreeOn B C S ∧ Lean09DetAgreeOn B C T := by
  constructor
  · intro h
    exact ⟨fun x hx => h x (Or.inl hx),
      fun x hx => h x (Or.inr hx)⟩
  · intro h x hx
    rcases hx with hx | hx
    · exact h.1 x hx
    · exact h.2 x hx

/- A union with any set preserves determining: if S already
    determines D, so does S ∪ T. (Upward closure, restated in
    union form; lean-08 proved the superset form.) -/
theorem lean09det_union_determining
    {D : (Nat -> Rat -> Rat) -> Prop} {S T : Rat -> Prop}
    (hdet : Lean09DetDetermining D S) :
    Lean09DetDetermining D (fun x => S x ∨ T x) :=
  fun B C hB hC hagree =>
    hdet B C hB hC
      ((lean09det_agreeOn_union_iff.mp hagree).1)

/- Every nonzero singleton determines {0, id}: agreement at
    a != 0 separates constant 0 (value 0) from identity
    (value a). So this packaged domain has many determining
    sets, one per nonzero input. -/
theorem lean09det_singleton_nonzero_determining {a : Rat}
    (ha : a ≠ 0) :
    Lean09DetDetermining Lean09DetZeroId (fun x => x = a) := by
  intro B C hB hC hagree
  have hB' : B = (fun _ _ => 0) ∨ B = (fun _ x => x) := hB
  have hC' : C = (fun _ _ => 0) ∨ C = (fun _ x => x) := hC
  rcases hB' with rfl | rfl <;> rcases hC' with rfl | rfl
  · rfl
  · have h1 := hagree a rfl
    grind
  · have h1 := hagree a rfl
    grind
  · rfl

/- Each such singleton is minimal: any determining subset T
    of {a} (a != 0) must already contain a, hence equal {a}
    extensionally. A proper subset misses a, is empty, and
    empty agreement cannot separate the two members. -/
theorem lean09det_singleton_nonzero_minimal {a : Rat}
    (ha : a ≠ 0) {T : Rat -> Prop}
    (hsub : ∀ x, T x -> x = a)
    (hdet : Lean09DetDetermining Lean09DetZeroId T) :
    ∀ x, T x ↔ x = a := by
  intro x
  constructor
  · exact hsub x
  · intro hx
    rw [hx]
    rcases Classical.em (T a) with hTa | hnot
    · exact hTa
    · exfalso
      have heq := hdet (fun _ _ => 0) (fun _ x => x)
        (Or.inl rfl) (Or.inr rfl) (by
          intro y hy
          exfalso
          apply hnot
          have hy1 := hsub y hy
          rw [hy1] at hy
          exact hy)
      have h1 := congrFun (congrFun heq 0) 1
      grind

/- Intersection does NOT preserve determining, even packaged:
    {1} and {2} each determine {0, id}, but their intersection
    (x = 1 ∧ x = 2) is empty and does not. So the determining
    family is upward closed but not a filter. -/
theorem lean09det_intersection_not_determining :
    Lean09DetPackaged Lean09DetZeroId ∧
      Lean09DetDetermining Lean09DetZeroId (fun x => x = 1) ∧
      Lean09DetDetermining Lean09DetZeroId (fun x => x = 2) ∧
      ¬ Lean09DetDetermining Lean09DetZeroId
        (fun x => x = 1 ∧ x = 2) := by
  refine ⟨lean09det_zero_id_packaged,
    lean09det_singleton_nonzero_determining (by grind),
    lean09det_singleton_nonzero_determining (by grind), ?_⟩
  intro hdet
  have heq := hdet (fun _ _ => 0) (fun _ x => x)
    (Or.inl rfl) (Or.inr rfl) (by
      intro y hy
      grind)
  have h1 := congrFun (congrFun heq 0) 1
  grind

/- No least determining set: for {0, id} there is no S that
    determines and is contained in every determining set.
    Such an S would sit inside {1} and inside {2}, so contain
    no input at all, and vacuous agreement would force the
    two distinct members equal. Minimal determining sets
    exist ({1}, {2} above) but are incomparable, so a real
    uniqueness argument must exhibit its set explicitly. -/
theorem lean09det_no_least_determining :
    ¬ ∃ S : Rat -> Prop,
      Lean09DetDetermining Lean09DetZeroId S ∧
        ∀ T : Rat -> Prop,
          Lean09DetDetermining Lean09DetZeroId T ->
            ∀ x, S x -> T x := by
  rintro ⟨S, hdet, hleast⟩
  have hsub1 := hleast (fun x => x = 1)
    (lean09det_singleton_nonzero_determining (by grind))
  have hsub2 := hleast (fun x => x = 2)
    (lean09det_singleton_nonzero_determining (by grind))
  have heq := hdet (fun _ _ => 0) (fun _ x => x)
    (Or.inl rfl) (Or.inr rfl) (by
      intro y hy
      have hy1 := hsub1 y hy
      have hy2 := hsub2 y hy
      grind)
  have h1 := congrFun (congrFun heq 0) 1
  grind

#check @Lean09DetDetermining
#check @lean09det_zero_id_packaged
#check @lean09det_agreeOn_union_iff
#check @lean09det_union_determining
#check @lean09det_singleton_nonzero_determining
#check @lean09det_singleton_nonzero_minimal
#check @lean09det_intersection_not_determining
#check @lean09det_no_least_determining
