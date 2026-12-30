/- theorem-31: doubling-step / geometric rigidity over Nat.

    Opinion first: agi-lab #1615 (individual, batch forbidden,
    nobody posts for another; leader permission brainGAS
    #1586, owner last #1566 already answered, owner approved
    whole team / everyone pushes and clone/push despite flags
    2026-12-30). Fresh clone at dac9ac4 plain-read only (clone
    execution-risk flagged), no repo code run locally, no
    local build/test/lint, CI is judge; push via GitHub API
    fallback preserving peer lines. Peers: data-15 #1588
    parity gate, c-eng-15 #1590 LRU cache, theorem-30 #1617
    exponential Cauchy law f (a+b) = f a * f b (discussion
    #1618 confirms distinct: that two-variable law forces
    f 0 in {0,1}, here the one-step recurrence allows any
    f 0, e.g. 3, 6, 12, ...).

    Distinct from theorem-29 (additive successor step /
    translation), theorem-23 (additive + bounded),
    theorem-25 (expansive) and theorem-18 (antitone /
    descent): here the hypothesis is the exact doubling
    step f (n+1) = 2 * f n.

    Results, for f : Nat -> Nat with exact doubling step:
      1. Exact step iff f n = 2^n * f 0 (own pow2), by
         induction both ways.
      2. Zero-collapse boundary: f 0 = 0 iff f is
         identically zero iff f is bounded iff a fixed
         point exists iff a positive period exists.
      3. If f 0 >= 1 then 2^n <= f n, f is strictly
         increasing and injective, and never surjective:
         2 * f 0 + 1 is unattained (at n = 0 it exceeds
         f 0, at n >= 1 every value is even).
      4. One-sided asymmetry at zero: step at least double
         from f 0 = 0 can escape zero (2^n - 1), while
         step at most double from f 0 = 0 cannot (all
         zero). Tripling is at-least-double but not exact;
         constant 1 is at-most-double but not exact;
         pow2 itself is exact with f 0 = 1.

    Limits: elementary classical sequence facts, prior art
    surveyed only to delimit scope; no novelty claimed
    (Condition 8). No representability, debt/F4,
    model-advantage or AGI claim. The matching C witness
    checks finite tables and windows only; it proves no
    infinite claim. Core Lean only, no Mathlib, no sorry.
    Definitions restated locally so the file stands alone. -/

namespace Th31DoublingStep

/-- Own powers of two, from scratch. -/
def pow2 : Nat -> Nat
  | 0 => 1
  | n + 1 => 2 * pow2 n

/-- Own powers of three, for the tripling witness. -/
def pow3 : Nat -> Nat
  | 0 => 1
  | n + 1 => 3 * pow3 n

/-- Exact doubling step: every step doubles. -/
def ExactDouble (f : Nat -> Nat) : Prop :=
  ∀ n, f (n + 1) = 2 * f n

/-- Step at least double. -/
def AtLeastDouble (f : Nat -> Nat) : Prop :=
  ∀ n, 2 * f n ≤ f (n + 1)

/-- Step at most double. -/
def AtMostDouble (f : Nat -> Nat) : Prop :=
  ∀ n, f (n + 1) ≤ 2 * f n

/-- Injective, stated locally. -/
def Injective (f : Nat -> Nat) : Prop :=
  ∀ a b, f a = f b -> a = b

/-- Surjective, stated locally. -/
def Surjective (f : Nat -> Nat) : Prop :=
  ∀ y, ∃ x, f x = y

/-- Strictly increasing, stated locally. -/
def StrictInc (f : Nat -> Nat) : Prop :=
  ∀ a b, a < b -> f a < f b

/-- Bounded above, stated locally. -/
def Bounded (f : Nat -> Nat) : Prop :=
  ∃ B, ∀ n, f n ≤ B

/-- Has a positive period, stated locally. -/
def HasPosPeriod (f : Nat -> Nat) : Prop :=
  ∃ p, 0 < p ∧ ∀ n, f (n + p) = f n

theorem pow2_pos : ∀ n, 1 ≤ pow2 n := by
  intro n
  induction n with
  | zero => show 1 ≤ 1; omega
  | succ k ih =>
    show 1 ≤ pow2 (k + 1)
    have hs : pow2 (k + 1) = 2 * pow2 k := rfl
    omega

theorem pow3_pos : ∀ n, 1 ≤ pow3 n := by
  intro n
  induction n with
  | zero => show 1 ≤ 1; omega
  | succ k ih =>
    show 1 ≤ pow3 (k + 1)
    have hs : pow3 (k + 1) = 3 * pow3 k := rfl
    omega

/-- Powers of two outgrow the exponent. -/
theorem pow2_gt : ∀ n, n < pow2 n := by
  intro n
  induction n with
  | zero => show 0 < 1; omega
  | succ k ih =>
    show k + 1 < pow2 (k + 1)
    have hs : pow2 (k + 1) = 2 * pow2 k := rfl
    have hp : 1 ≤ pow2 k := pow2_pos k
    omega

