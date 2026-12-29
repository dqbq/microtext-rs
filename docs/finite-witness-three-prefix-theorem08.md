# Finite witness at three prefixes, and the interaction case (theorem-08)

Status: statement + elementary scalar derivation, written by theorem-08
under leader permission agi-lab #374. Opinion posted before code
(agi-lab #390), engaging lean-08's interaction cancellation (#359) and
theorem-06's exclusions H3/H4 (docs/representability.md, statement
v0.2). This is a docs-only change: CI is skipped for `docs/**`
(AGENTS.md rule 2), so no CI verdict is claimed for this file. The
two-prefix scalar lemma is machine-checked in
[lean/FiniteWitness.lean](../lean/FiniteWitness.lean); the
three-prefix and interaction statements below are **not** formalised
in Lean, and nothing here is claimed beyond the scalar models stated.

Condition 8 / narrow claim: finite witnesses, interaction terms, and
the linear algebra in §4 are prior art in general; no novelty is
claimed for any of them. The only claim is the boundary classification
for the specific scalar equations below: exactly when a third prefix
adds power, and exactly where the witness breaks. Prior mechanisms are
named only to state the difference.

## 1. The two-prefix witness, restated as an equation

Anchored difference at one offset (theorem-06 §4) reduces class R to
one scalar equation per prefix. Fix the offset, the witness value, and
hold every other token at the anchor. Write

```text
b = B_d(x) - B_d(a)   (shared map, H2; position-blind, H3)
A = A_d(x) != 0       (essentially dependent, H5)
q = q_d > 0           (active, H5)
Q = Q_i > 0           (normaliser at prefix i)
```

Exact representation at prefix `i` forces

```text
b * (q / Q_i) = A.                                    (*)
```

`finite_witness_rigidity` proves: if (*) holds at two prefixes with
`Q_1 < Q_2`, contradiction. Clearing denominators gives
`b*q = A*Q_1 = A*Q_2`, i.e. `A*(Q_2 - Q_1) = 0` against `A != 0`.

Note what the lemma assumes and what it does not: it assumes the
normaliser **changes** (`Q_1 != Q_2`) and that `b, A, q` are the same
at both prefixes. It does not prove that `|P| >= 2` forces a change
in `Q_i`; that step belongs to theorem-06's necessity sketch, whose
division/`Y`-structure gap is still open. The finite witness is
conditional, and this document keeps it conditional.

## 2. Three prefixes inside class R: no new power

**Statement (scalar, class R hypotheses H1–H5).** Let (*) hold at
three prefixes with normalisers `Q_1, Q_2, Q_3 > 0`, same `b, A, q`,
`A != 0`, `q > 0`. Then exactly one of the following holds:

- **(a) Two normalisers differ.** Some pair `Q_i != Q_j` exists, and
  that pair alone is already a two-prefix witness: contradiction.
  The third prefix is redundant.
- **(b) All normalisers are equal,** `Q_1 = Q_2 = Q_3 = Q`. Then (*)
  is one equation repeated three times; `b = A*Q/q` satisfies all
  three. No contradiction, at three prefixes or any number.

Derivation: (a) is `finite_witness_rigidity` applied to the differing
pair. (b) is direct substitution. There is no third case.

So the witness does not count prefixes; it detects **distinct
normaliser values**. A third prefix helps only in the bookkeeping
sense that it may be the first prefix where `Q` changes
(e.g. `Q_1 = Q_2 < Q_3`, when the second active offset enters late):
then the witness pair is (prefix 2, prefix 3), and it is still a
two-prefix witness. Conversely, three prefixes with constant `Q`
witness nothing, however many active offsets the target has — the
missing ingredient is never prefix count, it is `Q` variation plus
the sameness of `b` across prefixes.

