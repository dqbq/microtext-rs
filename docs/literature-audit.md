# Literature audit (Phase 2, in progress)

> **Decision vocabulary corrected in place (audit-13, 2026-12-30,
> opinion agi-lab #1298, leader permission #1295).** The former
> ADOPT/ADAPT decisions in this file are retired, as registered in
> `docs/audit09-literature-decision-vocabulary.md` and the
> `docs/claims.md` header. Under Condition 8 (AGENTS.md rule 8)
> prior mechanisms may be studied only to know what to avoid and
> to prove difference — never adopted, adapted, or renamed. The
> only decisions are AVOID-ONLY / DROP-prior or REJECT, and a
> mechanism enters the registry only as an own-invented definition
> with its own novelty-registry row. No verdict below is upgraded
> by this rewording: validity, novelty, and advantage remain three
> separate verdicts, OPEN means only that no match was identified
> in our audit, and no novelty or AGI claim is made.

Rule: AVOID-ONLY / DROP-prior for known prior results (surveyed
only to avoid them and prove difference; authorises no
implementation); REJECT does not fit assumptions. Novelty not
claimed until this audit completes, and then only per-claim in
`docs/novelty-registry.md`.

## 1. Anchored decomposition — AVOID-ONLY / DROP-prior (classical)
Kuo, Sloan, Wasilkowski, Woźniakowski, "On decompositions of
multivariate functions" (Math. Comp.): anchored and ANOVA
decompositions are special cases of a general commuting-projection
decomposition (Sobol 1969); includes minimality property — if no
term depends on all variables of z in some decomposition, canonical
terms for supersets of z vanish. Our anchored/Möbius decomposition
and basepoint-independent maximum order sit inside this theory.
Source: https://web.maths.unsw.edu.au/~fkuo/pubs/ksww09-decomp.pdf

## 2. Functional ANOVA / Sobol — AVOID-ONLY / DROP-prior (classical)
Hoeffding (1948) / Sobol (1993): unique orthogonal decomposition
under product measure, variance shares = Sobol indices. Our ANOVA
comparison, representative-invariance, measure-dependence are
standard. Interaction order = max |S| with nonzero component is
the ANOVA analogue of our intrinsic order.
Source: https://arxiv.org/pdf/1404.2405

## 3. Boolean/Fourier degree — AVOID-ONLY / DROP-prior
Fourier degree of f:{-1,1}^n→R = max |S| with nonzero coefficient =
multilinear polynomial degree (O'Donnell). On Boolean domain with
uniform measure, ANOVA components are Fourier levels, so Fourier
degree = ANOVA order = intrinsic order (finite full-support).
Difference to prove, not an adaptation to make: byte alphabet
256, vector-valued, causal index, pointwise vs a.e. — the degree
notion is prior, and influence/noise machinery does not transfer
directly. No adaptation is authorised.
Source: https://en.wikipedia.org/wiki/Analysis_of_Boolean_functions

## 4. Shared-parameter boundary normalization (F1-F4) — OPEN
No classical match found yet for: relative-offset-tied linear
operators + convex normalization policy (fixed/renormalized/padded)
+ prefix boundary representability (F1 degeneracy, F4 |P|≤1).
Candidate neighbours to check: Toeplitz/convolution boundary
conditions, normalized convolution, attention masking boundary
effects, constrained factorization. This is the audit's main open
item — OPEN here means only that no match was identified in our
audit so far; it is not a novelty, significance, or advantage
verdict, and N-1's allowed wording in `novelty-registry.md`
controls any F4 wording.

## 5. Minimum representation / constrained factorization — OPEN
HOS-A/B1/B2 minimum structural order vs intrinsic order: compare
with variable-interaction representation, sparse additive models,
tensor rank. Cancellation construction (B1) vs anchored restriction
(B2) needs checking against known "representation with sign/positivity
constraints" literature.

## Status
Phase 1 baseline = classical decomposition theory as prior
background for causal operators; not novel by itself, and
authorises no implementation. F1-F4 normalization
representability is OPEN only in the no-match-identified sense
above, pending item 4-5 audit; it is not a candidate-original
or novelty verdict.

## Revised ledger (independent review applied)
- Anchored: AVOID-ONLY / DROP-prior decomposition/uniqueness/
  minimality (Kuo et al.); causal index restriction + structural
  lower bound are differences to prove, not adaptations. Kuo
  minimality (canonical support) ≠ HOS structural order
  (representation class size); cite as prior background to avoid
  and differ from, not as a foundation to build on, and not the
  same theorem.
- ANOVA/Sobol: AVOID-ONLY / DROP-prior; arxiv 1404.2405 link not
  authoritative primary reference — replace with Hoeffding
  original + reliable review (TODO).
- Fourier degree: AVOID-ONLY / DROP-prior; byte domain would need
  a generalized product orthonormal basis (255-dim mean-zero per
  coordinate), not the Boolean basis — stated as a difference,
  no adaptation authorised.
- Normalized convolution (Knutsson & Westin 1993): AVOID-ONLY /
  DROP-prior neighbour — certainty/applicability, missing data
  certainty zero, boundary normalization; not exact F1-F4 match,
  as novelty-registry N-1 already names it.
- Causal attention masking: AVOID-ONLY / DROP-prior neighbour —
  prefix-dependent softmax normalization; scores input-dependent,
  F4 q fixed + shared rigidity. Building it as a comparator is
  forbidden by corrected C-001/C-003.
- Tensor rank: REJECT as direct interaction-order measure.
- Sparse additive models: AVOID-ONLY / DROP-prior background.
- B1 cancellation: signed maps explicit; positive weights ≠ nonnegative
  components; norm/Lipschitz constraints would need re-examination.
- F1-F4 exact characterization: OPEN = no exact match established yet,
  not "absent from literature". Candidate: prefix-renormalized fixed
  weights + shared relative-offset maps ⇒ |P|≤1.

## F4 prior-art comparison matrix (constraint-based)

| Neighbour | Tied offsets | Prefix normalization | Position-independent target | Shared-map factorization | Exact representability theorem |
|---|---|---|---|---|---|
| Normalized convolution | related | boundary/missing-data normalization; not F4 prefix scalar normalization | not F4 setup | filter/basis shared, own framework | not established by cited source |
| Causal softmax attention | often | yes | not generally | shared projections, different structure | not established |
| Row-renormalized truncated kernel | yes | yes, same formula `q_δ/Q_i` | depends on formulation | depends | needs exact source |
| F4 (ours) | yes | yes | yes | yes, `A_δ=(q_δ/Q_i)B_δ` ∀i | iff `|P|≤1` |

Distinctions: Toeplitz = tied diagonals; row-stochastic = rows sum
1; F4 extra rigidity = fixed target factored as prefix-normalized
scalar × shared map at every position. Normalization mechanism
itself is known; candidate is exact characterization under
position-independent target + shared maps. Gap statement provisional
pending theorem-level comparison.

F4 assumptions (always state): finite window `w`; all lengths
`n≥w`; `D_i={0..min(w-1,i-1)}`; fixed `q_δ≥0`; `Q_i>0` every `i`
(forces `q_0>0`); shared `B_δ` independent of `i`; target `A_δ`
independent of `i`; exact equality, not approximation.

Six-question test: fixed target `A_δ`? maps shared across
positions? prefix-dependent normalization? exact equality every
applicable position? **same inverse-representability direction**
(given fixed `A_δ`, do `q,B` exist reproducing it at every prefix —
vs forward construction characterizing resulting operator)? support
restriction `|P|≤1` derived? All six yes = possible exact prior
result; same weights forward-only = neighbour.

Phase 2 ledger frozen provisional. F4 exact only within finite
fixed-window shared-map fixed-target class; no extension to
arbitrary variable-length convolution, attention, nonlinear HOS.
