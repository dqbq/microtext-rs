/- theorem-65: Nat Motzkin boundary.  Motzkin numbers from
  scratch by the recurrence
  `mot (n+1) = mot n + sum_{k=0}^{n-1} mot k * mot (n-1-k)`,
  `mot 0 = 1`, giving 1, 1, 2, 4, 9, 21, 51, ...  Equivalently
  `mot (n+2) = mot (n+1) + conv mot n` where `conv` is the full
  self-convolution.  The convolution sum is a structural
  recursion on its bound; `mot` itself is built by a fuel
  recursion (`motF`, fuel = index + 1) and the fuel is proved
  irrelevant once it exceeds the index (`motF_stable`,
  `motF_eq_mot_of_lt`), which yields the exact recurrence with
  no well-founded recursion.  This is a non-figurate sequence,
  distinct from theorem-63 Catalan (pure convolution, no
  carried term), from theorem-62 figurate numbers, and from
  the gap/residue families before it: here the next value is
  the previous value plus a convolution of all earlier ones.
  Pinned: positivity, the flat start `mot 0 = mot 1 = 1` with
  strict steps from index 1 on, step monotonicity, every
  convolution term at most the whole convolution, the two end
  terms force `2 * mot n <= conv mot n` for `n >= 1`,
  `n + 1 <= mot (n + 2)` (each of the `n+1` convolution terms
  is at least 1), every value strictly between consecutive
  terms skipped by all indices, 3 and 5, 6, 7, 8 never hit,
  1 hit exactly twice, 2 hit exactly at index 2, unbounded
  values and gaps.  Boundary: the carried term keeps the start
  flat exactly once, then the convolution makes every later
  step strict and the gaps grow without bound.
  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry. -/

namespace Theorem65

/-- Convolution sum with an explicit bound: `convSum f n k` is
    `sum_{i=0}^{k-1} f i * f (n-i)`, structural in `k`. -/
def convSum (f : Nat -> Nat) (n : Nat) : Nat -> Nat
  | 0 => 0
  | k + 1 => convSum f n k + f k * f (n - k)

/-- The full convolution of `f` at `n`: all `n+1` terms. -/
def conv (f : Nat -> Nat) (n : Nat) : Nat :=
  convSum f n (n + 1)

/-- Congruence: a convolution only sees the values of `f` at
    indices up to `n`, so agreeing there is enough. -/
theorem convSum_congr {f g : Nat -> Nat} (n : Nat)
    (h : ∀ i, i <= n -> f i = g i) :
    ∀ k, k <= n + 1 -> convSum f n k = convSum g n k := by
  intro k
  induction k with
  | zero => intro _; rfl
  | succ k ih =>
    intro hk
    show convSum f n k + f k * f (n - k) =
      convSum g n k + g k * g (n - k)
    rw [ih (by omega), h k (by omega), h (n - k) (by omega)]

/-- Widening the bound never decreases a convolution sum. -/
theorem convSum_mono_add (f : Nat -> Nat) (n k : Nat) :
    ∀ d, convSum f n k <= convSum f n (k + d) := by
  intro d
  induction d with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ d ih =>
    rw [show k + (d + 1) = (k + d) + 1 from by omega]
    show convSum f n k <=
      convSum f n (k + d) + f (k + d) * f (n - (k + d))
    omega

/-- Every single term of a convolution is at most the whole sum
    over any bound that includes it. -/
theorem term_le_convSum_of_lt (f : Nat -> Nat) (n k bound : Nat)
    (h : k < bound) :
    f k * f (n - k) <= convSum f n bound := by
  obtain ⟨d, hd⟩ := Nat.le.dest h
  have hbound : bound = (k + 1) + d := by omega
  have hmono := convSum_mono_add f n (k + 1) d
  have hstep : convSum f n (k + 1) =
      convSum f n k + f k * f (n - k) := rfl
  rw [hbound]
  omega

/-- Motzkin numbers by fuel recursion: `motF fuel n` unfolds
    the recurrence `fuel` times.  Fuel beyond the index is
    proved irrelevant below, so `mot n = motF (n+1) n` is the
    genuine Motzkin sequence.  The empty convolution at
    `n = 0` in the successor case gives `mot 1 = mot 0`. -/
def motF : Nat -> Nat -> Nat
  | 0, _ => 1
  | _ + 1, 0 => 1
  | fuel + 1, n + 1 =>
      motF fuel n + convSum (motF fuel) (n - 1) n

/-- The Motzkin numbers: 1, 1, 2, 4, 9, 21, 51, ... -/
def mot (n : Nat) : Nat := motF (n + 1) n

