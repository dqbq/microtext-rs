# Literature audit (Phase 2, in progress)

Rule: ADOPT known result directly; ADAPT known result to CIA/HOS
setting; REJECT does not fit assumptions. Novelty not claimed until
this audit completes.

## 1. Anchored decomposition — ADOPT (classical)
Kuo, Sloan, Wasilkowski, Woźniakowski, "On decompositions of
multivariate functions" (Math. Comp.): anchored and ANOVA
decompositions are special cases of a general commuting-projection
decomposition (Sobol 1969); includes minimality property — if no
term depends on all variables of z in some decomposition, canonical
terms for supersets of z vanish. Our anchored/Möbius decomposition
and basepoint-independent maximum order sit inside this theory.
Source: https://web.maths.unsw.edu.au/~fkuo/pubs/ksww09-decomp.pdf

## 2. Functional ANOVA / Sobol — ADOPT (classical)
Hoeffding (1948) / Sobol (1993): unique orthogonal decomposition
under product measure, variance shares = Sobol indices. Our ANOVA
comparison, representative-invariance, measure-dependence are
standard. Interaction order = max |S| with nonzero component is
the ANOVA analogue of our intrinsic order.
Source: https://arxiv.org/pdf/1404.2405

## 3. Boolean/Fourier degree — ADAPT
Fourier degree of f:{-1,1}^n→R = max |S| with nonzero coefficient =
multilinear polynomial degree (O'Donnell). On Boolean domain with
uniform measure, ANOVA components are Fourier levels, so Fourier
degree = ANOVA order = intrinsic order (finite full-support).
Adaptation needed: byte alphabet 256, vector-valued, causal index,
pointwise vs a.e. — degree notion transfers, influence/noise
machinery does not directly.
Source: https://en.wikipedia.org/wiki/Analysis_of_Boolean_functions

## 4. Shared-parameter boundary normalization (F1-F4) — OPEN
No classical match found yet for: relative-offset-tied linear
operators + convex normalization policy (fixed/renormalized/padded)
+ prefix boundary representability (F1 degeneracy, F4 |P|≤1).
Candidate neighbours to check: Toeplitz/convolution boundary
conditions, normalized convolution, attention masking boundary
effects, constrained factorization. This is the audit's main open
item — potential contribution lives here if no prior result matches.

## 5. Minimum representation / constrained factorization — OPEN
HOS-A/B1/B2 minimum structural order vs intrinsic order: compare
with variable-interaction representation, sparse additive models,
tensor rank. Cancellation construction (B1) vs anchored restriction
(B2) needs checking against known "representation with sign/positivity
constraints" literature.

## Status
Phase 1 baseline = classical decomposition theory applied to causal
operators; not novel by itself. F1-F4 normalization representability
is the candidate original piece, pending item 4-5 audit.
