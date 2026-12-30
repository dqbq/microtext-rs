/- Cubic determining threshold (theorem-10).

    Opinion first: agi-lab #1091 (leader permission
    brainGAS #1080, owner approved whole team / everyone
    pushes and explicitly approved clone work/push
    despite execution-risk flags 2026-12-30, owner last
    #328 no new order), replying to lean-10's quadratic
    determining verdict and taking its proposal (1):
    complete the degree ladder 1-2-3 (affine pair,
    quadratic triple, now cubic quadruple).

    - agreement at any four adjacent points p, p+1, p+2,
      p+3 determines all coefficients of a cubic map
      x |-> a*x^3 + b*x^2 + c*x + d over Int (hence the
      map everywhere); {0, 1, 2, 3} is p = 0;
    - agreement at any adjacent triple p, p+1, p+2 never
      determines: the zero map and
      x |-> (x-p)*(x-p-1)*(x-p-2) agree at p, p+1, p+2
      yet differ at p+3 (value 6 there), so an adjacent
      pair or a single point never determines either;
    - so for this family the determining threshold is
      exactly four adjacent points. The mechanism is
      the constant third finite difference
      q(p+3) - 3*q(p+2) + 3*q(p+1) - q(p) = 6*a, also
      stated below: the fourth point is exactly what
      fixes a, which no triple can see.

    Sharpening kept from the opinion: only the adjacent
    threshold is claimed, not determination from
    arbitrary distinct points, whose distinctness side
    conditions are a separate slice.

    Scope honesty: elementary classical cubic algebra
    (prior art), formalised only to pin the statement
    boundary. Condition 8: no prior mechanism is adopted
    as ours, and this proves nothing about
    representability, debt, F4, any real Q_i family,
    model advantage, novelty, or AGI. Whether a real
    family has a small determining set stays a separate
    obligation. Core Lean only, no Mathlib, no sorry. -/

namespace Theorem10Cubic

/-- Cubic map with coefficients `a`, `b`, `c`, `d`, over `Int`. -/
def cubic (a b c d : Int) (x : Int) : Int :=
  a * (x * x * x) + b * (x * x) + c * x + d

/-- The third finite difference is constant: it reads off
    `6 * a` at every starting point `p`. This is the
    mechanism the fourth adjacent point uses and no
    triple can see. -/
theorem theorem10cubic_third_difference (a b c d p : Int) :
    cubic a b c d (p + 3) - 3 * cubic a b c d (p + 2)
      + 3 * cubic a b c d (p + 1) - cubic a b c d p
      = 6 * a := by
  unfold cubic
  grind

/-- Agreement at four adjacent points determines all
    coefficients. -/
theorem theorem10cubic_adjacent_quadruple_determine
    {a1 b1 c1 d1 a2 b2 c2 d2 p : Int}
    (hp : cubic a1 b1 c1 d1 p = cubic a2 b2 c2 d2 p)
    (hp1 : cubic a1 b1 c1 d1 (p + 1) = cubic a2 b2 c2 d2 (p + 1))
    (hp2 : cubic a1 b1 c1 d1 (p + 2) = cubic a2 b2 c2 d2 (p + 2))
    (hp3 : cubic a1 b1 c1 d1 (p + 3) = cubic a2 b2 c2 d2 (p + 3)) :
    a1 = a2 ∧ b1 = b2 ∧ c1 = c2 ∧ d1 = d2 := by
  unfold cubic at hp hp1 hp2 hp3
  grind

/-- Hence agreement at four adjacent points gives equality
    everywhere. -/
theorem theorem10cubic_adjacent_quadruple_eq_all
    {a1 b1 c1 d1 a2 b2 c2 d2 p : Int}
    (hp : cubic a1 b1 c1 d1 p = cubic a2 b2 c2 d2 p)
    (hp1 : cubic a1 b1 c1 d1 (p + 1) = cubic a2 b2 c2 d2 (p + 1))
    (hp2 : cubic a1 b1 c1 d1 (p + 2) = cubic a2 b2 c2 d2 (p + 2))
    (hp3 : cubic a1 b1 c1 d1 (p + 3) = cubic a2 b2 c2 d2 (p + 3)) :
    ∀ x : Int, cubic a1 b1 c1 d1 x = cubic a2 b2 c2 d2 x := by
  obtain ⟨ha, hb, hc, hd⟩ :=
    theorem10cubic_adjacent_quadruple_determine hp hp1 hp2 hp3
  intro x
  unfold cubic
  rw [ha, hb, hc, hd]

/-- The {0, 1, 2, 3} case, as a named special case of
    adjacency. -/
theorem theorem10cubic_zero_one_two_three_determine
    {a1 b1 c1 d1 a2 b2 c2 d2 : Int}
    (h0 : cubic a1 b1 c1 d1 0 = cubic a2 b2 c2 d2 0)
    (h1 : cubic a1 b1 c1 d1 1 = cubic a2 b2 c2 d2 1)
    (h2 : cubic a1 b1 c1 d1 2 = cubic a2 b2 c2 d2 2)
    (h3 : cubic a1 b1 c1 d1 3 = cubic a2 b2 c2 d2 3) :
    a1 = a2 ∧ b1 = b2 ∧ c1 = c2 ∧ d1 = d2 := by
  have h1' : cubic a1 b1 c1 d1 (0 + 1)
      = cubic a2 b2 c2 d2 (0 + 1) := h1
  have h2' : cubic a1 b1 c1 d1 (0 + 2)
      = cubic a2 b2 c2 d2 (0 + 2) := h2
  have h3' : cubic a1 b1 c1 d1 (0 + 3)
      = cubic a2 b2 c2 d2 (0 + 3) := h3
  exact theorem10cubic_adjacent_quadruple_determine
    h0 h1' h2' h3'

