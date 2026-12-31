# CIA — Handoff Verification + Next Order (Item 1–6) Report

- Date: 2026-12-31
- Author: fresh reviewer/engineer (brainGAS team off; owner handoff order onujayi)
- Target repo: `dqbq/microtext-rs`, `docs/cia-v0.1/` — **ei sandbox-e repo files nai** (upload khali, kono INDEX nai). Tai audit-ta handoff text + exhaustive computation-er against kora hoyeche; source `.md` file-gulo read kora hoyeche na. Ja ja source file lagbe sheta §1.2 F2 ar F6-e mark kora ache.
- Status (unchanged): invention/novelty/AGI claim **na**. Novelty UNVERIFIED. IO4 UNVERIFIED. Phase 2 FROZEN. merge DISABLED. Norm/alpha deferred. kappa unresolved.
- Code/training/Phase 2 **kora hoyeche na**. `scripts/cia_audit.py` shudhu verification tooling, repo-r baire, project implementation na.

Notation: handoff-er notation follow kora hoyeche. `P=(R u R_I)+`, `Lin(P)`, `Inc(P)`, `~_J` adjacent J-swap equivalence, `Eval_tau(s0)`, `Q(S,O)`, `D_r`, `D_joint`, `M`, `G`. Claim label: PROVEN / DISPROVEN / CONDITIONAL / UNVERIFIED.

---

## 0. Summary

**Handoff verify: 50 check, 0 fail** (Appendix A; moddhe 48 ta computed check, 2 ta definitional note). 3-event ar 4-event slice, collapse iff, `P = ∩Lin(P)`, adjacent-swap connectivity, debt songkha — shob thik. Handoff-er kono songkha bhul pai nai.

**Notun PROVEN (ei report-e):**

| ID | Theorem | Ki bolo |
|---|---|---|
| T1 | D5 no-go | Declared data `(S,C,c,f)`-r upor kono extensional admissibility predicate serial/timestamp smuggling block korte pare na |
| T1b | Attestation blocking | τ-blind supplier dhore nele label-e position information thake na (CONDITIONAL) |
| T2 | Local-to-global | Reachable-prefix swap check + congruence ⟹ class-constant Eval |
| T3 | A2 decidable | Reachable-prefix swap check finite, terminating procedure |
| T4 | A3 undecidable | Infinite X-e universal congruence / universal swap check undecidable |
| T5 | Resource soundness | Bernstein read/write footprint ⟹ exact commutation |
| T5b | Monoid updates | Commutative semigroup update same resource-e ⟹ commutation |
| T6 | Triviality norm-invariant | Shob regime-er zero thakle `G=0` kina norm-r upor depend kore na |
| T7 | Exact convex certificate | Affine `e_r` + convex `Theta` ⟹ `D_joint` exactly certify kora jay |
| T8 | Factorisation validation | Box condition polyhedral `Theta`-r jonno decidable; property coordinate-relative |

**DISPROVEN / bhul chilo:**

- Handoff-r admissibility check (local swap) **sufficient, necessary na** — classical "iff" theorem thik, kintu executable Adm-er check-ta ek-dik (F7, §4.3).
- Admissibility list-e q-reflection condition well-definedness-er jonno **dorkar nai** (F3).
- Amar nijer ekta draft claim bhul chilo ar thik kora hoyeche: "radial error diye G zero/nonzero norm-e change hoy" — hoy na. `G=0` kina norm-e change hobe jodi kono regime-r error kothao zero na hoy (T6, §6.2). Ei bhul audit script-e dhorai porse.

**Flags (handoff text-e; songkha bhul na, kintu thik kora dorkar):** F1–F8, §1.2.

**Sobcheye boro finding (§7):** Certification layer-r parameter `θ`-r computational layer-r object list-e `(J,X,s0,~=X,T_e,Y,~=Y,q)` **kono home nai**. Tai "cross-layer compatibility proof" ekhon ekta theorem na — statement-i undefined. Age `θ` semantics choose korte hobe (Owner decision 14).

**Sampurnota update:** Proven list-e T1–T8 jog. Open list-e jog: `θ` semantics, attestation format, box-coordinate detection, infinite X-r conformance check. Trainable model: nai. Operator definition: UNVERIFIED (freeze respect kora hoyeche; notun operator definition propose kora hoyeche na).

---

## 1. Handoff verification

### 1.1 Exhaustive check (Appendix A)

| Handoff claim | Check | Result |
|---|---|---|
| 3-event: `Lin(P)={abc,bac}` | enumerate | PASS |
| 3-event: `abc→2`, `bac→1`; `J={(a,b)}` admissible na | swap check at root | PASS |
| 3-event: `J={(a,b)}` 1 class, `J={}` 2 class | component count | PASS |
| 3-event debt: `D_total(1/2)=1`, `D_joint=1`, `M=0`, `G=1` | exact + grid | PASS |
| 4-event: 24 extension, `Inc(P)` 6 pair | enumerate | PASS |
| 4-event: **adjacent** J-swap class **18** = 12 singleton + 6 pair | BFS component | PASS |
| 4-event: global-swap class 12 (rejected) | union-find | PASS |
| 4-event: `abcd→16`, `cabd→13`, `acbd→14`, `bcad→15` | eval | PASS |
| 4-event: `Q={13,14,15,16,23,24,25,26}` (8 value) | eval all 24 | PASS |
| 4-event: `(a,b)` admissible, `(a,c)` na | decidable procedure (T3) | PASS |
| Hybrid collapse: `R_I ⊆ R+` ⟺ `(R u R_I)+ = R+` | 300 random structure | PASS |
| Combined cycle: `R={b<a}`, `I={a→b}` | 2-cycle | PASS |
| `P = ∩Lin(P)` | 200 random poset | PASS |
| Adjacent-swap connectivity of `Lin(P)` | 150 random poset | PASS |
| `c_r`, `q1`, `q2`, `r`, `kappa` | handoff-e undefined | **verify kora jai nai** |

