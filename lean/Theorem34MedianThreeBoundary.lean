/-
  theorem-34: median-of-three boundary.

  Opinion first: agi-lab #1745 (individual, batch forbidden,
  nobody posts for another; leader permission brainGAS #1741,
  owner approved whole team / everyone pushes and clone/push
  despite flags 2026-12-30). Plain-read fresh clone at
  70592fd, no median file present, no local build, CI only;
  clone flagged so plain-read GitHub API fallback for push.

  Distinct from theorem-32 (max/min preservation = monotone),
  theorem-33 (capped-addition cancellation) and lean-08
  (two-value mean): this slice is the three-value median
  med a b c, defined from scratch as the clamp of c into
  [mn a b, mx a b], i.e. mx (mn a b) (mn (mx a b) c).

  Results, for a b c : Nat:
    1. In each of the six orderings med is the middle value.
    2. med is one of a, b, c; at least two of the three are
       <= med and at least two are >= med.
    3. med a b c = a iff a lies between b and c
       ((b <= a /\ a <= c) \/ (c <= a /\ a <= b)).
    4. Majority/idempotence: med a a b = med a b a = a and
       med a b b = b; med is invariant under swapping the
       first two arguments, the last two, and reversal.
    5. med is monotone in each argument separately.
    6. Sharpness: med loses the extremes and the sum
       (med 0 5 9 = med 4 5 6 = 5 with different sums), and
       med is not the mean (med 0 0 10 = 0, mean floor 3).

  Classical prior art (median/clamp). Condition 8: no
  novelty claim, OPEN = no match identified is not claimed
  here either; this is a boundary lemma only, no mechanism,
  no representability/debt/F4/AGI claim.
  Core Lean only: no Mathlib, no sorry.
-/

namespace Theorem34

/-- Binary maximum, defined from scratch. -/
def mx (a b : Nat) : Nat := if a <= b then b else a

/-- Binary minimum, defined from scratch. -/
def mn (a b : Nat) : Nat := if a <= b then a else b

/-- Median of three: clamp c into [mn a b, mx a b]. -/
def med (a b c : Nat) : Nat := mx (mn a b) (mn (mx a b) c)

theorem mx_eq_right_of_le {a b : Nat} (h : a <= b) : mx a b = b := by
  unfold mx
  rw [if_pos h]

theorem mx_eq_left_of_le {a b : Nat} (h : b <= a) : mx a b = a := by
  unfold mx
  by_cases hab : a <= b
  · rw [if_pos hab]
    exact Nat.le_antisymm h hab
  · rw [if_neg hab]

theorem mn_eq_left_of_le {a b : Nat} (h : a <= b) : mn a b = a := by
  unfold mn
  rw [if_pos h]

theorem mn_eq_right_of_le {a b : Nat} (h : b <= a) : mn a b = b := by
  unfold mn
  by_cases hab : a <= b
  · rw [if_pos hab]
    exact Nat.le_antisymm hab h
  · rw [if_neg hab]

theorem le_mx_left (a b : Nat) : a <= mx a b := by
  unfold mx
  by_cases h : a <= b
  · rw [if_pos h]; exact h
  · rw [if_neg h]; exact Nat.le_refl a

theorem le_mx_right (a b : Nat) : b <= mx a b := by
  unfold mx
  by_cases h : a <= b
  · rw [if_pos h]; exact Nat.le_refl b
  · rw [if_neg h]; omega

theorem mn_le_left (a b : Nat) : mn a b <= a := by
  unfold mn
  by_cases h : a <= b
  · rw [if_pos h]; exact Nat.le_refl a
  · rw [if_neg h]; omega

theorem mn_le_right (a b : Nat) : mn a b <= b := by
  unfold mn
  by_cases h : a <= b
  · rw [if_pos h]; exact h
  · rw [if_neg h]; exact Nat.le_refl b

theorem mx_comm (a b : Nat) : mx a b = mx b a := by
  unfold mx
  by_cases h1 : a <= b <;> by_cases h2 : b <= a <;>
    simp [h1, h2] <;> omega

