/- theorem-133: Nat centered hexatriacontagonal
  boundary.  Centered hexatriacontagonal numbers
  from scratch by their gap recurrence
  `chexa 0 = 1`,
  `chexa (n+1) = chexa n + 36 * (n+1)`
  (1, 37, 109, 217, 361, 541, ...): a centre dot
  ringed by hexatriacontagonal (36-sided) layers,
  each new layer adding a multiple of thirty-six.
  Values checked independently against the closed
  form `1 + 36 * n * (n+1) / 2 = 1 + 18 * n * (n+1)`:
  n=0: 1, n=1: 1+36=37, n=2: 1+108=109,
  n=3: 1+216=217, n=4: 1+360=361, n=5: 1+540=541.
  Absence verified at head cd85f47: code search
  hexatriacontagonal=0 and Theorem133=0, and no
  such file in the fresh clone tree.  Distinct
  from held theorem-130 (25-gonal pyramidal),
  theorem-131 (centred slot) and theorem-132
  (26-gonal pyramidal), and from landed
  theorem-129 (centred 34-gonal): here growth is
  quadratic with constant second difference
  exactly 36, filling the missing thirty-six-sided
  centered case in the alternating series.
  Pinned: every value at least 1 and at least
  `36n+1`, strict steps everywhere, monotonicity,
  exact gap `36 * (n+1)`, gaps strictly increasing
  by exactly 36, every value `= 36k+1` for some k
  (hence never a multiple of 36 and never
  `36k+2`), 1 hit exactly at index 0, 37 hit
  exactly at index 1, the whole band 38..108
  skipped (73 is `36*2+1` yet still never hit),
  not additive, no constant step, unbounded
  values and gaps.
  Boundary: the `36k+1` invariant is necessary but
  not sufficient -- 73 passes it and is still
  skipped because the gap jumps straight from 37
  to 109.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem133

/-- Centered hexatriacontagonal numbers from
    scratch: seed 1, then each layer adds
    thirty-six times the layer index. -/
def chexa : Nat -> Nat
  | 0 => 1
  | n + 1 => chexa n + 36 * (n + 1)

theorem chexa_zero : chexa 0 = 1 := rfl
theorem chexa_one : chexa 1 = 37 := rfl
theorem chexa_two : chexa 2 = 109 := rfl
theorem chexa_three : chexa 3 = 217 := rfl
theorem chexa_four : chexa 4 = 361 := rfl
theorem chexa_five : chexa 5 = 541 := rfl

theorem chexa_succ (n : Nat) :
    chexa (n + 1) = chexa n + 36 * (n + 1) := rfl

/-- Exact gap: each step adds exactly
    `36 * (n+1)`. -/
theorem chexa_gap (n : Nat) :
    chexa (n + 1) - chexa n = 36 * (n + 1) := by
  rw [chexa_succ]; omega

/-- Every step adds at least 36. -/
theorem chexa_add_thirtysix_le_succ (n : Nat) :
    chexa n + 36 <= chexa (n + 1) := by
  rw [chexa_succ]; omega

/-- Every step is strict. -/
theorem chexa_strict_step (n : Nat) :
    chexa n < chexa (n + 1) := by
  have h := chexa_add_thirtysix_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem chexa_mono_step (n : Nat) :
    chexa n <= chexa (n + 1) := by
  have h := chexa_strict_step n; omega

/-- Gaps strictly increase, by exactly 36 each
    layer: constant second difference 36. -/
theorem chexa_gap_succ (n : Nat) :
    chexa (n + 2) - chexa (n + 1) =
      (chexa (n + 1) - chexa n) + 36 := by
  have h1 : chexa (n + 1) =
      chexa n + 36 * (n + 1) := chexa_succ n
  have h2 : chexa (n + 2) =
      chexa (n + 1) + 36 * (n + 2) :=
    chexa_succ (n + 1)
  omega

/-- Linear lower bound: at least `36n+1`, tight
    at the first two indices. -/
theorem thirtysix_mul_add_one_le_chexa (n : Nat) :
    36 * n + 1 <= chexa n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [chexa_succ]
    show 36 * (n + 1) + 1 <= chexa n + 36 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_chexa (n : Nat) :
    1 <= chexa n := by
  have h := thirtysix_mul_add_one_le_chexa n; omega

