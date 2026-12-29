/- Representability definitions: position-blindness and prefix weights.

    The representability statement (docs/representability.md v0.2)
    carries hypotheses that until now lived only in prose:
    inputs are position-blind (theorem-06 escape-1: a map that can
    read the prefix index can rescale by `Q_i` and represent two
    active offsets, so the iff is false without this hypothesis),
    and prefix weights are `Q_1 = q_1`, `Q_2 = q_1 + q_2`.

    This file formalises those definitions in core Lean (no
    Mathlib, rationals for reals) and proves the definition-level
    facts the general statement will consume: a position-marker
    map is not position-blind, prefix weights are positive when
    slot weights are, and a single active offset is representable
    (the easy direction of the iff, scalar form). -/

/- A shared map is position-blind when its output depends only on
    the input value, never on the prefix index. This is hypothesis
    H3 of the representability statement, as a definition. -/
def PositionBlind (B : Nat → Rat → Rat) : Prop :=
  ∀ i j x, B i x = B j x

/- Any index-independent map is position-blind. -/
theorem positionBlind_of_index_independent (f : Rat → Rat) :
    PositionBlind (fun _ x => f x) :=
  fun _ _ _ => rfl

/- The position-marker map `x + i` is not position-blind: it reads
    the index, which is exactly the escape route theorem-06 used
    to represent two active offsets. A statement that admits this
    map cannot claim `|P| ≤ 1`. -/
theorem not_positionBlind_marker :
    ¬ PositionBlind (fun i x => x + (i : Rat)) := by
  intro h
  have h01 := h 0 1 0
  grind

/- Prefix weight for the two-slot scalar case: `Q_0 = 0`,
    `Q_1 = q_1`, and `Q_i = q_1 + q_2` for every later prefix.
    The renormalisation denominator in the rigidity proof is
    exactly this `Q_i`. -/
def PrefixQ (q₁ q₂ : Rat) : Nat → Rat
  | 0 => 0
  | 1 => q₁
  | _ + 2 => q₁ + q₂

theorem prefixQ_one (q₁ q₂ : Rat) : PrefixQ q₁ q₂ 1 = q₁ :=
  rfl

theorem prefixQ_two (q₁ q₂ : Rat) : PrefixQ q₁ q₂ 2 = q₁ + q₂ :=
  rfl

/- Later prefixes keep the full weight: no silent renormalisation
    change after both slots are present. -/
theorem prefixQ_succ_succ (q₁ q₂ : Rat) (n : Nat) :
    PrefixQ q₁ q₂ (n + 2) = q₁ + q₂ :=
  rfl

/- Prefix weights at present prefixes are positive when slot
    weights are: denominators in the statement never vanish. -/
theorem prefixQ_one_pos {q₁ q₂ : Rat} (h₁ : 0 < q₁) :
    0 < PrefixQ q₁ q₂ 1 :=
  h₁

theorem prefixQ_two_pos {q₁ q₂ : Rat} (h₁ : 0 < q₁) (h₂ : 0 < q₂) :
    0 < PrefixQ q₁ q₂ 2 := by
  show 0 < q₁ + q₂
  grind

/- Single-offset representability, scalar form: one active offset
    with weight `q` and target `A` is served by the shared map
    value `b = A`, since the renormalised weight `q / q` is `1`.
    This is the easy (`|P| ≤ 1`) direction at definition level. -/
def SingleOffsetRepresentable (q A : Rat) : Prop :=
  0 < q ∧ ∃ b, b * (q / q) = A

theorem singleOffsetRepresentable_of_pos {q A : Rat} (hq : 0 < q) :
    SingleOffsetRepresentable q A := by
  refine ⟨hq, A, ?_⟩
  grind [Rat.ne_of_gt hq]

#check @PositionBlind
#check @not_positionBlind_marker
#check @PrefixQ
#check @prefixQ_two_pos
#check @singleOffsetRepresentable_of_pos
