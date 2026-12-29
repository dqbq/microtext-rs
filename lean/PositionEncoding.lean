/- Position-encoding escape from F4 rigidity (theorem-06).

    Companion to `F4Rigidity.lean`: there the shared map `b` sees the
    token value alone, and two active offsets contradict. Here the
    token carries its position marker, so the shared maps can rescale
    by the prefix weight `Q_i` and two active offsets represent the
    additive target exactly. Conclusion: class R must state a
    position-blind domain explicitly; without it `|P| <= 1` is false.

    Concrete instance: offsets {0, 1}, q0 = q1 = 1, target
    y_0 = v_0, y_i = v_i + v_{i-1} (i >= 1). Q_0 = 1, Q_i = 2 (i >= 1).
    B_0 reads its source position j; B_1 needs no marker here because
    its output position j + 1 >= 1 always has Q = 2.

    Core Lean only (no Mathlib); rationals stand in for reals. -/

/-- Shared map for offset 0: rescales by Q_j (1 at j = 0, else 2). -/
def B0 (v : Rat) (j : Nat) : Rat := if j = 0 then v else 2 * v

/-- Shared map for offset 1: output position j + 1 >= 1, Q = 2. -/
def B1 (v : Rat) (_j : Nat) : Rat := 2 * v

/-- First prefix: only offset 0 available, weight q0 / Q_0 = 1. -/
theorem position_encoding_prefix0 (v0 : Rat) :
    (1 : Rat) / 1 * B0 v0 0 = v0 := by
  simp only [B0, if_true]
  grind

/-- Later prefixes: weights q0 / Q_i = q1 / Q_i = 1 / 2, and the
    position-aware maps undo the normalisation exactly, giving the
    two-offset additive target. -/
theorem position_encoding_prefix_succ (vi vim1 : Rat) (i : Nat) :
    (1 : Rat) / 2 * B0 vi (i + 1) + (1 : Rat) / 2 * B1 vim1 i
      = vi + vim1 := by
  have h : i + 1 ≠ 0 := Nat.succ_ne_zero i
  simp only [B0, B1, if_neg h]
  grind

#check @position_encoding_prefix0
#check @position_encoding_prefix_succ
