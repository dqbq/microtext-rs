/- theorem-80: Nat common-multiple boundary.  Common
  multiples from scratch: `CommonMultiple a b m` means
  `a` divides `m` and `b` divides `m`, divisibility as
  in theorem-74 (some quotient `k` with `m = a * k`).
  Distinct from theorem-74 divisibility (one divisor),
  theorem-76 gcd (greatest common divisor, the dual
  relation), theorem-78 modular congruence (equal
  remainders) and theorem-79 centered nonagonal (a
  sequence): here the object is the set of common
  multiples of two numbers and its least positive
  member.  Pinned: `a * b` is always a common multiple,
  so one always exists; 0 is always a common multiple;
  symmetry; closure under multiples, sums and scaling
  both bases; a divisor of one base still divides every
  common multiple; every positive common multiple is at
  least each base; when one base divides the other, the
  larger base is the least positive common multiple
  (so `a` for `a, a`, `b` for `1, b`, `a * b` for
  `a, a * b`); least positive common multiples are
  unique when they exist and never exceed `a * b`; a
  positive common multiple exists iff both bases are
  nonzero, and with a zero base 0 is the only common
  multiple, so no least positive one exists there.
  Boundary: being a positive common multiple is
  necessary but NOT sufficient for being least -- 24 is
  a positive common multiple of 4 and 6 (indeed
  `24 = 4 * 6`), yet 12 is a smaller positive one, and
  12 is pinned as the least.  No general existence
  claim for a least positive common multiple is made
  beyond the witnessed/divides cases above.
  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry. -/

namespace Theorem80

/-- Divisibility from scratch, as in theorem-74. -/
abbrev Divides (a b : Nat) : Prop := ∃ k, b = a * k

/-- `m` is a common multiple of `a` and `b`. -/
abbrev CommonMultiple (a b m : Nat) : Prop :=
  Divides a m ∧ Divides b m

/-- `m` is a least positive common multiple of `a`
    and `b`: positive, a common multiple, and no
    positive common multiple is smaller. -/
def LeastPositiveCommonMultiple (a b m : Nat) : Prop :=
  0 < m ∧ CommonMultiple a b m ∧
    ∀ n, 0 < n → CommonMultiple a b n → m ≤ n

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

/-- Transitivity of divisibility. -/
theorem divides_trans {a b c : Nat}
    (hab : Divides a b) (hbc : Divides b c) :
    Divides a c := by
  obtain ⟨x, hx⟩ := hab
  obtain ⟨y, hy⟩ := hbc
  exact ⟨x * y, by rw [hy, hx, Nat.mul_assoc]⟩

/-- The product is always a common multiple, so a
    common multiple always exists. -/
theorem mul_common_multiple (a b : Nat) :
    CommonMultiple a b (a * b) :=
  ⟨⟨b, rfl⟩, ⟨a, Nat.mul_comm a b⟩⟩

theorem common_multiple_exists (a b : Nat) :
    ∃ m, CommonMultiple a b m :=
  ⟨a * b, mul_common_multiple a b⟩

/-- Zero is always a common multiple. -/
theorem zero_common_multiple (a b : Nat) :
    CommonMultiple a b 0 :=
  ⟨⟨0, (Nat.mul_zero a).symm⟩,
   ⟨0, (Nat.mul_zero b).symm⟩⟩

/-- Symmetry in the two bases. -/
theorem common_multiple_symm {a b m : Nat}
    (h : CommonMultiple a b m) :
    CommonMultiple b a m :=
  ⟨h.2, h.1⟩

/-- A number is a common multiple of itself with
    itself, and of 1 with itself. -/
theorem self_common_multiple (a : Nat) :
    CommonMultiple a a a :=
  ⟨⟨1, (Nat.mul_one a).symm⟩,
   ⟨1, (Nat.mul_one a).symm⟩⟩

theorem one_common_multiple (b : Nat) :
    CommonMultiple 1 b b :=
  ⟨⟨b, (Nat.one_mul b).symm⟩,
   ⟨1, (Nat.mul_one b).symm⟩⟩

/-- Multiples of a common multiple are common
    multiples, on either side. -/
theorem common_multiple_mul_right {a b m : Nat}
    (h : CommonMultiple a b m) (c : Nat) :
    CommonMultiple a b (m * c) := by
  obtain ⟨⟨x, hx⟩, ⟨y, hy⟩⟩ := h
  exact ⟨⟨x * c, by rw [hx, Nat.mul_assoc]⟩,
         ⟨y * c, by rw [hy, Nat.mul_assoc]⟩⟩