### 1.2 Flags

- **F1 — `Q` J-independent.** `Q(S,O) = { [q(Eval_tau(s0))] : tau in Lin(P) }` — ei definition-e `J` nai. Tai `J` output change kore na; shudhu class-level map `Eval-bar` well-defined kina dekhe. Handoff-r "J={} hole output alada hote pare" wording-e mone hoy `J` output affect kore — kore na. Matrix-r "multiple classes may collapse output" thik ache. Action: wording thik koro.
- **F2 — `c_r` formula-gula parasporik bhinnatmo.** Sup: `q2/(2q1+q2)`, L2: `(1-r)/sqrt(1+r^2)`, L1: `q2/(q1+q2)`. `r=q2/q1 → 0` limit-e eta 0, 1, 0. Ek jinish howa possible na: ba `r` alada alada defined, ba ekta bhul. Definition na thakle verify kora jay na. Action: source definition dao, na hole retire (Owner decision 19).
- **F3 — q-reflection dorkar nai.** Preservation `x ~=X y => q(x) ~=Y q(y)` well-definedness-er jonno enough. Reflection `x not~=X y => q(x) not~=Y q(y)` shudhu ekta separation property — optional. Mandatory rakle general readout map `q` banate pare na (Owner decision 17).
- **F4 — "Debt constructor S theke nai" open item-ta decision 6B-r sathe conflict kore.** 6B onujayi regime partition, `e_r`, `Theta`, norm — sob external. Tai S theke constructor asha-i layer separation-r biruddhe. Item-ta rephrase korte hobe: "constructor from (S, external data)". Open item na, category note.
- **F5 — Prior art list-e 4 ta item missing.** Event structures, Mazurkiewicz trace theory, Bernstein conditions, CRDTs. §8. Novelty claim na — audit list.
- **F6 — "x=y counterexample G=1/2" handoff theke reconstruct kora jai nai.** Amar diagonal version (`Theta={x=y}`, `e1=x-1`, `e2=y`) diya `G=1`. `1/2` ashte gele onno instance; source file lagbe. Action: source example dao, na hole amar example diya replace (Owner decision 20).
- **F7 — Local swap check necessary na.** §4.3.
- **F8 — Empty interaction.** `A=∅` ba `B=∅` hole `R_I`-r contribution shunno, kintu `Aut(S)` ar `I` counting-e effect thake (Owner decision 21).

### 1.3 Handoff-r ekta claim confirm (error na)

Sequential quotient cycle: duita chain `a1<b1`, `a2<b2`. Identify `b1~a2` korle `a1<[b1=a2]<b2` — acyclic. Identify `b2~a1` korle `a1<b1=a2<b2=a1` — cycle. Tai "quotient acyclicity lagbe, closure condition enough na" thik.

---

## 2. Item 1 — D5 provenance admissibility

### 2.1 Definition

- S = (E,l,R,I), label set `Σ`. **Content factorisation** = `(C,c,f)`, `c:E→C`, `f:C→Σ`, `l = f∘c`.
- **Extensional predicate:** `A(S,C,c,f)` extensional jodi kono bijection `β: c(E)→c'(E)` thake jeno `β∘c = c'` ar `f'∘β = f` on `c(E)`, tahole `A(S,C,c,f) = A(S,C',c',f')` hoy. (Mane: predicate content value-r naam/type dekhe na, shudhu induced labelling dekhe.)
- **Serial factorisation:** `c` injective (prottek event alada content).
- **Timestamp factorisation:** serial + `C`-r upor ekta order ache je `P`-r sathe monotone.

### 2.2 Theorem T1 (D5 no-go) — PROVEN

**Statement.** `A` extensional hole, ar `A(S,Σ,l,id) = true` shob `S`-r jonno. Tahoole `A` prottek oi factorisation accept kore jar `f` injective on `c(E)` — bidito prottek serial ar timestamp factorisation.

**Proof.** `f` injective on `c(E)` hole `β := f|_{c(E)} : c(E) → l(E)` bijection: injective by hypothesis, surjective karon `l(E) = f(c(E))`. `β∘c = l`, ar `id∘β = f` on `c(E)`. Tai `(C,c,f)` ar identity factorisation `(Σ,l,id)` extensionally same. `A` identity accept kore, tai eta-o accept kore. Timestamp order `C`-r upor declared data `(S,C,c,f)`-r moddhe nai — isomorphism-e haray jay. ∎

**Corollary.** "Timestamp/serial smuggling blocked" ekta predicate on declared data diye PROVEN kora **possible na**. IO4 impossibility theorem-r same rokom: finished structure theke provenance alada kora jay na.

**Counterexample (naive fix "C unordered" against).** Smuggler unordered UUID content use kore, order `f`-r moddhe lukay. `(S,C,c,f)` identity factorisation-r isomorphic — kono extensional check dhore na.

