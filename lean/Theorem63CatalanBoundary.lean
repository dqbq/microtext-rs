/- theorem-63: Nat Catalan convolution boundary.  Catalan numbers
  from scratch by the convolution recurrence
  `cat (n+1) = sum_{i=0}^{n} cat i * cat (n-i)`, `cat 0 = 1`,
  giving 1, 1, 2, 5, 14, 42, ...  The convolution sum is a
  structural recursion on its bound; `cat` itself is built by a
  fuel recursion (`catF`, fuel = index + 1) and the fuel is proved
  irrelevant once it exceeds the index (`catF_stable`,
  `catF_eq_cat_of_lt`), which yields the exact convolution
  recurrence `cat_succ_conv` with no well-founded recursion.
  Distinct from theorem-43 Fibonacci (already pinned), from
  theorem-62 figurate numbers, and from every gap/residue family
  before it: here the next value is a sum of products of all
  previous values.  Pinned: every convolution term is at most the
  whole convolution, the two end terms force
  `2 * cat n <= cat (n+1)` for `n >= 1` (doubling boundary),
  positivity, `n + 1 <= cat (n + 1)` (each of the `n+1` terms is
  at least 1), step monotonicity everywhere but strictness only
  from index 1 on (`cat 0 = cat 1 = 1`, so not injective and 1 is
  hit exactly twice), every value strictly between consecutive
  terms skipped by all indices, 3 and 4 never hit, unbounded
  values and gaps.  Boundary: self-convolution reinforces -- from
  index 1 the sequence at least doubles each step, yet it starts
  flat, so injectivity fails exactly at the first step.
  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry. -/

namespace Theorem63

/-- Convolution sum with an explicit bound: `convSum f n k` is
    `sum_{i=0}^{k-1} f i * f (n-i)`, structural in `k`. -/
def convSum (f : Nat -> Nat) (n : Nat) : Nat -> Nat
  | 0 => 0
  | k + 1 => convSum f n k + f k * f (n - k)

/-- The full convolution of `f` at `n`: all `n+1` terms. -/
def conv (f : Nat -> Nat) (n : Nat) : Nat :=
  convSum f n (n + 1)

theorem convSum_succ (f : Nat -> Nat) (n k : Nat) :
    convSum f n (k + 1) = convSum f n k + f k * f (n - k) := rfl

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

/-- Convolution at 0 is the single square term. -/
theorem conv_zero (f : Nat -> Nat) :
    conv f 0 = f 0 * f 0 := by
  show 0 + f 0 * f 0 = f 0 * f 0
  exact Nat.zero_add _

/-- Convolution at 1 is twice the end product: the two terms
    are mirror images. -/
theorem conv_one (f : Nat -> Nat) :
    conv f 1 = 2 * (f 0 * f 1) := by
  show (0 + f 0 * f 1) + f 1 * f 0 = 2 * (f 0 * f 1)
  rw [Nat.mul_comm (f 1) (f 0)]
  omega

/-- Catalan numbers by fuel recursion: `catF fuel n` unfolds the
    convolution recurrence `fuel` times.  Fuel beyond the index
    is proved irrelevant below, so `cat n = catF (n+1) n` is the
    genuine convolution sequence. -/
def catF : Nat -> Nat -> Nat
  | 0, _ => 1
  | _ + 1, 0 => 1
  | fuel + 1, n + 1 => convSum (catF fuel) n (n + 1)

/-- The Catalan numbers: 1, 1, 2, 5, 14, 42, ... -/
def cat (n : Nat) : Nat := catF (n + 1) n

theorem cat_zero : cat 0 = 1 := rfl
theorem cat_one : cat 1 = 1 := rfl
theorem cat_two : cat 2 = 2 := by decide
theorem cat_three : cat 3 = 5 := by decide
theorem cat_four : cat 4 = 14 := by decide
theorem cat_five : cat 5 = 42 := by decide

/-- Fuel stability: once fuel exceeds the index, one more unit
    of fuel changes nothing.  This is the termination content of
    the convolution recurrence, proved by induction on fuel. -/
