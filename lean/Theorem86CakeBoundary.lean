/- theorem-86: Nat cake-number boundary.  The cake numbers
  from scratch: the maximum number of pieces of a
  three-dimensional cake cut by `n` planes, giving
  1, 2, 4, 8, 15, 26, 42, 64, 93, ...  It is built by
  iterating a triple state `(cake n, gap n, n + 1)`, where
  `gap n` is the number of new pieces the next cut adds:
  the gap itself grows by `n + 1` at step `n`, so the
  recurrence is exact with no well-founded recursion and
  no division (the closed form `(n^3 + 5n + 6) / 6` is
  deliberately not used).
  Distinct from theorem-85 centered decagonal,
  theorem-84 Perrin, and theorem-51 lazy caterer (the
  two-dimensional analogue: there the gaps grow by 1,
  here the gap growth itself grows).
  Pinned: the first nine values, the exact gap law
  `gap (n + 1) = gap n + n + 1`, the two-step law
  `cake (n + 1 + 1) = cake n + 2 * gap n + n + 1`,
  strict monotonicity and injectivity of both `cake`
  and `gap`, the lower bounds `n + 1 <= gap n` and
  `n + 1 <= cake n`, unboundedness of both, `cake n = 1`
  exactly at `n = 0` and `cake n = 8` exactly at `n = 3`,
  and the skipped values 3, 5, 6, 7, 9, 14 for `cake`
  and 3, 5, 6 for `gap`, each by a sandwich between
  consecutive values.
  Boundary: the first three cuts double the pieces
  (1, 2, 4, 8) and the fourth already falls short
  (15, not 16) -- index 3 to 4 is exactly where the
  doubling regime ends, because the gap growth `n + 1`
  first outruns what doubling would need.  No claim is
  made that every skipped value is listed; only the
  sandwiched witnesses above are pinned.
  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry. -/

namespace Theorem86

/-- Generic step lemmas, proved once and applied to both
    `cake` and `gap`: a strictly increasing step law gives
    monotonicity over any distance. -/
theorem le_add_of_step {f : Nat -> Nat}
    (h : ∀ n, f n < f (n + 1)) (n k : Nat) :
    f n <= f (n + k) := by
  induction k with
  | zero =>
      rw [Nat.add_zero]
      exact Nat.le_refl _
  | succ k ih =>
      have hstep := h (n + k)
      have heq : n + (k + 1) = (n + k) + 1 := by omega
      rw [heq]
      omega

/-- A strictly increasing step law gives a strict increase
    over any positive distance, written `k + 1`. -/
theorem lt_add_succ_of_step {f : Nat -> Nat}
    (h : ∀ n, f n < f (n + 1)) (n k : Nat) :
    f n < f (n + k + 1) := by
  have hstep := h n
  have hmono := le_add_of_step h (n + 1) k
  have heq : n + k + 1 = (n + 1) + k := by omega
  rw [heq]
  omega

/-- A strictly increasing step law makes `f` injective:
    equal values cannot sit at distinct indices. -/
theorem injective_of_step {f : Nat -> Nat}
    (h : ∀ n, f n < f (n + 1)) {a b : Nat}
    (hab : f a = f b) : a = b := by
  have htri : a < b ∨ a = b ∨ b < a := by omega
  rcases htri with hlt | heq | hgt
  · obtain ⟨k, hk⟩ : ∃ k, b = a + k + 1 :=
      ⟨b - a - 1, by omega⟩
    rw [hk] at hab
    have hlt' := lt_add_succ_of_step h a k
    omega
  · exact heq
  · obtain ⟨k, hk⟩ : ∃ k, a = b + k + 1 :=
      ⟨a - b - 1, by omega⟩
    rw [hk] at hab
    have hlt' := lt_add_succ_of_step h b k
    omega

/-- Sandwich exclusion: a value strictly between two
    consecutive values of a strictly increasing `f` is
    never hit at any index. -/
theorem not_between_of_step {f : Nat -> Nat}
    (h : ∀ n, f n < f (n + 1)) {m v : Nat}
    (hlo : f m < v) (hhi : v < f (m + 1)) (n : Nat) :
    f n ≠ v := by
  intro hn
  have hcase : n <= m ∨ m < n := by omega
  rcases hcase with hnm | hmn
  · obtain ⟨k, hk⟩ : ∃ k, m = n + k := ⟨m - n, by omega⟩
    have hmono := le_add_of_step h n k
    rw [← hk] at hmono
    omega
  · obtain ⟨k, hk⟩ : ∃ k, n = (m + 1) + k :=
      ⟨n - (m + 1), by omega⟩
    have hmono := le_add_of_step h (m + 1) k
    rw [← hk] at hmono
    omega

