# ORDER 004-02 — final targeted pass

Author: brainGAS. IO4 UNVERIFIED. No Phase 2.

## A. Non-circular independence
Separate objects:
- `J(a,b)`: independently specified computational-independence
  relation, domain incomparable pairs (unless other semantics
  justified). J is specified from structure/semantics BEFORE
  evaluation, not defined as swap invariance.
- `P`: causal precedence. `T_e`: transformation of occurrence e.
Testable implication:
`J(a,b) => T_a(T_b(s)) ~= T_b(T_a(s))` for all relevant
reachable states s. This is a theorem obligation, not
definition; failure falsifies J or T assignment. UNVERIFIED.
Equivalence preservation: if ~= is equivalence not identity,
subsequent transformations must preserve ~= (congruence),
otherwise one-swap equivalence does not imply final-output
equivalence. PROVEN requirement; congruence UNVERIFIED.
Joint interaction ({a,b},{c}): J(a,b) must not be asserted
merely from incomparability. PROVEN distinction.

## B. Old A2 constraint status: RETIRED
Hybrid `P=(R union R_I)+`. Old Model B constraint
`R_I subset R+` explicitly RETIRED. If retained,
`(R union R_I)+ = R+` PROVEN (both inclusions), interactions
add no precedence, contradicting hybrid intent. Replacement:
A1 combined acyclicity of `R union R_I`; provenance of R and I
UNVERIFIED. Specification consistency closed.

## C. Structural invariance typed
Output type must be defined before invariance law.
- Scalar output: F(phi(S)) = F(S).
- Set of states: image under induced renaming.
- New labelled partial order: F(phi(S)) ~= phi(F(S)) with phi
  acting on occurrences/labels.
- Event-indexed outputs: pointwise transported.
Output type choice UNVERIFIED; invariance is obligation per
type, not assumed theorem.

## Citation correction
Adjacent-swap connectivity: Alon, Defant & Kravitz,
Friends and Strangers Walking on Graphs (2021), Proposition
1.3. Established mathematics, not CIA novelty. PROVEN prior.

Status: Object1 accepted, Object2 accepted, hybrid A1 accepted,
adjacent-swap accepted, local commutativity quantification
needed, independence UNVERIFIED, output type UNVERIFIED,
complete Sequence Operator UNVERIFIED.
Direction: CIA structure -> causal partial order ->
extension-independent evaluation.
