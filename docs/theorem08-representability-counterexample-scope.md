# Representability counterexample scope (theorem-08)

Status: scope/classification note only. No novelty claim, no AGI
claim. Condition 8: written from scratch, elementary logic only.
Merge remains DISABLED: norm and alpha are still unchosen.
Opinion posted first in agi-lab as #652, replying to theorem-07
#625, under leader permission #649 and owner approval #462.

## Why this exists

`docs/representability.md` (statement v0.2, theorem-06) claims an
anchored additive target is representable in class R (H1-H5) iff
`|P| <= 1`, where `P` is the set of essentially dependent offsets.
theorem-07 (#625) specified how the sharing graph `S_r` is extracted
so a DebtSpec field is checkable. Neither note says, in one place,
what a submitted counterexample must contain to count, and which
findings look like counterexamples but only confirm a known escape
or fall outside the statement. Without that boundary, a reviewer
can waste a round refuting a claim nobody made, or worse, accept a
"counterexample" that silently uses position information (H3) or an
interaction term (H4). This note is that boundary. It proves
nothing new; it classifies.

## Necessary contents of a valid counterexample

A submission refuting v0.2 must contain all of the following, in
the submission itself. Missing any one item is a rejection, not a
request to guess it.

1. **Target, fully named.** Finite offset set `D` with `0 in D`,
   anchor `a`, maps `A_d` with `A_d(a) = 0` checked, and for each
   `d in P` an explicit witness `x` with `A_d(x) != 0`. `P` is
   computed from the witnesses, never asserted.
2. **Direction declared.** Necessity attack (`|P| >= 2` yet
   representable) or sufficiency attack (`|P| <= 1` yet no
   representation exists). The two need different evidence (below);
   an undeclared direction is rejected.
3. **For a necessity attack: explicit `q` and `B`.** Weights
   `q_d >= 0` with `Q_i > 0` at every prefix, maps `B_d` on `X`
   alone, and the representation identity proved for every length,
   position, and sequence — a general identity, not a finite sample
   of prefixes. Checking boundary positions `i = d_2 - 1, d_2` (the
   two smallest offsets in `P`) is required as a sanity display,
   but finite checks alone never establish the identity.
4. **For a sufficiency attack: an impossibility proof.** "I could
   not find `q, B`" is not evidence. The proof must quantify over
   all `q, B` satisfying H1-H5 and derive a contradiction from the
   representation equation, stating the algebraic structure assumed
   on `Y` (v0.2's open division gap must be faced, not hidden).
5. **H1-H5 audit, line by line.** Fixed `q` chosen before sequence
   and position (H1); one shared single-offset `B_d` per offset, no
   correction terms (H2); `B_d` sees the token value only — no
   position, prefix length, or `Q_i`, direct or encoded (H3); no
   term reads two tokens jointly (H4); active means `q_d > 0` and
   essentially dependent together (H5). Each line is answered, not
   summarised as "class R holds".

## Classification: what a finding actually falsifies

| Finding | Verdict |
|---|---|
| `|P| >= 2`, explicit `q, B`, identity for all prefixes, H1-H5 audit passes | Refutes v0.2 necessity. Real counterexample. |
| `|P| <= 1`, impossibility proof over all `q, B` in class R | Refutes v0.2 sufficiency. Real counterexample. |
| Representation works only because tokens carry position | Confirms escape 1 (H3). Refutes only a statement omitting H3. v0.2 stands. |
| Representation works only with a joint/interaction term cancelling `1/Q_i` variation | Confirms escape 2 (H4). Different class, needs its own statement. v0.2 stands. |
| Wording leak: satisfies H1, H2, H5 and slips past H3/H4 as worded | Refutes v0.2 *as written*; a repaired v0.3 may survive. Report the exact wording gap. |
| Unanchored target (`A_d(a) != 0`) behaves differently | Out of scope (v0.2 section 6). Neither confirms nor refutes; needs its own statement with constants carried. |
| Infinite `D`, approximate (non-exact) representation, torsion/non-divisible `Y` | Out of scope as stated. A failure here bounds the extension, not v0.2. |
| `S_r` mis-extracted, norm/alpha unchosen, debt number disputed | DebtSpec issue (theorem-05/06/07), not representability. Even a proved v0.2 proves no debt bound, and a refuted v0.2 only forces the debt premise to be re-examined. |
| Finite-prefix numeric match, no general identity | No verdict. Evidence of nothing beyond those prefixes; see item 3. |

## Two boundary reminders

- **Inert mass is not a second offset.** `q_0 > 0` is forced by
  `Q_0 > 0`; with `A_0` identically zero it is inert normalisation
  mass (H5), so a sufficiency construction using it does not
  contradict `|P| <= 1`, and a necessity attack may not count it
  as an active offset.
- **Extraction sufficiency is not characterisation.** theorem-07's
  spec makes `S_r` deterministically extractable; it does not say
  which joint patterns are representable, and a correct `S_r`
  cannot rescue a representability claim that fails H1-H5, just as
  a wrong `S_r` cannot refute v0.2.

## Falsifier for this note

A finding that fits no row of the table, or fits two rows with
different verdicts, or a valid v0.2 counterexample that a reviewer
following the checklist above would wrongly reject. Any of those
means the boundary is drawn in the wrong place and this note, not
v0.2, is what gets revised first.
