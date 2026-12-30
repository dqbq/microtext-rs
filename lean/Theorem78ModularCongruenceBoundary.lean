/- theorem-78: Nat modular congruence boundary.
  Congruence modulo `m` from scratch as equality of
  remainders: `Cong m a b` means `a % m = b % m`.
  No congruence-relation module existed in this repo
  (grep finds only the word inside sequence files, e.g.
  theorem-57's "P n congruent n mod 3"): theorem-74
  pinned divisibility as a relation, theorem-76 pinned
  the gcd algorithm, Lean05 pinned the quotient/
  remainder decomposition; here the object is the
  equivalence relation that remainders induce and the
  question is which operations it respects.
  Pinned: `Cong m` is reflexive, symmetric, transitive;
  it respects addition, multiplication and (from-scratch)
  powers on both sides; adding any multiple of `m`
  changes nothing; every number is congruent to a unique
  residue below `m` (for `m > 0`); congruence is exactly
  "equal after adding multiples of `m` to both sides"
  (`a + m*i = b + m*j` for some `i, j`); a smaller
  modulus dividing `m` sees a coarser congruence; and
  `m` divides `a` iff `a` is congruent to `0`.
  Boundary: modulus `0` collapses congruence to plain
  equality (since `a % 0 = a`), modulus `1` collapses
  everything to one class; congruence does not imply
  equality (`3` and `8` mod `5`); cancellation fails
  (`1*2` and `4*2` agree mod `6`, `1` and `4` do not);
  truncated subtraction is not respected (`1` and `6`
  agree mod `5`, subtracting `2` gives `0` and `4`);
  division is not respected either (`6` and `11` agree
  mod `5`, halving gives `3` and `5`).
  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry. -/

namespace Theorem78

/-- Congruence modulo `m`, from scratch: equal
    remainders on division by `m`. -/
abbrev Cong (m a b : Nat) : Prop := a % m = b % m

/-- Powers from scratch, so the power law below needs
    no library exponent. -/
def powN : Nat -> Nat -> Nat
  | _, 0 => 1
  | a, n + 1 => powN a n * a

theorem cong_refl (m a : Nat) : Cong m a a := rfl

theorem cong_symm {m a b : Nat} (h : Cong m a b) :
    Cong m b a := by
  show b % m = a % m
  exact h.symm

theorem cong_trans {m a b c : Nat}
    (h1 : Cong m a b) (h2 : Cong m b c) :
    Cong m a c := by
  show a % m = c % m
  exact h1.trans h2

/-- Equal numbers are congruent, at every modulus. -/
theorem cong_of_eq {m a b : Nat} (h : a = b) :
    Cong m a b := by
  rw [h]

/-- A number is congruent to its own remainder: the
    remainder is a complete invariant of the class. -/
theorem cong_mod_self (m a : Nat) :
    Cong m (a % m) a := by
  show (a % m) % m = a % m
  exact Nat.mod_mod a m

/-- Addition is respected on both sides. -/
theorem cong_add {m a b c d : Nat}
    (h1 : Cong m a b) (h2 : Cong m c d) :
    Cong m (a + c) (b + d) := by
  have h1' : a % m = b % m := h1
  have h2' : c % m = d % m := h2
  show (a + c) % m = (b + d) % m
  rw [Nat.add_mod a c m, Nat.add_mod b d m, h1', h2']

/-- Multiplication is respected on both sides. -/
theorem cong_mul {m a b c d : Nat}
    (h1 : Cong m a b) (h2 : Cong m c d) :
    Cong m (a * c) (b * d) := by
  have h1' : a % m = b % m := h1
  have h2' : c % m = d % m := h2
  show (a * c) % m = (b * d) % m
  rw [Nat.mul_mod a c m, Nat.mul_mod b d m, h1', h2']

/-- Adding the same number to both sides. -/
theorem cong_add_right {m a b : Nat} (h : Cong m a b)
    (c : Nat) : Cong m (a + c) (b + c) :=
  cong_add h (cong_refl m c)

/-- Multiplying both sides by the same number. -/
theorem cong_mul_right {m a b : Nat} (h : Cong m a b)
    (c : Nat) : Cong m (a * c) (b * c) :=
  cong_mul h (cong_refl m c)

/-- Powers are respected: congruent bases give
    congruent powers at every exponent. -/
theorem cong_powN {m a b : Nat} (h : Cong m a b) :
    ∀ n, Cong m (powN a n) (powN b n)
  | 0 => cong_refl m 1
  | n + 1 => cong_mul (cong_powN h n) h

/-- A multiple of the modulus is congruent to zero. -/
theorem cong_mul_self_zero (m k : Nat) :
    Cong m (m * k) 0 := by
  show (m * k) % m = 0 % m
  rw [Nat.mul_mod_right, Nat.zero_mod]

/-- Adding any multiple of `m` changes nothing. -/
theorem cong_add_mul_self (m a k : Nat) :
    Cong m (a + m * k) a := by
  have h := cong_add (cong_refl m a)
    (cong_mul_self_zero m k)
  rwa [Nat.add_zero] at h

/-- In particular `a` is congruent to `a + m`. -/
theorem cong_add_self (m a : Nat) :
    Cong m (a + m) a := by
  have h := cong_add_mul_self m a 1
  rwa [Nat.mul_one] at h

/-- Every number has a residue below the modulus
    (when the modulus is positive) in its class. -/
theorem cong_exists_residue {m : Nat} (hm : 0 < m)
    (a : Nat) :
    ∃ r, r < m ∧ Cong m a r := by
  exact ⟨a % m, Nat.mod_lt a hm,
    cong_symm (cong_mod_self m a)⟩

/-- That residue is unique: two residues below `m`
    in one class are equal. -/
theorem cong_residue_unique {m r s : Nat}
    (hr : r < m) (hs : s < m) (h : Cong m r s) :
    r = s := by
  have h' : r % m = s % m := h
  rw [Nat.mod_eq_of_lt hr, Nat.mod_eq_of_lt hs] at h'
  exact h'

/-- Characterisation: congruence is exactly equality
    after adding multiples of `m` to both sides. -/
theorem cong_iff {m a b : Nat} :
    Cong m a b ↔ ∃ i j, a + m * i = b + m * j := by
  constructor
  · intro h
    have h' : a % m = b % m := h
    have ha := Nat.div_add_mod a m
    have hb := Nat.div_add_mod b m
    exact ⟨b / m, a / m, by omega⟩
  · rintro ⟨i, j, hij⟩
    have h1 : Cong m (a + m * i) a :=
      cong_add_mul_self m a i
    have h2 : Cong m (b + m * j) b :=
      cong_add_mul_self m b j
    rw [hij] at h1
    exact cong_trans (cong_symm h1) h2

/-- A divisor modulus sees a coarser congruence:
    agreement mod `m` implies agreement mod any
    divisor `d` of `m`. -/
theorem cong_of_dvd_modulus {d m a b : Nat}
    (hdm : ∃ t, m = d * t) (h : Cong m a b) :
    Cong d a b := by
  obtain ⟨t, ht⟩ := hdm
  rw [cong_iff] at h ⊢
  obtain ⟨i, j, hij⟩ := h
  refine ⟨t * i, t * j, ?_⟩
  rw [ht, Nat.mul_assoc, Nat.mul_assoc] at hij
  exact hij

/-- Divisibility from scratch, as in theorem-74/76. -/
abbrev Divides (a b : Nat) : Prop := ∃ k, b = a * k

/-- The bridge to divisibility: `m` divides `a`
    iff `a` is congruent to `0` modulo `m`. -/
theorem divides_iff_cong_zero {m a : Nat} :
    Divides m a ↔ Cong m a 0 := by
  constructor
  · rintro ⟨k, rfl⟩
    exact cong_mul_self_zero m k
  · intro h
    have h' : a % m = 0 % m := h
    rw [Nat.zero_mod] at h'
    have ha := Nat.div_add_mod a m
    exact ⟨a / m, by omega⟩

/-- Boundary, modulus zero: congruence collapses to
    plain equality, because `a % 0 = a`. -/
theorem cong_zero_iff {a b : Nat} :
    Cong 0 a b ↔ a = b := by
  show a % 0 = b % 0 ↔ a = b
  rw [Nat.mod_zero, Nat.mod_zero]

/-- Boundary, modulus one: everything is one class. -/
theorem cong_one (a b : Nat) : Cong 1 a b := by
  show a % 1 = b % 1
  rw [Nat.mod_one, Nat.mod_one]

/-- Congruence does not imply equality. -/
theorem cong_not_eq : Cong 5 3 8 ∧ 3 ≠ 8 := by
  constructor <;> decide

/-- Cancellation fails: `1 * 2` and `4 * 2` agree
    modulo `6`, but `1` and `4` do not. -/
theorem cong_no_cancel :
    Cong 6 (1 * 2) (4 * 2) ∧ ¬ Cong 6 1 4 := by
  constructor
  · decide
  · show ¬ (1 % 6 = 4 % 6)
    decide

/-- Truncated subtraction is not respected: `1` and
    `6` agree modulo `5`, but subtracting `2` gives
    `0` and `4`, which do not. -/
theorem cong_no_sub :
    Cong 5 1 6 ∧ ¬ Cong 5 (1 - 2) (6 - 2) := by
  constructor
  · decide
  · show ¬ ((1 - 2) % 5 = (6 - 2) % 5)
    decide

/-- Division is not respected: `6` and `11` agree
    modulo `5`, but halving gives `3` and `5`. -/
theorem cong_no_div :
    Cong 5 6 11 ∧ ¬ Cong 5 (6 / 2) (11 / 2) := by
  constructor
  · decide
  · show ¬ ((6 / 2) % 5 = (11 / 2) % 5)
    decide

/-- Concrete check: `100` is `2` modulo `7`, not `3`,
    and its powers follow: `100^2` is `4` modulo `7`. -/
theorem cong_hundred :
    Cong 7 100 2 ∧ ¬ Cong 7 100 3 ∧
    Cong 7 (powN 100 2) 4 := by
  refine ⟨by decide, ?_, by decide⟩
  show ¬ (100 % 7 = 3 % 7)
  decide

end Theorem78
