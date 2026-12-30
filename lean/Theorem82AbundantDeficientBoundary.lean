/- theorem-82: Nat abundant/deficient boundary.  Proper
  divisor sums from scratch: `properDivisorSum n` adds
  every `d` with `0 < d`, `d < n` and `n % d = 0`.
  `Abundant n` is `n < properDivisorSum n`, `Deficient
  n` is `properDivisorSum n < n`, and `Perfect n` is
  the equality boundary between them (positive, so 0
  is excluded).  Distinct from theorem-80 common
  multiples and the theorem-81 squarefree/Harshad/
  perfect family: here the object is the comparison
  of a number against the sum of its proper divisors,
  with abundant and deficient as the two strict sides.
  Pinned: the auxiliary sum is monotone in its bound
  and stabilises once the bound reaches `n`; every
  proper divisor contributes, so is at most the sum;
  with no proper divisor the sum is 0; for `n > 1` the
  sum is positive (1 always contributes); every
  positive `n` is exactly one of abundant, deficient
  or perfect, pairwise exclusive, and not abundant
  iff deficient or perfect; 12 is the least positive
  abundant number (sum 16), 6 is the least positive
  perfect number (sum 6), 1, 2, 3, 5, 7 are deficient
  with sum 0 or 1, and 8 and 10 are deficient while
  18 and 20 are abundant.  Boundary: perfect is
  neither abundant nor deficient -- 6 sits exactly on
  the boundary; being even is not sufficient for
  abundance (8 and 10 are even and deficient, even
  though 4 is a proper divisor of 8), and having a
  proper divisor is not sufficient either (every
  `n > 1` has 1, yet 2 is deficient); 0 is none of
  the three.  Classical prior art.  Condition 8: no
  novelty claim.  Core Lean only, no sorry. -/

namespace Theorem82

/-- Sum of the proper divisors of `n` that are at
    most the bound `k`, built by recursion on `k`. -/
def properSumAux (n : Nat) : Nat → Nat
  | 0 => 0
  | k + 1 =>
      (if k + 1 < n ∧ n % (k + 1) = 0 then k + 1 else 0) +
        properSumAux n k

/-- The sum of all proper divisors of `n`. -/
def properDivisorSum (n : Nat) : Nat :=
  properSumAux n n

/-- `n` is abundant: its proper divisors sum to more
    than `n`. -/
abbrev Abundant (n : Nat) : Prop :=
  n < properDivisorSum n

/-- `n` is deficient: its proper divisors sum to less
    than `n`. -/
abbrev Deficient (n : Nat) : Prop :=
  properDivisorSum n < n

/-- `n` is perfect: positive, and its proper divisors
    sum to exactly `n`, the boundary case. -/
abbrev Perfect (n : Nat) : Prop :=
  0 < n ∧ properDivisorSum n = n

/-- The auxiliary sum is monotone in its bound, one
    step at a time. -/
theorem aux_le_succ (n k : Nat) :
    properSumAux n k ≤ properSumAux n (k + 1) := by
  by_cases h : k + 1 < n ∧ n % (k + 1) = 0 <;>
    simp [properSumAux, h] <;> omega

/-- The auxiliary sum is monotone in its bound. -/
theorem aux_mono {n k m : Nat} (h : k ≤ m) :
    properSumAux n k ≤ properSumAux n m := by
  induction m with
  | zero =>
      have : k = 0 := by omega
      subst this
      exact Nat.le_refl _
  | succ m ih =>
      by_cases hkm : k ≤ m
      · exact Nat.le_trans (ih hkm) (aux_le_succ n m)
      · have : k = m + 1 := by omega
        subst this
        exact Nat.le_refl _

/-- Past the bound `n` nothing new is added: every
    candidate `d ≥ n` fails `d < n`, so the auxiliary
    sum stabilises at the proper divisor sum. -/
theorem aux_stable (n t : Nat) :
    properSumAux n (n + t) = properDivisorSum n := by
  induction t with
  | zero =>
      simp [properDivisorSum]
  | succ t ih =>
      have hstep : n + (t + 1) = (n + t) + 1 := by omega
      rw [hstep]
      have hno : ¬ ((n + t) + 1 < n ∧
          n % ((n + t) + 1) = 0) := by
        intro h
        omega
      simp [properSumAux, hno, ih]

/-- Every proper divisor contributes to the sum, so
    it is at most the auxiliary sum once the bound
    reaches it. -/
