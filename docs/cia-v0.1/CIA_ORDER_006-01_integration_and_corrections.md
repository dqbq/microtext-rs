# CIA — ORDER 006-01: Owner Decision Integration এবং Proof Correction

- তারিখ: 2026-12-31
- লেখক: fresh reviewer/engineer (brainGAS team off; owner-এর ORDER 006-01 onujayi)
- ইনপুট: `CIA_handoff_audit_2026-12-31.md` (v1), Owner Decisions 006 (reviewer selection 11–23), owner-এর proof correction report
- আউটপুট: এই ফাইল, এবং `CIA_handoff_audit_2026-12-31_v2.md` (**v1 superseded** — correction-gulo sekhane applied)
- স্ট্যাটাস (অপরিবর্তিত): invention/novelty/AGI claim **নয়**; Novelty UNVERIFIED; IO4/D5 UNVERIFIED; Phase 2 FROZEN; merge DISABLED; norm/alpha deferred; canonical κ unresolved। কোনো code, training বা merge action নেই।

---

## 0. সারাংশ

1. Owner-এর চারটি proof correction **সবই বৈধ**। প্রতিটি reviewer স্বাধীনভাবে যাচাই করেছে; সংশোধিত proof-gulo exhaustive audit-এ verify করা হয়েছে (73 check, 0 fail)। v1-এ এই চারটি theorem-এর proof text ভুল ছিল — v2-এ সংশোধিত।
2. Owner-এর correction-এর বাইরে দুটি ফলাফল যোগ হয়েছে: T6-এর জন্য দ্বিতীয় counterexample (প্রতিটি `Z_r` অশূন্য হলেও compactness লাগবে), এবং T11 — `J_ext`-এর জন্য "সব θ-তে admissible" সাধারণভাবে undecidable।
3. Decision 11–23 integrate করা হয়েছে। লেবেল: **reviewer-selected, owner approval pending** (§3)।
4. Decision 14A-এর ফলে compatibility theorem-এর statement এখন সম্ভব। কিন্তু closure-এর জন্য পাঁচটি obligation বাকি (§5, §11)। Compatibility closure: **NOT CLOSED**।
5. D5 attestation এবং J conformance-এর proof-carrying format-এর candidate নির্দিষ্ট করা হয়েছে (§6, §7)। এগুলো candidate — UNVERIFIED, owner approval প্রয়োজন।

| ORDER 006-01 scope | কোথায় | অবস্থা |
|---|---|---|
| 1. Decision 11–23 integrate | §3, §5 | সম্পন্ন (approval pending) |
| 2. T1-এর scope সংশোধন | §1.3 | সম্পন্ন |
| 3. T4-এর parity reduction সংশোধন | §1.1 | সম্পন্ন |
| 4. T6-এর approximate-zero characterization | §1.2 | সম্পন্ন |
| 5. T8-এর rational-polyhedral assumption | §1.4 | সম্পন্ন |
| 6. `Q` এবং `Q_bar_J` পৃথক | §2 | সম্পন্ন |
| 7. θ-uniform J-admissibility, effective feasible domain | §4 | সম্পন্ন |
| 8. D5 attestation, J conformance-এর proof-carrying format | §6, §7 | candidate তৈরি |

---

## 1. Proof correction — যাচাই ও সংশোধন

প্রতিটি ক্ষেত্রে: v1-এর ভুল → সংশোধিত statement → proof → audit।

### 1.1 T4 — congruence undecidability-র parity reduction

**v1-এর ভুল (owner correction বৈধ)।** v1-এ witness pair হিসেবে `x = t`, `y = t+1` লেখা ছিল এবং বলা হয়েছিল এদের parity এক। এটি ভুল — পাশাপাশি দুটি integer-এর parity আলাদা। Conclusion ঠিক ছিল (brute-force check এটি দেখিয়েছিল), কিন্তু proof text ভুল ছিল।

**সংশোধিত reduction (PROVEN)।** `X = Z`, `≈` = parity equivalence। Machine `M`-এর জন্য

$$h(n) = \begin{cases} 1, & M\ \text{সর্বোচ্চ}\ n\ \text{step-এর মধ্যে halt করে} \\ 0, & \text{অন্যথায়} \end{cases} \qquad T_M(n) = n + h(n)$$

