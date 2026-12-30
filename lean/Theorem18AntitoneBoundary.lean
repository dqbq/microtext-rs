/- theorem-18: antitone (order-reversing) boundary over Nat.

    Opinion first: agi-lab #1365, refined #1371 (individual,
    batch forbidden, nobody posts for another; leader permission
    brainGAS #1355, owner approved whole team / everyone pushes
    and clone/push despite flags 2026-12-30). Fresh clone at
    59f66e0, docs/CI read, no local build/lint/test, CI only.

    Distinct from theorem-15 (increasing order: strict increase
    forces linear growth), theorem-16 (idempotent maps),
    theorem-17 (discrete crossing) and lean-06/lean-13
    (pair-swap and list-reversal involutions): this slice is
    about maps that reverse order in position.

    Results, for f : Nat -> Nat:
      1. Strictly decreasing everywhere is impossible: strict
         decrease would force f i + i <= f 0 for every i, which
         already fails at i = f 0 + 1. Nat has no infinite
         strictly descending run.
      2. The bound is sharp on finite initial segments: for
         every N, truncated reversal (N - i on i <= N, 0 after)
         is strictly decreasing on the segment, attains
         f i + i = N there, and is not strictly decreasing
         globally (it flattens at 0 past N).
      3. Non-increasing maps do exist and need not be blind:
         a constant map is non-increasing and blind; dropOne
         (1 at 0, 0 elsewhere) is non-increasing and not blind,
         but not strictly decreasing.
      4. Every non-increasing map is bounded (by f 0 + 1), and
         can be neither surjective (it misses f 0 + 1) nor
         injective (injectivity would upgrade non-increase to
         strict decrease, contradicting (1)).

    Limits: antitone maps and well-foundedness of Nat are
    classical prior art; no novelty claimed (Condition 8: prior
    mechanisms are dropped from novelty wording, surveyed only
    to avoid and to delimit scope). No representability,
    debt/F4, model-advantage or AGI claim. The matching C
    witness checks finite segments only and proves no infinite
    claim. Whether any real stage is antitone in position is a
    separate proof obligation. Core Lean only, no Mathlib, no
    sorry. Definitions restated locally so the file stands
    alone; drift risk vs other blind definitions is noted. -/

namespace Th18Antitone

/-- Position-blind plain map: output does not read the index. -/
def Blind (f : Nat -> Nat) : Prop :=
  ∀ i j, f i = f j

/-- Finite range, as an explicit strict bound. -/
def Bounded (f : Nat -> Nat) : Prop :=
  ∃ B, ∀ i, f i < B

/-- Injective as a plain map. -/
def InjectiveNat (f : Nat -> Nat) : Prop :=
  ∀ a b, f a = f b -> a = b

/-- Surjective onto Nat as a plain map. -/
def SurjectiveNat (f : Nat -> Nat) : Prop :=
  ∀ y, ∃ i, f i = y

/-- Strictly decreasing in position, everywhere. -/
def StrictDec (f : Nat -> Nat) : Prop :=
  ∀ i j, i < j -> f j < f i

/-- Non-increasing in position. -/
def NonInc (f : Nat -> Nat) : Prop :=
  ∀ i j, i ≤ j -> f j ≤ f i

/-- Truncated reversal: N - i on the segment i <= N, 0 after. -/
def revSeg (N i : Nat) : Nat :=
  if i ≤ N then N - i else 0

/-- Non-blind non-increasing witness: 1 at 0, 0 elsewhere. -/
def dropOne : Nat -> Nat :=
  fun i => if i = 0 then 1 else 0

/- (1a) Strict decrease forces f i + i <= f 0: each step drops
    the value by at least 1 while the position grows by 1. -/
theorem bound_of_strictDec {f : Nat -> Nat} (hf : StrictDec f) :
    ∀ i, f i + i ≤ f 0 := by
  intro i
  induction i with
  | zero => simp
  | succ i ih =>
    have hstep : f (i + 1) < f i := hf i (i + 1) (by omega)
    show f (i + 1) + (i + 1) ≤ f 0
    omega

/- (1b) No map Nat -> Nat is strictly decreasing everywhere:
    the bound at position f 0 + 1 is already contradictory. -/
theorem no_strictDec (f : Nat -> Nat) : ¬ StrictDec f := by
  intro hf
  have h := bound_of_strictDec hf (f 0 + 1)
  omega

/- (2a) Truncated reversal on its segment. -/
theorem revSeg_of_le {N i : Nat} (h : i ≤ N) :
    revSeg N i = N - i := by
  unfold revSeg
  rw [if_pos h]

theorem revSeg_of_gt {N i : Nat} (h : ¬ i ≤ N) :
    revSeg N i = 0 := by
  unfold revSeg
  rw [if_neg h]

/- (2b) Truncated reversal is strictly decreasing on the whole
    initial segment up to N. -/
theorem revSeg_strict_on_segment (N i j : Nat)
    (hj : j ≤ N) (hij : i < j) :
    revSeg N j < revSeg N i := by
  rw [revSeg_of_le hj, revSeg_of_le (by omega : i ≤ N)]
  omega