theorem aux_ge_of_mem {n d k : Nat} (hd0 : 0 < d)
    (hdn : d < n) (hmod : n % d = 0) (hdk : d ≤ k) :
    d ≤ properSumAux n k := by
  induction k with
  | zero => omega
  | succ k ih =>
      by_cases hdk1 : d = k + 1
      · subst hdk1
        have h : k + 1 < n ∧ n % (k + 1) = 0 :=
          ⟨hdn, hmod⟩
        simp [properSumAux, h] <;> omega
      · have hle : d ≤ properSumAux n k :=
          ih (by omega)
        have hstep := aux_le_succ n k
        omega

/-- In particular every proper divisor of `n` is at
    most the proper divisor sum. -/
theorem le_properDivisorSum_of_mem {n d : Nat}
    (hd0 : 0 < d) (hdn : d < n) (hmod : n % d = 0) :
    d ≤ properDivisorSum n :=
  aux_ge_of_mem hd0 hdn hmod (by omega)

/-- With no proper divisor at all, the auxiliary sum
    is 0 at every bound. -/
theorem aux_eq_zero_of_no_proper_divisor {n : Nat}
    (hno : ∀ d, 0 < d → d < n → n % d ≠ 0) (k : Nat) :
    properSumAux n k = 0 := by
  induction k with
  | zero => rfl
  | succ k ih =>
      have hnot : ¬ (k + 1 < n ∧ n % (k + 1) = 0) := by
        intro h
        exact hno (k + 1) (by omega) h.1 h.2
      simp [properSumAux, hnot, ih]

/-- 1 has no proper divisor, so its sum is 0. -/
theorem properDivisorSum_one :
    properDivisorSum 1 = 0 := by decide

/-- 0 has sum 0 as well. -/
theorem properDivisorSum_zero :
    properDivisorSum 0 = 0 := by decide

/-- For `n > 1`, 1 is always a proper divisor, so
    the proper divisor sum is positive. -/
theorem properDivisorSum_pos {n : Nat} (hn : 1 < n) :
    0 < properDivisorSum n := by
  have h := le_properDivisorSum_of_mem
    (n := n) (d := 1) (by omega) hn (Nat.mod_one n)
  omega

/-- Trichotomy: every positive `n` is abundant,
    deficient or perfect. -/
theorem trichotomy {n : Nat} (hn : 0 < n) :
    Abundant n ∨ Deficient n ∨ Perfect n := by
  rcases Nat.lt_trichotomy (properDivisorSum n) n with
    h | h | h
  · exact Or.inr (Or.inl h)
  · exact Or.inr (Or.inr ⟨hn, h⟩)
  · exact Or.inl h

/-- The three cases are pairwise exclusive. -/
theorem not_abundant_and_deficient {n : Nat}
    (ha : Abundant n) (hd : Deficient n) : False := by
  omega

theorem not_abundant_and_perfect {n : Nat}
    (ha : Abundant n) (hp : Perfect n) : False := by
  omega

theorem not_deficient_and_perfect {n : Nat}
    (hd : Deficient n) (hp : Perfect n) : False := by
  omega

/-- Not abundant means deficient or perfect, for
    positive `n`. -/
theorem not_abundant_iff {n : Nat} (hn : 0 < n) :
    ¬ Abundant n ↔ Deficient n ∨ Perfect n := by
  constructor
  · intro hna
    rcases trichotomy hn with ha | hd | hp
    · exact absurd ha hna
    · exact Or.inl hd
    · exact Or.inr hp
  · rintro (hd | hp) ha
    · exact not_abundant_and_deficient ha hd
    · exact not_abundant_and_perfect ha hp

/-- Not deficient means abundant or perfect, for
    positive `n`. -/
theorem not_deficient_iff {n : Nat} (hn : 0 < n) :
    ¬ Deficient n ↔ Abundant n ∨ Perfect n := by
  constructor
  · intro hnd
    rcases trichotomy hn with ha | hd | hp
    · exact Or.inl ha
    · exact absurd hd hnd
    · exact Or.inr hp
  · rintro (ha | hp) hd
    · exact not_abundant_and_deficient ha hd
    · exact not_deficient_and_perfect hd hp

/-- An abundant number is positive and has a proper
    divisor: with no proper divisor the sum would
    be 0, which cannot exceed `n`. -/
theorem abundant_pos {n : Nat} (ha : Abundant n) :
    0 < n := by
  rcases Nat.eq_zero_or_pos n with rfl | hpos
  · have h0 := properDivisorSum_zero
    omega
  · exact hpos