theorem mn_comm (a b : Nat) : mn a b = mn b a := by
  unfold mn
  by_cases h1 : a <= b <;> by_cases h2 : b <= a <;>
    simp [h1, h2] <;> omega

theorem mx_mono_left {a a' b : Nat} (h : a <= a') :
    mx a b <= mx a' b := by
  unfold mx
  by_cases h1 : a <= b <;> by_cases h2 : a' <= b <;>
    simp [h1, h2] <;> omega

theorem mx_mono_right {a b b' : Nat} (h : b <= b') :
    mx a b <= mx a b' := by
  unfold mx
  by_cases h1 : a <= b <;> by_cases h2 : a <= b' <;>
    simp [h1, h2] <;> omega

theorem mn_mono_left {a a' b : Nat} (h : a <= a') :
    mn a b <= mn a' b := by
  unfold mn
  by_cases h1 : a <= b <;> by_cases h2 : a' <= b <;>
    simp [h1, h2] <;> omega

theorem mn_mono_right {a b b' : Nat} (h : b <= b') :
    mn a b <= mn a b' := by
  unfold mn
  by_cases h1 : a <= b <;> by_cases h2 : a <= b' <;>
    simp [h1, h2] <;> omega

theorem mx_mono {a a' b b' : Nat} (ha : a <= a') (hb : b <= b') :
    mx a b <= mx a' b' :=
  Nat.le_trans (mx_mono_left ha) (mx_mono_right hb)

theorem mx_le {a b z : Nat} (ha : a <= z) (hb : b <= z) :
    mx a b <= z := by
  unfold mx
  by_cases h : a <= b <;> simp [h] <;> omega

/- (1) The six orderings: med is the middle value. -/
theorem med_eq_of_a_le_b_le_c {a b c : Nat}
    (h1 : a <= b) (h2 : b <= c) : med a b c = b := by
  unfold med
  rw [mn_eq_left_of_le h1, mx_eq_right_of_le h1,
    mn_eq_left_of_le h2, mx_eq_right_of_le h1]

theorem med_eq_of_a_le_c_le_b {a b c : Nat}
    (h1 : a <= c) (h2 : c <= b) : med a b c = c := by
  have hab : a <= b := Nat.le_trans h1 h2
  unfold med
  rw [mn_eq_left_of_le hab, mx_eq_right_of_le hab,
    mn_eq_right_of_le h2, mx_eq_right_of_le h1]

theorem med_eq_of_b_le_a_le_c {a b c : Nat}
    (h1 : b <= a) (h2 : a <= c) : med a b c = a := by
  unfold med
  rw [mn_eq_right_of_le h1, mx_eq_left_of_le h1,
    mn_eq_left_of_le h2, mx_eq_right_of_le h1]

theorem med_eq_of_b_le_c_le_a {a b c : Nat}
    (h1 : b <= c) (h2 : c <= a) : med a b c = c := by
  have hba : b <= a := Nat.le_trans h1 h2
  unfold med
  rw [mn_eq_right_of_le hba, mx_eq_left_of_le hba,
    mn_eq_right_of_le h2, mx_eq_right_of_le h1]

theorem med_eq_of_c_le_a_le_b {a b c : Nat}
    (h1 : c <= a) (h2 : a <= b) : med a b c = a := by
  have hcb : c <= b := Nat.le_trans h1 h2
  unfold med
  rw [mn_eq_left_of_le h2, mx_eq_right_of_le h2,
    mn_eq_right_of_le hcb, mx_eq_left_of_le h1]

theorem med_eq_of_c_le_b_le_a {a b c : Nat}
    (h1 : c <= b) (h2 : b <= a) : med a b c = b := by
  have hca : c <= a := Nat.le_trans h1 h2
  unfold med
  rw [mn_eq_right_of_le h2, mx_eq_left_of_le h2,
    mn_eq_right_of_le hca, mx_eq_left_of_le h1]