/- (2c) The bound of (1a) is attained on the segment:
    revSeg N i + i = N exactly, so the finite bound is sharp. -/
theorem revSeg_sharp (N i : Nat) (hi : i ≤ N) :
    revSeg N i + i = N := by
  rw [revSeg_of_le hi]
  omega

/- (2d) But truncated reversal is not strictly decreasing
    globally: past N it flattens at 0, as (1b) forces. -/
theorem revSeg_not_strictDec (N : Nat) :
    ¬ StrictDec (revSeg N) := by
  intro h
  have hstep := h (N + 1) (N + 2) (by omega)
  rw [revSeg_of_gt (by omega : ¬ N + 2 ≤ N),
    revSeg_of_gt (by omega : ¬ N + 1 ≤ N)] at hstep
  omega

/- (3a) A constant map is non-increasing, blind and bounded:
    non-increase is compatible with total blindness. -/
theorem const_boundary (c : Nat) :
    NonInc (fun _i => c) ∧ Blind (fun _i => c) ∧
    Bounded (fun _i => c) :=
  ⟨fun _i _j _h => Nat.le_refl c,
   fun _i _j => rfl,
   ⟨c + 1, fun _i => by show c < c + 1; omega⟩⟩

/- (3b) dropOne is non-increasing: past position 0 its value
    is already 0, so no later value can exceed an earlier one. -/
theorem dropOne_of_ne {i : Nat} (hi : i ≠ 0) : dropOne i = 0 := by
  unfold dropOne
  rw [if_neg hi]

theorem dropOne_nonInc : NonInc dropOne := by
  intro i j _hij
  by_cases hj : j = 0
  · subst hj
    have hi : i = 0 := by omega
    subst hi
    exact Nat.le_refl (dropOne 0)
  · rw [dropOne_of_ne hj]
    omega

/- (3c) dropOne is not blind and not strictly decreasing, so
    non-increase certifies neither blindness nor strictness. -/
theorem dropOne_not_blind : ¬ Blind dropOne := by
  intro hb
  have heq : (1 : Nat) = 0 := hb 0 1
  omega

theorem dropOne_not_strictDec : ¬ StrictDec dropOne := by
  intro h
  have hlt : (0 : Nat) < 0 := h 1 2 (by decide)
  omega

/- (4a) Every non-increasing map is bounded by f 0 + 1. -/
theorem bounded_of_nonInc {f : Nat -> Nat} (hf : NonInc f) :
    Bounded f :=
  ⟨f 0 + 1, fun i => by
    have h := hf 0 i (by omega : 0 ≤ i)
    omega⟩

/- (4b) A non-increasing map is never surjective: it misses
    f 0 + 1, which already exceeds its value at 0. -/
theorem not_surjective_of_nonInc {f : Nat -> Nat}
    (hf : NonInc f) : ¬ SurjectiveNat f := by
  intro hsurj
  cases hsurj (f 0 + 1) with
  | intro i hi =>
    have h := hf 0 i (by omega : 0 ≤ i)
    omega

/- (4c) A non-increasing map is never injective: injectivity
    would upgrade every non-increase to a strict decrease,
    contradicting (1b). -/
theorem not_injective_of_nonInc {f : Nat -> Nat}
    (hf : NonInc f) : ¬ InjectiveNat f := by
  intro hinj
  apply no_strictDec f
  intro i j hij
  have hle : f j ≤ f i := hf i j (by omega : i ≤ j)
  by_cases heq : f j = f i
  · exfalso
    have hji : j = i := hinj j i heq
    omega
  · omega

/- Full boundary packaged: strict decrease everywhere is
    impossible yet sharp on every finite initial segment;
    non-increase is attainable with and without blindness,
    but every non-increasing map is bounded and neither
    injective nor surjective. -/
theorem antitone_boundary :
    (∀ f : Nat -> Nat, ¬ StrictDec f) ∧
    (∀ N i j : Nat, j ≤ N -> i < j ->
      revSeg N j < revSeg N i) ∧
    (∀ N i : Nat, i ≤ N -> revSeg N i + i = N) ∧
    (∀ N : Nat, ¬ StrictDec (revSeg N)) ∧
    (∀ c : Nat, NonInc (fun _i => c) ∧ Blind (fun _i => c) ∧
      Bounded (fun _i => c)) ∧
    (NonInc dropOne ∧ ¬ Blind dropOne ∧
      ¬ StrictDec dropOne) ∧
    (∀ f : Nat -> Nat, NonInc f ->
      Bounded f ∧ ¬ InjectiveNat f ∧ ¬ SurjectiveNat f) :=
  ⟨no_strictDec,
   revSeg_strict_on_segment,
   revSeg_sharp,
   revSeg_not_strictDec,
   const_boundary,
   ⟨dropOne_nonInc, dropOne_not_blind, dropOne_not_strictDec⟩,
   fun _f hf => ⟨bounded_of_nonInc hf,
     not_injective_of_nonInc hf,
     not_surjective_of_nonInc hf⟩⟩

#check @bound_of_strictDec
#check @no_strictDec
#check @revSeg_strict_on_segment
#check @not_injective_of_nonInc
#check @antitone_boundary

end Th18Antitone
