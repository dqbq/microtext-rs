/- theorem-66: Nat Bell boundary.  Bell numbers from scratch
  by the binomial recurrence
  `bell (n+1) = sum_{k=0}^{n} C(n,k) * bell k`, `bell 0 = 1`,
  giving 1, 1, 2, 5, 15, 52, 203, ...  The binomial
  coefficient is Pascal's rule from scratch, the weighted sum
  is a structural recursion on its bound, and `bell` itself is
  built by a fuel recursion (`bellF`, fuel = index + 1) with
  the fuel proved irrelevant once it exceeds the index
  (`bellF_stable`, `bellF_eq_bell_of_lt`), which yields the
  exact recurrence with no well-founded recursion.  This is a
  non-figurate sequence, distinct from theorem-65 Motzkin
  (carried term plus self-convolution), theorem-63 Catalan
  (pure convolution) and the figurate/gap families before it:
  here the next value is a binomial-weighted sum of all
  earlier ones, the weights themselves being defined and
  bounded in-file.  Pinned: `C(n,0) = C(n,n) = 1`,
  `C(n,k) = 0` for `k > n`, `C(n,k) >= 1` for `k <= n`,
  positivity, the flat start `bell 0 = bell 1 = 1` with strict
  steps from index 1 on, step monotonicity, the gap bound
  `bell n + n <= bell (n+1)` (the last term of the sum is
  `bell n` itself and the `n` earlier terms are each at
  least 1), `n + 1 <= bell (n + 1)`, every value strictly
  between consecutive terms skipped by all indices, 3 and 4
  and 6, 7, 14 never hit, 1 hit exactly twice, 2 hit exactly
  at index 2, unbounded values and gaps.  Boundary: the
  binomial weights keep the start flat exactly once, then
  every later step is strict and the gaps grow without bound.
  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry. -/

namespace Theorem66

/-- Binomial coefficient by Pascal's rule, from scratch:
    `choose (n+1) (k+1) = choose n k + choose n (k+1)`. -/
def choose : Nat -> Nat -> Nat
  | 0, 0 => 1
  | 0, _ + 1 => 0
  | _ + 1, 0 => 1
  | n + 1, k + 1 => choose n k + choose n (k + 1)

theorem choose_zero_zero : choose 0 0 = 1 := rfl

/-- The left edge of Pascal's triangle is all ones. -/
theorem choose_zero_right (n : Nat) : choose n 0 = 1 := by
  cases n with
  | zero => rfl
  | succ n => rfl

/-- Above the diagonal every binomial coefficient is zero. -/
theorem choose_eq_zero_of_lt :
    ∀ n k, n < k -> choose n k = 0 := by
  intro n
  induction n with
  | zero =>
    intro k hk
    cases k with
    | zero => omega
    | succ k => rfl
  | succ n ih =>
    intro k hk
    cases k with
    | zero => omega
    | succ k =>
      simp only [choose]
      rw [ih k (by omega), ih (k + 1) (by omega)]

/-- The diagonal of Pascal's triangle is all ones:
    `C(n,n) = 1`. -/
theorem choose_self : ∀ n, choose n n = 1 := by
  intro n
  induction n with
  | zero => rfl
  | succ n ih =>
    simp only [choose]
    rw [ih, choose_eq_zero_of_lt n (n + 1) (by omega)]

/-- On and below the diagonal every binomial coefficient is
    at least 1. -/
theorem choose_pos_of_le :
    ∀ n k, k <= n -> 1 <= choose n k := by
  intro n
  induction n with
  | zero =>
    intro k hk
    have : k = 0 := by omega
    subst this
    exact Nat.le_refl 1
  | succ n ih =>
    intro k hk
    cases k with
    | zero => exact Nat.le_refl 1
    | succ k =>
      simp only [choose]
      have h := ih k (by omega)
      omega

/-- Binomial-weighted sum with an explicit bound:
    `bellSum f n k` is `sum_{i=0}^{k-1} C(n,i) * f i`,
    structural in `k`. -/
def bellSum (f : Nat -> Nat) (n : Nat) : Nat -> Nat
  | 0 => 0
  | k + 1 => bellSum f n k + choose n k * f k

/-- Congruence: a weighted sum only sees the values of `f`
    at indices up to `n`, so agreeing there is enough. -/
theorem bellSum_congr {f g : Nat -> Nat} (n : Nat)
    (h : ∀ i, i <= n -> f i = g i) :
    ∀ k, k <= n + 1 -> bellSum f n k = bellSum g n k := by
  intro k
  induction k with
  | zero => intro _; rfl
  | succ k ih =>
    intro hk
    show bellSum f n k + choose n k * f k =
      bellSum g n k + choose n k * g k
    rw [ih (by omega), h k (by omega)]