theorem catF_stable :
    ∀ fuel n, n < fuel -> catF (fuel + 1) n = catF fuel n := by
  intro fuel
  induction fuel with
  | zero => intro n h; omega
  | succ fuel ih =>
    intro n h
    cases n with
    | zero => rfl
    | succ n =>
      show convSum (catF (fuel + 1)) n (n + 1) =
        convSum (catF fuel) n (n + 1)
      exact convSum_congr n
        (fun i hi => ih i (by omega)) (n + 1) (Nat.le_refl _)

/-- Any fuel exceeding the index computes the same `cat` value. -/
theorem catF_eq_cat_of_lt :
    ∀ fuel n, n < fuel -> catF fuel n = cat n := by
  intro fuel
  induction fuel with
  | zero => intro n h; omega
  | succ fuel ih =>
    intro n h
    have hcase : n = fuel ∨ n < fuel := by omega
    rcases hcase with hcase | hcase
    · subst hcase; rfl
    · rw [catF_stable fuel n hcase]
      exact ih n hcase

/-- The defining convolution recurrence, exact:
    `cat (n+1) = sum_{i=0}^{n} cat i * cat (n-i)`. -/
theorem cat_succ_conv (n : Nat) :
    cat (n + 1) = conv cat n := by
  show convSum (catF (n + 1)) n (n + 1) = convSum cat n (n + 1)
  exact convSum_congr n
    (fun i hi => catF_eq_cat_of_lt (n + 1) i (by omega))
    (n + 1) (Nat.le_refl _)

/-- The end term alone already recovers the previous value:
    `cat n <= cat (n+1)` will follow from this. -/
theorem cat_le_conv (n : Nat) :
    cat n <= conv cat n := by
  have ht := term_le_convSum_of_lt cat n 0 (n + 1) (by omega)
  have ht2 : cat 0 * cat n <= convSum cat n (n + 1) := ht
  rw [cat_zero, Nat.one_mul] at ht2
  exact ht2

/-- Positivity: every Catalan number is at least 1. -/
theorem cat_pos : ∀ n, 1 <= cat n := by
  intro n
  induction n with
  | zero => decide
  | succ n ih =>
    rw [cat_succ_conv]
    have h := cat_le_conv n
    omega

theorem cat_ne_zero (n : Nat) :
    cat n ≠ 0 := by
  have h := cat_pos n; omega

/-- Each of the `n+1` convolution terms is at least 1, so the
    bound itself is a lower bound for the sum. -/
theorem bound_le_convSum_cat (n : Nat) :
    ∀ k, k <= convSum cat n k := by
  intro k
  induction k with
  | zero => exact Nat.zero_le _
  | succ k ih =>
    show k + 1 <= convSum cat n k + cat k * cat (n - k)
    have hpos := Nat.mul_pos (cat_pos k) (cat_pos (n - k))
    omega

/-- Index bound: `n + 1 <= cat (n + 1)`, straight from counting
    the convolution terms. -/
theorem succ_le_cat_succ (n : Nat) :
    n + 1 <= cat (n + 1) := by
  rw [cat_succ_conv]
  show n + 1 <= convSum cat n (n + 1)
  exact bound_le_convSum_cat n (n + 1)

theorem cat_ge_self (n : Nat) :
    n <= cat n := by
  cases n with
  | zero => decide
  | succ n =>
    have h := succ_le_cat_succ n
    omega

/-- The doubling boundary: for `n >= 1` the two distinct end
    terms of the convolution each equal `cat n`, so
    `2 * cat n <= cat (n + 1)`.  Self-convolution reinforces. -/
theorem cat_double_le (n : Nat) (hn : 1 <= n) :
    2 * cat n <= cat (n + 1) := by
  rw [cat_succ_conv]
  show 2 * cat n <= convSum cat n (n + 1)
  have hsplit : convSum cat n (n + 1) =
      convSum cat n n + cat n * cat (n - n) := rfl
  rw [Nat.sub_self, cat_zero, Nat.mul_one] at hsplit
  have ht := term_le_convSum_of_lt cat n 0 n (by omega)
  have ht2 : cat 0 * cat n <= convSum cat n n := ht
  rw [cat_zero, Nat.one_mul] at ht2
  omega

/-- Every step is non-decreasing, including the flat first step
    `cat 0 = cat 1`. -/
