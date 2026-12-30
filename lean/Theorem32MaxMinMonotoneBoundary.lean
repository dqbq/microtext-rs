/-
  theorem-32: max/min-preservation boundary.

  For f : Nat -> Nat, preserving binary maximum, preserving binary
  minimum, and monotonicity are the same property.  Neither
  preservation law is stronger than the other on a total order, and
  neither implies injectivity, strictness, surjectivity, or
  additivity (sharpness witnesses below).

  Boundary/vacuity note: on an empty or singleton domain every
  function is vacuously monotone and preserving, so those domains
  cannot distinguish the properties; Nat is nonempty with distinct
  points, and the swap witness shows the characterisation is not
  vacuous there.

  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only: no Mathlib, no sorry.
-/

namespace Theorem32

/-- Binary maximum, defined from scratch. -/
def mx (a b : Nat) : Nat := if a <= b then b else a

/-- Binary minimum, defined from scratch. -/
def mn (a b : Nat) : Nat := if a <= b then a else b

def Mono (f : Nat -> Nat) : Prop :=
  forall a b, a <= b -> f a <= f b

def PresMx (f : Nat -> Nat) : Prop :=
  forall a b, f (mx a b) = mx (f a) (f b)

def PresMn (f : Nat -> Nat) : Prop :=
  forall a b, f (mn a b) = mn (f a) (f b)

theorem mx_eq_right_of_le {a b : Nat} (h : a <= b) : mx a b = b := by
  unfold mx
  rw [if_pos h]

theorem mx_eq_left_of_le {a b : Nat} (h : b <= a) : mx a b = a := by
  unfold mx
  by_cases hab : a <= b
  · rw [if_pos hab]
    exact Nat.le_antisymm h hab
  · rw [if_neg hab]

theorem mn_eq_left_of_le {a b : Nat} (h : a <= b) : mn a b = a := by
  unfold mn
  rw [if_pos h]

theorem mn_eq_right_of_le {a b : Nat} (h : b <= a) : mn a b = b := by
  unfold mn
  by_cases hab : a <= b
  · rw [if_pos hab]
    exact Nat.le_antisymm hab h
  · rw [if_neg hab]

theorem le_mx_left (a b : Nat) : a <= mx a b := by
  unfold mx
  by_cases h : a <= b
  · rw [if_pos h]; exact h
  · rw [if_neg h]; exact Nat.le_refl a

theorem le_mx_right (a b : Nat) : b <= mx a b := by
  unfold mx
  by_cases h : a <= b
  · rw [if_pos h]; exact Nat.le_refl b
  · rw [if_neg h]; omega

theorem mn_le_left (a b : Nat) : mn a b <= a := by
  unfold mn
  by_cases h : a <= b
  · rw [if_pos h]; exact Nat.le_refl a
  · rw [if_neg h]; omega

theorem mn_le_right (a b : Nat) : mn a b <= b := by
  unfold mn
  by_cases h : a <= b
  · rw [if_pos h]; exact h
  · rw [if_neg h]; exact Nat.le_refl b

theorem mx_self (a : Nat) : mx a a = a :=
  mx_eq_right_of_le (Nat.le_refl a)

theorem mn_self (a : Nat) : mn a a = a :=
  mn_eq_left_of_le (Nat.le_refl a)

theorem mx_add_mn (a b : Nat) : mx a b + mn a b = a + b := by
  rcases Nat.le_total a b with h | h
  · rw [mx_eq_right_of_le h, mn_eq_left_of_le h]
    omega
  · rw [mx_eq_left_of_le h, mn_eq_right_of_le h]

/-- Preserving maximum is exactly monotonicity. -/
theorem presMx_iff_mono (f : Nat -> Nat) : PresMx f <-> Mono f := by
  constructor
  · intro h a b hab
    have heq := h a b
    rw [mx_eq_right_of_le hab] at heq
    have hle := le_mx_left (f a) (f b)
    omega
  · intro h a b
    rcases Nat.le_total a b with hab | hba
    · rw [mx_eq_right_of_le hab, mx_eq_right_of_le (h a b hab)]
    · rw [mx_eq_left_of_le hba, mx_eq_left_of_le (h b a hba)]

/-- Preserving minimum is exactly monotonicity. -/
theorem presMn_iff_mono (f : Nat -> Nat) : PresMn f <-> Mono f := by
  constructor
  · intro h a b hab
    have heq := h a b
    rw [mn_eq_left_of_le hab] at heq
    have hle := mn_le_right (f a) (f b)
    omega
  · intro h a b
    rcases Nat.le_total a b with hab | hba
    · rw [mn_eq_left_of_le hab, mn_eq_left_of_le (h a b hab)]
    · rw [mn_eq_right_of_le hba, mn_eq_right_of_le (h b a hba)]

/-- On a total order the two preservation laws coincide. -/
theorem presMx_iff_presMn (f : Nat -> Nat) : PresMx f <-> PresMn f := by
  rw [presMx_iff_mono, presMn_iff_mono]

/- Sharpness: preservation does not imply injectivity. -/
theorem const_presMx (c : Nat) : PresMx (fun _ => c) := by
  intro a b
  show c = mx c c
  exact (mx_self c).symm

theorem const_presMn (c : Nat) : PresMn (fun _ => c) := by
  intro a b
  show c = mn c c
  exact (mn_self c).symm

theorem const_zero_not_injective :
    Not (forall a b, (fun _ : Nat => 0) a = (fun _ : Nat => 0) b -> a = b) := by
  intro h
  have heq := h 0 1 rfl
  omega

/- Sharpness: preservation does not imply surjectivity. -/
theorem mono_succ : Mono (fun n => n + 1) := by
  intro a b hab
  show a + 1 <= b + 1
  omega

theorem succ_presMx : PresMx (fun n => n + 1) :=
  (presMx_iff_mono _).mpr mono_succ

theorem succ_not_surjective :
    Not (forall y, exists n, n + 1 = y) := by
  intro h
  obtain ⟨n, hn⟩ := h 0
  omega

/- More preserving witnesses, via monotonicity only. -/
theorem mono_id : Mono (fun n => n) := by
  intro a b hab
  exact hab

theorem mono_double : Mono (fun n => 2 * n) := by
  intro a b hab
  show 2 * a <= 2 * b
  omega

theorem double_presMn : PresMn (fun n => 2 * n) :=
  (presMn_iff_mono _).mpr mono_double

/- Non-vacuity: swapping 0 and 1 breaks both laws and monotonicity. -/
def swap01 (n : Nat) : Nat :=
  if n = 0 then 1 else if n = 1 then 0 else n

theorem swap01_not_mono : Not (Mono swap01) := by
  intro h
  have hle := h 0 1 (by omega)
  exact absurd hle (by decide)

theorem swap01_not_presMx : Not (PresMx swap01) := by
  intro h
  have heq := h 0 1
  exact absurd heq (by decide)

theorem swap01_not_presMn : Not (PresMn swap01) := by
  intro h
  have heq := h 0 1
  exact absurd heq (by decide)

/- Vacuity boundary: empty and singleton domains distinguish nothing. -/
theorem mono_empty_domain (f : Nat -> Nat) :
    forall a b, a < 0 -> a <= b -> f a <= f b := by
  intro a b ha _
  exact absurd ha (by omega)

theorem mono_singleton_domain (f : Nat -> Nat) :
    forall a b, a = 0 -> b = 0 -> a <= b -> f a <= f b := by
  intro a b ha hb _
  rw [ha, hb]
  exact Nat.le_refl (f 0)

end Theorem32
