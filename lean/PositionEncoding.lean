-- Position-encoding escape from F4 rigidity (theorem-06).
-- Token carries position marker, shared maps rescale by Q_i,
-- two active offsets represent additive target exactly.
-- Class R must state position-blind domain explicitly.
-- Core Lean only, no Mathlib.

def B0 (v : Rat) (j : Nat) : Rat := if j = 0 then v else 2 * v

def B1 (v : Rat) (_j : Nat) : Rat := 2 * v

theorem half_two_mul (v : Rat) : (1 : Rat) / 2 * (2 * v) = v := by
  rw [← Rat.mul_assoc, Rat.div_mul_cancel (by decide : (2 : Rat) ≠ 0),
    Rat.one_mul]

theorem position_encoding_prefix0 (v0 : Rat) :
    (1 : Rat) / 1 * B0 v0 0 = v0 := by
  simp only [B0, if_true]
  have h1 : (1 : Rat) / 1 = 1 := by decide
  rw [h1, Rat.one_mul]

theorem position_encoding_prefix_succ (vi vim1 : Rat) (i : Nat) :
    (1 : Rat) / 2 * B0 vi (i + 1) + (1 : Rat) / 2 * B1 vim1 i
      = vi + vim1 := by
  have h : i + 1 ≠ 0 := Nat.succ_ne_zero i
  simp only [B0, B1, if_neg h]
  rw [half_two_mul, half_two_mul]

#check @position_encoding_prefix0
#check @position_encoding_prefix_succ
