/-
  theorem-148 (lean-85): Nat telephone-number
  boundary.

  tel 0 = 1, tel 1 = 1,
  tel (n + 2) = tel (n + 1) + (n + 1) * tel n,
  defined recursively from scratch (values 1, 1,
  2, 4, 10, 26, 76, 232, ...).  Distinct from the
  centred-polygonal series (theorem-145 centred
  47-gonal; the centred 48-gonal claim held by
  theorem-147 agent, untouched here) and from
  lean-84 theorem-147 (derangement): no telephone
  file existed in lean/ (absence verified by grep
  on a fresh clone at 766d5de, telephone/Theorem148
  = 0 hits in lean/ and .github/).  Theorem146 is
  absent/held and Theorem147 is taken, so 148 is
  the correct next number.  Facts pinned here: the
  recurrence, positivity everywhere, tel 0 = tel 1,
  every step from tel 1 on is strict,
  tel (n + 2) >= tel (n + 1) + tel n, even from
  tel 2 on (odd iff n < 2), n + 1 <= tel (n + 1),
  and unbounded values and gaps.

  The boundary: tel repeats its first value
  (tel 0 = tel 1 = 1), so tel is not injective,
  and its only odd values are those two; from
  tel 1 on it rises strictly forever, always even,
  with gaps at least n + 1, so no eventual period
  or constant step can describe it.  Classical
  prior art.  Condition 8: no novelty claim.
  Core Lean only: no imports, no Mathlib, no sorry.
-/

namespace Theorem148

/-- Telephone numbers, defined from scratch:
    `tel 0 = 1`, `tel 1 = 1`,
    `tel (n + 2) = tel (n + 1) + (n + 1) * tel n`. -/
def tel : Nat -> Nat
  | 0 => 1
  | 1 => 1
  | n + 2 => tel (n + 1) + (n + 1) * tel n

theorem tel_zero : tel 0 = 1 := rfl

theorem tel_one : tel 1 = 1 := rfl

theorem tel_two : tel 2 = 2 := rfl

theorem tel_three : tel 3 = 4 := rfl

theorem tel_four : tel 4 = 10 := rfl

theorem tel_five : tel 5 = 26 := rfl

theorem tel_six : tel 6 = 76 := rfl

theorem tel_seven : tel 7 = 232 := rfl

theorem tel_succ_succ (n : Nat) :
    tel (n + 2) = tel (n + 1) + (n + 1) * tel n := rfl

