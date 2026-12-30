/-
  theorem-52: Nat Jacobsthal boundary.

  jac 0 = 0, jac 1 = 1,
  jac (n + 2) = jac (n + 1) + 2 * jac n, defined
  recursively from scratch (values 0, 1, 1, 3, 5,
  11, 21, 43, ...).  Distinct from theorem-51
  (lazy caterer), theorem-50 (cube), theorem-49
  (pronic), theorem-48 (repunit), theorem-47
  (Mersenne), theorem-43 (Fibonacci) and the other
  existing TheoremNN files: no Jacobsthal file
  existed in lean/.  Facts pinned here: the
  recurrence, the exact gap
  jac (n + 2) - jac (n + 1) = 2 * jac n, monotone
  steps, positivity and oddness from index 1 on,
  zero hit only at zero, the even values 2 and 4
  never hit, strict steps from index 2 on,
  monotonicity in the index, a step at most
  tripling the previous value, k + 1 <= jac (k + 2),
  and unbounded values and gaps.

  The boundary: doubling the history term makes
  every value from jac 1 on odd, so the sequence
  jumps over every even number at least 2 while
  its gaps are exactly twice an earlier value --
  history-dependent like Fibonacci, but with the
  history weighted by 2.  The first step is flat
  (jac 1 = jac 2 = 1, so jac is not injective) and
  every later step is strict.  Classical prior art.
  Condition 8: no novelty claim.  Core Lean only:
  no Mathlib, no sorry.
-/

namespace Theorem52

/-- Jacobsthal numbers, defined from scratch:
    `jac 0 = 0`, `jac 1 = 1`,
    `jac (n + 2) = jac (n + 1) + 2 * jac n`. -/
def jac : Nat -> Nat
  | 0 => 0
  | 1 => 1
  | n + 2 => jac (n + 1) + 2 * jac n

theorem jac_zero : jac 0 = 0 := rfl

theorem jac_one : jac 1 = 1 := rfl

theorem jac_two : jac 2 = 1 := rfl

theorem jac_three : jac 3 = 3 := rfl

theorem jac_succ_succ (n : Nat) :
    jac (n + 2) = jac (n + 1) + 2 * jac n := rfl

/-- The step gap is exactly twice the value two
    steps back: history-dependent, weighted by 2. -/
theorem jac_gap (n : Nat) :
    jac (n + 2) - jac (n + 1) = 2 * jac n := by
  rw [jac_succ_succ]; omega

/-- Monotone step: consecutive values never
    decrease. -/
theorem jac_mono_step (n : Nat) :
    jac n <= jac (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show jac (n + 1) <= jac (n + 2)
    rw [jac_succ_succ]; omega

/-- Every value from `jac 1` on is positive. -/
theorem jac_succ_pos (n : Nat) : 0 < jac (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 0 < jac (n + 2)
    rw [jac_succ_succ]; omega

/-- Every value from `jac 1` on is odd: the doubled
    history term contributes nothing mod 2. -/
theorem jac_succ_odd (n : Nat) :
    jac (n + 1) % 2 = 1 := by
  induction n with
  | zero => decide
  | succ n ih =>
    show jac (n + 2) % 2 = 1
    rw [jac_succ_succ]; omega

/-- Zero is hit only at zero. -/
theorem jac_eq_zero_iff {n : Nat} :
    jac n = 0 ↔ n = 0 := by
  constructor
  · intro h
    cases n with
    | zero => rfl
    | succ n =>
      have hpos := jac_succ_pos n; omega
  · intro h; subst h; rfl

/-- Boundary: 2 is never hit -- `jac 0 = 0` and
    every later value is odd. -/
theorem jac_ne_two (n : Nat) : jac n ≠ 2 := by
  cases n with
  | zero => decide
  | succ n =>
    have h := jac_succ_odd n
    intro heq; omega

/-- Boundary: 4 is never hit, for the same reason. -/
theorem jac_ne_four (n : Nat) : jac n ≠ 4 := by
  cases n with
  | zero => decide
  | succ n =>
    have h := jac_succ_odd n
    intro heq; omega

/-- The first step is flat, so `jac` is not
    injective. -/
theorem jac_not_injective :
    ¬ Function.Injective jac := by
  intro h
  have heq : jac 1 = jac 2 := rfl
  have := h heq
  omega

/-- Every step from index 2 on is strict, because
    the gap there is twice a positive value. -/
theorem jac_strict_step (n : Nat) :
    jac (n + 2) < jac (n + 3) := by
  show jac (n + 2) < jac ((n + 1) + 2)
  rw [jac_succ_succ (n + 1)]
  have heq : jac (n + 1 + 1) = jac (n + 2) := rfl
  have hpos := jac_succ_pos n; omega

/-- Adding to the index never decreases the
    value. -/
theorem jac_mono_add (m k : Nat) :
    jac m <= jac (m + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := jac_mono_step (m + k); omega

/-- Monotonicity in the index. -/
theorem jac_mono {m n : Nat} (h : m <= n) :
    jac m <= jac n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact jac_mono_add m k

/-- A step at most triples the previous value,
    because `jac n <= jac (n + 1)`. -/
theorem jac_succ_succ_le_triple (n : Nat) :
    jac (n + 2) <= 3 * jac (n + 1) := by
  rw [jac_succ_succ]
  have h := jac_mono_step n; omega

/-- Linear lower bound from index 2 on. -/
theorem jac_lower (k : Nat) :
    k + 1 <= jac (k + 2) := by
  induction k with
  | zero => decide
  | succ k ih =>
    show k + 1 + 1 <= jac (k + 3)
    show k + 1 + 1 <= jac ((k + 1) + 2)
    rw [jac_succ_succ (k + 1)]
    have heq : jac (k + 1 + 1) = jac (k + 2) := rfl
    have hpos := jac_succ_pos k; omega

/-- Values grow without bound. -/
theorem jac_unbounded (b : Nat) :
    ∃ n, b < jac n := by
  refine ⟨b + 2, ?_⟩
  have h := jac_lower b; omega

/-- The step gaps grow without bound. -/
theorem jac_gaps_unbounded (b : Nat) :
    ∃ n, b < jac (n + 2) - jac (n + 1) := by
  obtain ⟨m, hm⟩ := jac_unbounded b
  refine ⟨m, ?_⟩
  rw [jac_gap]; omega

/-- Neither additive nor multiplicative: values
    cannot be composed from parts. -/
theorem jac_not_composed :
    jac 4 ≠ jac 2 + jac 2 ∧
    jac 6 ≠ jac 2 * jac 3 := by
  decide

/-- Boundary witnesses: exact small values and
    even numbers skipped between consecutive
    values. -/
theorem jac_witnesses :
    jac 0 = 0 ∧ jac 1 = 1 ∧ jac 2 = 1 ∧
    jac 3 = 3 ∧ jac 4 = 5 ∧ jac 5 = 11 ∧
    jac 6 = 21 ∧ jac 7 = 43 ∧
    jac 3 < 4 ∧ 4 < jac 4 ∧
    jac 4 < 6 ∧ 6 < jac 5 ∧
    jac 4 < 10 ∧ 10 < jac 5 ∧
    jac 5 < 20 ∧ 20 < jac 6 := by
  decide

end Theorem52
