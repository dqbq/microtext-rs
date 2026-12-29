/-- Mixed finite difference of `F` over both coordinates,
    perturbing from basepoint `(a, b)` to `(x, y)`. -/
def mixedDiff (F : Int → Int → Int) (a b x y : Int) : Int :=
  F x y - F x b - F a y + F a b

/-- Anchored (Möbius) decomposition for two coordinates:
    constant + order-1 terms + order-2 interaction term. -/
theorem anchored_decomposition_two (F : Int → Int → Int) (a b x y : Int) :
    F x y = F a b + (F x b - F a b) + (F a y - F a b) + mixedDiff F a b x y := by
  unfold mixedDiff
  dsimp only
  omega

/-- Anchoring: the interaction term vanishes when a coordinate
    sits at its basepoint value. -/
theorem mixedDiff_anchor_left (F : Int → Int → Int) (a b y : Int) :
    mixedDiff F a b a y = 0 := by
  unfold mixedDiff
  dsimp only
  omega

theorem mixedDiff_anchor_right (F : Int → Int → Int) (a b x : Int) :
    mixedDiff F a b x b = 0 := by
  unfold mixedDiff
  dsimp only
  omega

/-- Separation, lower-order side: an additive pairwise (here
    order-1 + order-1) function has zero mixed difference. -/
theorem mixedDiff_additive (f g : Int → Int) (a b x y : Int) :
    mixedDiff (fun u v => f u + g v) a b x y = 0 := by
  unfold mixedDiff
  dsimp only
  omega

/-- Separation, product side: the product interaction has mixed
    difference `(x - a) * (y - b)`, nonzero off the basepoint grid.
    Hence product is not additive pairwise. -/
theorem mixedDiff_product (a b x y : Int) :
    mixedDiff (fun u v => u * v) a b x y = (x - a) * (y - b) := by
  unfold mixedDiff
  dsimp only
  rw [Int.mul_sub, Int.sub_mul, Int.sub_mul]
  omega

theorem product_not_additive :
    ¬ ∃ f g : Int → Int, ∀ x y : Int, x * y = f x + g y := by
  intro h
  obtain ⟨f, g, hfg⟩ := h
  have h1 := mixedDiff_additive f g 0 0 1 1
  have h2 : mixedDiff (fun u v => u * v) 0 0 1 1 = 1 := by
    rw [mixedDiff_product]
    decide
  have h3 : mixedDiff (fun u v => u * v) 0 0 1 1
      = mixedDiff (fun u v => f u + g v) 0 0 1 1 := by
    unfold mixedDiff
    dsimp only
    rw [hfg, hfg, hfg, hfg]
  omega

/-- Support depends on basepoint: at `(0,0)` the product `x*y` has
    no order-1 anchored terms; at `(1,1)` it does. Maximum order
    (2) is the same. -/
theorem support_depends_on_basepoint :
    (fun x => (x * 0 : Int) - 0 * 0) = (fun _ => 0)
    ∧ (fun x => (x * 1 : Int) - 1 * 1) ≠ (fun _ => 0) := by
  constructor
  · funext x
    simp
  · intro h
    have := congrFun h 2
    simp at this

/-- Weight rigidity (scalar form): shared nonzero `B` forces equal
    weights. This is the lemma behind the A6 boundary theorem. -/
theorem weight_rigidity (A α α' B : Int) (hB : B ≠ 0)
    (h : A = α * B) (h' : A = α' * B) : α = α' := by
  have h0 : (α - α') * B = 0 := by
    rw [Int.sub_mul]
    omega
  cases Int.mul_eq_zero.mp h0 with
  | inl hsub => omega
  | inr hB' => exact absurd hB' hB
