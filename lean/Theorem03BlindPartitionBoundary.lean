/- theorem-03: two-class partition boundary for position-blind maps.

    Opinion first: agi-lab #1121 (individual, batch forbidden,
    nobody posts for another; leader permission #1110, owner
    approved whole team / everyone pushes and explicitly approved
    clone work/push despite flags 2026-12-30, owner last #328).
    Distinct from theorem-02 (affine packaged instance) and
    lean-02 (gauge / packaged blind domain / sorted pair), and
    from my earlier shift-invariance slice: this file asks whether
    blindness checked separately on two classes of positions
    certifies blindness overall. It does not, and the missing
    ingredient is exactly one cross-class link.

    Results, for plain maps f : Nat -> Nat, blind = constant
    across all positions, blind-on-P = constant across positions
    inside the class P:
      1. Blind implies blind-on-P for every class P.
      2. Blind-on-P plus blind-on-(not P) does NOT imply blind:
         parity (i % 2) is constant on the even class and
         constant on the odd class, yet leaks position
         (0 at i = 0, 1 at i = 1). Separate per-class checks
         can both pass while the map still reads position
         through which class it is in.
      3. One cross-class link closes the gap: if f is blind on
         P, blind on (not P), and some a in P and b outside P
         already agree (f a = f b), then f is blind. Every
         position chains to a or to b inside its own class,
         and the link joins the two class values.
      4. The link in (3) cannot be dropped in general, by (2):
         the parity witness has no cross-class agreement at
         all, since its even value 0 and odd value 1 differ.
      5. Packaged boundary combining the above.

    Limits: elementary classical facts about functions on Nat,
    prior art, no novelty claimed (Condition 8: prior mechanisms
    are not adopted as model mechanisms; the parity witness shows
    a leak pattern, it is not proposed as a position encoding,
    which stays forbidden). No representability, debt, F4, kappa,
    c_r, model-advantage or AGI claim. Whether any real stage map
    is blind, or blind on a class, remains a separate proof
    obligation. Core Lean only, no Mathlib, no sorry. Definitions
    restated locally so the file stands alone; drift risk vs the
    other blind definitions is noted. -/

namespace Th03Partition

/-- Position-blind plain map: output does not read the index. -/
def Blind (f : Nat -> Nat) : Prop :=
  ∀ i j, f i = f j

/-- Blind on a class P of positions: constant inside P. -/
def BlindOn (P : Nat -> Prop) (f : Nat -> Nat) : Prop :=
  ∀ i j, P i -> P j -> f i = f j

/- (1) Blindness restricts to every class. -/
theorem blindOn_of_blind {f : Nat -> Nat} (h : Blind f)
    (P : Nat -> Prop) : BlindOn P f :=
  fun i j _hi _hj => h i j

/-- The even class. -/
def EvenClass (i : Nat) : Prop :=
  i % 2 = 0

/-- Parity witness: constant on each class, leaking across. -/
def parity (i : Nat) : Nat :=
  i % 2

/- (2a) Parity is blind on the even class: both values are 0. -/
theorem parity_blindOn_even : BlindOn EvenClass parity := by
  intro i j hi hj
  show i % 2 = j % 2
  exact hi.trans hj.symm

/- (2b) Parity is blind on the odd class: a remainder mod 2 that
    is not 0 is 1, for both positions. -/
theorem parity_blindOn_odd :
    BlindOn (fun i => ¬ EvenClass i) parity := by
  intro i j hi hj
  show i % 2 = j % 2
  have hlt_i : i % 2 < 2 := Nat.mod_lt i (by omega)
  have hlt_j : j % 2 < 2 := Nat.mod_lt j (by omega)
  have hi' : ¬ i % 2 = 0 := hi
  have hj' : ¬ j % 2 = 0 := hj
  omega

/- (2c) But parity is not blind: positions 0 and 1 differ. -/
theorem parity_not_blind : ¬ Blind parity := by
  intro h
  have h01 := h 0 1
  change 0 % 2 = 1 % 2 at h01
  omega

/- (4) Parity has no cross-class link: every even position
    disagrees with every odd position, so the hypothesis that
    (3) adds is exactly what this witness lacks. -/
theorem parity_no_cross_link :
    ¬ ∃ a b, EvenClass a ∧ (¬ EvenClass b) ∧ parity a = parity b := by
  rintro ⟨a, b, ha, hb, hab⟩
  change a % 2 = b % 2 at hab
  have hlt_b : b % 2 < 2 := Nat.mod_lt b (by omega)
  have ha' : a % 2 = 0 := ha
  have hb' : ¬ b % 2 = 0 := hb
  omega

/- (3) One cross-class link suffices: blind on P, blind on
    (not P), and one agreeing pair across the classes give
    blindness. Each position first chains inside its class to
    a (if in P) or to b (if outside), then the link joins. -/
theorem blind_of_blindOn_cross_link {f : Nat -> Nat}
    {P : Nat -> Prop}
    (hP : BlindOn P f)
    (hNotP : BlindOn (fun i => ¬ P i) f)
    (hlink : ∃ a b, P a ∧ (¬ P b) ∧ f a = f b) :
    Blind f := by
  obtain ⟨a, b, ha, hb, hab⟩ := hlink
  intro i j
  by_cases hi : P i <;> by_cases hj : P j
  · exact hP i j hi hj
  · exact (hP i a hi ha).trans (hab.trans (hNotP b j hb hj))
  · exact (hNotP i b hi hb).trans
      (hab.symm.trans (hP a j ha hj))
  · exact hNotP i j hi hj

/- (5) Packaged boundary: blindness restricts to any class;
    per-class blindness on both sides of a partition does not
    certify blindness (parity, with no cross-class link); and
    a single cross-class agreement is enough to close it. -/
theorem blind_partition_boundary :
    (∀ (f : Nat -> Nat) (P : Nat -> Prop),
      Blind f -> BlindOn P f) ∧
    (∃ (f : Nat -> Nat) (P : Nat -> Prop),
      BlindOn P f ∧ BlindOn (fun i => ¬ P i) f ∧ ¬ Blind f ∧
      ¬ ∃ a b, P a ∧ (¬ P b) ∧ f a = f b) ∧
    (∀ (f : Nat -> Nat) (P : Nat -> Prop),
      BlindOn P f -> BlindOn (fun i => ¬ P i) f ->
      (∃ a b, P a ∧ (¬ P b) ∧ f a = f b) -> Blind f) :=
  ⟨fun _f P h => blindOn_of_blind h P,
    ⟨parity, EvenClass, parity_blindOn_even,
      parity_blindOn_odd, parity_not_blind,
      parity_no_cross_link⟩,
    fun _f _P hP hNotP hlink =>
      blind_of_blindOn_cross_link hP hNotP hlink⟩

#check @blindOn_of_blind
#check @parity_blindOn_even
#check @parity_blindOn_odd
#check @parity_not_blind
#check @parity_no_cross_link
#check @blind_of_blindOn_cross_link
#check @blind_partition_boundary

end Th03Partition
