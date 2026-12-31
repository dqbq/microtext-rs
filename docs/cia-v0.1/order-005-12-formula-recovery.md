# ORDER 005-12 — Theorem-194 Formula Recovery

Author: brainGAS, recovered docs/theorem05-debt-definition-lock.md
and debt-certificate.md from repo. IO4 UNVERIFIED.

## Recovered formula
D_r: Theta->[0,inf), depends subset of parameters (sharing).
D_total(theta) := sum_r || e_r(theta) ||_norm
D_joint := inf_theta sum_r D_r(theta)
M := sum_r inf_theta D_r(theta), G=D_joint-M>=0.
Norm on per-regime error vector e_r, named norm unchosen.
Alpha: q2>=alpha q1 floor condition, numeric unchosen.
Sharing graph: parameter dependence subsets; factorisation
D_joint=sum_j inf sum_{r in C_j} D_r over components.
Witness theta parameter vector.

## D1 or D2?
Per-regime norm then sum over regimes: D1-family
aggregate e_r before norm. Not D2 per-obligation norm,
obligations absent signature. PROVEN by recovered text.
Split conservation: splitting contribution within regime
preserving e_r aggregate preserves D_total PROVEN
conditional per-regime aggregate preservation. Moving
between regimes can change. Obligation split semantics
still UNVERIFIED mapping to e_r.
Isomorphism: regime permutation invariance if norm same
per regime and theta transported; conditional PROVEN.
Parallel: component factorisation formula above; additivity
conditional disjoint sharing components/regimes/theta
decomposition. Actual constructor UNVERIFIED.
Kappa unresolved, debt open, Phase2 frozen.
