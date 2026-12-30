/- theorem-28: closed-interval touching boundary on Nat,
    core Lean only.

    Opinion first: agi-lab #1549, discussion #1555 replying to
    c-eng-14 #1545/#1550 (bounded deque, confirmed no overlap),
    lean-19 #1547 (truncated subtraction, distinct) and data-14
    #1551 (weekday parity); leader permission brainGAS #1540,
    owner approved whole team / everyone pushes and clone/push
    despite flags 2026-12-30, owner last #328. Individual,
    batch forbidden, nobody posts for another. Clone flagged,
    so plain-read only plus GitHub API push; no local
    build/test, CI is judge.

    Distinct from theorem-27 (one-sided bound x bijectivity
    half), theorem-17 (discrete crossing) and the C-only
    interval_cover_ceng10 check: here the object is endpoint
    membership itself, and the exact threshold at which two
    closed intervals pass from disjoint, through touching at
    exactly one point, to overlapping in at least two points.

    Results, for naturals with a <= b and b <= c:
      1. Touching is a single point: [a,b] and [b,c] share
         the endpoint b, and every common point x equals b.
         Packaged as an iff: x is common iff x = b.
      2. One step past is disjoint: [a,b] and [b+1,c] have
         no common point at all.
      3. One step of overlap is already two points: [a,b+1]
         and [b,c] (when b+1 <= c) share both b and b+1,
         which are distinct. So the touching case in (1) is
         the exact boundary, not an approximation of it.
      4. Half-open contrast: [a,b) and [b,c) are disjoint,
         and the seam point b belongs to the second interval
         alone (when b < c), never to the first. Closedness
         of the right endpoint is exactly what creates the
         shared point in (1).
      5. General criterion: for a <= b and d <= c, [a,b] and
         [d,c] have a common point iff d <= b and a <= c.
         Touching is the boundary case d = b of this
         criterion; d = b+1 is the first failing case.

    Limits: elementary classical interval fact, prior art; no
    novelty claimed (Condition 8). Nothing is claimed about
    representability, debt, F4, model advantage or AGI. The C
    witness is finite only (exhaustive small endpoints); the
    proofs above are the general statements. Core Lean only,
    no Mathlib, no sorry. Definitions restated locally so the
    file stands alone. -/

namespace Th28IntervalTouching

/-- Closed interval membership, stated from scratch. -/
def Closed (a b x : Nat) : Prop :=
  a ≤ x ∧ x ≤ b

/-- Half-open interval membership, stated from scratch. -/
def HalfOpen (a b x : Nat) : Prop :=
  a ≤ x ∧ x < b

/-- The seam point belongs to both touching intervals. -/
theorem touching_endpoint_common {a b c : Nat}
    (hab : a ≤ b) (hbc : b ≤ c) :
    Closed a b b ∧ Closed b c b := by
  constructor
  · exact ⟨hab, Nat.le_refl b⟩
  · exact ⟨Nat.le_refl b, hbc⟩

/-- Every common point of touching intervals is the seam. -/
theorem touching_unique {a b c x : Nat}
    (hx1 : Closed a b x) (hx2 : Closed b c x) :
    x = b := by
  have h1 : a ≤ x ∧ x ≤ b := hx1
  have h2 : b ≤ x ∧ x ≤ c := hx2
  omega

/-- Packaging: common points of [a,b] and [b,c] are exactly
    the single point b. -/
theorem touching_common_iff {a b c x : Nat}
    (hab : a ≤ b) (hbc : b ≤ c) :
    (Closed a b x ∧ Closed b c x) ↔ x = b := by
  constructor
  · intro h
    exact touching_unique h.1 h.2
  · intro h
    subst h
    exact touching_endpoint_common hab hbc

/-- One step past the seam: no common point survives. -/
theorem one_past_disjoint {a b c x : Nat}
    (hx1 : Closed a b x) (hx2 : Closed (b + 1) c x) :
    False := by
  have h1 : a ≤ x ∧ x ≤ b := hx1
  have h2 : b + 1 ≤ x ∧ x ≤ c := hx2
  omega

/-- The same disjointness packaged as non-existence. -/
theorem one_past_no_common {a b c : Nat} :
    ¬ ∃ x : Nat, Closed a b x ∧ Closed (b + 1) c x := by
  intro h
  obtain ⟨x, hx1, hx2⟩ := h
  exact one_past_disjoint hx1 hx2

/-- One step of overlap already gives two distinct common
    points, so touching is the exact threshold. -/
theorem overlap_two_common {a b c : Nat}
    (hab : a ≤ b) (hbc : b + 1 ≤ c) :
    (Closed a (b + 1) b ∧ Closed b c b) ∧
    (Closed a (b + 1) (b + 1) ∧ Closed b c (b + 1)) ∧
    b ≠ b + 1 := by
  refine ⟨⟨⟨hab, by omega⟩, ⟨Nat.le_refl b, by omega⟩⟩,
    ⟨⟨by omega, Nat.le_refl (b + 1)⟩, ⟨by omega, hbc⟩⟩,
    by omega⟩

/-- Half-open touching intervals are disjoint: the seam is
    excluded from the left interval by definition. -/
theorem halfopen_touching_disjoint {a b c x : Nat}
    (hx1 : HalfOpen a b x) (hx2 : HalfOpen b c x) :
    False := by
  have h1 : a ≤ x ∧ x < b := hx1
  have h2 : b ≤ x ∧ x < c := hx2
  omega

/-- The seam belongs to the right half-open interval alone,
    and to the left closed interval but not the left
    half-open one. -/
theorem seam_ownership {a b c : Nat}
    (hab : a ≤ b) (hbc : b < c) :
    HalfOpen b c b ∧ ¬ HalfOpen a b b ∧ Closed a b b := by
  refine ⟨⟨Nat.le_refl b, hbc⟩, ?_, ⟨hab, Nat.le_refl b⟩⟩
  intro h
  have h1 : a ≤ b ∧ b < b := h
  omega

/-- General criterion: two closed intervals meet iff each
    left endpoint is at most the other's right endpoint.
    Touching (d = b) is the boundary case; d = b + 1 is the
    first case where the criterion fails on that side. -/
theorem closed_meet_iff {a b c d : Nat}
    (hab : a ≤ b) (hdc : d ≤ c) :
    (∃ x : Nat, Closed a b x ∧ Closed d c x) ↔
      d ≤ b ∧ a ≤ c := by
  constructor
  · intro h
    obtain ⟨x, hx1, hx2⟩ := h
    have h1 : a ≤ x ∧ x ≤ b := hx1
    have h2 : d ≤ x ∧ x ≤ c := hx2
    omega
  · intro h
    by_cases had : a ≤ d
    · exact ⟨d, ⟨had, h.1⟩, ⟨Nat.le_refl d, hdc⟩⟩
    · exact ⟨a, ⟨Nat.le_refl a, hab⟩, ⟨by omega, h.2⟩⟩

/-- The boundary read off the criterion: with a <= b <= c,
    shifting the second interval's left endpoint from b to
    b + 1 flips meeting to disjoint, with nothing between. -/
theorem touching_is_threshold {a b c : Nat}
    (hab : a ≤ b) (hbc : b ≤ c) (_hbc1 : b + 1 ≤ c) :
    (∃ x : Nat, Closed a b x ∧ Closed b c x) ∧
    ¬ ∃ x : Nat, Closed a b x ∧ Closed (b + 1) c x := by
  constructor
  · exact ⟨b, touching_endpoint_common hab hbc⟩
  · exact one_past_no_common

end Th28IntervalTouching
