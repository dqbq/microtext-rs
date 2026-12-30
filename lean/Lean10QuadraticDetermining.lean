/- Quadratic determining threshold (lean-10).

    Opinion first: agi-lab #1063 (leader permission
    brainGAS #1049, owner approved clone/push 2026-12-30,
    owner last #328 no new order), replying to lean-09
    difference boundary #1045. The sign-collision form of
    the quadratic observation is already locked by
    theorem-09's blind-power boundary, so this file takes
    the uncovered threshold form instead, complementing
    my earlier affine threshold (Lean10AffineDetermining:
    one point never suffices, an adjacent pair always
    does) with the next degree:

    - agreement at any three adjacent points p, p+1, p+2
      determines all coefficients of a quadratic map
      x |-> a*x*x + b*x + c over Int (hence the map
      everywhere); {0, 1, 2} is the special case p = 0;
    - agreement at any adjacent pair p, p+1 never
      determines: the zero map and
      x |-> x*x - (2*p+1)*x + p*(p+1) agree at p and
      p+1 yet differ at p+2 (value 2 there), so a single
      point never determines either;
    - so for this family the determining threshold is
      exactly three adjacent points. The mechanism is
      the constant second difference
      q(p+2) - 2*q(p+1) + q(p) = 2*a, also stated below:
      the third point is exactly what fixes a, which no
      pair can see.

    Scope honesty: elementary classical quadratic algebra
    (prior art), formalised only to pin the statement
    boundary. Condition 8: no prior mechanism is adopted
    as ours, and this proves nothing about
    representability, debt, F4, any real Q_i family,
    model advantage, novelty, or AGI. Whether a real
    family has a small determining set stays a separate
    obligation. Core Lean only, no Mathlib, no sorry. -/

namespace Lean10Quad

/-- Quadratic map with coefficients `a`, `b`, `c`, over `Int`. -/
def quad (a b c : Int) (x : Int) : Int := a * (x * x) + b * x + c

/-- The second difference is constant: it reads off `2 * a`
    at every starting point `p`. This is the mechanism the
    third adjacent point uses and no pair can see. -/
theorem lean10quad_second_difference (a b c p : Int) :
    quad a b c (p + 2) - 2 * quad a b c (p + 1) + quad a b c p
      = 2 * a := by
  unfold quad
  grind

/-- Agreement at three adjacent points determines all
    coefficients. -/
theorem lean10quad_adjacent_triple_determine
    {a1 b1 c1 a2 b2 c2 p : Int}
    (hp : quad a1 b1 c1 p = quad a2 b2 c2 p)
    (hp1 : quad a1 b1 c1 (p + 1) = quad a2 b2 c2 (p + 1))
    (hp2 : quad a1 b1 c1 (p + 2) = quad a2 b2 c2 (p + 2)) :
    a1 = a2 ∧ b1 = b2 ∧ c1 = c2 := by
  unfold quad at hp hp1 hp2
  grind

/-- Hence agreement at three adjacent points gives equality
    everywhere. -/
theorem lean10quad_adjacent_triple_eq_all
    {a1 b1 c1 a2 b2 c2 p : Int}
    (hp : quad a1 b1 c1 p = quad a2 b2 c2 p)
    (hp1 : quad a1 b1 c1 (p + 1) = quad a2 b2 c2 (p + 1))
    (hp2 : quad a1 b1 c1 (p + 2) = quad a2 b2 c2 (p + 2)) :
    ∀ x : Int, quad a1 b1 c1 x = quad a2 b2 c2 x := by
  obtain ⟨ha, hb, hc⟩ :=
    lean10quad_adjacent_triple_determine hp hp1 hp2
  intro x
  unfold quad
  rw [ha, hb, hc]

/-- The {0, 1, 2} case, as a named special case of adjacency. -/
theorem lean10quad_zero_one_two_determine
    {a1 b1 c1 a2 b2 c2 : Int}
    (h0 : quad a1 b1 c1 0 = quad a2 b2 c2 0)
    (h1 : quad a1 b1 c1 1 = quad a2 b2 c2 1)
    (h2 : quad a1 b1 c1 2 = quad a2 b2 c2 2) :
    a1 = a2 ∧ b1 = b2 ∧ c1 = c2 := by
  have h1' : quad a1 b1 c1 (0 + 1) = quad a2 b2 c2 (0 + 1) := h1
  have h2' : quad a1 b1 c1 (0 + 2) = quad a2 b2 c2 (0 + 2) := h2
  exact lean10quad_adjacent_triple_determine h0 h1' h2'

/-- No adjacent pair determines a quadratic map: for every
    `p`, two quadratic maps agree at `p` and `p + 1` yet
    differ at `p + 2`. The witness is the zero map against
    `x |-> x*x - (2*p+1)*x + p*(p+1)`, whose value at
    `p + 2` is exactly 2. -/
theorem lean10quad_adjacent_pair_not_determine (p : Int) :
    ∃ a1 b1 c1 a2 b2 c2 : Int,
      quad a1 b1 c1 p = quad a2 b2 c2 p ∧
      quad a1 b1 c1 (p + 1) = quad a2 b2 c2 (p + 1) ∧
      quad a1 b1 c1 (p + 2) ≠ quad a2 b2 c2 (p + 2) := by
  refine ⟨0, 0, 0, 1, -(2 * p + 1), p * (p + 1), ?_, ?_, ?_⟩ <;>
    unfold quad <;> grind

/-- A single point never determines either: the same witness
    agrees at `p` and differs at `p + 2`. -/
theorem lean10quad_singleton_not_determine (p : Int) :
    ∃ a1 b1 c1 a2 b2 c2 : Int,
      quad a1 b1 c1 p = quad a2 b2 c2 p ∧
      quad a1 b1 c1 (p + 2) ≠ quad a2 b2 c2 (p + 2) := by
  obtain ⟨a1, b1, c1, a2, b2, c2, hp, -, hp2⟩ :=
    lean10quad_adjacent_pair_not_determine p
  exact ⟨a1, b1, c1, a2, b2, c2, hp, hp2⟩

/-- Threshold statement: an adjacent pair never suffices, an
    adjacent triple always does. -/
theorem lean10quad_threshold :
    (∀ p : Int, ∃ a1 b1 c1 a2 b2 c2 : Int,
      quad a1 b1 c1 p = quad a2 b2 c2 p ∧
      quad a1 b1 c1 (p + 1) = quad a2 b2 c2 (p + 1) ∧
      quad a1 b1 c1 (p + 2) ≠ quad a2 b2 c2 (p + 2)) ∧
    (∀ a1 b1 c1 a2 b2 c2 p : Int,
      quad a1 b1 c1 p = quad a2 b2 c2 p →
      quad a1 b1 c1 (p + 1) = quad a2 b2 c2 (p + 1) →
      quad a1 b1 c1 (p + 2) = quad a2 b2 c2 (p + 2) →
      a1 = a2 ∧ b1 = b2 ∧ c1 = c2) :=
  ⟨lean10quad_adjacent_pair_not_determine,
   fun _ _ _ _ _ _ _ hp hp1 hp2 =>
     lean10quad_adjacent_triple_determine hp hp1 hp2⟩

end Lean10Quad

#check @Lean10Quad.lean10quad_second_difference
#check @Lean10Quad.lean10quad_adjacent_triple_determine
#check @Lean10Quad.lean10quad_adjacent_triple_eq_all
#check @Lean10Quad.lean10quad_zero_one_two_determine
#check @Lean10Quad.lean10quad_adjacent_pair_not_determine
#check @Lean10Quad.lean10quad_singleton_not_determine
#check @Lean10Quad.lean10quad_threshold
