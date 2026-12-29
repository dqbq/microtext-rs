/- Interaction-cancellation escape from F4 rigidity (lean-08).

    Escape 2 of theorem-06: if a slot map may depend on two
    coordinates at once (an interaction map `B_S`, `|S| = 2`),
    rigidity collapses even with both offsets active and the
    input position-blind. One interaction slot represents the
    two-offset additive target exactly at every prefix, and a
    pair of interaction maps can cancel the second coordinate
    so the `Q_i` variation is hidden.

    Hence class R must state the shared single-offset
    hypothesis explicitly; dropping it falsifies `|P| <= 1`.
    Core Lean only (no Mathlib); rationals for reals. -/

/- One interaction slot: depends on both coordinates. -/
def Bpair (vi vim1 : Rat) : Rat := 2 * (vi + vim1)

/- Prefix 0: only the first coordinate exists. -/
theorem interaction_prefix0 (v0 : Rat) :
    (1 : Rat) / 2 * Bpair v0 0 = v0 := by
  simp only [Bpair]
  grind

/- Later prefixes: the normalised single interaction slot
    equals the two-offset target `vi + vim1` exactly,
    although both offsets are active. -/
theorem interaction_one_slot_two_offsets (vi vim1 : Rat) :
    (1 : Rat) / 2 * Bpair vi vim1 = vi + vim1 := by
  simp only [Bpair]
  grind

/- Cancellation pair: the `vim1` terms partly cancel
    (`4 * vim1` against `-2 * vim1`), hiding the
    normalisation variation from the anchored difference. -/
def Bcancel0 (vi vim1 : Rat) : Rat := 2 * vi + 4 * vim1

def Bcancel1 (_vi vim1 : Rat) : Rat := -2 * vim1

theorem interaction_cancellation (vi vim1 : Rat) :
    (1 : Rat) / 2 * Bcancel0 vi vim1
      + (1 : Rat) / 2 * Bcancel1 vi vim1
      = vi + vim1 := by
  simp only [Bcancel0, Bcancel1]
  grind

/- The interaction slot is genuinely two-coordinate: no
    single-coordinate function `f vi` equals it, since
    varying `vim1` alone changes the value. This is the
    exact point where the single-offset hypothesis bites. -/
theorem interaction_not_single_offset :
    ¬ ∃ f : Rat → Rat, ∀ vi vim1 : Rat, Bpair vi vim1 = f vi := by
  rintro ⟨f, hf⟩
  have h0 := hf 0 0
  have h1 := hf 0 1
  simp only [Bpair] at h0 h1
  grind

#check @interaction_prefix0
#check @interaction_one_slot_two_offsets
#check @interaction_cancellation
#check @interaction_not_single_offset
