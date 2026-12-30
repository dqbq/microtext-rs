/- theorem-76: Nat gcd boundary.  The Euclidean
  algorithm from scratch, with explicit fuel:
  `gcdF 0 a b = a`, `gcdF (fuel+1) a 0 = a`, and
  `gcdF (fuel+1) a (b+1) = gcdF fuel (b+1) (a % (b+1))`.
  No gcd module existed in this repo (theorem-74's header
  names the gap): theorem-74 pinned divisibility as a
  relation between two numbers, Lean05 pinned the
  quotient/remainder decomposition, and the neighbouring
  boundaries are sequences; here the object is an
  algorithm and the question is what its fuel buys.
  Pinned: every common divisor of `a` and `b` divides
  `gcdF fuel a b` at ANY fuel (the invariant survives
  even fuel exhaustion); once `b < fuel` the result
  also divides both `a` and `b`, so it is the greatest
  common divisor in the divisibility order, unique
  against any other candidate, independent of the exact
  fuel, and symmetric in its arguments; `gcdF fuel a a
  = a`, a `1` on either side forces `1`, consecutive
  numbers give `1`, `0` on the left returns the right
  argument, the result is positive unless both inputs
  are `0`, and it never exceeds a nonzero input.
  Boundary: the fuel condition `b < fuel` is sufficient
  but far from necessary -- `gcdF 2 48 36 = 12` already,
  although `36 < 2` is false -- while too little fuel
  returns an input untouched: zero fuel returns `a`
  whatever `b` is, and one fuel returns `b` whatever
  `a` is (`gcdF 1 48 36 = 36`, not `12`).  The
  remainder step is exactly where the progress hides:
  the new second argument `a % (b+1)` is strictly below
  `b+1`, which is why `b < fuel` always suffices.
  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry. -/

namespace Theorem76

/-- Divisibility from scratch, as in theorem-74: `a`
    divides `b` when some quotient `k` has `b = a * k`. -/
abbrev Divides (a b : Nat) : Prop := ∃ k, b = a * k

theorem divides_refl (a : Nat) : Divides a a :=
  ⟨1, (Nat.mul_one a).symm⟩

theorem divides_zero (a : Nat) : Divides a 0 :=
  ⟨0, (Nat.mul_zero a).symm⟩

theorem one_divides (b : Nat) : Divides 1 b :=
  ⟨b, (Nat.one_mul b).symm⟩

/-- The zero boundary is asymmetric: 0 divides only 0. -/
theorem zero_divides_iff {b : Nat} :
    Divides 0 b ↔ b = 0 := by
  constructor
  · rintro ⟨k, hk⟩; omega
  · intro h; exact ⟨0, by omega⟩

/-- Closure under sums. -/
theorem divides_add {a b c : Nat}
    (hb : Divides a b) (hc : Divides a c) :
    Divides a (b + c) := by
  obtain ⟨x, hx⟩ := hb
  obtain ⟨y, hy⟩ := hc
  exact ⟨x + y, by rw [Nat.mul_add, ← hx, ← hy]⟩

/-- Closure under truncated differences. -/
theorem divides_sub {a b c : Nat}
    (hb : Divides a b) (hc : Divides a c) :
    Divides a (b - c) := by
  obtain ⟨x, hx⟩ := hb
  obtain ⟨y, hy⟩ := hc
  by_cases h : y ≤ x
  · obtain ⟨d, hd⟩ := Nat.le.dest h
    exact ⟨d, by rw [hx, hy, ← hd, Nat.mul_add]; omega⟩
  · have hbc : b ≤ c := by
      rw [hx, hy]
      exact Nat.mul_le_mul_left a (by omega)
    exact ⟨0, by rw [Nat.mul_zero]; omega⟩

/-- A multiple on the right stays divisible. -/
theorem divides_mul_right {a b : Nat}
    (h : Divides a b) (c : Nat) :
    Divides a (b * c) := by
  obtain ⟨x, hx⟩ := h
  exact ⟨x * c, by rw [hx, Nat.mul_assoc]⟩

/-- A common divisor divides `a - b * q` for every
    quotient candidate `q`, by induction on `q`. -/