/-- Bell numbers by fuel recursion: `bellF fuel n` unfolds
    the recurrence `fuel` times.  Fuel beyond the index is
    proved irrelevant below, so `bell n = bellF (n+1) n` is
    the genuine Bell sequence. -/
def bellF : Nat -> Nat -> Nat
  | 0, _ => 1
  | _ + 1, 0 => 1
  | fuel + 1, n + 1 => bellSum (bellF fuel) n (n + 1)

/-- The Bell numbers: 1, 1, 2, 5, 15, 52, 203, ... -/
def bell (n : Nat) : Nat := bellF (n + 1) n

theorem bell_zero : bell 0 = 1 := rfl
theorem bell_one : bell 1 = 1 := by decide
theorem bell_two : bell 2 = 2 := by decide
theorem bell_three : bell 3 = 5 := by decide
theorem bell_four : bell 4 = 15 := by decide
theorem bell_five : bell 5 = 52 := by decide
theorem bell_six : bell 6 = 203 := by decide

/-- Fuel stability: once fuel exceeds the index, one more
    unit of fuel changes nothing.  This is the termination
    content of the recurrence, proved by induction on
    fuel. -/
theorem bellF_stable :
    ∀ fuel n, n < fuel -> bellF (fuel + 1) n = bellF fuel n := by
  intro fuel
  induction fuel with
  | zero => intro n h; omega
  | succ fuel ih =>
    intro n h
    cases n with
    | zero => rfl
    | succ n =>
      show bellSum (bellF (fuel + 1)) n (n + 1) =
        bellSum (bellF fuel) n (n + 1)
      exact bellSum_congr n
        (fun i hi => ih i (by omega)) (n + 1) (by omega)

/-- Any fuel exceeding the index computes the same `bell`
    value. -/
theorem bellF_eq_bell_of_lt :
    ∀ fuel n, n < fuel -> bellF fuel n = bell n := by
  intro fuel
  induction fuel with
  | zero => intro n h; omega
  | succ fuel ih =>
    intro n h
    have hcase : n = fuel ∨ n < fuel := by omega
    rcases hcase with hcase | hcase
    · subst hcase; rfl
    · rw [bellF_stable fuel n hcase]
      exact ih n hcase

/-- The defining recurrence, exact:
    `bell (n+1) = sum_{k=0}^{n} C(n,k) * bell k`. -/
theorem bell_succ (n : Nat) :
    bell (n + 1) = bellSum bell n (n + 1) := by
  show bellSum (bellF (n + 1)) n (n + 1) =
    bellSum bell n (n + 1)
  exact bellSum_congr n
    (fun i hi => bellF_eq_bell_of_lt (n + 1) i (by omega))
    (n + 1) (by omega)

/-- The last term of the recurrence sum is `bell n` itself,
    since `C(n,n) = 1`: peeling it off leaves the sum over
    the `n` earlier indices. -/
theorem bell_succ_split (n : Nat) :
    bell (n + 1) = bellSum bell n n + bell n := by
  rw [bell_succ]
  show bellSum bell n n + choose n n * bell n =
    bellSum bell n n + bell n
  rw [choose_self, Nat.one_mul]

/-- Positivity: every Bell number is at least 1. -/
theorem bell_pos : ∀ n, 1 <= bell n := by
  intro n
  induction n with
  | zero => decide
  | succ n ih =>
    rw [bell_succ_split]
    omega

theorem bell_ne_zero (n : Nat) :
    bell n ≠ 0 := by
  have h := bell_pos n; omega

/-- Each term of the recurrence sum up to the diagonal is
    at least 1, so the bound itself is a lower bound for
    the sum. -/
theorem bound_le_bellSum (n : Nat) :
    ∀ k, k <= n + 1 -> k <= bellSum bell n k := by
  intro k
  induction k with
  | zero => intro _; exact Nat.zero_le _
  | succ k ih =>
    intro hk
    show k + 1 <= bellSum bell n k + choose n k * bell k
    have hprev := ih (by omega)
    have hterm : 1 <= choose n k * bell k :=
      Nat.mul_pos (choose_pos_of_le n k (by omega))
        (bell_pos k)
    omega

/-- Index bound: `n + 1 <= bell (n + 1)`, straight from
    counting the terms of the recurrence sum. -/
theorem succ_le_bell_succ (n : Nat) :
    n + 1 <= bell (n + 1) := by
  rw [bell_succ]
  exact bound_le_bellSum n (n + 1) (by omega)

/-- The gap boundary: `bell n + n <= bell (n + 1)`.  The
    last term of the sum is `bell n` and each of the `n`
    earlier terms is at least 1, so the gap at step `n`
    is at least `n` -- in particular the first step is flat
    and every later step is strict. -/
theorem bell_add_le_bell_succ (n : Nat) :
    bell n + n <= bell (n + 1) := by
  rw [bell_succ_split]
  have h := bound_le_bellSum n n (by omega)
  omega

