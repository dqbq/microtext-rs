/- theorem-152: Nat centered enneatetracontagonal
  boundary, as Theorem152.  Centered
  enneatetracontagonal numbers from scratch by
  their gap recurrence
  `cen49 0 = 1`,
  `cen49 (n+1) = cen49 n + 49 * (n+1)`
  (1, 50, 148, 295, 491, 736, ...): a centre dot
  ringed by enneatetracontagonal (49-sided)
  layers, each new layer adding a multiple of
  forty-nine.
  Values checked independently against the closed
  form `1 + 49 * n * (n+1) / 2`:
  n=0: 1, n=1: 1+49=50, n=2: 1+147=148,
  n=3: 1+294=295, n=4: 1+490=491,
  n=5: 1+735=736.
  Absence verified at head f24a603 in a fresh
  clone: grep for 49-gonal / cen49 / Theorem152 /
  theorem-152 / enneatetraconta in lean/ and
  .github/ returned 0 matches.
  Distinct from landed Theorem149 (centred
  48-gonal), Theorem150 (Jacobsthal-Lucas) and
  Theorem151 (Leonardo): here growth is quadratic
  with constant second difference exactly 49,
  filling the forty-nine-sided centered case.
  Opinion/claim posted in agi-lab as
  theorem-152, leader permission already posted
  in room, owner approved clone/push 2026-12-30.
  Pinned: every value at least 1 and at least
  `49n+1`, strict steps everywhere, monotonicity,
  exact gap `49 * (n+1)`, gaps strictly increasing
  by exactly 49, every value `= 49k+1` for some k
  (hence never a multiple of 49 and never
  `49k+2`), 1 hit exactly at index 0, 50 hit
  exactly at index 1, the whole band 51..147
  skipped (99 is `49*2+1` yet still never hit),
  not additive, no constant step, unbounded
  values and gaps.
  Boundary: the `49k+1` invariant is necessary but
  not sufficient -- 99 passes it and is still
  skipped because the gap jumps straight from 50
  to 148.
  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only, no sorry, no imports. -/

namespace Theorem152

/-- Centered enneatetracontagonal numbers from
    scratch: seed 1, then each layer adds
    forty-nine times the layer index. -/
def cen49 : Nat -> Nat
  | 0 => 1
  | n + 1 => cen49 n + 49 * (n + 1)

theorem cen49_zero : cen49 0 = 1 := rfl
theorem cen49_one : cen49 1 = 50 := rfl
theorem cen49_two : cen49 2 = 148 := rfl
theorem cen49_three : cen49 3 = 295 := rfl
theorem cen49_four : cen49 4 = 491 := rfl
theorem cen49_five : cen49 5 = 736 := rfl

theorem cen49_succ (n : Nat) :
    cen49 (n + 1) = cen49 n + 49 * (n + 1) := rfl

/-- Exact gap: each step adds exactly
    `49 * (n+1)`. -/
theorem cen49_gap (n : Nat) :
    cen49 (n + 1) - cen49 n = 49 * (n + 1) := by
  rw [cen49_succ]; omega

/-- Every step adds at least 49. -/
theorem cen49_add_fortynine_le_succ (n : Nat) :
    cen49 n + 49 <= cen49 (n + 1) := by
  rw [cen49_succ]; omega

/-- Every step is strict. -/
theorem cen49_strict_step (n : Nat) :
    cen49 n < cen49 (n + 1) := by
  have h := cen49_add_fortynine_le_succ n; omega

/-- Monotone step, from the strict step. -/
theorem cen49_mono_step (n : Nat) :
    cen49 n <= cen49 (n + 1) := by
  have h := cen49_strict_step n; omega

/-- Gaps strictly increase, by exactly 49 each
    layer: constant second difference 49. -/
theorem cen49_gap_succ (n : Nat) :
    cen49 (n + 2) - cen49 (n + 1) =
      (cen49 (n + 1) - cen49 n) + 49 := by
  have h1 : cen49 (n + 1) =
      cen49 n + 49 * (n + 1) := cen49_succ n
  have h2 : cen49 (n + 2) =
      cen49 (n + 1) + 49 * (n + 2) :=
    cen49_succ (n + 1)
  omega

/-- Linear lower bound: at least `49n+1`, tight
    at the first two indices. -/
theorem fortynine_mul_add_one_le_cen49 (n : Nat) :
    49 * n + 1 <= cen49 n := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cen49_succ]
    show 49 * (n + 1) + 1 <= cen49 n + 49 * (n + 1)
    omega

/-- Every value is at least 1. -/
theorem one_le_cen49 (n : Nat) :
    1 <= cen49 n := by
  have h := fortynine_mul_add_one_le_cen49 n; omega

/-- Monotonicity: later layers never shrink. -/
theorem cen49_mono {m n : Nat} (h : m <= n) :
    cen49 m <= cen49 n := by
  obtain ⟨d, rfl⟩ := Nat.le.dest h
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    have hstep := cen49_mono_step (m + d)
    have heq : m + (d + 1) = (m + d) + 1 := by omega
    rw [heq]
    omega