theorem common_multiple_mul_left {a b m : Nat}
    (h : CommonMultiple a b m) (c : Nat) :
    CommonMultiple a b (c * m) := by
  have h' := common_multiple_mul_right h c
  rwa [Nat.mul_comm m c] at h'

/-- Sums of common multiples are common multiples. -/
theorem common_multiple_add {a b m n : Nat}
    (hm : CommonMultiple a b m)
    (hn : CommonMultiple a b n) :
    CommonMultiple a b (m + n) := by
  obtain ⟨⟨x, hx⟩, ⟨y, hy⟩⟩ := hm
  obtain ⟨⟨u, hu⟩, ⟨v, hv⟩⟩ := hn
  exact ⟨⟨x + u, by rw [Nat.mul_add, ← hx, ← hu]⟩,
         ⟨y + v, by rw [Nat.mul_add, ← hy, ← hv]⟩⟩

/-- Scaling both bases and the multiple by the same
    factor keeps it a common multiple. -/
theorem common_multiple_scale {a b m : Nat}
    (h : CommonMultiple a b m) (c : Nat) :
    CommonMultiple (a * c) (b * c) (m * c) := by
  obtain ⟨⟨x, hx⟩, ⟨y, hy⟩⟩ := h
  constructor
  · exact ⟨x, by
      rw [hx, Nat.mul_assoc a x c, Nat.mul_comm x c,
        ← Nat.mul_assoc]⟩
  · exact ⟨y, by
      rw [hy, Nat.mul_assoc b y c, Nat.mul_comm y c,
        ← Nat.mul_assoc]⟩

/-- A divisor of one base divides every common
    multiple, so it can replace that base. -/
theorem common_multiple_of_divides_left
    {d a b m : Nat} (hd : Divides d a)
    (h : CommonMultiple a b m) :
    CommonMultiple d b m :=
  ⟨divides_trans hd h.1, h.2⟩

/-- Every positive common multiple is at least each
    base. -/
theorem bases_le_of_common_multiple {a b m : Nat}
    (hm : m ≠ 0) (h : CommonMultiple a b m) :
    a ≤ m ∧ b ≤ m :=
  ⟨le_of_divides hm h.1, le_of_divides hm h.2⟩

/-- A common multiple strictly below a base is 0. -/
theorem eq_zero_of_common_multiple_lt {a b m : Nat}
    (h : CommonMultiple a b m) (hlt : m < a) :
    m = 0 := by
  by_cases hm : m = 0
  · exact hm
  · have hle := (bases_le_of_common_multiple hm h).1
    omega

/-- When one base divides the other, the divided
    base is a common multiple of the two. -/
theorem common_multiple_of_divides {a b : Nat}
    (h : Divides a b) : CommonMultiple a b b :=
  ⟨h, ⟨1, (Nat.mul_one b).symm⟩⟩

/-- When one base divides the other and the divided
    base is positive, it is the least positive common
    multiple: every positive common multiple is a
    multiple of it, hence at least it. -/
theorem least_of_divides {a b : Nat} (hb : 0 < b)
    (h : Divides a b) :
    LeastPositiveCommonMultiple a b b := by
  refine ⟨hb, common_multiple_of_divides h, ?_⟩
  intro n hn hcm
  exact le_of_divides (by omega) hcm.2

/-- Witnessed least cases from the divides rule. -/
theorem least_self {a : Nat} (ha : 0 < a) :
    LeastPositiveCommonMultiple a a a :=
  least_of_divides ha ⟨1, (Nat.mul_one a).symm⟩

theorem least_one_left {b : Nat} (hb : 0 < b) :
    LeastPositiveCommonMultiple 1 b b :=
  least_of_divides hb ⟨b, (Nat.one_mul b).symm⟩

theorem least_mul_right {a b : Nat}
    (h : 0 < a * b) :
    LeastPositiveCommonMultiple a (a * b) (a * b) :=
  least_of_divides h ⟨b, rfl⟩

/-- Least positive common multiples are unique when
    they exist. -/
theorem least_unique {a b m n : Nat}
    (hm : LeastPositiveCommonMultiple a b m)
    (hn : LeastPositiveCommonMultiple a b n) :
    m = n := by
  have h1 := hm.2.2 n hn.1 hn.2.1
  have h2 := hn.2.2 m hm.1 hm.2.1
  omega