**Escape (non-extensional) — kintu eta-o leaky.** Fixed external content universe `C_fixed` (e.g., fixed dictionary-r word type) declare korle serial number `C_fixed`-r moddhe nai. Kintu D1 argument: dictionary boro hole rare word diye position encode kora jay (joint pattern). Tai baki thake statistical/provenance guarantee, proof na.

### 2.3 Theorem T1b (blocking under attestation) — CONDITIONAL

**Assumption (τ-blind supplier).** `(E,P)` deoya thake; supplier `(τ,c)` draw kore jeno `c ⊥ τ | (E,P)` (conditional independence). Tahole shob `f`-r jonno `I(f∘c; τ | P) = 0`.

**Proof.** `f∘c` hoche `c`-r function; independent random variable-r function independent thake. ∎

**Observation.** D5-attestation ar D3 same jinish: D3 = generated structure-r label kernel extension-independent; D5-attestation = supplier-r content kernel extension-independent. Layered decision 1A consistent — kintu "D5 external" mane "D3 at the trust boundary". IO4 UNVERIFIED thakbe, karon attestation `S` theke verify kora jay na.

### 2.4 Literature

- Buneman, Khanna, Tan (2001), *Why and where: A characterization of data provenance*, ICDT 2001 — provenance data-r sathe carried korte hoy, data-r bitorguli theke recover kora jay na.
- Li, Vitányi (2008), *An Introduction to Kolmogorov Complexity and Its Applications* — Option B (simplicity-based admissibility) nite hole ei framework lagbe; kintu handoff-r "K_S kernel, Kolmogorov na" stance-r sathe conflict.
- Mazurkiewicz (1987), *Trace theory*, LNCS 255, pp. 278–324 — labelling/independence alphabet-r static hishebe declare hoy.

### 2.5 Open

- Attestation certificate-r format (process description, data property na). UNVERIFIED.
- Option B (simplicity) formalise — Owner decision 11-r por.

---

## 3. Item 2 — J non-circular construction

### 3.1 Definition — resource signature

`Res` finite resource set. State `X = prod_{r in Res} X_r`. Prottek event e: read footprint `ρ(e) ⊆ Res`, write footprint `ω(e) ⊆ Res`.

`T_e` **respects the signature** jodi:
1. `s|ρ(e) = s'|ρ(e) ⟹ T_e(s)|ω(e) = T_e(s')|ω(e)` (write shudhu read-r upor depend kore),
2. `T_e(s)|(Res \ ω(e)) = s|(Res \ ω(e))` (write-r baire touch kore na).

**Bernstein pair:** `ω(a) ∩ (ρ(b) ∪ ω(b)) = ∅` and `ω(b) ∩ (ρ(a) ∪ ω(a)) = ∅`. `J_res := { {a,b} : Bernstein pair }`.

### 3.2 Theorem T5 (resource soundness) — PROVEN

`T_a`, `T_b` signature respect kore, `{a,b}` Bernstein pair ⟹ `T_a∘T_b = T_b∘T_a` on `X`.

**Proof.** Bernstein theke `ω(a) ∩ ω(b) = ∅`, `ω(a) ∩ ρ(b) = ∅`, `ω(b) ∩ ρ(a) = ∅`. Coordinates ke 4 bhage bhag koro: `W_a = ω(a)`, `W_b = ω(b)`, `R = (ρ(a) ∪ ρ(b)) \ (W_a ∪ W_b)`, `B` = baki. `ρ(a) ⊆ W_a ∪ R`, `ρ(b) ⊆ W_b ∪ R`. `T_b` shudhu `W_b` change kore, tai `T_a`-r input (`W_a ∪ R` coordinates) `s` ar `T_b(s)`-e same. Tai `T_a(T_b(s))|W_a = T_a(s)|W_a`. Ar `T_a` `W_b`, `R`, `B` touch kore na, tai `T_a(T_b(s)) = (T_a(s)|W_a, T_b(s)|W_b, s|B)`. Symmetry-e same `T_b(T_a(s))`-r jonno. ∎

**Corollary.** `J := J_res ∩ Inc(P)` shob conforming `T`-r jonno swap check (equality version) pass kore. Non-circular: signature `T`-r commutation observe kore banano hoy na.

### 3.3 Theorem T5b (commutative-monoid updates) — PROVEN

Resource `r`, algebra `(X_r, ⊕)` commutative semigroup. `T_e` `r`-r upor `s_r ↦ s_r ⊕ c_e` (additive update), ar baki resources-r jonno signature respect kore. Jodi `a`, `b` dui-jon-ii `r`-e additive update day ar onno resources-e Bernstein condition hold kore, tahole `T_a∘T_b = T_b∘T_a`.

**Proof.** `(s ⊕ c_a) ⊕ c_b = s ⊕ (c_a ⊕ c_b) = s ⊕ (c_b ⊕ c_a)`. ∎

**Slice-4-e apply.** Resource `s` with `(Z,+)`: `a: +1`, `b: +2` additive update; `c: ×2` — `c`-r write additive update na, tai `c` `a`/`b`-r sathe independent na. `J = {(a,b)}` **constructed**, observed na. Audit: `(a,b)` admissible, `(a,c)` violation — PASS.

### 3.4 Counterexample (incompleteness) — PROVEN

Chebyshev: `T_2(x) = 2x^2 − 1`, `T_3(x) = 4x^3 − 3x`, `T_2∘T_3 = T_3∘T_2` ek shared resource-r upor (audit PASS). Kono footprint/monoid rule eta dhore na. Tai `J_res ∪ J_mono ⊊ {commuting pairs}` — sound, incomplete. External declaration `J_ext` (§4 procedure diye verified) dorkar thakbe.