theorem divides_sub_mul {d a b : Nat}
    (ha : Divides d a) (hb : Divides d b) :
    ∀ q, Divides d (a - b * q) := by
  intro q
  induction q with
  | zero =>
    rw [Nat.mul_zero]
    exact ha
  | succ q ih =>
    have heq : a - b * (q + 1) = (a - b * q) - b := by
      rw [Nat.mul_add, Nat.mul_one]; omega
    rw [heq]
    exact divides_sub ih hb

/-- A common divisor divides the remainder: the
    Euclidean step preserves common divisors. -/
theorem divides_mod {d a b : Nat}
    (ha : Divides d a) (hb : Divides d b) :
    Divides d (a % b) := by
  have hrec := Nat.div_add_mod a b
  have hsub := divides_sub_mul ha hb (a / b)
  have heq : a - b * (a / b) = a % b := by omega
  rw [heq] at hsub
  exact hsub

/-- A nonzero multiple is at least the divisor. -/
theorem le_of_divides {a b : Nat} (hb : b ≠ 0)
    (h : Divides a b) : a ≤ b := by
  obtain ⟨k, hk⟩ := h
  have hk0 : k ≠ 0 := by
    rintro rfl
    rw [Nat.mul_zero] at hk
    exact hb hk
  have hle : a * 1 ≤ a * k :=
    Nat.mul_le_mul_left a (by omega)
  rw [Nat.mul_one] at hle
  omega

/-- Every multiple is either 0 or at least the divisor. -/
theorem divides_eq_zero_or_le {a b : Nat}
    (h : Divides a b) : b = 0 ∨ a ≤ b := by
  by_cases hb : b = 0
  · exact Or.inl hb
  · exact Or.inr (le_of_divides hb h)