/-- Symmetry for the least positive common multiple. -/
theorem least_symm {a b m : Nat}
    (h : LeastPositiveCommonMultiple a b m) :
    LeastPositiveCommonMultiple b a m :=
  ⟨h.1, common_multiple_symm h.2.1,
   fun n hn hcm =>
     h.2.2 n hn (common_multiple_symm hcm)⟩

/-- A least positive common multiple never exceeds
    the product of the bases, when that product is
    positive. -/
theorem least_le_mul {a b m : Nat}
    (h : LeastPositiveCommonMultiple a b m)
    (hab : 0 < a * b) : m ≤ a * b :=
  h.2.2 (a * b) hab (mul_common_multiple a b)

/-- With a zero base, 0 is the only common multiple. -/
theorem eq_zero_of_common_multiple_zero_left
    {b m : Nat} (h : CommonMultiple 0 b m) :
    m = 0 := by
  obtain ⟨⟨k, hk⟩, -⟩ := h
  omega

theorem eq_zero_of_common_multiple_zero_right
    {a m : Nat} (h : CommonMultiple a 0 m) :
    m = 0 :=
  eq_zero_of_common_multiple_zero_left
    (common_multiple_symm h)

/-- So with a zero base there is no least positive
    common multiple at all. -/
theorem no_least_zero_left (b : Nat) :
    ∀ m, ¬ LeastPositiveCommonMultiple 0 b m := by
  intro m h
  have h0 := eq_zero_of_common_multiple_zero_left h.2.1
  have hpos := h.1
  omega

theorem no_least_zero_right (a : Nat) :
    ∀ m, ¬ LeastPositiveCommonMultiple a 0 m := by
  intro m h
  have h0 := eq_zero_of_common_multiple_zero_right h.2.1
  have hpos := h.1
  omega

/-- A positive common multiple exists iff both bases
    are nonzero: the product witnesses one direction,
    the zero-base collapse the other. -/
theorem positive_common_multiple_exists_iff
    (a b : Nat) :
    (∃ m, 0 < m ∧ CommonMultiple a b m) ↔
      a ≠ 0 ∧ b ≠ 0 := by
  constructor
  · rintro ⟨m, hm, hcm⟩
    constructor
    · rintro rfl
      have h0 :=
        eq_zero_of_common_multiple_zero_left hcm
      omega
    · rintro rfl
      have h0 :=
        eq_zero_of_common_multiple_zero_right hcm
      omega
  · rintro ⟨ha, hb⟩
    exact ⟨a * b, Nat.mul_pos (by omega) (by omega),
      mul_common_multiple a b⟩

/-- Concrete boundary witnesses for 4 and 6: 12 and
    24 are both positive common multiples. -/
theorem twelve_common_multiple :
    CommonMultiple 4 6 12 :=
  ⟨⟨3, rfl⟩, ⟨2, rfl⟩⟩

theorem twentyfour_common_multiple :
    CommonMultiple 4 6 24 :=
  ⟨⟨6, rfl⟩, ⟨4, rfl⟩⟩

/-- 12 really is the least positive common multiple
    of 4 and 6: any positive common multiple `n = 4x
    = 6y` has `x ≥ 3`, hence `n ≥ 12`. -/
theorem twelve_least :
    LeastPositiveCommonMultiple 4 6 12 := by
  refine ⟨by decide, twelve_common_multiple, ?_⟩
  intro n hn hcm
  obtain ⟨⟨x, hx⟩, ⟨y, hy⟩⟩ := hcm
  omega

/-- Boundary: positive common multiple is necessary
    but not sufficient for least.  24 is a positive
    common multiple of 4 and 6 -- it is even their
    product -- yet it is not least, because 12 is a
    smaller positive common multiple.  Likewise 0 is
    a common multiple but never least positive. -/
theorem positive_common_multiple_not_sufficient :
    CommonMultiple 4 6 24 ∧ 0 < 24 ∧
      ¬ LeastPositiveCommonMultiple 4 6 24 ∧
      CommonMultiple 4 6 0 ∧
      ¬ LeastPositiveCommonMultiple 4 6 0 := by
  refine ⟨twentyfour_common_multiple, by decide,
    ?_, zero_common_multiple 4 6, ?_⟩
  · intro h
    have hle := h.2.2 12 (by decide)
      twelve_common_multiple
    omega
  · intro h
    have hpos := h.1
    omega

end Theorem80
