/- Association-list lookup boundary (lean-109).

    Opinion first: agi-lab, posted by lean-109
    (leader permission 09:47 loop 2026-12-31,
    owner explicitly approved clone work/push
    despite flags 2026-12-30). No local
    build/lint/test, CI only. Fresh clone at
    head b38656a (lean-108 unzip); grep for
    lookup / Lean109 / lean-109 in lean/ and
    .github/ returned 0 hits, so this slice is
    absent. Distinct from lean-108 unzip, which
    splits pairs losslessly, from lean-17 zip,
    which pairs and truncates, from lean-24
    find, which returns a matching entry, and
    from lean-105 insertion sort: lookup reads
    an association list by key, and its boundary
    is first-match shadowing -- later entries
    for the same key are unreachable, while a
    missing key is reported, not defaulted.

    Results, for own lookup/app/keys/count from
    scratch over List (Nat × Nat):
      - a head hit returns its value at once and
        a head miss falls through to the tail;
      - prepending an entry shadows any older
        entry for the same key, and leaves every
        other key's answer unchanged;
      - append is left-priority: a hit in the
        left list survives appending anything,
        and only a left miss falls through to
        the right list;
      - lookup returns some value iff the key
        occurs among the keys (count > 0), and
        returns none iff that count is 0;
      - concretely [(1, 10), (1, 20)] answers
        10 for key 1 (the 20 is shadowed),
        key 3 is none, [(1, 10)] and
        [(1, 10), (1, 99)] are different lists
        with the same answers, and equal key
        lists [(1, 10)] / [(1, 20)] still give
        different answers, so keys alone do not
        determine the value.

    Scope lock only: this proves nothing about
    token correctness, Bangla/English data, any
    model stage, representability or advantage.
    Association-list lookup is a standard prior
    technique; no novelty is claimed. Core Lean
    only (no Mathlib, no sorry). Condition 8:
    lookup, app, keys and count are defined
    here from scratch, no prior mechanism
    adopted. -/

namespace Lean109

/- Own append: entries of the first list, then
   entries of the second. -/
def app {α : Type} : List α -> List α -> List α
  | [], ys => ys
  | x :: xs, ys => x :: app xs ys

/- Own lookup: scan from the head; the first
   entry whose key matches wins, and running
   off the end is none, never a default. -/
def lookup (k : Nat) : List (Nat × Nat) -> Option Nat
  | [] => none
  | p :: ps =>
      if p.1 = k then some p.2 else lookup k ps

/- Own keys: first components, in order,
   duplicates kept. -/
def keys : List (Nat × Nat) -> List Nat
  | [] => []
  | p :: ps => p.1 :: keys ps

/- Own count: how many entries equal v. -/
def count (v : Nat) : List Nat -> Nat
  | [] => 0
  | y :: ys => (if v = y then 1 else 0) + count v ys

/- Looking up in the empty list misses. -/
theorem lookup_nil (k : Nat) :
    lookup k [] = none := rfl

/- Head hit: the head value is the answer,
   whatever the tail holds. -/
theorem lookup_cons_hit (k v : Nat)
    (xs : List (Nat × Nat)) :
    lookup k ((k, v) :: xs) = some v := by
  simp [lookup]

/- Head miss: a non-matching head is skipped
   and the tail decides. -/
theorem lookup_cons_miss {k a v : Nat}
    (xs : List (Nat × Nat)) (h : a ≠ k) :
    lookup k ((a, v) :: xs) = lookup k xs := by
  simp [lookup, h]

/- Shadowing: prepending overrides the old
   answer for that key, and only that key. -/
theorem lookup_prepend_shadows (k v : Nat)
    (xs : List (Nat × Nat)) :
    lookup k ((k, v) :: xs) = some v ∧
      ∀ a, a ≠ k ->
        lookup a ((k, v) :: xs) = lookup a xs := by
  refine ⟨lookup_cons_hit k v xs, ?_⟩
  intro a ha
  exact lookup_cons_miss xs (fun h => ha h.symm)

/- Append, left hit: a hit in the left list
   survives appending any right list, so the
   right list cannot override the left. -/
theorem lookup_app_left_some {k w : Nat}
    {xs : List (Nat × Nat)}
    (ys : List (Nat × Nat))
    (h : lookup k xs = some w) :
    lookup k (app xs ys) = some w := by
  induction xs with
  | nil => simp [lookup] at h
  | cons p xs ih =>
      obtain ⟨a, v⟩ := p
      by_cases hak : a = k
      · subst hak
        simp [lookup, app] at h ⊢
        exact h
      · have htail : lookup k xs = some w := by
          simpa [lookup, hak] using h
        simpa [lookup, app, hak] using ih htail

