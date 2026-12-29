/-
Order complexity arithmetic skeleton (theorem-10).
Core Lean only, no Mathlib. This formalises accounting identities from
docs/order-complexity.md; it proves no representability statement.
-/

/-- Slot accounting for `R` regimes, each with at most one active offset:
    kappa_total = 2R. -/
def regimeKappa (R : Nat) : Nat := 2 * R

theorem regimeKappa_zero : regimeKappa 0 = 0 := rfl

theorem regimeKappa_succ (R : Nat) :
    regimeKappa (R + 1) = regimeKappa R + 2 := by
  simp [regimeKappa, Nat.mul_succ]

theorem regimeKappa_mono {R S : Nat} (h : R <= S) :
    regimeKappa R <= regimeKappa S := by
  simp [regimeKappa, Nat.mul_le_mul_left 2 h]

/-- Unrestricted structures over `n` free slots (subsets): 2^n.
    Recursive definition so core Lean needs no `pow_succ` (Mathlib name). -/
def fullStructures : Nat -> Nat
  | 0 => 1
  | n + 1 => 2 * fullStructures n

theorem fullStructures_zero : fullStructures 0 = 1 := rfl

theorem fullStructures_succ (n : Nat) :
    fullStructures (n + 1) = 2 * fullStructures n := rfl

theorem fullStructures_pos : (n : Nat) -> 0 < fullStructures n
  | 0 => by decide
  | n + 1 => by
      have h := fullStructures_pos n
      show 0 < 2 * fullStructures n
      omega

/-- Adding a free slot strictly increases unrestricted structure count. -/
theorem fullStructures_strictMono (n : Nat) :
    fullStructures n < fullStructures (n + 1) := by
  rw [fullStructures_succ]
  have h : 0 < fullStructures n := fullStructures_pos n
  omega

#check regimeKappa_succ
#check regimeKappa_mono
#check fullStructures_succ
#check fullStructures_strictMono