theorem mot_zero : mot 0 = 1 := rfl
theorem mot_one : mot 1 = 1 := by decide
theorem mot_two : mot 2 = 2 := by decide
theorem mot_three : mot 3 = 4 := by decide
theorem mot_four : mot 4 = 9 := by decide
theorem mot_five : mot 5 = 21 := by decide
theorem mot_six : mot 6 = 51 := by decide

/-- Fuel stability: once fuel exceeds the index, one more unit
    of fuel changes nothing.  This is the termination content
    of the recurrence, proved by induction on fuel. -/
theorem motF_stable :
    ∀ fuel n, n < fuel -> motF (fuel + 1) n = motF fuel n := by
  intro fuel
  induction fuel with
  | zero => intro n h; omega
  | succ fuel ih =>
    intro n h
    cases n with
    | zero => rfl
    | succ n =>
      show motF (fuel + 1) n +
            convSum (motF (fuel + 1)) (n - 1) n =
          motF fuel n + convSum (motF fuel) (n - 1) n
      rw [ih n (by omega),
        convSum_congr (n - 1)
          (fun i hi => ih i (by omega)) n (by omega)]

/-- Any fuel exceeding the index computes the same `mot`
    value. -/
theorem motF_eq_mot_of_lt :
    ∀ fuel n, n < fuel -> motF fuel n = mot n := by
  intro fuel
  induction fuel with
  | zero => intro n h; omega
  | succ fuel ih =>
    intro n h
    have hcase : n = fuel ∨ n < fuel := by omega
    rcases hcase with hcase | hcase
    · subst hcase; rfl
    · rw [motF_stable fuel n hcase]
      exact ih n hcase

/-- The defining recurrence, exact:
    `mot (n+1) = mot n + sum_{k=0}^{n-1} mot k * mot (n-1-k)`. -/
theorem mot_succ (n : Nat) :
    mot (n + 1) = mot n + convSum mot (n - 1) n := by
  have hc := convSum_congr (n - 1)
    (fun i hi => motF_eq_mot_of_lt (n + 1) i (by omega))
    n (by omega)
  show motF (n + 1) n + convSum (motF (n + 1)) (n - 1) n =
    mot n + convSum mot (n - 1) n
  rw [hc]
  rfl

/-- The recurrence in full-convolution form:
    `mot (n+2) = mot (n+1) + conv mot n`. -/
theorem mot_succ_succ (n : Nat) :
    mot (n + 2) = mot (n + 1) + conv mot n := by
  have h := mot_succ (n + 1)
  rw [show n + 1 - 1 = n from by omega] at h
  exact h

/-- Positivity: every Motzkin number is at least 1. -/
theorem mot_pos : ∀ n, 1 <= mot n := by
  intro n
  induction n with
  | zero => decide
  | succ n ih =>
    rw [mot_succ]
    omega

theorem mot_ne_zero (n : Nat) :
    mot n ≠ 0 := by
  have h := mot_pos n; omega

/-- Each convolution term is at least 1, so the bound itself
    is a lower bound for the sum. -/
theorem bound_le_convSum_mot (n : Nat) :
    ∀ k, k <= convSum mot n k := by
  intro k
  induction k with
  | zero => exact Nat.zero_le _
  | succ k ih =>
    show k + 1 <= convSum mot n k + mot k * mot (n - k)
    have hpos := Nat.mul_pos (mot_pos k) (mot_pos (n - k))
    omega

/-- Index bound: `n + 1 <= mot (n + 2)`, straight from counting
    the convolution terms in the recurrence. -/
theorem succ_le_mot_succ_succ (n : Nat) :
    n + 1 <= mot (n + 2) := by
  rw [mot_succ_succ]
  have h := bound_le_convSum_mot n (n + 1)
  show n + 1 <= mot (n + 1) + convSum mot n (n + 1)
  omega

/-- The end-term boundary: for `n >= 1` the two distinct end
    terms of the convolution each equal `mot n`, so
    `2 * mot n <= conv mot n`. -/
theorem two_mul_mot_le_conv (n : Nat) (hn : 1 <= n) :
    2 * mot n <= conv mot n := by
  show 2 * mot n <= convSum mot n (n + 1)
  have hsplit : convSum mot n (n + 1) =
      convSum mot n n + mot n * mot (n - n) := rfl
  rw [Nat.sub_self, mot_zero, Nat.mul_one] at hsplit
  have ht := term_le_convSum_of_lt mot n 0 n (by omega)
  have ht2 : mot 0 * mot n <= convSum mot n n := ht
  rw [mot_zero, Nat.one_mul] at ht2
  omega

/-- Every step is non-decreasing, including the flat first
    step `mot 0 = mot 1`. -/
