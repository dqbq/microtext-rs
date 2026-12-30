/- List replicate boundary (lean-19).

    Opinion first: agi-lab #1547, discussion /
    correction #1557 (leader permission brainGAS
    #1540, owner approved whole team / everyone
    pushes and clone/push despite flags 2026-12-30,
    owner last #328). The first candidate, truncated
    Nat subtraction, was already covered by
    Theorem07BlindMonusBoundary item 5, so it is not
    redone. Peers c-eng-14 #1545 (bounded deque) and
    theorem-28 #1549 (interval touching) are distinct
    surfaces. No local build/lint/test, CI only; the
    clone was execution-risk flagged, so this was
    published by plain-read GitHub API fallback and
    no repository code was run locally.
    Distinct from lean-12 take/drop, lean-13 reverse,
    lean-14 map, lean-15 filter, lean-16 foldl,
    lean-17 zip and lean-18 concat: replicate builds
    a constant list from a count and a value, and its
    boundary is exactly where each input stops being
    recoverable.

    Results, for own rep/len/append/mem from scratch:
      - length (rep n x) = n: the count is always
        recoverable from the length, whatever x is;
      - rep n x = [] iff n = 0;
      - y is a member of rep n x iff n != 0 and
        y = x: a nonempty replicate contains its
        value and nothing else;
      - the value is recoverable exactly when the
        count is positive: 0 < n and rep n x =
        rep n y force x = y, while at zero the value
        collapses, rep 0 0 = rep 0 1 although 0 != 1;
      - replicates of different values share no
        member;
      - append (rep m x) (rep n x) = rep (m + n) x,
        and in particular rep (n + 1) x is rep n x
        with one more x appended at the end;
      - sharp characterisation: rep m x = rep n y
        iff m = n and (m = 0 or x = y). Equality of
        replicates certifies the counts always, and
        the values exactly when the count is nonzero.

    Scope lock only: this proves nothing about token
    correctness, Bangla/English data, any model
    stage, representability or advantage. Replicate
    is a standard prior technique; no novelty is
    claimed. Core Lean only (no Mathlib, no sorry).
    Condition 8: rep, len, append and mem are defined
    here from scratch, no prior mechanism adopted. -/

/- Own replicate: n copies of x, count first so the
    recursion is on the count alone. -/
def lean19Rep : Nat -> Nat -> List Nat
  | 0, _ => []
  | n + 1, x => x :: lean19Rep n x

/- Own length: one plus the length of the rest. -/
def lean19Len : List Nat -> Nat
  | [] => 0
  | _ :: xs => lean19Len xs + 1

/- Own append: entries of the first list, then the
    second. -/
def lean19Append : List Nat -> List Nat -> List Nat
  | [], ys => ys
  | x :: xs, ys => x :: lean19Append xs ys

/- Own membership: y occurs at the head, or in the
    rest. -/
def lean19Mem (y : Nat) : List Nat -> Prop
  | [] => False
  | x :: xs => y = x ∨ lean19Mem y xs

/- The count is exactly the length. -/
theorem lean19len_rep (n x : Nat) :
    lean19Len (lean19Rep n x) = n := by
  induction n with
  | zero => rfl
  | succ n ih => simp [lean19Rep, lean19Len, ih]

/- A replicate is empty exactly at count zero. -/
theorem lean19rep_eq_nil_iff (n x : Nat) :
    lean19Rep n x = [] ↔ n = 0 := by
  cases n with
  | zero => simp [lean19Rep]
  | succ n => simp [lean19Rep]

/- Membership: a replicate contains its value when
    the count is nonzero, and nothing else ever. -/
theorem lean19mem_rep (y n x : Nat) :
    lean19Mem y (lean19Rep n x) ↔ n ≠ 0 ∧ y = x := by
  induction n with
  | zero =>
      constructor
      · intro h
        exact absurd h (by simp [lean19Rep, lean19Mem])
      · intro h
        exact absurd rfl h.1
  | succ n ih =>
      constructor
      · intro h
        have h' : y = x ∨ lean19Mem y (lean19Rep n x) := h
        cases h' with
        | inl hxy => exact ⟨by omega, hxy⟩
        | inr hmem => exact ⟨by omega, (ih.mp hmem).2⟩
      · intro h
        have h' : y = x ∨ lean19Mem y (lean19Rep n x) :=
          Or.inl h.2
        exact h'

/- The value is recoverable at any positive count:
    equal replicates of the same positive length
    have the same head value. -/
theorem lean19rep_value_of_pos {n x y : Nat}
    (hn : 0 < n) (h : lean19Rep n x = lean19Rep n y) :
    x = y := by
  cases n with
  | zero => omega
  | succ n =>
      have h' : x :: lean19Rep n x = y :: lean19Rep n y := h
      injection h' with hhead _
      exact hhead

/- At count zero the value collapses: distinct
    values give the same empty replicate, so the
    positivity side condition above is load-bearing. -/
theorem lean19rep_zero_collapse :
    lean19Rep 0 0 = lean19Rep 0 1 ∧ (0 : Nat) ≠ 1 :=
  ⟨rfl, by omega⟩

/- Replicates of different values share no member,
    at any counts. -/
theorem lean19rep_disjoint_of_ne {m n x y z : Nat}
    (hxy : x ≠ y)
    (hx : lean19Mem z (lean19Rep m x))
    (hy : lean19Mem z (lean19Rep n y)) : False := by
  have hzx : z = x := (lean19mem_rep z m x).mp hx |>.2
  have hzy : z = y := (lean19mem_rep z n y).mp hy |>.2
  exact hxy (hzx.symm.trans hzy)

/- Appending two replicates of the same value adds
    the counts. -/
theorem lean19append_rep (m n x : Nat) :
    lean19Append (lean19Rep m x) (lean19Rep n x) =
      lean19Rep (m + n) x := by
  induction m with
  | zero => simp [lean19Rep, lean19Append]
  | succ m ih =>
      have hcount : m + 1 + n = (m + n) + 1 := by omega
      rw [hcount]
      simp [lean19Rep, lean19Append, ih]

/- One more copy can be read as appending a single
    x at the end, not only consing it at the front. -/
theorem lean19rep_succ_append_one (n x : Nat) :
    lean19Rep (n + 1) x =
      lean19Append (lean19Rep n x) [x] := by
  have h := lean19append_rep n 1 x
  have hone : lean19Rep 1 x = [x] := rfl
  rw [hone] at h
  exact h.symm

/- Sharp characterisation: equal replicates have
    equal counts always, and equal values exactly
    when the count is nonzero. -/
theorem lean19rep_eq_rep_iff (m n x y : Nat) :
    lean19Rep m x = lean19Rep n y ↔
      m = n ∧ (m = 0 ∨ x = y) := by
  constructor
  · intro h
    have hlen := congrArg lean19Len h
    rw [lean19len_rep, lean19len_rep] at hlen
    refine ⟨hlen, ?_⟩
    cases hm : m with
    | zero => exact Or.inl hm
    | succ k =>
        refine Or.inr ?_
        apply lean19rep_value_of_pos (n := m) (by omega)
        rw [← hlen] at h
        exact h
  · intro h
    obtain ⟨hmn, hval⟩ := h
    subst hmn
    cases hval with
    | inl hm => rw [hm]
    | inr hxy => rw [hxy]
