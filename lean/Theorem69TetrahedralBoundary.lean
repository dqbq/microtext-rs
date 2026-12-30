/- theorem-69: Nat tetrahedral-number boundary.  Tetrahedral
  numbers from scratch as stacked triangular layers:
  `layer 0 = 0`, `layer (n+1) = layer n + (n+1)` (the
  triangular layers 0, 1, 3, 6, 10, 15, ...), and
  `tet 0 = 0`, `tet (n+1) = tet n + layer (n+1)`, giving
  0, 1, 4, 10, 20, 35, 56, 84, ...  This is a three-dimensional
  figurate family, distinct from the two-dimensional polygonal
  files (theorem-41 triangular, theorem-42 square,
  theorem-57 pentagonal, theorem-58/59 hexagonal,
  theorem-60 centered hexagonal, theorem-62 octagonal,
  theorem-64 star) and from the recurrence families
  theorem-63 Catalan, theorem-65 Motzkin, theorem-66 Bell and
  theorem-67 Stern: here each gap is itself a triangular
  number, so the second difference grows linearly instead of
  staying constant, and the closed form is cubic,
  `6 * tet n = n * (n+1) * (n+2)`, pinned without division.
  Pinned: exact gap `layer (n+1)`, gap growth by `n+2` per
  step, `2 * layer n = n * (n+1)`, the cubic closed form with
  corridor `n*n*n <= 6 * tet n <= (n+2)*(n+2)*(n+2)`, strict
  monotonicity and injectivity, superadditivity
  `tet m + tet n <= tet (m+n)` yet failure of additivity
  (`tet 4 = 20` against `tet 2 + tet 2 = 8`), every value
  strictly between consecutive terms skipped, 2..3 and 5..9
  never hit, 0, 1, 4 hit exactly once each, unbounded values
  and gaps.
  Boundary: stacking triangular layers makes gaps grow
  quadratically in value yet skip almost everything, and a
  total cannot be composed from subtotals alone because later
  layers are larger.
  Classical prior art.  Condition 8: no novelty claim.
  Core Lean only, no sorry. -/

namespace Theorem69

/-- Triangular layers from scratch: `layer n = 0 + 1 + ... + n`,
    i.e. 0, 1, 3, 6, 10, 15, ... -/
def layer : Nat -> Nat
  | 0 => 0
  | n + 1 => layer n + (n + 1)

/-- Tetrahedral numbers from scratch: stack the triangular
    layers, `tet (n+1) = tet n + layer (n+1)`, giving
    0, 1, 4, 10, 20, 35, 56, 84, ... -/
def tet : Nat -> Nat
  | 0 => 0
  | n + 1 => tet n + layer (n + 1)

theorem layer_zero : layer 0 = 0 := rfl
theorem layer_one : layer 1 = 1 := rfl
theorem layer_two : layer 2 = 3 := rfl
theorem layer_three : layer 3 = 6 := rfl

theorem tet_zero : tet 0 = 0 := rfl
theorem tet_one : tet 1 = 1 := rfl
theorem tet_two : tet 2 = 4 := rfl
theorem tet_three : tet 3 = 10 := rfl

theorem layer_succ (n : Nat) :
    layer (n + 1) = layer n + (n + 1) := rfl

theorem tet_succ (n : Nat) :
    tet (n + 1) = tet n + layer (n + 1) := rfl

/-- Exact gap: each step adds exactly the next triangular
    layer. -/
theorem tet_gap (n : Nat) :
    tet (n + 1) - tet n = layer (n + 1) := by
  rw [tet_succ]; omega

/-- Gaps grow by a linearly growing amount: the second
    difference at step `n` is exactly `n + 2`, unlike the
    constant second difference of the polygonal families. -/
theorem tet_gap_grows (n : Nat) :
    tet (n + 2) - tet (n + 1) = (tet (n + 1) - tet n) + (n + 2) := by
  have h1 : tet (n + 2) = tet (n + 1) + layer (n + 2) := tet_succ (n + 1)
  have h2 : layer (n + 2) = layer (n + 1) + (n + 2) := layer_succ (n + 1)
  have h0 : tet (n + 1) = tet n + layer (n + 1) := tet_succ n
  omega

theorem layer_ge_self (n : Nat) :
    n <= layer n := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 1 <= layer (n + 1)
    rw [layer_succ]; omega

theorem layer_pos_succ (n : Nat) :
    1 <= layer (n + 1) := by
  have h := layer_ge_self (n + 1); omega

/-- Exact doubling identity for a layer, without division:
    `2 * layer n = n * (n + 1)`. -/