`h` computable (bounded simulation)।

- `M` কখনো halt না করলে `T_M(n) = n`; তাই `x ≡ y (mod 2)` ⟹ `T_M(x) ≡ T_M(y) (mod 2)`। Congruence বজায় থাকে।
- `M` `t ≥ 1` step-এ halt করলে `x = t−1`, `y = t+1` নিলে: এদের parity এক (ব্যবধান 2), কিন্তু `T_M(x) = t−1`, `T_M(y) = t+2` — parity আলাদা (ব্যবধান 3)। Congruence ভেঙে যায়।

সুতরাং universal congruence বজায় থাকে ⟺ `M` কখনো halt করে না। `t = 0` WLOG বাদ (start state non-halting ধরে নেওয়া যায়; নাহলে `T_M(n) = n+1` সব `n`-এর জন্য এবং congruence বজায় থাকে)। Universal swap-এর reduction (`f = h`, `g = 2s`) অপরিবর্তিত।

**Audit।** `t ∈ {1,2,3,7,∞}`-এর জন্য brute-force: congruence বজায় থাকে কেবল `t = ∞`-এ; প্রতিটি `t`-তে witness `(t−1, t+1)` যাচাই। PASS।

**প্রভাব।** Decision 15A (state equivalence = equality) অনুযায়ী baseline-এ A3 vacuous, তাই T4 এখন কেবল documentation-এর জন্য প্রাসঙ্গিক। 15A reopen করলে T4 আবার প্রযোজ্য হবে।

### 1.2 T6 — common-zero condition

**v1-এর ভুল (owner correction বৈধ)।** v1-এ লেখা ছিল `G = 0 ⟺ ∩_r Z_r ≠ ∅`। Proof-এ "infimum শূন্য হলে এমন `θ̂` আছে যেখানে সব error শূন্য" ধরা হয়েছিল — অর্থাৎ infimum attained হবে ধরা হয়েছিল। এটি সাধারণভাবে সত্য নয়।

**সংশোধিত T6 (PROVEN) — norm-invariance, approximate-zero রূপে।** শর্ত: regime set finite, প্রতিটি error space finite-dimensional, এবং প্রতিটি `r`-এর জন্য `inf_θ ‖e_r(θ)‖ = 0` (এই শর্ত নিজেই norm-independent — norm equivalence)। তবে যেকোনো দুটি norm `N`, `N'`-এর জন্য `G_N = 0 ⟺ G_{N'} = 0`। সমতুল্য রূপ: `G = 0` ⟺ এমন **common approximate zero sequence** `θ_n ∈ Θ` আছে যেন `‖e_r(θ_n)‖ → 0` সব `r`-এর জন্য।

*Proof।* সব `r`-এ `inf D_r = 0` বলে `M = 0`; তাই `G = 0 ⟺ inf_θ Σ_r N(e_r(θ)) = 0`। Infimum শূন্য হলে `Σ_r N(e_r(θ_n)) < 1/n` এমন `θ_n` নেওয়া যায়; non-negative term-এর sum বলে প্রতিটি `N(e_r(θ_n)) → 0`। উল্টো দিক সরাসরি। Norm equivalence: `c_r N'(v) ≤ N(v) ≤ C_r N'(v)`, তাই দুটি sum constant factor-এ আবদ্ধ — এক norm-এ infimum শূন্য হলে অন্যটিতেও শূন্য। ∎

**T6′ — exact common zero (CONDITIONAL)।** `Θ` compact এবং `e_r` continuous হলে `D_total` continuous, infimum attained হয়; তখন `G = 0 ⟺ ∩_r Z_r ≠ ∅`, যেখানে `Z_r = {θ ∈ Θ : e_r(θ) = 0}`।

**Counterexample 1 (owner-এরটি; attainment ছাড়া) — যাচাই হয়েছে।** `Θ = (0,1)`, `e_1 = e_2 = x`। `M = 0`, `D_joint = 0`, `G = 0`, কিন্তু `Z_1 = Z_2 = ∅`।

