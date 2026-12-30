/- theorem-06: product converse/recovery boundary for blind maps.

    Opinion first: agi-lab #1024 (individual, batch forbidden,
    nobody posts for another; leader permission brainGAS #1019,
    owner approved clone/push 2026-12-30, owner last #328 no new
    order), replying to theorem-05 #1013. theorem-05 locked the
    composition converse: a blind composite certifies neither
    stage without surjective/injective side conditions. Earlier
    slices locked product preservation (theorem-06 operation
    boundary: blind * blind is blind), sum recovery (one blind
    summand exposes the other), and division recovery
    (theorem-07: needs c != 0). What was NOT locked is the
    product converse, and it differs from sum: multiplication
    has an annihilator and reciprocals, so a leak can be hidden
    in ways addition cannot hide it.

    Results, for maps B C : Nat -> Rat -> Rat, blind = output
    independent of the position index:
      1. Zero hides any leak: the blind zero factor times the
         non-blind marker is the blind zero map. Checking only
         the product certifies nothing about the other factor.
      2. Reciprocal leaks cancel: B taking values 1 then 2 and
         C taking values 1 then 1/2 (by position 0 vs later)
         are BOTH non-blind, yet B * C is the blind constant 1.
         So even a nonzero blind product does not imply either
         factor is blind.
      3. Recovery, pointwise: if B is blind, B * C is blind, and
         B is nonzero at value x, then C is blind at x. The
         known factor can be cancelled exactly where it does
         not vanish.
      4. Recovery, global: if B is blind and nonzero at every
         value, and B * C is blind, then C is blind.
      5. The nonzero side condition is load-bearing: (1) is a
         blind B and blind product with non-blind C, and B
         vanishes everywhere there, so dropping nonzero from
         (3)/(4) is unsound. This is the product analogue of
         theorem-07's c != 0 and theorem-05's surj/inj, but the
         hiding mechanism (annihilation/reciprocal) is distinct
         from both.

    Limits: elementary algebra over Rat, classical prior art,
    no novelty claimed (Condition 8: prior mechanisms are not
    adopted as model mechanisms; surveyed only to avoid and to
    delimit scope). No representability, debt, F4, kappa, c_r,
    model-advantage or AGI claim. Whether any real factor map
    is blind or nonzero remains a separate proof obligation.
    Core Lean only, no Mathlib, no sorry. Definitions restated
    locally so the file stands alone; drift risk vs earlier
    blind definitions is noted, not hidden. -/

/-- Position-blind: output cannot depend on the prefix index.
    Restated locally (same shape as Th06PositionBlind). -/
def Th06PBlind (B : Nat -> Rat -> Rat) : Prop :=
  ∀ i j x, B i x = B j x

/-- Escape witness: the position-marker map reads the index. -/
def th06pMarker : Nat -> Rat -> Rat :=
  fun i x => x + (i : Rat)

theorem th06p_marker_not_blind :
    ¬ Th06PBlind th06pMarker := by
  intro h
  have h01 := h 0 1 0
  unfold th06pMarker at h01
  grind

/- (1) Zero hides any leak: blind zero factor, non-blind marker,
    blind product. -/
theorem th06p_zero_hides_leak :
    ∃ B C : Nat -> Rat -> Rat,
      Th06PBlind B ∧ ¬ Th06PBlind C ∧
      Th06PBlind (fun i x => B i x * C i x) := by
  refine ⟨fun _i _x => 0, th06pMarker, ?_,
    th06p_marker_not_blind, ?_⟩
  · intro i j x
    rfl
  · intro i j x
    show (0 : Rat) * th06pMarker i x =
      (0 : Rat) * th06pMarker j x
    grind

/- (2) Reciprocal leaks cancel: both factors non-blind, product
    is the blind constant 1. B is 1 at position 0 and 2 later;
    C is 1 at position 0 and 1/2 later. -/
theorem th06p_reciprocal_pair_blind_product :
    ∃ B C : Nat -> Rat -> Rat,
      ¬ Th06PBlind B ∧ ¬ Th06PBlind C ∧
      Th06PBlind (fun i x => B i x * C i x) := by
  refine ⟨fun i _x => if i = 0 then 1 else 2,
    fun i _x => if i = 0 then 1 else 1 / 2, ?_, ?_, ?_⟩
  · intro h
    have h01 := h 0 1 0
    grind
  · intro h
    have h01 := h 0 1 0
    grind
  · intro i j x
    by_cases hi : i = 0 <;> by_cases hj : j = 0 <;> grind

/- (3) Pointwise recovery: a blind factor that is nonzero at x
    can be cancelled, exposing the other factor at x. -/
theorem th06p_recovery_at_of_nonzero
    {B C : Nat -> Rat -> Rat} {x : Rat}
    (hB : Th06PBlind B)
    (hBC : Th06PBlind (fun i y => B i y * C i y))
    (hx : B 0 x ≠ 0) :
    ∀ i j, C i x = C j x := by
  intro i j
  have hBi : B i x = B 0 x := hB i 0 x
  have hBj : B j x = B 0 x := hB j 0 x
  have hprod : B i x * C i x = B j x * C j x := hBC i j x
  rw [hBi, hBj] at hprod
  grind

/- (4) Global recovery: nonzero at every value upgrades (3) to
    full blindness of C. -/
theorem th06p_recovery_of_nonzero_everywhere
    {B C : Nat -> Rat -> Rat}
    (hB : Th06PBlind B)
    (hBC : Th06PBlind (fun i y => B i y * C i y))
    (hx : ∀ x, B 0 x ≠ 0) :
    Th06PBlind C := by
  intro i j x
  exact th06p_recovery_at_of_nonzero hB hBC (hx x) i j

/- (5) Nonzero is load-bearing, packaged with (1): the hiding
    factor there vanishes, so no recovery without it. -/
theorem th06p_nonzero_load_bearing :
    ∃ B C : Nat -> Rat -> Rat,
      Th06PBlind B ∧ ¬ Th06PBlind C ∧
      Th06PBlind (fun i x => B i x * C i x) ∧
      B 0 0 = 0 := by
  refine ⟨fun _i _x => 0, th06pMarker, ?_,
    th06p_marker_not_blind, ?_, rfl⟩
  · intro i j x
    rfl
  · intro i j x
    show (0 : Rat) * th06pMarker i x =
      (0 : Rat) * th06pMarker j x
    grind

/- (6) Packaged boundary: recovery exactly under nonzero, and
    without it a blind product proves nothing about either
    factor (zero hiding and reciprocal cancellation). -/
theorem th06p_product_boundary :
    (∀ B C : Nat -> Rat -> Rat, Th06PBlind B ->
      Th06PBlind (fun i y => B i y * C i y) ->
      (∀ x, B 0 x ≠ 0) -> Th06PBlind C) ∧
    (∃ B C : Nat -> Rat -> Rat,
      ¬ Th06PBlind B ∧ ¬ Th06PBlind C ∧
      Th06PBlind (fun i x => B i x * C i x)) := by
  exact ⟨fun _B _C hB hBC hx =>
      th06p_recovery_of_nonzero_everywhere hB hBC hx,
    th06p_reciprocal_pair_blind_product⟩

#check @Th06PBlind
#check @th06p_marker_not_blind
#check @th06p_zero_hides_leak
#check @th06p_reciprocal_pair_blind_product
#check @th06p_recovery_at_of_nonzero
#check @th06p_recovery_of_nonzero_everywhere
#check @th06p_nonzero_load_bearing
#check @th06p_product_boundary
