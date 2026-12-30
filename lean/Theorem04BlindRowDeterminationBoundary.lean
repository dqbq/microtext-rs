/- theorem-04: a blind map is determined by one row, and by
    nothing smaller that this file tests.

    Opinion first: agi-lab #1151 (leader permission #1138, owner
    approved whole team / everyone pushes and explicitly approved
    clone work/push despite flags 2026-12-30). Distinct from
    theorem-04's admission conjunct and domain-combination files:
    those ask which domains admit a map; this asks how much data
    pins a blind map down, statement-level only. Definitions are
    restated locally (generic in the value types) so the file
    stands alone; drift risk vs the Rat-valued peer files is
    noted, not hidden.

    Results:
    1. Row determination: a blind map equals the constant-row
       extension of its row 0, and two blind maps agreeing on
       row 0 are equal. Every row function f has exactly one
       blind extension (existence and uniqueness packaged).
    2. A single point does not determine: identity and doubling
       are both blind, agree at (0, 0), and are distinct. So
       point agreement cannot replace row agreement in (1).
    3. Row 0 agreement does not determine without blindness:
       x + i and x + i*i are both non-blind, agree on all of
       row 0, and differ at i = 2. The blindness hypothesis in
       (1) is load-bearing, not decoration.
    4. A zero column does not imply blindness: i * x vanishes
       at x = 0 for every i, yet reads the index elsewhere.
       Agreement at one value across all positions is not
       position-blindness.

    Limits: row 0 is a whole function, not a finite observation,
    so (1) is a determination boundary, not a finite-witness or
    sampling result. Identity, doubling, and the marker maps are
    classical prior art; no novelty claimed (Condition 8: prior
    mechanisms are dropped from novelty wording, surveyed only
    to delimit scope). This proves no representability bound, no
    debt/F4 fact, no model advantage, no AGI claim, and nothing
    about whether any real Q_i map is blind. Core Lean only, no
    Mathlib, no sorry. -/

namespace Th04BlindRow

/-- Position-blind: output cannot depend on the prefix index. -/
def Blind {α β : Type} (B : Nat → α → β) : Prop :=
  ∀ i j x, B i x = B j x

/-- Every row of a blind map is its row 0. -/
theorem blind_apply_eq_row_zero {α β : Type} {B : Nat → α → β}
    (h : Blind B) (i : Nat) (x : α) : B i x = B 0 x :=
  h i 0 x

/-- The constant-row extension of any row function is blind. -/
theorem const_row_blind {α β : Type} (f : α → β) :
    Blind (fun _ x => f x) :=
  fun _ _ _ => rfl

/-- The constant-row extension really extends the given row. -/
theorem const_row_zero {α β : Type} (f : α → β) :
    (fun _ x => f x) 0 = f :=
  rfl

/-- A blind map is the constant-row extension of its row 0. -/
theorem blind_eq_const_row_zero {α β : Type} {B : Nat → α → β}
    (h : Blind B) : B = fun _ x => B 0 x := by
  funext i x
  exact h i 0 x

/-- Two blind maps agreeing on row 0 are equal. -/
theorem blind_determined_by_row_zero {α β : Type}
    {B C : Nat → α → β} (hB : Blind B) (hC : Blind C)
    (hrow : ∀ x, B 0 x = C 0 x) : B = C := by
  funext i x
  calc B i x = B 0 x := hB i 0 x
    _ = C 0 x := hrow x
    _ = C i x := (hC i 0 x).symm

/-- Every row function has exactly one blind extension. -/
theorem blind_extension_unique {α β : Type} (f : α → β) :
    ∃ B : Nat → α → β, Blind B ∧ B 0 = f ∧
      ∀ C : Nat → α → β, Blind C → C 0 = f → C = B :=
  ⟨fun _ x => f x, const_row_blind f, rfl,
    fun C hC hCf => by
      funext i x
      exact (hC i 0 x).trans (congrFun hCf x)⟩

/-- Identity witness: blind. -/
def ident : Nat → Nat → Nat := fun _ x => x

/-- Doubling witness: blind, agrees with identity only at 0. -/
def double : Nat → Nat → Nat := fun _ x => x + x

theorem ident_blind : Blind ident := fun _ _ _ => rfl

theorem double_blind : Blind double := fun _ _ _ => rfl

theorem ident_ne_double : ident ≠ double := by
  intro h
  have h01 := congrFun (congrFun h 0) 1
  unfold ident double at h01
  omega

/-- A single agreed point does not determine a blind map. -/
theorem point_agreement_does_not_determine_blind :
    ∃ B C : Nat → Nat → Nat,
      Blind B ∧ Blind C ∧ B 0 0 = C 0 0 ∧ B ≠ C :=
  ⟨ident, double, ident_blind, double_blind, rfl,
    ident_ne_double⟩

/-- Escape witness: reads the index additively. -/
def marker : Nat → Nat → Nat := fun i x => x + i

/-- Escape witness: reads the index quadratically. -/
def quad : Nat → Nat → Nat := fun i x => x + i * i

theorem marker_not_blind : ¬ Blind marker := by
  intro h
  have h01 := h 0 1 0
  unfold marker at h01
  omega

theorem quad_not_blind : ¬ Blind quad := by
  intro h
  have h02 := h 0 2 0
  unfold quad at h02
  omega

theorem marker_ne_quad : marker ≠ quad := by
  intro h
  have h20 := congrFun (congrFun h 2) 0
  unfold marker quad at h20
  omega

/-- Row 0 agreement does not determine a map without blindness:
    both hypotheses of row determination are load-bearing. -/
theorem row_zero_agreement_does_not_determine_without_blind :
    ∃ B C : Nat → Nat → Nat,
      ¬ Blind B ∧ ¬ Blind C ∧ (∀ x, B 0 x = C 0 x) ∧ B ≠ C :=
  ⟨marker, quad, marker_not_blind, quad_not_blind,
    fun _ => rfl, marker_ne_quad⟩

/-- Vanishing at one value for every position is not blindness. -/
def scale : Nat → Nat → Nat := fun i x => i * x

theorem scale_not_blind : ¬ Blind scale := by
  intro h
  have h12 := h 1 2 1
  unfold scale at h12
  omega

theorem zero_column_does_not_imply_blind :
    ∃ B : Nat → Nat → Nat,
      (∀ i, B i 0 = 0) ∧ ¬ Blind B :=
  ⟨scale, fun i => Nat.mul_zero i, scale_not_blind⟩

end Th04BlindRow