**Counterexample 2 (reviewer-এর সংযোজন; `Z_r` অশূন্য হলেও compactness লাগবে) — যাচাই হয়েছে।** `Θ = R^2`, `e_1(x,y) = x`, `e_2(x,y) = xy − 1`। এখানে `Z_1 = {x = 0} ≠ ∅`, `Z_2 = {xy = 1} ≠ ∅`, `Z_1 ∩ Z_2 = ∅`; কিন্তু `θ_n = (1/n, n)`-এ `e_1 = 1/n → 0`, `e_2 = 0` — তাই `G = 0`। অর্থাৎ শুধু প্রতিটি `Z_r` অশূন্য হলেও exact characterization পাওয়া যায় না; T6′-এর compactness সত্যিই দরকার।

**প্রভাব।** Owner-এর সিদ্ধান্তে কোনো বদল লাগে না: norm সিদ্ধান্ত (4D) regime-এর মধ্যে conflict *আছে কি না* বদলায় না, শুধু conflict-এর মান বদলায় — শর্ত হলো প্রতিটি regime-এর infimum শূন্য। কোনো regime-এর infimum অশূন্য হলে `G`-এর শূন্য/অশূন্য অবস্থা norm-নির্ভর হতে পারে (v1-এর counterexample বহাল: `e_1 = x−1`, `e_2 = (x−1, x)`-তে `G_L1 = 0`, `G_L2 ≈ 0.293`, `G_sup = 0.5`)।

### 1.3 T1 — scope

**v1-এর ভুল (owner correction বৈধ)।** v1-এ লেখা ছিল T1 "প্রতিটি serial ও timestamp factorisation" প্রকাশ করে। কিন্তু T1-এর proof কেবল সেই factorisation-এর জন্য যেখানে `f`, `c(E)`-এর ওপর injective। `c` injective হওয়া ও `f` injective হওয়া একই শর্ত নয়।

**সংশোধিত T1 (PROVEN; scope সীমিত)।** `A` extensional এবং প্রতিটি `S`-এর জন্য `A(S, Σ, l, id) = true` হলে, `A` প্রতিটি সেই factorisation গ্রহণ করে যার `f`, `c(E)`-এর ওপর injective। বিশেষ করে: `l` injective হলে (সব label আলাদা) `l`-এর **সব** factorisation গৃহীত হয়।

*Lemma (PROVEN)।* `f`, `c(E)`-এর ওপর injective ⟺ `E`-এর content partition ও label partition এক। (Audit: 216টি factorisation enumerate।)

*Scope-এর বাইরে (PROVEN counterexample)।* Serial `c`-র সঙ্গে non-injective `f` সম্ভব — যেমন `C = {0,1,2}`, `Σ = {0,1}`; audit-এ 48টি এমন factorisation। এই ক্ষেত্রে extensional predicate content partition (সূক্ষ্ম) ও label partition-এর পার্থক্য দেখতে পারে। কিন্তু (i) এটি label-injective smuggler-এর বিরুদ্ধে কিছু করে না — সেটি T1; (ii) non-injective `f`-এ serial তথ্য `l`-এ কেবল coarsened রূপে থাকে — এটি D1 joint-pattern leakage, কোনো content-level check এটি আটকায় না; শুধু attestation (T1b, যার `f`-এর ওপর শর্ত নেই) এটি আটকায়।

**প্রভাব।** Decision 11A (attestation) অপরিবর্তিত থাকে; theorem-এর scope সঠিকভাবে সীমিত।

### 1.4 T8 — decidability-এর assumption

**v1-এর ভুল (owner correction বৈধ)।** v1-এ polyhedral validation "decidable" লেখা হয়েছিল assumption ছাড়া। কিন্তু step (1) — computable function `e_r` কেবল `θ|S_r`-এর ওপর নির্ভর করে কি না — black-box হলে সাধারণভাবে decidable নয়।

**T8 তিন ভাগে:**