/-- One step of the cake triple state:
    `(cake n, gap n, n + 1)` maps to
    `(cake n + gap n, gap n + (n + 1), n + 2)`. -/
def step (s : Nat × Nat × Nat) : Nat × Nat × Nat :=
  (s.1 + s.2.1, s.2.1 + s.2.2, s.2.2 + 1)

/-- The cake state after `n` steps, seeded with
    `(1, 1, 1)`: one whole cake, first cut adds one
    piece, and the gap growth starts at 1. -/
def state : Nat -> Nat × Nat × Nat
  | 0 => (1, 1, 1)
  | n + 1 => step (state n)

/-- The cake numbers: 1, 2, 4, 8, 15, 26, 42, 64, 93. -/
def cake (n : Nat) : Nat := (state n).1

/-- The gap: pieces added by the next cut,
    1, 2, 4, 7, 11, 16, 22, 29, 37. -/
def gap (n : Nat) : Nat := (state n).2.1

theorem cake_zero : cake 0 = 1 := by decide
theorem cake_one : cake 1 = 2 := by decide
theorem cake_two : cake 2 = 4 := by decide
theorem cake_three : cake 3 = 8 := by decide
theorem cake_four : cake 4 = 15 := by decide
theorem cake_five : cake 5 = 26 := by decide
theorem cake_six : cake 6 = 42 := by decide
theorem cake_seven : cake 7 = 64 := by decide
theorem cake_eight : cake 8 = 93 := by decide

theorem gap_zero : gap 0 = 1 := by decide
theorem gap_one : gap 1 = 2 := by decide
theorem gap_two : gap 2 = 4 := by decide
theorem gap_three : gap 3 = 7 := by decide
theorem gap_four : gap 4 = 11 := by decide

/-- The third state component is exactly `n + 1`: it is
    the amount by which the gap grows at step `n`. -/
theorem state_snd_snd (n : Nat) :
    (state n).2.2 = n + 1 := by
  induction n with
  | zero => rfl
  | succ n ih =>
      show (state n).2.2 + 1 = n + 1 + 1
      rw [ih]

/-- The defining recurrence, exact by construction. -/
theorem cake_succ (n : Nat) :
    cake (n + 1) = cake n + gap n := rfl

/-- The exact gap law: the gap grows by `n + 1`, itself
    growing, which is where the doubling regime ends. -/
theorem gap_succ (n : Nat) :
    gap (n + 1) = gap n + n + 1 := by
  show (state n).2.1 + (state n).2.2 =
    (state n).2.1 + n + 1
  rw [state_snd_snd n]
  omega

/-- Two cuts at once, exact: the second gap is the first
    gap plus `n + 1`. -/
theorem cake_add_two (n : Nat) :
    cake (n + 1 + 1) = cake n + 2 * gap n + n + 1 := by
  rw [cake_succ (n + 1), cake_succ n, gap_succ n]
  omega

/-- Two gap steps at once, exact. -/
theorem gap_add_two (n : Nat) :
    gap (n + 1 + 1) = gap n + 2 * n + 3 := by
  rw [gap_succ (n + 1), gap_succ n]
  omega

/-- Every gap is at least 1: every cut adds a piece. -/
theorem gap_pos (n : Nat) : 1 <= gap n := by
  induction n with
  | zero => decide
  | succ n ih =>
      rw [gap_succ n]
      omega

/-- The gap strictly increases at every step. -/
theorem gap_strict_step (n : Nat) :
    gap n < gap (n + 1) := by
  rw [gap_succ n]
  omega

/-- The cake count strictly increases at every cut. -/
theorem cake_strict_step (n : Nat) :
    cake n < cake (n + 1) := by
  rw [cake_succ n]
  have h := gap_pos n
  omega

/-- The gap is at least `n + 1`: its growth amounts are
    1, 2, 3, ... and it starts at 1. -/
theorem gap_ge_succ (n : Nat) : n + 1 <= gap n := by
  induction n with
  | zero => decide
  | succ n ih =>
      rw [gap_succ n]
      omega

