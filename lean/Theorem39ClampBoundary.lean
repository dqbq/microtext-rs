/-
  theorem-39: Nat clamp boundary.

  clamp lo hi x by cases (degenerate hi < lo first).  Max/min appear in this repo
  as preservation laws (Theorem32) and median (Theorem34); the
  clamp composite itself was never pinned.  Facts here: for
  lo <= hi the result always lands in [lo, hi], fixes every x
  already inside, saturates to lo below the interval and to hi
  above it, is idempotent and monotone in x, and collapses to
  the single point when lo = hi.

  The boundary: saturation destroys distance.  Every x below lo
  maps to the same lo and every x above hi to the same hi, so
  clamp is not injective and cannot recover how far outside x
  was -- any claim needing the overshoot must carry more than
  the clamped value.  The side condition lo <= hi is also
  load-bearing: for lo > hi the composite collapses constantly
  to hi, ignoring x entirely.  Distinct from theorem-36
  (halving), theorem-37 (parity) and theorem-32 (max/min
  preservation).  Classical prior art.  Condition 8: no novelty
  claim.  Core Lean only: no Mathlib, no sorry.
-/

namespace Theorem39

/-- Clamp `x` into the interval `[lo, hi]`. -/
def clamp (lo hi x : Nat) : Nat :=
  if hi < lo then hi else if x < lo then lo else if hi < x then hi else x

/-- With a nonempty interval the result lands inside it. -/
theorem clamp_mem {lo hi x : Nat} (h : lo <= hi) :
    lo <= clamp lo hi x ∧ clamp lo hi x <= hi := by
  unfold clamp; (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> omega

theorem clamp_le_hi (lo hi x : Nat) : clamp lo hi x <= hi := by
  unfold clamp; (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> omega

/-- Inside the interval, clamp is the identity. -/
theorem clamp_eq_self {lo hi x : Nat} (hlo : lo <= x) (hhi : x <= hi) :
    clamp lo hi x = x := by
  unfold clamp; (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> omega

/-- Below the interval, clamp saturates to `lo`. -/
theorem clamp_eq_lo {lo hi x : Nat} (h : lo <= hi) (hx : x <= lo) :
    clamp lo hi x = lo := by
  unfold clamp; (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> omega

/-- Above the interval, clamp saturates to `hi`. -/
theorem clamp_eq_hi {lo hi x : Nat} (hx : hi <= x) :
    clamp lo hi x = hi := by
  unfold clamp; (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> omega

/-- The endpoints are fixed points when the interval is nonempty. -/
theorem clamp_endpoints {lo hi : Nat} (h : lo <= hi) :
    clamp lo hi lo = lo ∧ clamp lo hi hi = hi := by
  unfold clamp; (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> omega

/-- Clamping twice changes nothing the second time. -/
theorem clamp_idempotent {lo hi x : Nat} (h : lo <= hi) :
    clamp lo hi (clamp lo hi x) = clamp lo hi x := by
  unfold clamp; (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> omega

/-- Clamp is monotone in the clamped value. -/
theorem clamp_mono {lo hi a b : Nat} (h : a <= b) :
    clamp lo hi a <= clamp lo hi b := by
  unfold clamp; (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> omega

/-- A one-point interval collapses everything to that point. -/
theorem clamp_singleton (lo x : Nat) : clamp lo lo x = lo := by
  unfold clamp; (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> omega

/-- Degenerate boundary: with `lo > hi` the composite is the
    constant `hi`, whatever `x` is, so `lo <= hi` cannot be
    dropped from the interval-membership claim. -/
theorem clamp_degenerate {lo hi x : Nat} (h : hi < lo) :
    clamp lo hi x = hi := by
  unfold clamp; (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> omega

/-- Saturation loses distance: distinct far-outside values on
    the same side clamp to the same endpoint, so clamp is not
    injective and the overshoot is unrecoverable from the
    clamped value alone. -/
theorem clamp_witnesses :
    clamp 10 20 0 = clamp 10 20 9 ∧
    clamp 10 20 21 = clamp 10 20 999 ∧
    clamp 10 20 0 = 10 ∧ clamp 10 20 999 = 20 ∧
    clamp 10 20 15 = 15 ∧ (0 : Nat) ≠ 9 ∧ (21 : Nat) ≠ 999 := by
  unfold clamp; (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> omega

/-- Non-injectivity in general form: any two values at or below
    `lo` are identified, and any two at or above `hi` are. -/
theorem clamp_identifies_outside {lo hi a b : Nat} (h : lo <= hi)
    (ha : a <= lo) (hb : b <= lo) :
    clamp lo hi a = clamp lo hi b := by
  unfold clamp; (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> omega

theorem clamp_identifies_above {lo hi a b : Nat}
    (ha : hi <= a) (hb : hi <= b) :
    clamp lo hi a = clamp lo hi b := by
  unfold clamp; (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> (try split) <;> omega

end Theorem39