- **T8a — factorisation theorem (PROVEN, শর্তহীন)।** Box condition `Θ = (Π_j π_{B_j}(Θ)) × π_{B_rest}(Θ)` হলে `D_joint = Σ_j inf_{θ_j ∈ π_{B_j}(Θ)} Σ_{r∈C_j} D_r(θ_j) + Σ_{S_r=∅} D_r`।
- **T8b — validation procedure (PROVEN, চারটি assumption-এর অধীনে)।** (i) `Θ` rational polyhedral representation-এ দেওয়া; (ii) coordinate block `B_j` আগে নির্ধারিত; (iii) projection (Fourier–Motzkin elimination) ও containment LP exact rational arithmetic-এ; (iv) `e_r`-এর dependency restricted, verifiable representation-এ দেওয়া (যেমন declared coordinate-এর ওপর syntax tree), black-box নয়। এতে তিনটি step-ই decidable।
- **T8c — black-box dependency check undecidable (PROVEN, reduction)।** `e(θ_1, θ_2) = θ_1 · h(⌊θ_2⌋)` নিলে ("`e` কেবল `θ_1`-এর ওপর নির্ভর করে" ⟺ `M` কখনো halt করে না)। (Audit PASS।)

---

## 2. `Q_bar_J` এবং `Q_obs` — পৃথক object

Owner-এর Q correction গৃহীত এবং নিম্নরূপে formalise করা হয়েছে।

- **Execution-class output map:** admissible `J`-এর জন্য `Q_bar_J : Lin(P)/~_J → Y/≈_Y`, `Q_bar_J([τ]) = [q(Eval_τ(s0))]_{≈_Y}`। Well-defined — T2 অনুযায়ী (A2 + A3)।
- **Observable result set:** `Q_obs := image(Q_bar_J) = { [q(Eval_τ(s0))] : τ ∈ Lin(P) }`।

**Proposition (PROVEN)।** `Q_obs` `J`-এর ওপর নির্ভর করে না; `J` কেবল execution class-এর grouping বদলায়। অসাধারণ `J`-তে `Q_bar_J` undefined, কিন্তু `Q_obs` defined থাকে। (Audit: 4-event slice, 18 class → 8 value; প্রতিটি class constant।)

Decision 7C (set of results) এখন `Q_obs`-কে নির্দেশ করে।

---

## 3. Decision register 11–23 — integrated

লেবেল: **reviewer-selected; owner-এর চূড়ান্ত recording তার অনুমোদনের পরে।**

| Item | Selection | Specification-এ প্রয়োগ | Reviewer note |
|---|---|---|---|
| 11. D5 model | A — attestation | A4 = external attestation; T1b-এর শর্ত: `c ⟂ τ | (E,P)`, `f` fixed, τ-independent | Authenticity/compliance `S` থেকে প্রমাণযোগ্য নয় (IO4 UNVERIFIED)। T1 scope সংশোধিত (§1.3) |
| 12. J constructor | A | `J = J_core ∪ J_ext`, `J_core = (J_res ∪ J_mono) ∩ Inc(P)`; `J_ext`-এর প্রতিটি pair A2-verified | T5/T5b sound, complete নয় (Chebyshev)। 14A-এর অধীনে `J_ext ≠ ∅` হলে `Θ_adm` distortion — ডিফল্ট `J_ext = ∅` সুপারিশ (§4) |
| 13. Adm(S,O) | A — proof-carrying | A1 decidable; A2 decidable (conservative); A3 proof/certificate; A4 attestation | A2 sufficient-only — conservative policy হিসেবে গৃহীত |
| 14. θ semantics | A — `T_e(·;θ)` | `Θ_eff = Θ_base ∩ Θ_conf ∩ Θ_adm` (§4) | T7/T8 `Θ_eff`-এর ওপর পুনঃযাচাই লাগবে; feasibility check আগে |
| 15. State equivalence | A — equality | A3 vacuous | State representation-এ equality decidable থাকতে হবে — নাহলে A2-র merge step semi-decidable থেকে যায় |
| 16. J Aut(S)-invariance | B — not mandatory | Package isomorphism transport rule (T10) | `J` structural invariant নয়; কিন্তু package-এর transport rule আছে |
| 17. q-reflection | A — optional | Well-definedness-এর জন্য কেবল preservation | — |
| 18. Debt certificate | A | Sandwich সর্বদা; convex exact certificate শর্তসাপেক্ষ (§8) | `Θ_eff` non-convex হলে convex certificate প্রযোজ্য নয় |
| 19. `c_r, q_1, q_2, r` | B — retire | Active specification থেকে বাদ | Numerical lower-bound claim নয় |
| 20. Diagonal counterexample | B — replace | `Θ = {x = y}`, `e_1 = x−1`, `e_2 = y`: `D_joint = 1`, `M = 0`, `G = 1` | Audit যাচাই: PASS। এখন থেকে authoritative |
| 21. Empty interaction | A — disallow | প্রতিটি `(A,B) ∈ I`-তে `A ≠ ∅`, `B ≠ ∅`, `A ∩ B = ∅`; A1 check-এ যোগ | Audit যাচাই: PASS |
| 22. Prior-art list | A — add | NPW 1981, Winskel 1986, Langerak 1992, Cartier–Foata 1969, Mazurkiewicz 1987, Bernstein 1966, Shapiro 2011 | Bibliographic detail যাচাই: Langerak = FORTE '92 (1992)। Exact equivalence প্রমাণিত নয় |
| 23. Next | A | এই ORDER | Phase 2 নয় |

