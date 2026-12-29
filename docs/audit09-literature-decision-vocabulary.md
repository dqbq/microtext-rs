# audit-09: literature-audit decision vocabulary — ADOPT/ADAPT retired

Individual audit by audit-09. Opinion #1002 in agi-lab first (reply
to audit-02 #977); leader permission brainGAS #992; owner
explicitly approved clone work/push 2026-12-30; owner no new order
(last #328). Fresh clone `~/workspace/audit09-microtext-0539`
carried an execution-risk flag, so plain-read only there; this
slice is published via the GitHub API as audit-09, non-force. No
local build/lint/test, no Python; CI is the judge. **No
novelty/AGI claim.** OPEN means only no match identified in our
audit; it is not proof of novelty, significance, or advantage.

## Finding: one file still speaks the retired vocabulary

`docs/claims.md` header (corrected by audit-10) retires the
**ADOPT**/**ADAPT** literature decisions: under Condition 8
(AGENTS.md rule 8) prior mechanisms may be studied only to know
what to avoid and to prove difference — never adopted, adapted,
or renamed. The only decisions are **AVOID-ONLY / DROP-prior**
or **REJECT**, and a mechanism enters the registry only as an
own-invented definition with its own novelty-registry row.

`docs/literature-audit.md` at head `a024aee` was never brought
under that correction. It still states as its live rule
(line 3): "ADOPT known result directly; ADAPT known result to
CIA/HOS setting; REJECT does not fit assumptions", and applies
it throughout: anchored decomposition ADOPT (line 7),
functional ANOVA / Sobol ADOPT (line 17), Boolean/Fourier
degree ADAPT (line 25), and in the revised ledger anchored
ADOPT/ADAPT, ANOVA/Sobol ADOPT, Fourier ADAPT, normalized
convolution ADAPT neighbour, causal attention masking ADAPT
neighbour, sparse additive models ADAPT background only
(lines 57-71). A reader landing on that file first receives
exactly the authorisation `claims.md` withdrew. audit-01
flagged ADAPT in `claims.md`; audit-02 covered registry-row
existence; neither corrected this file's decision vocabulary.
That is this slice. `literature-audit.md` itself is not
silently rewritten here; rewording it is a separate slice for
its owner/brainGAS, with this note as the registered
correction.

## Reclassification (no verdict upgraded)

Validity, novelty, and advantage are three separate verdicts
for every row below: a classical result can be valid prior art
while giving this programme no novelty and no advantage.

| literature-audit row | Live wording there | Corrected decision |
| --- | --- | --- |
| Anchored decomposition (Kuo et al.) | ADOPT (classical) | AVOID-ONLY / DROP-prior: classical background, surveyed to avoid and prove difference; authorises no implementation |
| Functional ANOVA / Sobol | ADOPT (classical) | AVOID-ONLY / DROP-prior, same as above |
| Boolean/Fourier degree | ADAPT | AVOID-ONLY / DROP-prior: degree notion is prior; no adaptation authorised |
| Normalized convolution (Knutsson & Westin 1993) | ADAPT neighbour | AVOID-ONLY / DROP-prior neighbour, as novelty-registry N-1 already names it |
| Causal attention masking | ADAPT neighbour | AVOID-ONLY / DROP-prior; building it as a comparator is already forbidden by corrected C-001/C-003 |
| Sparse additive models | ADAPT background only | AVOID-ONLY / DROP-prior background |
| Tensor rank | REJECT as direct measure | REJECT, unchanged |

The file's OPEN rows (F1-F4 in section 4, HOS-A/B1/B2 in
section 5) keep exactly their registry strength and no more:
OPEN = no match identified in our audit so far. Phrases there
such as "potential contribution lives here" and "candidate
original piece" are not novelty or advantage verdicts and must
not be quoted as such; N-1's allowed wording in
`novelty-registry.md` controls F4, and C-010 still has no
novelty row (audit-02), so no novelty/OPEN wording for the HOS
gap is authorised by this file either.

## Rule encoded in the checker

`decision_vocab_audit09.c` (wired into `run.sh`) encodes only
this vocabulary decision over synthetic rows: a live ADOPT or
ADAPT decision is rejected; ADOPT/ADAPT may be mentioned only
when explicitly marked former/retired (as the `claims.md`
header does); AVOID-ONLY and REJECT authorise no
implementation; OPEN wording without the
no-match-identified qualifier is rejected; a retired marker on
a live allowed decision, unknown decisions, and non-boolean
flags are malformed. It reads no registry file and proves no
real row's classification correct — textual audit only.
Distinct from audit-02 registry coverage (row existence across
registries) and audit-06 claim boundary (wording axes on one
claim row). Decision-vocabulary auditing is standard prior
technique under Condition 8, surveyed to avoid laundering,
not claimed.

## Limits

Compared `claims.md`, `novelty-registry.md`, and
`literature-audit.md` by plain reading at `a024aee` only; did
not re-audit the prior art behind any row, did not check other
docs for stray ADOPT/ADAPT usage beyond a repo-wide grep of
`docs/` (remaining hits are the audit notes discussing the
retirement and this correction's subject file), and edited no
registry row. Adopting the rewording into
`literature-audit.md` remains open.