/-- Antisymmetry: mutual divisibility forces equality. -/
theorem divides_antisymm {a b : Nat}
    (hab : Divides a b) (hba : Divides b a) :
    a = b := by
  rcases divides_eq_zero_or_le hab with h | h
  · rw [h] at hba
    exact (zero_divides_iff.mp hba).trans h.symm
  · rcases divides_eq_zero_or_le hba with h' | h'
    · rw [h'] at hab
      exact h'.trans (zero_divides_iff.mp hab).symm
    · omega

/-- Only 1 divides 1. -/
theorem divides_one_iff {a : Nat} :
    Divides a 1 ↔ a = 1 := by
  constructor
  · intro h
    have hle : a ≤ 1 := le_of_divides (by decide) h
    have ha0 : a ≠ 0 := by
      rintro rfl
      exact (by decide : ¬ ((1 : Nat) = 0))
        (zero_divides_iff.mp h)
    omega
  · rintro rfl
    exact one_divides 1

/-- Every common divisor of consecutive numbers is 1. -/
theorem common_divisor_consecutive {d a : Nat}
    (h1 : Divides d a) (h2 : Divides d (a + 1)) :
    d = 1 := by
  have hdiff : Divides d ((a + 1) - a) :=
    divides_sub h2 h1
  have hone : (a + 1) - a = 1 := by omega
  rw [hone] at hdiff
  exact divides_one_iff.mp hdiff

/-- The Euclidean algorithm with explicit fuel.  Each
    step replaces `(a, b+1)` by `(b+1, a % (b+1))`; the
    new second argument is strictly smaller, so fuel
    exceeding the second argument always suffices. -/
def gcdF : Nat -> Nat -> Nat -> Nat
  | 0, a, _ => a
  | _ + 1, a, 0 => a
  | fuel + 1, a, b + 1 => gcdF fuel (b + 1) (a % (b + 1))

theorem gcdF_zero_fuel (a b : Nat) : gcdF 0 a b = a := rfl

theorem gcdF_succ_zero (fuel a : Nat) :
    gcdF (fuel + 1) a 0 = a := rfl

/-- The Euclidean step, exactly. -/
theorem gcdF_step (fuel a b : Nat) :
    gcdF (fuel + 1) a (b + 1) =
      gcdF fuel (b + 1) (a % (b + 1)) := rfl

/-- One unit of fuel returns the second argument
    untouched, whatever the first argument is: the step
    is taken but its result is never read. -/
theorem gcdF_one_succ (a b : Nat) :
    gcdF 1 a (b + 1) = b + 1 := rfl

theorem gcdF_48_36 : gcdF 10 48 36 = 12 := by decide
theorem gcdF_100_75 : gcdF 10 100 75 = 25 := by decide
theorem gcdF_17_5 : gcdF 10 17 5 = 1 := by decide
theorem gcdF_0_7 : gcdF 10 0 7 = 7 := by decide
theorem gcdF_7_0 : gcdF 10 7 0 = 7 := by decide

/-- The invariant at any fuel: every common divisor of
    the inputs divides the output, even when the fuel
    runs out mid-algorithm. -/
theorem common_divides_gcdF :
    ∀ (fuel a b d : Nat),
      Divides d a -> Divides d b ->
      Divides d (gcdF fuel a b) := by
  intro fuel
  induction fuel with
  | zero =>
    intro a b d ha _hb
    exact ha
  | succ fuel ih =>
    intro a b d ha hb
    cases b with
    | zero => exact ha
    | succ b =>
      rw [gcdF_step]
      exact ih (b + 1) (a % (b + 1)) d hb
        (divides_mod ha hb)

/-- With fuel exceeding the second argument, the output
    divides both inputs: the algorithm has finished. -/
theorem gcdF_divides_both :
    ∀ (fuel a b : Nat), b < fuel ->
      Divides (gcdF fuel a b) a ∧
      Divides (gcdF fuel a b) b := by
  intro fuel
  induction fuel with
  | zero =>
    intro a b h
    omega
  | succ fuel ih =>
    intro a b h
    cases b with
    | zero =>
      exact ⟨divides_refl a, divides_zero a⟩
    | succ b =>
      rw [gcdF_step]
      have hmod : a % (b + 1) < b + 1 :=
        Nat.mod_lt a (by omega)
      have hlt : a % (b + 1) < fuel := by omega
      obtain ⟨h1, h2⟩ := ih (b + 1) (a % (b + 1)) hlt
      constructor
      · have hsum : Divides
            (gcdF fuel (b + 1) (a % (b + 1)))
            ((b + 1) * (a / (b + 1)) + a % (b + 1)) :=
          divides_add
            (divides_mul_right h1 (a / (b + 1))) h2
        have hrec := Nat.div_add_mod a (b + 1)
        rw [hrec] at hsum
        exact hsum
      · exact h1

/-- The full characterisation at sufficient fuel: a
    common divisor that every common divisor divides. -/
theorem gcdF_is_greatest {fuel a b : Nat}
    (h : b < fuel) :
    (Divides (gcdF fuel a b) a ∧
     Divides (gcdF fuel a b) b) ∧
    ∀ d, Divides d a -> Divides d b ->
      Divides d (gcdF fuel a b) :=
  ⟨gcdF_divides_both fuel a b h,
   fun d ha hb => common_divides_gcdF fuel a b d ha hb⟩

/-- Uniqueness: any other candidate with the same two
    properties equals the algorithm's output. -/
theorem gcdF_eq_of_isGcd {fuel a b g : Nat}
    (h : b < fuel)
    (hga : Divides g a) (hgb : Divides g b)
    (hgreat : ∀ d, Divides d a -> Divides d b ->
      Divides d g) :
    gcdF fuel a b = g := by
  obtain ⟨h1, h2⟩ := gcdF_divides_both fuel a b h
  exact divides_antisymm (hgreat _ h1 h2)
    (common_divides_gcdF fuel a b g hga hgb)

/-- Fuel beyond the second argument is irrelevant: any
    two sufficient fuels give the same value. -/
theorem gcdF_fuel_irrelevant {f1 f2 a b : Nat}
    (h1 : b < f1) (h2 : b < f2) :
    gcdF f1 a b = gcdF f2 a b :=
  gcdF_eq_of_isGcd h1
    (gcdF_divides_both f2 a b h2).1
    (gcdF_divides_both f2 a b h2).2
    (fun d ha hb => common_divides_gcdF f2 a b d ha hb)

/-- Symmetry at sufficient fuel on both sides. -/
theorem gcdF_symm {f1 f2 a b : Nat}
    (h1 : b < f1) (h2 : a < f2) :
    gcdF f1 a b = gcdF f2 b a :=
  gcdF_eq_of_isGcd h1
    (gcdF_divides_both f2 b a h2).2
    (gcdF_divides_both f2 b a h2).1
    (fun d ha hb => common_divides_gcdF f2 b a d hb ha)

/-- A number against itself returns itself. -/
theorem gcdF_self {fuel a : Nat} (h : a < fuel) :
    gcdF fuel a a = a :=
  gcdF_eq_of_isGcd h (divides_refl a) (divides_refl a)
    (fun _d ha _hb => ha)

/-- A 1 on the right forces the answer 1. -/
theorem gcdF_one_right {fuel a : Nat} (h : 1 < fuel) :
    gcdF fuel a 1 = 1 :=
  gcdF_eq_of_isGcd h (one_divides a) (divides_refl 1)
    (fun _d _ha hb => hb)

/-- Consecutive numbers are coprime, algorithmically. -/
theorem gcdF_consecutive {fuel a : Nat}
    (h : a + 1 < fuel) :
    gcdF fuel a (a + 1) = 1 :=
  gcdF_eq_of_isGcd h (one_divides a) (one_divides (a + 1))
    (fun d ha hb => by
      rw [common_divisor_consecutive ha hb]
      exact divides_refl 1)

/-- Zero on the left returns the right argument. -/
theorem gcdF_zero_left {fuel b : Nat} (h : b < fuel) :
    gcdF fuel 0 b = b :=
  gcdF_eq_of_isGcd h (divides_zero b) (divides_refl b)
    (fun _d _ha hb => hb)

/-- Zero on the right returns the left argument at
    every fuel, including zero fuel. -/
theorem gcdF_zero_right (fuel a : Nat) :
    gcdF fuel a 0 = a := by
  cases fuel with
  | zero => rfl
  | succ fuel => rfl

/-- At sufficient fuel the output is positive unless
    both inputs are zero. -/
theorem gcdF_pos {fuel a b : Nat} (h : b < fuel)
    (hor : a ≠ 0 ∨ b ≠ 0) :
    0 < gcdF fuel a b := by
  obtain ⟨h1, h2⟩ := gcdF_divides_both fuel a b h
  by_cases hg : gcdF fuel a b = 0
  · rw [hg] at h1 h2
    rcases hor with ha | hb
    · exact absurd (zero_divides_iff.mp h1) ha
    · exact absurd (zero_divides_iff.mp h2) hb
  · omega

/-- The output never exceeds a nonzero left input. -/
theorem gcdF_le_left {fuel a b : Nat} (h : b < fuel)
    (ha : a ≠ 0) :
    gcdF fuel a b ≤ a :=
  le_of_divides ha (gcdF_divides_both fuel a b h).1

/-- The output never exceeds a nonzero right input. -/
theorem gcdF_le_right {fuel a b : Nat} (h : b < fuel)
    (hb : b ≠ 0) :
    gcdF fuel a b ≤ b :=
  le_of_divides hb (gcdF_divides_both fuel a b h).2

/-- At sufficient fuel, zero output exactly when both
    inputs are zero. -/
theorem gcdF_eq_zero_iff {fuel a b : Nat}
    (h : b < fuel) :
    gcdF fuel a b = 0 ↔ a = 0 ∧ b = 0 := by
  constructor
  · intro hg
    obtain ⟨h1, h2⟩ := gcdF_divides_both fuel a b h
    rw [hg] at h1 h2
    exact ⟨zero_divides_iff.mp h1,
      zero_divides_iff.mp h2⟩
  · rintro ⟨rfl, rfl⟩
    exact gcdF_zero_right fuel 0

/-- The output is not always the left input, nor
    always the right input. -/
theorem gcdF_not_always_input :
    (¬ ∀ fuel a b, gcdF fuel a b = a) ∧
    (¬ ∀ fuel a b, gcdF fuel a b = b) := by
  constructor
  · intro h
    have h1 := h 10 48 36
    have h2 : gcdF 10 48 36 = 12 := by decide
    omega
  · intro h
    have h1 := h 10 48 36
    have h2 : gcdF 10 48 36 = 12 := by decide
    omega

/-- Boundary witnesses: zero fuel returns the left
    input, one fuel returns the right input, yet two
    fuel already finishes 48 and 36 although the
    sufficient condition `36 < 2` fails -- the fuel
    bound is sufficient, nowhere near necessary. -/
theorem gcdF_witnesses :
    gcdF 0 48 36 = 48 ∧
    gcdF 1 48 36 = 36 ∧
    gcdF 2 48 36 = 12 ∧
    ¬ (36 < 2) ∧
    gcdF 1 10 6 = 6 ∧
    gcdF 3 10 6 = 2 ∧
    gcdF 10 48 36 = 12 := by
  decide

end Theorem76