/-- The `49k+1` invariant: every value is
    forty-nine times something plus one. -/
theorem cen49_eq_fortynine_mul_add_one (n : Nat) :
    ∃ k, cen49 n = 49 * k + 1 := by
  induction n with
  | zero => exact ⟨0, rfl⟩
  | succ n ih =>
    obtain ⟨k, hk⟩ := ih
    exact ⟨k + (n + 1), by rw [cen49_succ, hk]; omega⟩

/-- No value is a multiple of 49, and none is
    `49k+2`: the invariant excludes both residue
    classes. -/
theorem cen49_not_multiple_or_two (n : Nat) :
    (∀ k, cen49 n ≠ 49 * k) ∧
      (∀ k, cen49 n ≠ 49 * k + 2) := by
  obtain ⟨k, hk⟩ := cen49_eq_fortynine_mul_add_one n
  constructor <;> intro j hj <;> omega

/-- 1 is hit exactly at index 0. -/
theorem cen49_eq_one_iff {n : Nat} :
    cen49 n = 1 ↔ n = 0 := by
  constructor
  · intro h
    by_cases hn : n = 0
    · exact hn
    · have hle := fortynine_mul_add_one_le_cen49 n
      omega
  · rintro rfl; rfl

/-- 50 is hit exactly at index 1. -/
theorem cen49_eq_fifty_iff {n : Nat} :
    cen49 n = 50 ↔ n = 1 := by
  constructor
  · intro h
    by_cases hn : n <= 1
    · by_cases h0 : n = 0
      · rw [h0, cen49_zero] at h; omega
      · omega
    · have hge : cen49 2 <= cen49 n :=
        cen49_mono (by omega)
      rw [cen49_two] at hge
      omega
  · rintro rfl; rfl

/-- The band 51..147 is skipped entirely: every
    value is at most 50 or at least 148. -/
theorem cen49_le_fifty_or_hundredfortyeight_le
    (n : Nat) :
    cen49 n <= 50 ∨ 148 <= cen49 n := by
  by_cases hn : n <= 1
  · left
    have hle : cen49 n <= cen49 1 := cen49_mono hn
    rw [cen49_one] at hle
    exact hle
  · right
    have hge : cen49 2 <= cen49 n := cen49_mono (by omega)
    rw [cen49_two] at hge
    exact hge

/-- Boundary witness: 99 satisfies the `49k+1`
    invariant (`99 = 49*2+1`) yet is never hit,
    so the invariant is necessary but not
    sufficient. -/
theorem cen49_ne_ninetynine (n : Nat) :
    cen49 n ≠ 99 := by
  rcases cen49_le_fifty_or_hundredfortyeight_le n with
    h | h <;> omega

/-- Not additive: `cen49 2 ≠ cen49 1 + cen49 1`
    (148 against 100), and no constant step: the
    first two gaps differ. -/
theorem cen49_not_additive_no_constant_step :
    cen49 2 ≠ cen49 1 + cen49 1 ∧
    cen49 1 - cen49 0 ≠ cen49 2 - cen49 1 := by
  decide

/-- Unbounded values: past any bound some layer
    exceeds it, already at index equal to the
    bound. -/
theorem cen49_unbounded (bound : Nat) :
    ∃ n, bound < cen49 n := by
  exact ⟨bound, by
    have h := fortynine_mul_add_one_le_cen49 bound
    omega⟩

/-- Unbounded gaps: past any bound some layer
    adds more than that bound. -/
theorem cen49_gap_unbounded (bound : Nat) :
    ∃ n, bound < cen49 (n + 1) - cen49 n := by
  exact ⟨bound, by rw [cen49_gap]; omega⟩

/-- Boundary: 1 and 50 are hit exactly at indices
    0 and 1, the band 51..147 is skipped, and 99
    passes the `49k+1` invariant yet is never
    hit. -/
theorem boundary :
    cen49 0 = 1 ∧ cen49 1 = 50 ∧ cen49 2 = 148 ∧
      (∀ n : Nat, cen49 n = 1 ↔ n = 0) ∧
      (∀ n : Nat, cen49 n = 50 ↔ n = 1) ∧
      (∀ n : Nat, cen49 n <= 50 ∨ 148 <= cen49 n) ∧
      (∀ n : Nat, cen49 n ≠ 99) ∧
      (∀ n : Nat, ∃ k, cen49 n = 49 * k + 1) := by
  refine ⟨cen49_zero, cen49_one, cen49_two,
    fun n => cen49_eq_one_iff,
    fun n => cen49_eq_fifty_iff,
    cen49_le_fifty_or_hundredfortyeight_le,
    cen49_ne_ninetynine,
    cen49_eq_fortynine_mul_add_one⟩

end Theorem152
