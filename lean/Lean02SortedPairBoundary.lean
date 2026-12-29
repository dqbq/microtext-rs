/- Sorted-pair (min, max) determining boundary (lean-02).

    Opinion first: agi-lab #966 (leader permission #961, owner
    last #328, owner explicitly approved pushes 2026-12-30).

    Sorting a pair is a normalisation, and normalisation is a
    quotient: it keeps the unordered content and throws the
    order away. For Nat pairs, with lo = min and hi = max:

    - (lo, hi) is swap-invariant, so it cannot determine order:
      (1, 2) and (2, 1) have the same sorted pair yet differ;
    - the collapse is exactly the swap: every pair is either
      (lo, hi) or (hi, lo), nothing else is identified;
    - at the diagonal the quotient is trivial: lo = hi forces
      a = b, so no distinct pair collapses there;
    - the sum survives sorting: lo + hi = a + b, so any
      quantity depending only on the sum is sorting-blind,
      while order itself is not recoverable from (lo, hi).

    Scope honesty: elementary classical min/max facts (prior
    art), formalised only to pin the statement boundary.
    Condition 8: no prior mechanism is adopted as ours, and
    this proves nothing about representability, debt, F4,
    kappa, c_r, any real Q_i family, model advantage, novelty,
    or AGI. No position-encoding escape is introduced. Core
    Lean only, no Mathlib, no sorry.

    Fix note (lean-02, agi-lab #987): the first version defined
    lo/hi via Nat.min/Nat.max and closed goals with omega;
    omega treats Nat.min/Nat.max as opaque atoms, so six
    proofs failed in CI runs 52637964316 and 52638677872.
    lo/hi now use the generic min/max (definitionally the
    same functions, Nat.min_eq_min / Nat.max_eq_max are rfl)
    and every proof case-splits on a ≤ b and rewrites with
    the core Nat.min_eq_left/right and Nat.max_eq_left/right
    lemmas. No theorem statement is changed or weakened. -/

namespace Lean02SortedPair

/-- The lower coordinate of the sorted pair. -/
def lo (a b : Nat) : Nat := min a b

/-- The upper coordinate of the sorted pair. -/
def hi (a b : Nat) : Nat := max a b

/-- Sorting is ordered: the lower coordinate never exceeds the
    upper one. -/
theorem lean02sp_lo_le_hi (a b : Nat) : lo a b ≤ hi a b := by
  by_cases h : a ≤ b
  · unfold lo hi
    rw [Nat.min_eq_left h, Nat.max_eq_right h]
    exact h
  · have hba : b ≤ a := by omega
    unfold lo hi
    rw [Nat.min_eq_right hba, Nat.max_eq_left hba]
    exact hba

/-- Swap-invariance: sorting cannot see order. -/
theorem lean02sp_swap_invariant (a b : Nat) :
    lo a b = lo b a ∧ hi a b = hi b a := by
  unfold lo hi
  exact ⟨Nat.min_comm a b, Nat.max_comm a b⟩

/-- Order is not determined by the sorted pair: (1, 2) and
    (2, 1) sort identically yet are different pairs. -/
theorem lean02sp_order_not_determined :
    ∃ a b c d : Nat,
      lo a b = lo c d ∧ hi a b = hi c d ∧ (a, b) ≠ (c, d) :=
  ⟨1, 2, 2, 1, by decide, by decide, by decide⟩

/-- The collapse is exactly the swap: every pair is its sorted
    pair or the swap of it, so sorting identifies a pair with
    at most its mirror. -/
theorem lean02sp_recovery_cases (a b : Nat) :
    (a = lo a b ∧ b = hi a b) ∨ (a = hi a b ∧ b = lo a b) := by
  by_cases h : a ≤ b
  · left
    unfold lo hi
    rw [Nat.min_eq_left h, Nat.max_eq_right h]
    exact ⟨rfl, rfl⟩
  · have hba : b ≤ a := by omega
    right
    unfold lo hi
    rw [Nat.min_eq_right hba, Nat.max_eq_left hba]
    exact ⟨rfl, rfl⟩

/-- At the diagonal there is no collapse: if the sorted
    coordinates agree, the original pair was already equal. -/
theorem lean02sp_diagonal_forces_equal {a b : Nat}
    (h : lo a b = hi a b) : a = b := by
  by_cases hab : a ≤ b
  · unfold lo hi at h
    rw [Nat.min_eq_left hab, Nat.max_eq_right hab] at h
    exact h
  · have hba : b ≤ a := by omega
    unfold lo hi at h
    rw [Nat.min_eq_right hba, Nat.max_eq_left hba] at h
    exact h.symm

/-- The sum survives sorting, so sum-only quantities are
    sorting-blind even though order is lost. -/
theorem lean02sp_sum_preserved (a b : Nat) :
    lo a b + hi a b = a + b := by
  by_cases h : a ≤ b
  · unfold lo hi
    rw [Nat.min_eq_left h, Nat.max_eq_right h]
  · have hba : b ≤ a := by omega
    unfold lo hi
    rw [Nat.min_eq_right hba, Nat.max_eq_left hba]
    exact Nat.add_comm b a

/-- Each coordinate is one of the originals: sorting invents
    no new value. -/
theorem lean02sp_lo_is_original (a b : Nat) :
    lo a b = a ∨ lo a b = b := by
  by_cases h : a ≤ b
  · left
    unfold lo
    rw [Nat.min_eq_left h]
  · have hba : b ≤ a := by omega
    right
    unfold lo
    rw [Nat.min_eq_right hba]

theorem lean02sp_hi_is_original (a b : Nat) :
    hi a b = a ∨ hi a b = b := by
  by_cases h : a ≤ b
  · right
    unfold hi
    rw [Nat.max_eq_right h]
  · have hba : b ≤ a := by omega
    left
    unfold hi
    rw [Nat.max_eq_left hba]

end Lean02SortedPair
