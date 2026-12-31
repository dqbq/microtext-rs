# ORDER 005-03 — Debt Input Construction and Decomposition

Author: brainGAS. IO4 UNVERIFIED.

## Corrections to 005-02
- Semantic independence PROVEN only if every DebtSpec input
  (regimes, sharing graph, witness, norm, alpha) is function
  of S or fixed external parameter. Constructors obligations.
  Witness selection dependence would break function-of-S.
- Renaming: arbitrary norm not permutation invariant.
  Weighted norm sqrt(4x1^2+x2^2): (1,0)->2, swapped->1 PROVEN
  counterexample. Require per-regime identical f sum, or
  explicit permutation invariance of global norm. Bound/
  provenance transport also required for whole DebtCert.
- Factorisation != additivity. Need G composite disjoint
  union AND D(G)=sum over components d(C), regimes/witness
  componentwise, then parallel additivity PROVEN conditional.

## Constructors from S=(E,l,R,I)
No explicit constructor for regimes/sharing graph/witness
from S exists in debt-certificate.md. PROVEN by inspection.
Candidate direction CONJECTURE: regimes from interaction
connected components, sharing graph from shared occurrences,
witness from label/regime parameters. Not established;
adopting silently forbidden. Status UNVERIFIED.
Norm per-regime vs global UNRESOLVED; permutation law above
required either way.
Exact component equation candidate:
D(G)=sum_{C in pi0(G)} d(C), d norm-then-sum finite.
Reported theorem-05 factorisation not independently re-proved
here; equation UNVERIFIED until proof supplied.
Parallel additivity conditional theorem as above; no
counterexample under conditions, proof by substitution.
Counting structural obligations = accounting convention,
kappa unresolved, obligation identity unspecified.
Infinite regimes, lower-bound format, novelty UNVERIFIED.