---

## 4. θ-uniform admissibility এবং effective feasible domain

**সংজ্ঞা (decision 12A + 13A + 14A)।**

- `Conf(θ)` := `T_θ` resource signature respect করে। `Θ_conf := {θ ∈ Θ_base : Conf(θ)}`।
- `Θ_adm := {θ ∈ Θ_base : A2 pass করে T_θ, J-এর জন্য}` — প্রতিটি নির্দিষ্ট `θ`-তে decidable (T3)।
- `Θ_eff := Θ_base ∩ Θ_conf ∩ Θ_adm`। (Owner-এর `Θ_eff = Θ_base ∩ Θ_adm`-এর সঙ্গে পার্থক্য: `Θ_conf` যোগ করা হয়েছে, কারণ T9-এর soundness-এর জন্য conformance দরকার; `Θ_conf = Θ_base` হলে দুটি সংজ্ঞা এক।)

**T9 (CONDITIONAL)।** `Θ_conf = Θ_base` হলে (θ-uniform conformance) `J_core`-এর সব pair সব `θ`-তে A2 pass করে; তাই `Θ_adm` কেবল `J_ext` দিয়ে নির্ধারিত হয়। `J_ext = ∅` হলে `Θ_eff = Θ_base`।

**T11 (PROVEN, reduction)।** `J_ext`-এর জন্য "সব `θ`-তে admissible" সাধারণভাবে undecidable। Antichain `{a,b}`, `T_a(x;θ) = x+1`, `T_b(x;θ) = x·(1 − h(⌊θ⌋))`: A2 `θ`-তে pass করে ⟺ `h(⌊θ⌋) = 0`; `[0,∞)`-এর সব `θ`-তে pass ⟺ `M` কখনো halt করে না। (Audit PASS.) তিনটি route: নির্দিষ্ট `θ` grid-এ per-`θ` A2, proof certificate, অথবা `J_ext = ∅`।

**C3 (PROVEN counterexample)।** `T_a(x;θ) = x+θ`, `T_b(x;θ) = θx` হলে `Θ_adm = {0,1}` — non-convex, possibly non-box, খালিও হতে পারে।

**Obligation।** `Θ_eff` নির্ধারণের পরে, ক্রমানুসারে: (1) feasibility check `Θ_eff ≠ ∅`; (2) T7-এর convexity `Θ_eff`-এ; (3) T8a-এর box condition `Θ_eff`-এ। `Θ_base`-এর ফলাফল স্বয়ংক্রিয়ভাবে চলবে না।
---

## 5. Compatibility matrix — ORDER 006-01-এর পরে

