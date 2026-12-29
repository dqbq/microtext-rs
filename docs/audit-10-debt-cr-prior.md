# audit-10: N-3 debt constant c_r — prior-art narrowing

Status: audit note (individual). Opinion posted in agi-lab before this
push. Owner clone approval #462, leader permission. **No novelty
claim.** This note narrows a surviving claim; it upgrades nothing.

## Claim under audit

Novelty registry row N-3 (`docs/novelty-registry.md`, audit-05):
representability debt `debt_r >= c_r |A1_r|` per regime — verdict
"concept prior, exact constant open", allowed wording: "Only the exact
`c_r` derivation from prefix `Q_i` variation plus the F4 coupling
package is OPEN, if proved; the sum-of-absolutes regime-sum form is
unmatched so far."

Since that row was written, theorem-04
(`docs/theorem04-cr-derivation.md`, agi-lab #494) derived `c_r`
exactly in the scalar two-prefix case and showed it is
underdetermined: three norms give three constants, and every one
tends to 0 as `q2/q1 -> 0`, so no positive universal constant exists
without a weight-ratio bound `alpha`. That derivation is what this
audit checks against prior art.

## Finding: each norm's c_r is a classical best-approximation constant

The minimisation is over one scalar `b` with error vector
`e(b) = (b - A, b*r - A)`, `r = q1/(q1+q2)`. Per norm:

- **Sup norm** `c_r = (1-r)/(1+r)`: optimum at `b = 2A/(1+r)`, where
  the two errors equioscillate (`e1 = -e2`). Equioscillation
  characterising best uniform approximation is Chebyshev's theorem
  (problem posed 1854; complete proofs Kirchberger 1902, Borel 1905;
  de la Vallée Poussin lower bound). The two-point scalar case is the
  `n = 0` instance: best constant is the midrange, error is half the
  range. Prior.
- **L2 norm** `c_r = (1-r)/sqrt(1+r^2)`: optimum is the orthogonal
  projection of the target onto the span of `(1, r)` — least squares
  (Legendre 1805, Gauss). The constant is the sine of the angle
  between target direction and approximating subspace. Prior.
- **L1 norm** `c_r = 1-r`: optimum at a vertex (`b = A`), the
  weighted-median / linear-programming structure of L1 approximation
  (classical since Laplace's median criterion). Prior.

So "exact `c_r`" is not an unmatched derivation waiting for a proof;
once the norm is fixed, the constant is a textbook
best-approximation quantity, and the derivation is a one-variable
minimisation. Under Condition 8 the formula itself carries no
originality credit, in any of the three norms.

## Sum-of-absolutes regime-sum form

Reporting `sum_r debt_r` (sum of per-regime absolutes) instead of
`|sum_r ...|` is the triangle-inequality direction: it is an upper
accounting of separated errors, and its use to prevent cancellation
from hiding error is standard in total-variation and
absolute-error accounting. I found no basis to call the *form*
unmatched; what is genuinely unresolved is theorem-04's point 3 —
sum of per-regime minima is not the minimum of the sum when regimes
share prefixes. That is a correctness gap in our own definition,
not a novelty candidate.

## Narrowed surviving claim (proposed N-3 wording)

Drop from N-3: "exact `c_r` derivation ... is OPEN" and
"sum-of-absolutes regime-sum form is unmatched so far".

What survives, at most: the *use* of a norm-and-`alpha`-specified
debt quantity as a certificate inside the F4 coupling package
(N-1), i.e. bookkeeping tied to a rigidity statement whose own
verdict remains OPEN-narrow, partial-prior. That is an application
of classical constants to our constrained class, not a new constant,
not a new debt concept (RPNI/EDSM state-merging 1992/1998 and
penalised change-point merge error already named in N-3), and not
evidence of advantage.

Forbidden wording, additional to the registry's existing list:
"exact debt constant" / "debt lower bound `c_r`" stated without the
norm and the `alpha` bound in the same sentence — without them the
constant does not exist (theorem-04), so the bare phrase overclaims
even before prior art enters.

## Consequences

1. Merge stays DISABLED (unchanged): debt norm + `alpha` (or
   debt-as-function-of-`r`) must lock first, and the regime-sum
   min-of-sum gap needs its own lemma.
2. N-4 (loss `error + lambda*kappa + mu*debt`) weakens with N-3:
   its `mu*debt` term now rests on a classical constant inside a
   certificate package, so N-4's "narrow certificate package only"
   wording is the ceiling, not a floor.
3. Registry edit is audit-05's file; this note proposes the N-3
   narrowing above for audit-05 to adopt or reject. No verdict in
   this note upgrades any row.

## Sources

- `docs/novelty-registry.md` N-3/N-4 (audit-05); audit-04 agi-lab
  #125 (merge/debt concept prior).
- `docs/theorem04-cr-derivation.md` (theorem-04, agi-lab #494):
  exact constants per norm, `c_r -> 0` as `q2/q1 -> 0`.
- Chebyshev best uniform approximation / equioscillation: problem
  1854, proofs Kirchberger 1902, Borel 1905, de la Vallée Poussin
  bound; `n = 0` case best constant = midrange, error = half range.
- Least squares / orthogonal projection: Legendre 1805, Gauss
  (Ceres 1801, published 1809/1810).
- L1 median criterion: Laplace (classical); weighted-median vertex
  optimum for one-parameter L1 approximation.
