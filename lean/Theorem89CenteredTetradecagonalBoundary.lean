/- theorem-89: Nat centered tetradecagonal boundary.
  Centered tetradecagonal numbers from scratch by their
  gap recurrence `ctd 0 = 1`,
  `ctd (n+1) = ctd n + 14 * (n+1)`
  (1, 15, 43, 85, 141, 211, ...): a centre dot ringed
  by tetradecagonal (14-sided) layers, each new layer
  adding a multiple of fourteen.  Centered
  tetradecagonal absence verified by grep over lean/
  filenames (no tetradecagonal file; centered
  tridecagonal is theorem-88, centered dodecagonal is
  theorem-87, centered decagonal is theorem-85).
  Distinct from the other centered polygonal cases:
  here growth is quadratic with constant second
  difference exactly 14, filling the missing
  fourteen-sided case.  Pinned: every value at least 1
  and at least `14n+1`, strict steps everywhere,
  monotonicity, exact gap `14 * (n+1)`, gaps strictly
  increasing by exactly 14, every value `= 14k+1` for
  some k (hence never a multiple of 14 and never
  `14k+2`), 1 hit exactly at index 0, 15 hit exactly
  at index 1, the whole band 16..42 skipped (29 is
  `14*2+1` yet still never hit), not additive, no
  constant step, unbounded values and gaps.
  Boundary: the `14k+1` invariant is necessary but
  not sufficient -- 29 passes it and is still skipped
  because the gap jumps straight from 15 to 43.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem89

/-- Centered tetradecagonal numbers from scratch: seed 1,
    then each layer adds fourteen times the layer index. -/
def ctd : Nat -> Nat
  | 0 => 1
  | n + 1 => ctd n + 14 * (n + 1)

theorem ctd_zero : ctd 0 = 1 := rfl
theorem ctd_one : ctd 1 = 15 := rfl
theorem ctd_two : ctd 2 = 43 := rfl
theorem ctd_three : ctd 3 = 85 := rfl
theorem ctd_four : ctd 4 = 141 := rfl
theorem ctd_five : ctd 5 = 211 := rfl

theorem ctd_succ (n : Nat) :
    ctd (n + 1) = ctd n + 14 * (n + 1) := rfl

/-- Exact gap: each step adds exactly `14 * (n+1)`. -/
theorem ctd_gap (n : Nat) :
    ctd (n + 1) - ctd n = 14 * (n + 1) := by
  rw [ctd_succ]; omega

/-- Every step adds at least 14. -/
theorem ctd_add_fourteen_le_succ (n : Nat) :
    ctd n + 14 <= ctd (n + 1) := by
  rw [ctd_succ]; omega

/-- Every step is strict. -/
theorem ctd_strict_step (n : Nat) :
    ctd n < ctd (n + 1) := by
  have h := ctd_add_fourteen_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem ctd_mono_step (n : Nat) :
    ctd n <= ctd (n + 1) := by
  have h := ctd_strict_step n; omega

/-- Gaps strictly increase, by exactly 14 each layer:
    constant second difference 14. -/
theorem ctd_gap_succ (n : Nat) :
    ctd (n + 2) - ctd (n + 1) =
      (ctd (n + 1) - ctd n) + 14 := by
  have h1 : ctd (n + 1) = ctd n + 14 * (n + 1) := ctd_succ n
  have h2 : ctd (n + 2) = ctd (n + 1) + 14 * (n + 2) :=
    ctd_succ (n + 1)
  omega

/-- Linear lower bound: at least `14n+1`, tight at the
    first two indices. -/
theorem fourteen_mul_add_one_le_ctd (n : Nat) :
    14 * n + 1 <= ctd n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [ctd_succ]
    show 14 * (n + 1) + 1 <= ctd n + 14 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_ctd (n : Nat) :
    1 <= ctd n := by
  have h := fourteen_mul_add_one_le_ctd n; omega

