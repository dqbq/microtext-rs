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
    Lean only, no Mathlib, no sorry. -/

namespace Lean02SortedPair

/-- The lower coordinate of the sorted pair. -/
def lo (a b : Nat) : Nat := Nat.min a b

/-- The upper coordinate of the sorted pair. -/
def hi (a b : Nat) : Nat := Nat.max a b

/-- Sorting is ordered: the lower coordinate never exceeds the
    upper one. -/
theorem lean02sp_lo_le_hi (a b : Nat) : lo a b ≤ hi a b := by
  unfold lo hi
  omega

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
  unfold lo hi
  omega

/-- At the diagonal there is no collapse: if the sorted
    coordinates agree, the original pair was already equal. -/
theorem lean02sp_diagonal_forces_equal {a b : Nat}
    (h : lo a b = hi a b) : a = b := by
  unfold lo hi at h
  omega

/-- The sum survives sorting, so sum-only quantities are
    sorting-blind even though order is lost. -/
theorem lean02sp_sum_preserved (a b : Nat) :
    lo a b + hi a b = a + b := by
  unfold lo hi
  omega

/-- Each coordinate is one of the originals: sorting invents
    no new value. -/
theorem lean02sp_lo_is_original (a b : Nat) :
    lo a b = a ∨ lo a b = b := by
  unfold lo
  omega

theorem lean02sp_hi_is_original (a b : Nat) :
    hi a b = a ∨ hi a b = b := by
  unfold hi
  omega

end Lean02SortedPair
