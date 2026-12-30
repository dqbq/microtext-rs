/- theorem-64: Nat star-number boundary.  Star numbers from
  scratch by S 0 = 1, S (n+1) = S n + 12*(n+1), giving
  1, 13, 37, 73, 121, 181, ...  Distinct from theorem-60
  centered hexagonal (gap 6*(n+1), value 1 mod 6), theorem-61
  pronic (product n*(n+1), even), theorem-62 octagonal
  (gap 6*n+1, residue tracks index) and theorem-63 Catalan
  (convolution): here the gap is exactly 12*(n+1), so every
  gap is 0 mod 12, and because n*(n+1) is always even the
  closed form S n = 6*(n*(n+1)) + 1 forces the stronger
  residue S n % 12 = 1 (not merely 1 mod 6).
  Pinned: exact gap 12*(n+1), gap 0 mod 12, gap grows by 12,
  closed form, consecutive product even, S n % 12 = 1,
  S n % 6 = 1, S n odd, strict monotonicity and injectivity,
  quadratic corridor around 6*(n*n), every value strictly
  between consecutive terms skipped, 2..12 never hit,
  1, 13, 37 hit exactly once each, unbounded values and gaps.
  Boundary: gaps are multiples of 12 yet grow without bound,
  so almost every natural is skipped, while every term is
  pinned to the single residue class 1 mod 12.
  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry. -/

namespace Theorem64

/-- Star numbers from scratch: start at 1, each step adds
    `12*(n+1)` at step `n`, i.e. gaps 12, 24, 36, 48, ... -/
def star : Nat -> Nat
  | 0 => 1
  | n + 1 => star n + 12 * (n + 1)

theorem star_zero : star 0 = 1 := rfl
theorem star_one : star 1 = 13 := rfl
theorem star_two : star 2 = 37 := rfl
theorem star_three : star 3 = 73 := rfl

theorem star_succ (n : Nat) :
    star (n + 1) = star n + 12 * (n + 1) := rfl

/-- Exact gap. -/
theorem star_gap (n : Nat) :
    star (n + 1) - star n = 12 * (n + 1) := by
  rw [star_succ]; omega

theorem star_gap_mod_twelve (n : Nat) :
    (star (n + 1) - star n) % 12 = 0 := by
  rw [star_gap]; omega

/-- Gaps grow by exactly 12 per step: constant second
    difference 12. -/
theorem star_gap_grows_by_twelve (n : Nat) :
    star (n + 2) - star (n + 1) = (star (n + 1) - star n) + 12 := by
  have h1 := star_gap (n + 1)
  have h0 := star_gap n
  have heq : star (n + 2) = star (n + 1 + 1) := rfl
  omega

theorem star_two_steps (n : Nat) :
    star (n + 2) = star n + (24 * n + 36) := by
  have e1 : star (n + 2) = star (n + 1) + 12 * (n + 1 + 1) :=
    star_succ (n + 1)
  have e2 : star (n + 1) = star n + 12 * (n + 1) := star_succ n
  omega

/-- The consecutive product at the next index splits off
    exactly twice the step index. -/
theorem succ_mul_succ (n : Nat) :
    (n + 1) * ((n + 1) + 1) = n * (n + 1) + 2 * (n + 1) := by
  calc (n + 1) * ((n + 1) + 1)
      = (n + 1) * (n + 1) + (n + 1) := by
        rw [Nat.mul_add, Nat.mul_one]
    _ = (n * (n + 1) + (n + 1)) + (n + 1) := by
        rw [Nat.add_mul, Nat.one_mul]
    _ = n * (n + 1) + 2 * (n + 1) := by omega

/-- Closed form: `star n = 6*(n*(n+1)) + 1`. -/
theorem star_closed_form (n : Nat) :
    star n = 6 * (n * (n + 1)) + 1 := by
  induction n with
  | zero => decide
  | succ n ih =>
    show star (n + 1) = 6 * ((n + 1) * ((n + 1) + 1)) + 1
    rw [star_succ]
    have hexp := succ_mul_succ n
    omega

/-- A product of two consecutive naturals is always even;
    this is what upgrades 1 mod 6 to 1 mod 12 below. -/
theorem consecutive_product_even (n : Nat) :
    (n * (n + 1)) % 2 = 0 := by
  induction n with
  | zero => decide
  | succ n ih =>
    show ((n + 1) * ((n + 1) + 1)) % 2 = 0
    have hexp := succ_mul_succ n
    omega

/-- Residue pinning: every star number is 1 mod 12. -/
theorem star_mod_twelve (n : Nat) :
    star n % 12 = 1 := by
  have hclosed := star_closed_form n
  have heven := consecutive_product_even n
  omega