/-- Monotonicity: later layers never shrink. -/
theorem ctd_mono {m n : Nat} (h : m <= n) :
    ctd m <= ctd n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := ctd_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `14k+1` invariant: every value is fourteen times
    something plus one. -/
theorem ctd_eq_fourteen_mul_add_one (n : Nat) :
    ∃ k, ctd n = 14 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [ctd_succ, hk]; omega⟩

/-- No value is a multiple of 14, and none is `14k+2`:
    the invariant excludes both residue classes. -/
theorem ctd_not_multiple_or_two (n : Nat) :
    (∀ k, ctd n ≠ 14 * k) ∧ (∀ k, ctd n ≠ 14 * k + 2) := by
  obtain ⟨k, hk⟩ := ctd_eq_fourteen_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem ctd_eq_one_iff {n : Nat} :
    ctd n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := fourteen_mul_add_one_le_ctd n
      omega
  · rintro rfl; rfl

/-- 15 is hit exactly at index 1. -/
theorem ctd_eq_fifteen_iff {n : Nat} :
    ctd n = 15 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, ctd_zero] at h; omega
      · omega
    · have hge : ctd 2 <= ctd n := ctd_mono (by omega)
      rw [ctd_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 16..42 is skipped entirely: every value is
    at most 15 or at least 43. -/
theorem ctd_le_fifteen_or_fortythree_le (n : Nat) :
    ctd n <= 15 ∨ 43 <= ctd n := by
  by_cases hn : n <= 1
  · left
    have hle : ctd n <= ctd 1 := ctd_mono hn
    rw [ctd_one] at hle
    exact hle
  · right
    have hge : ctd 2 <= ctd n := ctd_mono (by omega)
    rw [ctd_two] at hge
    exact hge

/-- Boundary witness: 29 satisfies the `14k+1` invariant
    (`29 = 14*2+1`) yet is never hit, so the invariant
    is necessary but not sufficient. -/
theorem ctd_ne_twentynine (n : Nat) : ctd n ≠ 29 := by
  rcases ctd_le_fifteen_or_fortythree_le n with h | h <;> omega

/-- Not additive: `ctd 2 ≠ ctd 1 + ctd 1` (43 against 30),
    and no constant step: the first two gaps differ. -/
theorem ctd_not_additive_no_constant_step :
    ctd 2 ≠ ctd 1 + ctd 1 ∧
    ctd 1 - ctd 0 ≠ ctd 2 - ctd 1 := by
  decide

/-- Unbounded values: past any bound some layer exceeds
    it, already at index equal to the bound. -/
theorem ctd_unbounded (bound : Nat) :
    ∃ n, bound < ctd n := by
  exact ⟨bound, by
    have h := fourteen_mul_add_one_le_ctd bound
    omega⟩

/-- Unbounded gaps: past any bound some layer adds more
    than that bound. -/
theorem ctd_gap_unbounded (bound : Nat) :
    ∃ n, bound < ctd (n + 1) - ctd n := by
  exact ⟨bound, by rw [ctd_gap]; omega⟩

/-- Boundary: 1 and 15 are hit exactly at indices 0
    and 1, the band 16..42 is skipped, and 29 passes
    the `14k+1` invariant yet is never hit. -/
theorem boundary :
    ctd 0 = 1 ∧ ctd 1 = 15 ∧ ctd 2 = 43 ∧
      (∀ n : Nat, ctd n = 1 ↔ n = 0) ∧
      (∀ n : Nat, ctd n = 15 ↔ n = 1) ∧
      (∀ n : Nat, ctd n <= 15 ∨ 43 <= ctd n) ∧
      (∀ n : Nat, ctd n ≠ 29) ∧
      (∀ n : Nat, ∃ k, ctd n = 14 * k + 1) := by
  refine ⟨ctd_zero, ctd_one, ctd_two,
    fun n => ctd_eq_one_iff,
    fun n => ctd_eq_fifteen_iff,
    ctd_le_fifteen_or_fortythree_le,
    ctd_ne_twentynine,
    ctd_eq_fourteen_mul_add_one⟩

end Theorem89
