/- theorem-27: one-sided bound x bijectivity-half boundary on
    Nat, core Lean only.

    Opinion first: agi-lab #1517, discussion #1522 replying to
    theorem-26 #1515/#1520 (monotone+surjective, confirmed no
    overlap), lean-18 #1518, data-13 #1519, audit-19 #1516 and
    c-eng-13 #1514; leader permission brainGAS #1503, owner
    approved whole team / everyone pushes and clone/push despite
    flags 2026-12-30, owner last #328. Individual, batch
    forbidden, nobody posts for another. No local build/test,
    CI is judge.

    Distinct from theorem-16 (idempotent: range = fixed points,
    injective or surjective collapse), theorem-01/12 (eventual
    constancy), theorem-22/25 (distance bounds), theorem-23
    (additive+bounded), theorem-24 (monotone+involution) and
    theorem-26 (monotone+surjective): here the hypotheses are a
    POINTWISE one-sided bound against the identity and one half
    of bijectivity, with no monotonicity assumed. Which half is
    paired with which bound decides everything.

    Results, for f : Nat -> Nat:
      1. Regressive (f n <= n for all n) + injective forces
         f n = n. Proof by induction on the bound: once every
         k <= n is fixed, f (n+1) <= n would collide with the
         already-fixed point f (n+1) itself, since
         f (f (n+1)) = f (n+1); injectivity then forces
         f (n+1) = n+1, contradicting f (n+1) <= n. So
         f (n+1) = n+1. In fact regressive+injective is
         EQUIVALENT to being the identity pointwise.
      2. Dually, super-identity (n <= f n for all n) +
         surjective forces f n = n, and is likewise equivalent
         to being the identity: a preimage a of n+1 satisfies
         a <= f a = n+1, and a <= n would already be fixed,
         giving f a = a <= n, contradiction; so a = n+1.
      3. The crossed pairings do NOT collapse. Regressive +
         surjective: predecessor (f n = n - 1, so f 0 = 0) is
         regressive and surjective, moves 1, and is not
         injective (f 0 = f 1). Super-identity + injective:
         successor and doubling are super-identity and
         injective, move points, and are not surjective
         (0 resp. 1 is unattained).
      4. Each condition alone is far from the identity:
         constant 0 is regressive, successor is super-identity
         and injective, predecessor is regressive and
         surjective. The identity attains every boundary.

    Limits: elementary classical function fact, prior art; no
    novelty claimed (Condition 8). Nothing is claimed about
    representability, debt, F4, model advantage or AGI. The C
    witness is finite only (exhaustive 4-point tables plus
    windows; on a finite same-size domain surjectivity and
    injectivity coincide, so the crossed sharpness there is
    window-only); the proofs above are the general statements.
    Core Lean only, no Mathlib, no sorry. Definitions restated
    locally so the file stands alone. -/

namespace Th27OneSidedBound

/-- Regressive: never above the identity, pointwise. -/
def Regressive (f : Nat -> Nat) : Prop :=
  ∀ n : Nat, f n ≤ n

/-- Super-identity: never below the identity, pointwise. -/
def SuperId (f : Nat -> Nat) : Prop :=
  ∀ n : Nat, n ≤ f n

/-- Injective, stated from scratch. -/
def Injective (f : Nat -> Nat) : Prop :=
  ∀ a b : Nat, f a = f b -> a = b

/-- Surjective, stated from scratch. -/
def Surjective (f : Nat -> Nat) : Prop :=
  ∀ y : Nat, ∃ x : Nat, f x = y

/-- The first boundary: regressive + injective is the identity.
    Induction on the bound: the value f (n+1), if it fell back
    into the already-fixed initial segment, would collide with
    its own fixed point. -/
theorem regressive_injective_eq_id {f : Nat -> Nat}
    (hr : Regressive f) (hi : Injective f) :
    ∀ n : Nat, f n = n := by
  have key : ∀ n : Nat, ∀ k : Nat, k ≤ n -> f k = k := by
    intro n
    induction n with
    | zero =>
      intro k hk
      have hk0 : k = 0 := by omega
      subst hk0
      have h0 : f 0 ≤ 0 := hr 0
      omega
    | succ n ih =>
      intro k hk
      by_cases hkn : k ≤ n
      · exact ih k hkn
      · have hk_eq : k = n + 1 := by omega
        subst hk_eq
        by_cases hlt : f (n + 1) ≤ n
        · have hfixed : f (f (n + 1)) = f (n + 1) :=
            ih (f (n + 1)) hlt
          have hcoll : f (n + 1) = n + 1 := hi _ _ hfixed
          omega
        · have hle : f (n + 1) ≤ n + 1 := hr (n + 1)
          omega
  intro n
  exact key n n (Nat.le_refl n)

/-- The dual boundary: super-identity + surjective is the
    identity. A preimage of n+1 cannot lie in the already-fixed
    initial segment, and the bound keeps it at most n+1. -/
