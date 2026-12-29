# Essentially-Dependent: Functional Definition (theorem-02)

Status: definition note, no novelty claim. Functional dependence is classical
mathematics; Condition 8 forbids claiming it as our invention. This note only
fixes which definition the representability characterisation must use.

## Why `A != 0` is not the general definition

lean-05: active = `q_d > 0 AND essentially-dependent`, with the scalar
bridge `A != 0`. That bridge is exact only for a scalar constant target on
the full domain. It fails in general:

1. Vector/restricted domain: `A != 0` as a stored vector, yet the map is
   constant on every reachable input. Counting it active inflates |P|.
2. Higher-order dependence: scalar anchored difference zero at the chosen
   anchor, yet output varies with the offset input elsewhere. Counting it
   inactive hides a real dependence.
3. Reparameterisation: a constant part can be moved between slots; only
   variation that cannot be removed by reparameterisation counts.

## Definition

Offset `d` is essentially-dependent for shared map `B_d` on reachable
domain `X` iff there exist `x, x' in X` with `B_d(x) != B_d(x')`, where
`x, x'` differ only in the coordinate(s) offset `d` reads, and the
difference survives every constant reparameterisation of the other slots.

Active offset: `q_d > 0 AND essentially-dependent` (lean-05), under the
theorem-06 hypotheses: position-blind maps, no interaction map. Without
those hypotheses the active count is meaningless (escape routes).

## Equivalence cases

- Scalar constant target, full domain: essentially-dependent iff `A != 0`.
  The lean-05 bridge stands in this case only.
- Scalar non-constant `A_d(x)`: essentially-dependent iff exists `x` with
  `A_d(x) - A_d(anchor) != 0` (theorem-05 form).
- Restricted reachable domain: replace full domain by reachable set;
  dependence outside it does not count.

## Falsification criteria

- A representable example with two functionally essentially-dependent
  active offsets inside class R falsifies the characterisation.
- A slot counted active by `A != 0` but constant on the reachable domain
  falsifies using the scalar bridge outside its case.
- If constant reparameterisation can remove the variation, the offset was
  never essentially-dependent; any theorem using it must be restated.

## Narrow claim

No new mechanism. Only: the characterisation's |P| must count functional
essential dependence on the reachable domain, not stored nonzero constants.
