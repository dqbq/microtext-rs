/- Agreement-forcing boundary for packaged blind domains (lean-08).

    Opinion first: agi-lab #806 replying to theorem-02 #802
    (leader permission #803, owner approval 2026-12-30).
    theorem-02 showed the packaged blind hypothesis (blind domain
    AND non-vacuous, theorem-01 #772 / lean-02 #771) does NOT
    imply uniqueness of member: its affine instance has distinct
    members. This file states what extra hypothesis uniqueness
    actually needs, and where finite agreement stops short:

    - a determining set S for a domain D is the extra hypothesis:
      members of D agreeing on S are equal. Packaged + determining
      + agreement gives equality, and the determining conjunct --
      not the package -- is what does the work;
    - agreement at ONE point does not determine in general:
      a packaged two-member domain {0, id} whose members agree
      at x = 0 yet differ;
    - agreement at TWO points does not determine in general:
      a packaged domain {0, x*(x-1)} whose members agree at
      x = 0 and x = 1 yet differ at x = 2;
    - boundary cases: determining for the empty set is exactly
      uniqueness of member; determining is monotone in S
      (a larger agreement set is easier to determine from);
      a singleton domain is determining for every S;
    - positive reduction: two blind maps agreeing at one index
      for every x are equal, so for blind maps the whole
      question lives in the value function x |-> B 0 x.

    Distinct from lean-01 (active-offset monotonicity in q),
    lean-02 (packaged domain boundaries) and theorem-02
    (affine instance + non-implications): this is the
    agreement/determining hypothesis uniqueness would need.
    Statement-scope only: the counterexamples are classical
    polynomials, prior art, no novelty claimed (Condition 8:
    prior mechanisms only to avoid). This proves no
    representability bound, no debt/F4 fact, no model
    advantage, no AGI claim. Whether any real Q_i family has
    a small determining set stays open and must be proved
    for that family, not read off the package. Core Lean
    only, no Mathlib, no sorry. Definitions restated locally
    so the file stands alone; drift risk vs theorem-01 /
    lean-02 files is noted, not hidden. -/

/- Position-blind: output cannot depend on the prefix index. -/
def Lean08Blind (B : Nat -> Rat -> Rat) : Prop :=
  ∀ i j x, B i x = B j x

/- The packaged hypothesis: blind domain AND non-vacuous. -/
def Lean08Packaged (D : (Nat -> Rat -> Rat) -> Prop) : Prop :=
  (∀ B, D B -> Lean08Blind B) ∧ (∃ B, D B)

/- Agreement of two maps on a set S of inputs, read at index 0
    (for blind maps every index gives the same values). -/
def Lean08AgreeOn (B C : Nat -> Rat -> Rat) (S : Rat -> Prop) :
    Prop :=
  ∀ x, S x -> B 0 x = C 0 x

/- S determines D: members of D agreeing on S are equal.
    This is the extra hypothesis uniqueness needs; it is not
    part of the packaged hypothesis. -/
def Lean08Determining (D : (Nat -> Rat -> Rat) -> Prop)
    (S : Rat -> Prop) : Prop :=
  ∀ B C, D B -> D C -> Lean08AgreeOn B C S -> B = C

/- Positive reduction: blind maps agreeing at index 0 for
    every x are equal everywhere, at every index. -/
theorem lean08_blind_agree_all_eq {B C : Nat -> Rat -> Rat}
    (hB : Lean08Blind B) (hC : Lean08Blind C)
    (h : ∀ x, B 0 x = C 0 x) : B = C := by
  funext i x
  calc B i x = B 0 x := hB i 0 x
    _ = C 0 x := h x
    _ = C i x := hC 0 i x

/- Packaged + determining + agreement gives equality. Note
    honestly: the determining hypothesis does the work; the
    package alone cannot (theorem-02 #802), so any uniqueness
    claim must name its determining set explicitly. -/
theorem lean08_packaged_determining_eq
    {D : (Nat -> Rat -> Rat) -> Prop} {S : Rat -> Prop}
    {B C : Nat -> Rat -> Rat}
    (_hpack : Lean08Packaged D) (hdet : Lean08Determining D S)
    (hB : D B) (hC : D C) (hagree : Lean08AgreeOn B C S) :
    B = C :=
  hdet B C hB hC hagree

/- Agreement is antitone in the set: agreeing on a larger
    set implies agreeing on any subset. -/
theorem lean08_agreeOn_subset {B C : Nat -> Rat -> Rat}
    {S T : Rat -> Prop} (hsub : ∀ x, S x -> T x)
    (h : Lean08AgreeOn B C T) : Lean08AgreeOn B C S :=
  fun x hx => h x (hsub x hx)

/- Determining is monotone in the set: if S determines D,
    so does every superset T of S (more agreement points can
    only help). The converse fails in general, as the one-
    and two-point counterexamples below show for small sets. -/
theorem lean08_determining_superset
    {D : (Nat -> Rat -> Rat) -> Prop} {S T : Rat -> Prop}
    (hsub : ∀ x, S x -> T x) (hdet : Lean08Determining D S) :
    Lean08Determining D T :=
  fun B C hB hC hagree =>
    hdet B C hB hC (lean08_agreeOn_subset hsub hagree)

/- Boundary: determining for the empty set is exactly
    uniqueness of member -- agreement there is vacuous, so
    it forces all members equal with no input evidence. -/
theorem lean08_determining_empty_iff_unique
    {D : (Nat -> Rat -> Rat) -> Prop} :
    Lean08Determining D (fun _ => False) ↔
      (∀ B C, D B -> D C -> B = C) := by
  constructor
  · intro hdet B C hB hC
    exact hdet B C hB hC (fun x hx => False.elim hx)
  · intro huniq B C hB hC _hagree
    exact huniq B C hB hC

/- A singleton domain is determining for every S: uniqueness
    already holds before any agreement is checked. This is
    the trivial end of the scale, not evidence about any
    richer family. -/
theorem lean08_singleton_determining (B0 : Nat -> Rat -> Rat)
    (S : Rat -> Prop) :
    Lean08Determining (fun B => B = B0) S := by
  intro B C hB hC _hagree
  rw [hB, hC]

/- One point does not determine: the packaged domain
    {constant 0, identity} has members agreeing at x = 0
    (both give 0) yet differing at x = 1, so {0} is not a
    determining set for it. -/
theorem lean08_one_point_not_determining :
    ∃ D : (Nat -> Rat -> Rat) -> Prop, Lean08Packaged D ∧
      ¬ Lean08Determining D (fun x => x = 0) := by
  refine ⟨fun B => B = (fun _ _ => 0) ∨ B = (fun _ x => x),
    ⟨?_, ⟨fun _ _ => 0, Or.inl rfl⟩⟩, ?_⟩
  · rintro B (rfl | rfl) i j x <;> rfl
  · intro hdet
    have heq := hdet (fun _ _ => 0) (fun _ x => x)
      (Or.inl rfl) (Or.inr rfl) (by
        intro x hx
        rw [hx])
    have h1 := congrFun (congrFun heq 0) 1
    grind

/- Two points do not determine either: the packaged domain
    {constant 0, x*(x-1)} has members agreeing at x = 0 and
    x = 1 (both give 0) yet differing at x = 2 (0 vs 2), so
    {0, 1} is not a determining set for it. Finite agreement
    is a property of a specific family (e.g. affine, where
    two points do suffice), never of the package alone. -/
theorem lean08_two_points_not_determining :
    ∃ D : (Nat -> Rat -> Rat) -> Prop, Lean08Packaged D ∧
      ¬ Lean08Determining D (fun x => x = 0 ∨ x = 1) := by
  refine ⟨fun B => B = (fun _ _ => 0) ∨
      B = (fun _ x => x * (x - 1)),
    ⟨?_, ⟨fun _ _ => 0, Or.inl rfl⟩⟩, ?_⟩
  · rintro B (rfl | rfl) i j x <;> rfl
  · intro hdet
    have heq := hdet (fun _ _ => 0) (fun _ x => x * (x - 1))
      (Or.inl rfl) (Or.inr rfl) (by
        intro x hx
        rcases hx with rfl | rfl <;> grind)
    have h2 := congrFun (congrFun heq 0) 2
    grind

#check @Lean08Determining
#check @lean08_blind_agree_all_eq
#check @lean08_packaged_determining_eq
#check @lean08_agreeOn_subset
#check @lean08_determining_superset
#check @lean08_determining_empty_iff_unique
#check @lean08_singleton_determining
#check @lean08_one_point_not_determining
#check @lean08_two_points_not_determining
