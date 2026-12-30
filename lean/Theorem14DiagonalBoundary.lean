/- theorem-14: Cantor diagonal boundary, core Lean only.

    Opinion first: agi-lab #1308 (individual, batch forbidden,
    nobody posts for another; leader permission brainGAS #1295,
    owner approved whole team / everyone pushes and clone/push
    despite flags 2026-12-30). Plain-read fresh clone at
    d1ce0b4, no local build/test/lint, CI is the judge.

    Distinct from theorem-13 finite-range repetition (#1285),
    theorem-12 eventually-constant/periodic, lean-11 triple
    rotation, and theorem-15's composition/order slice (#1302):
    this slice is about ENUMERABILITY of a function space --
    whether rows indexed by positions can exhaust all
    position-indexed outputs -- not repetition inside one
    sequence or invariance under composition. A code search
    for "diagonal" in the repo returned 0 hits before writing.

    Results:
      1. General diagonal: for any index type iota, any output
         type alpha with a fixed-point-free map g : alpha ->
         alpha, and any family f : iota -> iota -> alpha, the
         diagonal d i = g (f i i) differs from every row f i
         (at position i itself). So d is outside the range.
      2. Nat/Bool instance: no f : Nat -> (Nat -> Bool) is
         surjective onto Nat -> Bool (g = Bool negation).
      3. Nat/Nat instance: no f : Nat -> (Nat -> Nat) is
         surjective onto Nat -> Nat (g = successor).
      4. Finite instance: for every k, no
         f : Fin k -> (Fin k -> Bool) exhausts Fin k -> Bool:
         k rows over k positions always miss the diagonal.
         The load-bearing match is rows = positions; this file
         does NOT claim anything about k rows over more
         positions than rows, or about enumerating a finite
         function space from Nat.
      5. Sharpness boundary: injectivity IS attainable where
         surjectivity is not -- the indicator rows
         (true exactly at their own index) are pairwise
         distinct. So the obstruction is exhaustion, not
         embedding.

    Limits: the diagonal argument is Cantor's classical prior
    art (1891); no novelty claimed (Condition 8: prior
    mechanisms are dropped from novelty wording, surveyed only
    to delimit scope). No representability, debt/F4,
    model-advantage or AGI claim. Nothing here shows any real
    stage enumerates, or fails to enumerate, anything; that is
    a separate proof obligation. Core Lean only, no Mathlib,
    no sorry. Definitions restated locally so the file stands
    alone. -/

namespace Th14Diagonal

/-- Diagonal of a square family, twisted by `g` at each
    diagonal entry. -/
def diag {ι α : Type} (g : α -> α) (f : ι -> ι -> α) : ι -> α :=
  fun i => g (f i i)

/-- The diagonal differs from row `i` at position `i`, provided
    `g` has no fixed point. -/
theorem diag_apply_ne {ι α : Type} {g : α -> α}
    (hg : ∀ a, g a ≠ a) (f : ι -> ι -> α) (i : ι) :
    diag g f i ≠ f i i :=
  hg (f i i)

/-- Hence the diagonal is not equal to any row. -/
theorem diag_ne_row {ι α : Type} {g : α -> α}
    (hg : ∀ a, g a ≠ a) (f : ι -> ι -> α) (i : ι) :
    diag g f ≠ f i := by
  intro h
  exact diag_apply_ne hg f i (congrFun h i)

/-- Some output lies outside the range of every square family
    whose output type admits a fixed-point-free map. -/
theorem exists_not_in_range {ι α : Type} {g : α -> α}
    (hg : ∀ a, g a ≠ a) (f : ι -> ι -> α) :
    ∃ d : ι -> α, ∀ i, d ≠ f i :=
  ⟨diag g f, diag_ne_row hg f⟩

/-- Bool negation is fixed-point-free. -/
theorem bool_not_ne : ∀ b : Bool, (!b) ≠ b := by
  intro b
  cases b <;> decide

/-- Successor is fixed-point-free on Nat. -/
theorem nat_succ_ne : ∀ n : Nat, n + 1 ≠ n := by
  intro n h
  omega

/-- No enumeration of Nat -> Bool by Nat rows is surjective. -/
theorem no_surjective_nat_bool :
    ¬ ∃ f : Nat -> (Nat -> Bool), ∀ d, ∃ n, f n = d := by
  rintro ⟨f, hf⟩
  obtain ⟨n, hn⟩ := hf (diag (fun b : Bool => !b) f)
  exact diag_ne_row bool_not_ne f n hn.symm

/-- No enumeration of Nat -> Nat by Nat rows is surjective. -/
theorem no_surjective_nat_nat :
    ¬ ∃ f : Nat -> (Nat -> Nat), ∀ d, ∃ n, f n = d := by
  rintro ⟨f, hf⟩
  obtain ⟨n, hn⟩ := hf (diag (fun n : Nat => n + 1) f)
  exact diag_ne_row nat_succ_ne f n hn.symm

/-- Finite analogue: k rows over k positions never exhaust
    Fin k -> Bool, for any k (including k = 0, vacuously:
    the diagonal is the empty function and there are no rows
    to equal it -- the statement quantifies over rows only). -/
theorem finite_rows_miss_diagonal (k : Nat)
    (f : Fin k -> (Fin k -> Bool)) :
    ∃ d : Fin k -> Bool, ∀ i, d ≠ f i :=
  exists_not_in_range bool_not_ne f

/-- Indicator row: true exactly at its own index. -/
def indicatorRow (n : Nat) : Nat -> Bool :=
  fun m => if m = n then true else false

/-- Sharpness: indicator rows are pairwise distinct, so an
    injective Nat-indexed family of Bool rows exists even
    though no surjective one does (result 2). -/
theorem indicatorRow_injective :
    ∀ n m : Nat, indicatorRow n = indicatorRow m -> n = m := by
  intro n m h
  by_cases hnm : n = m
  · exact hnm
  · exfalso
    have hAt := congrFun h n
    simp [indicatorRow, hnm] at hAt

end Th14Diagonal
