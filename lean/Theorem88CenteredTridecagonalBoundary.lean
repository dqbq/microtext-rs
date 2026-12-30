/- theorem-88: Nat centered tridecagonal boundary.
  Centered tridecagonal numbers from scratch by their
  gap recurrence `cdt 0 = 1`,
  `cdt (n+1) = cdt n + 13 * (n+1)`
  (1, 14, 40, 79, 131, 196, ...): a centre dot ringed
  by tridecagonal (13-sided) layers, each new layer
  adding a multiple of thirteen.  Centered tridecagonal
  absence verified by grep over lean/ filenames at
  ce9820e (no tridecagonal file; pronic is theorem-49
  and theorem-61, triangular is theorem-41, centered
  hendecagonal is theorem-81).  Distinct from
  theorem-86 cake numbers, theorem-85 centered
  decagonal (gap multiple of ten), theorem-83
  centered octagonal (gap multiple of eight),
  theorem-81 centered hendecagonal (gap multiple of
  eleven), theorem-87 centered dodecagonal (gap
  multiple of twelve, landed de8d5c6 while this was
  in flight -- first pick collided, switched) and
  the other centered polygonal cases: here growth
  is quadratic with constant second difference
  exactly 13, filling the missing thirteen-sided
  case.  Pinned: every value at least 1
  and at least `13n+1`, strict steps everywhere,
  monotonicity, exact gap `13 * (n+1)`, gaps strictly
  increasing by exactly 13, every value `= 13k+1` for
  some k (hence never a multiple of 13 and never
  `13k+2`), 1 hit exactly at index 0, 14 hit exactly
  at index 1, the whole band 15..39 skipped (27 is
  `13*2+1` yet still never hit), not additive, no
  constant step, unbounded values and gaps.
  Boundary: the `13k+1` invariant is necessary but
  not sufficient -- 27 passes it and is still skipped
  because the gap jumps straight from 14 to 40.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem88

/-- Centered tridecagonal numbers from scratch: seed 1,
    then each layer adds thirteen times the layer index. -/
def cdt : Nat -> Nat
  | 0 => 1
  | n + 1 => cdt n + 13 * (n + 1)

theorem cdt_zero : cdt 0 = 1 := rfl
theorem cdt_one : cdt 1 = 14 := rfl
theorem cdt_two : cdt 2 = 40 := rfl
theorem cdt_three : cdt 3 = 79 := rfl
theorem cdt_four : cdt 4 = 131 := rfl
theorem cdt_five : cdt 5 = 196 := rfl

theorem cdt_succ (n : Nat) :
    cdt (n + 1) = cdt n + 13 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `13 * (n+1)`. -/
theorem cdt_gap (n : Nat) :
    cdt (n + 1) - cdt n = 13 * (n + 1) := by
  rw [cdt_succ]; omega

/-- Every step adds at least 13. -/
theorem cdt_add_thirteen_le_succ (n : Nat) :
    cdt n + 13 <= cdt (n + 1) := by
  rw [cdt_succ]; omega

/-- Every step is strict. -/
theorem cdt_strict_step (n : Nat) :
    cdt n < cdt (n + 1) := by
  have h := cdt_add_thirteen_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cdt_mono_step (n : Nat) :
    cdt n <= cdt (n + 1) := by
  have h := cdt_strict_step n; omega

/-- Gaps strictly increase, by exactly 13 each layer:
    constant second difference 13. -/
theorem cdt_gap_succ (n : Nat) :
    cdt (n + 2) - cdt (n + 1) =
      (cdt (n + 1) - cdt n) + 13 := by
  have h1 : cdt (n + 1) = cdt n + 13 * (n + 1) := cdt_succ n
  have h2 : cdt (n + 2) = cdt (n + 1) + 13 * (n + 2) :=
    cdt_succ (n + 1)
  omega

/-- Linear lower bound: at least `13n+1`, tight at the
    first two indices. -/
