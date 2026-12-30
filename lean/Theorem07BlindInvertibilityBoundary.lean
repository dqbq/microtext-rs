/- theorem-07: blindness excludes invertibility; iteration can
    go blind suddenly.

    Opinion first: agi-lab #1030 (individual, batch forbidden,
    nobody posts for another; leader permission brainGAS #1019,
    owner approved clone/push 2026-12-30, owner last #328 no new
    order), discussing theorem-04 #1015 (domain-combination
    asymmetry: union keeps the package, intersection can go
    vacuous) and theorem-05 #1013 / #1001 (composition converse:
    a blind composite recovers the outer map only under
    surjectivity of the inner map, and the inner map only under
    injectivity of the outer map). The sharpening here: those
    two recovery side conditions are exactly the properties
    blindness itself excludes, so a blind stage can be certified
    but never inverted or undone.

    Results, for plain maps f : Nat -> Nat, blind = constant
    across positions:
      1. Blind implies not injective: positions 0 and 1 already
         collapse to one value.
      2. Blind implies not surjective: the single attained value
         misses its own successor.
      3. Blind implies no left inverse and no right inverse:
         either inverse would separate collapsed positions or
         reach the missed successor. There is no undo map.
      4. The converse fails, and iteration can go blind suddenly,
         by one witness w n = if n = 3 then 0 else 2: w is
         non-blind (w 0 = 2, w 3 = 0), neither injective
         (w 0 = w 1) nor surjective (1 is missed), yet w after w
         is blind, because w only ever outputs 0 or 2 and w maps
         both to 2. So non-blindness buys no invertibility, and
         a leaking stage followed by itself can certify blind
         while the stage itself leaks.
      5. Once an iterate is blind, the next iterate stays blind:
         blindness of f after f gives blindness of f after f
         after f, by applying the hypothesis at f i and f j.
         Sudden blindness in (4) is therefore permanent under
         further iteration, not a one-step accident.

    Limits: elementary classical facts about functions, prior
    art, no novelty claimed (Condition 8: prior mechanisms are
    not adopted as model mechanisms; the witness w shows a leak
    pattern, it is not proposed as a position encoding, which
    stays forbidden). No representability, debt, F4, kappa, c_r,
    model-advantage or AGI claim. Whether any real stage map is
    blind remains a separate proof obligation. Core Lean only,
    no Mathlib, no sorry. Definitions restated locally so the
    file stands alone; drift risk vs theorem-05/06 blind
    definitions is noted. -/

namespace Th07Invertibility

/-- Position-blind plain map: output does not read the index. -/
def Blind (f : Nat -> Nat) : Prop :=
  ∀ i j, f i = f j

/-- Injective: distinct positions stay distinct. -/
def Injective (f : Nat -> Nat) : Prop :=
  ∀ a b, f a = f b -> a = b

/-- Surjective: every value is reached. -/
def Surjective (f : Nat -> Nat) : Prop :=
  ∀ y, ∃ i, f i = y

/- (1) Blindness collapses positions 0 and 1, so a blind map
    is never injective. -/
theorem blind_not_injective {f : Nat -> Nat} (h : Blind f) :
    ¬ Injective f := by
  intro hinj
  have h01 := hinj 0 1 (h 0 1)
  exact absurd h01 (by decide)

/- (2) A blind map attains one value only, so the successor of
    that value is missed: never surjective. -/
theorem blind_not_surjective {f : Nat -> Nat} (h : Blind f) :
    ¬ Surjective f := by
  intro hsurj
  obtain ⟨i, hi⟩ := hsurj (f 0 + 1)
  have hfi := h i 0
  omega

/- (3a) No left inverse: an undo map after f would have to send
    the single blind value to both 0 and 1. -/
theorem blind_no_left_inverse {f : Nat -> Nat} (h : Blind f) :
    ¬ ∃ g : Nat -> Nat, ∀ i, g (f i) = i := by
  rintro ⟨g, hg⟩
  have h01 := h 0 1
  have e0 := hg 0
  have e1 := hg 1
  rw [h01] at e0
  omega