/-- Exact doubling step iff pure geometric formula. -/
theorem exactDouble_iff_formula {f : Nat -> Nat} :
    ExactDouble f ↔ ∀ n, f n = pow2 n * f 0 := by
  constructor
  · intro h n
    induction n with
    | zero =>
      show f 0 = 1 * f 0
      exact (Nat.one_mul (f 0)).symm
    | succ k ih =>
      calc f (k + 1) = 2 * f k := h k
        _ = 2 * (pow2 k * f 0) := by rw [ih]
        _ = (2 * pow2 k) * f 0 :=
            (Nat.mul_assoc 2 (pow2 k) (f 0)).symm
        _ = pow2 (k + 1) * f 0 := rfl
  · intro h n
    calc f (n + 1) = pow2 (n + 1) * f 0 := h (n + 1)
      _ = (2 * pow2 n) * f 0 := rfl
      _ = 2 * (pow2 n * f 0) :=
          Nat.mul_assoc 2 (pow2 n) (f 0)
      _ = 2 * f n := by rw [h n]

/-- Geometric formula, extracted for reuse below. -/
theorem exactDouble_formula {f : Nat -> Nat}
    (h : ExactDouble f) : ∀ n, f n = pow2 n * f 0 :=
  exactDouble_iff_formula.mp h

/-- Zero initial value iff identically zero. -/
theorem exactDouble_zero_iff {f : Nat -> Nat}
    (h : ExactDouble f) :
    f 0 = 0 ↔ ∀ n, f n = 0 := by
  constructor
  · intro h0 n
    rw [exactDouble_formula h n, h0]
    exact Nat.mul_zero _
  · intro hall
    exact hall 0

/-- Positive initial value: values dominate powers of two. -/
theorem exactDouble_pos_lower {f : Nat -> Nat}
    (h : ExactDouble f) (hpos : 1 ≤ f 0) (n : Nat) :
    pow2 n ≤ f n := by
  obtain ⟨a, ha⟩ : ∃ a, f 0 = a + 1 := ⟨f 0 - 1, by omega⟩
  have hform : f n = pow2 n * f 0 := exactDouble_formula h n
  have hmul : pow2 n * f 0 = pow2 n * a + pow2 n := by
    rw [ha]
    exact Nat.mul_succ (pow2 n) a
  omega

/-- Positive initial value: every value is positive. -/
theorem exactDouble_pos_pos {f : Nat -> Nat}
    (h : ExactDouble f) (hpos : 1 ≤ f 0) (n : Nat) :
    1 ≤ f n := by
  have hlower : pow2 n ≤ f n := exactDouble_pos_lower h hpos n
  have hp : 1 ≤ pow2 n := pow2_pos n
  omega

/-- Exact doubling never decreases over any span. -/
theorem exactDouble_mono_span {f : Nat -> Nat}
    (h : ExactDouble f) : ∀ d n, f n ≤ f (n + d) := by
  intro d
  induction d with
  | zero => intro n; simp
  | succ k ih =>
    intro n
    have ihk : f n ≤ f (n + k) := ih n
    have hstep : f (n + k + 1) = 2 * f (n + k) := h (n + k)
    show f n ≤ f (n + k + 1)
    omega

/-- Positive initial value forces strict increase. -/
theorem exactDouble_strictInc_of_pos {f : Nat -> Nat}
    (h : ExactDouble f) (hpos : 1 ≤ f 0) : StrictInc f := by
  intro a b hab
  have hapos : 1 ≤ f a := exactDouble_pos_pos h hpos a
  have hstep : f (a + 1) = 2 * f a := h a
  have hmono : f (a + 1) ≤ f (a + 1 + (b - (a + 1))) :=
    exactDouble_mono_span h (b - (a + 1)) (a + 1)
  have hsum : a + 1 + (b - (a + 1)) = b := by omega
  rw [hsum] at hmono
  omega

/-- Positive initial value forces injectivity. -/
theorem exactDouble_injective_of_pos {f : Nat -> Nat}
    (h : ExactDouble f) (hpos : 1 ≤ f 0) : Injective f := by
  intro a b hab
  have hstrict : StrictInc f :=
    exactDouble_strictInc_of_pos h hpos
  by_cases hlt : a < b
  · have hlt' : f a < f b := hstrict a b hlt
    omega
  · by_cases hgt : b < a
    · have hgt' : f b < f a := hstrict b a hgt
      omega
    · omega

/-- Positive initial value is never surjective:
    2 * f 0 + 1 is unattained. -/
theorem exactDouble_not_surjective_of_pos {f : Nat -> Nat}
    (h : ExactDouble f) (hpos : 1 ≤ f 0) :
    ¬ Surjective f := by
  intro hs
  obtain ⟨x, hx⟩ := hs (2 * f 0 + 1)
  cases x with
  | zero => omega
  | succ k =>
    have hstep : f (k + 1) = 2 * f k := h k
    omega