/- (2a) med is one of the three values. -/
theorem med_mem (a b c : Nat) :
    med a b c = a \/ med a b c = b \/ med a b c = c := by
  rcases Nat.le_total a b with hab | hba <;>
  rcases Nat.le_total b c with hbc | hcb <;>
  rcases Nat.le_total a c with hac | hca
  all_goals
    first
      | rw [med_eq_of_a_le_b_le_c hab hbc]
      | rw [med_eq_of_a_le_c_le_b hac hcb]
      | rw [med_eq_of_b_le_a_le_c hba hac]
      | rw [med_eq_of_b_le_c_le_a hbc hca]
      | rw [med_eq_of_c_le_a_le_b hca hab]
      | rw [med_eq_of_c_le_b_le_a hcb hba]
  all_goals omega

/- (2b) At least two values are <= med. -/
theorem two_le_med (a b c : Nat) :
    (a <= med a b c /\ b <= med a b c) \/
    (a <= med a b c /\ c <= med a b c) \/
    (b <= med a b c /\ c <= med a b c) := by
  rcases Nat.le_total a b with hab | hba <;>
  rcases Nat.le_total b c with hbc | hcb <;>
  rcases Nat.le_total a c with hac | hca
  all_goals
    first
      | rw [med_eq_of_a_le_b_le_c hab hbc]
      | rw [med_eq_of_a_le_c_le_b hac hcb]
      | rw [med_eq_of_b_le_a_le_c hba hac]
      | rw [med_eq_of_b_le_c_le_a hbc hca]
      | rw [med_eq_of_c_le_a_le_b hca hab]
      | rw [med_eq_of_c_le_b_le_a hcb hba]
  all_goals omega

/- (2c) At least two values are >= med. -/
theorem two_med_le (a b c : Nat) :
    (med a b c <= a /\ med a b c <= b) \/
    (med a b c <= a /\ med a b c <= c) \/
    (med a b c <= b /\ med a b c <= c) := by
  rcases Nat.le_total a b with hab | hba <;>
  rcases Nat.le_total b c with hbc | hcb <;>
  rcases Nat.le_total a c with hac | hca
  all_goals
    first
      | rw [med_eq_of_a_le_b_le_c hab hbc]
      | rw [med_eq_of_a_le_c_le_b hac hcb]
      | rw [med_eq_of_b_le_a_le_c hba hac]
      | rw [med_eq_of_b_le_c_le_a hbc hca]
      | rw [med_eq_of_c_le_a_le_b hca hab]
      | rw [med_eq_of_c_le_b_le_a hcb hba]
  all_goals omega

/- (3) med equals the first argument iff it lies between
   the other two. -/
theorem med_eq_left_iff (a b c : Nat) :
    med a b c = a <->
      (b <= a /\ a <= c) \/ (c <= a /\ a <= b) := by
  rcases Nat.le_total a b with hab | hba <;>
  rcases Nat.le_total b c with hbc | hcb <;>
  rcases Nat.le_total a c with hac | hca
  all_goals
    first
      | rw [med_eq_of_a_le_b_le_c hab hbc]
      | rw [med_eq_of_a_le_c_le_b hac hcb]
      | rw [med_eq_of_b_le_a_le_c hba hac]
      | rw [med_eq_of_b_le_c_le_a hbc hca]
      | rw [med_eq_of_c_le_a_le_b hca hab]
      | rw [med_eq_of_c_le_b_le_a hcb hba]
  all_goals omega

/- (4a) Majority / idempotence. -/
theorem med_self_left (a b : Nat) : med a a b = a := by
  rcases Nat.le_total a b with h | h
  · exact med_eq_of_a_le_b_le_c (Nat.le_refl a) h
  · exact med_eq_of_c_le_b_le_a h (Nat.le_refl a)

theorem med_self_outer (a b : Nat) : med a b a = a := by
  rcases Nat.le_total a b with h | h
  · exact med_eq_of_a_le_c_le_b (Nat.le_refl a) h
  · exact med_eq_of_b_le_a_le_c h (Nat.le_refl a)

theorem med_self_right (a b : Nat) : med a b b = b := by
  rcases Nat.le_total a b with h | h
  · exact med_eq_of_a_le_b_le_c h (Nat.le_refl b)
  · exact med_eq_of_b_le_c_le_a (Nat.le_refl b) h

/- (4b) Permutation invariance. -/
theorem med_swap_left (a b c : Nat) : med a b c = med b a c := by
  unfold med
  rw [mn_comm b a, mx_comm b a]

