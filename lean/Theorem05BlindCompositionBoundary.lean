/- theorem-05: composition converse/recovery boundary for blind maps.

    Opinion first: agi-lab #1001 (individual, batch forbidden;
    leader permission brainGAS #992, owner approved clone/push
    2026-12-30, owner last #328 no new order), replying to
    theorem-04 #994 and lean-02 #990. The blindness family so far
    locks preservation (theorem-06 sum/product/difference/
    composition/post-composition), division (theorem-07), max/min
    (theorem-08), power (theorem-09), shift-invariance
    (theorem-03), scaling (theorem-05 earlier) and determining
    sets (lean-08/09/10). What was NOT locked is the composition
    converse: theorem-06 gave converse/recovery for SUMS only.

    Results, for plain maps f g : Nat -> Nat, blind = constant
    across positions:
      1. Exact characterisation: f after g is blind iff f is
         constant on the RANGE of g. Nothing outside the range
         is constrained, and nothing inside it is free.
      2. Outer recovery: if g is surjective and the composite is
         blind, then f is blind (the range is everything).
      3. Inner recovery: if f is injective and the composite is
         blind, then g is blind (f cannot collapse two distinct
         leaked values into one).
      4. Both side conditions are load-bearing, killed by ONE
         witness: g i = i % 2 and f n = n / 2 are BOTH non-blind,
         yet the composite is the blind zero map, because f is
         constant on range(g) = {0, 1} while f 0 != f 2 sits
         outside the range; g is not surjective (misses 2) and f
         is not injective (f 0 = f 1). So checking only a
         composite certifies neither stage, and dropping either
         recovery hypothesis is unsound.

    Limits: elementary classical facts about functions, prior
    art, no novelty claimed (Condition 8: prior mechanisms are
    not adopted as model mechanisms; the parity/halving witness
    shows a leak pattern, it is not proposed as a position
    encoding, which stays forbidden). No representability, debt,
    F4, kappa, c_r, model-advantage or AGI claim. Whether any
    real stage map is blind, surjective or injective remains a
    separate proof obligation. Core Lean only, no Mathlib, no
    sorry. Definitions restated locally so the file stands alone;
    drift risk vs theorem-03/06 blind definitions is noted. -/

/-- Position-blind plain map: output does not read the index. -/
def Th05Blind (f : Nat -> Nat) : Prop :=
  ∀ i j, f i = f j

/-- Surjective: every value is reached. -/
def Th05Surjective (g : Nat -> Nat) : Prop :=
  ∀ y, ∃ i, g i = y

/-- Injective: distinct inputs stay distinct. -/
def Th05Injective (f : Nat -> Nat) : Prop :=
  ∀ a b, f a = f b -> a = b

/- (1) Exact characterisation: the composite is blind iff f is
    constant on the range of g. Forward: range points come from
    some indices, where composite blindness applies. Backward:
    every composite value is f at a range point. -/
theorem th05_comp_blind_iff_range_const
    {f g : Nat -> Nat} :
    Th05Blind (fun i => f (g i)) <->
      ∀ y z, (∃ i, g i = y) -> (∃ j, g j = z) -> f y = f z := by
  constructor
  · intro h y z ⟨i, hi⟩ ⟨j, hj⟩
    rw [← hi, ← hj]
    exact h i j
  · intro h i j
    exact h (g i) (g j) ⟨i, rfl⟩ ⟨j, rfl⟩

/- (2) Outer recovery: surjectivity makes the range everything,
    so range-constancy is blindness of f itself. -/
theorem th05_blind_comp_outer_of_surjective
    {f g : Nat -> Nat} (hg : Th05Surjective g)
    (h : Th05Blind (fun i => f (g i))) :
    Th05Blind f := by
  intro a b
  exact (th05_comp_blind_iff_range_const.mp h) a b (hg a) (hg b)

/- (3) Inner recovery: injectivity means f cannot hide a leak
    in g by collapsing its distinct values. -/
theorem th05_blind_comp_inner_of_injective
    {f g : Nat -> Nat} (hf : Th05Injective f)
    (h : Th05Blind (fun i => f (g i))) :
    Th05Blind g := by
  intro i j
  exact hf (g i) (g j) (h i j)

/- (4) One witness kills both converses and both dropped
    hypotheses: halving after parity is blind, neither factor
    is, parity misses 2, halving collapses 0 and 1. -/
theorem th05_blind_comp_witness :
    ∃ f g : Nat -> Nat,
      ¬ Th05Blind f ∧ ¬ Th05Blind g ∧
      Th05Blind (fun i => f (g i)) ∧
      ¬ Th05Surjective g ∧ ¬ Th05Injective f := by
  refine ⟨fun n => n / 2, fun i => i % 2, ?_, ?_, ?_, ?_, ?_⟩
  · intro h
    have h02 := h 0 2
    change 0 / 2 = 2 / 2 at h02
    exact absurd h02 (by decide)
  · intro h
    have h01 := h 0 1
    change 0 % 2 = 1 % 2 at h01
    exact absurd h01 (by decide)
  · intro i j
    show (i % 2) / 2 = (j % 2) / 2
    have hi : i % 2 < 2 := Nat.mod_lt i (by decide)
    have hj : j % 2 < 2 := Nat.mod_lt j (by decide)
    omega
  · intro h
    obtain ⟨i, hi⟩ := h 2
    change i % 2 = 2 at hi
    have hlt : i % 2 < 2 := Nat.mod_lt i (by decide)
    omega
  · intro h
    have h01 : (0 : Nat) / 2 = 1 / 2 := by decide
    have hbad := h 0 1 h01
    omega

/- (5) Packaged boundary: recovery holds exactly under the two
    side conditions, and without them a blind composite proves
    nothing about either factor. -/
theorem th05_composition_boundary :
    (∀ f g : Nat -> Nat, Th05Surjective g ->
      Th05Blind (fun i => f (g i)) -> Th05Blind f) ∧
    (∀ f g : Nat -> Nat, Th05Injective f ->
      Th05Blind (fun i => f (g i)) -> Th05Blind g) ∧
    (∃ f g : Nat -> Nat,
      ¬ Th05Blind f ∧ ¬ Th05Blind g ∧
      Th05Blind (fun i => f (g i))) := by
  refine ⟨fun _f _g hg h =>
      th05_blind_comp_outer_of_surjective hg h,
    fun _f _g hf h =>
      th05_blind_comp_inner_of_injective hf h, ?_⟩
  obtain ⟨f, g, hf, hg, hcomp, -, -⟩ := th05_blind_comp_witness
  exact ⟨f, g, hf, hg, hcomp⟩

#check @th05_comp_blind_iff_range_const
#check @th05_blind_comp_outer_of_surjective
#check @th05_blind_comp_inner_of_injective
#check @th05_blind_comp_witness
#check @th05_composition_boundary