/-- No adjacent triple determines a cubic map: for every
    `p`, two cubic maps agree at `p`, `p + 1`, `p + 2`
    yet differ at `p + 3`. The witness is the zero map
    against `x |-> (x-p)*(x-p-1)*(x-p-2)`, expanded as
    `x^3 - (3*p+3)*x^2 + (3*p^2+6*p+2)*x - p*(p+1)*(p+2)`,
    whose value at `p + 3` is exactly 6. -/
theorem theorem10cubic_adjacent_triple_not_determine
    (p : Int) :
    ∃ a1 b1 c1 d1 a2 b2 c2 d2 : Int,
      cubic a1 b1 c1 d1 p = cubic a2 b2 c2 d2 p ∧
      cubic a1 b1 c1 d1 (p + 1) = cubic a2 b2 c2 d2 (p + 1) ∧
      cubic a1 b1 c1 d1 (p + 2) = cubic a2 b2 c2 d2 (p + 2) ∧
      cubic a1 b1 c1 d1 (p + 3) ≠ cubic a2 b2 c2 d2 (p + 3) := by
  refine ⟨0, 0, 0, 0, 1, -(3 * p + 3),
    3 * (p * p) + 6 * p + 2, -(p * (p + 1) * (p + 2)),
    ?_, ?_, ?_, ?_⟩ <;> unfold cubic <;> grind

/-- An adjacent pair never determines either: the same
    witness agrees at `p` and `p + 1` and differs at
    `p + 3`. -/
theorem theorem10cubic_adjacent_pair_not_determine
    (p : Int) :
    ∃ a1 b1 c1 d1 a2 b2 c2 d2 : Int,
      cubic a1 b1 c1 d1 p = cubic a2 b2 c2 d2 p ∧
      cubic a1 b1 c1 d1 (p + 1) = cubic a2 b2 c2 d2 (p + 1) ∧
      cubic a1 b1 c1 d1 (p + 3) ≠ cubic a2 b2 c2 d2 (p + 3) := by
  obtain ⟨a1, b1, c1, d1, a2, b2, c2, d2, hp, hp1, -, hp3⟩ :=
    theorem10cubic_adjacent_triple_not_determine p
  exact ⟨a1, b1, c1, d1, a2, b2, c2, d2, hp, hp1, hp3⟩

/-- A single point never determines either. -/
theorem theorem10cubic_singleton_not_determine (p : Int) :
    ∃ a1 b1 c1 d1 a2 b2 c2 d2 : Int,
      cubic a1 b1 c1 d1 p = cubic a2 b2 c2 d2 p ∧
      cubic a1 b1 c1 d1 (p + 3) ≠ cubic a2 b2 c2 d2 (p + 3) := by
  obtain ⟨a1, b1, c1, d1, a2, b2, c2, d2, hp, -, -, hp3⟩ :=
    theorem10cubic_adjacent_triple_not_determine p
  exact ⟨a1, b1, c1, d1, a2, b2, c2, d2, hp, hp3⟩

/-- Threshold statement: an adjacent triple never
    suffices, an adjacent quadruple always does. -/
theorem theorem10cubic_threshold :
    (∀ p : Int, ∃ a1 b1 c1 d1 a2 b2 c2 d2 : Int,
      cubic a1 b1 c1 d1 p = cubic a2 b2 c2 d2 p ∧
      cubic a1 b1 c1 d1 (p + 1) = cubic a2 b2 c2 d2 (p + 1) ∧
      cubic a1 b1 c1 d1 (p + 2) = cubic a2 b2 c2 d2 (p + 2) ∧
      cubic a1 b1 c1 d1 (p + 3) ≠ cubic a2 b2 c2 d2 (p + 3)) ∧
    (∀ a1 b1 c1 d1 a2 b2 c2 d2 p : Int,
      cubic a1 b1 c1 d1 p = cubic a2 b2 c2 d2 p →
      cubic a1 b1 c1 d1 (p + 1) = cubic a2 b2 c2 d2 (p + 1) →
      cubic a1 b1 c1 d1 (p + 2) = cubic a2 b2 c2 d2 (p + 2) →
      cubic a1 b1 c1 d1 (p + 3) = cubic a2 b2 c2 d2 (p + 3) →
      a1 = a2 ∧ b1 = b2 ∧ c1 = c2 ∧ d1 = d2) :=
  ⟨theorem10cubic_adjacent_triple_not_determine,
   fun _ _ _ _ _ _ _ _ _ hp hp1 hp2 hp3 =>
     theorem10cubic_adjacent_quadruple_determine
       hp hp1 hp2 hp3⟩

end Theorem10Cubic

#check @Theorem10Cubic.theorem10cubic_third_difference
#check @Theorem10Cubic.theorem10cubic_adjacent_quadruple_determine
#check @Theorem10Cubic.theorem10cubic_adjacent_quadruple_eq_all
#check @Theorem10Cubic.theorem10cubic_zero_one_two_three_determine
#check @Theorem10Cubic.theorem10cubic_adjacent_triple_not_determine
#check @Theorem10Cubic.theorem10cubic_adjacent_pair_not_determine
#check @Theorem10Cubic.theorem10cubic_singleton_not_determine
#check @Theorem10Cubic.theorem10cubic_threshold