| Component | আগে | পরে | বাকি obligation |
|---|---|---|---|
| Hybrid `P`, `Aut(S)` | established | established; empty interaction disallowed (21A) | — |
| D3 | formalised; integration open | অপরিবর্তিত | integration |
| D5 / IO4 | UNVERIFIED | attestation model (11A); T1-এর scope সংশোধিত; T1b conditional (`f` fixed) | attestation format approval (§6); IO4 UNVERIFIED থাকে |
| `J` | external declaration + check | `J_core` sound, incomplete (12A); `J_ext` A2-verified; Aut(S)-invariance নয় (16B); transport rule T10 | conformance format approval (§7); θ-uniform conformance proof |
| `Adm(S,O)` | candidate, executable নয় | proof-carrying (13A): A1/A2 decidable, A3 vacuous (15A), A4 attestation | state representation-এ equality decision procedure (15A) |
| `Q` | conditional | `Q_bar_J` (class map, `J`-নির্ভর) ও `Q_obs` (`J`-স্বাধীন) পৃথক (§2) | formal specification-এ অন্তর্ভুক্তি |
| `θ` | computational layer-এ home নেই | `T_e(·;θ)` (14A); `Θ_eff` সংজ্ঞায়িত (§4) | feasibility, convexity, box re-check `Θ_eff`-এ |
| Debt | sandwich + `M` | sandwich সর্বদা; convex exact conditional (18A); T6 সংশোধিত; `c_r`-family retired (19B); diagonal example `G = 1` (20B) | certificate `Θ_eff`-এর ওপর প্রয়োগ |
| Norm / alpha | deferred | deferred | — |
| Canonical κ | unresolved | unresolved | — |
| Cross-layer compatibility | NOT CLOSED (statement সম্ভব নয়) | NOT CLOSED (statement সম্ভব; obligation বাকি) | §11-এর 1–5 |
| Phase 2 | FROZEN | FROZEN | — |
| Merge | DISABLED | DISABLED | — |

---

## 6. D5 attestation certificate format (candidate — UNVERIFIED, owner approval প্রয়োজন)

`AttestCert(S) = (supplier_id, process, content_universe, label_map, blindness_claim, evidence)`

| Field | বিষয়বস্তু | A4 checker | প্রকৃতি |
|---|---|---|---|
| `supplier_id` | কে attestation দিচ্ছে | field completeness | syntactic |
| `process` | content generation process-এর description। বাধ্যতামূলক: input interface signature `(E, P, seed)` — `τ`, linear extension, rank, timestamp, enumeration-এর কোনো input field থাকবে না | interface signature inspection (decidable) | syntactic check; semantic guarantee = trust |
| `content_universe` | `C` (fixed set/type) | declared type-এর উপস্থিতি | syntactic |
| `label_map` | `f : C → Σ` — fixed, `τ`-independent (T1b-এর শর্ত) | `f`-এর definition-এ `τ` parameter নেই | syntactic |
| `blindness_claim` | formal statement `c ⟂ τ | (E,P)`; `seed` `τ` থেকে স্বাধীন | statement-এর syntax | syntactic |
| `evidence` (ঐচ্ছিক) | স্বাধীন history-জুড়ে content-reuse পরিসংখ্যান | — | statistical; proof নয় |

**সীমা।** Checker কেবল syntactic obligation যাচাই করে। Implementation যে description-এর সঙ্গে মেলে — এটি trust (T1, IO4 impossibility)। A4 pass-এর অর্থ: "attestation উপস্থিত ও syntactically সঠিক"। Semantic claim CONDITIONAL থাকে। T1-এর scope সংশোধন অনুযায়ী label-injective smuggler কোনো declared-data check-এ ধরা যায় না — এ কারণেই attestation একমাত্র route।

---

## 7. J conformance certificate format (candidate — UNVERIFIED, owner approval প্রয়োজন)

`ConfCert(T) = (signature, update_kinds, conformance_evidence)`

| Field | বিষয়বস্তু | Checker / derivation |
|---|---|---|
| `signature` | `Res`; `X = Π_r X_r`; প্রতিটি `e`-এর `ρ(e)`, `ω(e)` — **θ-free** (14A-এর শর্ত) | declared; θ-freeness-এর syntactic check |
| `update_kinds` | প্রতিটি `e`, প্রতিটি `r ∈ ω(e)`: `additive(c_e)` — declared commutative semigroup `(X_r, ⊕)` — অথবা `transform` | declared |
| `conformance_evidence` | প্রতিটি `e`-এর জন্য সব `θ ∈ Θ_base`-তে `T_e(·;θ)` signature respect করে। তিন প্রকার: (i) `finite-exhaustive` — `X`, `Θ_base` finite হলে decidable; (ii) `syntactic` — `T_e` restricted update language-এ লেখা, read/write explicit; parse করে decidable; (iii) `proof-certificate` — Lean term, trusted checker (Phase 2) | প্রকার অনুযায়ী check |

