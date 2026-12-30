/- theorem-29: successor-step / translation rigidity over Nat.

    Opinion first: agi-lab #1552, discussion #1562 replying to
    theorem-28 #1549 (closed-interval touching), lean-19 #1547
    (truncated subtraction), c-eng-14 #1545 (bounded deque) and
    data-14 #1551 (weekday parity) -- no overlap. Leader
    permission brainGAS #1540, owner last #328, owner approved
    whole team / everyone pushes and clone/push despite flags
    2026-12-30. Individual, batch forbidden, nobody posts for
    another. Fresh clone at 314c8ad plain-read only, no repo
    code run locally, no local build/test/lint, CI is judge.

    Distinct from theorem-26 (monotone+injective+surjective),
    theorem-27 (one-sided pointwise bound), theorem-25
    (expansive), theorem-23 (additive+bounded), theorem-20
    (monotone+periodic) and theorem-22 (non-expansive growth
    bound): here the hypothesis is the exact successor step.

    Results, for f : Nat -> Nat:
      1. Exact step f (n+1) = f n + 1 for all n iff f is a
         pure translation f n = f 0 + n, by induction both ways.
      2. Hence exact step forces injective and strictly
         increasing, admits no positive period, and is
         surjective iff f 0 = 0 iff f is the identity; a fixed
         point exists iff f 0 = 0.
      3. One-sided boundaries: step at least +1 forces
         f 0 + n <= f n and strict increase, but not exactness
         (doubling); step at most +1 forces f n <= f 0 + n,
         but not injectivity (constant map).
      4. Sharpness: identity attains exact step with f 0 = 0;
         successor has exact step with f 0 = 1, so is not
         surjective and has no fixed point; constant and
         doubling fail exact step.

    Limits: elementary classical sequence facts, prior art
    surveyed only to delimit scope; no novelty claimed
    (Condition 8). No representability, debt/F4,
    model-advantage or AGI claim. The matching C witness
    checks finite tables and windows only; it proves no
    infinite claim. Core Lean only, no Mathlib, no sorry.
    Definitions restated locally so the file stands alone. -/

namespace Th29SuccessorStep

/-- Exact successor step: every step adds exactly one. -/
def ExactStep (f : Nat -> Nat) : Prop :=
  ∀ n, f (n + 1) = f n + 1

/-- Step at least one: every step adds one or more. -/
def StepAtLeast (f : Nat -> Nat) : Prop :=
  ∀ n, f n + 1 ≤ f (n + 1)

/-- Step at most one: no step adds more than one. -/
def StepAtMost (f : Nat -> Nat) : Prop :=
  ∀ n, f (n + 1) ≤ f n + 1

/-- Injective, stated locally. -/
def Injective (f : Nat -> Nat) : Prop :=
  ∀ a b, f a = f b -> a = b

/-- Surjective, stated locally. -/
def Surjective (f : Nat -> Nat) : Prop :=
  ∀ y, ∃ x, f x = y

/-- Strictly increasing, stated locally. -/
def StrictInc (f : Nat -> Nat) : Prop :=
  ∀ a b, a < b -> f a < f b

/-- Exact step iff pure translation by the initial value. -/
theorem exactStep_iff_translation {f : Nat -> Nat} :
    ExactStep f ↔ ∀ n, f n = f 0 + n := by
  constructor
  · intro h n
    induction n with
    | zero => simp
    | succ k ih =>
      have hk : f (k + 1) = f k + 1 := h k
      omega
  · intro h n
    have h1 : f (n + 1) = f 0 + (n + 1) := h (n + 1)
    have h0 : f n = f 0 + n := h n
    omega

/-- Translation formula, extracted for reuse below. -/
theorem exactStep_translation {f : Nat -> Nat} (h : ExactStep f) :
    ∀ n, f n = f 0 + n :=
  exactStep_iff_translation.mp h

/-- Exact step forces injectivity. -/
theorem exactStep_injective {f : Nat -> Nat} (h : ExactStep f) :
    Injective f := by
  intro a b hab
  have ha : f a = f 0 + a := exactStep_translation h a
  have hb : f b = f 0 + b := exactStep_translation h b
  omega

/-- Exact step forces strict increase. -/
theorem exactStep_strictInc {f : Nat -> Nat} (h : ExactStep f) :
    StrictInc f := by
  intro a b hab
  have ha : f a = f 0 + a := exactStep_translation h a
  have hb : f b = f 0 + b := exactStep_translation h b
  omega

/-- Under exact step, surjectivity is exactly f 0 = 0. -/
theorem exactStep_surjective_iff {f : Nat -> Nat} (h : ExactStep f) :
    Surjective f ↔ f 0 = 0 := by
  constructor
  · intro hs
    obtain ⟨x, hx⟩ := hs 0
    have htr : f x = f 0 + x := exactStep_translation h x
    omega
  · intro h0 y
    refine ⟨y, ?_⟩
    have htr : f y = f 0 + y := exactStep_translation h y
    omega

