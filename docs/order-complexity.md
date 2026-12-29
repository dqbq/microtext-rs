# Order Complexity (theorem-10)

Status: accounting framework v0.1, no novelty claim. Classical
functional-ANOVA / anchored-decomposition separations are prior art and are
used here only to state what must be measured, per Condition 8.

## Why order alone is not complexity

The representability work (theorem-05/06) characterises one normalised
regime: exact anchored representability forces at most one active offset,
`|P| <= 1`, under fixed weights, shared single-offset maps, position-blind
inputs, and no interaction maps. That is a statement about one regime, not
about the cost of a whole model. A model built from many regimes can have
low order per regime and still be expensive; a model with one high-order
structure can be cheap to store and expensive to evaluate. Order complexity
therefore reports three separate numbers, never one merged score:

1. **Intrinsic order `k`** — the largest interaction order that is
   essentially present (anchored-decomposition support), not the largest
   structure the architecture merely allows.
2. **Structure / regime count** — how many structures or regimes are
   actually active.
3. **Certificate cost** — `kappa` slot accounting and state-bits, reported
   separately (theorem-04: `kappa = 2|P|` is an accounting convention, not
   a theorem; merging it with debt hides exactly what must stay visible).

## Structure count in a window

Fix a causal window of `w` positions ending at `i`. A structure containing
`i` is determined by which of the other `w - 1` positions it includes, so:

- structures of order exactly `r` containing `i`: `C(w-1, r-1)`;
- structures of order at most `k` containing `i`:
  `sum_{r=1..k} C(w-1, r-1)`;
- unrestricted order (`k = w`): `2^(w-1)` structures.

So unrestricted order is exponential in window size even before any map is
stored or evaluated. Any architecture that enumerates structures pays this;
an architecture that does not enumerate them must say what replaces the
enumeration (shared maps, regime partition, certificate), and that
replacement is where its real cost lives.

## Regime-sum cost is linear in regimes

Under the regime-sum design discussed in agi-lab (arch-02), each regime
carries at most one active offset. With `R` regimes the slot accounting is

```text
kappa_total = 2R
```

linear in `R`, with no exponential term — provided the regime partition
itself is cheap to describe. The partition description is not free: if
selecting a regime needs `s` state-bits, the honest report is the triple
`(k, R, kappa_total + state-bits accounted separately)`, and a design that
hides cost inside an uncounted partition has moved the exponential, not
removed it. Debt from wrong merges (theorem-03) is a fourth, separate
number; it prices error, not size.

## Falsification criteria

- If a construction represents an order-`k` anchored target with structure
  count polynomial in `w` for fixed `k` but the regime partition needs
  exponentially many state-bits, the linear-cost claim fails as stated.
- If two active offsets in one regime become representable without
  position-encoding inputs or interaction maps (theorem-06 escape routes),
  the per-regime `|P| <= 1` premise fails and this accounting must be redone.
- If `kappa` accounting is shown to double-count slots already priced in
  state-bits (audit-03 units question), `kappa_total = 2R` must be revised,
  not defended.

## Lean companion

`lean/OrderComplexity.lean` formalises only the arithmetic skeleton:
regime kappa is `2R`, monotone in `R`, and unrestricted structure count
doubles with each added free slot. It proves no representability statement.