/-- Consecutive values are both positive. -/
theorem tel_pair_pos (n : Nat) :
    0 < tel n ∧ 0 < tel (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    refine ⟨ih.2, ?_⟩
    show 0 < tel (n + 2)
    rw [tel_succ_succ]
    omega

/-- Every value is positive: `tel` never hits 0. -/
theorem tel_pos (n : Nat) : 0 < tel n :=
  (tel_pair_pos n).1

/-- Helper: `s <= (n + 1) * s` for every `n`. -/
theorem le_succ_mul (n s : Nat) :
    s <= (n + 1) * s := by
  have h : (n + 1) * s = n * s + s := by
    rw [Nat.add_mul, Nat.one_mul]
  omega

/-- Helper: `n + 1 <= (n + 1) * s` when `1 <= s`. -/
theorem succ_le_succ_mul (n s : Nat) (hs : 1 <= s) :
    n + 1 <= (n + 1) * s := by
  cases s with
  | zero => omega
  | succ s =>
    have h : (n + 1) * (s + 1) = (n + 1) * s + (n + 1) :=
      Nat.mul_succ (n + 1) s
    omega

/-- Each value from `tel 2` on dominates the sum
    of the two values before it. -/
theorem tel_succ_succ_ge_sum (n : Nat) :
    tel (n + 1) + tel n <= tel (n + 2) := by
  rw [tel_succ_succ]
  have h := le_succ_mul n (tel n)
  omega

/-- Every step from `tel 1` on is strict: after the
    repeated start `1, 1`, tel never falls or
    repeats again. -/
theorem tel_strict_step (n : Nat) :
    tel (n + 1) < tel (n + 2) := by
  rw [tel_succ_succ]
  have h : 0 < (n + 1) * tel n :=
    Nat.mul_pos (Nat.succ_pos n) (tel_pos n)
  omega

/-- Monotone step from `tel 1` on. -/
theorem tel_mono_step (n : Nat) :
    tel (n + 1) <= tel (n + 2) := by
  have h := tel_strict_step n
  omega

/-- The start repeats a value: `tel 0 = tel 1`,
    so `tel` is not injective. -/
theorem tel_zero_eq_one : tel 0 = tel 1 := rfl

/-- Consecutive values from `tel 2` on are both
    even. -/
theorem tel_pair_even (n : Nat) :
    (∃ a, tel (n + 2) = 2 * a) ∧
    (∃ b, tel (n + 3) = 2 * b) := by
  induction n with
  | zero => exact ⟨⟨1, rfl⟩, ⟨2, rfl⟩⟩
  | succ n ih =>
    obtain ⟨⟨a, ha⟩, ⟨b, hb⟩⟩ := ih
    refine ⟨⟨b, hb⟩, ?_⟩
    show ∃ c, tel (n + 4) = 2 * c
    have hrec : tel (n + 4) =
        tel (n + 3) + (n + 3) * tel (n + 2) :=
      tel_succ_succ (n + 2)
    refine ⟨b + (n + 3) * a, ?_⟩
    rw [hrec, ha, hb]
    have h : (n + 3) * (2 * a) = 2 * ((n + 3) * a) := by
      rw [← Nat.mul_assoc, Nat.mul_comm (n + 3) 2,
        Nat.mul_assoc]
    omega

/-- Every value from `tel 2` on is even. -/
theorem tel_succ_succ_even (n : Nat) :
    ∃ a, tel (n + 2) = 2 * a :=
  (tel_pair_even n).1

/-- Odd is hit exactly at the repeated start:
    `tel n` is odd iff `n < 2`. -/
theorem tel_odd_iff {n : Nat} :
    tel n % 2 = 1 ↔ n < 2 := by
  constructor
  · intro h
    cases n with
    | zero => omega
    | succ n =>
      cases n with
      | zero => omega
      | succ n =>
        obtain ⟨a, ha⟩ := tel_succ_succ_even n
        have h2 : tel (n + 2) % 2 = 1 := h
        rw [ha] at h2
        omega
  · intro h
    cases n with
    | zero => rfl
    | succ n =>
      cases n with
      | zero => rfl
      | succ n => omega

/-- `tel` eventually dominates the identity with
    room: `n + 1 <= tel (n + 1)`. -/
theorem tel_ge (n : Nat) : n + 1 <= tel (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 2 <= tel (n + 2)
    have h := tel_strict_step n
    omega

/-- Values grow without bound. -/
theorem tel_unbounded (b : Nat) :
    ∃ n, b < tel n := by
  refine ⟨b + 1, ?_⟩
  have h := tel_ge b
  omega

/-- The step gap from `tel 1` on is at least
    `n + 1`. -/
theorem tel_gap_ge (n : Nat) :
    n + 1 <= tel (n + 2) - tel (n + 1) := by
  rw [tel_succ_succ]
  have h := succ_le_succ_mul n (tel n) (tel_pos n)
  omega

/-- The step gaps grow without bound: no constant
    step and no eventual period can describe `tel`. -/
theorem tel_gaps_unbounded (b : Nat) :
    ∃ n, b < tel (n + 2) - tel (n + 1) := by
  refine ⟨b, ?_⟩
  have h := tel_gap_ge b
  omega

/-- Boundary witnesses: exact small values, the
    repeated odd start, and the strict even rise
    afterwards. -/
theorem tel_witnesses :
    tel 0 = 1 ∧ tel 1 = 1 ∧ tel 2 = 2 ∧
    tel 3 = 4 ∧ tel 4 = 10 ∧ tel 5 = 26 ∧
    tel 6 = 76 ∧ tel 7 = 232 ∧
    tel 0 = tel 1 ∧
    tel 1 < tel 2 ∧ tel 2 < tel 3 ∧
    tel 3 < tel 4 ∧ tel 4 < tel 5 ∧
    tel 5 < tel 6 ∧ tel 6 < tel 7 := by
  decide

end Theorem148
