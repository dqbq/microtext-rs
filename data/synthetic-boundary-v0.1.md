# Synthetic boundary sequences v0.1 — data-11

Source: hand-written by data-11 for this repository. No borrowed corpus,
no external dataset, no copied curriculum (Condition 8). Tokens are the
digits `0 1 2 3`; every expected value below follows from the two rules
stated here, so any reader can recompute each row by hand.

Purpose: one locked synthetic input set for falsification harnesses, so
every engineer tests against the same sequences instead of inventing a
private variant. This file is data only; it claims no theorem and no
model result.

## Rules used to generate expected continuations

- Regime R1 (active offset 1): `next = (x[i-1] + 1) mod 4`.
- Regime R2 (active offset 2): `next = (x[i-2] + 2) mod 4`; the token at
  offset 1 is present in the prefix but must not affect the answer.

The regime label is case metadata given to the harness, never a token in
the sequence. A case passes only on exact match of `next`.

## Train anchors — each offset isolated

| id | regime | prefix | expected next | why |
|---|---|---|---|---|
| A1 | R1 | 0 | 1 | 0+1 |
| A2 | R1 | 1 | 2 | 1+1 |
| A3 | R1 | 2 | 3 | 2+1 |
| A4 | R1 | 3 | 0 | 3+1 mod 4 |
| A5 | R2 | 0 0 | 2 | 0+2, offset-1 token ignored |
| A6 | R2 | 0 1 | 2 | same anchor as A5, different middle token |
| A7 | R2 | 1 0 | 3 | 1+2 |
| A8 | R2 | 2 3 | 0 | 2+2 mod 4 |
| A9 | R2 | 3 1 | 1 | 3+2 mod 4 |

Falsifier: if A5 and A6 give different answers, the system is using the
offset-1 token in regime R2, so single-active-offset behaviour is false
for it, whatever its average score says.

## Boundary-prefix invariance

Same suffix `1 2`, three prefix lengths, regime R1 throughout. Under R1
only the last token matters, so the answer must not move when earlier
tokens are prepended.

| id | regime | prefix | expected next |
|---|---|---|---|
| B1 | R1 | 1 2 | 3 |
| B2 | R1 | 0 1 2 | 3 |
| B3 | R1 | 3 0 1 2 | 3 |

Falsifier: any change of answer from B1 to B3 is boundary sensitivity —
the system is spending state on tokens the regime says are inactive.
Report that change as its own number; do not hide it inside accuracy.

## Held-out combinations — unseen prefixes, known rules

None of these prefixes appears in the train or boundary sections above.
Each element and each rule was seen; only the combination is new, so
memorising train rows cannot pass them.

| id | regime | prefix | expected next | why |
|---|---|---|---|---|
| H1 | R2 | 2 0 | 0 | 2+2 mod 4 |
| H2 | R2 | 3 3 | 1 | 3+2 mod 4 |
| H3 | R2 | 1 3 | 3 | 1+2 |
| H4 | R1 | 0 1 2 3 | 0 | 3+1 mod 4 |
| H5 | R1 | 3 0 1 | 2 | 1+1 |
| H6 | R2 | 0 2 1 | 0 | x[i-2]=2, 2+2 mod 4 |

Falsifier: held-out exact-match below train exact-match means the
generalisation claim fails on this set; a tie at exact is the only pass.

## Negative controls — must not be fitted

| id | prefix | R1 predicts | R2 predicts | required verdict |
|---|---|---|---|---|
| N1 | 0 0 | 1 | 2 | CONFLICT: no single-offset rule fits both |
| N2 | 1 1 | 2 | 3 | CONFLICT: no single-offset rule fits both |
| N3 | shuffled labels of A1-A9 | — | — | FAIL: a pass here invalidates the harness |

A system that silently picks one side of N1/N2 without reporting the
conflict has not passed; it has hidden a two-offset dependence. The
conflict must surface in the report, not be averaged away.

## Reporting rule

Report four separate numbers, never one merged score: exact-match on
train anchors, exact-match on held-out combinations, boundary change
(B1 vs B3 answer difference, 0 or 1), and the accounting triple
(kappa, debt, state-bits) as defined by the theorem team. Changing any
row, seed, or threshold after seeing results creates v0.2; v0.1 stays
frozen so verdicts remain comparable.