theorem two_mul_layer (n : Nat) :
    2 * layer n = n * (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 2 * layer (n + 1) = (n + 1) * (n + 2)
    rw [layer_succ]
    have e1 : (n + 1) * (n + 2) = n * (n + 1) + 2 * (n + 1) := by
      simp only [Nat.succ_mul, Nat.mul_succ]; omega
    omega

/-- Cubic closed form without division:
    `6 * tet n = n * (n + 1) * (n + 2)`.  The induction step
    spends exactly `6 * layer (n+1) = 3 * ((n+1) * (n+2))`,
    which is the gap between consecutive triple products. -/
theorem six_mul_tet (n : Nat) :
    6 * tet n = n * (n + 1) * (n + 2) := by
  induction n with
  | zero => decide
  | succ n ih =>
    show 6 * tet (n + 1) = (n + 1) * (n + 2) * (n + 3)
    rw [tet_succ]
    have hlayer : 6 * layer (n + 1) = 3 * ((n + 1) * (n + 2)) := by
      have h : 2 * layer (n + 1) = (n + 1) * (n + 2) :=
        two_mul_layer (n + 1)
      omega
    have hexp : (n + 1) * (n + 2) * (n + 3)
        = n * (n + 1) * (n + 2) + 3 * ((n + 1) * (n + 2)) := by
      have h1 : (n + 1) * (n + 2) * (n + 3)
          = ((n + 1) * (n + 2)) * n + ((n + 1) * (n + 2)) * 3 := by
        rw [Nat.mul_add]
      have h2 : n * (n + 1) * (n + 2) = ((n + 1) * (n + 2)) * n := by
        calc n * (n + 1) * (n + 2) = n * ((n + 1) * (n + 2)) :=
              Nat.mul_assoc n (n + 1) (n + 2)
          _ = ((n + 1) * (n + 2)) * n :=
              Nat.mul_comm n ((n + 1) * (n + 2))
      omega
    omega

/-- Cubic corridor from the closed form: six times the value
    sits between `n*n*n` and `(n+2)*(n+2)*(n+2)`. -/
theorem tet_corridor (n : Nat) :
    n * n * n <= 6 * tet n ∧
    6 * tet n <= (n + 2) * (n + 2) * (n + 2) := by
  rw [six_mul_tet]
  constructor
  · exact Nat.mul_le_mul (Nat.mul_le_mul (Nat.le_refl n) (by omega))
      (by omega)
  · exact Nat.mul_le_mul (Nat.mul_le_mul (by omega) (by omega))
      (Nat.le_refl (n + 2))

theorem tet_strict_step (n : Nat) :
    tet n < tet (n + 1) := by
  rw [tet_succ]
  have h := layer_pos_succ n; omega

theorem layer_strict_step (n : Nat) :
    layer n < layer (n + 1) := by
  rw [layer_succ]; omega

theorem layer_mono_add (m k : Nat) :
    layer m <= layer (m + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := layer_strict_step (m + k); omega

theorem layer_mono {m n : Nat} (h : m <= n) :
    layer m <= layer n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact layer_mono_add m k

theorem tet_mono_add (m k : Nat) :
    tet m <= tet (m + k) := by
  induction k with
  | zero => rw [Nat.add_zero]; exact Nat.le_refl _
  | succ k ih =>
    rw [show m + (k + 1) = (m + k) + 1 from by omega]
    have h := tet_strict_step (m + k); omega

theorem tet_mono {m n : Nat} (h : m <= n) :
    tet m <= tet n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  rw [← hk]
  exact tet_mono_add m k

theorem tet_strict_mono {m n : Nat} (h : m < n) :
    tet m < tet n := by
  obtain ⟨k, hk⟩ := Nat.le.dest h
  have hstep := tet_strict_step (m + k)
  have hmono := tet_mono_add m k
  have heq : tet n = tet (m + k + 1) := by
    have hn : n = m + k + 1 := by omega
    rw [hn]
  omega

theorem tet_injective : Function.Injective tet := by
  intro a b h
  have h1 : ¬ a < b := by
    intro hlt
    have := tet_strict_mono hlt; omega
  have h2 : ¬ b < a := by
    intro hlt
    have := tet_strict_mono hlt; omega
  omega

theorem tet_ge_self (n : Nat) :
    n <= tet n := by
  induction n with
  | zero => decide
  | succ n ih =>
    show n + 1 <= tet (n + 1)
    rw [tet_succ]
    have h := layer_pos_succ n; omega

/-- The stack is at least its top layer. -/
theorem tet_ge_layer (n : Nat) :
    layer n <= tet n := by
  cases n with
  | zero => decide
  | succ n =>
    show layer (n + 1) <= tet (n + 1)
    rw [tet_succ]; omega

/-- Superadditive: the whole stack is at least the sum of two
    separate stacks, because later layers are larger. -/
theorem tet_superadditive (m n : Nat) :
    tet m + tet n <= tet (m + n) := by
  induction n with
  | zero =>
    have h0 : tet 0 = 0 := rfl
    simp only [Nat.add_zero]; omega
  | succ n ih =>
    have h : m + (n + 1) = (m + n) + 1 := by omega
    rw [h, tet_succ, tet_succ]
    have hlayer : layer (n + 1) <= layer (m + n + 1) :=
      layer_mono (by omega)
    omega

theorem tet_skips_between (n k : Nat)
    (hlo : tet n < k) (hhi : k < tet (n + 1)) :
    ∀ m, tet m ≠ k := by
  intro m
  have h : m <= n ∨ n + 1 <= m := by omega
  rcases h with h | h
  · have hle := tet_mono h; omega
  · have hge := tet_mono h; omega

theorem tet_ne_two_three (n : Nat) :
    tet n ≠ 2 ∧ tet n ≠ 3 := by
  have h : n <= 1 ∨ 2 <= n := by omega
  rcases h with h | h
  · have hle := tet_mono h
    have hv : tet 1 = 1 := rfl
    omega
  · have hge := tet_mono h
    have hv : tet 2 = 4 := rfl
    omega

theorem tet_ne_five_to_nine (n : Nat) :
    tet n ≠ 5 ∧ tet n ≠ 6 ∧ tet n ≠ 7 ∧ tet n ≠ 8 ∧
    tet n ≠ 9 := by
  have h : n <= 2 ∨ 3 <= n := by omega
  rcases h with h | h
  · have hle := tet_mono h
    have hv : tet 2 = 4 := rfl
    omega
  · have hge := tet_mono h
    have hv : tet 3 = 10 := rfl
    omega

theorem tet_eq_zero_iff {n : Nat} :
    tet n = 0 ↔ n = 0 := by
  have h : n = 0 ∨ 1 <= n := by omega
  rcases h with h | h
  · subst h; decide
  · have hge := tet_mono h
    have hv : tet 1 = 1 := rfl
    omega

theorem tet_eq_one_iff {n : Nat} :
    tet n = 1 ↔ n = 1 := by
  have h : n <= 0 ∨ n = 1 ∨ 2 <= n := by omega
  rcases h with h | h | h
  · have hle := tet_mono h
    have hv : tet 0 = 0 := rfl
    omega
  · subst h; decide
  · have hge := tet_mono h
    have hv : tet 2 = 4 := rfl
    omega

theorem tet_eq_four_iff {n : Nat} :
    tet n = 4 ↔ n = 2 := by
  have h : n <= 1 ∨ n = 2 ∨ 3 <= n := by omega
  rcases h with h | h | h
  · have hle := tet_mono h
    have hv : tet 1 = 1 := rfl
    omega
  · subst h; decide
  · have hge := tet_mono h
    have hv : tet 3 = 10 := rfl
    omega

theorem tet_unbounded (b : Nat) :
    ∃ n, b < tet n := by
  refine ⟨b + 1, ?_⟩
  have h := tet_ge_self (b + 1); omega

/-- Gaps are unbounded, since the gap is a whole triangular
    layer. -/
theorem tet_gaps_unbounded (b : Nat) :
    ∃ n, b < tet (n + 1) - tet n := by
  refine ⟨b, ?_⟩
  rw [tet_gap]
  have h := layer_ge_self (b + 1); omega

/-- Witnesses: first values, the cubic identity at `n = 4`,
    failure of additivity, and the skipped intervals. -/
theorem tet_witnesses :
    tet 0 = 0 ∧ tet 1 = 1 ∧ tet 2 = 4 ∧ tet 3 = 10 ∧
    tet 4 = 20 ∧ tet 5 = 35 ∧ tet 6 = 56 ∧ tet 7 = 84 ∧
    layer 4 = 10 ∧
    6 * tet 4 = 4 * 5 * 6 ∧
    tet 2 + tet 2 = 8 ∧ tet 4 ≠ tet 2 + tet 2 ∧
    tet 1 < 2 ∧ 3 < tet 2 ∧
    tet 2 < 5 ∧ 9 < tet 3 ∧
    tet 3 < 11 ∧ 19 < tet 4 := by
  decide

end Theorem69