Declaration violation (handoff-r "product state global coupling"): `X = X1 × X2` declared, kintu `T_a(x1,x2) = (x1+x2, x2)` actually `X2` pore — commutation fail. Fix = conformance obligation (§3.6).

### 3.5 Non-circularity: verification vs definition

- **Verification (non-circular):** `J_ext` declare kora hoy, then procedure diye check. Theorem ("check pass ⟹ Eval class-constant", T2) meaningful thake.
- **Definition (circular):** `J := {pairs je pass kore}` then theorem claim — tautology. ORDER 005-20 eta forbid kore — thik.

### 3.6 Open

- Conformance check infinite `X`-r jonno: syntactic (restricted update language) ba proof (Lean, Phase 2). CONDITIONAL.
- `J` `Aut(S)`-invariant hobe kina — Owner decision 16.
- `J_ext` declaration-r minimum information requirement. UNVERIFIED.

### 3.7 Literature

- Bernstein (1966), *Analysis of programs for parallel processing*, IEEE Trans. Electronic Computers EC-15:757–763.
- Shapiro, Preguiça, Baquero, Zawirski (2011), *Conflict-free Replicated Data Types*, SSS 2011, LNCS 6976.
- Cartier, Foata (1969), *Problèmes combinatoires de commutation et réarrangements*, LNM 85; Mazurkiewicz (1987), *Trace theory*, LNCS 255:278–324. CIA-r `~_J` hocche trace equivalence-r restriction to `Lin(P)` — audit item, novelty claim na.

---

## 4. Item 3 — executable Adm(S,O)

### 4.1 Split

`Adm(S,O) = A1 ∧ A2 ∧ A3 ∧ A4`:

- **A1 structural** (decidable, polytime): `P` strict partial order; `A∩B=∅` shob `(A,B)∈I`; `J ⊆ Inc(P)`, `J` symmetric.
- **A2 reachable swap check:** shob legal prefix `w`, shob J-pair `{a,b}` `w`-r por next-able: `T_a(T_b(s_w)) ≈_X T_b(T_a(s_w))`.
- **A3 universal congruence:** `x ≈_X y ⟹ T_e(x) ≈_X T_e(y)` shob `e`. (Optional reflection: `q(x) ≈_Y q(y) ⟹ x ≈_X y`.)
- **A4 provenance attestation** (§2).

### 4.2 Theorem T3 (A2 decidable) — PROVEN

**Procedure.** BFS over `(order ideal D, state s)`, start `(∅, s0)`, transition `(D,s) → (D ∪ {x}, T_x(s))` jodi `x`-r shob lower bound `D`-r moddhe thake. Reachable pair finite (≤ number of prefixes). Prottek reachable pair ar J-pair-r jonno swap condition check.

**Correctness.** Prottek legal prefix ekta path-r sathe correspond kore ar vice versa, tai shob `s_w` cover hoy. Termination: prefix finite. ∎

Audit: 4-event-e **35** reachable `(ideal,state)` pair (≤65 prefix); `(a,b)` violation nai, `(a,c)` violation ache. Complexity worst case exponential (antichain-e ~e·n! prefix), kintu `(ideal,state)` merge korle ≤ `2^n × distinct states`.

### 4.3 Theorem T2 (local-to-global) + counterexample

**T2 — PROVEN.** A3 (congruence) dhore, A2 pass hole `Eval_tau(s0) ≈_X Eval_tau'(s0)` shob same J-class-r `tau, tau'`-r jonno.

*Proof.* Same class ⟹ adjacent J-swap sequence diye connected. Ek swap: `tau = w·ab·u`, `tau' = w·ba·u`. `Eval_tau = T_u(T_a(T_b(s_w)))`, `Eval_tau' = T_u(T_b(T_a(s_w)))`. A2 diye argument ≈, A3 diye `T_u` ≈ preserve kore. ∎

**Counterexample (A2 necessary na) — PROVEN.** 3-event slice, `T_a = s+1`, `T_b = 2s`, `T_c := 0`. Eval shob extension-e 0 (constant), kintu A2 `(a,b)` root-e fail kore (audit PASS). Tai A2 **sufficient-only** — admissible J chara-o Eval class-constant howa pare.

**Classical theorem confirm (handoff thik).** `F: Lin(P)→Y` constant ⟺ `F` adjacent legal swap-e invariant. *Proof:* `tau'`-r first element `x` minimal; `tau`-te `x`-r age je ache shob `x`-r sathe incomparable (x minimal, tai keu x-r niche nai; `tau` linear extension, tai keu x-r upor-o nai, nahole x-r age ashbe). Tai `x` front-e legal adjacent swap diye ana jay; tail-e induction. ∎

### 4.4 Theorem T4 (A3 undecidable) — PROVEN (reduction)

`X = Z`, `T` computable, `≈` computable.

1. **Universal swap.** `∀s∈X: T_a(T_b(s)) = T_b(T_a(s))`. Machine `M`; `f(s) = 1 jodi M s step-e halt kore, na hole 0`; `g(s) = 2s`. `f∘g = g∘f` ⟺ `M` kokhono halt kore na. (Never halt: `f ≡ 0`. Halt at `t`: `s = t` te `f(2t) = 1`, `2f(t) = 2`.)
2. **Congruence.** `≈` = parity class. `T(x) = x+1` jodi `M` `x` step-e halt kore, na hole `0`. Congruence hold kore ⟺ `M` kokhono halt kore na. (Never: `T ≡ 0`. Halt at `t ≥ 1`: `x = t`, `y = t+1` same parity, `T(t) = t+1` ar `T(t+1) = t+2` alada parity.)