/-- Every step is non-decreasing, including the flat first
    step `bell 0 = bell 1`. -/
theorem bell_step_ge (n : Nat) :
    bell n <= bell (n + 1) := by
  have h := bell_add_le_bell_succ n
  omega

/-- From index 1 on every step is strict: the gap bound
    there is at least 1.  Strictness fails exactly at the
    first step. -/
theorem bell_strict_step_succ (n : Nat) :
    bell (n + 1) < bell (n + 2) := by
  have h : bell (n + 1) + (n + 1) <= bell (n + 2) :=
    bell_add_le_bell_succ (n + 1)
  omega

theorem bell_mono_add (m k : Nat) :
    bell m <= bell (m + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := bell_step_ge (m + k); omega

/-- Monotonicity in the index. -/
theorem bell_mono {m n : Nat} (h : m <= n) :
    bell m <= bell n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact bell_mono_add m k

/-- The skipped-value boundary in full generality: any
    value strictly between consecutive terms is hit by no
    index. -/
theorem bell_skips_between (n k : Nat)
    (hlo : bell n < k) (hhi : k < bell (n + 1)) :
    ∀ m, bell m ≠ k := by
  intro m
  have h : m <= n ∨ n + 1 <= m := by omega
  rcases h with h | h
  · have hle := bell_mono h; omega
  · have hge := bell_mono h; omega

/-- Boundary: 3 and 4 are never hit (gap `bell 2 = 2` to
    `bell 3 = 5`), and neither are 6, 7, 14 (gap
    `bell 3 = 5` to `bell 4 = 15`). -/
theorem bell_ne_skipped (n : Nat) :
    bell n ≠ 3 ∧ bell n ≠ 4 ∧ bell n ≠ 6 ∧
    bell n ≠ 7 ∧ bell n ≠ 14 :=
  ⟨bell_skips_between 2 3 (by decide) (by decide) n,
   bell_skips_between 2 4 (by decide) (by decide) n,
   bell_skips_between 3 6 (by decide) (by decide) n,
   bell_skips_between 3 7 (by decide) (by decide) n,
   bell_skips_between 3 14 (by decide) (by decide) n⟩

/-- One is hit exactly twice, at indices 0 and 1: the flat
    start is the only failure of injectivity at the
    bottom. -/
theorem bell_eq_one_iff {n : Nat} :
    bell n = 1 ↔ n = 0 ∨ n = 1 := by
  have h : n <= 1 ∨ 2 <= n := by omega
  rcases h with h | h
  · have hn : n = 0 ∨ n = 1 := by omega
    rcases hn with hn | hn
    · subst hn; decide
    · subst hn; decide
  · have hge := bell_mono h
    rw [bell_two] at hge
    omega

/-- Two is hit exactly at index 2. -/
theorem bell_eq_two_iff {n : Nat} :
    bell n = 2 ↔ n = 2 := by
  have h : n <= 1 ∨ n = 2 ∨ 3 <= n := by omega
  rcases h with h | h | h
  · have hle := bell_mono h
    rw [bell_one] at hle
    omega
  · subst h; decide
  · have hge := bell_mono h
    rw [bell_three] at hge
    omega

/-- Values grow without bound. -/
theorem bell_unbounded (b : Nat) :
    ∃ n, b < bell n := by
  refine ⟨b + 1, ?_⟩
  have h := succ_le_bell_succ b
  omega

/-- Gaps grow without bound: the gap at step `n` is at
    least `n`, by the gap boundary. -/
theorem bell_gaps_unbounded (b : Nat) :
    ∃ n, b < bell (n + 1) - bell n := by
  refine ⟨b + 1, ?_⟩
  have h := bell_add_le_bell_succ (b + 1)
  omega

/-- Witnesses: the first values, the flat start, Pascal
    entries `C(4,2) = 6` and `C(5,2) = 10`, the recurrence
    expansion at index 4
    (`15 = 1*1 + 3*1 + 3*2 + 1*5` term by term), and the
    first skipped runs. -/
theorem bell_witnesses :
    bell 0 = 1 ∧ bell 1 = 1 ∧ bell 2 = 2 ∧
    bell 3 = 5 ∧ bell 4 = 15 ∧ bell 5 = 52 ∧
    bell 6 = 203 ∧
    choose 4 2 = 6 ∧ choose 5 2 = 10 ∧
    choose 3 5 = 0 ∧
    bell 4 = choose 3 0 * bell 0 + choose 3 1 * bell 1 +
      choose 3 2 * bell 2 + choose 3 3 * bell 3 ∧
    bell 2 < 3 ∧ 4 < bell 3 ∧
    bell 3 < 6 ∧ 14 < bell 4 := by
  decide

end Theorem66