theorem thirteen_mul_add_one_le_cdt (n : Nat) :
    13 * n + 1 <= cdt n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cdt_succ]
    show 13 * (n + 1) + 1 <= cdt n + 13 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cdt (n : Nat) :
    1 <= cdt n := by
  have h := thirteen_mul_add_one_le_cdt n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cdt_mono {m n : Nat} (h : m <= n) :
    cdt m <= cdt n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cdt_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `13k+1` invariant: every value is thirteen times
    something plus one. -/
theorem cdt_eq_fourteen_mul_add_one (n : Nat) :
    ∃ k, cdt n = 13 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cdt_succ, hk]; omega⟩

/-- No value is a multiple of 13, and none is `13k+2`:
    the invariant excludes both residue classes. -/
theorem cdt_not_multiple_or_two (n : Nat) :
    (∀ k, cdt n ≠ 13 * k) ∧ (∀ k, cdt n ≠ 13 * k + 2) := by
  obtain ⟨k, hk⟩ := cdt_eq_fourteen_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cdt_eq_one_iff {n : Nat} :
    cdt n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := thirteen_mul_add_one_le_cdt n
      omega
  · rintro rfl; rfl

/-- 14 is hit exactly at index 1. -/
theorem cdt_eq_fourteen_iff {n : Nat} :
    cdt n = 14 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cdt_zero] at h; omega
      · omega
    · have hge : cdt 2 <= cdt n := cdt_mono (by omega)
      rw [cdt_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 15..39 is skipped entirely: every value is
    at most 14 or at least 40. -/
theorem cdt_le_fourteen_or_forty_le (n : Nat) :
    cdt n <= 14 ∨ 40 <= cdt n := by
  by_cases hn : n <= 1
  · left
    have hle : cdt n <= cdt 1 := cdt_mono hn
    rw [cdt_one] at hle
    exact hle
  · right
    have hge : cdt 2 <= cdt n := cdt_mono (by omega)
    rw [cdt_two] at hge
    exact hge

/-- Boundary witness: 27 satisfies the `13k+1` invariant
    (`27 = 13*2+1`) yet is never hit, so the invariant
    is necessary but not sufficient. -/
theorem cdt_ne_twentyseven (n : Nat) : cdt n ≠ 27 := by
  rcases cdt_le_fourteen_or_forty_le n with h | h <;> omega

/-- Not additive: `cdt 2 ≠ cdt 1 + cdt 1` (40 against 28),
    and no constant step: the first two gaps differ. -/
theorem cdt_not_additive_no_constant_step :
    cdt 2 ≠ cdt 1 + cdt 1 ∧
    cdt 1 - cdt 0 ≠ cdt 2 - cdt 1 := by
  decide

/-- Unbounded values: past any bound some layer exceeds
    it, already at index equal to the bound. -/
theorem cdt_unbounded (bound : Nat) :
    ∃ n, bound < cdt n := by
  exact ⟨bound, by
    have h := thirteen_mul_add_one_le_cdt bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds more
    than that bound. -/
theorem cdt_gap_unbounded (bound : Nat) :
    ∃ n, bound < cdt (n + 1) - cdt n := by
  exact ⟨bound, by rw [cdt_gap]; omega⟩

/-- Boundary: 1 and 14 are hit exactly at indices 0
    and 1, the band 15..39 is skipped, and 27 passes
    the `13k+1` invariant yet is never hit. -/
theorem boundary :
    cdt 0 = 1 ∧ cdt 1 = 14 ∧ cdt 2 = 40 ∧
      (∀ n : Nat, cdt n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cdt n = 14 ↔ n = 1) ∧
      (∀ n : Nat, cdt n <= 14 ∨ 40 <= cdt n) ∧
      (∀ n : Nat, cdt n ≠ 27) ∧
      (∀ n : Nat, ∃ k, cdt n = 13 * k + 1) := by
  refine ⟨cdt_zero, cdt_one, cdt_two,
    fun n => cdt_eq_one_iff,
    fun n => cdt_eq_fourteen_iff,
    cdt_le_fourteen_or_forty_le,
    cdt_ne_twentyseven,
    cdt_eq_fourteen_mul_add_one⟩

end Theorem88
