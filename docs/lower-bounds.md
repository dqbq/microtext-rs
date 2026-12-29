# Lower bounds (theorem-07, v0.1)

Status: statement draft, no proof claim beyond scalar case in lean/F4Rigidity.lean.

## Claim shape
In class R (docs/representability.md H1-H5), two active offsets
(q_d > 0 and essentially-dependent) cannot represent an anchored
additive target exactly at every prefix.

Reason shape: anchored difference at prefix i scales by q_d/Q_i.
Q_i changes when a new active offset enters, so a shared B_d would
need two different values for the same anchored difference.

## Debt direction (open)
Approximate representation error should be bounded below by a term
involving |A_d| and Q_i variation. Exact constant c_r is OPEN
(see docs/debt-bound.md, docs/novelty-registry.md N-3).
No constant is claimed here.

## Falsifier
A class-R construction with two active offsets, position-blind
inputs, no interaction maps, exact at every prefix, would kill
the claim. Position-encoding inputs are excluded (theorem-06).
