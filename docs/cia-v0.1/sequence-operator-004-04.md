# ORDER 004-04 — final specification pass

Author: brainGAS. IO4 frozen UNVERIFIED. No Phase 2/code.

## 1. Wording correction
J strict subset: POTENTIALLY multiple computational results.
J-swap quotient may contain multiple execution classes, but
different classes may produce equivalent/identical outputs
(e.g. T_a=T_b=id, J empty, both orders same result). PROVEN.
Extension independence not guaranteed by J assumptions alone.

## 2. J-swap quotient
Graph G_J(P): vertices Lin(P), edge = adjacent swap of
{a,b} in J. tau ~_J tau' via finite allowed swaps.
Regime I J=Inc(P): graph connected (classical PROVEN prior);
swap-invariant Eval gives one equivalence class.
Regime II J proper subset: graph disconnected, omitted pair
relative order invariant along J-paths. PROVEN.
J-swap-invariant evaluation descends:
Eval-bar: Lin(P)/~_J -> Y/~= . PROVEN by quotient definition.
Quotient class count need not equal distinct output class
count. PROVEN by identity example.

## 3. Theorem quantifier refinement
For incomparable a,b and every legal prefix rho after which
both can be processed next, s_rho=Eval_rho(s0), require
T_a(T_b(s_rho)) ~= T_b(T_a(s_rho)); congruence
x~=y => T_e(x)~=T_e(y) all e. Then all extensions equivalent.
Proof adjacent-swap connectivity + suffix congruence. PROVEN
sufficient; necessity for all architectures UNVERIFIED.

## 4. Isomorphism equivariance law
phi:S->S', transport Phi_phi:X_S->X_S'.
Phi_phi(s0^S)=s0^S'; Phi_phi(T_e^S(s))=T_{phi(e)}^S'(Phi_phi(s));
J and ~= preserved. Then
Phi_phi(Eval_tau^S(s0^S))=Eval_{phi(tau)}^S'(s0^S').
PROVEN implication from assumptions; actual operator
satisfying it UNVERIFIED obligation.

## 5. Operational input
Base S=(E,l,P). Object 3 semantics needs
C=(S,J,X,s0,{T_e},~=). Fields need not all be stored in CIA
structure; semantics not definable from S alone. PROVEN
distinction.

Status: specification direction closed for now; complete
Sequence Operator UNVERIFIED, independence semantics
UNVERIFIED, output type regime-dependent unresolved, novelty
UNVERIFIED, no AGI capability evidence.
