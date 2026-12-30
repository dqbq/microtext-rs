/-
  theorem-147: Nat derangement (subfactorial) boundary.

  der 0 = 1, der 1 = 0,
  der (n + 2) = (n + 1) * (der (n + 1) + der n),
  defined recursively from scratch (values 1, 0, 1,
  2, 9, 44, 265, ...).  Distinct from the centred-
  polygonal series (theorem-145 centred 47-gonal,
  theorem-146 centred 48-gonal claimed separately)
  and from theorem-43 (Fibonacci), theorem-40
  (factorial) and theorem-63 (Catalan): no
  derangement/subfactorial file existed in lean/
  (absence verified by grep on a fresh clone at
  4fbf640).  Facts pinned here: the recurrence,
  positivity from der 2 on, der n = 0 iff n = 1,
  der (n + 2) >= der (n + 1) + der n, every step
  from der 2 on is strict, n + 1 <= der (n + 2),
  and unbounded values and gaps.

  The boundary: der dips to its unique zero at
  n = 1 (one element cannot be deranged) and
  der 0 = der 2 = 1, so der is not injective and
  not monotone at the start; from der 2 on it
  rises strictly forever, with gaps at least
  n + 1, so no eventual period or constant step
  can describe it.  Classical prior art.
  Condition 8: no novelty claim.  Core Lean only:
  no imports, no Mathlib, no sorry.
-/

namespace Theorem147

/-- Derangement numbers, defined from scratch:
    `der 0 = 1`, `der 1 = 0`,
    `der (n + 2) = (n + 1) * (der (n + 1) + der n)`. -/
def der : Nat -> Nat
  | 0 => 1
  | 1 => 0
  | n + 2 => (n + 1) * (der (n + 1) + der n)

theorem der_zero : der 0 = 1 := rfl

theorem der_one : der 1 = 0 := rfl

theorem der_two : der 2 = 1 := rfl

theorem der_three : der 3 = 2 := rfl

theorem der_four : der 4 = 9 := rfl

theorem der_five : der 5 = 44 := rfl

theorem der_six : der 6 = 265 := rfl

theorem der_succ_succ (n : Nat) :
    der (n + 2) = (n + 1) * (der (n + 1) + der n) := rfl

/-- Consecutive values never both vanish: their
    sum is always positive. -/
theorem der_pair_pos (n : Nat) :
    0 < der n + der (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 0 < der (n + 1) + der (n + 2)
    rw [der_succ_succ]
    have h : 0 < (n + 1) * (der (n + 1) + der n) :=
      Nat.mul_pos (Nat.succ_pos n) (by omega)
    omega

/-- Every value from `der 2` on is positive. -/
theorem der_succ_succ_pos (n : Nat) :
    0 < der (n + 2) := by
  rw [der_succ_succ]
  have h := der_pair_pos n
  exact Nat.mul_pos (Nat.succ_pos n) (by omega)

/-- Zero is hit exactly once, at `n = 1`: a single
    element cannot be deranged, and no other index
    gives zero. -/
theorem der_eq_zero_iff {n : Nat} :
    der n = 0 ↔ n = 1 := by
  constructor
  · intro h
    cases n with
    | zero => exact absurd h (by decide)
    | succ n =>
      cases n with
      | zero => rfl
      | succ n =>
        have h2 : der (n + 2) = 0 := h
        have hpos := der_succ_succ_pos n
        omega
  · intro h
    subst h
    rfl

/-- Helper: `s <= (n + 1) * s` for every `n`. -/
theorem le_succ_mul (n s : Nat) :
    s <= (n + 1) * s := by
  have h : (n + 1) * s = n * s + s := by
    rw [Nat.add_mul, Nat.one_mul]
  omega

/-- Helper: `2 * s <= (n + 2) * s` for every `n`. -/
theorem two_mul_le (n s : Nat) :
    2 * s <= (n + 2) * s := by
  have h : (n + 2) * s = n * s + 2 * s := by
    rw [Nat.add_mul]
  omega

/-- Each value from `der 2` on dominates the sum
    of the two values before it. -/
theorem der_succ_succ_ge_sum (n : Nat) :
    der (n + 1) + der n <= der (n + 2) := by
  rw [der_succ_succ]
  exact le_succ_mul n (der (n + 1) + der n)

/-- Every step from `der 2` on is strict: after
    the initial dip `1, 0, 1`, der never falls or
    repeats again. -/
theorem der_strict_step (n : Nat) :
    der (n + 2) < der (n + 3) := by
  have hrec : der (n + 3) =
      (n + 2) * (der (n + 2) + der (n + 1)) :=
    der_succ_succ (n + 1)
  have h2 := two_mul_le n (der (n + 2) + der (n + 1))
  have hpos := der_succ_succ_pos n
  omega

/-- Monotone step from `der 2` on. -/
theorem der_mono_step (n : Nat) :
    der (n + 2) <= der (n + 3) := by
  have h := der_strict_step n
  omega

/-- The initial dip repeats a value: `der 0 = der 2`,
    so `der` is not injective. -/
theorem der_zero_eq_two : der 0 = der 2 := rfl

/-- `der` eventually dominates the identity with
    room: `n + 1 <= der (n + 2)`. -/
theorem der_ge (n : Nat) : n + 1 <= der (n + 2) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 2 <= der (n + 3)
    have h := der_strict_step n
    omega

/-- Values grow without bound. -/
theorem der_unbounded (b : Nat) :
    ∃ n, b < der n := by
  refine ⟨b + 2, ?_⟩
  have h := der_ge b
  omega

/-- The step gap from `der 2` on is at least
    `n + 1`. -/
theorem der_gap_ge (n : Nat) :
    n + 1 <= der (n + 3) - der (n + 2) := by
  have hrec : der (n + 3) =
      (n + 2) * (der (n + 2) + der (n + 1)) :=
    der_succ_succ (n + 1)
  have h2 := two_mul_le n (der (n + 2) + der (n + 1))
  have hge := der_ge n
  omega

/-- The step gaps grow without bound: no constant
    step and no eventual period can describe `der`. -/
theorem der_gaps_unbounded (b : Nat) :
    ∃ n, b < der (n + 3) - der (n + 2) := by
  refine ⟨b, ?_⟩
  have h := der_gap_ge b
  omega

/-- Boundary witnesses: exact small values, the
    unique zero, the repeated start, and the
    strict rise afterwards. -/
theorem der_witnesses :
    der 0 = 1 ∧ der 1 = 0 ∧ der 2 = 1 ∧
    der 3 = 2 ∧ der 4 = 9 ∧ der 5 = 44 ∧
    der 6 = 265 ∧
    der 1 < der 0 ∧ der 1 < der 2 ∧
    der 2 < der 3 ∧ der 3 < der 4 ∧
    der 4 < der 5 ∧ der 5 < der 6 := by
  decide

end Theorem147