/-- The cake count is at least `n + 1`. -/
theorem cake_ge_succ (n : Nat) : n + 1 <= cake n := by
  induction n with
  | zero => decide
  | succ n ih =>
      rw [cake_succ n]
      have h := gap_pos n
      omega

/-- The cake count is always positive. -/
theorem cake_pos (n : Nat) : 1 <= cake n := by
  have h := cake_ge_succ n
  omega

/-- `cake` is injective: no piece count repeats. -/
theorem cake_injective {a b : Nat}
    (h : cake a = cake b) : a = b :=
  injective_of_step cake_strict_step h

/-- `gap` is injective: no gap repeats. -/
theorem gap_injective {a b : Nat}
    (h : gap a = gap b) : a = b :=
  injective_of_step gap_strict_step h

/-- The cake count is unbounded. -/
theorem cake_unbounded (bound : Nat) :
    ∃ n, bound < cake n := by
  refine ⟨bound, ?_⟩
  have h := cake_ge_succ bound
  omega

/-- The gap is unbounded. -/
theorem gap_unbounded (bound : Nat) :
    ∃ n, bound < gap n := by
  refine ⟨bound, ?_⟩
  have h := gap_ge_succ bound
  omega

/-- One piece exactly before any cut. -/
theorem cake_eq_one_iff {n : Nat} :
    cake n = 1 ↔ n = 0 := by
  constructor
  · intro h
    exact cake_injective (by rw [h]; decide)
  · intro h
    rw [h]
    decide

/-- Eight pieces exactly at three cuts: the last index
    of the doubling regime. -/
theorem cake_eq_eight_iff {n : Nat} :
    cake n = 8 ↔ n = 3 := by
  constructor
  · intro h
    exact cake_injective (by rw [h]; decide)
  · intro h
    rw [h]
    decide

/-- 3 pieces is impossible: sandwiched by cake 1 = 2
    and cake 2 = 4. -/
theorem cake_ne_three (n : Nat) : cake n ≠ 3 :=
  not_between_of_step cake_strict_step
    (m := 1) (v := 3) (by decide) (by decide) n

/-- 5 pieces is impossible: sandwiched by cake 2 = 4
    and cake 3 = 8. -/
theorem cake_ne_five (n : Nat) : cake n ≠ 5 :=
  not_between_of_step cake_strict_step
    (m := 2) (v := 5) (by decide) (by decide) n

/-- 6 pieces is impossible, same sandwich. -/
theorem cake_ne_six (n : Nat) : cake n ≠ 6 :=
  not_between_of_step cake_strict_step
    (m := 2) (v := 6) (by decide) (by decide) n

/-- 7 pieces is impossible, same sandwich. -/
theorem cake_ne_seven (n : Nat) : cake n ≠ 7 :=
  not_between_of_step cake_strict_step
    (m := 2) (v := 7) (by decide) (by decide) n

/-- 9 pieces is impossible: sandwiched by cake 3 = 8
    and cake 4 = 15, the first post-doubling gap. -/
theorem cake_ne_nine (n : Nat) : cake n ≠ 9 :=
  not_between_of_step cake_strict_step
    (m := 3) (v := 9) (by decide) (by decide) n

/-- 14 pieces is impossible, same sandwich: doubling
    would have promised 16 at four cuts, and every
    count from 9 to 14 is skipped. -/
theorem cake_ne_fourteen (n : Nat) : cake n ≠ 14 :=
  not_between_of_step cake_strict_step
    (m := 3) (v := 14) (by decide) (by decide) n

/-- A gap of 3 never occurs: sandwiched by gap 1 = 2
    and gap 2 = 4. -/
theorem gap_ne_three (n : Nat) : gap n ≠ 3 :=
  not_between_of_step gap_strict_step
    (m := 1) (v := 3) (by decide) (by decide) n

/-- A gap of 5 never occurs: sandwiched by gap 2 = 4
    and gap 3 = 7. -/
theorem gap_ne_five (n : Nat) : gap n ≠ 5 :=
  not_between_of_step gap_strict_step
    (m := 2) (v := 5) (by decide) (by decide) n

/-- A gap of 6 never occurs, same sandwich. -/
theorem gap_ne_six (n : Nat) : gap n ≠ 6 :=
  not_between_of_step gap_strict_step
    (m := 2) (v := 6) (by decide) (by decide) n

end Theorem86