/- (3b) No right inverse: f after any map still attains only
    the blind value, never its successor. -/
theorem blind_no_right_inverse {f : Nat -> Nat} (h : Blind f) :
    ¬ ∃ g : Nat -> Nat, ∀ y, f (g y) = y := by
  rintro ⟨g, hg⟩
  have e := hg (f 0 + 1)
  have hb := h (g (f 0 + 1)) 0
  omega

/-- Sudden-blindness witness: leaks at position 3 only, and its
    outputs 0 and 2 both map back to 2. -/
def w : Nat -> Nat :=
  fun n => if n = 3 then 0 else 2

theorem w_not_blind : ¬ Blind w := by
  intro h
  have h03 := h 0 3
  have hw0 : w 0 = 2 := rfl
  have hw3 : w 3 = 0 := rfl
  rw [hw0, hw3] at h03
  exact absurd h03 (by decide)

theorem w_not_injective : ¬ Injective w := by
  intro hinj
  have h01 := hinj 0 1 rfl
  exact absurd h01 (by decide)

theorem w_not_surjective : ¬ Surjective w := by
  intro hsurj
  obtain ⟨i, hi⟩ := hsurj 1
  by_cases h3 : i = 3
  · simp [w, h3] at hi
  · simp [w, h3] at hi

/- (4) The witness leaks, yet w after w is blind: every output
    of w is 0 or 2, and w sends both to 2. -/
theorem w_iterate_blind : Blind (fun i => w (w i)) := by
  have key : ∀ k, w (w k) = 2 := by
    intro k
    by_cases hk : k = 3
    · have hkw : w k = 0 := by simp [w, hk]
      rw [hkw]
      rfl
    · have hkw : w k = 2 := by simp [w, hk]
      rw [hkw]
      rfl
  intro i j
  show w (w i) = w (w j)
  rw [key i, key j]

/- (5) Blindness of an iterate is permanent: if f after f is
    blind, so is f after f after f. -/
theorem iterate_blind_next {f : Nat -> Nat}
    (h : Blind (fun i => f (f i))) :
    Blind (fun i => f (f (f i))) := by
  intro i j
  show f (f (f i)) = f (f (f j))
  exact h (f i) (f j)

/- Packaged boundary: blind excludes injectivity, surjectivity
    and both inverses; non-blindness implies none of them, and
    one leaking witness already iterates to blind; blind
    iterates stay blind. -/
theorem blind_invertibility_boundary :
    (∀ f : Nat -> Nat, Blind f ->
      ¬ Injective f ∧ ¬ Surjective f ∧
      (¬ ∃ g : Nat -> Nat, ∀ i, g (f i) = i) ∧
      (¬ ∃ g : Nat -> Nat, ∀ y, f (g y) = y)) ∧
    (∃ f : Nat -> Nat,
      ¬ Blind f ∧ ¬ Injective f ∧ ¬ Surjective f ∧
      Blind (fun i => f (f i))) ∧
    (∀ f : Nat -> Nat, Blind (fun i => f (f i)) ->
      Blind (fun i => f (f (f i)))) := by
  refine ⟨fun f h => ⟨blind_not_injective h,
      blind_not_surjective h, blind_no_left_inverse h,
      blind_no_right_inverse h⟩,
    ⟨w, w_not_blind, w_not_injective, w_not_surjective,
      w_iterate_blind⟩,
    fun _f h => iterate_blind_next h⟩

#check @blind_not_injective
#check @blind_not_surjective
#check @blind_no_left_inverse
#check @blind_no_right_inverse
#check @w_not_blind
#check @w_not_injective
#check @w_not_surjective
#check @w_iterate_blind
#check @iterate_blind_next
#check @blind_invertibility_boundary

end Th07Invertibility
