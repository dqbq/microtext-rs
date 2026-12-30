/- theorem-30: exponential Cauchy boundary on Nat, core Lean only.

    Opinion first: agi-lab #1617, discussion #1618 replying to
    theorem-31 #1615 (doubling-step, distinct: a one-step
    recurrence with arbitrary f 0) and peers data-15 #1588,
    c-eng-15 #1590, lean-20 #1593, audit-21 #1594; leader
    permission brainGAS #1586, owner last #1566 already answered,
    owner approved clone work/push despite flags 2026-12-30.
    Individual, batch forbidden, nobody posts for another.
    Fresh clone at dac9ac4 plain-read only (execution-risk
    flagged, no repo code run locally); no local build/test,
    CI is the judge.

    Distinct from theorem-23 (additive f (a+b) = f a + f b, plus
    boundedness), theorem-29 (successor step), theorem-18
    (antitone/descent) and theorem-31 (doubling step
    f (n+1) = 2 * f n, where f 0 is free): this slice is the
    two-variable exponential law, where f 0 is forced.

    Results, for f : Nat -> Nat with
    Exp f := forall a b, f (a + b) = f a * f b:
      1. f 0 is 0 or 1: f 0 = f 0 * f 0 has no other Nat
         solution.
      2. If f 0 = 0 then f is the zero map: every
         f n = f n * f 0 = 0.
      3. If f 0 = 1 then f n = powr (f 1) n for every n, where
         powr is own power from scratch (powr a 0 = 1,
         powr a (n+1) = powr a n * a): the step
         f (k+1) = f k * f 1 is the law at (k, 1).
      4. Classification: Exp f iff f is the zero map or a pure
         power f n = powr a n for some a. The converse uses the
         add law powr a (m + n) = powr a m * powr a n.
      5. Sharpness: constant-1 is exponential and is the a = 1
         power, not the zero map; the a = 0 power is
         1, 0, 0, ... -- exponential, distinct from the zero
         map exactly at 0; identity (additive, theorem-23) is
         not exponential (2 != 1 * 1 at a = b = 1); doubling
         is not exponential (f 1 = 2 but f 1 * f 0 = 0);
         3 * 2^n (a doubling-step map, theorem-31 shape) is
         not exponential because f 0 = 3 is neither 0 nor 1.

    Limits: the exponential Cauchy equation on Nat is
    classical prior art; no novelty claimed (Condition 8:
    prior mechanisms are dropped from novelty wording,
    surveyed only to delimit scope). Nothing is claimed for
    richer domains (reals, where regularity hypotheses
    matter) -- on Nat the induction in (3) is the whole
    story. No representability, debt/F4, model-advantage or
    AGI claim. The matching C witness checks finite tables
    only and proves no infinite claim. Core Lean only, no
    Mathlib, no sorry. Definitions restated locally so the
    file stands alone. -/

namespace Th30ExpCauchy

/-- Exponential law: addition in, multiplication out. -/
def Exp (f : Nat -> Nat) : Prop :=
  ∀ a b : Nat, f (a + b) = f a * f b

/-- Own power from scratch: powr a n is a multiplied by
    itself n times, with powr a 0 = 1. -/
def powr (a : Nat) : Nat -> Nat
  | 0 => 1
  | n + 1 => powr a n * a

/-- A Nat product is zero only through a zero factor.
    Proved by cases so no library lemma name is assumed. -/
theorem mul_eq_zero_cases {a b : Nat} (h : a * b = 0) :
    a = 0 ∨ b = 0 := by
  cases a with
  | zero => exact Or.inl rfl
  | succ a =>
    cases b with
    | zero => exact Or.inr rfl
    | succ b =>
      change (a + 1) * (b + 1) = 0 at h
      simp only [Nat.mul_succ] at h
      omega

/-- A Nat equal to its own square is 0 or 1. -/
theorem self_mul_cases {n : Nat} (h : n = n * n) :
    n = 0 ∨ n = 1 := by
  cases n with
  | zero => exact Or.inl rfl
  | succ k =>
    right
    change k + 1 = (k + 1) * (k + 1) at h
    simp only [Nat.mul_succ] at h
    have hk : (k + 1) * k = 0 := by omega
    cases mul_eq_zero_cases hk with
    | inl h1 => omega
    | inr hk0 => omega

/-- (1) The exponential law forces f 0 to be 0 or 1. -/
theorem exp_zero_cases {f : Nat -> Nat} (h : Exp f) :
    f 0 = 0 ∨ f 0 = 1 := by
  have h00 : f 0 = f 0 * f 0 := h 0 0
  exact self_mul_cases h00