**`J_core` derivation (decidable)।** `J_res` = `(ρ, ω)` থেকে Bernstein pair; `J_mono` = একই resource-এ `additive` update + অন্য resource-এ Bernstein condition; `J_core = (J_res ∪ J_mono) ∩ Inc(P)`।

**A2-এর ভূমিকা।** `J_core` pair-ও A2 দিয়ে যাচাই করা যায় (decidable; defense in depth)। `J_ext` pair-এর জন্য A2 বাধ্যতামূলক। θ-uniform A2 undecidable (T11) — তাই 14A-এর অধীনে `J_ext = ∅` ডিফল্ট সুপারিশ। Soundness: T5/T5b PROVEN। Completeness নেই (Chebyshev counterexample)।

---

## 8. Debt certificate — sandwich ও convex exact পৃথক

- **`DebtCertSandwich = (DebtSpec, θ̂, M)`** → `M ≤ D_joint ≤ D_total(θ̂)`। সর্বদা বৈধ (PROVEN)। এখান থেকে exact gap দাবি করা যাবে না (`θ̂ = 2`-তে `D_total = 3`, অথচ `G = 1`)।
- **`DebtCertConvex = (DebtSpec, θ̂, {v_r}, normal-cone witness)`** → বৈধ iff (a) `e_r` affine; (b) `Θ_eff` convex; (c) `g = Σ_r A_r^T v_r` যেখানে `v_r ∈ ∂‖·‖(e_r(θ̂))` এবং `−g ∈ N_{Θ_eff}(θ̂)`। তবে `D_joint = D_total(θ̂)` এবং `G = D_total(θ̂) − M`। (a) syntactic check; (c) `v_r`-এর dual-norm ball membership ও polyhedral `Θ_eff`-এ normal-cone condition checkable; (b) একটি assumption — certificate-এ ঘোষিত ও আলাদাভাবে যাচাইযোগ্য হতে হবে।
- `Θ_eff` non-convex হলে (C3) কেবল sandwich প্রযোজ্য।
- T6 (সংশোধিত): norm-এর পছন্দ regime-এর মধ্যে conflict *আছে কি না* বদলায় না।

---

## 9. Proof matrix-এ প্রবেশের অবস্থা

Authority: `CIA_handoff_audit_2026-12-31_v2.md` §9-এর claim table। নিয়ম: T4 ও T6 কেবল সংশোধিত রূপে (v2) proof matrix-এ প্রবেশ করেছে; T1 সংশোধিত scope সহ; T8 তিন ভাগে। v1-এর T1/T4/T6/T8 proof text proof matrix-এ নয়।

---

## 10. বর্তমান research status

Owner decisions 1–10 recorded; 11–23 reviewer-selected (owner approval pending)। Compatibility closure: NOT CLOSED। D5 / IO4: UNVERIFIED। Norm / alpha: deferred। Canonical κ: unresolved। Phase 2: FROZEN। Merge: DISABLED। Trainable model: নেই।

---

## 11. পরবর্তী — owner approval প্রয়োজন

1. Decision 11–23 চূড়ান্ত recording (অনুমোদন বা পরিবর্তন)।
2. D5 attestation format (§6) approve বা refine।
3. J conformance format (§7) approve বা refine; `conformance_evidence`-এর baseline প্রকার নির্ধারণ (`syntactic` সুপারিশ)।
4. 14A-এর অধীনে `J_ext` নীতি: ডিফল্ট `J_ext = ∅` রাখা হবে কি না।
5. প্রথম concrete instance-এ `Θ_eff` নির্ধারণ এবং feasibility, convexity, box re-check (§4)। এটি Phase 2 নয়, তবে instance data লাগবে (external supply, decision 6B)।

এর পরেও Phase 2 নয়। Independent novelty audit-এর আগে invention claim নয়।