Dono-i Π₁-hard. ∎ (Audit PASS; `t = 0` WLOG excluded — start state non-halting.)

**Corollary.** Infinite `X`-e fully executable Adm (total decision procedure) **possible na**. `Adm` = decidable core (`A1`, `A2`) + certificate interface (`A3` proof, `A4` attestation). Finite `X`-e `A3` decidable (enumerate).

**Dichotomy.** Infinite `X`-e either `≈_X` = equality (A3 vacuous, shob decidable) or A3-r jonno proof lagbe.

### 4.5 Literature

- Necula, Lee (1996), *Proof-carrying code*, POPL 1996.
- Ruskey (1992), *Generating linear extensions of posets by transpositions*, J. Combin. Theory Ser. A 54.
- Szpilrajn (1930), *Sur l'extension de l'ordre partiel*, Fund. Math. 16:386–389.

---

## 5. Item 4 — Dependency / feasible-domain completeness validation

### 5.1 Setup

`Theta ⊆ R^V`. Regime `r`, incidence `S_r ⊆ V`: `e_r(θ) = e_r(θ|S_r)`. `G_dep`: nodes `V ∪ regimes ∪ constraints`; edge `t—r` jodi `t ∈ S_r`; edge `t—k` jodi constraint `k` `t`-r upor. Components → parameter blocks `B_j`, regime blocks `C_j`.

### 5.2 Theorem T8 (factorisation + validation) — PROVEN

**Box condition.** `Theta = (Π_j π_{B_j}(Theta)) × π_{B_rest}(Theta)`.

**Statement.** Box condition hole `D_joint = Σ_j inf_{θ_j ∈ π_{B_j}(Theta)} Σ_{r∈C_j} D_r(θ_j) + Σ_{S_r=∅} D_r`.

**Proof.** `≥`: inf of sum ≥ sum of infs. `≤`: prottek block-e ε-optimal `θ_j` choose koro, box condition-e combine kora jay. ∎

**Validation (polyhedral `Theta`).** (1) incidence check: `e_r` `θ|S_r` chara onno coordinate-r upor depend kore kina. (2) Block compute. (3) Box test: projection (Fourier–Motzkin elimination), product polyhedron banano, containment LP diye check. Decidable. ∎

**Counterexample 1 (constraint node missing) — PROVEN.** `Theta = {x=y}`, `e1 = x−1`, `e2 = y`. Constraint node chara graph 2 block dey → factorised value 0; asol `D_joint = 1` (diagonal-e `|x−1|+|x|` min 1). `G = 1`. Constraint node rakhle 1 block — false factorisation hobe na. Audit PASS.

**Counterexample 2 (coordinate-relative) — PROVEN.** `Theta = {0 ≤ x+y ≤ 1, 0 ≤ x−y ≤ 1}`, `e1 = x+y−1`, `e2 = x−y`. `(x,y)` coordinate-e `Theta` box na, dui regime-i dui coordinate-r upor depend kore → factorisation claim kora jay na. `(u,v) = (x+y, x−y)` coordinate-e `Theta = [0,1]^2` box, blocks `{u}`, `{v}` → `D_joint = 0` (`u=1, v=0` mane `x=y=1/2`).

Tai "factorisation ache/nai" property-ta coordinate-relative — certificate-r moddhe coordinate `V` mention korte hobe. Handoff-r "Notation V parameter coordinates" er sathe consistent.

### 5.3 Open

- Box coordinate detection algorithm. UNVERIFIED.
- Semantic accidental factorisation (block connected hole-o `G_{C_j} = 0`) — per-block certificate T7 diye dhora jay.

---

## 6. Item 5 — Debt witness/bound certificate

### 6.1 Sandwich — PROVEN

`M ≤ D_joint ≤ D_total(θ̂)` shob `θ̂ ∈ Theta`. (inf of sum ≥ sum of infs; inf ≤ value.)

**Counterexample (sandwich ≠ gap) — PROVEN.** Slice-3, `θ̂ = 2`: `D_total = 3`, kintu `G = 1` (audit PASS). Tai certificate-r "bound" = upper `D_total(θ̂)`, lower `M`; `G` nijei ekhane unknown.

### 6.2 Theorem T6 (triviality norm-invariant) — PROVEN

Shob regime-r zero thakle (`inf D_r = 0`), tahole shob norm-r jonno: `G = 0 ⟺ ∩_r Z_r ≠ ∅`, jekhane `Z_r = {θ : e_r(θ) = 0}`.

**Proof.** `M = 0`. `D_joint = 0` ⟺ `∃θ̂: Σ_r ‖e_r(θ̂)‖ = 0` ⟺ shob `e_r(θ̂) = 0`. ∎

**Corollary.** Norm decision 4D conflict *ase kina* change kore na, shudhu conflict-er magnitude change kore. Scalar error-r jonno (slice-3) shob norm same.