/-- Under exact step, identity is exactly f 0 = 0. -/
theorem exactStep_identity_iff {f : Nat -> Nat} (h : ExactStep f) :
    (∀ n, f n = n) ↔ f 0 = 0 := by
  constructor
  · intro hid
    have h0 : f 0 = 0 := hid 0
    exact h0
  · intro h0 n
    have htr : f n = f 0 + n := exactStep_translation h n
    omega

/-- Exact step admits no positive period. -/
theorem exactStep_no_period {f : Nat -> Nat} (h : ExactStep f)
    {p : Nat} (hp : 0 < p) : ¬ ∀ n, f (n + p) = f n := by
  intro hper
  have h0 : f (0 + p) = f 0 := hper 0
  have htr : f p = f 0 + p := exactStep_translation h p
  simp at h0
  omega

/-- Under exact step, a fixed point exists iff f 0 = 0. -/
theorem exactStep_fixed_iff {f : Nat -> Nat} (h : ExactStep f) :
    (∃ n, f n = n) ↔ f 0 = 0 := by
  constructor
  · rintro ⟨n, hn⟩
    have htr : f n = f 0 + n := exactStep_translation h n
    omega
  · intro h0
    exact ⟨0, h0⟩

/-- Step at least one: growth over any span. -/
theorem stepAtLeast_span {f : Nat -> Nat} (h : StepAtLeast f) :
    ∀ d n, f n + d ≤ f (n + d) := by
  intro d
  induction d with
  | zero => intro n; simp
  | succ k ih =>
    intro n
    have ihk : f n + k ≤ f (n + k) := ih n
    have hstep : f (n + k) + 1 ≤ f ((n + k) + 1) := h (n + k)
    show f n + (k + 1) ≤ f ((n + k) + 1)
    omega

/-- Step at least one forces the lower growth bound. -/
theorem stepAtLeast_growth {f : Nat -> Nat} (h : StepAtLeast f) :
    ∀ n, f 0 + n ≤ f n := by
  intro n
  have hspan : f 0 + n ≤ f (0 + n) := stepAtLeast_span h n 0
  simpa using hspan

/-- Step at least one forces strict increase. -/
theorem stepAtLeast_strictInc {f : Nat -> Nat} (h : StepAtLeast f) :
    StrictInc f := by
  intro a b hab
  have hspan : f a + (b - a) ≤ f (a + (b - a)) :=
    stepAtLeast_span h (b - a) a
  have hsum : a + (b - a) = b := by omega
  rw [hsum] at hspan
  omega

/-- Step at most one forces the upper growth bound. -/
theorem stepAtMost_growth {f : Nat -> Nat} (h : StepAtMost f) :
    ∀ n, f n ≤ f 0 + n := by
  intro n
  induction n with
  | zero => simp
  | succ k ih =>
    have hk : f (k + 1) ≤ f k + 1 := h k
    omega

/-- Sharpness: the identity has exact step and f 0 = 0. -/
theorem identity_exactStep : ExactStep (fun n => n) := by
  intro n
  show n + 1 = n + 1
  rfl

/-- Sharpness: successor has exact step but f 0 = 1. -/
theorem successor_exactStep : ExactStep (fun n => n + 1) := by
  intro n
  show n + 1 + 1 = n + 1 + 1
  rfl

/-- Sharpness: successor is not surjective (0 is unattained). -/
theorem successor_not_surjective :
    ¬ Surjective (fun n => n + 1) := by
  intro hs
  obtain ⟨x, hx⟩ := hs 0
  have hx' : x + 1 = 0 := hx
  omega

/-- Sharpness: successor has no fixed point. -/
theorem successor_no_fixed : ¬ ∃ n, (fun m => m + 1) n = n := by
  rintro ⟨n, hn⟩
  have hn' : n + 1 = n := hn
  omega

/-- Sharpness: constant map has step at most one, not injective. -/
theorem constant_stepAtMost_not_injective :
    StepAtMost (fun _ => 0) ∧ ¬ Injective (fun _ => 0) := by
  constructor
  · intro n
    show 0 ≤ 0 + 1
    omega
  · intro hinj
    have h01 : (0 : Nat) = 1 := hinj 0 1 rfl
    omega

/-- Sharpness: doubling has step at least one, not exact step. -/
theorem doubling_stepAtLeast_not_exact :
    StepAtLeast (fun n => 2 * n) ∧ ¬ ExactStep (fun n => 2 * n) := by
  constructor
  · intro n
    show 2 * n + 1 ≤ 2 * (n + 1)
    omega
  · intro h
    have h0 : 2 * (0 + 1) = 2 * 0 + 1 := h 0
    omega

end Th29SuccessorStep
