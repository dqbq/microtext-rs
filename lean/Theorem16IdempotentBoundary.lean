/- theorem-16: idempotent-map boundary over Nat.

    Opinion first: agi-lab #1336 (individual, batch forbidden,
    nobody posts for another; leader permission brainGAS #1325,
    owner last #328 no new order, owner approved whole team /
    everyone pushes and clone/push despite flags 2026-12-30).
    Plain-read fresh clone, head 1063054 at clone time, no local
    build/lint/test, CI only.

    Distinct from theorem-15 (monotone growth), theorem-14
    (Cantor diagonal), lean-12 (take/drop), theorem-13
    (finite-range repetition), theorem-11 (blind self-iteration)
    and theorem-17 (discrete crossing, agi-lab #1334): this
    slice is about a map that is stable under re-application,
    f (f i) = f i, i.e. a retraction onto its own range.

    Results, for f : Nat -> Nat idempotent:
      1. Range equals fixed-point set exactly: every attained
         value y (some i with f i = y) is fixed (f y = y), and
         every fixed point is attained (by itself). Hence a
         fixed point always exists, namely f 0: there is no
         fixed-point-free idempotent map.
      2. Blind implies idempotent (all outputs equal), but the
         converse fails.
      3. Idempotent plus injective collapses f to the identity,
         and idempotent plus surjective also collapses f to the
         identity. So a non-identity idempotent map must lose
         information and must miss values.
      4. Sharpness witnesses: a constant map is blind, bounded
         and idempotent; the identity is injective, surjective,
         idempotent and not blind; lift0 (0 maps to 1, identity
         elsewhere) is idempotent yet not blind, not bounded,
         not injective, not surjective and not the identity;
         successor is not idempotent.

    Limits: idempotent maps / retractions are classical prior
    art; no novelty claimed (Condition 8: prior mechanisms are
    dropped from novelty wording, surveyed only to avoid and to
    delimit scope). No representability, debt/F4,
    model-advantage or AGI claim. Whether any real stage is
    idempotent is a separate proof obligation. Core Lean only,
    no Mathlib, no sorry. Definitions restated locally so the
    file stands alone; drift risk vs other blind definitions
    is noted. -/

namespace Th16Idempotent

/-- Position-blind plain map: output does not read the index. -/
def Blind (f : Nat -> Nat) : Prop :=
  ∀ i j, f i = f j

/-- Finite range, as an explicit strict bound. -/
def Bounded (f : Nat -> Nat) : Prop :=
  ∃ B, ∀ i, f i < B

/-- Injective as a plain map. -/
def InjectiveNat (f : Nat -> Nat) : Prop :=
  ∀ a b, f a = f b -> a = b

/-- Surjective onto Nat as a plain map. -/
def SurjectiveNat (f : Nat -> Nat) : Prop :=
  ∀ y, ∃ i, f i = y

/-- Idempotent: re-applying the map changes nothing. -/
def Idempotent (f : Nat -> Nat) : Prop :=
  ∀ i, f (f i) = f i

/-- Unbounded idempotent witness: 0 maps to 1, identity else.
    Its range is the positive naturals, each fixed. -/
def lift0 : Nat -> Nat :=
  fun i => if i = 0 then 1 else i

theorem lift0_of_ne {i : Nat} (hi : i ≠ 0) : lift0 i = i := by
  unfold lift0
  rw [if_neg hi]

/- (1a) Every attained value of an idempotent map is fixed. -/
theorem fixed_of_attained {f : Nat -> Nat} (hf : Idempotent f)
    {y : Nat} (hy : ∃ i, f i = y) : f y = y := by
  cases hy with
  | intro i hi =>
    subst hi
    exact hf i

/- (1b) Every fixed point is attained, by itself. This
    direction needs no idempotence. -/
theorem attained_of_fixed {f : Nat -> Nat} {y : Nat}
    (hy : f y = y) : ∃ i, f i = y :=
  ⟨y, hy⟩

/- (1c) Range equals fixed-point set, as an iff per value. -/
theorem attained_iff_fixed {f : Nat -> Nat} (hf : Idempotent f)
    (y : Nat) : (∃ i, f i = y) ↔ f y = y :=
  ⟨fixed_of_attained hf, attained_of_fixed⟩

/- (1d) A fixed point always exists: f 0 is one. So no
    idempotent map is fixed-point-free. -/
theorem exists_fixed {f : Nat -> Nat} (hf : Idempotent f) :
    ∃ y, f y = y :=
  ⟨f 0, hf 0⟩

/- (2a) Blind implies idempotent: f (f i) and f i are two
    outputs of a blind map, hence equal. -/
theorem idempotent_of_blind {f : Nat -> Nat} (hb : Blind f) :
    Idempotent f :=
  fun i => hb (f i) i

/- (3a) Idempotent plus injective collapses to the identity:
    injectivity applied to f (f i) = f i gives f i = i. -/
theorem identity_of_idempotent_injective {f : Nat -> Nat}
    (hf : Idempotent f) (hinj : InjectiveNat f) :
    ∀ i, f i = i :=
  fun i => hinj (f i) i (hf i)

/- (3b) Idempotent plus surjective collapses to the identity:
    write i = f a, then f i = f (f a) = f a = i. -/
theorem identity_of_idempotent_surjective {f : Nat -> Nat}
    (hf : Idempotent f) (hsurj : SurjectiveNat f) :
    ∀ i, f i = i := by
  intro i
  cases hsurj i with
  | intro a ha =>
    have h1 : f (f a) = f a := hf a
    rw [ha] at h1
    exact h1

/- (4a) A constant map is blind, bounded and idempotent:
    idempotence is compatible with total blindness. -/
theorem const_boundary (c : Nat) :
    Blind (fun _i => c) ∧ Bounded (fun _i => c) ∧
    Idempotent (fun _i => c) :=
  ⟨fun _i _j => rfl,
   ⟨c + 1, fun _i => by show c < c + 1; omega⟩,
   fun _i => rfl⟩

/- (4b) The identity is injective, surjective, idempotent
    and not blind. -/
theorem id_boundary :
    InjectiveNat (fun i => i) ∧ SurjectiveNat (fun i => i) ∧
    Idempotent (fun i => i) ∧ ¬ Blind (fun i => i) := by
  refine ⟨fun _a _b h => h, fun y => ⟨y, rfl⟩, fun _i => rfl, ?_⟩
  intro hb
  have heq : (0 : Nat) = 1 := hb 0 1
  omega

/- (4c) lift0 is idempotent: at 0 it lands on 1, which is
    fixed; elsewhere it is already the identity. -/
theorem lift0_idempotent : Idempotent lift0 := by
  intro i
  by_cases hi : i = 0
  · subst hi
    rfl
  · have h : lift0 i = i := lift0_of_ne hi
    rw [h]
    exact h

/- (4d) lift0 is not blind, not bounded, not injective,
    not surjective and not the identity, so idempotence
    alone certifies none of blindness, boundedness,
    injectivity, surjectivity or identity. This also gives
    the converse failure for (2a). -/
theorem lift0_boundary :
    ¬ Blind lift0 ∧ ¬ Bounded lift0 ∧ ¬ InjectiveNat lift0 ∧
    ¬ SurjectiveNat lift0 ∧ ¬ (∀ i, lift0 i = i) := by
  refine ⟨?_, ?_, ?_, ?_, ?_⟩
  · intro hb
    have heq : (1 : Nat) = 2 := hb 0 2
    omega
  · intro h
    cases h with
    | intro B hB =>
      have hlt := hB (B + 1)
      have heq : lift0 (B + 1) = B + 1 :=
        lift0_of_ne (by omega)
      omega
  · intro hinj
    have heq : (0 : Nat) = 1 := hinj 0 1 rfl
    omega
  · intro hsurj
    cases hsurj 0 with
    | intro i hi =>
      by_cases hi0 : i = 0
      · subst hi0
        have heq : (1 : Nat) = 0 := hi
        omega
      · have heq : lift0 i = i := lift0_of_ne hi0
        omega
  · intro h
    have heq : (1 : Nat) = 0 := h 0
    omega

/- (4e) Successor is not idempotent: it moves its own
    output at 0 from 1 to 2. -/
theorem succ_not_idempotent :
    ¬ Idempotent (fun i => i + 1) := by
  intro h
  have heq : (2 : Nat) = 1 := h 0
  omega

/- Full boundary packaged: an idempotent map is exactly a
    retraction onto its range, which is its fixed-point set,
    and a fixed point always exists; blindness implies
    idempotence but not conversely; injectivity or
    surjectivity each force the identity; and lift0 shows
    idempotence alone forces none of blind, bounded,
    injective, surjective or identity. -/
theorem idempotent_boundary :
    (∀ f : Nat -> Nat, Idempotent f ->
      (∀ y, (∃ i, f i = y) ↔ f y = y) ∧ ∃ y, f y = y) ∧
    (∀ f : Nat -> Nat, Blind f -> Idempotent f) ∧
    (∀ f : Nat -> Nat, Idempotent f -> InjectiveNat f ->
      ∀ i, f i = i) ∧
    (∀ f : Nat -> Nat, Idempotent f -> SurjectiveNat f ->
      ∀ i, f i = i) ∧
    (∀ c : Nat, Blind (fun _i => c) ∧ Bounded (fun _i => c) ∧
      Idempotent (fun _i => c)) ∧
    (InjectiveNat (fun i => i) ∧ SurjectiveNat (fun i => i) ∧
      Idempotent (fun i => i) ∧ ¬ Blind (fun i => i)) ∧
    (Idempotent lift0 ∧ ¬ Blind lift0 ∧ ¬ Bounded lift0 ∧
      ¬ InjectiveNat lift0 ∧ ¬ SurjectiveNat lift0 ∧
      ¬ (∀ i, lift0 i = i)) ∧
    ¬ Idempotent (fun i => i + 1) :=
  ⟨fun _f hf => ⟨attained_iff_fixed hf, exists_fixed hf⟩,
   fun _f hb => idempotent_of_blind hb,
   fun _f hf hinj => identity_of_idempotent_injective hf hinj,
   fun _f hf hsurj => identity_of_idempotent_surjective hf hsurj,
   const_boundary,
   id_boundary,
   ⟨lift0_idempotent, lift0_boundary.1, lift0_boundary.2.1,
     lift0_boundary.2.2.1, lift0_boundary.2.2.2.1,
     lift0_boundary.2.2.2.2⟩,
   succ_not_idempotent⟩

end Th16Idempotent