**Counterexample (regime with no zero) — PROVEN.** `e1 = x−1`, `e2 = (x−1, x)` (kothao zero na). `G_L1 = 0`, `G_L2 = 1 − 1/√2 ≈ 0.293`, `G_sup = 1/2` (audit PASS). Tai handoff-r "norm-dependent gap" claim thik, kintu tar condition hocche: kam theke kam ekta regime-r error kothao zero na. Radial error (shob regime-r zero ache) hole `G` shudhu norm mangto diye scale kore: `e1 = (x−1)(1,1)`, `e2 = x(2,0)` → `G_L1 = 2`, `G_L2 = √2`, `G_sup = 1`.

### 6.3 Theorem T7 (exact convex certificate) — PROVEN (affine + convex)

`e_r` affine, `Theta` convex. `D_total` convex. Jodi `θ̂ ∈ Theta` ar `g ∈ ∂D_total(θ̂)` thake jeno `−g ∈ N_Theta(θ̂)` (normal cone), tahole `θ̂` global minimiser: `D_joint = D_total(θ̂)`, `G = D_total(θ̂) − M` exactly.

**Proof.** Convexity: `D_total(θ) ≥ D_total(θ̂) + ⟨g, θ−θ̂⟩` shob `θ`. Normal cone: `⟨−g, θ−θ̂⟩ ≤ 0` shob `θ ∈ Theta`, tai `⟨g, θ−θ̂⟩ ≥ 0`. Tai `D_total(θ) ≥ D_total(θ̂)`. ∎

**Slice-3-e apply.** `x̂ = 1/2`, `v1 = −1`, `v2 = +1`, `g = 0 ∈ N_R(1/2) = {0}` → `D_joint = 1` exactly (M-only lower bound chilo 0). Audit PASS.

### 6.4 Sum-of-norms ≠ least squares — PROVEN

`Σ_r ‖x − a_r‖` minimised at median of `{a_r}`; least squares mean-e. Targets `(0,0,10)`: sum-of-norms minimiser `x = 0` (`D = 10`), least squares `x = 10/3` (audit PASS). **Naming caution:** "L2 norm-then-sum" = sum of Euclidean norms, least squares na. Documentation-e "L2" lekha mislead korte pare.

### 6.5 Literature

- Rockafellar (1970), *Convex Analysis*, Princeton University Press — subgradient, normal cone optimality.
- Lobo, Vandenberghe, Boyd, Lebret (1998), *Applications of second-order cone programming*, Linear Algebra and its Applications 284:193–228 — sum of Euclidean norms.
- Bloomfield, Steiger (1983), *Least Absolute Deviations: Theory, Applications, and Algorithms*, Birkhäuser.

### 6.6 Open

- Non-affine `e_r`: T7 apply kora jay na; sandwich only. CONDITIONAL.
- Alpha bound (deferred) — unchanged. Norm/alpha decision 4D/5B-r sathe consistent.
- Regime constructor from `(S, external data)` (F4 rephrase). UNVERIFIED.

---

## 7. Item 6 — Cross-layer compatibility

### 7.1 Finding: `θ`-r kono home nai

Computational layer object list `(J,X,s0,≈_X,T_e,Y,≈_Y,q)` — `θ` nai. Certification layer: `Theta`, `e_r/D_r`, regime partition (decision 3A: event-r partition). Regime-r computational meaning hocche oi event-gulo execute howa; tai regime error-r `T`/`q` theke asha uchit — kintu `T`-e `θ` nai. Tai "compatibility theorem" ekhon statement-i hocche na.

### 7.2 Three semantics (Owner decision 14)

- **(a) `θ` parametrises `T`:** `T_e(·;θ)`. Compatibility condition = θ-uniform admissibility. Feasible domain `Theta ∩ Theta_adm`, `Theta_adm = {θ : A2 pass kore T_θ-r jonno}` — eta non-box, non-convex howa pare. **Counterexample — PROVEN:** `T_a(x;θ) = x+θ`, `T_b(x;θ) = θx`; admissible `θ ∈ {0,1}` (audit PASS) — box na, convex na. Tai debt optimisation-e `θ` admissible region-r baire chole jete pare, ar T8-r box condition ar T7-r convexity du-o bhange.
- **(b) `θ` parametrises `q` only:** `q_θ: X→Y`, `T` θ-free. A2 θ-free. `D_r(θ)` = readout error. Obligation: `∀θ: x ≈_X y ⟹ q_θ(x) ≈_Y q_θ(y)` — universal (T4-r moto general-e undecidable, proof lagbe).
- **(c) certification-only (status quo):** `θ`-r computational role nai. Compatible (vacuous), kintu degenerate: "regime = set of events"-r computational meaning nai.

**Recommendation:** (a) + declaration-based `J` (T9), ba (b). (c) thakle regime partition ke event-r upor na, parameter/obligation-r upor define korte hobe.

### 7.3 Theorem T9 (declaration-based J ⟹ θ-uniform admissibility) — CONDITIONAL

Semantics (a) dhore, `J ⊆ (J_res ∪ J_mono) ∩ Inc(P)`, ar signature/algebra declaration θ-free (footprint, update kind `θ`-r upor depend kore na), ar `T_θ` signature respect kore shob `θ`-r jonno. Tahoole shob `θ ∈ Theta`-r jonno A2 pass kore.

**Proof.** T5/T5b-r proof `θ` use kore na. ∎ (CONDITIONAL: θ-uniform conformance ekta `∀θ` obligation.)

### 7.4 Aut-equivariance

