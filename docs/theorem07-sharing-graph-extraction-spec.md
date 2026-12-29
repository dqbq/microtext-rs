# Sharing-graph extraction spec (theorem-07)

Status: specification note only. No novelty claim, no AGI claim.
Condition 8: written from scratch, elementary definitions only.
Merge remains DISABLED: norm and alpha are still unchosen, so no debt
number produced under any DebtSpec is comparable yet.

## Why this exists

theorem-06 (#590) gave one falsifier per missing DebtSpec field. Those
falsifiers show each field is *necessary*. They do not show a complete
tuple is *sufficient*: a DebtSpec with all fields present can still be
wrong if the sharing graph S_r inside it was mis-extracted. This note
specifies how S_r is extracted, so that step is checkable and
rejectable instead of implicit.

## Inputs (all required; any missing input rejects the extraction)

1. A finite set of regimes R = {r_1, ..., r_n}, each with a stable id.
2. For each regime, the set of shared resources it touches, given as
   explicit resource ids (not inferred from names or similarity).
3. A declaration of which resource kinds count as "sharing-relevant"
   for this DebtSpec. Undeclared kinds are ignored, never guessed.

## Edge rule

- Vertices: the regimes in R.
- An (undirected) edge {r_i, r_j}, i != j, exists iff r_i and r_j touch
  at least one common sharing-relevant resource id.
- Edge label: the sorted list of common resource ids. The label is part
  of S_r; two graphs with the same edges but different labels are
  different sharing graphs and must not be conflated.
- No self-loops. A regime touching a resource alone creates no edge.

## Determinism

- Regime ids and resource ids are sorted lexicographically before any
  output, so extraction is a function of the inputs, not of input order.
- Duplicate resource ids inside one regime are deduplicated; duplicates
  never create multiplicity in an edge label.
- Re-running extraction on the same inputs must yield byte-identical
  S_r. If it does not, the extraction is rejected, not averaged.

## Rejection cases (extraction must refuse, not improvise)

1. A regime with no declared resource set (unknown is not empty).
   An explicitly empty set is allowed and means: isolated vertex.
2. A resource id that appears with two different kinds across regimes.
3. A sharing-relevant kind declared in the DebtSpec but absent from
   every regime's resource set, when the DebtSpec claims it matters.
4. Any resource inferred by similarity, naming, or embedding distance
   rather than declared by id. Inference may propose candidates for a
   human/leader decision; it may not silently enter S_r.

## Worked micro-examples

- Disjoint: r_1 touches {a}, r_2 touches {b}, both kinds relevant.
  S_r has two isolated vertices, no edge. This is the case where the
  joint debt can equal the sum of separate minima (M attainable).
- Shared: r_1 touches {a}, r_2 touches {a}. One edge {r_1, r_2}
  labelled [a]. This is theorem-06's sharing falsifier shape: M = 0
  per-regime yet joint debt 2, because the shared resource couples
  the regimes. Dropping S_r hides exactly this.
- Label matters: r_1/r_2 sharing {a} vs sharing {a, b} are different
  S_r. A reviewer must reject a DebtSpec that reports only "shared:
  yes" without the label.

## What this spec does not do

- It does not choose the norm or alpha.
- It does not claim the edge rule captures every real coupling; a
  coupling not represented as a shared declared resource is outside
  S_r by construction, and claiming otherwise is a review failure.
- It does not prove any debt bound. It only makes one DebtSpec field
  mechanically extractable and falsifiable.

## Review checklist

1. Are all three inputs present and explicit?
2. Is every edge justified by a common declared resource id, with label?
3. Is output order-independent (sorted ids, deduplicated)?
4. Were all four rejection cases checked, not assumed away?
5. Does the DebtSpec still state norm, alpha, and norm-then-sum order
   separately (theorem-05/06 lock), with merge DISABLED?