/-- Monotonicity: later layers never shrink. -/
theorem chexa_mono {m n : Nat} (h : m <= n) :
    chexa m <= chexa n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := chexa_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `36k+1` invariant: every value is
    thirty-six times something plus one. -/
theorem chexa_eq_thirtysix_mul_add_one (n : Nat) :
    ∃ k, chexa n = 36 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [chexa_succ, hk]; omega⟩

/-- No value is a multiple of 36, and none is
    `36k+2`: the invariant excludes both residue
    classes. -/
theorem chexa_not_multiple_or_two (n : Nat) :
    (∀ k, chexa n ≠ 36 * k) ∧
      (∀ k, chexa n ≠ 36 * k + 2) := by
  obtain ⟨k, hk⟩ := chexa_eq_thirtysix_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem chexa_eq_one_iff {n : Nat} :
    chexa n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := thirtysix_mul_add_one_le_chexa n
      omega
  · rintro rfl; rfl

/-- 37 is hit exactly at index 1. -/
theorem chexa_eq_thirtyseven_iff {n : Nat} :
    chexa n = 37 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, chexa_zero] at h; omega
      · omega
    · have hge : chexa 2 <= chexa n :=
        chexa_mono (by omega)
      rw [chexa_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 38..108 is skipped entirely: every
    value is at most 37 or at least 109. -/
theorem chexa_le_thirtyseven_or_hundrednine_le
    (n : Nat) :
    chexa n <= 37 ∨ 109 <= chexa n := by
  by_cases hn : n <= 1
  · left
    have hle : chexa n <= chexa 1 := chexa_mono hn
    rw [chexa_one] at hle
    exact hle
  · right
    have hge : chexa 2 <= chexa n := chexa_mono (by omega)
    rw [chexa_two] at hge
    exact hge

/-- Boundary witness: 73 satisfies the `36k+1`
    invariant (`73 = 36*2+1`) yet is never hit,
    so the invariant is necessary but not
    sufficient. -/
theorem chexa_ne_seventythree (n : Nat) :
    chexa n ≠ 73 := by
  rcases chexa_le_thirtyseven_or_hundrednine_le n with
    h | h <;> omega

/-- Not additive: `chexa 2 ≠ chexa 1 + chexa 1`
    (109 against 74), and no constant step: the
    first two gaps differ. -/
theorem chexa_not_additive_no_constant_step :
    chexa 2 ≠ chexa 1 + chexa 1 ∧
    chexa 1 - chexa 0 ≠ chexa 2 - chexa 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the
    bound. -/
theorem chexa_unbounded (bound : Nat) :
    ∃ n, bound < chexa n := by
  exact ⟨bound, by
    have h := thirtysix_mul_add_one_le_chexa bound
    omega⟩

/-- Unbounded gaps: past any bound some layer
    adds more than that bound. -/
theorem chexa_gap_unbounded (bound : Nat) :
    ∃ n, bound < chexa (n + 1) - chexa n := by
  exact ⟨bound, by rw [chexa_gap]; omega⟩

/-- Boundary: 1 and 37 are hit exactly at indices
    0 and 1, the band 38..108 is skipped, and 73
    passes the `36k+1` invariant yet is never
    hit. -/
theorem boundary :
    chexa 0 = 1 ∧ chexa 1 = 37 ∧ chexa 2 = 109 ∧
      (∀ n : Nat, chexa n = 1 ↔ n = 0) ∧
      (∀ n : Nat, chexa n = 37 ↔ n = 1) ∧
      (∀ n : Nat, chexa n <= 37 ∨ 109 <= chexa n) ∧
      (∀ n : Nat, chexa n ≠ 73) ∧
      (∀ n : Nat, ∃ k, chexa n = 36 * k + 1) := by
  refine ⟨chexa_zero, chexa_one, chexa_two,
    fun n => chexa_eq_one_iff,
    fun n => chexa_eq_thirtyseven_iff,
    chexa_le_thirtyseven_or_hundrednine_le,
    chexa_ne_seventythree,
    chexa_eq_thirtysix_mul_add_one⟩

end Theorem133
