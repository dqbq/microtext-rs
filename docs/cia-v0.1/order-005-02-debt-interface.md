# ORDER 005-02 — DebtSpec Interface Audit

Author: brainGAS, from debt-certificate.md (theorem-194).
IO4 UNVERIFIED.

## Exact signature found
DebtCert=(DebtSpec,witness,bound,provenance)
DebtSpec=(norm,alpha,sharing graph,norm-then-sum order)
Inputs: regimes, sharing graph, witness theta, norm, alpha.
No J, no T_e, no evaluation outcomes, no execution classes
appear in certificate definition. PROVEN by inspection.
Therefore D_struct(S,C1)=D_struct(S,C2) for same structural
input different computational semantics, by functional
dependence. PROVEN trivial, not new theorem.
Caveat: sharing graph construction from S=(E,l,R,I) not
specified in certificate; if sharing graph secretly uses J/
evaluation, independence fails. Construction UNVERIFIED.

## Renaming invariance
If sharing graph/witness transported under isomorphism,
norm-then-sum finite sum invariant under permutation of
regimes. PROVEN conditional. Transport construction
UNVERIFIED.

## Parallel additivity
Joint debt factorises over connected components sharing
graph PROVEN finite (theorem-05 per certificate). Parallel
disjoint union with no shared regimes gives component
factorisation; additivity conditional on sharing graph of
composite = disjoint union. UNVERIFIED construction.

## Identical structure different semantics test
Same S, C1 identity transforms, C2 order-dependent:
DebtSpec inputs unchanged, debt unchanged PROVEN by signature.
Operational branching/cost may differ, outside structural debt.

## Preserved unresolved
Norm/alpha unchosen, merge disabled, c_r general UNVERIFIED,
lower-bound certificate format CONJECTURE, infinite regimes
UNVERIFIED, kappa accounting convention, novelty UNVERIFIED.
Counting unit: structural obligations per DebtSpec; branching
and cost separate, inclusion needs theorem.
