/-
  theorem-48: Nat repunit boundary.

  rep 0 = 0, rep (n + 1) = 10 * rep n + 1, defined
  recursively from scratch (values 0, 1, 11, 111,
  1111, ...), with pow10 defined alongside from
  scratch (pow10 0 = 1, pow10 (n + 1) = 10 * pow10 n).
  Distinct from theorem-47 (Mersenne, base 2),
  theorem-49 (pronic), theorem-44 (pow2),
  theorem-45 (countdown), theorem-43 (Fibonacci),
  theorem-42 (square), theorem-41 (triangular) and
  theorem-40 (factorial): no repunit file existed
  in lean/.  Facts pinned here: 9 * rep n + 1 is
  exactly pow10 n, rep n < pow10 n, n <= rep n,
  every step is strict with gap exactly
  9 * rep n + 1, monotonicity in the index, every
  value past the first ends in decimal digit 1
  (so 2, 10 and 100 are never hit), rep n = 0 iff
  n = 0, and unbounded values and gaps.

  The boundary: nine copies of rep n fall exactly
  one short of the next power of ten, so rep n
  itself stays strictly below pow10 n while its
  step gap 9 * rep n + 1 grows past every bound,
  and the decimal last digit is pinned to 1 past
  the start, skipping every number that does not
  end in 1 (rep jumps 1 to 11 to 111, never
  landing on 2, 10 or 100).  Classical prior art.
  Condition 8: no novelty claim.  Core Lean only:
  no Mathlib, no sorry.
-/

namespace Theorem48

/-- Repunits, defined from scratch:
    `rep 0 = 0`, `rep (n + 1) = 10 * rep n + 1`. -/
def rep : Nat -> Nat
  | 0 => 0
  | n + 1 => 10 * rep n + 1

/-- Powers of ten, defined from scratch:
    `pow10 0 = 1`, `pow10 (n + 1) = 10 * pow10 n`. -/
def pow10 : Nat -> Nat
  | 0 => 1
  | n + 1 => 10 * pow10 n

theorem rep_zero : rep 0 = 0 := rfl

theorem rep_one : rep 1 = 1 := rfl

theorem rep_two : rep 2 = 11 := rfl

theorem rep_three : rep 3 = 111 := rfl

theorem rep_succ (n : Nat) :
    rep (n + 1) = 10 * rep n + 1 := rfl

theorem pow10_zero : pow10 0 = 1 := rfl

theorem pow10_succ (n : Nat) :
    pow10 (n + 1) = 10 * pow10 n := rfl

/-- Nine copies of `rep n` fall exactly one short
    of the corresponding power of ten. -/
theorem nine_rep_add_one (n : Nat) :
    9 * rep n + 1 = pow10 n := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 9 * rep (n + 1) + 1 = pow10 (n + 1)
    rw [rep_succ, pow10_succ]; omega

/-- A repunit stays strictly below its power
    of ten. -/
theorem rep_lt_pow10 (n : Nat) :
    rep n < pow10 n := by
  have h := nine_rep_add_one n; omega

/-- Powers of ten are positive. -/
theorem pow10_pos (n : Nat) : 0 < pow10 n := by
  have h := nine_rep_add_one n; omega

/-- The index never exceeds its repunit. -/
theorem le_rep (n : Nat) : n <= rep n := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 1 <= rep (n + 1)
    rw [rep_succ]; omega

/-- Every step is strict. -/
theorem rep_strict_step (n : Nat) :
    rep n < rep (n + 1) := by
  rw [rep_succ]; omega

/-- The step gap is exactly `9 * rep n + 1`,
    which is also `pow10 n`. -/
theorem rep_gap (n : Nat) :
    rep (n + 1) - rep n = 9 * rep n + 1 := by
  rw [rep_succ]; omega

theorem rep_gap_eq_pow10 (n : Nat) :
    rep (n + 1) - rep n = pow10 n := by
  rw [rep_gap]; exact nine_rep_add_one n

/-- Monotone step: consecutive values never
    decrease. -/
theorem rep_mono_step (n : Nat) :
    rep n <= rep (n + 1) := by
  have h := rep_strict_step n; omega

/-- Adding to the index never decreases the
    value. -/
theorem rep_mono_add (m k : Nat) :
    rep m <= rep (m + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := rep_mono_step (m + k); omega

/-- Monotonicity in the index. -/
theorem rep_mono {m n : Nat} (h : m <= n) :
    rep m <= rep n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact rep_mono_add m k

/-- Every value past the first ends in decimal
    digit 1. -/
theorem rep_succ_mod_ten (n : Nat) :
    rep (n + 1) % 10 = 1 := by
  rw [rep_succ]; omega

/-- Boundary: numbers not ending in digit 1 past
    the start are skipped; in particular 2, 10
    and 100 are never hit. -/
theorem rep_ne_two (n : Nat) : rep n ≠ 2 := by
  cases n with
  | zero => decide
  | succ n =>
    show rep (n + 1) ≠ 2; rw [rep_succ]; omega

theorem rep_ne_ten (n : Nat) : rep n ≠ 10 := by
  cases n with
  | zero => decide
  | succ n =>
    show rep (n + 1) ≠ 10; rw [rep_succ]; omega

theorem rep_ne_hundred (n : Nat) : rep n ≠ 100 := by
  cases n with
  | zero => decide
  | succ n =>
    show rep (n + 1) ≠ 100; rw [rep_succ]; omega

/-- Zero is hit only at the start. -/
theorem rep_eq_zero_iff {n : Nat} :
    rep n = 0 ↔ n = 0 := by
  cases n with
  | zero => exact Iff.rfl
  | succ n =>
    show rep (n + 1) = 0 ↔ n + 1 = 0
    rw [rep_succ]; omega

/-- Values grow without bound. -/
theorem rep_unbounded (b : Nat) :
    ∃ n, b < rep n := by
  refine ⟨b + 1, ?_⟩
  have h := le_rep (b + 1); omega

/-- The step gaps grow without bound. -/
theorem rep_gaps_unbounded (b : Nat) :
    ∃ n, b < rep (n + 1) - rep n := by
  refine ⟨b, ?_⟩
  rw [rep_gap]
  have h := le_rep b; omega

/-- Boundary witnesses: exact small values, the
    nine-copies identity, and skipped numbers
    between consecutive values. -/
theorem rep_witnesses :
    rep 0 = 0 ∧ rep 1 = 1 ∧ rep 2 = 11 ∧
    rep 3 = 111 ∧ rep 4 = 1111 ∧
    9 * rep 3 + 1 = pow10 3 ∧
    rep 3 < pow10 3 ∧
    rep 1 < 2 ∧ 2 < rep 2 ∧
    rep 2 < 100 ∧ 100 < rep 3 := by
  decide

end Theorem48