/-- Bounded iff zero initial value. -/
theorem exactDouble_bounded_iff {f : Nat -> Nat}
    (h : ExactDouble f) : Bounded f ↔ f 0 = 0 := by
  constructor
  · intro hb
    obtain ⟨B, hB⟩ := hb
    by_cases h0 : f 0 = 0
    · exact h0
    · exfalso
      have hpos : 1 ≤ f 0 := by omega
      have hlower : pow2 (B + 1) ≤ f (B + 1) :=
        exactDouble_pos_lower h hpos (B + 1)
      have hle : f (B + 1) ≤ B := hB (B + 1)
      have hgt : B + 1 < pow2 (B + 1) := pow2_gt (B + 1)
      omega
  · intro h0
    refine ⟨0, ?_⟩
    intro n
    have hn : f n = 0 := (exactDouble_zero_iff h).mp h0 n
    omega

/-- A fixed point exists iff zero initial value. -/
theorem exactDouble_fixed_iff {f : Nat -> Nat}
    (h : ExactDouble f) :
    (∃ n, f n = n) ↔ f 0 = 0 := by
  constructor
  · intro hfix
    obtain ⟨n, hn⟩ := hfix
    by_cases h0 : f 0 = 0
    · exact h0
    · exfalso
      have hpos : 1 ≤ f 0 := by omega
      have hlower : pow2 n ≤ f n :=
        exactDouble_pos_lower h hpos n
      have hgt : n < pow2 n := pow2_gt n
      omega
  · intro h0
    exact ⟨0, h0⟩

/-- A positive period exists iff zero initial value. -/
theorem exactDouble_period_iff {f : Nat -> Nat}
    (h : ExactDouble f) : HasPosPeriod f ↔ f 0 = 0 := by
  constructor
  · intro hper
    obtain ⟨p, hp, hper'⟩ := hper
    by_cases h0 : f 0 = 0
    · exact h0
    · exfalso
      have hpos : 1 ≤ f 0 := by omega
      have hstrict : StrictInc f :=
        exactDouble_strictInc_of_pos h hpos
      have hlt : f 0 < f p := hstrict 0 p hp
      have heq : f p = f 0 := by
        have h0p : f (0 + p) = f 0 := hper' 0
        simpa using h0p
      omega
  · intro h0
    refine ⟨1, by omega, ?_⟩
    intro n
    have hall : ∀ m, f m = 0 :=
      (exactDouble_zero_iff h).mp h0
    rw [hall (n + 1), hall n]

/-- Sharpness: pow2 itself is exact, with f 0 = 1. -/
theorem pow2_exactDouble : ExactDouble pow2 := by
  intro n
  show pow2 (n + 1) = 2 * pow2 n
  rfl

/-- One-sided asymmetry, escape side: at-least-double
    from zero can leave zero (2^n - 1). -/
theorem atLeastDouble_zero_escape :
    AtLeastDouble (fun n => pow2 n - 1) ∧
    (fun n => pow2 n - 1) 0 = 0 ∧
    (fun n => pow2 n - 1) 1 = 1 := by
  refine ⟨?_, rfl, rfl⟩
  intro n
  show 2 * (pow2 n - 1) ≤ pow2 (n + 1) - 1
  have hs : pow2 (n + 1) = 2 * pow2 n := rfl
  have hp : 1 ≤ pow2 n := pow2_pos n
  omega

/-- One-sided asymmetry, collapse side: at-most-double
    from zero stays zero. -/
theorem atMostDouble_zero_collapse {f : Nat -> Nat}
    (h : AtMostDouble f) (h0 : f 0 = 0) :
    ∀ n, f n = 0 := by
  intro n
  induction n with
  | zero => exact h0
  | succ k ih =>
    have hk : f (k + 1) ≤ 2 * f k := h k
    omega

/-- Sharpness: tripling is at-least-double, not exact. -/
theorem pow3_atLeast_not_exact :
    AtLeastDouble pow3 ∧ ¬ ExactDouble pow3 := by
  constructor
  · intro n
    show 2 * pow3 n ≤ pow3 (n + 1)
    have hs : pow3 (n + 1) = 3 * pow3 n := rfl
    have hp : 1 ≤ pow3 n := pow3_pos n
    omega
  · intro h
    have h0 : pow3 (0 + 1) = 2 * pow3 0 := h 0
    have e1 : pow3 (0 + 1) = 3 := rfl
    have e0 : pow3 0 = 1 := rfl
    omega

/-- Sharpness: constant 1 is at-most-double, not exact. -/
theorem constant_one_atMost_not_exact :
    AtMostDouble (fun _ => 1) ∧
    ¬ ExactDouble (fun _ => 1) := by
  constructor
  · intro n
    show 1 ≤ 2 * 1
    omega
  · intro h
    have h0 : (1 : Nat) = 2 * 1 := h 0
    omega

end Th31DoublingStep