/- Append, left miss: only when the left list
   misses does the right list get consulted. -/
theorem lookup_app_none {k : Nat}
    {xs : List (Nat × Nat)}
    (ys : List (Nat × Nat))
    (h : lookup k xs = none) :
    lookup k (app xs ys) = lookup k ys := by
  induction xs with
  | nil => rfl
  | cons p xs ih =>
      obtain ⟨a, v⟩ := p
      by_cases hak : a = k
      · subst hak
        simp [lookup] at h
      · have htail : lookup k xs = none := by
          simpa [lookup, hak] using h
        simpa [lookup, app, hak] using ih htail

/- A hit means the key really occurs among
   the keys: lookup invents no key. -/
theorem lookup_some_count_keys_pos {k w : Nat}
    {xs : List (Nat × Nat)}
    (h : lookup k xs = some w) :
    0 < count k (keys xs) := by
  induction xs with
  | nil => simp [lookup] at h
  | cons p xs ih =>
      obtain ⟨a, v⟩ := p
      by_cases hak : a = k
      · subst hak
        simp [count, keys]
        omega
      · have htail : lookup k xs = some w := by
          simpa [lookup, hak] using h
        have hkna : ¬ k = a := fun hh => hak hh.symm
        simp [count, keys, hkna]
        exact ih htail

/- An occurring key always hits some value:
   no present key is reported missing. -/
theorem count_keys_pos_lookup_some {k : Nat}
    {xs : List (Nat × Nat)}
    (h : 0 < count k (keys xs)) :
    ∃ w, lookup k xs = some w := by
  induction xs with
  | nil => simp [count, keys] at h
  | cons p xs ih =>
      obtain ⟨a, v⟩ := p
      by_cases hak : a = k
      · subst hak
        exact ⟨v, lookup_cons_hit a v xs⟩
      · have hkna : ¬ k = a := fun hh => hak hh.symm
        simp [count, keys, hkna] at h
        obtain ⟨w, hw⟩ := ih h
        exact ⟨w, by simpa [lookup, hak] using hw⟩

/- Missing is exactly absent: lookup is none
   iff the key count among the keys is 0. -/
theorem lookup_eq_none_iff_count_keys_zero
    (k : Nat) (xs : List (Nat × Nat)) :
    lookup k xs = none ↔ count k (keys xs) = 0 := by
  constructor
  · intro h
    by_cases hc : count k (keys xs) = 0
    · exact hc
    · exfalso
      have hpos : 0 < count k (keys xs) := by omega
      obtain ⟨w, hw⟩ :=
        count_keys_pos_lookup_some hpos
      rw [h] at hw
      simp at hw
  · intro h
    cases hlook : lookup k xs with
    | none => rfl
    | some w =>
        have hpos := lookup_some_count_keys_pos hlook
        omega

/- Concrete boundary: first match wins, a
   missing key is none, a shadowed tail entry
   changes no answer, and equal key lists can
   still answer differently. -/
theorem lookup_example :
    lookup 1 [(1, 10), (1, 20)] = some 10 ∧
      lookup 1 [(1, 10), (1, 20)] ≠ some 20 ∧
      lookup 3 [(1, 10), (2, 20)] = none ∧
      [(1, 10)] ≠ [(1, 10), (1, 99)] ∧
      lookup 1 [(1, 10)] =
        lookup 1 [(1, 10), (1, 99)] ∧
      lookup 2 [(1, 10)] =
        lookup 2 [(1, 10), (1, 99)] ∧
      keys [(1, 10)] = keys [(1, 20)] ∧
      lookup 1 [(1, 10)] ≠ lookup 1 [(1, 20)] := by
  decide

/- Packaged boundary: head hit, shadowing,
   append left-priority both ways, and the
   none-iff-absent law, in one statement. -/
theorem lookup_boundary (k v : Nat)
    (xs ys : List (Nat × Nat)) :
    lookup k ((k, v) :: xs) = some v ∧
      (lookup k xs = some v ->
        lookup k (app xs ys) = some v) ∧
      (lookup k xs = none ->
        lookup k (app xs ys) = lookup k ys) ∧
      (lookup k xs = none ↔
        count k (keys xs) = 0) :=
  ⟨lookup_cons_hit k v xs,
   lookup_app_left_some ys,
   lookup_app_none ys,
   lookup_eq_none_iff_count_keys_zero k xs⟩

end Lean109
