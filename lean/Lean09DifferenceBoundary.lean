/- Two-value signed-difference observation boundary (lean-09).

    Opinion first: agi-lab #1025 (leader permission
    brainGAS #1019, owner approved clone/push 2026-12-30,
    owner last #328 no new order), replying to lean-08
    mean boundary #1014 and lean-02 sorted pair #990.
    The mean keeps the sum and loses order and spread,
    and is shift-equivariant. The signed difference is
    the dual observation with the opposite profile:

    - location is lost entirely: a common shift leaves
      the difference unchanged, so (1, 0) and (2, 1)
      share a difference while differing in pair and sum;
    - order is kept in the sign: the difference is
      positive iff b < a, zero iff a = b, and swapping
      the values negates it;
    - it is chain-additive: (a - b) + (b - c) = a - c,
      and equal differences are exactly the cross-sum
      equality a + d = c + b;
    - one value plus the difference recovers the other,
      both ways;
    - only jointly with the sum does it recover the
      pair: sum and difference together force both
      values (2 * a = sum + difference), while either
      observation alone does not;
    - scaling passes through, and a doubled difference
      is the difference of the doubled values.

    Scope lock only: this proves no debt definition, no
    representability bound, no model advantage. The
    arithmetic is elementary and classical; no novelty
    is claimed. Core Lean only (no Mathlib, no sorry);
    integers, so every proof is a pure linear Int fact
    for omega (lean-02 #987 lesson: no omega over
    min/max atoms). Condition 8: written from scratch,
    no prior mechanism adopted. -/

/- Own signed difference of two values, defined here so
    the boundary carries no hidden library convention. -/
def lean09Diff (a b : Int) : Int := a - b

/- Location is lost: a common shift changes nothing. -/
theorem lean09diff_shift_invariant (a b t : Int) :
    lean09Diff (a + t) (b + t) = lean09Diff a b := by
  unfold lean09Diff
  omega

/- The difference does not determine the pair or the
    sum: same difference, different values, different
    sum. -/
theorem lean09diff_location_blind :
    ∃ a b c d : Int,
      lean09Diff a b = lean09Diff c d ∧ a ≠ c ∧ b ≠ d ∧
        a + b ≠ c + d := by
  refine ⟨1, 0, 2, 1, ?_, by omega, by omega, by omega⟩
  unfold lean09Diff
  omega

/- Order is kept in the sign, positive side. -/
theorem lean09diff_pos_iff (a b : Int) :
    0 < lean09Diff a b ↔ b < a := by
  unfold lean09Diff
  omega

/- Zero difference is exactly equality of the values. -/
theorem lean09diff_eq_zero_iff (a b : Int) :
    lean09Diff a b = 0 ↔ a = b := by
  unfold lean09Diff
  omega

/- Negative side: the difference is negative iff the
    order is reversed. -/
theorem lean09diff_neg_iff (a b : Int) :
    lean09Diff a b < 0 ↔ a < b := by
  unfold lean09Diff
  omega

/- Swapping the values negates the observation: order
    information survives as sign, unlike the mean. -/
theorem lean09diff_swap_neg (a b : Int) :
    lean09Diff b a = -lean09Diff a b := by
  unfold lean09Diff
  omega

/- Chain additivity: differences telescope. -/
theorem lean09diff_chain (a b c : Int) :
    lean09Diff a b + lean09Diff b c = lean09Diff a c := by
  unfold lean09Diff
  omega

/- Equal differences are exactly cross-sum equality:
    the observation identifies pairs up to common
    shift, nothing coarser and nothing finer. -/
theorem lean09diff_eq_iff_cross_sum (a b c d : Int) :
    lean09Diff a b = lean09Diff c d ↔ a + d = c + b := by
  unfold lean09Diff
  omega

/- One value plus the difference recovers the other,
    both ways. -/
theorem lean09diff_recover_left (a b : Int) :
    a = b + lean09Diff a b := by
  unfold lean09Diff
  omega

theorem lean09diff_recover_right (a b : Int) :
    b = a - lean09Diff a b := by
  unfold lean09Diff
  omega

/- Jointly with the sum the pair is forced: equal sums
    and equal differences give equal values. -/
theorem lean09diff_sum_and_diff_determine
    (a b c d : Int)
    (hsum : a + b = c + d)
    (hdiff : lean09Diff a b = lean09Diff c d) :
    a = c ∧ b = d := by
  unfold lean09Diff at hdiff
  omega

/- The doubling form of joint recovery, stated without
    division so it stays exact over the integers. -/
theorem lean09diff_sum_add_diff (a b : Int) :
    (a + b) + lean09Diff a b = 2 * a := by
  unfold lean09Diff
  omega

theorem lean09diff_sum_sub_diff (a b : Int) :
    (a + b) - lean09Diff a b = 2 * b := by
  unfold lean09Diff
  omega

/- Scaling passes through the observation. -/
theorem lean09diff_scale (a b k : Int) :
    lean09Diff (k * a) (k * b) = k * lean09Diff a b := by
  unfold lean09Diff
  grind

#check @lean09diff_shift_invariant
#check @lean09diff_location_blind
#check @lean09diff_pos_iff
#check @lean09diff_eq_zero_iff
#check @lean09diff_neg_iff
#check @lean09diff_swap_neg
#check @lean09diff_chain
#check @lean09diff_eq_iff_cross_sum
#check @lean09diff_recover_left
#check @lean09diff_recover_right
#check @lean09diff_sum_and_diff_determine
#check @lean09diff_sum_add_diff
#check @lean09diff_sum_sub_diff
#check @lean09diff_scale