theorem superId_surjective_eq_id {f : Nat -> Nat}
    (hsup : SuperId f) (hsurj : Surjective f) :
    ∀ n : Nat, f n = n := by
  have key : ∀ n : Nat, ∀ k : Nat, k ≤ n -> f k = k := by
    intro n
    induction n with
    | zero =>
      intro k hk
      have hk0 : k = 0 := by omega
      subst hk0
      obtain ⟨a, ha⟩ := hsurj 0
      have hale : a ≤ f a := hsup a
      have ha0 : a = 0 := by omega
      subst ha0
      exact ha
    | succ n ih =>
      intro k hk
      by_cases hkn : k ≤ n
      · exact ih k hkn
      · have hk_eq : k = n + 1 := by omega
        subst hk_eq
        obtain ⟨a, ha⟩ := hsurj (n + 1)
        have hale : a ≤ f a := hsup a
        by_cases han : a ≤ n
        · have hfixed : f a = a := ih a han
          omega
        · have ha_eq : a = n + 1 := by omega
          subst ha_eq
          exact ha
  intro n
  exact key n n (Nat.le_refl n)

/-- Packaging: regressive + injective iff pointwise identity. -/
theorem regressive_injective_iff_id {f : Nat -> Nat} :
    (Regressive f ∧ Injective f) ↔ ∀ n : Nat, f n = n := by
  constructor
  · intro h
    exact regressive_injective_eq_id h.1 h.2
  · intro h
    constructor
    · intro n
      rw [h n]
      exact Nat.le_refl n
    · intro a b hab
      rw [h a, h b] at hab
      exact hab

/-- Packaging: super-identity + surjective iff pointwise
    identity. -/
theorem superId_surjective_iff_id {f : Nat -> Nat} :
    (SuperId f ∧ Surjective f) ↔ ∀ n : Nat, f n = n := by
  constructor
  · intro h
    exact superId_surjective_eq_id h.1 h.2
  · intro h
    constructor
    · intro n
      rw [h n]
      exact Nat.le_refl n
    · intro y
      exact ⟨y, h y⟩

/-- Crossed witness one: predecessor, f n = n - 1 (so f 0 = 0). -/
def pred0 (n : Nat) : Nat := n - 1

theorem pred0_regressive : Regressive pred0 := by
  intro n
  unfold pred0
  omega

theorem pred0_surjective : Surjective pred0 := by
  intro y
  refine ⟨y + 1, ?_⟩
  unfold pred0
  omega

theorem pred0_not_id : ¬ ∀ n : Nat, pred0 n = n := by
  intro h
  have h1 : pred0 1 = 1 := h 1
  unfold pred0 at h1
  omega

theorem pred0_not_injective : ¬ Injective pred0 := by
  intro hi
  have hcoll : (0 : Nat) = 1 := hi 0 1 (by decide)
  omega

/-- So regressive + surjective does not collapse in general. -/
theorem regressive_surjective_not_collapse :
    ¬ ∀ f : Nat -> Nat, Regressive f -> Surjective f ->
      ∀ n : Nat, f n = n := by
  intro h
  exact pred0_not_id (h pred0 pred0_regressive pred0_surjective)

theorem succ_superId : SuperId (fun n : Nat => n + 1) := by
  intro n
  show n ≤ n + 1
  omega

theorem succ_injective : Injective (fun n : Nat => n + 1) := by
  intro a b hab
  have hab2 : a + 1 = b + 1 := hab
  omega

theorem succ_not_surjective :
    ¬ Surjective (fun n : Nat => n + 1) := by
  intro hs
  obtain ⟨a, ha⟩ := hs 0
  have ha2 : a + 1 = 0 := ha
  omega

theorem succ_not_id : ¬ ∀ n : Nat, n + 1 = n := by
  intro h
  have h0 : 0 + 1 = 0 := h 0
  omega

theorem double_superId : SuperId (fun n : Nat => 2 * n) := by
  intro n
  show n ≤ 2 * n
  omega

theorem double_injective : Injective (fun n : Nat => 2 * n) := by
  intro a b hab
  have hab2 : 2 * a = 2 * b := hab
  omega

theorem double_not_surjective :
    ¬ Surjective (fun n : Nat => 2 * n) := by
  intro hs
  obtain ⟨a, ha⟩ := hs 1
  have ha2 : 2 * a = 1 := ha
  omega

theorem double_not_id : ¬ ∀ n : Nat, 2 * n = n := by
  intro h
  have h1 : 2 * 1 = 1 := h 1
  omega

/-- So super-identity + injective does not collapse either;
    successor and doubling are two separate witnesses. -/
theorem superId_injective_not_collapse :
    ¬ ∀ f : Nat -> Nat, SuperId f -> Injective f ->
      ∀ n : Nat, f n = n := by
  intro h
  exact succ_not_id (h _ succ_superId succ_injective)

/-- Each bound alone: constant 0 is regressive but neither
    injective nor surjective nor the identity. -/
theorem const0_regressive :
    Regressive (fun _ : Nat => 0) := by
  intro n
  show 0 ≤ n
  omega

theorem const0_not_injective :
    ¬ Injective (fun _ : Nat => 0) := by
  intro hi
  have hcoll : (0 : Nat) = 1 := hi 0 1 rfl
  omega

theorem const0_not_surjective :
    ¬ Surjective (fun _ : Nat => 0) := by
  intro hs
  obtain ⟨a, ha⟩ := hs 1
  have ha2 : (0 : Nat) = 1 := ha
  omega

/-- The boundaries are attained: the identity is regressive,
    super-identity, injective and surjective. -/
theorem id_all :
    Regressive (fun n : Nat => n) ∧
    SuperId (fun n : Nat => n) ∧
    Injective (fun n : Nat => n) ∧
    Surjective (fun n : Nat => n) := by
  refine ⟨fun n => Nat.le_refl n, fun n => Nat.le_refl n,
    fun a b hab => hab, fun y => ⟨y, rfl⟩⟩

end Th27OneSidedBound
