/- theorem-74: Nat divisibility boundary.  Divisibility
  from scratch: `Divides a b` means some quotient `k`
  with `b = a * k`.  No gcd/lcm/coprime/divisibility
  module exists in this repo yet, and this family is
  distinct from theorem-37 parity (a two-valued residue
  shadow), theorem-36 halving and the neighbouring
  sequence/recurrence boundaries: here the object is a
  relation between two numbers, not a sequence or a
  residue.  Pinned: reflexivity and transitivity, every
  number divides 0 while 0 divides only 0, 1 divides
  everything and only 1 divides 1, closure under sums,
  truncated differences, multiples on either side and
  linear combinations, a nonzero multiple is at least
  the divisor so the only multiple below the divisor is
  0 itself, antisymmetry (mutual divisibility forces
  equality), distinct multiples are spaced at least the
  divisor apart, no number from 2 up divides its own
  successor, and every common divisor of consecutive
  numbers is 1.  Boundary: divisibility is a partial
  order-like relation, not a total one -- neither of 2
  and 3 divides the other -- and the zero boundary is
  asymmetric: everything divides 0, yet 0 divides
  nothing else.  Classical prior art.  Condition 8: no
  novelty claim.  Core Lean only, no sorry. -/

namespace Theorem74

/-- Divisibility from scratch: `a` divides `b` when
    some quotient `k` satisfies `b = a * k`. -/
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

/-- Transitivity: a divisor of a divisor divides. -/
theorem divides_trans {a b c : Nat}
    (hab : Divides a b) (hbc : Divides b c) :
    Divides a c := by
  obtain ⟨x, hx⟩ := hab
  obtain ⟨y, hy⟩ := hbc
  exact ⟨x * y, by rw [hy, hx, Nat.mul_assoc]⟩

/-- Closure under sums. -/
theorem divides_add {a b c : Nat}
    (hb : Divides a b) (hc : Divides a c) :
    Divides a (b + c) := by
  obtain ⟨x, hx⟩ := hb
  obtain ⟨y, hy⟩ := hc
  exact ⟨x + y, by rw [Nat.mul_add, ← hx, ← hy]⟩

/-- Closure under truncated differences: even when the
    subtraction truncates to 0, divisibility survives. -/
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

/-- A multiple on the left stays divisible. -/
theorem divides_mul_left {a b : Nat}
    (h : Divides a b) (c : Nat) :
    Divides a (c * b) := by
  obtain ⟨x, hx⟩ := h
  exact ⟨c * x, by
    rw [hx, Nat.mul_comm c (a * x), Nat.mul_assoc,
      Nat.mul_comm x c]⟩

/-- Every number divides its own multiples, both ways. -/
theorem divides_self_mul (a b : Nat) :
    Divides a (a * b) ∧ Divides a (b * a) :=
  ⟨⟨b, rfl⟩, ⟨b, Nat.mul_comm b a⟩⟩

/-- Closure under linear combinations: a common divisor
    divides every combination of the two numbers. -/
theorem divides_linear_combination {d a b : Nat}
    (ha : Divides d a) (hb : Divides d b)
    (x y : Nat) :
    Divides d (a * x + b * y) :=
  divides_add (divides_mul_right ha x)
    (divides_mul_right hb y)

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

/-- The only multiple strictly below the divisor is 0. -/
theorem eq_zero_of_divides_of_lt {a b : Nat}
    (h : Divides a b) (hlt : b < a) : b = 0 := by
  by_cases hb : b = 0
  · exact hb
  · have hle := le_of_divides hb h
    omega

/-- Antisymmetry: mutual divisibility forces equality.
    With reflexivity and transitivity, divisibility is
    a partial order on the naturals. -/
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

/-- Spacing boundary: two distinct multiples of `a`
    differ by at least `a`; there is no multiple
    strictly between consecutive multiples. -/
theorem divides_spacing {a b c : Nat}
    (hb : Divides a b) (hc : Divides a c)
    (hlt : b < c) : b + a ≤ c := by
  obtain ⟨x, hx⟩ := hb
  obtain ⟨y, hy⟩ := hc
  have hxy : x < y := by
    by_cases h : x < y
    · exact h
    · have hle : a * y ≤ a * x :=
        Nat.mul_le_mul_left a (by omega)
      have hcb : c ≤ b := by
        rw [hx, hy]; exact hle
      omega
  have hstep : a * (x + 1) ≤ a * y :=
    Nat.mul_le_mul_left a (by omega)
  rw [Nat.mul_add, Nat.mul_one] at hstep
  rw [hx, hy]
  exact hstep

/-- Every common divisor of consecutive numbers is 1:
    consecutive numbers are coprime in divisor form. -/
theorem common_divisor_consecutive {d a : Nat}
    (h1 : Divides d a) (h2 : Divides d (a + 1)) :
    d = 1 := by
  have hdiff : Divides d ((a + 1) - a) :=
    divides_sub h2 h1
  have hone : (a + 1) - a = 1 := by omega
  rw [hone] at hdiff
  exact divides_one_iff.mp hdiff

/-- No number from 2 up divides its own successor. -/
theorem not_divides_succ_of_two_le {a : Nat}
    (ha : 2 ≤ a) : ¬ Divides a (a + 1) := by
  intro h
  have h1 : a = 1 :=
    common_divisor_consecutive (divides_refl a) h
  omega

/-- Boundary witnesses: divisibility is not total
    (neither of 2 and 3 divides the other), 6 divides
    36 but not 35, everything divides 0, and 0 does
    not divide 5. -/
theorem divides_witnesses :
    Divides 6 36 ∧ ¬ Divides 6 35 ∧
    ¬ Divides 2 3 ∧ ¬ Divides 3 2 ∧
    Divides 100 0 ∧ ¬ Divides 0 5 := by
  refine ⟨⟨6, by decide⟩, ?_, ?_, ?_,
    divides_zero 100, ?_⟩ <;>
    rintro ⟨k, hk⟩ <;> omega

end Theorem74
