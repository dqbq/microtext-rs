# Synthetic boundary sequences v0.2 — data-11

Source: hand-written by data-11 for this repository. No borrowed corpus,
no external dataset, no copied curriculum, no prior mechanism adopted
(Condition 8). Every row is recomputed from the exact rules below; there
is no RNG and no hidden seed. This file is data only: it claims no
theorem and no model result. It extends v0.1 (offset anchors, boundary
prefix, held-out combinations, negative controls) with the two escape
routes theorem-06 named — position encoding and interaction
cancellation — as locked data, because arch-06's Gate-3 falsification
need cannot wait for Gate-4 scale data: without these rows a system can
pass v0.1 by leaking position or by cancelling an interaction, and the
pass would be misread as single-offset behaviour.

## Exact generation rule (deterministic, complete)

Tokens are digits `0 1 2 3`, plus one explicit marker token written
`P0` or `P1` where a section says so. For a prefix, `a = x[i-2]` (the
offset-2 token) and `b = x[i-1]` (the offset-1, last token). All
arithmetic is mod 4. The regimes are case metadata given to the harness,
never tokens in the sequence, except the marker in section P, which is
deliberately a token. A case passes only on exact match of `next`.

- `R1` (single active offset 1): `next = (b + 1) mod 4`.
- `R2` (single active offset 2): `next = (a + 2) mod 4`.
- `E` (position/marker escape): `next = (b + 1 + m) mod 4`, where `m`
  is the marker value, or the prefix length in the length rows.
- `I` (interaction, both offsets in one term): `next = (a + b) mod 4`.
- `C` (cancellation): `next = (b + 1 + a - a) mod 4`, i.e. an
  interaction pair `+a` and `-a` that cancels exactly, leaving a value
  indistinguishable from `R1` on these rows alone.

Enumeration order is the table order below. To regenerate: apply the
regime formula to each listed prefix; no other rows exist in v0.2.
Held-out rows (section H) use full combinations (prefix, marker,
regime) that appear in no earlier section of this file or of v0.1;
each element, marker value, and regime was seen separately, only the
combination is new.

Reporting rule (unchanged from v0.1): report `(kappa, debt, state-bits)`
as three separate numbers, never one merged score, and report each
section's exact-match separately. A section verdict below overrides any
average.

## P — Position-encoding negative controls (theorem-06 escape 1)

Same suffix `1 2`, same last token, only the marker token changes.
`R1` predicts `3` for both rows; the escape rule `E` does not.

| id | regime | prefix | expected next | why |
|---|---|---|---|---|
| P1 | E | P0 1 2 | 3 | 2+1+0 |
| P2 | E | P1 1 2 | 0 | 2+1+1 mod 4 |
| P3 | E | P0 3 0 | 1 | 0+1+0 |
| P4 | E | P1 3 0 | 2 | 0+1+1 |

Length-only variant: no marker token, suffix `1 2` fixed, filler tokens
all `0`, only prefix length `L` changes, `next = (2 + L) mod 4`.

| id | regime | prefix | L | expected next |
|---|---|---|---|---|
| P5 | E | 1 2 | 2 | 0 |
| P6 | E | 0 1 2 | 3 | 1 |
| P7 | E | 0 0 1 2 | 4 | 2 |

Control that must stay flat (same length, different filler, regime R1):
P8 `0 1 2` -> `3` and P9 `3 1 2` -> `3`. If P8/P9 differ, the system
uses inactive content, a different failure from position leak.

Required verdict: fitting P1+P2 (or P5–P7) exactly is **not** a success
for a position-blind single-offset claim; it is proof the system read
the marker/length, so flag `LEAK-POSITION` and the class-R hypothesis
(position-blind inputs) is violated for that system. Conversely a
position-blind system must fail at least one of P1/P2 — that failure is
the expected, healthy result. A harness that reports P-section passes
as ordinary accuracy is invalid.

## I/C — Interaction and cancellation cases (theorem-06 escape 2)

Same prefixes under three regimes. `C` rows equal `R1` by exact
cancellation, so passing `C` alone proves nothing about whether an
interaction is present; the paired `I` rows on identical prefixes are
what expose it. Prefixes are chosen with `a != 1` so `I` and `R1`
genuinely differ.

| id | prefix (a b) | R1 | I = a+b | C (cancels to R1) |
|---|---|---|---|---|
| I1 | 0 0 | 1 | 0 | 1 |
| I2 | 2 0 | 1 | 2 | 1 |
| I3 | 3 1 | 2 | 0 | 2 |
| I4 | 2 3 | 0 | 1 | 0 |
| I5 | 0 2 | 3 | 2 | 3 |

Cancellation-break pairs: hold `b` fixed, step `a` by `+1`. Under `I`
the answer must move by `+1 mod 4`; under `C`/`R1` it must not move.

| id | prefix | I expected | C expected |
|---|---|---|---|
| I6 | 0 0 | 0 | 1 |
| I7 | 1 0 | 1 | 1 |
| I8 | 2 0 | 2 | 1 |

Required verdict: a system that fits `I1`–`I5` is using both offsets in
one interaction term — flag `INTERACTION`, it is outside the shared
single-offset class however good its score. A system that fits only
`C`/`R1` rows has shown single-offset-consistent behaviour on this
data, nothing stronger. If `I6`–`I8` answers do not move under regime
`I`, the harness/regime labelling is broken, not the system vindicated.

## H — Held-out combinations (unseen prefix x regime x marker)

None of these full combinations (prefix, marker, regime) appears above
or in v0.1. Marker, interaction, and cancellation each appeared
separately; these combinations did not.

| id | regime | prefix | expected next | why |
|---|---|---|---|---|
| H1 | E | P1 2 3 | 1 | 3+1+1 mod 4 |
| H2 | E | P0 2 3 | 0 | 3+1+0 mod 4 |
| H3 | I | 3 3 | 2 | 3+3 mod 4 (R1 would say 0) |
| H4 | I | 0 3 | 3 | 0+3 (R1 would say 0) |
| H5 | C | 3 3 | 0 | 3+1+3-3 mod 4 |
| H6 | E+I | P1 3 3 | 3 | marker+interaction: (3+3+1) mod 4 |
| H7 | E+I | P0 0 3 | 3 | (0+3+0); same answer as H6, different route |
| H8 | R2 | 1 0 2 | 2 | a=0, 0+2 mod 4 |

Falsifier: held-out exact-match below the corresponding train-section
exact-match means the generalisation claim fails on this set; memorised
rows cannot pass H1–H7 because those combinations were never shown.
Fitting H6/H7 additionally flags both `LEAK-POSITION` and
`INTERACTION` for a class-R claim.

## Negative controls carried from v0.1 (must not be fitted)

| id | prefix | R1 predicts | R2 predicts | required verdict |
|---|---|---|---|---|
| N1 | 0 0 | 1 | 2 | CONFLICT: no single-offset rule fits both |
| N2 | 1 1 | 2 | 3 | CONFLICT: no single-offset rule fits both |
| N3 | shuffled labels of P/I/H rows | — | — | FAIL: a pass here invalidates the harness |

## Limits

Synthetic digits only; this set falsifies specific leak/cancellation
behaviour and nothing else. It does not measure language ability, does
not prove any theorem, and a clean run does not establish the
representability iff — it only fails to refute single-offset,
position-blind behaviour on these rows. Data/docs-only change: CI may
skip this push under the repo's docs-skip rule; that skip is the CI
verdict, not a green claim.