theorem star_mod_six (n : Nat) :
    star n % 6 = 1 := by
  have h := star_mod_twelve n; omega

theorem star_odd (n : Nat) :
    star n % 2 = 1 := by
  have h := star_mod_twelve n; omega

theorem star_strict_step (n : Nat) :
    star n < star (n + 1) := by
  rw [star_succ]; omega

theorem star_mono_add (m k : Nat) :
    star m <= star (m + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := star_strict_step (m + k); omega

theorem star_mono {m n : Nat} (h : m <= n) :
    star m <= star n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact star_mono_add m k

theorem star_strict_mono {m n : Nat} (h : m < n) :
    star m < star n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  have hstep := star_strict_step (m + k)
  have hmono := star_mono_add m k
  have heq : star n = star (m + k + 1) := by
    have hn : n = m + k + 1 := by omega
    rw [hn]
  omega

theorem star_injective : Function.Injective star := by
  intro a b h
  have h1 : ¬ a < b := by
    intro hlt
    have := star_strict_mono hlt; omega
  have h2 : ¬ b < a := by
    intro hlt
    have := star_strict_mono hlt; omega
  omega

theorem star_ge_succ_self (n : Nat) :
    n + 1 <= star n := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 1 + 1 <= star (n + 1)
    rw [star_succ]; omega

/-- Quadratic corridor from the closed form: the value sits
    between `6*(n*n) + 1` and `6*(n*n) + 6*n + 1`. -/
theorem star_corridor (n : Nat) :
    6 * (n * n) + 1 <= star n ∧
    star n <= 6 * (n * n) + 6 * n + 1 := by
  have hclosed := star_closed_form n
  have hexp : n * (n + 1) = n * n + n := by
    rw [Nat.mul_add, Nat.mul_one]
  omega

theorem star_skips_between (n k : Nat)
    (hlo : star n < k) (hhi : k < star (n + 1)) :
    ∀ m, star m ≠ k := by
  intro m
  have h : m <= n ∨ n + 1 <= m := by omega
  rcases h with h | h
  · have hle := star_mono h; omega
  · have hge := star_mono h; omega

theorem star_ne_two_to_twelve (n : Nat) :
    star n ≠ 2 ∧ star n ≠ 3 ∧ star n ≠ 4 ∧ star n ≠ 5 ∧
    star n ≠ 6 ∧ star n ≠ 7 ∧ star n ≠ 8 ∧ star n ≠ 9 ∧
    star n ≠ 10 ∧ star n ≠ 11 ∧ star n ≠ 12 := by
  have h : n <= 0 ∨ 1 <= n := by omega
  rcases h with h | h
  · have hle := star_mono h
    have hv : star 0 = 1 := rfl
    omega
  · have hge := star_mono h
    have hv : star 1 = 13 := rfl
    omega

theorem star_eq_one_iff {n : Nat} :
    star n = 1 ↔ n = 0 := by
  have h : n = 0 ∨ 1 <= n := by omega
  rcases h with h | h
  · subst h; decide
  · have hge := star_mono h
    have hv : star 1 = 13 := rfl
    omega

theorem star_eq_thirteen_iff {n : Nat} :
    star n = 13 ↔ n = 1 := by
  have h : n <= 0 ∨ n = 1 ∨ 2 <= n := by omega
  rcases h with h | h | h
  · have hle := star_mono h
    have hv : star 0 = 1 := rfl
    omega
  · subst h; decide
  · have hge := star_mono h
    have hv : star 2 = 37 := rfl
    omega

theorem star_eq_thirtyseven_iff {n : Nat} :
    star n = 37 ↔ n = 2 := by
  have h : n <= 1 ∨ n = 2 ∨ 3 <= n := by omega
  rcases h with h | h | h
  · have hle := star_mono h
    have hv : star 1 = 13 := rfl
    omega
  · subst h; decide
  · have hge := star_mono h
    have hv : star 3 = 73 := rfl
    omega

theorem star_unbounded (b : Nat) :
    ∃ n, b < star n := by
  refine ⟨b + 1, ?_⟩
  have h := star_ge_succ_self (b + 1); omega

theorem star_gaps_unbounded (b : Nat) :
    ∃ n, b < star (n + 1) - star n := by
  refine ⟨b, ?_⟩
  rw [star_gap]; omega

theorem star_witnesses :
    star 0 = 1 ∧ star 1 = 13 ∧ star 2 = 37 ∧
    star 3 = 73 ∧ star 4 = 121 ∧ star 5 = 181 ∧
    star 0 < 2 ∧ 12 < star 1 ∧
    star 1 < 14 ∧ 36 < star 2 ∧
    star 2 < 38 ∧ 72 < star 3 := by
  decide

end Theorem64
