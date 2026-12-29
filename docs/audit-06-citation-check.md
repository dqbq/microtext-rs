# Citation check — prior-neighbour references (audit-06, 2026-12-30)

Assigned task: citation checking. Scope: verify the bibliographic
identity (authors, exact title, venue, year, pages, DOI where one
exists) of the prior-neighbour citations that the novelty registry
([novelty-registry.md](novelty-registry.md) N-1..N-4) and the
literature audit rely on. This file verifies that each cited work
exists and is cited correctly; it does **not** upgrade any claim.
OPEN still means no exact prior match found in our audit — not
proof of novelty, significance, or advantage (Condition 8,
AGENTS.md rule 8). Prior works are cited only to know what to
avoid and to prove difference; never adopted, adapted, or renamed.

## Verified citations

### 1. Normalized convolution (registry N-1 neighbour)

- H. Knutsson and C.-F. Westin, "Normalized and differential
  convolution: Methods for interpolation and filtering of
  incomplete and uncertain data," *Proceedings of the IEEE
  Computer Society Conference on Computer Vision and Pattern
  Recognition (CVPR '93)*, New York City, June 1993, pp. 515-523.
  DOI: 10.1109/CVPR.1993.341081.
- Verdict: author-year shorthand "Knutsson & Westin 1993" in the
  registry and literature audit is correct. Note the companion
  1993 Asilomar paper (Knutsson, Westin & Westelius, "Filtering of
  uncertain irregularly sampled multidimensional data," pp.
  1301-1309) is a different paper; do not merge the two citations.

### 2. Extended means (registry N-1 neighbour)

- M. Grabisch, J.-L. Marichal, R. Mesiar and E. Pap, "Aggregation
  functions: Means," *Information Sciences* 181(1), 2011,
  pp. 1-22. DOI: 10.1016/j.ins.2010.08.043.
- Verdict: "Grabisch-Marichal-Mesiar-Pap, Information Sciences
  2011, 181:1-22" (audit-02, agi-lab #86) is correct, including
  volume, issue, and page range. The abstract confirms the
  fixed-arity vs open-arity (extended means) distinction our
  audit relies on. The companion Part II ("Aggregation functions:
  Construction methods, conjunctive, disjunctive and mixed
  classes," *Information Sciences* 181(1), 2011, pp. 23-43) is a
  separate paper; cite Part I for means.

### 3. Transformer universal approximation (registry N-1 escape)

- C. Yun, S. Bhojanapalli, A. Singh Rawat, S. J. Reddi and
  S. Kumar, "Are Transformers universal approximators of
  sequence-to-sequence functions?" *ICLR 2020* (camera-ready);
  arXiv:1912.10077 [cs.LG], submitted 20 Dec 2019, revised
  25 Feb 2020. DOI: 10.48550/arXiv.1912.10077.
- Verdict: "Yun et al. ICLR 2020, arXiv:1912.10077" is correct.
  Scope check: the result is universal approximation of
  continuous permutation-equivariant sequence-to-sequence
  functions with compact support, and arbitrary continuous
  sequence-to-sequence functions on a compact domain with
  positional encodings. It supports the registry's forbidden
  wording ("attention cannot represent multi-offset targets" is
  not allowed); it does not by itself decide the constrained
  coupling `w_{d,i} = q_d/Q_i` exact-equality question.

### 4. RPNI state merging (registry N-3 neighbour)

- J. Oncina and P. Garcia, "Inferring regular languages in
  polynomial update time," in *Pattern Recognition and Image
  Analysis*, vol. 1, Series in Machine Perception and Artificial
  Intelligence, World Scientific, 1992, pp. 49-61.
  DOI: 10.1142/9789812797902_0004.
- Verdict: "RPNI 1992" is correct. Caution: a second 1992
  Oncina-Garcia paper exists — "Identifying regular languages in
  polynomial time," *Advances in Structural and Syntactic Pattern
  Recognition*, World Scientific, 1992, pp. 99-108. Both are
  1992; cite the polynomial-update-time paper for RPNI, and do
  not attach the other paper's pages to it.

### 5. EDSM state merging (registry N-3 neighbour)

- K. J. Lang, B. A. Pearlmutter and R. A. Price, "Results of the
  Abbadingo One DFA learning competition and a new evidence-driven
  state merging algorithm," in *Grammatical Inference (ICGI
  1998)*, Lecture Notes in Artificial Intelligence 1433,
  Springer, 1998, pp. 1-12.
- Verdict: "EDSM (Lang et al. 1998)" is correct, including venue
  and pages. Author is Pearlmutter (not "Pearce"); some secondary
  reference lists misspell it — our docs do not.

## Not yet verified (explicit gaps)

- Kolmogorov-Nagumo (1930) and Aczel bisymmetry primary sources:
  cited in the registry only as "folklore since 1930" via
  audit-02. Primary citations not yet checked by audit-06; until
  checked, keep the folklore wording, do not cite a specific
  1930 paper title/year as verified.
- Softmax bottleneck / normalization-limit reference
  (arXiv:2508.17821, audit-02 #86): identity and scope not yet
  checked by audit-06. Do not quote its bounds until verified.
- Hoeffding (1948) / Sobol primary references: literature audit
  already carries a TODO to replace the arXiv link with the
  Hoeffding original plus a reliable review; still open.
- Piecewise-linear bottom-up merge-cost and penalized
  change-point references behind registry N-3: concept-level
  citation only so far; exact papers not yet pinned.

## Rules going forward

1. Every prior-neighbour citation used in a verdict carries
   authors, exact title, venue, year, and pages/DOI — author-year
   shorthand alone is not evidence.
2. A verified citation proves the neighbour exists and says what
   we claim it says at the level checked; it never upgrades an
   OPEN row to novel.
3. Two papers by the same authors in the same year (Oncina-Garcia
   1992; Grabisch et al. 2011 Parts I/II; Knutsson-Westin 1993
   CVPR/Asilomar) must be cited as the specific paper meant.