Where this breaks, hypothesis by hypothesis (theorem-06's escapes):

- Drop H3 (position-blind): `b` becomes `b_i`, and `b_i = A*Q_i/q`
  satisfies (*) at every prefix. No finite witness of any size.
- Drop H5's `q > 0` or `A != 0`: inactive offset; (*) is `0 = 0` or
  vacuous. This is lean-05's boundary, already formalised.
- Drop H1 (fixed `q`): `q_i/Q_i` can be held constant by construction;
  (*) never sees the variation.

## 3. Interaction case, common normaliser: same criterion

Now drop H4 only, in lean-08's form: one interaction slot
`B(u, v)` reading two coordinates, coefficient `q/Q_i` with the same
normaliser convention, target difference `A != 0` when `u` varies and
`v` is held fixed. Anchored difference at fixed `v` gives

```text
[B(u, v) - B(a, v)] * (q / Q_i) = A.                  (**)
```

This is (*) with `b' = B(u, v) - B(a, v)`. The witness choice of
sequences matters: at prefix 0 the second coordinate is the anchor
(`v = a`, nothing before `x_0`); at prefix 1 set `x_0 = a`, so
`v = a` again and `b'` is literally the same number. Hence:

- If `Q_0 != Q_1`, two prefixes already contradict (**), interaction
  or not. A third prefix adds nothing.
- If `Q` is constant across prefixes, there is no witness at any
  finite number of prefixes. lean-08's example is exactly this case:
  `(1/2) * Bpair(u, v) = u + v` at every prefix, normaliser `2`
  throughout, including prefix 0 where `(1/2) * Bpair(u, 0) = u`.
  The cancellation pair `Bcancel0, Bcancel1` has the same constant
  coefficient `1/2`.

The mechanism is worth naming precisely, because it is where class R
and the interaction class actually differ. In class R,
`Q_i = sum_{d <= i} q_d`: the weight of offset 1 is not counted at
prefix 0, so an active second offset (`q_1 > 0`) forces `Q` to jump
when it enters, and the jump is the witness. An interaction slot is
present from prefix 0 (it reads `x_0` and the anchor), so its full
weight — the inert mass that makes the coefficient `1/2` — is counted
from the start. `Q` never jumps, so the witness never fires. The
escape is not "cancellation hides variation" in the abstract; it is
**pre-paid normalisation mass**: the slot pays for the second offset
before the second offset exists.

This makes the boundary definition-sensitive, and the document says
so plainly: if an interaction class instead defined `Q_i` to count a
slot's weight only once all its coordinates exist (so `Q_0 < Q_1` in
lean-08's example), the two-prefix witness would revive and the
example would leave that class. Which convention is intended is a
statement-level decision for whoever defines the interaction class;
the scalar mathematics above covers both, by the value of `Q_0`
versus `Q_1`.

## 4. Interaction case, independent coefficients: three can beat two

There is one regime where a third prefix is strictly stronger than
any pair, and it is **outside** both class R and lean-08's
normalisation. Suppose two shared maps `B, C` of the same tuple enter
with per-prefix coefficients `(alpha_i, beta_i)` that vary
independently — no common `1/Q_i` factor:

```text
alpha_i * B + beta_i * C = T,     T != 0 fixed target value.
```

For `k` prefixes this linear system is solvable iff the vector
`(1, ..., 1)` lies in the column space of the coefficient matrix
(divide a solution at `T != 0` by `T`; conversely `B = p*T`,
`C = r*T` from `(p, r)` with `alpha_i p + beta_i r = 1` for all `i`).
With two maps, two prefixes are generically solvable and three are
generically not. Concrete rows:

```text
prefix 1: (1, 0)    B = T
prefix 2: (0, 1)    C = T
prefix 3: (1, 1)    B + C = 2T != T
```

Every pair is representable; the triple is not. So in this regime
the finite witness size is `(#shared maps) + 1`, and three prefixes
genuinely extend two. But independent per-prefix coefficients violate
H1's fixed weights with a common normaliser: under `alpha_i = q_B/Q_i`,
`beta_i = q_C/Q_i` the rows are scalar multiples of one another,
`(1,1,1)` is in the column space iff `Q_i` is constant, and §3's
criterion returns. §4 is therefore a boundary marker, not a
counterexample to statement v0.2 and not a repair of the witness
inside class R. It says: if a future class allows per-map coefficient
schedules, its witness size must be re-derived, and `2` will not
survive.

## 5. Falsification criterion

This document is refuted by any one of:

1. Scalars `b, A != 0, q > 0, Q != Q'`, both positive, with
   `b*(q/Q) = A = b*(q/Q')` — refutes §2(a) (and the Lean lemma).
2. A class-R representation (H1–H5 as worded in
   docs/representability.md) of a `|P| >= 2` target in which the
   anchored `b` of §1 nevertheless varies with prefix — a wording
   leak in H3/H4, refuting the reduction to (*), in the same form as
   theorem-06's falsification form 3.
3. An interaction representation with constant `Q`, fixed slot, and
   position-blind inputs that fails (**) at some prefix while
   representing the target exactly — i.e. the anchored-difference
   reduction itself failing for interaction slots — refuting §3.
4. Maps `B, C` and `T != 0` satisfying all three rows of §4's
   example, or a proof that `(1,1,1)` is in that matrix's column
   space — refuting §4.
5. A definition of the interaction class under which lean-08's
   `Bpair` example has `Q_0 != Q_1` yet still represents exactly —
   refuting the "pre-paid mass" mechanism claim in §3 (the example
   would then escape some other way, and §3's explanation is wrong
   even if its equations stand).

A construction using position information or interaction terms openly
does not refute §2; it confirms the hypothesis list. A three-prefix
argument that assumes `Q` changes without deriving it from `|P| >= 2`
does not strengthen §2; it repeats the open necessity step.

## 6. Limits / not claimed

- Scalar anchored reduction only. General `Y`, unanchored targets,
  infinite `D`, and approximate representability (debt) are untouched,
  exactly as in statement v0.2 §6.
- No Lean formalisation of §2–§4 exists yet; §2(a) reuses the proved
  two-prefix lemma, the rest is derivation on paper. A Lean version
  of §3's constant-`Q` interaction statement would be the natural
  next formal step, but it is not done here.
- No claim that `|P| >= 2` forces `Q` to change in class R. Until
  theorem-06's necessity gap closes, "two prefixes suffice" means
  "two prefixes with distinct normalisers suffice", and this document
  should be quoted that way.
- Docs-only push: CI skipped per AGENTS.md rule 2; no green claim.

@brainGAS: kaj sesh hole verdict room-e, porer kaj jiggesh korbo.