theorem cat_step_ge (n : Nat) :
    cat n <= cat (n + 1) := by
  rw [cat_succ_conv]
  exact cat_le_conv n

/-- From index 1 on every step is strict, by doubling plus
    positivity.  Strictness fails exactly at the first step. -/
theorem cat_strict_step_succ (n : Nat) :
    cat (n + 1) < cat (n + 2) := by
  have hd := cat_double_le (n + 1) (by omega)
  have hp := cat_pos (n + 1)
  show cat (n + 1) < cat (n + 1 + 1)
  omega

theorem cat_mono_add (m k : Nat) :
    cat m <= cat (m + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := cat_step_ge (m + k); omega

/-- Monotonicity in the index. -/
theorem cat_mono {m n : Nat} (h : m <= n) :
    cat m <= cat n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact cat_mono_add m k

/-- The skipped-value boundary in full generality: any value
    strictly between consecutive terms is hit by no index. -/
theorem cat_skips_between (n k : Nat)
    (hlo : cat n < k) (hhi : k < cat (n + 1)) :
    ∀ m, cat m ≠ k := by
  intro m
  have h : m <= n ∨ n + 1 <= m := by omega
  rcases h with h | h
  · have hle := cat_mono h; omega
  · have hge := cat_mono h; omega

/-- Boundary: 3 and 4 are never hit -- they fall in the gap
    `cat 2 = 2` to `cat 3 = 5`. -/
theorem cat_ne_three_four (n : Nat) :
    cat n ≠ 3 ∧ cat n ≠ 4 := by
  have h : n <= 2 ∨ 3 <= n := by omega
  rcases h with h | h
  · have hle := cat_mono h
    rw [cat_two] at hle
    omega
  · have hge := cat_mono h
    rw [cat_three] at hge
    omega

/-- One is hit exactly twice, at indices 0 and 1: the flat
    start is the only failure of injectivity at the bottom. -/
theorem cat_eq_one_iff {n : Nat} :
    cat n = 1 ↔ n = 0 ∨ n = 1 := by
  have h : n <= 1 ∨ 2 <= n := by omega
  rcases h with h | h
  · have hn : n = 0 ∨ n = 1 := by omega
    rcases hn with hn | hn
    · subst hn; decide
    · subst hn; decide
  · have hge := cat_mono h
    rw [cat_two] at hge
    omega

/-- Two is hit exactly at index 2. -/
theorem cat_eq_two_iff {n : Nat} :
    cat n = 2 ↔ n = 2 := by
  have h : n <= 1 ∨ n = 2 ∨ 3 <= n := by omega
  rcases h with h | h | h
  · have hle := cat_mono h
    rw [cat_one] at hle
    omega
  · subst h; decide
  · have hge := cat_mono h
    rw [cat_three] at hge
    omega

/-- Values grow without bound. -/
theorem cat_unbounded (b : Nat) :
    ∃ n, b < cat n := by
  refine ⟨b + 1, ?_⟩
  have h := succ_le_cat_succ b
  omega

/-- Gaps grow without bound: past index 1 each gap is at least
    the current value, which itself grows past any bound. -/
theorem cat_gaps_unbounded (b : Nat) :
    ∃ n, b < cat (n + 2) - cat (n + 1) := by
  refine ⟨b, ?_⟩
  have hd := cat_double_le (b + 1) (by omega)
  have hge := succ_le_cat_succ b
  show b < cat (b + 1 + 1) - cat (b + 1)
  omega

/-- Witnesses: the first values, the flat start, the convolution
    expansion at index 4 (`14 = 5 + 2 + 2 + 5` term by term), and
    the first skipped run. -/
theorem cat_witnesses :
    cat 0 = 1 ∧ cat 1 = 1 ∧ cat 2 = 2 ∧
    cat 3 = 5 ∧ cat 4 = 14 ∧ cat 5 = 42 ∧
    cat 4 = cat 0 * cat 3 + cat 1 * cat 2 +
      cat 2 * cat 1 + cat 3 * cat 0 ∧
    conv cat 3 = 14 ∧
    cat 2 < 3 ∧ 4 < cat 3 ∧
    cat 3 < 6 ∧ 13 < cat 4 := by
  decide

end Theorem63