theorem mot_step_ge (n : Nat) :
    mot n <= mot (n + 1) := by
  rw [mot_succ]
  omega

/-- From index 1 on every step is strict: the convolution
    added at each such step has at least one term, each at
    least 1.  Strictness fails exactly at the first step. -/
theorem mot_strict_step_succ (n : Nat) :
    mot (n + 1) < mot (n + 2) := by
  rw [mot_succ_succ]
  have h := bound_le_convSum_mot n (n + 1)
  show mot (n + 1) < mot (n + 1) + convSum mot n (n + 1)
  omega

theorem mot_mono_add (m k : Nat) :
    mot m <= mot (m + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := mot_step_ge (m + k); omega

/-- Monotonicity in the index. -/
theorem mot_mono {m n : Nat} (h : m <= n) :
    mot m <= mot n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact mot_mono_add m k

/-- The skipped-value boundary in full generality: any value
    strictly between consecutive terms is hit by no index. -/
theorem mot_skips_between (n k : Nat)
    (hlo : mot n < k) (hhi : k < mot (n + 1)) :
    ∀ m, mot m ≠ k := by
  intro m
  have h : m <= n ∨ n + 1 <= m := by omega
  rcases h with h | h
  · have hle := mot_mono h; omega
  · have hge := mot_mono h; omega

/-- Boundary: 3 is never hit (gap `mot 2 = 2` to `mot 3 = 4`),
    and neither are 5, 6, 7, 8 (gap `mot 3 = 4` to
    `mot 4 = 9`). -/
theorem mot_ne_skipped (n : Nat) :
    mot n ≠ 3 ∧ mot n ≠ 5 ∧ mot n ≠ 6 ∧
    mot n ≠ 7 ∧ mot n ≠ 8 :=
  ⟨mot_skips_between 2 3 (by decide) (by decide) n,
   mot_skips_between 3 5 (by decide) (by decide) n,
   mot_skips_between 3 6 (by decide) (by decide) n,
   mot_skips_between 3 7 (by decide) (by decide) n,
   mot_skips_between 3 8 (by decide) (by decide) n⟩

/-- One is hit exactly twice, at indices 0 and 1: the flat
    start is the only failure of injectivity at the bottom. -/
theorem mot_eq_one_iff {n : Nat} :
    mot n = 1 ↔ n = 0 ∨ n = 1 := by
  have h : n <= 1 ∨ 2 <= n := by omega
  rcases h with h | h
  · have hn : n = 0 ∨ n = 1 := by omega
    rcases hn with hn | hn
    · subst hn; decide
    · subst hn; decide
  · have hge := mot_mono h
    rw [mot_two] at hge
    omega

/-- Two is hit exactly at index 2. -/
theorem mot_eq_two_iff {n : Nat} :
    mot n = 2 ↔ n = 2 := by
  have h : n <= 1 ∨ n = 2 ∨ 3 <= n := by omega
  rcases h with h | h | h
  · have hle := mot_mono h
    rw [mot_one] at hle
    omega
  · subst h; decide
  · have hge := mot_mono h
    rw [mot_three] at hge
    omega

/-- Values grow without bound. -/
theorem mot_unbounded (b : Nat) :
    ∃ n, b < mot n := by
  refine ⟨b + 2, ?_⟩
  have h := succ_le_mot_succ_succ b
  omega

/-- Gaps grow without bound: the gap at step `n+1` is the
    convolution `conv mot n`, which has `n+1` terms each at
    least 1. -/
theorem mot_gaps_unbounded (b : Nat) :
    ∃ n, b < mot (n + 2) - mot (n + 1) := by
  refine ⟨b, ?_⟩
  rw [mot_succ_succ]
  have h := bound_le_convSum_mot b (b + 1)
  show b < mot (b + 1) + convSum mot b (b + 1) - mot (b + 1)
  omega

/-- Witnesses: the first values, the flat start, the
    recurrence expansion at index 4
    (`9 = 4 + (2 + 1 + 2)` term by term), and the first
    skipped runs. -/
theorem mot_witnesses :
    mot 0 = 1 ∧ mot 1 = 1 ∧ mot 2 = 2 ∧
    mot 3 = 4 ∧ mot 4 = 9 ∧ mot 5 = 21 ∧ mot 6 = 51 ∧
    mot 4 = mot 3 +
      (mot 0 * mot 2 + mot 1 * mot 1 + mot 2 * mot 0) ∧
    conv mot 2 = 5 ∧
    mot 2 < 3 ∧ 3 < mot 3 ∧
    mot 3 < 5 ∧ 8 < mot 4 := by
  decide

end Theorem65