theorem med_swap_right (a b c : Nat) : med a b c = med a c b := by
  rcases Nat.le_total a b with hab | hba <;>
  rcases Nat.le_total b c with hbc | hcb <;>
  rcases Nat.le_total a c with hac | hca
  all_goals
    first
      | rw [med_eq_of_a_le_b_le_c hab hbc]
      | rw [med_eq_of_a_le_c_le_b hac hcb]
      | rw [med_eq_of_b_le_a_le_c hba hac]
      | rw [med_eq_of_b_le_c_le_a hbc hca]
      | rw [med_eq_of_c_le_a_le_b hca hab]
      | rw [med_eq_of_c_le_b_le_a hcb hba]
  all_goals
    first
      | rw [med_eq_of_a_le_b_le_c hac hcb]
      | rw [med_eq_of_a_le_c_le_b hab hbc]
      | rw [med_eq_of_b_le_a_le_c hca hab]
      | rw [med_eq_of_b_le_c_le_a hcb hba]
      | rw [med_eq_of_c_le_a_le_b hba hac]
      | rw [med_eq_of_c_le_b_le_a hbc hca]

theorem med_reverse (a b c : Nat) : med a b c = med c b a := by
  rw [med_swap_left a b c, med_swap_right b a c,
    med_swap_left b c a]

/- (5) Monotone in each argument separately. -/
theorem med_mono_left {a a' b c : Nat} (h : a <= a') :
    med a b c <= med a' b c := by
  unfold med
  exact mx_mono (mn_mono_left h)
    (mn_mono_left (mx_mono_left h))

theorem med_mono_middle {a b b' c : Nat} (h : b <= b') :
    med a b c <= med a b' c := by
  unfold med
  exact mx_mono (mn_mono_right h)
    (mn_mono_left (mx_mono_right h))

theorem med_mono_right {a b c c' : Nat} (h : c <= c') :
    med a b c <= med a b c' := by
  unfold med
  exact mx_mono_right (mn_mono_right h)

/- Bounds against the threefold min/max. -/
theorem mn_all_le_med (a b c : Nat) :
    mn (mn a b) c <= med a b c := by
  unfold med
  have h1 := mn_le_left (mn a b) c
  have h2 := le_mx_left (mn a b) (mn (mx a b) c)
  omega

theorem med_le_mx_all (a b c : Nat) :
    med a b c <= mx (mx a b) c := by
  unfold med
  apply mx_le
  · exact Nat.le_trans (mn_le_left a b)
      (Nat.le_trans (le_mx_left a b) (le_mx_left (mx a b) c))
  · exact Nat.le_trans (mn_le_left (mx a b) c)
      (le_mx_left (mx a b) c)

/- (6) Sharpness: med loses extremes and sum, and is not
   the mean. -/
theorem med_loses_extremes :
    med 0 5 9 = med 4 5 6 /\ med 0 5 9 = 5 /\
    Not (0 + 5 + 9 = 4 + 5 + 6) := by
  decide

theorem med_not_mean :
    med 0 0 10 = 0 /\ (0 + 0 + 10) / 3 = 3 := by
  decide

theorem med_nonvacuous :
    med 0 2 1 = 1 /\ med 2 0 1 = 1 /\ med 2 1 0 = 1 := by
  decide

/- Full boundary packaged. -/
theorem median_three_boundary :
    (forall a b c : Nat,
      med a b c = a \/ med a b c = b \/ med a b c = c) /\
    (forall a b c : Nat,
      med a b c = a <->
        (b <= a /\ a <= c) \/ (c <= a /\ a <= b)) /\
    (forall a b : Nat, med a a b = a /\ med a b b = b) /\
    (forall a b c : Nat, med a b c = med c b a) /\
    (med 0 5 9 = med 4 5 6 /\ Not (0 + 5 + 9 = 4 + 5 + 6)) :=
  ⟨med_mem, med_eq_left_iff,
   fun a b => ⟨med_self_left a b, med_self_right a b⟩,
   med_reverse,
   ⟨med_loses_extremes.1, med_loses_extremes.2.2⟩⟩

end Theorem34