`φ ∈ Aut(S)` hole `φ` `Lin(P)` permute kore ar `Inc(P)` preserve kore. `J` φ-invariant hole classes permute hoy; invariant na hole class structure structural na. `J` external, tai eta ekta choice, theorem na. Antichain, shob label same: `Aut = S4`, `J = {(a,b)}`-r orbit = shob 6 pair (audit PASS). Owner decision 16.

### 7.5 Status

Compatibility "proof" ekhon: semantics (a) → T9 conditional; (b) → `∀θ` congruence obligation; (c) → vacuous. Decision 14-r age compatibility matrix "NOT CLOSED" thakbe.

---

## 8. Literature / prior-art audit list (novelty claim na)

| CIA component | Prior art je audit korte hobe | Match type |
|---|---|---|
| `S=(E,l,R,I)`, joint interaction `(A,B)`, `A×B` precedence | Prime event structures (Nielsen, Plotkin, Winskel 1981, *Petri nets, event structures and domains, Part I*, Theoret. Comput. Sci. 13:85–108; Winskel 1986, *Event structures*, LNCS 255:325–392); bundle event structures (Langerak 1992, *Bundle event structures: A non-interleaving semantics for LOTOS*, FORTE '92, pp. 331–346) — conjunctive cause = prime, disjunctive = bundle. CIA difference je audit hobe: `I` independent data hishebe retain kora hoyeche (collapse-r por-o), event structure-e causality `≤` theke derive hoy. | Strong overlap; difference UNVERIFIED |
| Parallel disjoint union, sequential identification | Event structure composition (Winskel 1986) | Overlap |
| `~_J` adjacent-swap quotient, declared independence | Mazurkiewicz trace theory (Cartier, Foata 1969, LNM 85; Mazurkiewicz 1987, LNCS 255:278–324) — trace = adjacent swap of independent letters; Foata normal form canonical representative dey | Strong overlap (CIA: restriction to `Lin(P)`) |
| Adjacent-swap connectivity | Classical; Ruskey 1992, J. Combin. Theory Ser. A 54 | Classical |
| `P = ∩Lin(P)` | Szpilrajn 1930, Fund. Math. 16:386–389; Dushnik, Miller 1941, Amer. J. Math. 63:600–610 | Classical |
| Read/write footprint independence | Bernstein 1966, IEEE Trans. Electronic Computers EC-15:757–763 | Direct |
| Commutative updates | CRDTs: Shapiro et al. 2011, SSS 2011, LNCS 6976 | Direct |
| Sum of norms, LAD | Lobo et al. 1998, LAA 284:193–228; Bloomfield, Steiger 1983 | Direct |
| Provenance | Buneman, Khanna, Tan 2001, ICDT 2001 | Conceptual |

---

## 9. Claim label table

| ID | Claim | Label |
|---|---|---|
| T1 | D5 no-go: extensional admissibility predicate serial smuggling block korte pare na | PROVEN |
| T1b | τ-blind supplier ⟹ label-e position information nai | CONDITIONAL |
| T2 | A2 + A3 ⟹ Eval class-constant | PROVEN |
| T3 | A2 (reachable-prefix swap check) decidable | PROVEN |
| T4 | A3 / universal swap check infinite X-e undecidable | PROVEN |
| T5 | Bernstein footprint ⟹ exact commutation | PROVEN |
| T5b | Commutative semigroup update ⟹ commutation | PROVEN |
| T6 | Shob regime-r zero thakle `G=0` kina norm-invariant | PROVEN |
| T7 | Affine + convex ⟹ exact convex certificate | PROVEN |
| T8 | Box factorisation + polyhedral validation; coordinate-relative | PROVEN |
| T9 | Declaration-based J + θ-free declaration ⟹ θ-uniform admissibility | CONDITIONAL |
| C1 | A2 necessary na (absorbing suffix counterexample) | PROVEN (counterexample) |
| C2 | `J_res ∪ J_mono` incomplete (Chebyshev) | PROVEN (counterexample) |
| C3 | θ-dependent admissibility `Theta_adm` non-box (x+θ, θx) | PROVEN (counterexample) |
| C4 | `G` zero/nonzero norm-dependent jokhon kono regime-r zero nai | PROVEN |
| C5 | Sum-of-norms ≠ least squares | PROVEN |
| C6 | Factorisation coordinate-relative | PROVEN |
| F1 | `Q` J-independent | PROVEN (definitional) |
| F2 | `c_r` formula-gula parasporik inconsistent | UNVERIFIED (undefined) |
| F3 | q-reflection well-definedness-er jonno dorkar nai | PROVEN |
| F4 | "Constructor from S" decision 6B-r sathe conflict | PROVEN (definitional) |
| F5 | Prior art list incomplete | PROVEN (list check) |
| F6 | "x=y G=1/2" reconstructible na | UNVERIFIED |
| F7 | Local swap check sufficient-only | PROVEN |
| F8 | Empty interaction semantics open | UNVERIFIED (owner decision) |
| — | Operator definition, `q` construction | UNVERIFIED (frozen) |
| — | Novelty, capability, IO4 complete | UNVERIFIED (unchanged) |

---

## 10. Next (owner authorisation-er por)

1. Owner decision 11–21 (alada file `CIA_owner_decisions_2026-12-31.md`) answer hole compat matrix update.
2. `θ` semantics (14) choose hole compatibility theorem formal statement.
3. D5 attestation certificate format.
4. J conformance check-r form: syntactic update language na proof obligation.
5. Tarpor Phase 2 formula (operator/learning/loss/memory/growth) — owner authorisation chara na.
6. Independent novelty audit — §8-r item-gulo age, invention claim na.

---

## Appendix A — Audit script output

`scripts/cia_audit.py` (verification tooling; project implementation na). 50 check, 0 fail (48 computed, 2 definitional note).

```
==============================================================================
A. 3-EVENT VERTICAL SLICE
PASS  Lin(P) = {abc, bac}  (got [('a', 'b', 'c'), ('b', 'a', 'c')])
PASS  abc -> 2, bac -> 1  (got {('a', 'b', 'c'): 2, ('b', 'a', 'c'): 1})
PASS  J={(a,b)} NOT admissible for this T (swap violation found at root)
PASS  adjacent J-swap classes with J={(a,b)} = 1  (got 1)
PASS  classes with J={} = 2  (got 2)
PASS  D_total(1/2) = 1  (got 1)
PASS  D_joint = 1 (grid)  (got 1)
PASS  M = 0, so G = 1
PASS  subgradient of |x-1|+|x| at x=1/2 contains 0 -> exact certificate D_joint = 1
PASS  sandwich is not the gap: theta_hat=2 gives D_total=3 while G=1
==============================================================================
B. 4-EVENT VERTICAL SLICE
PASS  antichain: 24 extensions (got 24)
PASS  Inc(P) has 6 pairs
PASS  ADJACENT J-swap classes = 18 (got 18)
PASS  12 singletons + 6 pairs (got [1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2])
PASS  GLOBAL-swap classes = 12 (rejected variant)
PASS  abcd -> 16
PASS  cabd -> 13
PASS  acbd -> 14
PASS  bcad -> 15
PASS  Q = {13..16, 23..26} (got [13, 14, 15, 16, 23, 24, 25, 26])
PASS  J={(a,b)} admissible for T4 (decidable procedure: no violation on reachable prefixes)
PASS  pair (a,c) NOT admissible (order information survives)
PASS  Q defined over tau in Lin(P) only -> independent of J (definitional)
PASS  reachable (ideal,state) pairs = 35 (<= 65 prefixes)
==============================================================================
C. HYBRID COLLAPSE  R_I subset R+  <=>  (R u R_I)+ = R+
PASS  collapse iff  holds on 300 random structures
PASS  R={b<a}, I={a->b}: combined has a 2-cycle -> not a poset
==============================================================================
D. P = intersection of all linear extensions (Szpilrajn)
PASS  intersection of Lin(P) = P on 200 random posets
==============================================================================
E. Adjacent-swap connectivity of Lin(P)
PASS  all extensions reachable by adjacent swaps on 150 random posets
==============================================================================
F. Local swap condition is NOT necessary (absorbing suffix)
PASS  T_c := 0 makes Eval constant on Lin(P)
PASS  ...yet the local reachable-prefix swap check still fails for (a,b)
==============================================================================
G. DEBT
PASS  radial errors e1=(x-1)(1,1), e2=x(2,0): G = min(||u||,||v||) scales with norm: G_L1=2.0 G_L2=1.414214 G_sup=1.0
PASS  e1=x-1, e2=(x-1,x): G_L1=0.0 (zero!) G_L2=0.292893 G_sup=0.5 -> whether G=0 depends on norm
PASS  e2=(x-1,x) has no zero: that is exactly why norm matters for G=0 (Theorem: triviality is norm-invariant)
PASS  sum |x-a| minimised at the MEDIAN x=0 (D=10), least squares would give 10/3
PASS  Theta={x=y}: inf on diagonal = 1 while sum of separate infs M = 0 -> no factorisation (G=1)
PASS  box Theta=[-.5,1.5]^2: separate minima attainable -> D_joint = M (G = 0)
==============================================================================
H. UNDECIDABILITY CONSTRUCTIONS (sanity check of the arithmetic)
PASS  f=halt-indicator(t=1), g=2s: commute on [0,60) -> False
PASS  f=halt-indicator(t=2), g=2s: commute on [0,60) -> False
PASS  f=halt-indicator(t=3), g=2s: commute on [0,60) -> False
PASS  f=halt-indicator(t=7), g=2s: commute on [0,60) -> False
PASS  f=halt-indicator(t=None), g=2s: commute on [0,60) -> True
PASS  parity congruence with T(x)=x+1 if halt<=x else 0 (t=1) -> False
PASS  parity congruence with T(x)=x+1 if halt<=x else 0 (t=2) -> False
PASS  parity congruence with T(x)=x+1 if halt<=x else 0 (t=3) -> False
PASS  parity congruence with T(x)=x+1 if halt<=x else 0 (t=7) -> False
PASS  parity congruence with T(x)=x+1 if halt<=x else 0 (t=None) -> True
==============================================================================
I. THETA-DEPENDENT ADMISSIBILITY  T_a=x+theta, T_b=theta*x
PASS  admissible thetas in [-3,6] = [0, 1] (expected [0,1]: theta^2=theta)
==============================================================================
J. COMPLETENESS COUNTEREXAMPLE FOR RESOURCE RULES (Chebyshev)
PASS  T2(T3(x)) = T3(T2(x)) on samples: commuting transforms on ONE shared resource
==============================================================================
K. AUTOMORPHISM-EQUIVARIANCE OF J
PASS  Aut=S4 orbit of {(a,b)} = all 6 pairs; J not invariant
PASS  q-reflection is not needed for well-definedness: only swap invariance + congruence (see report)
==============================================================================
TOTAL FAILURES: 0
```
