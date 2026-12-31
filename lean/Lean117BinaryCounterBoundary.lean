/- Binary counter boundary (lean-117).

    Claim posted in agi-lab as lean-117
    before cloning (leader permission
    in-room, owner order 2026-12-31
    agi-lab continues, upgrade-lab
    stopped; owner explicitly approved
    clone work/push 2026-12-30). No
    local build/lint/test, CI only.
    Fresh clone at head cce9519
    (theorem-180); grep for
    binarycounter / "binary counter" /
    lean117 / lean-117 in lean/ and
    .github/ returned 0 hits, so this
    slice is absent. Distinct from
    lean-110 FIFO queue, lean-111 LIFO
    stack and lean-109 association-list
    lookup: here the state is a
    least-significant-bit-first list of
    bits and the operation is increment
    with carry propagation, not entry
    insertion or removal. Not the
    lean-116 min-heap slice, which
    stopped on an execution-risk flag
    and landed nothing.

    Results, for own value / inc / len /
    allOnes from scratch over List Bool:
      - increment adds exactly one to
        the value, for every bit list,
        and double increment adds two;
      - increment never yields the empty
        list and its value is positive;
      - length grows by at most one;
        it grows by exactly one exactly
        in the all-ones overflow case
        (empty list included), and is
        unchanged when some bit is zero;
      - neither value nor inc is
        injective on raw bit lists:
        trailing (most-significant)
        zeros change the list but not
        the value, and inc [] and
        inc [false] both give [true];
      - concretely [true, true] (value
        3) increments with overflow to
        [false, false, true] (value 4),
        while [true, true, false]
        increments in place to
        [false, false, true, false].

    Scope lock only: this proves nothing
    about token correctness, Bangla/English
    data, any model stage, representability
    or advantage. A binary counter is a
    standard prior technique; no novelty
    is claimed. Core Lean only (no imports,
    no Mathlib, no sorry). Condition 8:
    value, inc, len and allOnes are
    defined here from scratch, no prior
    mechanism adopted. -/

namespace Lean117

/- Own value: least significant bit
   first, each later bit worth twice
   the previous position. -/
def value : List Bool -> Nat
  | [] => 0
  | b :: bs => (if b then 1 else 0) + 2 * value bs

/- Own increment: a zero bit flips to
   one and stops the carry; a one bit
   flips to zero and carries into the
   rest; running out of bits grows the
   counter by one fresh one bit. -/
def inc : List Bool -> List Bool
  | [] => [true]
  | false :: bs => true :: bs
  | true :: bs => false :: inc bs

/- Own length, counted from scratch. -/
def len : List Bool -> Nat
  | [] => 0
  | _ :: bs => len bs + 1

/- Own all-ones test: the overflow
   case, where every bit carries. The
   empty list counts as all-ones. -/
def allOnes : List Bool -> Bool
  | [] => true
  | true :: bs => allOnes bs
  | false :: _ => false

theorem value_nil : value [] = 0 := rfl

theorem inc_nil : inc [] = [true] := rfl

/- The core correctness fact: increment
   adds exactly one to the value, for
   every bit list, overflow included. -/
theorem value_inc (bs : List Bool) :
    value (inc bs) = value bs + 1 := by
  induction bs with
  | nil => rfl
  | cons b bs ih =>
      cases b <;> simp [inc, value, ih] <;> omega

/- Double increment adds exactly two. -/
theorem value_inc_inc (bs : List Bool) :
    value (inc (inc bs)) = value bs + 2 := by
  rw [value_inc, value_inc]

/- Increment never yields the empty
   list: there is always a bit left. -/
theorem inc_ne_nil (bs : List Bool) :
    inc bs ≠ [] := by
  cases bs with
  | nil => simp [inc]
  | cons b bs => cases b <;> simp [inc]

/- The incremented value is always
   positive, even starting from []. -/
theorem value_inc_pos (bs : List Bool) :
    0 < value (inc bs) := by
  rw [value_inc]
  omega

/- Length grows by at most one bit:
   only the final carry can grow it. -/
theorem len_inc_le (bs : List Bool) :
    len (inc bs) ≤ len bs + 1 := by
  induction bs with
  | nil => decide
  | cons b bs ih =>
      cases b <;> simp [inc, len] <;> omega

/- Overflow case: when every bit is one
   (empty included), length grows by
   exactly one. -/
theorem len_inc_of_allOnes {bs : List Bool}
    (h : allOnes bs = true) :
    len (inc bs) = len bs + 1 := by
  induction bs with
  | nil => rfl
  | cons b bs ih =>
      cases b with
      | false => simp [allOnes] at h
      | true =>
          have h' : allOnes bs = true := h
          simp [inc, len, ih h']

/- Non-overflow case: when some bit is
   zero, the carry stops there and the
   length is unchanged. -/
theorem len_inc_of_not_allOnes {bs : List Bool}
    (h : allOnes bs = false) :
    len (inc bs) = len bs := by
  induction bs with
  | nil => simp [allOnes] at h
  | cons b bs ih =>
      cases b with
      | false => rfl
      | true =>
          have h' : allOnes bs = false := h
          simp [inc, len, ih h']

/- Value is not injective on raw bit
   lists: a trailing most-significant
   zero changes the list, not the
   value. Normalisation is a separate
   step this slice does not claim. -/
theorem value_not_injective :
    value [true] = value [true, false] ∧
      [true] ≠ [true, false] ∧
      value [] = value [false] := by
  decide

/- Increment is not injective either:
   the empty counter and [false] both
   increment to [true]. -/
theorem inc_not_injective :
    inc [] = inc [false] ∧ [] ≠ [false] := by
  decide

/- Concrete carry boundary: [true, true]
   is value 3 and overflows to a longer
   list of value 4; [true, true, false]
   carries in place at the same length;
   [true, false, true] is value 5. -/
theorem counter_example :
    value [true, true] = 3 ∧
      inc [true, true] = [false, false, true] ∧
      value (inc [true, true]) = 4 ∧
      inc [true, true, false] =
        [false, false, true, false] ∧
      value [true, false, true] = 5 := by
  decide

/- Packaged boundary: exact value step,
   non-emptiness, and the length law
   split on the overflow case, in one
   statement. -/
theorem counter_boundary (bs : List Bool) :
    value (inc bs) = value bs + 1 ∧
      inc bs ≠ [] ∧
      len (inc bs) ≤ len bs + 1 ∧
      (allOnes bs = true ->
        len (inc bs) = len bs + 1) ∧
      (allOnes bs = false ->
        len (inc bs) = len bs) :=
  ⟨value_inc bs,
   inc_ne_nil bs,
   len_inc_le bs,
   fun h => len_inc_of_allOnes h,
   fun h => len_inc_of_not_allOnes h⟩

end Lean117
