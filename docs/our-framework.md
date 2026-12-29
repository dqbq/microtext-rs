# Our framework — formula set v1 (candidate, proof+test pending)

Condition 8: nothing anyone made before in the model. Classical
mathematics (algebra/calculus) is mathematics, not a mechanism;
literature audit still required before any novelty claim.

## 1. Operator: anchored interaction field (linear-in-parameters v1)
Byte code s(b) in R^8: s_r = (-1)^bit_r(b). Anchor a=0,
z_j = (s(x_j)-s(a))/2 in {0,1}^8.
Structure S subset of causal window, |S|<=k, feature
phi_S = coordinatewise product of z_j over j in S.
Prediction y_i = b + sum_S W_{offset-pattern(S)} phi_S.
Offset-shared W (DxD per pattern). No attention/softmax/embedding.
ASIO v2 (symmetric-sum DP, shared P/Q) specified separately;
ord_int(y_i) <= k, equality iff some order-k anchored component != 0.

## 2. Learning rule: Anchored Residual Projection (ARP)
Principle: smallest parameter change repairing this example exactly.
e = s(next) - y; q = 1 + sum_S ||phi_S||^2;
b += alpha e/q;  W_pattern += alpha e phi_S^T / q,  0<alpha<2.
Proof: Fejer monotonicity, distance to any exact solution drops by
alpha(2-alpha)||e||^2/q; cyclic visits converge on consistent finite
systems. Inconsistent data: limit cycle possible — damped/averaged
variant must be proven separately. Credit only to active structures.

## 3. Loss: Anchored Code Discrepancy (ACD)
L(y,b)=||y-c_b||^2 + gamma sum_{a!=b} hinge^2 separation.
Proven: unique global minimum 0 iff y=c_b (h<=delta^2); mode-decoding
guarantee under concentration condition. No calibrated probabilities.

## 4. Data + tests
Mother-child generated curriculum only; split by held-out
combinations. Synthetic tasks with known intrinsic order:
copy-neighbour (1), product/XOR (2,3), conjunct-like (3),
anchored-slice boundary. Falsification criteria pre-registered in
design notes; capability vs file-bytes Pareto, no quantization.
