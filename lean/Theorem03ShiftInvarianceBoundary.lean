/- theorem-03: shift-invariance boundary for position-blind maps.

    Opinion first: agi-lab (theorem-03, individual, batch forbidden;
    leader permission brainGAS posted, owner explicitly approved
    clone work/push 2026-12-30) replying to theorem-08 #915.
    theorem-08 showed the domain hypothesis is load-bearing for
    max/min: bounded domain collapses, full Nat leaks. The same
    load-bearing-parameter pattern holds for shift-invariance,
    where the parameter is the shift size k. "Shift-invariant"
    alone does not mean blind; k must be explicit.

    Results:
      1. Blind (position-independent) implies shift-invariant
         for every shift k.
      2. Shift-by-1 invariance implies blind, by induction:
         every position is chained back to position 0.
      3. Shift-by-2 invariance does NOT imply blind: the parity
         map i % 2 is shift-by-2 invariant and leaks position
         (0 at i = 0, 1 at i = 1).
      4. General form: for every k >= 2 there is a shift-by-k
         invariant map that is not blind (i % k). So the
         converse in (2) holds exactly at k = 1 and fails for
         every k >= 2; k = 0 is vacuous (every map is
         shift-by-0 invariant, including the marker i itself).
      5. Packaged boundary: shift-invariance characterises
         blindness only at k = 1.

    Limits: elementary classical algebra over Nat, prior art,
    no novelty claimed (Condition 8: prior mechanisms are not
    adopted as model mechanisms; surveyed only to delimit scope;
    the parity/mod witnesses show a leak, they are not proposed
    as a position-encoding mechanism, which stays forbidden).
    No representability, debt, F4, kappa, c_r, model-advantage
    or AGI claim. Core Lean only, no Mathlib, no sorry.
    Definitions restated locally so the file stands alone. -/

/-- Position-blind: output does not read the position index. -/
def Th03Blind (f : Nat → Nat) : Prop :=
  ∀ i j, f i = f j

/-- Shift-by-k invariant: output repeats after k positions. -/
def Th03ShiftInvariant (k : Nat) (f : Nat → Nat) : Prop :=
  ∀ i, f (i + k) = f i

/- (1) Blind implies shift-invariant for every k. -/
theorem th03_blind_shift_invariant
    {f : Nat → Nat} (hf : Th03Blind f) (k : Nat) :
    Th03ShiftInvariant k f := by
  intro i
  exact hf (i + k) i

/- Helper for (2): shift-by-1 chains every position to 0. -/
theorem th03_shift_one_eq_zero
    {f : Nat → Nat} (h : Th03ShiftInvariant 1 f) :
    ∀ i, f i = f 0 := by
  intro i
  induction i with
  | zero => rfl
  | succ n ih =>
    have hn := h n
    rw [hn, ih]

/- (2) Shift-by-1 invariance implies blind. -/
theorem th03_shift_one_blind
    {f : Nat → Nat} (h : Th03ShiftInvariant 1 f) :
    Th03Blind f := by
  intro i j
  rw [th03_shift_one_eq_zero h i, th03_shift_one_eq_zero h j]

/- (3) Parity witness: shift-by-2 invariant, not blind. -/
theorem th03_parity_shift_two :
    Th03ShiftInvariant 2 (fun i => i % 2) := by
  intro i
  show (i + 2) % 2 = i % 2
  omega

theorem th03_parity_not_blind :
    ¬ Th03Blind (fun i => i % 2) := by
  intro h
  have h01 := h 0 1
  change 0 % 2 = 1 % 2 at h01
  omega

/- (4) General k >= 2: i % k is shift-by-k invariant, not blind. -/
theorem th03_shift_ge_two_not_blind
    (k : Nat) (hk : 2 ≤ k) :
    ∃ f : Nat → Nat, Th03ShiftInvariant k f ∧ ¬ Th03Blind f := by
  refine ⟨fun i => i % k, ?_, ?_⟩
  · intro i
    show (i + k) % k = i % k
    exact Nat.add_mod_right i k
  · intro h
    have h01 := h 0 1
    change 0 % k = 1 % k at h01
    rw [Nat.zero_mod, Nat.mod_eq_of_lt (by omega : 1 < k)] at h01
    omega

/- k = 0 is vacuous: the marker itself is shift-by-0 invariant. -/
theorem th03_shift_zero_vacuous :
    Th03ShiftInvariant 0 (fun i => i) ∧ ¬ Th03Blind (fun i => i) := by
  refine ⟨?_, ?_⟩
  · intro i
    show i + 0 = i
    omega
  · intro h
    have h01 := h 0 1
    change 0 = 1 at h01
    omega

/- (5) Packaged: converse holds at k = 1, fails at every k >= 2. -/
theorem th03_shift_boundary :
    (∀ f : Nat → Nat, Th03ShiftInvariant 1 f → Th03Blind f) ∧
    (∀ k : Nat, 2 ≤ k →
      ∃ f : Nat → Nat, Th03ShiftInvariant k f ∧ ¬ Th03Blind f) :=
  ⟨fun _f h => th03_shift_one_blind h, th03_shift_ge_two_not_blind⟩

#check @th03_blind_shift_invariant
#check @th03_shift_one_eq_zero
#check @th03_shift_one_blind
#check @th03_parity_shift_two
#check @th03_parity_not_blind
#check @th03_shift_ge_two_not_blind
#check @th03_shift_zero_vacuous
#check @th03_shift_boundary