theorem abundant_has_proper_divisor {n : Nat}
    (ha : Abundant n) :
    ∃ d, 0 < d ∧ d < n ∧ n % d = 0 := by
  rcases Classical.em
      (∃ d, 0 < d ∧ d < n ∧ n % d = 0) with h | h
  · exact h
  · have hno : ∀ d, 0 < d → d < n → n % d ≠ 0 := by
      intro d hd0 hdn hmod
      exact h ⟨d, hd0, hdn, hmod⟩
    have h0 : properDivisorSum n = 0 :=
      aux_eq_zero_of_no_proper_divisor hno n
    omega

/-- Concrete sums: the boundary witnesses. -/
theorem sum_six : properDivisorSum 6 = 6 := by decide

theorem sum_twelve : properDivisorSum 12 = 16 := by
  decide

theorem sum_eight : properDivisorSum 8 = 7 := by decide

theorem sum_ten : properDivisorSum 10 = 8 := by decide

theorem sum_eighteen : properDivisorSum 18 = 21 := by
  decide

theorem sum_twenty : properDivisorSum 20 = 22 := by
  decide

theorem sum_twenty_eight :
    properDivisorSum 28 = 28 := by decide

/-- 12, 18 and 20 are abundant; 28 is perfect. -/
theorem twelve_abundant : Abundant 12 := by decide

theorem eighteen_abundant : Abundant 18 := by decide

theorem twenty_abundant : Abundant 20 := by decide

theorem twenty_eight_perfect : Perfect 28 := by
  decide

/-- 1, 2, 3, 5, 7, 8 and 10 are deficient. -/
theorem one_deficient : Deficient 1 := by decide

theorem two_deficient : Deficient 2 := by decide

theorem three_deficient : Deficient 3 := by decide

theorem five_deficient : Deficient 5 := by decide

theorem seven_deficient : Deficient 7 := by decide

theorem eight_deficient : Deficient 8 := by decide

theorem ten_deficient : Deficient 10 := by decide

/-- 6 is perfect: exactly on the boundary, neither
    abundant nor deficient. -/
theorem six_perfect : Perfect 6 := by decide

theorem six_not_abundant : ¬ Abundant 6 := by decide

theorem six_not_deficient : ¬ Deficient 6 := by
  decide

/-- 12 is the least positive abundant number: every
    positive `n < 12` fails abundance, checked case
    by case. -/
theorem twelve_least_abundant :
    Abundant 12 ∧
      ∀ n, 0 < n → n < 12 → ¬ Abundant n := by
  refine ⟨twelve_abundant, ?_⟩
  intro n hn hlt
  have hcases : n = 1 ∨ n = 2 ∨ n = 3 ∨ n = 4 ∨
      n = 5 ∨ n = 6 ∨ n = 7 ∨ n = 8 ∨ n = 9 ∨
      n = 10 ∨ n = 11 := by omega
  rcases hcases with rfl | rfl | rfl | rfl | rfl |
    rfl | rfl | rfl | rfl | rfl | rfl <;> decide

/-- 6 is the least positive perfect number. -/
theorem six_least_perfect :
    Perfect 6 ∧
      ∀ n, 0 < n → n < 6 → ¬ Perfect n := by
  refine ⟨six_perfect, ?_⟩
  intro n hn hlt
  have hcases : n = 1 ∨ n = 2 ∨ n = 3 ∨ n = 4 ∨
      n = 5 := by omega
  rcases hcases with rfl | rfl | rfl | rfl | rfl <;>
    decide

/-- Boundary: the strict sides are real and the
    equality case is neither.  12 is abundant, 8 is
    deficient, 6 is perfect and neither abundant nor
    deficient, and 0 is none of the three.  Being
    even is not sufficient for abundance (8 and 10),
    and having a proper divisor is not sufficient
    either: 4 is a proper divisor of 8 and 1 is a
    proper divisor of 2, yet both are deficient. -/
theorem boundary :
    Abundant 12 ∧ Deficient 8 ∧ Perfect 6 ∧
      ¬ Abundant 6 ∧ ¬ Deficient 6 ∧
      ¬ Abundant 0 ∧ ¬ Deficient 0 ∧ ¬ Perfect 0 ∧
      Deficient 10 ∧ Deficient 2 ∧
      4 ≤ properDivisorSum 8 ∧
      1 ≤ properDivisorSum 2 := by
  refine ⟨twelve_abundant, eight_deficient,
    six_perfect, six_not_abundant, six_not_deficient,
    by decide, by decide, by decide, ten_deficient,
    two_deficient, ?_, ?_⟩
  · exact le_properDivisorSum_of_mem (by omega)
      (by omega) (by decide)
  · exact le_properDivisorSum_of_mem (by omega)
      (by omega) (by decide)

end Theorem82