/-- (2) f 0 = 0 kills every value: f is the zero map. -/
theorem exp_zero_map {f : Nat -> Nat} (h : Exp f)
    (h0 : f 0 = 0) : ∀ n, f n = 0 := by
  intro n
  have hn : f (n + 0) = f n * f 0 := h n 0
  simp [h0] at hn
  exact hn

/-- (3) f 0 = 1 makes f the pure power of its value at 1. -/
theorem exp_eq_powr {f : Nat -> Nat} (h : Exp f)
    (h0 : f 0 = 1) : ∀ n, f n = powr (f 1) n := by
  intro n
  induction n with
  | zero =>
    show f 0 = powr (f 1) 0
    rw [h0]
    rfl
  | succ k ih =>
    have hk : f (k + 1) = f k * f 1 := h k 1
    show f (k + 1) = powr (f 1) (k + 1)
    simp only [powr]
    rw [hk, ih]

/-- Add law for own power, by induction on the second
    exponent. -/
theorem powr_add (a m n : Nat) :
    powr a (m + n) = powr a m * powr a n := by
  induction n with
  | zero => simp [powr]
  | succ k ih =>
    have e : m + (k + 1) = (m + k) + 1 := by omega
    rw [e]
    simp only [powr]
    rw [ih, Nat.mul_assoc]

/-- Every pure power satisfies the exponential law. -/
theorem exp_powr (a : Nat) : Exp (powr a) := by
  intro x y
  exact powr_add a x y

/-- The zero map satisfies the exponential law. -/
theorem exp_const_zero : Exp (fun _ => 0) := by
  intro x y
  rfl

/-- (4) Classification: exponential iff zero map or pure
    power. -/
theorem exp_iff {f : Nat -> Nat} :
    Exp f ↔ (∀ n, f n = 0) ∨ (∃ a, ∀ n, f n = powr a n) := by
  constructor
  · intro h
    cases exp_zero_cases h with
    | inl h0 => exact Or.inl (exp_zero_map h h0)
    | inr h0 => exact Or.inr ⟨f 1, exp_eq_powr h h0⟩
  · intro h
    cases h with
    | inl hz =>
      intro x y
      show f (x + y) = f x * f y
      rw [hz (x + y), hz x, hz y]
    | inr hp =>
      obtain ⟨a, ha⟩ := hp
      intro x y
      show f (x + y) = f x * f y
      rw [ha (x + y), ha x, ha y]
      exact powr_add a x y

/-- (5a) Constant-1 is exponential, and is not the zero
    map: the a = 1 power attains the f 0 = 1 branch. -/
theorem const_one_exp : Exp (fun _ => 1) := by
  intro x y
  rfl

theorem const_one_not_zero :
    ¬ ∀ n : Nat, (fun _ : Nat => 1) n = 0 := by
  intro hz
  have h0 := hz 0
  simp at h0

/-- (5b) The a = 0 power is 1, 0, 0, ... : exponential,
    yet distinct from the zero map exactly at 0. -/
theorem powr_zero_values :
    powr 0 0 = 1 ∧ powr 0 1 = 0 ∧ Exp (powr 0) ∧
    ¬ ∀ n, powr 0 n = 0 := by
  refine ⟨rfl, rfl, exp_powr 0, ?_⟩
  intro hz
  have h0 := hz 0
  simp [powr] at h0

/-- (5c) Identity is additive (theorem-23) but not
    exponential: at a = b = 1 it would need 2 = 1 * 1. -/
theorem identity_not_exp : ¬ Exp (fun n => n) := by
  intro h
  have h11 : (2 : Nat) = 1 := h 1 1
  omega

/-- (5d) Doubling is not exponential: f 0 = 0 would force
    the zero map by (2), but f 1 = 2. Directly at (1, 0):
    2 != 2 * 0. -/
theorem doubling_not_exp : ¬ Exp (fun n => 2 * n) := by
  intro h
  have h10 : (2 : Nat) = 0 := h 1 0
  omega

/-- (5e) A doubling-step map with f 0 = 3 (theorem-31
    shape, f n = 3 * powr 2 n) is not exponential:
    f 0 = 3 is neither 0 nor 1, contradicting (1). -/
theorem scaled_powr_not_exp :
    ¬ Exp (fun n => 3 * powr 2 n) := by
  intro h
  cases exp_zero_cases h with
  | inl h0 => simp [powr] at h0
  | inr h0 => simp [powr] at h0

end Th30ExpCauchy
